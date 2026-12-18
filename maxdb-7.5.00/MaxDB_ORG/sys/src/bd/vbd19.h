
/* some common prolog for every module
 */

#ifndef VBD19_H
#define VBD19_H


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

#define p_flistsize                           511    /* 2 * max_processes - 1 */
#define p_flistsize_1                         510
#define p_flistnilindex                p_flistsize
#define first_chance                            2

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     p_flistentry
{
    tsp00_Int2          flist_no;
    tsp00_Int2          chance;
    tgg00_Filename      fname;
    tbd_fileinfo        finfo;
    tsp00_Int2          next;
    tsp00_Int2          h_fill;
} p_flistentry;


#endif
