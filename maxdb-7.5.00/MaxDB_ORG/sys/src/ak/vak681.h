
/* some common prolog for every module
 */

#ifndef VAK681_H
#define VAK681_H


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

#ifndef GAK68_H
#include "gak68.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_update_jtrans                true    /* a681lowest_multiple_strat */
#define c_final_call                   true
#define c_write_core                   true    /* vabort                    */
#define c_debug_output                 true
#define c_change_to_unicode            true
#define c_find_start_table             true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak681_unknown_table_rec
{
    tsp00_Int2          ut_tableno;
    tak68_joinarr_index ut_joinno;
} tak681_unknown_table_rec;
typedef ARRAY_TYPE_MSP00 (         tak681_unknown_table_arr, tak681_unknown_table_rec, MAX_JOINS_GG04);

typedef struct                     tak681_best_jstrat_rec
{
    tak68_best_jstrat   bjr_stratinfo;
    tsp00_Int2          bjr_mtab_ind;
    pasbool             bjr_is_mt_join;
    pasbool             bjr_filler;
    tsp00_Longreal      bjr_costs;
} tak681_best_jstrat_rec;
typedef ARRAY_TYPE_MSP00 (         tak681_best_jstrat_rec_arr, tak681_best_jstrat_rec, cak00_maxsources);

typedef struct                     tak681_jseq_info_record
{
    tak_joinset         jir_sequenced_tables;
    tak681_best_jstrat_rec_arr jir_best_jstrat;
    tsp00_Int4          jir_comp_sequences;
    tsp00_Int2          jir_i;
    tsp00_Int2          jir_non_best_trans;
    tsp00_Int2          jir_swap_cnt;
    tsp00_Int2          jir_last_swap_pos;
    tsp00_Int2          jir_beststratcnt;
    tsp00_Int2          jir_max_tables;
    pasbool             jir_stop_sequence;
    pasbool             jir_better_seq_exists;
    tsp00_Longreal      jir_lowest_cost;
    tak68_succession    jir_lowest_succession;
    tak68_succession    jir_start_succession;
} tak681_jseq_info_record;


#endif
