
/* some common prolog for every module
 */

#ifndef VIN54_H
#define VIN54_H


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

    /* internal field attributes */
#define ls_black                                6

#if defined (PCMODE)

#define ls_b_normal                             7
#define ls_b_enhanced                           8
#define ls_b_invisible                          9
#define ls_b_inverse                           10
#define ls_b_blink                             11
    /*------------------------------*/

#endif


/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
