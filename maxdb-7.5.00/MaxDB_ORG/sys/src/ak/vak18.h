
/* some common prolog for every module
 */

#ifndef VAK18_H
#define VAK18_H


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

#define c_newtable                     true    /* a11get_check_table   */
#define c_basetable                    true    /* a11get_check_table   */
#define c_unload_allowed               true    /* a11get_check_table   */
#define c_any_priv                     true    /* a11get_check_table   */
#define c_all_base_rec                 true    /* a11get_check_table   */
#define c_get_all                      true    /* a06_table_exist      */
#define c_return_req                   true    /* a06rsend_mbuf        */
#define c_is_rollback                  true
    /* CR 1000058 UH */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
