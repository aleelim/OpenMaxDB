/*  OpenMaxDB P39: vak543c 的 .cod 本身是 C 代码 (ptoc passthrough),
    直译器无法按 Pascal 语法解析 → 直接作为 C TU 提取 (原样保留语义).
    cccprint/t01* 追踪桩内联 (原模块依赖 ni/sp 追踪层, 仅记录用). */
#include "gsp00.h"
#include <stdio.h>

static void cccprint (const char *s) { (void)s; }
#define trace_layer_ak_sem 5
static void t01int4 (int layer, const char *label, long v) { (void)layer; (void)label; (void)v; }
static void t01buf (int layer, const void *buf, int from, int len) { (void)layer; (void)buf; (void)from; (void)len; }

/*PRETTY*/
 
 
/*-----------------------------------------------------------*/
/*           IMPORTED FUNCTION  DECLARATION                  */
/*-----------------------------------------------------------*/
 
&ifdef TRACE
extern void                                 t01int4() ;
extern void                                 t01buf() ;
extern void                                 cccprint() ;
&else
#define                                     t01int4(a,b,c) {}
#define                                     t01buf(a,b,c,d) {}
#define                                     cccprint(x) {}
&endif
 

/*-----------------------------------------------------------*/
/*           EXPORTED FUNCTION  DECLARATION                  */
/*-----------------------------------------------------------*/
 
global void  a543hash       () ;
global void  a543init_mask  () ;
 
/*-----------------------------------------------------------*/
/*           LOCAL  FUNCTION  DECLARATION                    */
/*-----------------------------------------------------------*/
 
static void  ak543_xor_hash () ;

/*---------------------------------------------------------------------------*/
 
 
/*-----------------------------------------------------------*/
/*           MACROS                                          */
/*-----------------------------------------------------------*/

 
/*-----------------------------------------------------------*/
/*           TYPEDEF                                         */
/*-----------------------------------------------------------*/

union CharMask {
    tsp00_Uint4     in[sizeof (tsp00_Uint4)];
    char      ch[sizeof (tsp00_Uint4) * sizeof (tsp00_Uint4)];
};

#define            trace_layer_ak_sem       5
 
/*-----------------------------------------------------------*/
/*           MODUL GLOBAL VARIABLES                          */
/*-----------------------------------------------------------*/
 
static union CharMask mask;
 
/*-----------------------------------------------------------*/
global void a543hash ( hashvalue, len, hashkey )
/*-----------------------------------------------------------*/
char     *hashvalue;
tsp00_Int4 len;
tsp00_Int4 *hashkey;
{
    cccprint("AK543 a543hash  " ) ;

    t01int4 (trace_layer_ak_sem, "len         ", len ) ;
    t01buf  (trace_layer_ak_sem, hashvalue, 1, len);

    a543init_mask();
    ak543_xor_hash (hashvalue, len, hashkey);
    t01int4 (trace_layer_ak_sem, "hashkey     ", *hashkey ) ;
}
 
/*-----------------------------------------------------------*/
static void ak543_xor_hash ( hashvalue, len, hashkey )
/*-----------------------------------------------------------*/
char     *hashvalue;
tsp00_Int4 len;
tsp00_Int4 *hashkey;
{
    tsp00_Uint4     i;
    tsp00_Uint4     *c;

    cccprint("AK543 ak543_xor_" ) ;

    *hashkey = len;             
    i        = *hashkey / sizeof (tsp00_Uint4);
    c        = (tsp00_Uint4 *) hashvalue;

    t01int4 (trace_layer_ak_sem, "first key   ", *hashkey ) ;
    t01int4 (trace_layer_ak_sem, "first value ", *c ) ;

    while (i--) {

        *hashkey ^= *c++;   /* XOR in the characters. */

        t01int4 (trace_layer_ak_sem, "value in ...", *c ) ;
        t01int4 (trace_layer_ak_sem, "key in   ...", *hashkey ) ;
        t01int4 (trace_layer_ak_sem, " ... loop   ", i+1 ) ;

    }

    /* If there are any remaining characters,
     * then XOR in the rest, using a mask: */
    i = len % sizeof (tsp00_Uint4);
    if (i != 0) {

        t01int4 (trace_layer_ak_sem, "XOR mask    ", mask.in[i] ) ;

        *hashkey ^= *c & mask.in[i];

        t01int4 (trace_layer_ak_sem, "key in ...  ", *hashkey ) ;
    }

}
 
 
/*-----------------------------------------------------------*/
global void a543init_mask ()
/*-----------------------------------------------------------*/
{
    /* init hashing mask */
    tsp00_Int4       i;
    tsp00_Int4       j;

    cccprint("AK543 a543init_m" ) ;

    for (i = 0; i < sizeof (tsp00_Uint4); i++)
        for (j = 0; j < sizeof (tsp00_Uint4); j++) {
            mask.ch[sizeof (tsp00_Uint4) * i + j] = (char) (j < i ? 0xff : 0);
        }

}

