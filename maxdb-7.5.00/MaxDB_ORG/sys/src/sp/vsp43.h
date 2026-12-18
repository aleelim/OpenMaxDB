
/* some common prolog for every module
 */

#ifndef VSP43_H
#define VSP43_H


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

    /* mindestens tsp00_Number + 1 Ziffer mehr Platz, */
    /* aber c21 gab es nicht */
typedef tsp00_C24                  tsp43_long_number;


#endif
