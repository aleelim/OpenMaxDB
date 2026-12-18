
/* some common prolog for every module
 */

#ifndef VAK06_H
#define VAK06_H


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

#ifndef GGG11_H
#include "ggg11.h"
#endif

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_1_H
#include "gsp03_1.h"
#endif

#ifndef VSP008_H
#include "vsp008.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define cak_call_from_rsend            true    /* a06lsend_mess_buf */
#define c_check_roles                  true
#define c_reserve                           20480
    /*                                             */
#define c_trans_to_uni                 true    /* a07_hex_uni_error  */
#define c_unicode_wid                           2    /* a07_hex_uni_error  */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
