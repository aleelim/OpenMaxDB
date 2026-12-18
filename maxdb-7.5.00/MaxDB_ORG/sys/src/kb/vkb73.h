
/* some common prolog for every module
 */

#ifndef VKB73_H
#define VKB73_H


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

#ifndef GKB00_H
#include "gkb00.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GKB07_H
#include "gkb07.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_build_result                 true    /* KB73CREATE_TEMP_INVFILE, et al */
#define c_with_inv                     true    /* KB73FILL_RESULT */
#define c_aggr                         true    /* K721FUNCTION_ADD */
#define c_finding_possible             true    /* KB73CHECK_ONE_INTERN_INVLIST */
#define c_usage_count                  true    /* b03select_invrec */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
