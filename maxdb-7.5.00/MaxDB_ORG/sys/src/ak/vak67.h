
/* some common prolog for every module
 */

#ifndef VAK67_H
#define VAK67_H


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

#ifndef GAK68_H
#include "gak68.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_all                          true    /* a06_systable_get */
    /*                          a660_search_one_table */
    /*                          a661_get_from_select_table */
#define c_use_extcolno                 true    /* a16col_to_view_description */
#define c_is_expression                true    /* a61_is_group_field */
#define c_single_column                true    /* a61_is_orderfield */
#define c_is_corr_column               true    /* a61_var_col_stackentry */
#define c_to_release                   true    /* a660_lowpars_pparsp */
#define c_first_parsinfo               true    /* a660_new_pparsp */
#define c_complicate                   true    /* a660_new_pparsp */
#define c_check_teresult               true    /* a660_search_one_table */
#define c_first_part                   true    /* ak67sub_check */
#define c_only_having_columns_get      true    /* a67_corr_search */
#define c_only_split                   true    /* a67_corr_search */
#define c_is_not_corr_search           true    /* a67_sel2_second_part */
#define c_last_pars_part               true    /* a67_sel2_second_part */
#define c_view_done                    true    /* a67_sel2_second_part */
#define c_no_predefined_pno                     0    /* a67_corr_search */
#define cak67_maxcortables                     64    /* correlation_tables */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak67_one_cortable
{
    tsp00_KnlIdentifier ocuser;
    tsp00_KnlIdentifier octable;
    tsp00_KnlIdentifier ocreference;
    tgg00_Surrogate     ocfromtableid;
    tgg00_FileId        octreeid;
    tak_columnset       ocprivset;
    pasbool             ocall_priv;
    pasbool             ocuseful_tab;
    tak_one_table_specialname ocspecialname;
    pasbool             ocview;
    tsp00_Uint1         octabno;
    tsp00_Uint1         ocfields;
    tsp00_Uint1         oclast_sup_tab;
    tak_cmd_part_type   occmd_part;
} tak67_one_cortable;
typedef ARRAY_TYPE_MSP00 (         tak67_all_cortables, tak67_one_cortable, cak67_maxcortables);

typedef struct                     tak_cortables
{
    tak67_all_cortables cortabs;
    tsp00_Int2          cused_tabs;
    tsp00_Int2          clast_used;
} tak_cortables;
typedef ARRAY_TYPE_MSP00 (         tak67_cuseful_arr, pasbool, cak67_maxcortables);


#endif
