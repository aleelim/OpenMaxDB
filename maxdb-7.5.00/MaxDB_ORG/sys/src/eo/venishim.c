/*  OpenMaxDB P28: SAP NI 层 (nixx) 的 socket shim — v2 (迭代 90).
    快照缺 NI 库源码 (sap/nixx.h 仅声明), kernel 的 veo40.c (spec) 引用
    Ni* + sapuc 转换 (A7sToUcs/strlenU16/UcnToA7n) + CTrc (CTrcInit/ErrTrace/tf).
    veo40.c 自带 SAPwithUNICODE → SAP_UC=unsigned short (saptypeb.h), 本 TU
    同链同型: 直接 include sap/700 头, 原型即 ABI.
    SAP NI handle 本就承载 fd (NiHdlToSock 即证) → shim handle==fd.
    实现: 真实 BSD socket; 错误码取 nixx.h (NIECONN_BROKEN 等). */
#define SAPwithUNICODE
#define SAPonLIN
#include "gsp00.h"   /* externC/SAPDB 基础宏先于 sap 头 (veo40 同序) */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <poll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#include "sap/700/saptype.h"    /* nocheck */
#include "sap/700/saptypeb.h"   /* nocheck */
#include "sap/700/saptypec.h"   /* nocheck */
#include "sap/700/sapuc.h"      /* nocheck */
#include "sap/700/err.h"        /* nocheck */
#include "sap/700/nixx.h"       /* nocheck */
#include "sap/700/dptrace.h"    /* nocheck */

/* --- NI 库全局: NI trace 文件句柄 (veo40.c 直接赋值) ------------------ */
FILE *tf = NULL;

/* --- sapuc 转换 (sapuc2.h 声明, lib 缺源) ---------------------------- */
size_t strlenU16 (const SAP_UTF16 *s)
{
    size_t n = 0;
    if (s) while (s[n]) ++n;
    return n;
}

void A7sToUcs (SAP_UC *uc_dst, const SAP_A7 *a7_src)
{
    if (!uc_dst || !a7_src) return;
    while (*a7_src) *uc_dst++ = (SAP_UC)(unsigned char)*a7_src++;
    *uc_dst = 0;
}

void UcnToA7n (SAP_A7 *a7_dst, const SAP_UC *uc_src, const int noof_char)
{
    int i;
    if (!a7_dst || !uc_src) return;
    for (i = 0; i < noof_char; ++i)
        a7_dst[i] = (SAP_A7)(uc_src[i] & 0x00FF);
}

/* --- CTrc (dptrace.h) — NI trace, 深度可选, M1 只需可链接 ------------- */
FILE *CTrcInit (const SAP_UC *name, SAP_RAW mode, int level)
{
    char aname[256];
    SAP_INT i, n;
    (void)mode; (void)level;
    if (!name) return NULL;
    n = strlenU16 (name);
    if (n > (SAP_INT)sizeof(aname) - 1) n = (SAP_INT)sizeof(aname) - 1;
    for (i = 0; i < n; ++i) aname[i] = (char)(name[i] & 0x00FF);
    aname[n] = '\0';
    return fopen (aname, "a");
}

SAPRETURN ErrTrace (FILE *fp)
{
    if (fp) (void)fflush (fp);
    return SAP_O_K;
}

/* --- NI 内部: UCS2 服务名 → 端口 ------------------------------------- */
static int ni_port_of (const SAP_UC *name)
{
    char aname[64];
    SAP_INT i, n;
    int port;
    struct servent *se;
    if (!name) return -1;
    n = strlenU16 (name);
    if (n > (SAP_INT)sizeof(aname) - 1) n = (SAP_INT)sizeof(aname) - 1;
    for (i = 0; i < n; ++i) aname[i] = (char)(name[i] & 0x00FF);
    aname[n] = '\0';
    port = atoi (aname);
    if (port > 0) return port;
    se = getservbyname (aname, "tcp");
    if (se) return ntohs (se->s_port);
    return -1;
}

static void ni_fill_nodeaddr (NI_NODEADDR *p, unsigned int ip)
{
    p->addr[0] = (SAP_RAW)(ip >> 24);
    p->addr[1] = (SAP_RAW)(ip >> 16);
    p->addr[2] = (SAP_RAW)(ip >> 8);
    p->addr[3] = (SAP_RAW)(ip);
}

/* --- init/exit ------------------------------------------------------- */
SAPRETURN NiInit (void)  { return SAP_O_K; }
SAPRETURN NiExit (void)  { return SAP_O_K; }

SAPRETURN NiHdlToSock (NI_HDL handle, int *sock)
{
    if (handle < 0 || !sock) return NIEINVAL;
    *sock = handle;
    return SAP_O_K;
}

