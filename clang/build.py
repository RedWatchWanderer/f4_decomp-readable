#!/usr/bin/env python3
"""Compile the source with Clang (clang-cl) instead of the original compilers. The result is NOT byte-exact and is not compared with the game.

usage: python3 clang/build.py [--target windows|linux] [--clang PATH] [--only TEXT] [--sample N] [--jobs N] [--out FOLDER]

Needs Clang (clang or clang-cl; Windows or Linux) and the headers of Visual C++ 2012 (F4_MSVC_ROOT names the folder tools/get_vs2012.py unpacked; no
Wine is needed). It writes Windows objects (x86_64-pc-windows-msvc) on either system. --target linux writes native Linux objects (x86_64-linux-gnu)
with the system's own C and C++ headers; F4_MSVC_ROOT is only needed for the files that include windows.h or DirectX headers. The files in src/ and include/ are not changed: each is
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
RESULT = re.compile(r'(?<![\w)\].>])((?:\w+(?:\[[^\[\]]*\])?(?:\.|->))*\w+\(\))\.(m128[di]?_\w+)(?=\s*\[)')   # the same on what a function returns, which has no address
BLOCK = re.compile(r'(?m)^(?=// @f4 0x)')
ONE = re.compile(r'extern\s+"C"\s+([^{};]*?\b([A-Za-z_]\w*)\s*(?:\([^;{}]*\)[^;{}]*|(?:\[[^\]]*\])*))\s*;'); MANY = re.compile(r'extern\s+"C"\s*\{([^{}]*)\}')
EACH = re.compile(r'(?<=[;{\n])\s*([^{};]*?\b([A-Za-z_]\w*)\s*(?:\([^;{}]*\)[^;{}]*|(?:\[[^\]]*\])*))\s*;')
SKIP = re.compile(r'(?:void|int|char|bool|float|double|long|short|throw|noexcept|__\w*|_Interlocked\w*|_ReadWrite\w*|_mm\w*)$')

CLANG = shutil.which('clang-cl') or shutil.which('clang') or 'C:/Program Files/LLVM/bin/clang-cl.exe'
LINE = re.compile(r'(?m)^[ \t]*#[ \t]*line\b')
CLASH = re.compile(r"(?:conflicting types for|(?:re)?declaration of|redefinition of|functions that differ only in their return type cannot be overloaded) ?'(\w+)'")   # part() did not see it: the other one is in a header, or data


def adapt(t):
    """Clang's vector types have no member arrays, and shifting -1 is not a constant expression for it. It drops the functions of an unnamed namespace that the
    file does not call, so the namespace gets a name; clang/link_check.py and f4_decomp_exe know it."""
    t = re.sub(r'\bnamespace(\s*)\{', r'inline namespace f4_unnamed\1{', t)
    t = MEMBER.sub(lambda m: '((%s*)&%s)' % (KIND[m.group(2)], m.group(1)) if m.group(2) in KIND else m.group(), t)
    t = RESULT.sub(lambda m: '((%s __attribute__((__vector_size__(16))))%s)' % (KIND[m.group(2)], m.group(1)) if m.group(2) in KIND else m.group(), t)
    t = re.sub(r'\.(?:m128_f32|m128d_f64)(?=\s*\[)', '', t)
    t = re.sub(r'\(-1 << (\w+)\)', r'((int)(~0u << \1))', t)
    return re.sub(r'~\(-1 << \(([^()]+)\)\)', r'((1 << (\1)) - 1)', t)


TOKEN = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/|\b(?:long\s+long(?:\s+int)?|__int64|long\s+double|long(?:\s+int)?)\b|(?<![\w.])(0[xX][0-9a-fA-F]+|\d+)([uU]?)(i64|I64|ll|LL|l|L)\b', re.S)

WIDE = re.compile(r'\b(_Interlocked(?:CompareExchange|Exchange|ExchangeAdd|Increment|Decrement|And|Or|Xor)64|_InterlockedCompareExchange128|_BitScan(?:Forward|Reverse)64|__rdtsc|__u?mulh|_u?mul128|__shift(?:left|right)128|__readgsqword|__(?:stos|movs)q)\b')


def widths(t):
    """Windows types for native Linux: long is 4 bytes, long double is double, and __int64 is the type of size_t and int64_t (long there)."""
    def one(m):
        w = m.group()
        if m.group(1): return m.group(1) + m.group(2) + ('' if m.group(3) in 'lL' else 'L')
        if w[0] in '"\'/': return w
        w = w.split(); new = 'double' if 'double' in w else 'long' if w[0] == '__int64' or w[1:2] == ['long'] else 'int'
        return new + '\n' * m.group().count('\n')
    return WIDE.sub(r'f4\1', TOKEN.sub(one, t))   # clang/linux/wide.h


FORWARD = re.compile(r'\benum\s+(\w+)\s*;')


def enums(t, known=()):
    """Visual C++ gives every enum the type int, so one can be used before its values are known. Say so for those that are declared ahead."""
    names = set(FORWARD.findall(t)) | set(known)
    return re.sub(r'\benum(\s+)(\w+)(\s*[;{])', lambda m: 'enum%s%s : int%s' % m.groups() if m.group(2) in names else m.group(), t)


def directx(t):
    """DirectXMath gives XMVECTOR operators; to Clang that is a vector type, which has them already and cannot get others."""
    return re.sub(r'(?ms)^(?:XMVECTOR&?\s+operator[^;{}]*;|inline XMVECTOR&? operator.*?^\})', lambda m: '\n' * m.group().count('\n'), adapt(t))


def linux_sdk(kit, vc, to):
    """The Windows SDK's headers with the same types, for the files that include windows.h; still a stand-in: nothing implements what they declare."""
    for d in [*kit, vc]:
        for p in d.iterdir():
            if p.suffix.lower() in ('.h', '.inl') and (d != vc or p.name.lower() in ('sal.h', 'concurrencysal.h')):
                q = to / d.name / p.name; q.parent.mkdir(parents=True, exist_ok=True); t = re.sub(r'(?m)^(\s*#\s*define\s+)__null\b', r'\1__sal_null', p.read_bytes().decode('latin-1'))
                if p.name.lower().startswith(('winsock', 'ws2')): t = re.sub(r'\b(u_long|fd_set|timeval|select|gethostname)\b', r'win_\1', t)   # the C library has its own
                t = re.sub(r'\b__(in|out|inout)\b', r'__sal_\1', t)   # names the Linux C++ library uses
                t = widths(directx(t) if p.name.startswith('DirectX') else t); q.write_bytes(('#include "sdk_begin.h"\n%s\n#include "sdk_end.h"\n' % t).encode('latin-1'))
    return [to / d.name for d in [*reversed(kit), vc]]


