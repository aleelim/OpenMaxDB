
/* some common prolog for every module
 */

#ifndef VAK664_H
#define VAK664_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
#endif

#ifndef GSP00_H
#include "gsp00.h"
#endif

#ifndef GGG00_H
#include "ggg00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define cak664add_comma                true
#define cak664add_colname              (- 2)
#define cak664max_opt_info                    512
#define cak664table_indicator          (- 1)
#define cak664release_packet           true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak664one_opt_info
{
    tsp00_Int4          ooi_pos;
    tsp00_Int2          ooi_len;
    tsp00_Int2          ooi_extno;
    tsp00_Int2          ooi_colno;
    tsp00_Int2          ooi_fill1;
    tsp00_Int4          ooi_fill2;
} tak664one_opt_info;

typedef struct                     tak664opt_info
{
    tgg00_Surrogate     oi_tabid;
    tak_sysbufferaddress oi_base_p;
    tak_privilege       oi_priv;
    integer             oi_cmd_no;
    integer             oi_count;
    integer             oi_index;
    integer             oi_maxcol;
    integer             oi_sublevel;
    integer             oi_start_node;
    pasbool             oi_in_sel_list;
    pasbool             oi_optimize;
    integer             oi_char_size;
    ARRAY_VAR_MSP00 (         oi_info, tak664one_opt_info, cak664max_opt_info);
} tak664opt_info;

typedef struct                     tak664sel_list_info
{
    integer             sli_cnt;
    pasbool             sli_aggr;
    ARRAY_VAR_MSP00 (         sli_info, tsp00_Int4, MAX_COL_PER_TAB_GG00 - 0 + 1);
    tsp00_Int4          sli_len;
} tak664sel_list_info;


#endif
