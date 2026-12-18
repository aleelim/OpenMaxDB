
/* some common prolog for every module
 */

#ifndef VAK56_H
#define VAK56_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

    /*  */
#define c_null_allowed                 true    /* a03_avalue_spec   */
    /*                          a03_l_avalue_list */
#define c_stamp_allowed                true    /* a03_avalue_spec   */
    /*                          a03_l_avalue_list */
    /*                          a60_aquery_spec   */
#define c_default_allowed              true    /* a03_avalue_spec   */
    /*                          a03_l_avalue_list */
#define c_sysuser_allowed              true    /* a03_avalue_spec   */
    /*                          a03_l_avalue_list */
#define c_all                          true    /* a06_systable_get      */
    /*                          a54_put_indices_in_mess_buf */
    /*                          a660_search_one_table */
#define c_release_internal_packet      true    /* a542internal_packet*/
#define c_last_pars_part               true    /* a54_last_part */
    /*                          a54_sel_store_parsinfo */
#define c_in_union                     true    /* a54_dml_init */
#define c_select_allowed               true    /* a56_aenumerated_values */
#define c_join_view_insert             true    /* a56_normal_insert */
#define c_self_ref                     true    /* a58exec_link_caused_dml */
#define c_first_parsinfo               true    /* a660_new_pparsp */
#define c_complicate                   true    /* a660_new_pparsp */
#define c_check_teresult               true    /* a660_search_one_table */
#define c_result_wanted                true    /* a05qualification_test */
#define c_check_new_rec                true    /* a05qualification_test */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
