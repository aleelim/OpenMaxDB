
/* some common prolog for every module
 */

#ifndef VPC11B_H
#define VPC11B_H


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


typedef struct                     t_chbuf
{
    tsp00_Int2          chpos;
    tsp00_Int2          chpos0;
    tsp00_Int2          chstat;
    tsp00_Int2          outlen;
    tsp00_Int4          syposmax;
    pasbool             vfeof;
} t_chbuf;


#endif
