/*  OpenMaxDB P27: COM GUID 定义 TU (uuid.lib 等价物) + sql38 COM 桩.
    Windows 侧 GUID 值在 uuid.lib/VDCOM (ven38a.h i386 asm); Linux 侧
    系统无 COM — iid 取标准 COM 值, liveCache 两个取 LVC_Dispatcher.hpp,
    sql38 入口返回失败码 (LVC 调用方按 <0 走错误路径, RC_DISPADDR_FAILED=-1). */
#include "gsp00.h"
#include "Oms/OMS_Defines.h"

extern "C" {

const IID GUID_NULL         = {0x00000000, 0x0000, 0x0000, {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}};
const IID IID_IUnknown      = {0x00000000, 0x0000, 0x0000, {0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}};
const IID IID_IClassFactory = {0x00000001, 0x0000, 0x0000, {0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}};
/* LVC_Dispatcher.hpp 侧的 liveCache iid (无先验声明 → 需显式 extern 保外链) */
extern const IID IID_IliveCacheSink = {0x8580E621, 0x243F, 0x11d1, {0xB5,0xA1,0xAC,0x7F,0x01,0x06,0x8C,0x36}};
extern const IID IID_IliveCacheSpec = {0x0D4BFA71, 0x5A99, 0x11D1, {0xA9,0x43,0x00,0xA0,0xC9,0x43,0x11,0xA5}};

/* heo38.h: Windows COM 类对象获取 — Linux 内核无 COM → 永远失败 */
long sql38CoGetClassObject (CLSID *rclsid, REFIID riid, LPVOID FAR *ppv)
{
    (void)rclsid; (void)riid; (void)ppv;
    return -1;
}

/* ven38a.h: VDCOM 远程调用 (i386 asm) — Linux 侧不支持 → 永远失败 */
long sql38aVdcomCall (void *lpIUnknown, void *pProc, void *pBufAddr, long BufLen, void *ppOut)
{
    (void)lpIUnknown; (void)pProc; (void)pBufAddr; (void)BufLen; (void)ppOut;
    return -1;
}

} /* extern "C" */
