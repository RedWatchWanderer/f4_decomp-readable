"""Gives calls the arguments and results that the source's declarations leave out (registers.py says how that comes about), in the text of LLVM's intermediate code.

fix() changes one file's code, taken before any optimization. What a function called needs and does not get is added to the call: what the caller got itself in that place, a
constant, a value loaded from memory, or the result of an earlier call. The call then goes to f4fit$NAME, which stands for NAME. Where that is not possible it goes to f4bad$NAME, and a function
whose result can't be given is itself called f4bad$NAME: a linker must leave those out (f4_decomp_exe keeps the game's code there)."""
import collections, re

NAME = r'(?:"(?:[^"\\]|\\.)*"|[-\w$.]+)'; CALL = re.compile(r'^(\s*(?:%s = )?)((?:tail |notail |musttail )?)(call|invoke) (.*?)@(%s)\(' % ('%' + NAME, NAME)); THROUGH = re.compile(r'^(\s*(?:%s = )?)((?:tail |notail |musttail )?)(call|invoke) ([^@]*?)(%s)\(' % ('%' + NAME, '%' + NAME))
ENTRY = re.compile(r'^\s*(%s) = (?:load ptr, ptr (%s)|getelementptr (?:inbounds )?(?:nuw )?(ptr|i8), ptr (%s), i64 (\d+))(?=,|$)' % (('%' + NAME,) * 3)); DEFINE = re.compile(r'^define (.*?)@(%s)\(' % NAME)
VIRTUAL = re.compile(r'\?\w+@.*?@@[EFMNUV]E[A-D]'); RENAMED = re.compile(r'(?:__\d+)+(?=@|$)'); ATTRIBUTE = re.compile(r'"[^"]*"(?:="[^"]*")?|\w+\([^()]*(?:\([^()]*\)[^()]*)*\)|align \d+')


def bare(n):
    n = n[1:-1] if n[0] == '"' else n; return RENAMED.sub('', n.replace('\\01', '')).replace('f4_unnamed@', '?A0x@')


def close(t, i):
    """The end of the parenthesis that opens before i."""
    depth = 1; quoted = False
    while depth:
        c = t[i]; i += 1
        if c == '"': quoted = not quoted
        elif not quoted: depth += (c in '([{<') - (c in ')]}>')
    return i - 1


def pieces(t):
    out, depth, last, quoted = [], 0, 0, False
    for i, c in enumerate(t):
        if c == '"': quoted = not quoted
        elif quoted: pass
        elif c == ',' and not depth: out.append(t[last:i].strip()); last = i + 1
        else: depth += (c in '([{<') - (c in ')]}>')
    return [x for x in out + [t[last:].strip()] if x]


def bits(t):
    """The bits of a type, negative for floating point; 64 for what is no plain number"""
    return -32 if t == 'float' else -64 if t == 'double' else int(t[1:]) if re.fullmatch(r'i\d+', t) else 0 if t == 'void' else 64


def result(t):
    """The type a call or function returns, from the text before its name"""
    t = ATTRIBUTE.sub('', t).strip(); return t if t[-1:] in '}]>' and ' ' not in t else t.split()[-1] if t else 'void'


class Bad(Exception): pass


