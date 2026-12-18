
/* some common prolog for every module
 */

#ifndef VAK58_H
#define VAK58_H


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

#define c_get_all                      true    /* a06_systable_get */
#define c_output_during_execution      true    /* a501do_execute */
#define c_in_union                     true    /* a54_dml_init */
#define c_last_pars_part               true    /* a54_last_part */
#define c_all                          true    /* a54_put_indices_in_mess_buf */
    /*                           a660_search_one_table */
#define c_new_parsinfo                 true    /* a58_b_delete_string */
#define c_check_teresult               true    /* a660_search_one_table */
#define c_complicate                   true    /* a660_new_pparsp */
#define c_first_parsinfo               true    /* a660_new_pparsp */
#define c_without_data                 true    /* a06cpy_mblock */
#define c_ignore_trigger               true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tlink_parameter
{
    tak_sysbufferaddress l_linkbuf;
    tgg00_SysInfoKey    l_linkkey;
    tgg00_SysInfoKey    l_auxkey;
    tak_sysbufferaddress l_parsbuf;
    tak_sysbufferaddress l_posbuf;
    tsp00_Int4          l_linkindex;
    tsp00_Int4          l_upd_cnt;
    tsp00_Int2          l_lo_level;
    tsp00_Int2          l_index;
    pasbool             l_cascade;
    pasbool             l_act_result;
    pasbool             l_first_call;
    tak_execution_kind  l_ex_kind;
    tgg00_HandlingSet   l_glob_state;
    pasbool             l_upd;
    tsp00_KnlIdentifier l_owner;
    tsp00_KnlIdentifier l_tablen;
    tsp00_KnlIdentifier l_linkname;
} tlink_parameter;

typedef struct                     link_exec_record
{
    integer             l_p2_pos;
    integer             l_loop_cnt;
    tgg00_MessType      l_m_type;
    pasbool             l_casc;
    tsp_int_map_c2      l_curr_len;
    tsp_int_map_c2      l_curr_keylen;
    integer             l_param_len;
    tsp00_KnlIdentifier l_owner;
    tsp00_KnlIdentifier l_tablen;
    tsp00_KnlIdentifier l_ref_name;
} link_exec_record;


#endif
