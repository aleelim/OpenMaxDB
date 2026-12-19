#!/usr/bin/env python3
# link_dbmcli.py — assemble dbmcli from the resolved spec: map modules to .o
# (compile missing ones via descinc with their desc defines), then link.
import os, re, subprocess, sys, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import descinc

def obj_for(relpath):
    if relpath.startswith('SAPDB/'):
        cand = os.path.join(descinc.OBJ_SAPDB, os.path.basename(relpath)[:-4] + '.o')
        return cand if os.path.isfile(cand) else None
    cand = os.path.join(descinc.OBJ_LEGACY, relpath.replace('/', '_')[:-4] + '.o')
    return cand if os.path.isfile(cand) else None

def main():
    spec = json.load(open('/tmp/opencode/dbmcli_resolved.json'))
    have_obj, need_build = [], []
    for tok, info in spec['modules'].items():
        rel = info.get('src')
        if not rel:
            continue
        o = obj_for(rel)
        if o:
            have_obj.append(o)
        else:
            need_build.append(rel)
    print(f'modules={len(spec["modules"])} with_o={len(have_obj)} to_compile={len(need_build)}')
    built_ok, build_fail = 0, []
    for rel in need_build:
        o, err = descinc.compile_tu(rel)
        if o:
            have_obj.append(o); built_ok += 1
        else:
            build_fail.append((rel, err))
    print(f'built_ok={built_ok} build_fail={len(build_fail)}')
    for rel, err in build_fail[:12]:
        fm = re.search(r'error: (.+)', err)
        print('  FAIL', rel, ':', (fm.group(1)[:80] if fm else 'rc!=0'))
    r = subprocess.run(['g++', '-o', '/tmp/opencode/dbmcli'] + sorted(set(have_obj)) +
                       spec['syslibs'] + ['-lpthread', '-lrt', '-lm'],
                       capture_output=True, text=True, errors='ignore')
    undef = sorted(set(re.findall(r'undefined reference to [`\']([^\' ]+)', r.stderr)))
    print('link rc:', r.returncode, 'undefined refs:', len(undef))
    json.dump({'undefined': undef, 'build_fail': [s for s, e in build_fail]},
              open('/tmp/opencode/dbmcli_link_report.json', 'w'), indent=1)
    for u in undef[:40]:
        print('  ', u)
    if r.returncode != 0 and not undef:
        print(r.stderr[:800])

main()
