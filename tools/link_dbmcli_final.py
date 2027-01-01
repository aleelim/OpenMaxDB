#!/usr/bin/env python3
# link_dbmcli_final.py — dbmcli/dbmsrv 终链 v2 (迭代 94).
# 配方: chase 收敛归档 (link_dbmcli.py <target> 先跑) + 显式补缺对象 + shim 三件套.
import os, sys, subprocess, re

target = sys.argv[1] if len(sys.argv) > 1 else 'dbmcli'
ARCH = '/tmp/opencode/arch'
LJ = '/tmp/opencode/linkobj'
VDN = '/tmp/opencode/vdnobj'

# 直链对象 (direct 组 — 真正的 main/入口)
direct_objs = []
direct_list = '/tmp/opencode/%s_direct_objs.txt' % target
if os.path.isfile(direct_list):
    direct_objs = open(direct_list).read().split()

objects = [
    # shims
    LJ + '/_shim_cons_kfn.o',       # sql60kc_msg/sqldbgwrite/vabort/e38_*/eo92Print*/RTESys_AtomicModifyInt8/a101PacketError/e92_*
    LJ + '/_shim_cons_kgs.o',       # kgs 指针
    LJ + '/_shim_cons_bn2.o',       # RTEBuildNumber/XConsBuildNumber/en81_dbname/en88/htons 族
    LJ + '/_shim_dbmsrv_sqlx.o',    # sqlx*/ctrlserv* (dbmsrv 专用, dbmcli 无害)
    # 修复对象
    '/tmp/opencode/veo44_c.o',                                # eo44* 无修饰名 (gcc 版)
    LJ + '/SAPDB_SAPDBCommon_SAPDB_OStream.o',                # SAPDB_Blanks 弱 vtable 强拉
    LJ + '/SAPDB_RunTime_RTE_GetDBRootOfDB.o',
    LJ + '/SAPDB_RunTime_RTE_FileUser.o',                     # 含 RTE_ProcInfo 族
    LJ + '/SAPDB_RunTime_System_RTESys_Time.o',               # RTESys_FillProtocolTimeStamp + CommandPipe 族
    LJ + '/SAPDB_RunTime_System_RTESys_CommandPipe.o',
    LJ + '/en_ven02.o',                                       # sqldattime
    LJ + '/cn_vcn20.o',                                       # cn20* (cservlib 缺失成员)
    LJ + '/cn_vcn10-cli.o' if target == 'dbmcli' else LJ + '/eo_veo42_1.o',
    LJ + '/SAPDB_RunTime_RTE_ActiveDatabase_lzu.o',           # RTE_ActiveDatabase (lzu)
    # vdnobj s 族 (Pascal 源 VDN 转换产物)
    VDN + '/vsp20.o', VDN + '/vsp26.o', VDN + '/vsp40.o', VDN + '/vsp41.o',
    VDN + '/vsp42.o', VDN + '/vsp43.o', VDN + '/vsp44.o', VDN + '/vsp49.o',
    VDN + '/vsp51.o', VDN + '/vsp52.o',
] + direct_objs

archives = [ARCH + '/_chase.a', ARCH + '/SAPDBRTE.a', ARCH + '/cservlib.a',
            ARCH + '/enalib.a', ARCH + '/eoxlib.a', ARCH + '/splib.a',
            ARCH + '/libcpptrace.a', ARCH + '/DBMClient.a', ARCH + '/DBMSrv.a',
            ARCH + '/PacketInterface.a', ARCH + '/zlib.a']
objects = [o for o in objects if os.path.isfile(o)]
out = '/tmp/opencode/' + target
cmd = ['g++', '-o', out] + objects + ['-Wl,--start-group'] + archives + ['-Wl,--end-group'] \
      + ['-Wl,-z,now', '-lpthread', '-lrt', '-lm', '-lcrypt', '-ldl', '-lncurses']
r = subprocess.run(cmd, capture_output=True, text=True, errors='ignore')
undef = sorted(set(re.findall(r'undefined reference to [`\']([^\' ]+)', r.stderr)))
print('link rc=%d undefined=%d' % (r.returncode, len(undef)))
for u in undef[:15]:
    print('  ', u)
if r.returncode != 0 and not undef:
    print('LD tail:', r.stderr[-800:])
if r.returncode == 0:
    print('EXECUTABLE:', out, os.path.getsize(out))