SAPRETURN NiCloseHandle (NI_HDL handle)
{
    if (handle < 0) return NIEINVAL;
    (void)close (handle);
    return SAP_O_K;
}

SAPRETURN NiPeek (NI_HDL handle, SAP_INT timeout)
{
    struct pollfd p;
    int rc;
    if (handle < 0) return NIEINVAL;
    p.fd = handle;
    p.events = POLLIN;
    rc = poll (&p, 1, timeout < 0 ? -1 : timeout);
    if (rc < 0)  return NIECONN_BROKEN;
    if (rc == 0) return NIECONN_REFUSED;
    if (p.revents & (POLLHUP | POLLERR)) return NIECONN_BROKEN;
    return SAP_O_K;
}

SAPRETURN NiRawWrite (NI_HDL handle, const void *pData, SAP_INT dataLen,
                      SAP_INT timeout, SAP_INT *pWritten)
{
    ssize_t n;
    (void)timeout;
    if (handle < 0 || !pData || !pWritten) return NIEINVAL;
    n = write (handle, pData, (size_t)dataLen);
    if (n < 0) return (errno == EPIPE) ? NIECONN_BROKEN : NIECONN_REFUSED;
    *pWritten = (SAP_INT)n;
    return SAP_O_K;
}

SAPRETURN NiRawRead (NI_HDL handle, void *buf, SAP_INT maxlen, SAP_INT timeout,
                     SAP_INT *readlen)
{
    ssize_t n;
    if (handle < 0 || !buf || !readlen) return NIEINVAL;
    if (timeout != NI_BLOCK) {
        SAPRETURN rc = NiPeek (handle, timeout);
        if (rc != SAP_O_K) return rc;
    }
    n = read (handle, buf, (size_t)maxlen);
    if (n <= 0) return NIECONN_BROKEN;
    *readlen = (SAP_INT)n;
    return SAP_O_K;
}

