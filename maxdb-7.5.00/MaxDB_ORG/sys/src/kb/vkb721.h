
/* some common prolog for every module
 */

#ifndef VKB721_H
#define VKB721_H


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

#ifndef GSP03_H
#include "gsp03.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_check_new_rec                true    /* k71sel_qualification_test */
#define c_aggr                         true    /* k721function_add          */
#define c_ignore_vwait                 true    /* b02kb_select_rec */
#define c_usage_count                  true    /* b03select_invrec */
#define c_use_shc_buf                  true    /* PTS 1105795 M.Ki. */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
