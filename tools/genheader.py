#!/usr/bin/env python3
# genheader.py — OpenMaxDB B2 driver: generate ptoc-style .h headers from
# SAP Pascal (VDN) modules. Pipeline per module (as in 2005 production):
#   mfspl <src> -> .def/.use/.cod ; mfcod -> .con/.typ ; ptoc00 -i -> .h
# Includes taken from desc/<module>.com "inc=" lines, resolved recursively.
import os, re, subprocess, sys

SRC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys'
DESC = os.path.join(SRC, 'desc')
TOOL = '/work/maxdb/maxdb-buildtools'
PGM = os.path.join(TOOL, 'pgm')
PTOC = os.path.join(TOOL, 'sys/src/Python/ptoc/ptoc00.py')
OUT = '/tmp/opencode/genhdr'

env = dict(os.environ)
env.update({
    'TOOL': TOOL, 'TOOLSHELL': '', 'TOOLEXT': '', 'RELVER': 'R75',
    'DBROOT': '/tmp/opencode/dbroot', 'SRC': SRC, 'OWN': SRC,
    'VMAKE_PATH': SRC + ',' + TOOL + '/sys/src',
    'PYTHONPATH': os.path.join(TOOL, 'sys/src/Python'),
    'OWN': SRC,
})

def locate(name):
    srcdir = os.path.join(SRC, 'src')
    # SAP naming: vsp001c is the source of vsp001.h
    for cand in (name, name + 'c', name + 'C'):
        for root, dirs, files in os.walk(srcdir):
            if cand in files:
                return os.path.join(root, cand)
    return None

def desc_includes(name):
    # parse "name inc=a,b dep=..." from module desc files (handle '\' continuations).
    # returns None when the module has no desc entry at all
    for f in os.listdir(DESC):
        if not f.endswith('.com'):
            continue
        lines = open(os.path.join(DESC, f), errors='ignore').read().split('\n')
        joined = []
        for line in lines:
            if joined and joined[-1].rstrip().endswith('\\'):
                joined[-1] = joined[-1].rstrip()[:-1] + ' ' + line
            else:
                joined.append(line)
        for line in joined:
            m = re.match(r'^%s\s+inc=([^ \t]*)' % re.escape(name), line)
            if m:
                incs = [i.lstrip('+-') for i in m.group(1).split(',') if i and not i.startswith(':')]
                return incs
    return None

done = set()

def _concom_scrub(hdr):
    # ptoc/迭代输出可能残留源文件 concom 控制行 (&if/&undef, ven38a 类) — 统一清洗
    import descinc
    txt = open(hdr, errors='ignore').read()
    if re.search(r'^[ \t]*&', txt, re.M):
        open(hdr, 'w', errors='ignore').write(descinc.concom_text(txt))

def generate(name):
    if name in done:
        return True
    done.add(name)
    src = locate(name)
    if src is None:
        sys.stderr.write('SKIP (no source): %s\n' % name)
        return False
    incs = desc_includes(name)
    if incs is None:
        # no desc entry at all: default to the universal bases (production
        # vmake passes the full kernel include context for include-only
        # modules). never include the module itself (would pre-register its
        # own types and defeat forward-declaration emission)
        incs = [b for b in ('gsp00', 'ggg00') if b != name]
    for inc in incs:
        generate(inc)
    con = os.path.join(OUT, name + '.con')
    typ = os.path.join(OUT, name + '.typ')
    hdr = os.path.join(OUT, name + '.h')
    if os.path.exists(hdr):
        return True
    subprocess.run([os.path.join(PGM, 'mfspl'), src, '/dev/null', '/dev/null',
                    os.path.join(OUT, name + '.cod')], check=False)
    subprocess.run([os.path.join(PGM, 'mfcod'), os.path.join(OUT, name + '.cod'),
                    con, typ, '/dev/null', '/dev/null'], check=False)
    cmd = [sys.executable, '-W', 'ignore', PTOC, '-i']
    for inc in incs:
        icon = os.path.join(OUT, inc + '.con')
        ityp = os.path.join(OUT, inc + '.typ')
        if os.path.exists(icon):
            cmd += ['-I', icon]
        if os.path.exists(ityp):
            cmd += ['-I', ityp]
    cmd += [con, typ]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=OUT, env=env)
    if r.returncode != 0 or not os.path.exists(hdr):
        # iterate: resolve missing constants by finding the sibling module
        # that defines them, retrying until no progress (max 3 rounds)
        for round in range(3):
            miss = re.search(r"Constant not declared: '(\w+)'", r.stderr)
            added = False
            if miss:
                for f in os.listdir(OUT):
                    if f.endswith('.con') and re.search(r'\b%s\b' % miss.group(1),
                            open(os.path.join(OUT, f), errors='ignore').read()):
                        inc = f[:-4]
                        if inc != name and inc not in incs:
                            incs = incs + [inc]
                            added = True
                        break
            for base in ('gsp00', 'ggg00'):
                if base != name and base not in incs:
                    incs = incs + [base]
                    added = True
            if not added:
                break
            prolog_incs = list(desc_includes(name) or [])
            if prolog_incs and prolog_incs[0] != 'gsp00':
                pass
            cmd = [sys.executable, '-W', 'ignore', PTOC, '-i']
            for inc in prolog_incs:
                icon = os.path.join(OUT, inc + '.con')
                ityp = os.path.join(OUT, inc + '.typ')
                if os.path.exists(icon):
                    cmd += ['-I', icon]
                if os.path.exists(ityp):
                    cmd += ['-I', ityp]
            for inc in incs:
                if inc in prolog_incs:
                    continue
                icon = os.path.join(OUT, inc + '.con')
                ityp = os.path.join(OUT, inc + '.typ')
                if os.path.exists(icon):
                    cmd += ['-J', icon]
                if os.path.exists(ityp):
                    cmd += ['-J', ityp]
            cmd += ['-o', hdr, con, typ]
            r = subprocess.run(cmd, capture_output=True, text=True, cwd=OUT, env=env)
            if r.returncode == 0 and os.path.exists(hdr):
                break
    if r.returncode != 0 or not os.path.exists(hdr):
        # fallback: some modules embed their C header verbatim in the Code
        # part (old generated output pasted inline); extract it as-is
        cod = os.path.join(OUT, name + '.cod')
        if os.path.exists(cod):
            body = open(cod, encoding='latin-1', errors='replace').read()
            looksLikeC = re.search(r'^\s*#(include|define|if|typedef)', body, re.M)
            if looksLikeC:
                guard = name.upper() + '_H'
                hdrtext = ('/* some common prolog for every module\n */\n\n'
                           '#ifndef %s\n#define %s\n\n' % (guard, guard)
                           + body + '\n#endif\n')
                open(hdr, 'w').write(hdrtext)
                sys.stderr.write('C-EXTRACT %s\n' % name)
                _concom_scrub(hdr)
                return True
        sys.stderr.write('FAIL %s: %s\n' % (name, (r.stderr or r.stdout).strip()[-200:]))
        return False
    _concom_scrub(hdr)
    return True

if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True)
    for name in sys.argv[1:]:
        ok = generate(name)
        print('%-12s %s' % (name, 'OK' if ok else 'FAIL'))
