
/* some common prolog for every module
 */

#ifndef VTA02_H
#define VTA02_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
#endif

#ifndef VSP001_H
#include "vsp001.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define tdstop                          "TDSTOP          "
#define msg_buflimit                    "BUFFER LENGTH:      "
#define msg_start_trace                 "START TRACE:        "
#define msg_stop_trace                  "STOP TRACE: / TDSTOP"
#define msg_debug_help                  "DEBUGGING (ta,ut):            "
#define msg_trace_count                 "COUNT START TRACE:  "
#define msg_trace_layer                 "TRACE LAYERS(ta,ut):"

/******************************************
 *               T Y P E S                *
 ******************************************/

/* typedef struct tsp00_MoveObj tsp00_MoveObj;   OpenMaxDB P7: gsp00.h 已有 typedef, C++ 下非法 */
typedef tsp00_MoveObj             *t_moveobj_ptr;

typedef struct                     states_td
{
    tsp00_Trace         on_text;
    tsp00_Trace         off_text;
    integer             on_count;
    integer             maxlength;
    char                last_layer;
    pasbool             minbuf;
    pasbool             debug_or_trace;
    pasbool             trace_ta;
    pasbool             trace_ut;
    pasbool             trace_xt;
    SET_VAR_MSP00 (           debugging, tut_debug_Enum, 255, 33);
    tsp00_Line          blankline;
} states_td;

typedef struct                     hexbuf_line
{
    union
    {
    /* 1 */
        struct hexbuf_line_1
        {
            tsp00_Line          ln_F;
        } C_1;
    /* 2 */
        struct hexbuf_line_2
        {
            tsp00_C4            prefix_F;
        } C_2;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Line         &ln                     ()  { return this->variant.C_1.ln_F; };
    tsp00_C4           &prefix                 ()  { return this->variant.C_2.prefix_F; };
    /* const accessor functions */
    const tsp00_Line   &ln                     () const  { return this->variant.C_1.ln_F; };
    const tsp00_C4     &prefix                 () const  { return this->variant.C_2.prefix_F; };
#endif    /* defined (__cplusplus) */
} hexbuf_line;


#endif
