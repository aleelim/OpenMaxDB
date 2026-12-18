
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

#ifndef GGG00_H
#include "ggg00.h"
#endif

#ifndef GSP00_H
#include "gsp00.h"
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
