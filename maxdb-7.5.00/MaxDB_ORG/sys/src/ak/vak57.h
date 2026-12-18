
/* some common prolog for every module
 */

#ifndef VAK57_H
#define VAK57_H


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

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK71_H
#include "gak71.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_table_required               true    /* a02_acolumnspec */
#define c_in_union                     true    /* a54_dml_init */
#define c_last_pars_part               true    /* a54_last_part */
#define c_select_allowed               true    /* a56_aenumerated_values */
#define c_new_parsinfo                 true    /* a57_b_update_string */
#define c_initialize                   true    /* ak57set1_clause */
#define c_table_constraint             true    /* ak57constraint_not_null_check */
#define c_one_valsubquery              true    /* a60_asub_query */
#define c_convert                      true    /* a65_datatypes_ok */
#define c_is_subquery                  true    /* a65_datatypes_ok */
#define c_all                          true    /* a660_search_one_table */
#define c_check_teresult               true    /* a660_search_one_table */
#define c_complicate                   true    /* a660_new_pparsp */
#define c_first_parsinfo               true    /* a660_new_pparsp */
#define c_only_having_columns_get      true    /* a67_corr_search */
#define c_only_split                   true    /* a67_corr_search */
#define c_named_values_done            true    /* ak57set1_clause */
#define c_use_only_varlongchar         true    /* ak57one_upd_col */
#define c_predefined_pno                        0    /* a67_corr_search */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
