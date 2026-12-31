/*
  OpenMaxDB P24: vsp32a (ALPHA/i386 asm) 的 C 重实现.
  快照里 s30cmp/s30lcm 族只有 asm 实现 (vsp32a), Linux 内核无可用目标;
  语义逐条取自 vsp32a 汇编注释 (DEC Alpha 版, 注释即 C 参考实现):
    - 位置 1-based: buf + fieldpos - 1
    - l_result 写原始字节 0=l_less / 1=l_equal / 2=l_greater (gsp00.h 枚举序)
    - s30cmp: 等长全比; len1<len2 只比 len1 且 rc<=0 一律 LESS (无补零);
              len1>len2 只比 len2 且 rc>=0 一律 GREATER
    - s30lcm: 同 cmp, 但前缀相等时扫描长串尾部非零字节 (二进制零填充语义):
              尾部全零 → EQUAL, 有非零 → 长串 GREATER
  s30cmp1/2/3, s30lcm1/2/3 与基础版完全同体 (asm 里同一标号).
 */
#include <string.h>
#include "gsp00.h"
/* P24: C TU 的 prepend 链可能缺 SAPDB_C_Cplusplus.h → VAR_VALUE_REF 落空 */
#ifndef VAR_VALUE_REF
#if defined(__cplusplus)
#define VAR_VALUE_REF &
#else
#define VAR_VALUE_REF *
#endif
#endif
#include "hsp30.h"
/* C: 参数是 *l_result; C++: 引用包装类型直接赋值 */
#if defined(__cplusplus)
#define S30_SET(r, v) ((r) = (v))
#else
#define S30_SET(r, v) ((*(r)) = (v))
#endif

void /*ARGSUSED*/ s30cmp (const void *buf1, tsp00_Int4 fieldpos1, tsp00_Int4 fieldlength1,
                          const void *buf2, tsp00_Int4 fieldpos2, tsp00_Int4 fieldlength2,
                          tsp00_LcompResult VAR_VALUE_REF l_result)
{
    const unsigned char *p1 = (const unsigned char *)buf1 + fieldpos1 - 1;
    const unsigned char *p2 = (const unsigned char *)buf2 + fieldpos2 - 1;
    if (fieldlength1 == fieldlength2) {
        int rc = memcmp (p1, p2, fieldlength1);
        S30_SET (l_result, (rc < 0) ? l_less : (rc > 0) ? l_greater : l_equal);
    } else if (fieldlength1 < fieldlength2) {
        int rc = memcmp (p1, p2, fieldlength1);
        S30_SET (l_result, (rc > 0) ? l_greater : l_less);
    } else {
        int rc = memcmp (p1, p2, fieldlength2);
        S30_SET (l_result, (rc < 0) ? l_less : l_greater);
    }
}

void s30cmp1 (void *buf1, tsp00_Int4 fieldpos1, tsp00_Int4 fieldlength1,
              void *buf2, tsp00_Int4 fieldpos2, tsp00_Int4 fieldlength2,
              tsp00_LcompResult VAR_VALUE_REF l_result)
{
    s30cmp (buf1, fieldpos1, fieldlength1, buf2, fieldpos2, fieldlength2, l_result);
}

void s30cmp2 (void *buf1, tsp00_Int4 fieldpos1, tsp00_Int4 fieldlength1,
              void *buf2, tsp00_Int4 fieldpos2, tsp00_Int4 fieldlength2,
              tsp00_LcompResult VAR_VALUE_REF l_result)
{
    s30cmp (buf1, fieldpos1, fieldlength1, buf2, fieldpos2, fieldlength2, l_result);
}

void s30cmp3 (void *buf1, tsp00_Int4 fieldpos1, tsp00_Int4 fieldlength1,
              void *buf2, tsp00_Int4 fieldpos2, tsp00_Int4 fieldlength2,
              tsp00_LcompResult VAR_VALUE_REF l_result)
{
    s30cmp (buf1, fieldpos1, fieldlength1, buf2, fieldpos2, fieldlength2, l_result);
}

void /*ARGSUSED*/ s30lcm (const void *buf1, tsp00_Int4 fieldpos1, tsp00_Int4 fieldlength1,
                          const void *buf2, tsp00_Int4 fieldpos2, tsp00_Int4 fieldlength2,
                          tsp00_LcompResult VAR_VALUE_REF l_result)
{
    const unsigned char *p1 = (const unsigned char *)buf1 + fieldpos1 - 1;
    const unsigned char *p2 = (const unsigned char *)buf2 + fieldpos2 - 1;
    if (fieldlength1 == fieldlength2) {
        int rc = memcmp (p1, p2, fieldlength1);
        S30_SET (l_result, (rc < 0) ? l_less : (rc > 0) ? l_greater : l_equal);
    } else if (fieldlength1 < fieldlength2) {
        int rc = memcmp (p1, p2, fieldlength1);
        if (rc != 0) {
            S30_SET (l_result, (rc > 0) ? l_greater : l_less);
        } else {
            /* 前缀相等: buf2 尾部 (零填充区) 有非零 → buf1 LESS, 全零 → EQUAL */
            tsp00_Int4 ix;
            for (ix = fieldlength1; ix < fieldlength2; ++ix) {
                if (p2[ix] != '\0') { S30_SET (l_result, l_less); return; }
            }
            S30_SET (l_result, l_equal);
        }
    } else {
        int rc = memcmp (p1, p2, fieldlength2);
        if (rc != 0) {
            S30_SET (l_result, (rc > 0) ? l_greater : l_less);
        } else {
            tsp00_Int4 ix;
            for (ix = fieldlength2; ix < fieldlength1; ++ix) {
                if (p1[ix] != '\0') { S30_SET (l_result, l_greater); return; }
            }
            S30_SET (l_result, l_equal);
        }
    }
}

void s30lcm1 (void *buf1, tsp00_Int4 fieldpos1, tsp00_Int4 fieldlength1,
              void *buf2, tsp00_Int4 fieldpos2, tsp00_Int4 fieldlength2,
              tsp00_LcompResult VAR_VALUE_REF l_result)
{
    s30lcm (buf1, fieldpos1, fieldlength1, buf2, fieldpos2, fieldlength2, l_result);
}

void s30lcm2 (void *buf1, tsp00_Int4 fieldpos1, tsp00_Int4 fieldlength1,
              void *buf2, tsp00_Int4 fieldpos2, tsp00_Int4 fieldlength2,
              tsp00_LcompResult VAR_VALUE_REF l_result)
{
    s30lcm (buf1, fieldpos1, fieldlength1, buf2, fieldpos2, fieldlength2, l_result);
}

void s30lcm3 (void *buf1, tsp00_Int4 fieldpos1, tsp00_Int4 fieldlength1,
              void *buf2, tsp00_Int4 fieldpos2, tsp00_Int4 fieldlength2,
              tsp00_LcompResult VAR_VALUE_REF l_result)
{
    s30lcm (buf1, fieldpos1, fieldlength1, buf2, fieldpos2, fieldlength2, l_result);
}

/* void s30map — vsp32a: 位置 1-based; destin[destin_pos+i] = code_t[source[source_pos+i]] */
void s30map (tsp00_Ctable VAR_ARRAY_REF code_t, const void *source, tsp00_Int4 source_pos,
             void *destin, tsp00_Int4 destin_pos, tsp00_Int4 length)
{
    const unsigned char *s = (const unsigned char *)source + source_pos - 1;
    unsigned char *d = (unsigned char *)destin + destin_pos - 1;
    tsp00_Int4 i;
    for (i = 0; i < length; ++i) {
        d[i] = code_t[s[i]];
    }
}
