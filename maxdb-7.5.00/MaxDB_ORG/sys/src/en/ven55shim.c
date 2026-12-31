/*  OpenMaxDB P32: ukp/semaphore 通讯数据 + vbegexcl 公共入口 shim.
    semsnd/semrcv = gen50.h `#ifdef strings` 的 struct sembuf 全局 (ven54/ven81
    以 extern 引用; ven50 的 g++ 侧无 strings → 无人定义);
    vbegexcl = 地区互斥公共入口 — ven55.c 只提供 vbegexcl_func_ptr 派发指针与
    静态实现体, 公共包装缺席 → 经函数指针转发 (与 e55_init_vbegexcl_func_ptr
    的运行时选择一致). */
#include <string.h>
#include <semaphore.h>
#include <sys/sem.h>
#include "gsp00.h"
#include "gen50.h"

#ifndef SEP
#define SEP ,
#endif

struct sembuf semsnd = { 0,  1, 0 };
struct sembuf semrcv = { 0, -1, 0 };
struct sembuf semrea = { 0,  0, 0 };
struct sembuf semadd = { 0,  1, SEM_UNDO };

typedef void (*ni_vbegexcl_fn) (tsp00_TaskId, tsp00_RegionId);

extern void *(*vbegexcl_func_ptr) (void);   /* ven55.c 的派发指针 (VOIDFUNC_PTR) */

void vbegexcl (tsp00_TaskId pid, tsp00_RegionId region)
{
    ((ni_vbegexcl_fn) vbegexcl_func_ptr) (pid, region);
}

/* P32b: ven12a 的 i386 栈走查 asm (找 main 的 argc/argv) 在 x86_64 不可移植,
   快照无 C 版 → 桩. ven12 调用方仅命令行初解, 内核真实参数走 vpr04/配参. */
void sql12a_argas (int *argc, char ***argv)
{
    static char *ni_argv0[] = { (char *)"simplenode", NULL };
    if (argc) *argc = 1;
    if (argv) *argv = ni_argv0;
}
