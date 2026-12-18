
/* some common prolog for every module
 */

#ifndef VAK59_H
#define VAK59_H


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

#define get_key                                 0
#define no_qualification                        0
#define no_where_node                  csp_maxint2
#define c_get_all                      true    /* a06_systable_get */
#define c_output_during_execution      true    /* a501do_execute */
#define c_in_union                     true    /* a54_dml_init */
#define c_last_pars_part               true    /* a54_last_part */
    /*                           ak59check_join_view */
    /*                           a680_join */
#define c_join_view_insert             true    /* a56_normal_insert */
#define c_named_values_done            true    /* a57_set_clause */
#define c_check_view                   true    /* ak59check_join_view */
#define c_enum_values                  true    /* ak59fill_dfa */
#define c_first_parsinfo               true    /* a660_new_pparsp */
#define c_complicate                   true    /* a660_new_pparsp */
#define c_do_cdel                      true    /* a663_del_result */
#define c_del_resname_rec              true    /* a663_del_result */
#define c_use_old_rescnt               true    /* a682_execute_join */
#define c_del_parsinfos                true    /* a682_execute_join */
#define c_result_wanted                true    /* a05qualification_test */
#define c_check_new_rec                true    /* a05qualification_test */
#define c_no_error_pos                          0    /* a05qualification_test */
#define c_release_internal             true    /* a542internal_packet   */
#define c_ignore_trigger               true

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         tak59_usedtables, pasbool, cak00_maxsources);

typedef struct                     tak59_jv_parameter
{
    tsp00_Int4          j_v_qualified;
    tsp00_Int4          j_v_keylen;
    tsp00_Int4          j_v_tableno;
    tsp00_Int4          j_v_resname_node;
    tak_sysbufferaddress j_v_viewkeybuf;
    tak_sysbufferaddress j_v_qual_basis;
    tak_sysbufferaddress j_v_qual_derived;
    tak_sysbufferaddress j_v_qual_stack;
    pasbool             j_v_column_updated;
    pasbool             j_v_check_after_update;
    pasbool             j_v_phase_ins_after_upd;
    pasbool             j_v_join_upd;
    pasbool             j_v_key_update;
    pasbool             j_v_filler1;
    tsp00_Int2          j_v_start_node;
    tsp00_KnlIdentifier j_v_user;
    tsp00_KnlIdentifier j_v_name;
    tgg00_Surrogate     j_v_tabid;
    tsp00_KnlIdentifier j_v_reference;
    tak59_usedtables    j_v_tabset;
    tgg00_SysInfoKey    j_v_syskey;
    tgg00_MessType      j_v_mtype;
    pasbool             j_v_ins_after_upd;
    tak_sysbufferaddress j_v_viewptr;
    ARRAY_VAR_MSP00 (         j_v_field_used, pasbool, MAX_COL_PER_TAB_GG00);
    tsp00_Buf           j_v_res_buf;
} tak59_jv_parameter;


#endif
