#!/usr/bin/env python3
"""Compile the source with Clang (clang-cl) instead of the original compilers. The result is NOT byte-exact and is not compared with the game.

usage: python3 clang/build.py [--clang PATH] [--only TEXT] [--sample N] [--jobs N] [--out FOLDER]

Needs Clang (clang or clang-cl; Windows or Linux) and the headers of Visual C++ 2012 (F4_MSVC_ROOT names the folder tools/get_vs2012.py unpacked; no
Wine is needed). It writes Windows objects (x86_64-pc-windows-msvc) on either system. The files in src/ and include/ are not changed: each is
adapted in a temporary folder first (adapt() says how). When a function does not compile it is left out and the rest of its file is tried again.
Writes clang.json (what compiled, and the first error of each function that did not) and, with --out, the object files.
"""
import argparse, collections, hashlib, json, os, random, re, shutil, subprocess, sys, tempfile, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]; sys.path.insert(0, str(ROOT / 'tools'))
KIND = {'m128_f32': 'float', 'm128d_f64': 'double', 'm128_u8': 'unsigned char', 'm128_i32': 'int', 'm128_u32': 'unsigned int', 'm128_u64': 'unsigned __int64',
        'm128i_i8': 'char', 'm128i_u8': 'unsigned char', 'm128i_i16': 'short', 'm128i_u16': 'unsigned short', 'm128i_i32': 'int', 'm128i_u32': 'unsigned int',
        'm128i_i64': '__int64', 'm128i_u64': 'unsigned __int64'}
MEMBER = re.compile(r'(?<![\w)\].>])((?:\w+(?:\[[^\[\]]*\])?(?:\.|->))*\w+(?:\[[^\[\]]*\])?)\.(m128[di]?_\w+)\b')
BLOCK = re.compile(r'(?m)^(?=// @f4 0x)')
ONE = re.compile(r'extern\s+"C"\s+([^{};]*?\b([A-Za-z_]\w*)\s*(?:\([^;{}]*\)[^;{}]*|(?:\[[^\]]*\])*))\s*;'); MANY = re.compile(r'extern\s+"C"\s*\{([^{}]*)\}')
EACH = re.compile(r'(?<=[;{\n])\s*([^{};]*?\b([A-Za-z_]\w*)\s*(?:\([^;{}]*\)[^;{}]*|(?:\[[^\]]*\])*))\s*;')
SKIP = re.compile(r'(?:void|int|char|bool|float|double|long|short|throw|noexcept|__\w*|_Interlocked\w*|_ReadWrite\w*|_mm\w*)$')


def adapt(t):
    """Clang's vector types have no member arrays, and shifting -1 is not a constant expression for it."""
    t = MEMBER.sub(lambda m: '((%s*)&%s)' % (KIND[m.group(2)], m.group(1)) if m.group(2) in KIND else m.group(), t)
    t = re.sub(r'\.(?:m128_f32|m128d_f64)(?=\s*\[)', '', t)
    return re.sub(r'~\(-1 << \(([^()]+)\)\)', r'((1 << (\1)) - 1)', t)


def part(parts):
    """Functions of one file can declare the same C name with different types, which Clang refuses: a later one gets a name of its own (name__N)."""
    seen = {}; out = [parts[0]]
    for i, p in enumerate(parts[1:], 1):
        local = re.findall(r'(?:struct|class|enum)\s+(\w+)', p); found = [(m.group(1), m.group(2)) for m in ONE.finditer(p)]
        for b in MANY.findall(p): found += [(m.group(1), m.group(2)) for m in EACH.finditer('\n' + b)]
        for d, n in found:
            if SKIP.match(n): continue
            d = re.sub(r'\s+', ' ', d); mine = any(re.search(r'\b%s\b' % x, d) for x in local)
            if n in seen and (seen[n] != d or mine): p = re.sub(r'\b%s\b' % n, '%s__%d' % (n, i), p)
            seen.setdefault(n, d)
        out.append(p)
    return out


