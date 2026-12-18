
/* some common prolog for every module
 */

#ifndef GAK71_H
#define GAK71_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/


/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak71_page_eval_rec
{
    tsp00_Int4          pev_readIO_pages;
    tsp00_Int4          pev_readIO_rows;
    tsp00_Int4          pev_wholeIO_pages;
    tsp00_Int4          pev_readIO_rows_min;
} tak71_page_eval_rec;

typedef struct                     tak71_strat_rec
{
    tgg07_StratEnum     sr_strategy;
    pasbool             sr_must_result;
    pasbool             sr_use_rowno;
    pasbool             sr_distinct_bytes;
    pasbool             sr_reverse_access;
    tsp00_Int2          sr_invkeylen;
} tak71_strat_rec;

typedef struct                     tak71_select_strat_rec
{
    tgg07_StratEnum     ssr_old_strategynum;
    tgg07_StratEnum     ssr_new_strategynum;
    tsp00_Int2          ssr_invlen;
    pasbool             ssr_reverse_access;
    pasbool             ssr_filler;
} tak71_select_strat_rec;

typedef enum tak71_explain_flags__Enum
{
    exp_only_inv,
    exp_distinct_A,
    exp_distinct_P,
    exp_distinct_C,
    exp_distinct_K,
    exp_temp_inv,
    exp_qual_on_inv,
    exp_MIN_MAX_opt,
    exp_inv_key_MIN_MAX_opt,
    exp_hash_join,
    exp_parallel_index,
    exp_sorted_access
} tak71_explain_flags__Enum;
typedef tak71_explain_flags__Enum tak71_explain_flags__Param;
typedef SET_TYPE_MSP00 (           tak71_explain_flags, tak71_explain_flags__Enum, exp_sorted_access, 3);

typedef struct                     tak71_explain_rec
{
    tsp00_KnlIdentifier exp_user;
    tsp00_KnlIdentifier exp_table;
    tsp00_KnlIdentifier exp_column;
    tsp00_C40           exp_strat;
    tsp00_Int4          exp_pagecount;
    tak71_explain_flags exp_flags;
} tak71_explain_rec;

struct tak71_TemplateDummy {
    tak71_explain_flags  dummy_tak71_explain_flags;
};


#endif