def function(lines, at, facts, names, told):
    """One function, with its own address or None. Returns its new lines and the names it uses that need a declaration."""
    head = lines[0]; m = DEFINE.match(head); end = close(head, m.end()); params = pieces(head[m.end():end]); entry, slots, wide, extra = [], {}, {}, {}; new = {}; declare = {}; count = [0]; rows = (facts['calls'].get(at) or {}) if at else {}
    kinds = [bits(p.split()[0]) for p in params]; values = [p.split()[-1] for p in params]; varargs = '...' in params

    def name():
        count[0] += 1; return '%%f4v%d' % count[0]

    def incoming(p, n):
        """The function's own argument in a position, as 64 bits"""
        k = int(p.rstrip('f')); f = p.endswith('f')
        if varargs: raise Bad('varargs')
        if (k, f) not in new:
            if (extra.get(k) == 'double') == (not f) and k in extra: raise Bad('one of its arguments is of another kind')
            if k >= len(params): extra[k] = 'double' if f else 'i64'; new[k, f] = ('%%f4p%d' % k, -64 if f else 64)
            elif (kinds[k] < 0) != f and k < 4: raise Bad('one of its arguments is of another kind')
            else: new[k, f] = (values[k], kinds[k])
        elif k in extra and (extra[k] == 'double') != f: raise Bad('one of its arguments is of another kind')
        if k in extra and (extra[k] == 'double') != f and k < 4: raise Bad('one of its arguments is of another kind')
        v, b = new[k, f]; to = '%%f4e%d%s' % (k, 'f' if f else '')
        if k < len(params) and 0 < b and max(b, 8) < 8 * n: wide[k] = b
        if (k, f) not in incoming.done:
            incoming.done.add((k, f)); t = 'ptr' if k < len(params) and params[k].split()[0] == 'ptr' else None
            if k < len(params) and b == 64 and t is None and params[k].split()[0] != 'i64': raise Bad('an argument of an unusual type')
            entry.append((k, f, to, b, t))
        return to
    incoming.done = set()

    def value(v, n, f, out):
        """Puts instructions that make a value into out; returns its name, as 64 bits."""
        if v == 'any': return 'undef'
        if not v: raise Bad('a value that is not known')
        k = v[0]
        if k == 'in': return incoming(v[1], n)
        if k == 'const': return str(v[1] - (1 << 64) if v[1] >> 63 else v[1])
        if k == 'at': s = 'f4at$%x' % v[1]; declare[s] = '@"%s" = external global i8' % s; return 'ptrtoint (ptr @"%s" to i64)' % s
        if k == 'result':
            if len(v[1]) != 1: raise Bad('a result of several functions')
            s = slots.setdefault((v[1][0], f), '%%f4s%d' % len(slots)); r = name(); out.append('  %s = load i64, ptr %s' % (r, s)); return r
        x = value(v[1], 8 if k in ('add', 'load') else v[2], f and k != 'load', out); r = name()
        if k == 'add': out.append('  %s = add i64 %s, %d' % (r, x, v[2])); return r
        t = 'i%d' % (8 * v[2])
        if k == 'load':
            if v[2] > 8 or not v[2]: raise Bad('a value of an unusual size')
            out += ['  %s.p = inttoptr i64 %s to ptr' % (r, x), '  %s.n = load %s, ptr %s.p, align 1' % (r, t, r)]
        elif v[2] >= 8: return x
        else: out.append('  %s.n = trunc i64 %s to %s' % (r, x, t))
        if v[2] == 8: return r + '.n'
        out.append('  %s = %s %s %s.n to i64' % (r, 'sext' if k == 'sext' else 'zext', t, r)); return r

    def arguments(args, need, row, out):
        """The arguments of a call with what is missing"""
        args = list(args); missing = {}; changed = False
        for p, n in need.items():
            k = int(p.rstrip('f')); f = p.endswith('f'); b = bits(args[k].split()[0]) if k < len(args) else 0; v = (row or {}).get(p, None if row is None or p not in row else 'any')
            if k < len(args) and ((b < 0) == f or k > 3):
                if b < 0 or max(b, 8) >= 8 * n: continue
                changed = True; r = name(); v = row and row.get(p)
                if v and v[0] == 'in' and k < len(params) and kinds[int(v[1].rstrip('f'))if int(v[1].rstrip('f')) < len(params) else 0] == b:
                    try: args[k] = 'i64 ' + incoming(v[1], n); continue
                    except Bad: pass
                out.append('  %s = %s i%d %s to i64' % (r, 'sext' if ' signext ' in args[k] else 'zext', b, args[k].split()[-1])); args[k] = 'i64 ' + r
            elif k < len(args) and str(k) in need and str(k) + 'f' in need:
                # Windows x64 uses one argument position for either register bank.
                # A forwarded XMM value must not replace an explicit pointer
                # (or vice versa) when analysis reports both as live.
                continue
            elif v != 'any' or k not in missing and k >= len(args): missing[k] = missing.get(k, []) + [(p, n, f, v)]
        for k in sorted(missing):
            real = [x for x in missing[k] if x[3] != 'any'] or missing[k][:1]
            if len(real) > 1: raise Bad('two kinds of argument in one place')
            p, n, f, v = real[0]; x = value(v, n, f, out); changed = True
            if f and k < 4 and x != 'undef': r = name(); out.append('  %s = bitcast i64 %s to double' % (r, x)); x = r
            while len(args) <= k: args.append('i64 undef')
            args[k] = ('double ' if f and k < 4 else 'i64 ') + x
        return args if changed else None

    body = []; calls = []; mended = False; tables = facts.get('tables', {}).get(at) if at else None; entries = {}
    if tables:   # tables.py: what the original has in the registers at calls through a table
        for x in lines[1:]:
            if d := ENTRY.match(x): entries[d.group(1)] = d.groups()[1:]
        through = [c.group(5) for x in lines[1:] if (c := THROUGH.match(x))]

    def place(callee):
        """The place in its table, in bytes, of what is called"""
        d = entries.get(callee); g = entries.get(d[0]) if d and d[0] else None
        if g and g[1]: return str(int(g[3]) * (8 if g[1] == 'ptr' else 1))
        return next(iter(tables)) if len(through) == len(tables) == 1 else None

    def state(): return dict(extra), dict(new), dict(wide), dict(slots), list(entry), set(incoming.done)

    def back(saved):
        for x, y in zip((extra, new, wide, slots), saved): x.clear(); x.update(y)
        entry[:] = saved[4]; incoming.done = saved[5]
    for line in lines[1:]:
        c = CALL.match(line) if '@' in line else None
        if tables and not c and (c := THROUGH.match(line)):
            row = tables.get(place(c.group(5)), {}); e = close(line, c.end()); args = pieces(line[c.end():e])
            if not c.group(4).rstrip().endswith(')') and '...' not in args:
                for p, v in sorted(row.items()):   # each by itself: one that can't be had does not matter to the others
                    k = int(p.rstrip('f'))
                    if k < len(args): continue
                    own = int(v[1].rstrip('f')) if v[0] == 'in' else len(params); saved = state(); out = []
                    try: more = arguments(args, {p: 4 if own < len(params) and 0 < kinds[own] <= 32 else 8}, {p: v}, out)
                    except Bad: back(saved); continue
                    args = more; body += out; mended = True; told('table', at, place(c.group(5)))
                line = '%s%s%s %s%s(%s%s' % (c.group(1), c.group(2).replace('musttail', 'tail'), c.group(3), c.group(4), c.group(5), ', '.join(args), line[e:])
            body.append(line); continue
        if not c or c.group(5).startswith('llvm.') or ' asm ' in c.group(4): body.append(line); continue
        e = close(line, c.end()); to = names.get(bare(c.group(5))) or []; body.append(None); calls.append((len(body) - 1, line, c, e, to))
    for i, line, c, e, to in calls:   # the arguments
        need = next((facts['needs'][t] for t in to if t in facts['needs']), None); out = []; args = pieces(line[c.end():e]); t = next((t for t in to if t in rows), to[0] if to else None); body[i] = [out, line, c, e, args, t, None]
        if not need or '...' in args or c.group(4).rstrip().endswith(')'): continue
        saved = state()
        try: body[i][6] = arguments(args, need, rows.get(t) if at else None, out)
        except Bad as x:
            out.clear(); body[i][6] = x; back(saved)
        if body[i][6] is not None: told('call', at, t)
        if isinstance(body[i][6], Bad): told('bad', at, '%s: %s %s' % (body[i][6], t, [(p, n, (rows.get(t) or {}).get(p)) for p, n in need.items()]))
    want = facts['results'].get(at) if at else None; mine = result(m.group(1)); gives = None; wrong = None   # the function's own result
    if want and not any(' sret(' in p for p in params):
        kind, n, source = want; b = bits(mine); f = kind == 'fret'
        if f and b < 0 or not f and b and max(b, 8) >= 8 * n: want = None
        elif source: gives = ('double' if f else 'i64', [slots.setdefault((s, f), '%%f4s%d' % len(slots)) for s in source], source)
        elif not f and b > 0: gives = ('i64', None, None)
        else: wrong = 'a result it does not return'
        if want: told('result', at, None)
    if gives and gives[2] and len(gives[2]) > 1:   # the last call counts, whichever it was
        first = gives[1][0]
        for s in gives[2]: slots[s, gives[0] == 'double'] = first
    done = set(); out = [head]; changed = bool(gives) or mended
    for x in body:
        if not isinstance(x, list): out.append(x); continue
        before, line, c, e, args, t, fixed = x; callee = c.group(5); plain = callee.strip('"'); tail = line[e:]; start = c.group(1); returns = c.group(4); keep = [(s, f) for (s, f) in slots if t == s]; after = []
        if keep:
            if len(keep) > 1 or c.group(3) == 'invoke': wrong = 'a result it does not return'; out.append(line); continue
            (s, f) = keep[0]; done.add((s, f)); r = result(returns); b = bits(r)
            if b == 0: start = '  %s = ' % (v := name()); returns = 'double ' if f else 'i64 '; r = returns.strip(); b = -64 if f else 64
            else: v = start.strip().removesuffix(' =') or name(); start = '  %s = ' % v
            if (b < 0) != f or r[:1] in '{[<%': wrong = 'a result it does not return'; out.append(line); continue
            if b in (-64, 64): after = ['  store %s %s, ptr %s' % (r, v, slots[s, f])]
            else:
                q = name(); after = ['  %s.i = bitcast float %s to i32' % (q, v)] * (b < 0) + ['  %s = zext i%d %s to i64' % (q, abs(b), q + '.i' if b < 0 else v), '  store i64 %s, ptr %s' % (q, slots[s, f])]
        if fixed is None and not keep: out.append(line); continue
        to = ('f4bad$' if isinstance(fixed, Bad) else 'f4fit$') + plain; declare[to] = 'declare void @"%s"()' % to; use = args if fixed is None or isinstance(fixed, Bad) else fixed
        out += before + ['%s%s%s %s@"%s"(%s%s' % (start, c.group(2).replace('musttail', 'tail'), c.group(3), returns, to, ', '.join(use), tail)] + after; changed = True
    if not changed and not entry and not wrong: return lines, declare
    if any(k not in done for k in slots) and not wrong: wrong = 'a result it does not return'
    top = ['  %s = alloca i64, align 8' % s for s in sorted(set(slots.values()))] + ['  store i64 undef, ptr %s' % s for s in sorted(set(slots.values()))]; rename = {}
    for k in wide:   # a wider argument than the source says; the source's part of it is cut out
        v = values[k]; params[k] = 'i64 ' + v; rename[v] = '%%f4w%d' % k; top.append('  %%f4w%d = trunc i64 %s to i%d' % (k, v, wide[k]))
    text = out[1:]
    if rename:
        r = re.compile(r'(?:%s)(?![-\w$.])' % '|'.join(re.escape(v) for v in rename)); text = [r.sub(lambda x: rename[x.group()], x) for x in text]
    for k, f, to, b, t in entry:
        v = values[k] if k < len(params) and k not in extra else '%%f4p%d' % k
        if t == 'ptr': top.append('  %s = ptrtoint ptr %s to i64' % (to, v))
        elif k in wide or b == 64: top.append('  %s = add i64 %s, 0' % (to, v))
        elif b == -64: top.append('  %s = bitcast double %s to i64' % (to, v))
        elif b == -32: top += ['  %s.i = bitcast float %s to i32' % (to, v), '  %s = zext i32 %s.i to i64' % (to, to)]
        else: top.append('  %s = zext i%d %s to i64' % (to, b, v))
    for k in range(len(params), max(extra, default=-1) + 1): params.append('%s %%f4p%d' % (extra.get(k, 'i64'), k))
    before = head[:m.end()]
    if gives:
        i = before.rindex(mine, 0, m.start(2)); sign = ' signext ' in before; before = re.sub(r'\b(?:noundef|zeroext|signext) ', '', before[:i]) + gives[0] + before[i + len(mine):]; again = []
        for x in text:
            r = re.match(r'(\s*)ret (\S+)(?: ([^,\s]+))?(.*)$', x)
            if not r: again.append(x); continue
            v = name()
            if gives[1]: again += ['  %s = load %s, ptr %s' % (v, gives[0], gives[1][0]), '  ret %s %s%s' % (gives[0], v, r.group(4))]
            else: again += ['  %s = %s %s %s to i64' % (v, 'sext' if sign else 'zext', r.group(2), r.group(3)), '  ret i64 %s%s' % (v, r.group(4))]
        text = again
    head = before + ', '.join(params) + head[end:]
    if wrong:   # not this function, then
        told('bad', at, wrong)
        n = m.group(2).strip('"'); head = re.sub(r'\b(?:linkonce_odr|weak_odr|linkonce|weak|internal) ', '', head).replace(m.group(2) + '(', '"f4bad$%s"(' % n, 1); head = re.sub(r' comdat(?:\(\$?%s\))?(?= )' % NAME, '', head); declare[n] = 'declare void @%s()' % m.group(2)
    label = 1 if text and re.match(r'(?:%s):' % NAME, text[0]) else 0
    return [head] + text[:label] + top + text[label:], declare


