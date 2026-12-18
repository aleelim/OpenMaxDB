
/* some common prolog for every module
 */

#ifndef VAK351_H
#define VAK351_H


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

#ifndef VSP008_H
#include "vsp008.h"
#endif

#ifndef VSP0031_H
#include "vsp0031.h"
#endif

#ifndef GAK30_H
#include "gak30.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_admin_ok                     true
#define c_redo_mode_ok                 true
#define c_online_ok                    true
#define c_needs_superuser              true
#define c_needs_internal_mode          true
#define c_needs_oracle_mode            true
    /*-------------------------*/
#define c_commit                       true
#define c_null_allowed                 true    /* a03_avalue_spec */
#define c_stamp_allowed                true    /* a03_avalue_spec */
#define c_default_allowed              true    /* a03_avalue_spec */
#define c_sysdba_allowed               true    /* a03_avalue_spec */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
