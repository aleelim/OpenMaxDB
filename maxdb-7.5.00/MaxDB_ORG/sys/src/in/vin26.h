
/* some common prolog for every module
 */

#ifndef VIN26_H
#define VIN26_H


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


/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY2_TYPE_MSP00 (        logon_mask, tsp00_C40, 16, 2);


#endif