def overlay(folders, to):
    """The Windows headers include each other without minding case: on Linux, show Clang their folders as a system that does not mind either."""
    roots = [dict(name=str(d), type='directory', contents=[{'name': p.name, 'type': 'file', 'external-contents': str(p)} for p in sorted(d.iterdir()) if p.is_file()]) for d in folders]
    roots += [dict(name=str(q), type='directory', contents=[{'name': p.name, 'type': 'file', 'external-contents': str(p)} for p in sorted(q.iterdir()) if p.is_file()]) for d in folders for q in d.iterdir() if q.is_dir()]
    to.write_text(json.dumps({'version': 0, 'case-sensitive': 'false', 'roots': roots})); return ['-Xclang', '-ivfsoverlay', '-Xclang', str(to)]


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('--clang', default=shutil.which('clang-cl') or shutil.which('clang') or 'C:/Program Files/LLVM/bin/clang-cl.exe'); a.add_argument('--only'); a.add_argument('--sample', type=int)
    a.add_argument('--jobs', type=int, default=os.cpu_count() or 4); a.add_argument('--out'); a.add_argument('--source', default=str(ROOT)); a.add_argument('--report', default='clang.json'); a = a.parse_args()
    import msvc; root = Path(a.source).resolve(); var, folder, _, sdk = msvc.COMPILERS['vs2012']
    if not os.environ.get(var): raise SystemExit('set %s to the folder tools/get_vs2012.py unpacked' % var)
    kit = Path(os.environ[var]).resolve(); system = [kit / folder / 'VC/include'] + [kit / x for x in sdk]; env = {k: v for k, v in os.environ.items() if k.upper() != 'INCLUDE'}
    units = [u for p in sorted((root / 'build/units').glob('*.json')) for u in json.loads(p.read_text(encoding='utf-8'))['units'] if not a.only or a.only in u['source']]
    if a.sample: random.seed(7); units = random.sample(units, min(a.sample, len(units)))
    t0 = time.time()
    with tempfile.TemporaryDirectory() as top:
        top = Path(top); inc = top / 'include'; common = ['/X', *['/imsvc' + str(x) for x in system]] + (overlay(system, top / 'case.json') if os.name != 'nt' else [])
        for p in (root / 'include').rglob('*'):
            if p.is_file(): q = inc / p.relative_to(root / 'include'); q.parent.mkdir(parents=True, exist_ok=True); q.write_bytes(adapt(p.read_bytes().decode('latin-1')).encode('latin-1'))

        def one(u):
            """(functions compiled, {address: first error}) of one file"""
            src = root / u['source']; parts = [x for x in BLOCK.split(adapt(src.read_bytes().decode('latin-1')))]; parts = part(parts)
            at = {('0x' + re.match(r'// @f4 0x([0-9a-f]+)', p).group(1)): i for i, p in enumerate(parts) if i}; lost = {}; tag = hashlib.md5(u['source'].encode()).hexdigest(); d = top / tag; d.mkdir()
            try:
                for _ in range(12):
                    f = d / src.name; live = [p if i not in lost else '\n' * p.count('\n') for i, p in enumerate(parts)]; f.write_bytes(''.join(live).encode('latin-1')); o = d / 'u.obj'
                    c = [a.clang, '--driver-mode=cl', '--target=x86_64-pc-windows-msvc', '/c', '/nologo', '-msse4.1', '-fmsc-version=1700', '-Wno-everything', '-ferror-limit=0', *u['flags'], *common, '/I' + str(inc), *['/I' + str(root / x) for x in u.get('include', [])], '/I' + str(src.parent), '/Fo' + str(o), '--', str(f)]
                    try: r = subprocess.run(c, env=env, capture_output=True, text=True, errors='replace', timeout=300, cwd=d)
                    except subprocess.TimeoutExpired: return 0, {x['address']: 'timeout' for x in u['functions']}
                    if not r.returncode:
                        if a.out: q = Path(a.out) / (u['source'].replace('/', '__') + '.obj'); q.parent.mkdir(parents=True, exist_ok=True); shutil.copyfile(o, q)
                        break
                    ends = []; n = 0; bad = {}
                    for p in parts: n += p.count('\n'); ends.append(n)
                    for m in re.finditer(r'(?m)^(.*?)\((\d+)(?:,\d+)?\)\s*: (?:fatal )?error: (.*)$', r.stderr + r.stdout):
                        if Path(m.group(1)).name.lower() == src.name.lower(): bad.setdefault(next((i for i, e in enumerate(ends) if int(m.group(2)) <= e), 0), m.group(3)[:200])
                    bad = {i: w for i, w in bad.items() if i and i not in lost}
                    if not bad:
                        w = re.search(r'error: (.*)', r.stderr + r.stdout); return 0, {x['address']: (w.group(1)[:200] if w else 'failed') for x in u['functions']}
                    lost.update(bad)
                    if len(lost) == len(parts) - 1: break
                else: return 0, {x['address']: 'too many tries' for x in u['functions']}
            finally: shutil.rmtree(d, ignore_errors=True)
            e = {x['address']: lost[at[x['address'].lower()]] for x in u['functions'] if at.get(x['address'].lower()) in lost}; return len(u['functions']) - len(e), e

        good = whole = total = 0; failed = {}; why = collections.Counter()
        with ThreadPoolExecutor(a.jobs) as pool:
            for n, (u, (g, e)) in enumerate(zip(units, pool.map(one, units)), 1):
                good += g; total += len(u['functions']); whole += not e
                if e: failed[u['source']] = e; why.update(re.sub(r"'[^']*'", "'#'", w)[:90] for w in e.values())
                if n % 1000 == 0: print('%d of %d files, %d of %d functions, %d s' % (n, len(units), good, total, time.time() - t0), flush=True)
    print('%d of %d functions compile (%.1f%%); %d of %d files compile whole; %d s' % (good, total, 100 * good / max(1, total), whole, len(units), time.time() - t0))
    for k, v in why.most_common(15): print('%6d  %s' % (v, k))
    Path(a.report).write_text(json.dumps(dict(functions=total, compiled=good, files=len(units), whole=whole, failed=failed), indent=1), encoding='utf-8')


if __name__ == '__main__':
    main()
