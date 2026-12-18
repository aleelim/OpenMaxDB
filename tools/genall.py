#!/usr/bin/env python3
import sys, os
sys.path.insert(0, '/work/maxdb/tools')
import genheader

mods = [l.strip() for l in open('/tmp/opencode/vdn_modules.txt') if l.strip()]
ok, fail = [], []
for i, m in enumerate(mods):
    try:
        if genheader.generate(m):
            ok.append(m)
        else:
            fail.append(m)
    except Exception as e:
        fail.append(m)
        sys.stderr.write('EXC %s: %s\n' % (m, str(e)[:100]))
    if (i + 1) % 50 == 0:
        sys.stderr.write('progress %d/%d ok=%d fail=%d\n' % (i + 1, len(mods), len(ok), len(fail)))
open('/tmp/opencode/genhdr_report.txt', 'w').write(
    'OK=%d FAIL=%d\n\nFAILED:\n%s\n' % (len(ok), len(fail), '\n'.join(fail)))
print('DONE ok=%d fail=%d' % (len(ok), len(fail)))