def linux_flags(flags):
    """The unit's Visual C++ options for the ordinary Clang driver. Undefined behaviour the old compiler left alone stays defined."""
    out = ['-x', 'c'] if '/TC' in flags else ['-x', 'c++', '-std=c++14']
    level = [f for f in flags if f in ('/O2', '/Ox', '/O1', '/Od')]; out.append({'/O1': '-Os', '/Od': '-O0'}.get(level[-1], '-O2') if level else '-O0')
    out += ['-D' + f[2:] for f in flags if f.startswith('/D')]
    if '/GR-' in flags: out.append('-fno-rtti')
    if '/fp:fast' in flags: out.append('-ffp-model=fast')
    return out + ['-fno-strict-aliasing', '-fwrapv', '-fno-delete-null-pointer-checks']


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
    a.add_argument('--target', choices=('windows', 'linux'), default='windows'); a.add_argument('--clang', default=CLANG); a.add_argument('--only'); a.add_argument('--sample', type=int)
    a.add_argument('--jobs', type=int, default=os.cpu_count() or 4); a.add_argument('--out'); a.add_argument('--source', default=str(ROOT)); a.add_argument('--report', default='clang.json'); a = a.parse_args()
    import msvc; root = Path(a.source).resolve(); var, folder, _, sdk = msvc.COMPILERS['vs2012']; native = a.target == 'linux'; system = []
    ahead = {n for p in (root / 'include').rglob('*') if p.is_file() for n in FORWARD.findall(p.read_bytes().decode('latin-1'))} if native else set()
    fix = (lambda t: enums(widths(adapt(t)), ahead)) if native else adapt
    if os.environ.get(var): kit = Path(os.environ[var]).resolve(); system = [kit / folder / 'VC/include'] + [kit / x for x in sdk]
    elif native: print('note: %s is not set, so files that include windows.h will not compile' % var)
    else: raise SystemExit('set %s to the folder tools/get_vs2012.py unpacked' % var)
    env = {k: v for k, v in os.environ.items() if k.upper() != 'INCLUDE'}
    units = [u for p in sorted((root / 'build/units').glob('*.json')) for u in json.loads(p.read_text(encoding='utf-8'))['units'] if not a.only or a.only in u['source']]
    if a.sample: random.seed(7); units = random.sample(units, min(a.sample, len(units)))
    t0 = time.time()
    with tempfile.TemporaryDirectory() as top:
        top = Path(top); inc = top / 'include'
        if native:
            own = ROOT / 'clang/linux'; sdk = linux_sdk(system[1:], system[0], top / 'sdk') if system else []; common = ['-include', str(own / 'wide.h'), '-I' + str(own), *overlay([own, *sdk], top / 'case.json')]
            common += [y for x in sdk for y in ('-isystem', str(x))]
        else:
            for p in system[-1].glob('DirectX*'): q = inc / p.name; q.parent.mkdir(parents=True, exist_ok=True); q.write_bytes(directx(p.read_bytes().decode('latin-1')).encode('latin-1'))
            common = ['/X', *['/imsvc' + str(x) for x in system]] + (overlay(system, top / 'case.json') if os.name != 'nt' else [])
        for p in (root / 'include').rglob('*'):
            if p.is_file(): q = inc / p.relative_to(root / 'include'); q.parent.mkdir(parents=True, exist_ok=True); q.write_bytes(fix(p.read_bytes().decode('latin-1')).encode('latin-1'))

        def one(u):
            """(functions compiled, {address: first error}) of one file"""
            src = root / u['source']; parts = [x for x in BLOCK.split(fix(src.read_bytes().decode('latin-1')))]; parts = part(parts)
            at = {('0x' + re.match(r'// @f4 0x([0-9a-f]+)', p).group(1)): i for i, p in enumerate(parts) if i}; lost = {}; renamed = set(); spec = set(); real = False; tag = hashlib.md5(u['source'].encode()).hexdigest(); d = top / tag; d.mkdir()
            try:
                for _ in range(40):
                    f = d / src.name; live = [p if i not in lost else '\n' * p.count('\n') for i, p in enumerate(parts)]; text = ''.join(live); plain = LINE.sub('//', text); real = real or plain == text; f.write_bytes((text if real else plain).encode('latin-1')); o = d / 'u.obj'
                    inc_dirs = [inc, *[root / x for x in u.get('include', [])], src.parent]
                    if native: c = [a.clang, '--driver-mode=g++', '--target=x86_64-linux-gnu', '-c', '-msse4.1', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=19.00', '-fgnuc-version=4.2.1', '-fexceptions', '-fcxx-exceptions', '-fdeclspec', '-fshort-wchar', '-mms-bitfields', '-w', '-Wno-c++11-narrowing', '-D__STDC__=1', '-ferror-limit=0', '-fdiagnostics-format=msvc', '-ffunction-sections', *linux_flags(u['flags']), *common, *['-I' + str(x) for x in inc_dirs], '-o', str(o), str(f)]
                    else: c = [a.clang, '--driver-mode=cl', '--target=x86_64-pc-windows-msvc', '/c', '/nologo', '-msse4.1', '-fmsc-version=1700', '-Wno-everything', '-ferror-limit=0', '/Gy', '/FI' + str(ROOT / 'clang/windows/first.h'), *u['flags'], *common, *['/I' + str(x) for x in inc_dirs], '/Fo' + str(o), '--', str(f)]
                    try: r = subprocess.run(c, env=env, capture_output=True, text=True, errors='replace', timeout=300, cwd=d)
                    except subprocess.TimeoutExpired: return 0, {x['address']: 'timeout' for x in u['functions']}
                    if not r.returncode and not real: real = True; continue   # #line moves the errors, so it goes back in only when there are none
                    if not r.returncode:
                        if a.out: q = Path(a.out) / (u['source'].replace('/', '__') + '.obj'); q.parent.mkdir(parents=True, exist_ok=True); shutil.copyfile(o, q)
                        break
                    ends = []; n = 0; bad = {}; again = set(); marks = {}
                    for p in parts: n += p.count('\n'); ends.append(n)
                    for m in re.finditer(r'(?m)^(.*?)\((\d+)(?:,\d+)?\)\s*: (?:fatal )?error: (.*)$', r.stderr + r.stdout):
                        if Path(m.group(1)).name.lower() != src.name.lower(): continue
                        i = next((i for i, e in enumerate(ends) if int(m.group(2)) <= e), 0); bad.setdefault(i, m.group(3)[:200]); x = CLASH.match(m.group(3))
                        if i and m.group(3).startswith("template specialization requires 'template<>'") and i not in spec:   # Visual C++ takes it without
                            k = int(m.group(2)) - ends[i - 1] - 1; marks.setdefault(i, set()).add(k)
                        if i and x and not SKIP.match(x.group(1)) and (i, x.group(1)) not in renamed: again.add((i, x.group(1)))
                    if not any(i and i not in lost for i in bad) and not again and not marks:   # the error is in a header: blame the function that made Clang look there
                        w = ''
                        for m in re.finditer(r'(?m)^(.*?)\((\d+)(?:,\d+)?\)\s*: (?:(?:fatal )?error: (.*)|note: in .*requested here)$', r.stderr + r.stdout):
                            if m.group(3): w = m.group(3)[:200]
                            elif Path(m.group(1)).name.lower() == src.name.lower(): bad.setdefault(next((i for i, e in enumerate(ends) if int(m.group(2)) <= e), 0), w)
                    bad = {i: w for i, w in bad.items() if i and i not in lost and i not in {j for j, _ in again} and i not in marks}
                    for i, x in again: parts[i] = re.sub(r'\b%s\b' % x, '%s__%d' % (x, i), parts[i])
                    for i, k in marks.items(): spec.add(i); row = parts[i].split('\n'); parts[i] = '\n'.join('template<> ' + x if j in k else x for j, x in enumerate(row))
                    renamed |= again
                    if again or marks: lost.update(bad); continue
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
