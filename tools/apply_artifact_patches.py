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
  P5 gkb05.h (genhdr + cc_shadow/kb): tkb05_KernelOid 在 C++ 下是 tgg92_KernelOid,
     但 VDN Pascal 时代它就是 tgg00_OidSpace (两者互换着用), SAP 头的 kb51IsObjTransUsed 也取
     tgg00_OidSpace& → VDN 线按 Pascal 时代的定义 (vkb50/vkb51/vkb52)
  P6 gak68.h (genhdr + cc_shadow/ak): ptoc 把实数字面量拆开 (1.0 E + 38) → (1.0E+38)
     —— 宏被展开的模块才报错 (vak680)
  P12 vsp00c.h / vsp001c.h (genhdr + cc_shadow/sp): 定义体挂 !__cplusplus 守卫
     —— C 兼容头的 char 基类型/tsp1_* struct 与 gsp00.h/vsp001.h 的 C++ 定义冲突
     (pc 族 ~11 模块 × ~16 错); C++ TU 用 gsp00/vsp001 侧, C TU (无 __cplusplus) 不受影响
     —— 守卫在 TU 级 include 序下生效, 幂等 (迭代 77)
"""
import os, re, sys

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
    # P5 tkb05_KernelOid
    old5 = ('#if defined (__cplusplus)\n\ntypedef tgg92_KernelOid            tkb05_KernelOid;\n\n'
            '#else\n\ntypedef tgg00_OidSpace             tkb05_KernelOid;\n\n#endif')
    new5 = ('/* OpenMaxDB: VDN 线按 Pascal 时代的定义 (与 tgg00_OidSpace 互换), 见 REVIVAL P5 */\n'
            'typedef tgg00_OidSpace             tkb05_KernelOid;')
    for p in (os.path.join(GENHDR, 'gkb05.h'), os.path.join(SHADOW, 'kb', 'gkb05.h')):
        if patch_line(p, old5, new5):
            n += 1
            print('  P5 %s: tkb05_KernelOid' % p)
    # P6 gak68.h 实数字面量
    for p in (os.path.join(GENHDR, 'gak68.h'), os.path.join(SHADOW, 'ak', 'gak68.h')):
        for a, b in (('(1.0 E + 38)', '(1.0E+38)'), ('(1.0 E + 18)', '(1.0E+18)')):
            if patch_line(p, a, b + '   /* OpenMaxDB: ptoc 拆开了指数 */'):
                n += 1
    # P7 vak260.h: `typedef struct tsp00_MoveObjPtr tsp00_MoveObjPtr;` 非法 C++
    # (tsp00_MoveObjPtr 已是 gsp00.h 的指针 typedef; B4 再生成时引入, 迭代 65 定型)
    for p in (os.path.join(GENHDR, 'vak260.h'), os.path.join(SHADOW, 'ak', 'vak260.h')):
        if patch_line(p, 'typedef struct tsp00_MoveObjPtr tsp00_MoveObjPtr;',
                      '/* typedef struct tsp00_MoveObjPtr tsp00_MoveObjPtr;   OpenMaxDB P7: gsp00.h 已有指针 typedef, C++ 下非法 */'):
            n += 1
            print('  P7 %s: MoveObjPtr 重复 typedef' % p)
    # P8 SAP 头 guard 缺 #endif (vin56/vut03) + gos00.h 裸 WIN32 include.
    # vin52/vin57 的残缺 guard 故意不修: 泄漏行为在翻译线承重 (有类型靠泄漏可见,
    # 修后 vin52 +8/vin57 +5 错), 它们本来零错误.
    tail_mark = '#endif /* OpenMaxDB P8: SAP guard 缺失 */'
    for mod, sub in (('vin56', 'in'), ('vut03', 'ut')):
        for p in (os.path.join(SRC, sub, mod + '.h'),
                  os.path.join(SHADOW, sub, mod + '.h'),
                  os.path.join(GENHDR, mod + '.h')):
            if os.path.isfile(p):
                txt = open(p, errors='ignore').read()
                if tail_mark not in txt:
                    open(p, 'w', errors='ignore').write(txt.rstrip('\n') + '\n' + tail_mark + '\n')
                    n += 1
                    print('  P8 %s: 补 guard #endif' % p)
    for p in (os.path.join(SRC, 'os', 'gos00.h'),
              os.path.join(SHADOW, 'os', 'gos00.h'),
              os.path.join(GENHDR, 'gos00.h')):
        # 迭代 90: P19 规范块含 P8 注释即视为已打 (P8/P19 同区, 否则互踩)
        already = False
        if os.path.isfile(p):
            already = 'OpenMaxDB P8: Linux 侧无 windows.h' in open(p, errors='ignore').read()
        if not already and patch_line(p, '#include <windows.h>',
                      '#if defined(_WIN32)\n#include <windows.h>\n#endif   /* OpenMaxDB P8: Linux 侧无 windows.h */'):
            n += 1
            print('  P8 %s: windows.h 守卫' % p)
        if patch_line(p, '#include  <process.h>',
                      '#if defined(_WIN32)\n#include  <process.h>\n#endif   /* OpenMaxDB P8: Linux 侧无 process.h */'):
            n += 1
            print('  P8 %s: process.h 守卫' % p)
    # P7 vta02.h 同款: `typedef struct tsp00_MoveObj tsp00_MoveObj;` (gsp00.h 已有 typedef)
    for p in (os.path.join(SRC, 'ta', 'vta02.h'), os.path.join(SHADOW, 'ta', 'vta02.h'),
              os.path.join(GENHDR, 'vta02.h')):
        if patch_line(p, 'typedef struct tsp00_MoveObj tsp00_MoveObj;',
                      '/* typedef struct tsp00_MoveObj tsp00_MoveObj;   OpenMaxDB P7: gsp00.h 已有 typedef, C++ 下非法 */'):
            n += 1
            print('  P7 %s: MoveObj 重复 typedef' % p)
    # P9 hbd06.h: b06dump_bad_page 原型按 VDN 线惯例对齐 (SAP ptocProto 是 C++ 侧
    # const char*/void* 形态; VDN Pascal 调用方传 tsp00_C4/tbd_univ_ptr, 全库唯一
    # include 此头的是 vbd06, 其定义即 tbd_univ_ptr 形态 — 迭代 65 定型)
    p9 = os.path.join(SRC, 'bd', 'hbd06.h')
    for p in (p9, os.path.join(SHADOW, 'bd', 'hbd06.h'), os.path.join(GENHDR, 'hbd06.h')):
        if not os.path.isfile(p):
            continue
        if patch_line(p, 'const char*              file_ext,',
                      'tsp00_C4 &               file_ext,   /* OpenMaxDB P9: VDN 调用方传 tsp00_C4 */'):
            n += 1
            print('  P9 %s: file_ext 形参' % p)
        if patch_line(p, 'void*                    buf_ptr,',
                      'tbd_univ_ptr             buf_ptr,    /* OpenMaxDB P9: VDN 调用方传 tbd_univ_ptr */'):
            n += 1
            print('  P9 %s: buf_ptr 形参' % p)
        txt = open(p, errors='ignore').read()
        if 'tbd_univ_ptr' in txt and '#include "gbd00.h"' not in txt:
            txt = txt.replace('#include "ggg00.h"',
                              '#include "ggg00.h"\n#ifndef GBD00_H\n#include "gbd00.h"\n#endif   /* OpenMaxDB P9: tbd_univ_ptr 定义 */', 1)
            open(p, 'w', errors='ignore').write(txt)
            n += 1
            print('  P9 %s: 补 gbd00.h include' % p)
    # P10 vak10.h (三处副本): `typedef ARRAY_TYPE_MSP00 (tak10_mblock_info,
    # tsp00_MoveObjPtr, 5)` 是 B2 提取形态偏差 — 替换为正确的 ARRAY-of-RECORD
    # typedef (头侧提供字段注册与正确类型; cpp 侧 _type_body 照常跳过 — 迭代 70)
    _p10_old = 'typedef ARRAY_TYPE_MSP00 (         tak10_mblock_info, tsp00_MoveObjPtr, 5);'
    _p10_new = ('typedef struct { tsp00_MoveObjPtr addr; tsp00_Int4 size; tsp00_Int4 len; } '
                'tak10_mblock_info[5];   /* OpenMaxDB P10: 原宏 typedef 丢 RECORD 形态 */')
    _p10_cmt = '/* typedef ARRAY_TYPE_MSP00 (tak10_mblock_info, ...)   OpenMaxDB P10: cpp 的 ARRAY-of-RECORD 正确定义为准 (迭代 70) */'
    for p10 in (os.path.join(GENHDR, 'vak10.h'), os.path.join(SRC, 'ak', 'vak10.h'),
                os.path.join(SHADOW, 'ak', 'vak10.h')):
        if patch_line(p10, _p10_old, _p10_new):
            n += 1
            print('  P10 %s: 替换冲突 typedef' % p10)
        elif os.path.isfile(p10):
            txt = open(p10, errors='ignore').read()
            if _p10_cmt in txt:
                txt = txt.replace(_p10_cmt, _p10_new)
                open(p10, 'w', errors='ignore').write(txt)
                n += 1
                print('  P10 %s: 注释版替换为正确 typedef' % p10)
    # P11 hak10.h (src + cc_shadow): a10IncopyTableInit 原型把 VAR 参数 tableid
    # 标了 const — 与 Pascal 源 (VAR, 非输入型) 和 VDN 定义签名冲突, C++ 下
    # conflicting declaration (迭代 71). 定义侧为准, 去掉 const.
    _p11_old = '    const tgg00_Surrogate  VAR_ARRAY_REF  tableid,\n' \
               '    integer                              colCount);'
    _p11_new = '    tgg00_Surrogate  VAR_ARRAY_REF  tableid,   /* OpenMaxDB P11: VAR 参非 const */\n' \
               '    integer                              colCount);'
    for p11 in (os.path.join(SRC, 'ak', 'hak10.h'), os.path.join(SHADOW, 'ak', 'hak10.h')):
        if patch_line(p11, _p11_old, _p11_new):
            n += 1
            print('  P11 %s: 去 a10IncopyTableInit tableid const' % p11)
    # P12 vsp00c.h / vsp001c.h (genhdr + cc_shadow/sp): 定义体挂 !__cplusplus
    # 守卫 — C 兼容头的 char 基类型 / tsp1_* struct 与 gsp00.h / vsp001.h 的
    # C++ 定义冲突 (pc 族 ~11 模块 × ~16 错, 迭代 77)。C TU 不受影响。
    for p12h in ('vsp00c.h', 'vsp001c.h'):
        for base in (GENHDR, os.path.join(SHADOW, 'sp')):
            p12 = os.path.join(base, p12h)
            if not os.path.isfile(p12):
                continue
            txt = open(p12, errors='ignore').read()
            if 'OpenMaxDB P12' in txt:
                continue  # 已打
            m12 = re.search(r'#define\s+\w+_H\s*\n', txt)
            if not m12:
                print('  MISS guard-line: %s' % p12)
                continue
            ins = m12.end()
            txt = (txt[:ins]
                   + '#if !defined(__cplusplus) /* OpenMaxDB P12: C++ TU 用 gsp00/vsp001 的同名定义 */\n'
                   + txt[ins:].rstrip('\n') + '\n#endif /* OpenMaxDB P12 */\n')
            open(p12, 'w', errors='ignore').write(txt)
            n += 1
            print('  P12 %s: 定义体挂 !__cplusplus 守卫' % p12)
    # P13 Data_Page.cpp (cc_shadow/SAPDB 镜像): SAP C++ 调用方向 P9 后的
    # tsp00_C4& 形参传字面量 FILE_EXT_COR_BD00 — 字面量绑不上引用, 经 C4 临时
    _p13_old = ("    b06dump_bad_page (taskid, 'p', FILE_EXT_COR_BD00, GetPageID(), "
                "const_cast<tbd_nodeptr>(NodePtr()), 1);")
    _p13_new = ("    { tsp00_C4 _p13_ext; _p13_ext.rawAssign(FILE_EXT_COR_BD00); "
                "b06dump_bad_page (taskid, 'p', _p13_ext, GetPageID(), "
                "const_cast<tbd_nodeptr>(NodePtr()), 1); }")
    if patch_line(os.path.join(SHADOW, 'SAPDB', 'DataAccess', 'Data_Page.cpp'),
                  _p13_old, _p13_new):
        n += 1
        print('  P13 Data_Page.cpp: C4 临时传 file_ext')
    # P15 vin19.h (genhdr + cc_shadow/in): SET OF Char 字段的 Char_Enum 全库无定义
    # (ptoc C-EXTRACT 用了幻影枚举) → tsp00_Set<unsigned char, 255, 33> (迭代 81)
    import re as _re15
    for p15 in (os.path.join(GENHDR, 'vin19.h'), os.path.join(SHADOW, 'in', 'vin19.h')):
        if not os.path.isfile(p15):
            continue
        t15 = open(p15, errors='ignore').read()
        if 'OpenMaxDB P15' in t15:
            continue
        t15n = _re15.sub(r'SET_VAR_MSP00 \(\s*(\w+),\s*Char_Enum,\s*255,\s*33\);',
                         r'/* OpenMaxDB P15: Char_Enum 全库无定义 */ tsp00_Set<unsigned char, 255, 33> \1;',
                         t15)
        if t15n != t15:
            open(p15, 'w', errors='ignore').write(t15n)
            n += 1
            print('  P15 %s: SET OF Char 字段 → tsp00_Set<unsigned char>' % p15)
    # P17 vak13.h (genhdr + cc_shadow/ak + src/ak): tak13ext_mapping ARRAY-of-RECORD
    # 被 ptoc00 误生成为指针数组 (同 P10/vak10 模式) → 头侧修正为 struct 数组 (迭代 85)
    _p17_old = 'typedef ARRAY_TYPE_MSP00 (         tak13ext_mapping, tak00_colinfo_ptr, c_max_ext_map);'
    _p17_new = ('typedef struct { tak00_colinfo_ptr em_old_colp; tak00_colinfo_ptr em_new_colp; } '
                'tak13ext_mapping[c_max_ext_map + 1];   /* OpenMaxDB P17: 原宏 typedef 丢 RECORD 形态 (vak13) */')
    for p17 in (os.path.join(GENHDR, 'vak13.h'), os.path.join(SHADOW, 'ak', 'vak13.h'),
                os.path.join(SRC, 'ak', 'vak13.h')):
        if patch_line(p17, _p17_old, _p17_new):
            n += 1
            print('  P17 %s: tak13ext_mapping RECORD 形态修正' % p17)
    # P18 os/gos00k.h: 网络包含 <winsock.h> 无 UNIX 分支 (快照的 os/ 是 Windows 侧头)
    # → Linux 侧换标准 UNIX 网络头 (fd_set/sockaddr/inet; veo15/vos38/vos50k/vos81)
    _p18_old = '#include         <winsock.h>'
    _p18_new = ('#if defined(_WIN32)\n#include         <winsock.h>\n'
                '#else\n#include <sys/types.h>\n#include <sys/socket.h>\n'
                '#include <netinet/in.h>\n#include <arpa/inet.h>\n#include <netdb.h>\n'
                '#include <sys/select.h>\n'
                '#endif   /* OpenMaxDB P18: Linux 侧 UNIX 网络头 */')
    for p18 in (os.path.join(SRC, 'os', 'gos00k.h'), os.path.join(SHADOW, 'os', 'gos00k.h')):
        if patch_line(p18, _p18_old, _p18_new):
            n += 1
            print('  P18 %s: winsock → UNIX 网络头' % p18)
    # P19 os/gos00.h: windows.h 侧类型在 Linux 缺失; P8 守卫掉 windows.h 后
    # DWORD/PVOID/HANDLE/BOOL 等 typedef 落空 (veo15/vos04/vos10u)
    # 迭代 90: 先规范化 windows.h 守卫区 (重复补丁会叠加 #else), 再整体重写
    _CANON = ('#if defined(_WIN32)\n#include <windows.h>\n#else\n'
              '#ifndef _CHAR\n#define _CHAR\n'
              'typedef unsigned char CHAR; /* OpenMaxDB P19: en/gen00.h 同款 */\n'
              '#endif\n'
              'typedef unsigned long DWORD;   /* OpenMaxDB P19: windows.h 替代类型 */\n'
              'typedef void *PVOID;\n'
              'typedef void *HANDLE;\n'
              'typedef int BOOL;\n'
              'typedef int INT;\n'
              '#define MAX_PATH 260\n'
              '#define __cdecl\n'
              '#define _System\n'
              '#define VOID void\n'
              '#ifndef _ULONG\n#define _ULONG\ntypedef unsigned long ULONG; /* OpenMaxDB P19g: gen00.h 同款 */\n#endif\n'
              'typedef unsigned long APIRET;  /* OpenMaxDB P19b: 存活原型需要的 Windows 名 */\n'
              'typedef char *PSZ;\n'
              'typedef char *PCHAR;\n'
              'typedef unsigned long *PULONG;\n'
              'typedef unsigned short *PUSHORT;\n'
              'typedef int *PINT;\n'
              'typedef unsigned char *PUCHAR;\n'
              'typedef void *HKEY;   /* OpenMaxDB P19c: registry/Security opaque 名 */\n'
              'typedef void *PHKEY;\n'
              'typedef void *PSECURITY_ATTRIBUTES;\n'
              'typedef void *PSECURITY_DESCRIPTOR;\n'
              'typedef struct { int nLength; void *lpSecurityDescriptor; int bInheritHandle; } SECURITY_ATTRIBUTES;\n'
              'typedef void **PPVOID;\n'
              'typedef int *PBOOL;\n'
              'typedef void **PHANDLE;\n'
              'typedef void **LPHANDLE;\n'
              'typedef unsigned long *LPDWORD;\n'
              'typedef unsigned long *PDWORD;\n'
              'typedef char *LPSTR;\n'
              'typedef const char *LPCSTR;\n'
              'typedef unsigned short WORD;\n'
              'typedef unsigned short *PWORD;\n'
              'typedef void *LPVOID;  /* OpenMaxDB P19d: 最后一轮 Windows 名 */\n'
              'typedef unsigned long TID;\n'
              'typedef unsigned long PID;\n'
              'typedef char PATHNAME[261];\n'
              'typedef unsigned short USHORT;\n'
              'typedef void *PTOKEN_USER;\n'
              'typedef void *PTOKEN_GROUPS;\n'
              'typedef void *PTOKEN_PRIVILEGES;\n'
              'typedef void *HANDLETABLE;\n'
              'typedef void *LPOVERLAPPED;\n'
              'typedef unsigned long SERVICE_STATUS_HANDLE;\n'
              'typedef void *PTOKEN_DEFAULT_DACL;  /* OpenMaxDB P19e: 收尾 */\n'
              'typedef void *SC_HANDLE;\n'
              'typedef long (*PMSGFUNCTYPE)(char *MessageString);\n'
              'typedef void *FILE_SEGMENT_ELEMENT;\n'
              'typedef short SHORT;\n'
              'typedef void *HEV;\n'
              'typedef char C40C[41];\n'
              'typedef char C8C[9];\n'
              'typedef char C256[256];\n'
              'typedef char C64C[65];\n'
              'typedef void *OVERLAPPED;  /* OpenMaxDB P19f */\n'
              'typedef char IPC_BASE_OBJ_NAME[70];\n'
              'typedef IPC_BASE_OBJ_NAME *PIPC_BASE_OBJ_NAME;\n'
              'typedef void *LPEXCEPTION_POINTERS;\n'
              '#endif   /* OpenMaxDB P8: Linux 侧无 windows.h */')
    _ANCHOR = '#endif   /* OpenMaxDB P8: Linux 侧无 windows.h */'
    for p19 in (os.path.join(SRC, 'os', 'gos00.h'), os.path.join(SHADOW, 'os', 'gos00.h')):
        txt = open(p19, errors='ignore').read() if os.path.isfile(p19) else ''
        if not txt:
            continue
        if txt.count(_ANCHOR) != 1 or txt.count('#include <windows.h>') != 1:
            # 迭代 90: 重复补丁残留 → 定位 windows.h 守卫区整体重写
            i_w = txt.find('#include <windows.h>')
            start = txt.rfind('#if defined(_WIN32)', 0, i_w)
            while txt[:start].endswith('#if defined(_WIN32)\n'):
                start -= len('#if defined(_WIN32)\n')
            ends = [m.end() for m in re.finditer(re.escape(_ANCHOR), txt)]
            txt = txt[:start] + _CANON + txt[ends[-1]:]
            open(p19, 'w', errors='ignore').write(txt)
            print('  P19 %s: windows.h 守卫区规范化重写' % p19)
        elif 'OpenMaxDB P19b' not in txt:
            txt = txt.replace(_ANCHOR, _CANON[len('#if defined(_WIN32)\n#include <windows.h>\n'):], 1)
            open(p19, 'w', errors='ignore').write(txt)
            print('  P19 %s: windows.h 替代类型块补齐' % p19)
    # P20 os/gos00.h: EXCEPTION_RECORD 是 Windows 结构体, Linux 侧无法替代 → 守卫
    for p20 in (os.path.join(SRC, 'os', 'gos00.h'), os.path.join(SHADOW, 'os', 'gos00.h')):
        txt = open(p20, errors='ignore').read() if os.path.isfile(p20) else ''
        if 'OpenMaxDB P20' in txt:
            continue
        if 'EXCEPTION_REC' not in txt:
            continue
        t20 = re.sub(r'typedef +EXCEPTION_RECORD +EXCEPTION_REC;',
                     '#if defined(_WIN32) /* OpenMaxDB P20: Windows 结构体 */\ntypedef EXCEPTION_RECORD EXCEPTION_REC;', txt)
        t20 = re.sub(r'(typedef +EXCEPTION_RECORD +EXCEPTION_REPORT_REC;)',
                     r'\1\n#endif /* OpenMaxDB P20 */', t20)
        if t20 != txt:
            open(p20, 'w', errors='ignore').write(t20)
            n += 1
            print('  P20 %s: EXCEPTION_RECORD 守卫' % p20)
    # P21 os/gos00.h: `typedef CHAR ...` 数组族与 en/gen00.h 的 char 基同名 typedef
    # 冲突 (UNIX 侧 gen00.h 是权威定义) → CHAR 行挂 _WIN32 守卫
    for p21 in (os.path.join(SRC, 'os', 'gos00.h'), os.path.join(SHADOW, 'os', 'gos00.h')):
        txt = open(p21, errors='ignore').read() if os.path.isfile(p21) else ''
        if 'OpenMaxDB P21' in txt or not txt:
            continue
        t21, nsub = re.subn(r'(^typedef CHAR .*$)',
                            '#if defined(_WIN32) /* OpenMaxDB P21: gen00.h 侧 char 基同名 */\n\\1\n#endif /* OpenMaxDB P21 */',
                            txt, flags=re.M)
        if nsub:
            open(p21, 'w', errors='ignore').write(t21)
            n += 1
            print('  P21 %s: %d 行 CHAR typedef 守卫' % (p21, nsub))
    # P22 os/gos00.h: APIRET..PCOMMHANDLE Windows/OS2 块与 gen00.h 的 UINT4/SIGNALFUNCTYPE
    # 冲突 (UNIX 权威在 gen00.h) → 块整体挂 _WIN32 守卫
    for p22 in (os.path.join(SRC, 'os', 'gos00.h'), os.path.join(SHADOW, 'os', 'gos00.h')):
        txt = open(p22, errors='ignore').read() if os.path.isfile(p22) else ''
        if 'OpenMaxDB P22' in txt or not txt:
            continue
        m = re.search(r'(?s)(typedef +DWORD +APIRET;.*?typedef +COMMHANDLE +\*PCOMMHANDLE;)', txt)
        if not m:
            print('  P22 %s: 锚点未找到' % p22)
            continue
        t22 = txt.replace(m.group(1),
                          '#if defined(_WIN32) /* OpenMaxDB P22: Windows/OS2 API 块 */\n'
                          + m.group(1) + '\n#endif /* OpenMaxDB P22 */')
        t22 = t22.replace('typedef unsigned long           UINT4;',
                          '#if defined(_WIN32) /* OpenMaxDB P22: gen00.h BIT64 侧权威 */\n'
                          'typedef unsigned long           UINT4;\n#endif /* OpenMaxDB P22 */', 1)
        open(p22, 'w', errors='ignore').write(t22)
        n += 1
        print('  P22 %s: Windows/OS2 块守卫' % p22)
    # P23 os/gos00k.h: sql57k_pmalloc/pfree Windows 变体原型 (gen57.h 权威) → 守卫
    for p23 in (os.path.join(SRC, 'os', 'gos00k.h'), os.path.join(SHADOW, 'os', 'gos00k.h')):
        txt = open(p23, errors='ignore').read() if os.path.isfile(p23) else ''
        if 'OpenMaxDB P23' in txt or not txt:
            continue
        m = re.search(r'externC LONG +sql57k_pmalloc +\(.*?\);', txt, re.S)
        m2 = re.search(r'externC LONG +sql57k_pfree +\(.*?\);', txt, re.S)
        if not (m and m2):
            print('  P23 %s: 锚点未找到' % p23)
            continue
        blk = ('#if defined(_WIN32) /* OpenMaxDB P23: Windows 变体, gen57.h 权威 */\n'
               + m.group(0) + '\n' + m2.group(0) + '\n#endif /* OpenMaxDB P23 */')
        txt = txt[:m.start()] + blk + txt[m2.end():]
        open(p23, 'w', errors='ignore').write(txt)
        n += 1
        print('  P23 %s: sql57k Windows 原型守卫' % p23)
    # P36 vak16.h (genhdr + cc_shadow/ak + src/ak): ARRAY OF RECORD 被 ptoc00
    # 误生成为 ARRAY OF tsp00_Int2 (P17 同款) — Pascal 真身 4×tsp00_Int2 字段
    _p36_old = 'typedef ARRAY_TYPE_MSP00 (         tak16_colinfo, tsp00_Int2, MAX_COL_PER_TAB_GG00);'
    _p36_new = ('typedef struct { tsp00_Int2 tabno; tsp00_Int2 colno; tsp00_Int2 extno; '
                'tsp00_Int2 exttabno; } tak16_colinfo[(MAX_COL_PER_TAB_GG00) + 1];   '
                '/* OpenMaxDB P36: ptoc00 丢 RECORD 形态 (vak16 a16 视图族) */')
    for p36 in (os.path.join(GENHDR, 'vak16.h'), os.path.join(SHADOW, 'ak', 'vak16.h'),
                os.path.join(SRC, 'ak', 'vak16.h')):
        if patch_line(p36, _p36_old, _p36_new):
            n += 1
            print('  P36 %s: tak16_colinfo RECORD 形态修正' % p36)
    # P37 vak664.h (genhdr + cc_shadow/ak): sli_info 嵌套 ARRAY OF RECORD 被
    # ptoc00 压成 ARRAY OF tsp00_Int4 (P17/P36 同款)
    _p37_old = '    ARRAY_VAR_MSP00 (         sli_info, tsp00_Int4, MAX_COL_PER_TAB_GG00 - 0 + 1);'
    _p37_new = ('    struct { tsp00_Int4 sli_pos; tsp00_Int4 sli_len; } '
                'sli_info[(MAX_COL_PER_TAB_GG00) + 1];   /* OpenMaxDB P37: ptoc00 丢嵌套 RECORD (vak664) */')
    for p37 in (os.path.join(GENHDR, 'vak664.h'), os.path.join(SHADOW, 'ak', 'vak664.h')):
        if patch_line(p37, _p37_old, _p37_new):
            n += 1
            print('  P37 %s: sli_info 嵌套 RECORD 修正' % p37)
    # P42 Kernel_MigrationMatrix.hpp (src 侧): PERSINFO:COMMA_FORMATED 占位
    # 直接落值 — include 走 raw src 头 (路径前缀 include 绕过 cc_shadow 镜像),
    # Kernel_Version(<PERSINFO:...>) 宏展开后 = Kernel_Version(0) = NULL 指针
    # → 静态构造 SIGSEGV (M2 首崩)
    _p42_path = os.path.join(SRC, 'SAPDB', 'KernelCommon', 'Kernel_MigrationMatrix.hpp')
    if os.path.isfile(_p42_path):
        t42 = open(_p42_path, errors='ignore').read()
        if 'PERSINFO:' in t42:
            import re as _re
            t42 = _re.sub(r'<PERSINFO:[^>]*:COMMA_FORMATED>', '7, 5, 0, 0', t42)
            t42 = _re.sub(r'<PERSINFO:[^>]+>', '0', t42)
            open(_p42_path, 'w', errors='ignore').write(t42)
            n += 1
            print('  P42 %s: PERSINFO 占位落值' % _p42_path)
    print('applied %d patches' % n)

if __name__ == '__main__':
    main()