def through(lines, unit, own, defined):
    """[place, method] of the virtual functions that Clang calls directly in a function and Visual C++ through the object's table: its object file never names them. Clang takes a member
    that is an object to be of exactly its declared class; the source often declares a base there. The place is the namespace around the function called, the caller's address, or *."""
    text = {}; out = []
    for x in lines[1:]:
        m = re.match(r'\s*(%%%s) = (\w+)' % NAME, x)
        if m: text[m.group(1)] = m.group(2)
        c = CALL.match(x) if '@"?' in x else None; n = bare(c.group(5)) if c else ''
        if not c or not VIRTUAL.match(n) or n in unit['symbols'] or n in own: continue
        args = pieces(x[c.end():close(x, c.end())])
        if n in defined and not any(text.get(a.split()[-1]) == 'getelementptr' for a in args[:2]): continue   # what a class calls of its own bases
        ns = re.search(r'@(ns_\w+)@', n); out.append((ns.group(1) if ns else own.get(bare(DEFINE.match(lines[0]).group(2)), '*'), re.match(r'\?(\w+)@', n).group(1)))
    return out


def outside(head):
    """The declaration for a function's definition, from the definition's first line."""
    m = DEFINE.match(head); end = close(head, m.end()) + 1; before = re.sub(r'\b(?:linkonce_odr|weak_odr|linkonce|weak|internal|private|available_externally) ', '', head[:end])
    group = re.search(r' (#\d+)', re.sub(NAME, lambda q: q.group() if q.group()[0] != '"' else '"' + 'x' * (len(q.group()) - 2) + '"', head[end:])); return re.sub(r'^define', 'declare', before) + (' ' + group.group(1) if group else '')


