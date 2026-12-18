
/* some common prolog for every module
 */

#ifndef VAK99_H
#define VAK99_H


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

#define one_l                                   8
#define one_small_l                             4

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         fourlinearr, tsp00_DataLine, 4);
typedef OLDPASCALSTRING_TYPE_MSP00 (  vertlines, 40);
typedef CSTRING_TYPE_MSP00      (  vertlinesc, 40);


#endif
