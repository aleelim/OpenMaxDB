
/* some common prolog for every module
 */

#ifndef VKB74_H
#define VKB74_H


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

#ifndef GKB00_H
#include "gkb00.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GKB07_H
#include "gkb07.h"
#endif

#ifndef GBD00_H
#include "gbd00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_get_next                     true
#define c_count_only                   true
#define c_inclusive                    true
#define c_is_right_outer_join          true
#define c_right_needed                 true
#define c_node_changed                 true
    /* *** one_join_phase begin *** */
#define c_first_qual                   true
#define c_check_new_rec                true
#define c_aggr                         true    /* k721function_add      */
    /* *** one_join_phase end *** */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     t_search_rec
{
    tgg00_Lkey          sr_lsearchkey;
    tgg00_Lkey          sr_rsearchkey;
    pasbool             sr_prepare_for_upd;
    pasbool             sr_refused_by_ophase;
    tsp00_Int4          sr_res_cnt;
    tgg00_BasisError    sr_error_l;
    tgg00_BasisError    sr_error_r;
    tgg00_FilePos       sr_left_tree_pos;
    tbd_node_ptrs       sr_nptr;
    integer             sr_left_min_index;
    tsp00_PageNo        sr_left_last_pno;
} t_search_rec;

typedef struct                     t_conv_type
{
    tsp00_Int2          ct_st_pos;
    tsp00_Uint1         ct_codeno;
    pasbool             ct_is_desc;
} t_conv_type;
typedef ARRAY_TYPE_MSP00 (         conv_arr, t_conv_type, MAX_JOINS_GG04);


#endif
