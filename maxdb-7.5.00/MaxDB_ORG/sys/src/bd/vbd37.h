
/* some common prolog for every module
 */

#ifndef VBD37_H
#define VBD37_H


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

#ifndef GGG03_H
#include "ggg03.h"
#endif

#ifndef GGG04_H
#include "ggg04.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_uni_to_ascii                        128
#define c_ascii_to_uni                        129
#define c_uni_to_ebcdic                       130
#define c_ebcdic_to_uni                       131
#define c_only_left                    true
#define c_no_usage_count               false
#define c_undefined                    MAX_INT2_SP00

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tbd37prefetch_context
{
    tsp00_PageNo        pf_pno;
    tsp00_PageNo        pf_leftmost_pno;
    tbd_node_ptrs       pf_nptr;
    integer             pf_curr_index;
    integer             pf_max_index;
    pasbool             pf_prefetch_start;
    pasbool             pf_prefetch_end;
} tbd37prefetch_context;


#endif
