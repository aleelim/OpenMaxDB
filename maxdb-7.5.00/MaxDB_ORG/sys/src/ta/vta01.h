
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