def fix(ir, unit, facts, told=lambda *x: None):
    """The code of one file with its calls mended. facts: this file's part of registers.json, and of tables.json as 'tables'. told(what, function, called) hears about every place that needed it."""
    names = {k: ([v] if isinstance(v, str) else v) for k, v in unit['symbols'].items()}; names.update({f['symbol']: [f['address']] for f in unit['functions']}); own = {f['symbol']: f['address'] for f in unit['functions']}
    lines = ir.split('\n'); out = []; declare = {}; i = 0; moved = set(); defined = {bare(m.group(2)) for m in map(DEFINE.match, lines) if m}
    while i < len(lines):
        m = DEFINE.match(lines[i])
        if not m: out.append(lines[i]); i += 1; continue
        j = i
        while lines[j] != '}': j += 1
        n = bare(m.group(2))
        if n not in own and isinstance(unit['symbols'].get(n), str) and n[:4] not in ('??_7', '??_R'):   # Visual C++ calls this one where the game has it, so nobody ever compared the body the source gives it
            out.append(outside(lines[i])); told('outside', n, None); i = j + 1; continue
        for x in through(lines[i:j], unit, own, defined): told('through', *x)
        new, more = function(lines[i:j], own.get(bare(m.group(2))), facts, names, told); declare.update(more)
        if new is not lines and new[0] != lines[i]: moved.add(m.group(2))
        out += new; i = j
    if moved:   # a function that takes or returns more than before is called from its own file like any other
        for i, x in enumerate(out):
            c = CALL.match(x) if '@' in x else None
            if c and c.group(5) in moved: n = 'f4fit$' + c.group(5).strip('"'); declare[n] = 'declare void @"%s"()' % n; out[i] = x[:c.start(5)] + '"%s"' % n + x[c.end(5):]
    return '\n'.join(out + [''] + list(declare.values()) + [''])
