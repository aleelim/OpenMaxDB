#!/usr/bin/env python3
"""OpenMaxDB: 构建工件补丁重放 (genheader/genhdr 重生成后一键重打).

SAP 头里的 Pascal 内建/死宏在 C++ 翻译线无定义; genheader.py 重生成
genhdr/*.h 后需重放本脚本. 幂等: 已打补丁的文件跳过.

补丁清单 (依据见 REVIVAL.md 迭代 49/51/53):
  P1 ggg00.h (genhdr + cc_shadow/gg): ci2/4/6/8_gg00 宏注释
     —— asPasStr 在 SAP ggg90.h 已被注释, 宏是死代码; 原字段名直用
  P2 ggg07.h (src/gg + genhdr + cc_shadow/gg): VARKEY_GG07 chr(255) → '\377'
     —— chr 是 Pascal 内建, C 侧无定义 (vak723)
  P3 genhdr/vsp001cc.h: C 侧 concom 镜像 shim (pc 族 include 链需要)
  P4 vak27.h (genhdr + cc_shadow/ak): 变体记录 tak27_vdesc_scan_record 的 CASE 选择子
     sc_reason —— ptoc 丢弃了带名选择子 (全库唯一一例), 源码有 CASE scan_record.sc_reason OF
"""
import os, sys

GENHDR = '/tmp/opencode/genhdr'
SHADOW = '/tmp/opencode/cc_shadow'
SRC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src'

def patch_line(path, old, new, must=False):
    if not os.path.isfile(path):
        if must:
            print('  MISS (no file): %s' % path)
        return False
    txt = open(path, errors='ignore').read()
    if new in txt:
        return False  # 已打
    if old not in txt:
        print('  already-patched or absent: %s' % path)
        return False
    open(path, 'w', errors='ignore').write(txt.replace(old, new))
    return True

def main():
    n = 0
    # P1 ci*_gg00 宏
    for base in (GENHDR, os.path.join(SHADOW, 'gg')):
        p = os.path.join(base, 'ggg00.h')
        for ci in ('ci2', 'ci4', 'ci6', 'ci8'):
            old = '     #define %s_gg00    asPasStr ()' % ci
            new = '     // #define %s_gg00    asPasStr ()' % ci
            if patch_line(p, old, new):
                n += 1
                print('  P1 %s: %s_gg00 注释' % (p, ci))
    # P2 VARKEY_GG07
    for p in (os.path.join(SRC, 'gg', 'ggg07.h'),
              os.path.join(GENHDR, 'ggg07.h'),
              os.path.join(SHADOW, 'gg', 'ggg07.h')):
        if patch_line(p, '#define VARKEY_GG07                    (chr ( 255 ))',
                      "#define VARKEY_GG07                    '\\377'   /* OpenMaxDB: chr() Pascal 内建 (vak723) */"):
            n += 1
            print('  P2 %s: VARKEY_GG07' % p)
    # P3 vsp001cc.h shim
    shim = os.path.join(GENHDR, 'vsp001cc.h')
    if not os.path.isfile(shim):
        open(shim, 'w').write(
            '#ifndef VSP001CC_H\n#define VSP001CC_H\n'
            '/* C-side concom mirror of vsp001c (pc 族 include 链需要) */\n'
            '#include "vsp001c.h"\n#endif\n')
        n += 1
        print('  P3 %s: shim 创建' % shim)
    # P4 vak27 变体记录选择子
    for p in (os.path.join(GENHDR, 'vak27.h'), os.path.join(SHADOW, 'ak', 'vak27.h')):
        if patch_line(p, 'typedef struct                     tak27_vdesc_scan_record\n{\n    union\n',
                      'typedef struct                     tak27_vdesc_scan_record\n{\n'
                      '    tak27_vdesc_sc_reason sc_reason_F;   /* OpenMaxDB: CASE 选择子 (ptoc 丢弃) */\n'
                      '    union\n'):
            n += 1
            print('  P4 %s: sc_reason 字段' % p)
        if patch_line(p, '    /* accessor functions */\n    integer            &sc_index               ()',
                      '    /* accessor functions */\n'
                      '    tak27_vdesc_sc_reason &sc_reason ()  { return this->sc_reason_F; };\n'
                      '    integer            &sc_index               ()'):
            n += 1
    print('applied %d patches' % n)

if __name__ == '__main__':
    main()
