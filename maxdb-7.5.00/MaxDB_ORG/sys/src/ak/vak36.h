
/* some common prolog for every module
 */

#ifndef VAK36_H
#define VAK36_H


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

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_1_H
#include "gsp03_1.h"
#endif

#ifndef VSP006_H
#include "vsp006.h"
#endif

#ifndef VSP008_H
#include "vsp008.h"
#endif

#ifndef VSP0011_H
#include "vsp0011.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define cak36_release                  true
#define cak36short_month_msgno              17401
#define cak36short_day_msgno                17600
#define cak36_lmon_min_msgno                17700
#define cak36_lmon_max_msgno                17702
#define cak36_lday_min_msgno                17710
#define cak36_lday_max_msgno                17711
#define cak_call_from_rsend            true    /* a06lsend_mess_buf */
#define c_for_init                     true    /* s78language */
#define c_change_curr_user             true
#define c_on                           true
#define c_forActivation                true
#define c_inWarmSession                true
#define c_trans_to_uni                 true    /* a07_hex_uni_error  */
#define c_unicode_wid                           2    /* a07_hex_uni_error  */
    /* positions in kernel version string */
#define c_major                                11
#define c_minor                                13
#define c_correction                           15
#define c_build                                26

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
