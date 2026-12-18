
/* some common prolog for every module
 */

#ifndef VIN51_H
#define VIN51_H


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

#define max_sqlwindows                          4

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     sqlwin_stack
{
    tsp00_Int2          level;
    ARRAY_VAR_MSP00 (         sqlwin, pasbool, max_sqlwindows);
} sqlwin_stack;


#endif
