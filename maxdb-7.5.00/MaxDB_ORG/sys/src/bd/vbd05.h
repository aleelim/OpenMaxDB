
/* some common prolog for every module
 */

#ifndef VBD05_H
#define VBD05_H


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

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_3_H
#include "gsp03_3.h"
#endif

#ifndef GGG11_H
#include "ggg11.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_use_buffer                   true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tbd05_bstr_info
{
    tbd_node_ptrs       b_nptr;
    tsp00_Int4          b_fpos;
    tsp00_Int4          b_flen;
    tbd_current_tree    b_curr;
} tbd05_bstr_info;


#endif
