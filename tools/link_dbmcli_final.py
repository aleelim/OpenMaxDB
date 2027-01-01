#!/usr/bin/env python3
# link_dbmcli_final.py — dbmcli/dbmsrv 终链 (迭代 94): chase 归档 + 直链对象 + shim 集.
# 用法: link_dbmcli_final.py <dbmcli|dbmsrv>
# chase (link_dbmcli.py <target>) 需先跑一次以产出 /tmp/opencode/arch/*.a 与 linkobj 对象.
import os, sys, subprocess
target = sys.argv[1] if len(sys.argv) > 1 else 'dbmcli'
ARCH = '/tmp/opencode/arch'
LJ = '/tmp/opencode/linkobj'
VDN = '/tmp/opencode/vdnobj'

# 直链对象: shims + cons 修复对象 + 入口/direct 组
direct_objs = []
direct_list = os.path.join('/tmp/opencode', '%s_direct_objs.txt' % target)
if os.path.isfile(direct_list):
    direct_objs += open(direct_list).read().split()

objects = [
    LJ + '/_shim_cons_kfn.o',
    LJ + '/_shim_cons_kgs.o',
    LJ + '/_shim_cons_bn2.o',
    '/tmp/opencode/veo44_c.o',                       # eo44* 无修饰名 (gcc)
    LJ + '/SAPDB_SAPDBCommon_SAPDB_OStream.o',       # SAPDB_Blanks 弱 vtable 强拉
    LJ + '/SAPDB_RunTime_RTE_GetDBRootOfDB.o',
    LJ + '/SAPDB_RunTime_RTE_FileUser.o',            # 含 RTE_ProcInfo 族
    VDN + '/vsp20.o', VDN + '/vsp26.o', VDN + '/vsp40.o', VDN + '/vsp41.o',
    VDN + '/vsp42.o', VDN + '/vsp43.o', VDN + '/vsp44.o', VDN + '/vsp49.o',
    VDN + '/vsp51.o', VDN + '/vsp52.o',
] + direct_objs

archives = [ARCH + '/_chase.a', ARCH + '/SAPDBRTE.a', ARCH + '/cservlib.a',
            ARCH + '/enalib.a', ARCH + '/eoxlib.a', ARCH + '/splib.a',
            ARCH + '/libcpptrace.a', ARCH + '/DBMClient.a', ARCH + '/DBMSrv.a',
            ARCH + '/PacketInterface.a', ARCH + '/zlib.a']
out = '/tmp/opencode/' + target
cmd = ['g++', '-o', out] + objects + ['-Wl,--start-group'] + archives + ['-Wl,--end-group'] \
      + ['-Wl,-z,now', '-lpthread', '-lrt', '-lm', '-lcrypt', '-ldl', '-lncurses']
r = subprocess.run(cmd, capture_output=True, text=True, errors='ignore')
import re
undef = sorted(set(re.findall(r'undefined reference to [`\']([^\' ]+)', r.stderr)))
print('link rc=%d undefined=%d' % (r.returncode, len(undef)))
for u in undef[:15]:
    print('  ', u)
if r.returncode == 0:
    print('EXECUTABLE:', out, os.path.getsize(out))
