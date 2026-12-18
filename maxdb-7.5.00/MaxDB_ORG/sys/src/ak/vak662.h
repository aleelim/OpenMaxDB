
/* some common prolog for every module
 */

#ifndef VAK662_H
#define VAK662_H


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

#define min_alloc_union_records                 6
#define c_userstack_reserve                 60000    /* a70_strategy itself needs > 34KB */
#define c_del_old_rec                  true    /* a10_copy_catalog_rec */
#define c_add_new_rec                  true    /* a10_copy_catalog_rec */
#define c_in_union                     true    /* a54_dml_init */
#define c_first_parsinfo               true    /* a660_new_pparsp */
#define c_complicate                   true    /* a660_new_pparsp */
#define c_add_sysinfo                  true    /* ak662addrepl_rel_sysinfos */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak662_result_info
{
    pasbool             ri_exists;
    tgg00_SysInfoKey    ri_syskey;
} tak662_result_info;

typedef struct                     tak662_context_record
{
    pasbool             uct_d_union_insert;
    tak_execution_kind  uct_a_ex_kind;
    pasbool             uct_a_from_select;
    integer             uct_a_fromsel_n;
    pasbool             uct_d_only_sem_check;
    pasbool             uct_a_info_output;
    integer             uct_a_union_cnt;
    tsp00_Int4          uct_a_costsum;
    pasbool             uct_d_union;
    tak_commandkind     uct_a_command_kind;
    pasbool             uct_d_subquery;
    pasbool             uct_d_use_sub;
    pasbool             uct_d_order;
    tgg04_Distinct      uct_d_distinct;
    pasbool             uct_restore_union_buf;
    tgg00_SysInfoKey    uct_unionkey;
    tak662_result_info  uct_result_info;
} tak662_context_record;

typedef struct                     tak662union_info
{
    tak662_context_record ui_context;
    tgg00_SysInfoKey    ui_key;
    tgg00_SysInfoKey    ui_reskey;
    tak_parskey         ui_parsk;
    integer             ui_counter;
    integer             ui_startnode;
    tsp00_Int2          ui_curr_node;
    integer             ui_keylen;
} tak662union_info;


#endif
