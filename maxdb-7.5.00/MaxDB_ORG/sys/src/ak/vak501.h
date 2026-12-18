
/* some common prolog for every module
 */

#ifndef VAK501_H
#define VAK501_H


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

#ifndef GAK68_H
#include "gak68.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_output_during_execution      true    /* a501do_execute */
#define c_single                       true    /* ak501fetch_rest*/
#define c_full_part2                   true    /* a505fill_mess_buf */
#define c_inner_loop                   true    /* a505loop_most_execute */
    /*                                  a505_most_execute     */
#define c_n_rel                        true    /* a52_ex_commit_rollback */
#define c_normal_release               true    /* a52_ex_commit_rollback */
#define c_in_union                     true    /* a54_dml_init */
#define c_do_cdel                      true    /* a663_del_result */
#define c_del_resname_rec              true    /* a663_del_result */
#define c_single_fetch                 true    /* a74_search_fetch */
#define c_uni_map                      true    /* a92_map_into_upper */
#define c_reset_sum                    true    /* b21m_reset_monitor */
#define c_is_select                    true    /* b21mp_is_select */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
