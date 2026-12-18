
/* some common prolog for every module
 */

#ifndef VAK663_H
#define VAK663_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_add_sysinfo                  true    /* a10_add_repl_sysinfo */
#define c_del_old_rec                  true    /* a10_copy_catalog_rec */
#define c_add_new_rec                  true    /* a10_copy_catalog_rec */
#define c_do_cdel                      true    /* a663_del_result */
#define c_del_resname_rec              true    /* a663_del_result */
#define c_make_new_res                 true    /* a663_get_result_info */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
