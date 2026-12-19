#!/usr/bin/env python3
# parse_lnk.py — resolve vmake link specs (.lnk/.lib/.shm) into module lists
# + system libs. Handles &if/&else/&endif concom conditionals (Linux env),
# :path and ::rel references, -l system libs, recursive library groups.
import os, re, sys, json

SRC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src'
DESC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/desc'

findex = {}
for root, dirs, files in os.walk(SRC):
    dirs[:] = [d for d in dirs if d not in ('MaxDB_DEV',)]
    for f in files:
        findex.setdefault(f, os.path.join(root, f))

CC_VARS = {'OS': 'UNIX', 'OSSPEC': 'LINUX', 'MACH': 'Intel', 'BIT64': 'YES',
           'SAPDB_INTERNAL': 'YES', 'COMPILER': 'GCC', 'SQLTCP': 'NO'}

def cc_eval(expr):
    e = expr.strip()
    m = re.match(r'^(\$\w+)\s+not\s+in\s+\[(.*?)\]$', e)
    if m:
        v = CC_VARS.get(m.group(1)[1:], '')
        return v not in [x.strip() for x in m.group(2).split()] if v else False
    m = re.match(r'^(\$\w+)\s+in\s+\[(.*?)\]$', e)
    if m:
        v = CC_VARS.get(m.group(1)[1:], '')
        return v in [x.strip() for x in m.group(2).split()]
    m = re.match(r'^(\$\w+)\s*(=|==|!=)\s*(\S+)$', e)
    if m:
        v = CC_VARS.get(m.group(1)[1:], '')
        return (v == m.group(3)) if m.group(2) in ('=', '==') else (v != m.group(3))
    m = re.match(r'^\$(\w+)$', e)
    if m:
        return bool(CC_VARS.get(m.group(1)))
    m = re.match(r'^(not\s+)?defined\s+(\w+)$', e)
    if m:
        d = m.group(2) in CC_VARS
        return (not d) if m.group(1) else d
    m = re.match(r'^\$\w+\s*not\s+in\s*\[', e)  # covered above
    return False

def cc_lines(path):
    """Process &if/&elsif/&else/&endif/&ifvar blocks, return active lines."""
    out, stack, taken = [], [True], [False]
    for line in open(path, errors='ignore'):
        st = line.strip()
        if st.startswith('&'):
            ctrl = st[1:].strip()
            if ctrl.startswith('ifvar'):
                stack.append(False); taken.append(False)  # &ifvar clu etc: off
                continue
            if ctrl.startswith('elif') or ctrl.startswith('elsif'):
                if taken[-1]:
                    stack[-1] = False
                elif stack[-2]:
                    stack[-1] = taken[-1] = cc_eval(ctrl[4:].strip())
                continue
            if ctrl.startswith('else'):
                if stack[-2]:
                    stack[-1] = not taken[-1]; taken[-1] = True
                continue
            if ctrl.startswith('endif'):
                stack.pop(); taken.pop()
                continue
            if ctrl.startswith('if'):
                act = stack[-1] and cc_eval(ctrl[2:].strip())
                stack.append(act); taken.append(act)
                continue
        if all(stack):
            out.append(line.rstrip('\n'))
    return out

