
/* some common prolog for every module
 */

#ifndef VAK54_H
#define VAK54_H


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

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK71_H
#include "gak71.h"
#endif

#ifndef GAK68_H
#include "gak68.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_get_all                      true    /* a06_systable_get      */
    /*                          a660_search_one_table */
#define c_output_during_execution      true    /* a501do_execute */
#define c_return_result                true    /* a52_rest_lock_statement */
#define c_complicate                   true    /* a52_rest_lock_statement */
    /*                          a660_new_pparsp         */
#define c_in_union                     true    /* a54_dml_init */
#define c_last_pars_part               true    /* a54_last_part */
#define c_new_parsinfo                 true    /* a57_b_update_string */
    /*                          a58_b_delete_string */
#define c_check_teresult               true    /* a660_search_one_table */
#define c_first_parsinfo               true    /* a660_new_pparsp */
#define c_last_corr_query              true    /* a661_corr_sub */

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
