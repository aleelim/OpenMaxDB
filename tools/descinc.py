#!/usr/bin/env python3
# descinc.py — shared vmake-desc machinery: concom emulation, shadow mirror,
# inc=/-D maps, TU compile helper. Imported by legacycompile.py / link drivers.
import os, re, subprocess

SRC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src'
DESC = SRC.replace('/src', '/desc')
SHADOW = '/tmp/opencode/ph_sub'
CC_DIR = '/tmp/opencode/cc_shadow'
OBJ_SAPDB = '/tmp/opencode/obj'
OBJ_LEGACY = '/tmp/opencode/legacy_obj'
OBJ_NEW = '/tmp/opencode/linkobj'

DEFS = ['-DREL30', '-DLINUX', '-DX86_64', '-DSAG', '-DBIT64', '-DSAPDB_FAST',
        '-DASSERTION_FAST_CODE', '-DKERNEL', '-DSOCKETS', '-DUSE_KGS']

# --- concom emulation: vmake &if/&elsif/&else/&endif/&set control lines ---
CC_VARS = {'OS': 'UNIX', 'OSSPEC': 'LINUX', 'MACH': 'Intel', 'BIT64': 'YES'}
CC_CTRL_RE = re.compile(r'^[ \t]*&(if|elsif|elif|else|endif|set)\b', re.M)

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

def concom_text(text):
    out, stack, taken = [], [True], [False]
    for line in text.splitlines(True):
        st = line.lstrip()
        if st.startswith('&'):
            ctrl = st[1:].strip()
            if ctrl.startswith('if'):
                act = stack[-1] and cc_eval(ctrl[2:].strip())
                stack.append(act); taken.append(act)
                continue
            if ctrl.startswith(('elsif', 'elif')):
                if taken[-1]:
                    stack[-1] = False
                elif stack[-2]:
                    stack[-1] = taken[-1] = cc_eval(ctrl[5:].strip())
                continue
            if ctrl.startswith('else'):
                if stack[-2]:
                    stack[-1] = not taken[-1]; taken[-1] = True
                continue
            if ctrl.startswith('endif'):
                stack.pop(); taken.pop()
                continue
            if ctrl.startswith('set') and stack[-1]:
                m = re.match(r'set\s+(\w+)\s*=\s*(\S+)', ctrl)
                if m:
                    CC_VARS[m.group(1)] = m.group(2)
                continue
        if all(stack):
            out.append(line)
    return ''.join(out)

def concom_file(path):
    """Return path to concom-processed copy if the file has control lines."""
    text = open(path, errors='ignore').read()
    if not CC_CTRL_RE.search(text):
        return path
    dst = os.path.join(CC_DIR, os.path.relpath(path, SRC))
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    open(dst, 'w').write(concom_text(text))
    return dst

# --- file index over the whole source tree ---
findex = {}
for root, dirs, files in os.walk(SRC):
    dirs[:] = [d for d in dirs if d not in ('MaxDB_DEV',)]
    for f in files:
        findex.setdefault(f, os.path.join(root, f))

# --- shadow mirror: concom-processed copies for templated files, real copies
#     for the rest (symlinks would re-anchor relative includes via realpath) ---
if not os.path.isdir(CC_DIR):
    for root, dirs, files in os.walk(SRC):
        dirs[:] = [d for d in dirs if d not in ('MaxDB_DEV',)]
        rel_root = os.path.relpath(root, SRC)
        dst_root = CC_DIR if rel_root == '.' else os.path.join(CC_DIR, rel_root)
        os.makedirs(dst_root, exist_ok=True)
        for f in files:
            if not f.endswith(('.h', '.hpp', '.c', '.cpp')):
                continue
            srcf = os.path.join(root, f)
            dst = os.path.join(dst_root, f)
            text = open(srcf, errors='ignore').read()
            open(dst, 'w').write(concom_text(text) if CC_CTRL_RE.search(text) else text)

# every mirror subdir as -I, originals as fallback
MIR_DIRS = []
for root, dirs, files in os.walk(CC_DIR):
    MIR_DIRS.append(root)
MIR_DIRS.sort()

incdirs = ['-I' + CC_DIR, '-I' + SHADOW] + ['-I' + d for d in MIR_DIRS] + \
    ['-I' + SRC, '-I' + os.path.join(SRC, 'SAPDB')]
for sub in sorted(os.listdir(os.path.join(SRC, 'SAPDB'))):
    p = os.path.join(SRC, 'SAPDB', sub)
    if os.path.isdir(p):
        incdirs.append('-I' + p)
