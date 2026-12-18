
/* some common prolog for every module
 */

#ifndef VIN07_H
#define VIN07_H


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

#define cin07_colno                             1
#define cin07_fieldlen                         30
#define cin07_from_sysdba              true
#define cin07_own_entry                false
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/

    /* used to save the linenumber of each of the set parameters */
typedef ARRAY_TYPE_MSP00 (         tin07_parm_lineno_array, tsp00_Uint1, mxin_setparms - cin_set_username + 1);


#endif