def parse_spec(path, seen_libs, acc):
    """Parse .lnk/.lib/.shm: collect modules, system libs, lib groups."""
    for line in cc_lines(path):
        s = line.strip()
        if not s or s.startswith('#'):
            continue
        if s.startswith(('->', '?', '!', '-lib=', '-realname', '-stack', '? output', '-keep_symbols', 'distribute', '-BuildNrFunction')):
            continue
        if s.startswith('-l'):
            acc['syslibs'].add(s)
            continue
        if s.startswith(':'):
            rel = s.lstrip(':')
            if rel.endswith(('.lib', '.rel')):
                base = rel.split('/')[-1]
                libf = os.path.join(DESC, base)
                if base not in seen_libs and os.path.isfile(libf):
                    seen_libs.add(base)
                    parse_spec(libf, seen_libs, acc)
            else:
                acc['modules'][rel] = {'defines': [], 'spec_path': rel}
            continue
        if s.startswith('::'):
            continue  # .rel cross-refs handled via lib expansion below
        tok = s.split()[0]
        rest = s[len(tok):].strip()
        if tok.endswith('.lib') or tok.endswith('.rel'):
            lib = tok[:-4]
            if lib not in seen_libs:
                seen_libs.add(lib)
                libf = os.path.join(DESC, tok)
                if os.path.isfile(libf):
                    parse_spec(libf, seen_libs, acc)
            continue
        if tok.endswith(('.cpp', '.c')):
            mods = acc['modules'].setdefault(tok, {'defines': []})
            mods['defines'] += re.findall(r'-D\S+', rest)
            continue
        # bare module name (no extension, e.g. `ven04`, `vsp03 f`)
        if re.match(r'^[vhgsp]?[a-z]{1,4}\d+[a-z]?$', tok):
            for ext in ('.c', '.cpp'):
                if findex.get(tok + ext):
                    mods = acc['modules'].setdefault(tok + ext, {'defines': []})
                    mods['defines'] += re.findall(r'-D\S+', rest)
                    break
            else:
                pass  # header-only unit (ven04.h etc.): no object, skip
            continue
        # bare library-group name (e.g. eoxlib) -> expand <name>.lib/.rel
        for ext in ('.lib', '.rel'):
            libf = os.path.join(DESC, tok + ext)
            if os.path.isfile(libf) and tok not in seen_libs:
                seen_libs.add(tok)
                parse_spec(libf, seen_libs, acc)
                break
        else:
            acc['unknown'].add(s)

def resolve(name):
    """module token -> existing source path under SRC (SAPDB or legacy)."""
    cands = []
    for root, dirs, files in os.walk(SRC):
        dirs[:] = [d for d in dirs if d not in ('MaxDB_DEV',)]
        if name in files:
            cands.append(os.path.join(root, name))
    return cands

if __name__ == '__main__':
    spec = sys.argv[1] if len(sys.argv) > 1 else 'dbmcli.lnk'
    acc = {'modules': {}, 'syslibs': set(), 'unknown': set()}
    seen = set()
    parse_spec(os.path.join(DESC, spec), seen, acc)
    findex = {}
    for root, dirs, files in os.walk(SRC):
        dirs[:] = [d for d in dirs if d not in ('MaxDB_DEV',)]
        for f in files:
            findex.setdefault(f, os.path.join(root, f))
    have, miss = {}, {}
    for m, info in sorted(acc['modules'].items()):
        name = m.split('/')[-1]
        p = findex.get(name)
        if p is None and 'spec_path' in info:
            p2 = os.path.join(SRC, info['spec_path'])
            p = p2 if os.path.isfile(p2) else None
        if p is None:
            # variant module: 'ven32-s.c' -> source ven32.c with variant defines
            vm = re.match(r'^(v?[a-z]+\d+)(-\w+)?\.(c|cpp)$', name)
            if vm and findex.get(vm.group(1) + '.' + vm.group(3)):
                info['defines'] += ['-%sVARIANT' % vm.group(2)[1:].upper()] if vm.group(2) else []
                p = findex[vm.group(1) + '.' + vm.group(3)]
        if p:
            have[m] = {'src': os.path.relpath(p, SRC), 'defines': info['defines']}
        else:
            miss[m] = '?'
    print(f'== {spec}: modules={len(acc["modules"])} have_src={len(have)} no_src={len(miss)}')
    print('syslibs:', sorted(acc['syslibs']))
    if acc['unknown']:
        print('unknown tokens:', sorted(acc['unknown'])[:12])
    print('--- missing source ---')
    for m in miss:
        print('  ', m)
    json.dump({'modules': have, 'syslibs': sorted(acc['syslibs']),
               'missing_src': list(miss)},
              open('/tmp/opencode/%s_resolved.json' % spec.split('.')[0], 'w'), indent=1)
