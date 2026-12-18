#!/usr/bin/env python3
# smokecompile.py — B1/B2 iteration driver:
# compile a TU, resolve missing headers (generate via genheader.py or add -I), repeat.
import os, re, subprocess, sys

SRC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys'
GEN = '/tmp/opencode/genhdr'
DEFINES = ['-DASSERTION_FAST_CODE', '-DKERNEL', '-DSOCKETS']
TARGET = sys.argv[1] if len(sys.argv) > 1 else 'SAPDB/Logging/Log_ActionInsDelRec.cpp'
MAXROUND = int(sys.argv[2]) if len(sys.argv) > 2 else 12

incdirs = set(['.', 'SAPDB', 'sp', 'gg', 'eo', 'KernelCommon', GEN])
seen_missing = set()
def module_dirs():
    # every sys/src/<module> dir as -I (matches imf include model)
    for d in sorted(os.listdir(SRC + '/src')):
        p = os.path.join(SRC + '/src', d)
        if os.path.isdir(p):
            incdirs.add(p)

module_dirs()

def fatal_missing(text):
    out = []
    for m in re.finditer(r'fatal error: ([\w./]+\.h): No such file or directory', text):
        out.append(m.group(1))
    return out

for rnd in range(MAXROUND):
    cmd = ['g++', '-fsyntax-only', '-std=c++03', '-w'] + DEFINES
    for d in sorted(incdirs):
        cmd += ['-I' + (d if d.startswith('/') else os.path.join(SRC, d))]
    cmd.append(os.path.join(SRC, 'src', TARGET))
    r = subprocess.run(cmd, capture_output=True, text=True)
    missing = fatal_missing(r.stderr)
    if not missing and 'fatal error' not in r.stderr:
        print('ROUND %d: CLEAN (rc=%d)' % (rnd, r.returncode))
        if r.returncode != 0:
            print(r.stderr[-2000:])
        sys.exit(r.returncode)
    for h in missing:
        seen_missing.add(h)
        base = h[:-2]
        gensrc = os.path.join(SRC, 'src')
        has_source = False
        for root, dirs, files in os.walk(gensrc):
            if base in files:
                has_source = True
                break
        if has_source:
            print('ROUND %d: generate %s' % (rnd, h))
            subprocess.run(['python3', '/work/maxdb/tools/genheader.py', base],
                           capture_output=True, text=True)
        else:
            # locate real header in tree, add its dir
            for root, dirs, files in os.walk(gensrc):
                if h in files:
                    incdirs.add(root)
                    print('ROUND %d: -I %s' % (rnd, root))
                    break
    else:
        continue
print('gave up after %d rounds; last errors:' % MAXROUND)
print(r.stderr[-3000:])
sys.exit(1)
