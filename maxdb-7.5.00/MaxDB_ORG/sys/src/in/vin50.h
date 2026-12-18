
/* some common prolog for every module
 */

#ifndef VIN50_H
#define VIN50_H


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

#define blank_sk_label                  "        "
#define undef_msgno                    csp_minint2

#if defined (WINDOWS)

#define first_sysline_col                      14    /* mxsp_c12 + 2 */
#define mx_sysline                            128    /* LINE_MXSP00 - 4 */

#else

#define first_sysline_col                       1
#define mx_sysline                     LINE_MXSP00
    /*------------------------------*/

#endif


/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
