
/* some common prolog for every module
 */

#ifndef VSP51_H
#define VSP51_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define csp51_max_digits                       38
#define csp51_numblen                          81
#define csp51_intern_numblen                   40

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         number, integer, csp51_numblen - 0 + 1);

typedef struct                     tsp51operand
{
    integer             exp;
    integer             abs_exp;
    pasbool             negative;
    integer             dig_cnt;
    integer             hi;
    integer             lo;
    number              digits;
} tsp51operand;


#endif