for d in sorted(os.listdir(SRC)):
    p = os.path.join(SRC, d)
    if os.path.isdir(p) and len(d) <= 3 and d.islower():
        incdirs.append('-I' + p)

# --- desc inc=/-D maps (TU-file lines, wildcards supported) ---
DISABLED, INC_MAP, DEF_MAP, WILD = set(), {}, {}, []

def _parse_com(path):
    raws, buf = [], ''
    for line in open(path, errors='ignore'):
        s = line.rstrip('\n')
        if s.endswith('\\'):
            buf += s[:-1] + ' '
            continue
        raws.append(buf + s)
        buf = ''
    ginc, gdef, entries = [], [], []
    for s in raws:
        st = s.strip()
        if not st or st.startswith('#') or st.startswith('*-') or st.startswith('&') \
           or st.startswith('regex(') or st.startswith('.'):
            continue
        m = re.match(r'^\*\s+inc=(\S+)\s*(.*)$', st)
        if m:
            ginc = [x for x in m.group(1).split(',') if x]
            continue
        m = re.match(r'^([\w*.\-]+)\s+(.*)$', st)
        if not m:
            continue
        pat, rest = m.group(1), m.group(2)
        if not (re.match(r'^[vhgsp]?[a-z]{1,4}\d', pat) or '*' in pat
                or pat.endswith(('.c', '.cpp', '.h'))):
            continue
        incs = re.search(r'inc=(\S+)', rest)
        ilist = [x for x in incs.group(1).split(',') if x] if incs else []
        entries.append((pat, ilist, re.findall(r'-D\S+', rest), '-NO' in rest.split()))
    return ginc, gdef, entries

for f in sorted(os.listdir(DESC)):
    if f.endswith('.com'):
        ginc, gdef, entries = _parse_com(os.path.join(DESC, f))
        for pat, ilist, defs, disabled in entries:
            bare = re.sub(r'\.(c|cpp|h)$', '', pat)
            if disabled:
                DISABLED.add(bare)
                continue
            if not pat.endswith(('.c', '.cpp')):
                continue
            if bare in INC_MAP:
                continue
            INC_MAP[bare] = ginc + ilist
            DEF_MAP[bare] = gdef + defs
            if '*' in bare:
                WILD.append((bare, INC_MAP[bare], DEF_MAP[bare]))

def tu_inc_def(relpath):
    """desc inc list + defines for a TU, by exact then wildcard match."""
    mod = os.path.basename(relpath)[:-4]
    ilist = INC_MAP.get(mod)
    defs = DEF_MAP.get(mod)
    if ilist is None:
        for pat, il, dl in WILD:
            if fnmatch.fnmatch(mod, pat):
                ilist, defs = il, dl
                break
    return ilist or [], defs or []

import fnmatch  # noqa: E402

def resolve_inc(name):
    if not name.endswith('.h'):
        name += '.h'
    p = findex.get(name) or findex.get(os.path.basename(name))
    if p is None and '/' in name:
        p2 = os.path.join(SRC, name)
        p = p2 if os.path.isfile(p2) else None
    if p:
        m = os.path.join(CC_DIR, os.path.relpath(p, SRC))
        if os.path.isfile(m):
            return m
    return p

def compile_tu(relpath, extra_defines=None):
    """Compile one TU with desc inc=/-D emulation. Returns (obj|None, stderr)."""
    src = os.path.join(CC_DIR, relpath)
    if not os.path.isfile(src):
        src = concom_file(os.path.join(SRC, relpath))
    comp = (['g++', '-std=c++03', '-fpermissive', '-w', '-c', '-O0']
            if relpath.endswith('.cpp')
            else ['gcc', '-std=gnu89', '-w', '-c', '-O0']) + incdirs + DEFS
    ilist, defs = tu_inc_def(relpath)
    comp += (defs or []) + (extra_defines or [])
    extra = []
    for h in ilist:
        p = resolve_inc(h)
        if p:
            extra += ['-include', p]
    os.makedirs(OBJ_NEW, exist_ok=True)
    obj = os.path.join(OBJ_NEW, relpath.replace('/', '_')[:-4] + '.o')
    r = subprocess.run(comp + extra + [src, '-o', obj],
                       capture_output=True, text=True, errors='ignore')
    if r.returncode == 0 and os.path.isfile(obj):
        return obj, r.stderr
    return None, r.stderr
