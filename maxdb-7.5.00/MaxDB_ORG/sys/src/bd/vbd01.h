
/* some common prolog for every module
 */

#ifndef VBD01_H
#define VBD01_H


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

#ifndef VSP002_H
#include "vsp002.h"
#endif

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_3_H
#include "gsp03_3.h"
#endif

#ifndef VSP0031_H
#include "vsp0031.h"
#endif

#ifndef GGG11_H
#include "ggg11.h"
#endif

#ifndef GKB00_H
#include "gkb00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_concurrent                   true
#define c_include_strcols              true
#define c_in_region                    true
#define c_only_empty                   true
#define c_conv_update                  true
#define c_set_temp_cache_root          true
#define c_emergency_shutdown           true
#define c_WithExtendedCheck            true
    /* */
#define MSG_STOP_CHECK_OKAY             "Check data finished successfully        "
#define MSG_STOP_CHECK_WITH_ERR         "Check data finished unsuccessfully      "
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
