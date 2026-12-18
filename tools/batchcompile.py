#!/usr/bin/env python3
# batchcompile.py — B4 driver: compile every .cpp listed in desc/SAPDB/*.com
# with the 2006-define profile, report clean/error per TU.
import os, re, subprocess, sys, json

SRC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src'
DESC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/desc'

# include dirs: src root + SAPDB + every SAPDB submodule dir + two-letter dirs
incdirs = ['-I' + SRC, '-I' + os.path.join(SRC, 'SAPDB')]
for sub in sorted(os.listdir(os.path.join(SRC, 'SAPDB'))):
    p = os.path.join(SRC, 'SAPDB', sub)
    if os.path.isdir(p):
        incdirs.append('-I' + p)
for d in sorted(os.listdir(SRC)):
    p = os.path.join(SRC, d)
    if os.path.isdir(p) and len(d) <= 3 and d.islower():
        incdirs.append('-I' + p)

BASE = ['g++', '-fsyntax-only', '-std=c++03', '-fpermissive', '-w'] + incdirs + [
    '-DREL30', '-DLINUX', '-DX86_64', '-DSAG', '-DBIT64',
    '-DASSERTION_FAST_CODE', '-DKERNEL', '-DSOCKETS', '-DUSE_KGS']

# build scope: exclude liveCache/OMS (needs IDL-generated headers, deferred
# per REVIVAL.md) and Windows-only modules
EXCLUDE_DIRS = ('/Oms/', '/LVCSimulator/', '/Studio/')
EXCLUDE_PREFIX = ('LVCSim', 'Studio', 'Oms_', 'OMS_', 'RTE_NTService')

findex = {}
for root, dirs, files in os.walk(os.path.join(SRC, 'SAPDB')):
    for f in files:
        findex[f] = os.path.join(root, f)

# gather TU list from desc/SAPDB/*.com entries ending in .cpp
tus = []
for f in os.listdir(DESC + '/SAPDB'):
    if not f.endswith('.com'):
        continue
    for line in open(os.path.join(DESC, 'SAPDB', f), errors='ignore'):
        m = re.match(r'^([\w.-]+\.cpp)\b', line)
        if m:
            name = m.group(1)
            path = findex.get(name, '') if findex else ''
            if any(x in path for x in EXCLUDE_DIRS) or name.startswith(EXCLUDE_PREFIX):
                continue
            tus.append(name)
tus = sorted(set(tus))
print('TU count from desc:', len(tus))

limit = int(sys.argv[1]) if len(sys.argv) > 1 else len(tus)
clean, errs = [], {}
for t in tus[:limit]:
    path = findex.get(t)
    if path is None:
        errs.setdefault('MISSING', []).append(t)
        continue
    r = subprocess.run(BASE + [path], capture_output=True, text=True)
    n = r.stderr.count('error:')
    if r.returncode == 0 and n == 0:
        clean.append(t)
    else:
        first = re.search(r'([\w./-]+:\d+):\d*: error: (.*)', r.stderr)
        key = (first.group(2)[:70] if first else r.stderr.strip()[-70:]) 
        errs.setdefault(key, []).append(t)
print('clean=%d error-tus=%d' % (len(clean), sum(len(v) for k, v in errs.items() if k != 'MISSING')))
for k, v in sorted(errs.items(), key=lambda kv: -len(kv[1]))[:15]:
    print('%3d x %s  e.g. %s' % (len(v), k, v[0]))
json.dump({'clean': clean, 'errs': {k: v for k, v in errs.items()}},
          open('/tmp/opencode/b4_report.json', 'w'), indent=1)