SAPRETURN NiServerHandle (const SAP_UC *pServName, NI_HDL *pHandle)
{
    int s, port, one = 1;
    struct sockaddr_in sa;
    if (!pServName || !pHandle) return NIEINVAL;
    port = ni_port_of (pServName);
    if (port <= 0) return NIEINVAL;
    s = socket (AF_INET, SOCK_STREAM, 0);
    if (s < 0) return NIECONN_REFUSED;
    (void)setsockopt (s, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    memset (&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl (INADDR_ANY);
    sa.sin_port = htons ((unsigned short)port);
    if (bind (s, (struct sockaddr *)&sa, sizeof(sa)) < 0 ||
        listen (s, 16) < 0) {
        (void)close (s);
        return NIECONN_REFUSED;
    }
    *pHandle = s;
    return SAP_O_K;
}

SAPRETURN NiAcceptEx (NI_HDL inHandle, SAP_INT timeout, NI_HDL *pOutHandle,
                      NI_NODEADDR *pPeerAddr, SAP_USHORT *pPeerServNo)
{
    struct pollfd p;
    struct sockaddr_in pa;
    socklen_t palen = sizeof(pa);
    int s;
    if (inHandle < 0 || !pOutHandle) return NIEINVAL;
    p.fd = inHandle;
    p.events = POLLIN;
    if (poll (&p, 1, timeout < 0 ? -1 : timeout) != 1) return NIECONN_REFUSED;
    s = accept (inHandle, (struct sockaddr *)&pa, &palen);
    if (s < 0) return NIECONN_REFUSED;
    *pOutHandle = s;
    if (pPeerAddr)
        ni_fill_nodeaddr (pPeerAddr, ntohl (pa.sin_addr.s_addr));
    if (pPeerServNo) *pPeerServNo = ntohs (pa.sin_port);
    return SAP_O_K;
}

SAPRETURN NiRawHandle (const SAP_UC *pHostName, const SAP_UC *pServName,
                       SAP_INT timeout, NI_HDL *pHandle)
{
    char host[256];
    SAP_INT i, hn;
    int s, port;
    struct sockaddr_in sa;
    struct hostent *he;
    if (!pHostName || !pServName || !pHandle) return NIEINVAL;
    hn = strlenU16 (pHostName);
    if (hn > (SAP_INT)sizeof(host) - 1) hn = (SAP_INT)sizeof(host) - 1;
    for (i = 0; i < hn; ++i) host[i] = (char)(pHostName[i] & 0x00FF);
    host[hn] = '\0';
    port = ni_port_of (pServName);
    if (port <= 0) return NIEINVAL;
    he = gethostbyname (host);
    memset (&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    if (he && he->h_addrtype == AF_INET)
        memcpy (&sa.sin_addr, he->h_addr_list[0], sizeof(struct in_addr));
    else {
        in_addr_t a = inet_addr (host);
        if (a == (in_addr_t)-1) return NIECONN_REFUSED;
        sa.sin_addr.s_addr = a;
    }
    s = socket (AF_INET, SOCK_STREAM, 0);
    if (s < 0) return NIECONN_REFUSED;
    sa.sin_port = htons ((unsigned short)port);
    if (connect (s, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
        (void)close (s);
        return NIECONN_REFUSED;
    }
    (void)timeout;
    *pHandle = s;
    return SAP_O_K;
}

/* --- 地址/名助手 (返回 SAP_UC 静态缓冲) ------------------------------ */
static SAP_UC ni_name_buf[256];
static SAP_UC ni_addr_buf[32];

SAP_UC *NiAddrToHost (const NI_NODEADDR *pNodeAddr)
{
    struct in_addr a;
    struct hostent *he;
    SAP_INT i;
    unsigned int ip;
    if (!pNodeAddr) return NULL;
    ip = ((unsigned int)pNodeAddr->addr[0] << 24) | ((unsigned int)pNodeAddr->addr[1] << 16) |
         ((unsigned int)pNodeAddr->addr[2] << 8)  |  (unsigned int)pNodeAddr->addr[3];
    a.s_addr = htonl (ip);
    he = gethostbyaddr (&a, sizeof(a), AF_INET);
    if (he && he->h_name) {
        for (i = 0; he->h_name[i] && i < 255; ++i)
            ni_name_buf[i] = (SAP_UC)(unsigned char)he->h_name[i];
        ni_name_buf[i] = 0;
        return ni_name_buf;
    }
    return NULL;
}

const SAP_UC *NiAddrToStrStatic (const NI_NODEADDR *pNodeAddr, SAP_BOOL useIPv4Format)
{
    unsigned int ip;
    char abuf[20];
    SAP_INT i;
    (void)useIPv4Format;
    if (!pNodeAddr) return NULL;
    ip = ((unsigned int)pNodeAddr->addr[0] << 24) | ((unsigned int)pNodeAddr->addr[1] << 16) |
         ((unsigned int)pNodeAddr->addr[2] << 8)  |  (unsigned int)pNodeAddr->addr[3];
    snprintf (abuf, sizeof(abuf), "%u.%u.%u.%u",
              (ip >> 24) & 255, (ip >> 16) & 255, (ip >> 8) & 255, ip & 255);
    for (i = 0; abuf[i]; ++i)
        ni_addr_buf[i] = (SAP_UC)(unsigned char)abuf[i];
    ni_addr_buf[i] = 0;
    return ni_addr_buf;
}

/* --- P28b: Saprouter 路由串解析 (geo401.h 原型, 实现 TU veo401 缺席) ----
   路由串格式: /H<host>/S<service>/W<password> (可多级中转);
   目标 DB 节点 = 最后一个 /H 段。 */
static const char *ni_route_last_seg (const char *s, const char tag)
{
    const char *last = NULL;
    if (!s) return NULL;
    while ((s = strchr (s, '/')) != NULL) {
        if (s[1] == tag)
            last = s;
        ++s;
    }
    return last;
}

int eo40NiIsSaprouterSring (char *StrToCheck)
{
    return (StrToCheck != NULL && strncmp (StrToCheck, "/H", 2) == 0);
}

int eo40NiExtractDBNodeFromSaprouterSring (char *SaprouterString, tsp00_NodeIdc VAR_ARRAY_REF ServerNode)
{
    const char *seg, *p;
    size_t n;
    if (!SaprouterString || !ServerNode) return 0;
    memset (ServerNode, 0, sizeof(tsp00_NodeIdc) + 1);
    seg = ni_route_last_seg (SaprouterString, 'H');
    if (!seg) return 0;
    p = seg + 2;                                  /* 跳过 "/H" */
    while (*p == ' ') ++p;
    n = 0;
    while (p[n] && p[n] != '/' && p[n] != ' ') ++n;
    if (n == 0) return 0;
    if (n > sizeof(tsp00_NodeIdc) - 1) n = sizeof(tsp00_NodeIdc) - 1;
    memcpy (ServerNode, p, n);
    return 1;
}

int eo40NiExtractServiceFromSaprouterSring (char *SaprouterString, unsigned short *Service)
{
    const char *seg, *p;
    char sname[64];
    size_t n;
    struct servent *se;
    if (!SaprouterString || !Service) return 0;
    seg = ni_route_last_seg (SaprouterString, 'S');
    if (!seg) return 0;
    p = seg + 2;
    while (*p == ' ') ++p;
    n = 0;
    while (p[n] && p[n] != '/' && p[n] != ' ') ++n;
    if (n == 0 || n >= sizeof(sname)) return 0;
    memcpy (sname, p, n);
    sname[n] = '\0';
    *Service = (unsigned short)atoi (sname);
    if (*Service == 0) {
        se = getservbyname (sname, "tcp");
        if (se) *Service = ntohs (se->s_port);
    }
    return 1;
}
