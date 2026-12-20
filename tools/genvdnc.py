#!/usr/bin/env python3
# genvdnc.py — generate .c implementations from VDN pascal sources (①).
# Pipeline per module (recreates the 2005 production flow):
#   mfspl <vdn> -> .def/.use/.cod ; concat [base includes] + [used modules'
#   def+cod] + [own def+cod] ; concom-clean ; ptoc (C binary) -> .c
import os, re, subprocess, sys

SRC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src'
TOOL = '/work/maxdb/maxdb-buildtools'
PGM = os.path.join(TOOL, 'pgm')
PTOC32 = '/tmp/opencode/debext/usr/lib/maxdb/devtools/pgm/ptoc'
OUT = '/tmp/opencode/genimpl'
WORK = '/tmp/opencode/genimpl/work'

ENV = dict(os.environ)
ENV.update({'TOOL': TOOL, 'TOOLSHELL': '', 'TOOLEXT': '', 'RELVER': 'R75',
            'DBROOT': '/tmp/opencode/dbroot', 'SRC': SRC, 'OWN': SRC,
            'VMAKE_PATH': SRC + ',' + TOOL + '/sys/src',
            'PYTHONPATH': os.path.join(TOOL, 'sys/src/Python')})

# locate the extensionless VDN source for a module name
_vdn_cache = {}
def vdn_path(name):
    if name in _vdn_cache:
        return _vdn_cache[name]
    p = None
    for root, dirs, files in os.walk(SRC):
        dirs[:] = [d for d in dirs if d not in ('MaxDB_DEV',)]
        if name in files:
            p = os.path.join(root, name)
            break
    _vdn_cache[name] = p
    return p

def run(cmd, **kw):
    kw.setdefault('stdin', subprocess.DEVNULL)
    kw.setdefault('timeout', 300)
    return subprocess.run(cmd, capture_output=True, text=True, errors='ignore',
                          env=ENV, **kw)

def mfspl(name):
    """mfspl the VDN source -> .def/.use/.cod. Returns (def, use, cod) texts or None."""
    src = vdn_path(name)
    if not src:
        return None
    os.makedirs(WORK, exist_ok=True)
    d, u, c = (os.path.join(WORK, name + x) for x in ('.def', '.use', '.cod'))
    for f in (d, u, c):
        if os.path.exists(f):
            os.remove(f)
    run([os.path.join(PGM, 'mfspl'), src, d, u, c])
    if not os.path.isfile(c):
        return None
    rd = open(d, errors='ignore').read() if os.path.isfile(d) else ''
    ru = open(u, errors='ignore').read() if os.path.isfile(u) else ''
    rc = open(c, errors='ignore').read()
    return rd, ru, rc

def use_modules(use_text):
    """Parse .use 'FROM <layer> : MOD1; MOD2;' -> module names (lowercase).
    Multiple FROM blocks; skips modules inside &ifdef blocks only when the
    block's variable is off in our environment (handled by caller's concom)."""
    mods = []
    for m in re.finditer(r'FROM\s+\S+\s*:\s*([^;]+);', use_text, re.I):
        for tok in m.group(1).split(','):
            tok = tok.strip().lower()
            if tok:
                mods.append(tok)
    return mods

def strip_use_from_lines(u):
    """.use 的 FROM 行是 mfspl 语法, pgenc 不认识 — 剥离."""
    return re.sub(r'FROM\s+\S+\s*:\s*\w+\s*;', '', u, flags=re.I)

def concom(text, extra_vars=None):
    import descinc
    saved = dict(descinc.CC_VARS)
    if extra_vars:
        descinc.CC_VARS.update(extra_vars)
    try:
        return descinc.concom_text(text)
    finally:
        descinc.CC_VARS.clear()
        descinc.CC_VARS.update(saved)

def collect(name, acc, depth=0, vars_extra=None):
    """Recursively collect (def, cod) pieces for `name` and its used modules."""
    if name in acc or depth > 8:
        return
    acc[name] = None
    parts = mfspl(name)
    if parts is None:
        return
    d, u, c = (concom(t, vars_extra) for t in parts)
    u = strip_use_from_lines(u)
    acc[name] = (d, u, c)
    for dep in use_modules(u):
        collect(dep, acc, depth + 1, vars_extra)

def gen_c(name, base_includes=(), kernel=False, ptoc_opts=()):
    """Generate <name>.c from the VDN source. Returns (path|None, log)."""
    log = []
    acc = {}
    collect(name, acc, vars_extra=({'kernel': 'YES'} if kernel else None))
    if acc.get(name) is None:
        return None, ['no VDN source or mfspl failed for ' + name]
    os.makedirs(OUT, exist_ok=True)
    vmode = {'kernel': 'YES'} if kernel else None
    pieces = []
    # base includes first (desc inc= of the module)
    import descinc
    il, _ = descinc.tu_inc_def(name)
    for b in list(base_includes) + list(il):
        parts = mfspl(b)
        if parts:
            d, u, c = (concom(t, vmode) for t in parts)
            pieces += [c]  # base: types/constants only
    # used modules (deps): their own use-decls + def + cod
    for mod, parts in acc.items():
        if parts is None or mod == name:
            continue
        dd, uu, cc = parts
        pieces += [uu, dd, cc]
    # own: use-declarations + forward decls + implementation
    d, u, c = acc[name]
    pieces += [u, d, c]
    # NUL placeholder: pgenc's constant evaluator chokes on '\00' (C-string
    # NUL truncation) — substitute printable '~' before, restore '\000' after
    full = concom('\n'.join(pieces), vmode)
    full = full.replace('\\00', '~')
    pf = os.path.join(OUT, name + '_full.p')
    open(pf, 'w').write(full)
    cf = os.path.join(OUT, name + '.c')
    if os.path.exists(cf):
        os.remove(cf)
    # NOTE: run ptoc with a CLEAN environment — the SAP build env vars
    # (SRC/OWN/VMAKE_PATH) make pgenc hang or mis-evaluate constants
    r = subprocess.run([PTOC32] + list(ptoc_opts) + [os.path.basename(pf)],
                       capture_output=True, text=True, errors='ignore',
                       stdin=subprocess.DEVNULL, timeout=300, cwd=OUT)
    if os.path.isfile(cf):
        t = open(cf, errors='ignore').read()
        # restore NUL bytes: '~' inside the generated C string literals
        open(cf, 'w').write(t.replace('~', '\\000'))
        return cf, r.stderr[-500:]
    return None, r.stderr[-800:]
    if os.path.isfile(cf):
        return cf, log + [r.stderr[-500:]]
    return None, log + [r.stderr[-800:]]

if __name__ == '__main__':
    mod = sys.argv[1] if len(sys.argv) > 1 else 'vsp26'
    kf = '--kernel' in sys.argv
    base = ['gsp00', 'vsp001'] if mod.startswith('vsp') else ['gsp00']
    cf, log = gen_c(mod, base_includes=base, kernel=kf)
    print('result:', cf)
    for l in log:
        print('log:', l[-600:])
    if cf:
        t = open(cf, errors='ignore').read()
        print('size:', len(t), 'lines:', t.count('\n'))
