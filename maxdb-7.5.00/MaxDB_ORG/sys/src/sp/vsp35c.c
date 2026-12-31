/*  OpenMaxDB P26: VSP35 (Pointer-Arithmetik) 的 C 重实现.
    快照里 vsp35 模块整体缺席, 但 VDN 生成代码 (vkb71/vkb78/vkb79/vak10/vak262)
    以 extern "C" 平名引用 (batchgen 的 extern "C" 包装). 语义即名字:
    指针 +/- 整数, 指针比较, 函数指针经整数中转 (ptoc 惯例),
    s35op_case 经函数指针派发 op 并回传其 BasisError.
    ABI 依 genimpl 生成声明:
      tgg00_StEntryAddr s35inc_st(tgg00_StEntryAddr, tsp00_Int4)
      tsp00_BufAddr     s35add_bufaddr(tsp00_BufAddr, tsp00_Int4)
      tsp00_MoveObjPtr  s35add_moveobj_ptr(tsp00_MoveObjPtr, tsp00_Int4)
      boolean s35gt/ge/le_bufaddr(tgg00_StEntryAddr, tgg00_StEntryAddr)
      tsp35proc_ptr  s35func_ptr(tgg00_BasisError)
      tgg00_BasisError s35op_case(tsp35proc_ptr, t&, sel&, st&)          */
#include "gsp00.h"
#include "ggg00.h"

void *s35inc_st (void *addr, tsp00_Int4 pos)
{
    return (char *)addr + pos;
}

void *s35add_bufaddr (void *addr, tsp00_Int4 pos)
{
    return (char *)addr + pos;
}

void *s35add_moveobj_ptr (void *addr, tsp00_Int4 pos)
{
    return (char *)addr + pos;
}

/* vak92 的变体: tgg00_VoidPtr 语义, 同为指针 + 字节偏移 (P26 补) */
void *s35add_addr1 (void *addr, tsp00_Int4 pos)
{
    return (char *)addr + pos;
}

boolean s35gt_bufaddr (void *addr1, void *addr2)
{
    return (char *)addr1 > (char *)addr2;
}

boolean s35ge_bufaddr (void *addr1, void *addr2)
{
    return (char *)addr1 >= (char *)addr2;
}

boolean s35le_bufaddr (void *addr1, void *addr2)
{
    return (char *)addr1 <= (char *)addr2;
}

/* ptoc 惯例: 函数地址经整数参数中转 (调用点本应传地址, 见 REVIVAL 迭代 90 债) */
tsp35proc_ptr s35func_ptr (tgg00_BasisError int_func)
{
    return (tsp35proc_ptr)(size_t)int_func;
}

/* op 派发: proc_ptr(t, sel, st) → 返回该 op 的 BasisError */
tgg00_BasisError s35op_case (tsp35proc_ptr proc_ptr,
                             tgg00_TransContext *t,
                             tgg00_SelectFieldsParam *sel,
                             tgg00_StackEntry *st)
{
    tgg00_BasisError (*op) (tgg00_TransContext *, tgg00_SelectFieldsParam *, tgg00_StackEntry *) =
        (tgg00_BasisError (*) (tgg00_TransContext *, tgg00_SelectFieldsParam *, tgg00_StackEntry *))proc_ptr;
    return op (t, sel, st);
}
