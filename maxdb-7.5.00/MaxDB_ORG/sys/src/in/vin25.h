
/* some common prolog for every module
 */

#ifndef VIN25_H
#define VIN25_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
#endif

#ifndef GSP00_H
#include "gsp00.h"
#endif

#ifndef GGG00_H
#include "ggg00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/


/******************************************
 *               T Y P E S                *
 ******************************************/


#if defined (WINDOWS)

typedef struct tin_comp_label tin_comp_label;
typedef tin_comp_label            *p_comp_label;
typedef struct tin_screenline tin_screenline;
typedef tin_screenline            *p_screenline;
    /* ATTENTION: structure is (illegally) used also in RTE */
    /* modules (ven21...), type  must remain unchanged */

typedef struct                     tin25_logon_context
{
    integer             count;
    pasbool             from_mask;
    tsp4_component      calling_component;
    p_comp_label        cl;
    integer             line_offset;
    integer             col_offset;
    p_screenline        ready_msg;
    tsp00_Uint1         result;
} tin25_logon_context;
typedef tin25_logon_context       *tin25_lc_pointer;

#endif



#endif
