
/* some common prolog for every module
 */

#ifndef VTA01_H
#define VTA01_H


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

#ifndef GUT00_H
#include "gut00.h"
#endif

#ifndef VSP001_H
#include "vsp001.h"
#endif

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GGG04_H
#include "ggg04.h"
#endif

#ifndef GAK00_H
#include "gak00.h"
#endif

#ifndef VAK001_H
#include "vak001.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define PACKET_INDENT                           9
#define SECOND_COLUMN_POS                      40
    /* */
#define CALL_FUNCTION_SIGN             '>'
#define LEAVE_FUNCTION_SIGN            ' '
#define STR_DELIMITER                  '\''
    /* */
#define TDSTOP                          "TDSTOP          "
    /**/
#define DOUBLE_NUMBERING               true
#define EDIT_MODE                      true
#define WITH_ZERO                      true
#define WRITE_CORE                     true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     states_td
{
    tsp00_Trace         on_text;
    tsp00_Trace         off_text;
    integer             on_count;
    tsp00_Int4          maxlength;
    char                last_layer;
    pasbool             minbuf;
    pasbool             use_stacksize;
    pasbool             debug_or_trace;
    pasbool             trace_ak;
    pasbool             trace_bd;
    pasbool             trace_dg;
    pasbool             trace_en;
    pasbool             trace_gg;
    pasbool             trace_in;
    pasbool             trace_kb;
    pasbool             trace_ra;
    pasbool             trace_sp;
    SET_VAR_MSP00 (           debugging, tgg00_Debug_Enum, bd_idx_create, 8);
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
typedef ARRAY_TYPE_MSP00 (         tta01_small_stack, tgg00_StackEntry, 100);


#endif
