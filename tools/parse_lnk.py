#!/usr/bin/env python3
# parse_lnk.py — resolve vmake link specs (.lnk/.lib/.rel/.shm) into ordered
# groups: direct objects + named archive groups (-> .a per group) + syslibs.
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
    return False

def cc_lines(path):
    out, stack, taken = [], [True], [False]
    for line in open(path, errors='ignore'):
        st = line.strip()
        if st.startswith('&'):
            ctrl = st[1:].strip()
            if ctrl.startswith('ifvar'):
                stack.append(False); taken.append(False)
                continue
            if ctrl.startswith(('elsif', 'elif')):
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

def add_module(state, group, tok, defines=()):
    if tok in state['seen_mod']:
        state['seen_mod'][tok]['defines'] += [d for d in defines
                                              if d not in state['seen_mod'][tok]['defines']]
    else:
        info = {'defines': list(defines), 'group': group}
        if tok.endswith(('.cpp', '.c')):
            p = findex.get(tok)
            if p:
                info['src'] = os.path.relpath(p, SRC)
        state['seen_mod'][tok] = info
        state['order'].append(tok)
    state['groups'].setdefault(group, []).append(tok)

def parse_spec(path, state, group):
    seen_libs = state['seen_libs']
    for line in cc_lines(path):
        s = line.strip()
        if not s or s.startswith('#'):
            continue
        if s.startswith(('->', '?', '!', '-lib=', '-realname', '-stack', '-keep_symbols',
                         'distribute', '-BuildNrFunction', '-Wl,', '-p', '-fixed:', '-stack=',
                         '-entry:', '-subsystem', '-q', '-C')):
            continue
        if s.startswith('-l'):
            state['syslibs'].add(s)
            continue
        if s.startswith(':'):
            rel = s.lstrip(':')
            if rel.endswith(('.lib', '.rel')):
                expand_group(state, rel, group)
            else:
                add_module(state, group, rel)
            continue
        tok = s.split()[0]
        rest = s[len(tok):].strip()
        if tok.endswith(('.lib', '.rel')):
            expand_group(state, tok, group)
            continue
        if tok.endswith(('.cpp', '.c')):
            add_module(state, group, tok, re.findall(r'-D\S+', rest))
            continue
        if re.match(r'^[vhgsp]?[a-z]{1,4}\d+[a-z]?$', tok):
            for ext in ('.c', '.cpp'):
                if findex.get(tok + ext):
                    add_module(state, group, tok + ext, re.findall(r'-D\S+', rest))
                    break
            else:
                pass  # header unit: no object
            continue
        if os.path.isfile(os.path.join(DESC, tok + '.lib')):
            expand_group(state, tok + '.lib', group)  # bare lib name (dbmcli.lnk: cservlib/enalib/eoxlib/splib)
            continue
        expand_group(state, tok, group)  # last resort: bare group name

def expand_group(state, ref, parent_group=None):
    """ref: 'name.lib'/'name.rel' or ':path/name.ext'. Expands into a new group
    named after the archive; falls back to walking the matching source dir."""
    rel = ref.lstrip(':')
    base = rel.split('/')[-1]
    name = base.rsplit('.', 1)[0]
    if name in state['seen_libs']:
        return
    state['seen_libs'].add(name)
    for cand in (os.path.join(DESC, base), os.path.join(DESC, rel),
                 os.path.join(DESC, 'SAPDB', base)):
        if os.path.isfile(cand):
            parse_spec(cand, state, name)
            return
    # generated archive: walk the matching source dir — only for explicit
    # .rel/.lib references WITH a path, and never into cut subsystems
    WALK_SKIP = {'pc', 'pr', 'livecache', 'lctest', 'lvcbench', 'wd'}
    if ('/' in rel or ref.endswith(('.lib', '.rel'))) and rel[:-4]:
        for d in (rel[:-4], os.path.dirname(rel[:-4])):
            if not d:
                continue
            src_dir = os.path.join(SRC, d)
            if os.path.isdir(src_dir):
                for root, dirs, files in os.walk(src_dir):
                    dirs[:] = [x for x in dirs if x not in WALK_SKIP]
                    for f in sorted(files):
                        if f.endswith(('.cpp', '.c')):
                            add_module(state, name, f)
                return
    # '<name>lib' archives are generated from the matching .com group:
    # kblib -> kb.com, bdlib -> bd.com ...
    m = re.match(r'^([a-z]+)lib$', name)
    if m:
        comf = os.path.join(DESC, m.group(1) + '.com')
        if os.path.isfile(comf):
            parse_spec(comf, state, name)
            return
    state['unknown'].add(ref)

def resolve_src(tok, info):
    if 'src' in info:
        return info['src']
    name = tok.split('/')[-1]
    p = findex.get(name)
    if p is None:
        # variant module: 'vcn10-cli.cpp'/'OMS_DbpError-k.cpp' compiles the
        # base source with the variant's defines
        vm = re.match(r'^(.+?)-(\w+)\.(c|cpp)$', name)
        if vm:
            p = findex.get(vm.group(1) + '.' + vm.group(3))
    if p is None and 'spec_path' in info:
        p2 = os.path.join(SRC, info['spec_path'])
        p = p2 if os.path.isfile(p2) else None
    return os.path.relpath(p, SRC) if p else None

def resolve_spec(spec_name):
    state = {'groups': {}, 'order': [], 'modules': {}, 'seen_mod': {},
             'seen_libs': set(), 'syslibs': set(), 'unknown': set()}
    parse_spec(os.path.join(DESC, spec_name), state, 'direct')
    have, miss = {}, []
    for tok in state['order']:
        info = state['seen_mod'][tok]
        src = resolve_src(tok, info)
        if src:
            have[tok] = {'src': src, 'defines': info['defines'], 'group': info['group']}
        else:
            miss.append(tok)
    return {'have': have, 'miss': miss, 'groups': {g: [t for t in toks if t in have]
            for g, toks in state['groups'].items()},
            'group_order': [g for g in state['groups']
                            if any(t in have for t in state['groups'][g])],
            'direct': [t for t in state['groups'].get('direct', []) if t in have],
            'syslibs': sorted(state['syslibs']), 'unknown': sorted(state['unknown'])}

if __name__ == '__main__':
    spec_name = sys.argv[1] if len(sys.argv) > 1 else 'dbmcli.lnk'
    res = resolve_spec(spec_name)
    n = len(res['have'])
    print(f'== {spec_name}: modules={n} no_src={len(res["miss"])}')
    print('syslibs:', res['syslibs'])
    print('groups:', {g: len(t) for g, t in res['groups'].items() if t})
    if res['miss']:
        print('--- missing source ---')
        for m in res['miss']:
            print('  ', m)
    if res['unknown']:
        print('unknown:', res['unknown'][:12])
    json.dump(res, open('/tmp/opencode/%s_resolved.json' % spec_name.split('.')[0], 'w'), indent=1)
