
/* some common prolog for every module
 */

#ifndef GAK70_H
#define GAK70_H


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

    /* fraction of pages to be searched for    */
    /* evaluating a IN-cond on single keyfield */
#define cak70_kin_stratconst                    0
#define cak70_maxstrats                       127    /* csp_maxint1 */
#define cak70_max_predicates                   10
#define cak70_max_L1terms                       2
#define cak70_max_L2preds_L3terms              50
#define MAX_COLBUF_IDX_AK70            (( 2 * MAX_COL_SEQUENCE_GG00 + 2 * MAX_STRATEGY_KEYS_GG04 ) - 1)
#define MAX_QUALIFICATIONS_AK70               512
#define MAX_INVPOSARR_IDX_AK70         (MAX_QUALIFICATIONS_AK70 - 1)
#define MAX_INVINPOSARR_IDX_AK70       (MAX_QUALIFICATIONS_AK70 - 1)
#define MAX_INVROOT_IDX_AK70           MAX_INV_PER_TAB_GG00    /* PTS 1124453 E.Z. */
#define MAX_L1TERMS_IDX_AK70           (cak70_max_L1terms - 1)
#define MAX_L2PREDS_L3TERMS_IDX_AK70   (cak70_max_L2preds_L3terms - 1)
#define MAX_PREDICATES_IDX_AK70        (cak70_max_predicates - 1)

/******************************************
 *               T Y P E S                *
 ******************************************/

    /*---------------- basic types ---------------------*/

typedef enum tak70_backup_Enum
{
    bckp_save,
    bckp_restore
} tak70_backup_Enum;
typedef tak70_backup_Enum tak70_backup_Param;
typedef ENUM_TYPE_MSP00 (          tak70_backup, tak70_backup_Enum, bckp_restore, unsigned char);

typedef struct                     tak70_in_record
{
    tsp00_Int2          in_stpos;
    tsp00_Int2          in_elemcnt;
} tak70_in_record;

typedef enum tak70_sequence_property_Enum
{
    sp_exact_match,
    sp_exact_IN_SUBQ_match,
    sp_IN_usage,
    sp_IN_usage_start,
    sp_IN_usage_stop,
    sp_SUBQ_usage,
    sp_SUBQ_usage_start,
    sp_SUBQ_usage_stop,
    sp_first_row_start,
    sp_first_row_stop,
    sp_unused2,
    sp_unused3,
    sp_unused4,
    sp_unused5,
    sp_unused6,
    sp_unused7
} tak70_sequence_property_Enum;
typedef tak70_sequence_property_Enum tak70_sequence_property_Param;
typedef ENUM_TYPE_MSP00 (          tak70_sequence_property, tak70_sequence_property_Enum, sp_unused7, unsigned char);
typedef SET_TYPE_MSP00 (           tak70_sequence_properties, tak70_sequence_property_Enum, sp_unused7, 3);

typedef struct                     tak70_one_strat
{
    tsp00_Int4          ostr_wholeIO_pages;
    tsp00_Int4          ostr_readIO_pages;
    tsp00_Int4          ostr_readIO_rows;
    tsp00_Int4          ostr_readIO_primpages;
    tsp00_Longreal      ostr_strat_value;
    tgg07_StratEnum     ostr_strategy;
    tsp00_C1            ostr_filler1;
    tsp00_Int2          ostr_filler2;
    union
    {
    /* strat_key_range */
        struct tak70_one_strat_strat_key_range
        {
            tgg07_StrKeyInRange ostr_key_in_range_F;
        } C_strat_key_range;
    /* strat_inv_range */
        struct tak70_one_strat_strat_inv_range
        {
            tgg07_StrInvInRange ostr_inv_in_range_F;
        } C_strat_inv_range;
    /* strat_undecided */
        struct tak70_one_strat_strat_undecided
        {
            tgg07_StrRaw        ostr_raw_F;
        } C_strat_undecided;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tgg07_StrKeyInRange &ostr_key_in_range      ()  { return this->variant.C_strat_key_range.ostr_key_in_range_F; };
    tgg07_StrInvInRange &ostr_inv_in_range      ()  { return this->variant.C_strat_inv_range.ostr_inv_in_range_F; };
    tgg07_StrRaw       &ostr_raw               ()  { return this->variant.C_strat_undecided.ostr_raw_F; };
    /* const accessor functions */
    const tgg07_StrKeyInRange &ostr_key_in_range      () const  { return this->variant.C_strat_key_range.ostr_key_in_range_F; };
    const tgg07_StrInvInRange &ostr_inv_in_range      () const  { return this->variant.C_strat_inv_range.ostr_inv_in_range_F; };
    const tgg07_StrRaw &ostr_raw               () const  { return this->variant.C_strat_undecided.ostr_raw_F; };
#endif    /* defined (__cplusplus) */
} tak70_one_strat;
    /*------------- combined types ---------------------*/

typedef struct                     tak70_key_access
{
    tgg07_ColPosArr     ka_startfields;
    tgg07_ColPosArr     ka_stopfields;
    tsp00_Int2          ka_startcnt;
    tsp00_Int2          ka_stopcnt;
    tak70_in_record     ka_infield;
    tsp00_Int2          ka_SUBQ_idx;
    tak70_sequence_properties ka_sequence_props;
} tak70_key_access;
typedef ARRAY_TYPE_MSP00 (         tak70_Invposarr, tsp00_Int2, MAX_INVPOSARR_IDX_AK70 - 0 + 1);
    /**/
    /**/
typedef ARRAY_TYPE_MSP00 (         tak70_InvInposarr, tak70_in_record, MAX_INVINPOSARR_IDX_AK70 - 0 + 1);

typedef struct                     tak70_index_access
{
    tak70_Invposarr     ia_startfields;
    tak70_Invposarr     ia_stopfields;
    tak70_InvInposarr   ia_infields;
    ARRAY_VAR_MSP00 (         ia_inv_root, tsp00_PageNo, MAX_INVROOT_IDX_AK70 - 0 + 1);
    tsp00_Int2          ia_startcnt;
    tsp00_Int2          ia_stopcnt;
    tsp00_Int2          ia_incnt;
    tak70_sequence_properties ia_sequence_props;
} tak70_index_access;
typedef ARRAY_TYPE_MSP00 (         tak70_all_colbuf, tsp00_Int2, MAX_COLBUF_IDX_AK70 - 0 + 1);

typedef struct                     tak70_involved_columns
{
    tsp00_Int2          ic_i_outp_cnt;
    tsp00_Int2          ic_i_qual_cnt;
    tsp00_Int2          ic_k_outp_cnt;
    tsp00_Int2          ic_k_qual_cnt;
    union
    {
    /* true */
        struct tak70_involved_columns_true
        {
            tak_colsequence     ic_i_outp_cols_F;
            tak_colsequence     ic_i_qual_cols_F;
            tgg07_ColPosArr     ic_k_outp_cols_F;
            tgg07_ColPosArr     ic_k_qual_cols_F;
        } C_true;
    /* false */
        struct tak70_involved_columns_false
        {
            tak70_all_colbuf    ic_all_colbuf_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tak_colsequence    &ic_i_outp_cols         ()  { return this->variant.C_true.ic_i_outp_cols_F; };
    tak_colsequence    &ic_i_qual_cols         ()  { return this->variant.C_true.ic_i_qual_cols_F; };
    tgg07_ColPosArr    &ic_k_outp_cols         ()  { return this->variant.C_true.ic_k_outp_cols_F; };
    tgg07_ColPosArr    &ic_k_qual_cols         ()  { return this->variant.C_true.ic_k_qual_cols_F; };
    tak70_all_colbuf   &ic_all_colbuf          ()  { return this->variant.C_false.ic_all_colbuf_F; };
    /* const accessor functions */
    const tak_colsequence &ic_i_outp_cols         () const  { return this->variant.C_true.ic_i_outp_cols_F; };
    const tak_colsequence &ic_i_qual_cols         () const  { return this->variant.C_true.ic_i_qual_cols_F; };
    const tgg07_ColPosArr &ic_k_outp_cols         () const  { return this->variant.C_true.ic_k_outp_cols_F; };
    const tgg07_ColPosArr &ic_k_qual_cols         () const  { return this->variant.C_true.ic_k_qual_cols_F; };
    const tak70_all_colbuf &ic_all_colbuf          () const  { return this->variant.C_false.ic_all_colbuf_F; };
#endif    /* defined (__cplusplus) */
} tak70_involved_columns;

typedef enum tak70_write_needings_Enum
{
    write_nothing,
    write_keylist,
    write_result
} tak70_write_needings_Enum;
typedef tak70_write_needings_Enum tak70_write_needings_Param;
typedef ENUM_TYPE_MSP00 (          tak70_write_needings, tak70_write_needings_Enum, write_result, unsigned char);
    /**/

typedef enum tak70_query_property_Enum
{
    qp_missing_value,
    qp_inv_only_impossible,
    qp_no_result_set,
    qp_build_result,
    qp_given_rescnt_param,
    qp_given_rescnt,
    qp_check_order_support,
    qp_correlation_key,
    qp_check_key_MIN_MAX_opt,
    qp_check_inv_MIN_MAX_opt,
    qp_check_key_inv_MIN_MAX_opt,
    qp_auto_distinct,
    qp_only_keyseq_in_output,
    qp_archive_access,
    qp_aggr_optim_poss,
    qp_ROWNO_limit,
    qp_unused20,
    qp_unused21,
    qp_unused22,
    qp_unused23,
    qp_unused24,
    qp_unused25,
    qp_unused26,
    qp_unused27,
    qp_unused30,
    qp_unused31,
    qp_unused32,
    qp_unused33,
    qp_unused34,
    qp_unused35,
    qp_unused36,
    qp_unused37
} tak70_query_property_Enum;
typedef tak70_query_property_Enum tak70_query_property_Param;
typedef ENUM_TYPE_MSP00 (          tak70_query_property, tak70_query_property_Enum, qp_unused37, unsigned char);

typedef struct                     tak70_query_properties
{
    tsp00_Int4          qps_rescnt;
    SET_VAR_MSP00 (           qps_switches, tak70_query_property_Enum, qp_unused37, 5);
} tak70_query_properties;

typedef struct                     tak70_strategy_record
{
    tak00_access_configuration srec_config;
    tak70_key_access    srec_keyaccess;
    tak70_index_access  srec_invaccess;
    tak70_involved_columns srec_involved_cols;
    tak70_query_properties srec_query_prop;
    tsp00_Int4          srec_primpages;
    tsp00_Int4          srec_primrows;
    tsp00_Int4          srec_readIO_rows_min;
    tsp00_Int4          srec_readIO_pages_min;
    tsp00_Int2          srec_L1_pred_cnt;
    pasbool             srec_unusable_L1_pred;
    pasbool             srec_L23_predicates;
    pasbool             srec_L1_strategy;
    pasbool             srec_strat_cachable;
} tak70_strategy_record;
typedef tak70_strategy_record     *tak70_stratrec_ptr;

typedef struct                     tak70_one_strat_ref
{
    tsp00_Int4          osr_stratpos;
    tsp00_Int2          osr_stratlen;
    tgg07_StratEnum     osr_strategy;
    pasbool             osr_filler;
} tak70_one_strat_ref;

typedef struct                     tak70_all_strat
{
    ARRAY_VAR_MSP00 (         ast_strats, tak70_one_strat_ref, cak70_maxstrats);
    tgg07_StrKeyInRange ast_key_range;
    tsp00_Int2          ast_cntstrats;
    pasbool             ast_key_range_poss;
    pasbool             ast_init_key_range;
    tsp00_Int4          ast_wholeIO_pages;
    tsp00_Int4          ast_readIO_pages;
    tsp00_Int4          ast_readIO_rows;
    tsp00_Int4          ast_readIO_primpages;
} tak70_all_strat;

typedef struct                     tak70_one_predicate
{
    tsp00_Int2          pred_start;
    tsp00_Int2          pred_stop;
    pasbool             pred_key;
    pasbool             pred_inv;
    tsp00_Int2          pred_fill;
} tak70_one_predicate;

typedef struct                     tak70_L2_pred_L3_term
{
    ARRAY_VAR_MSP00 (         l2l3p_preds, tak70_one_predicate, MAX_PREDICATES_IDX_AK70 - 0 + 1);
    tsp00_Int2          l2l3p_predcnt;
    tsp00_Int2          l2l3p_fill1;
    tsp00_Int2          l2l3p_fill2;
    tsp00_Int2          l2l3p_fill3;
} tak70_L2_pred_L3_term;

typedef struct                     tak70_L1_term
{
    ARRAY_VAR_MSP00 (         l1t_L2terms, tak70_L2_pred_L3_term, MAX_L2PREDS_L3TERMS_IDX_AK70 - 0 + 1);
    tsp00_Int2          l1t_L2pL3tcnt;
    pasbool             l1t_is_usable;
    pasbool             l1t_fill1;
    tsp00_Int2          l1t_fill2;
    tsp00_Int2          l1t_fill3;
} tak70_L1_term;

typedef struct                     tak70_term
{
    ARRAY_VAR_MSP00 (         trm_L1terms, tak70_L1_term, MAX_L1TERMS_IDX_AK70 - 0 + 1);
    tsp00_Int2          trm_L1termcnt;
    tsp00_Int2          trm_fill1;
    tsp00_Int4          trm_fill2;
} tak70_term;

typedef struct                     tak70_all_key_record
{
    tsp00_Int2          akr_startcnt;
    tsp00_Int2          akr_stopcnt;
    tgg07_ColPosArr     akr_startkeys;
    tgg07_ColPosArr     akr_stopkeys;
} tak70_all_key_record;

typedef enum tak70_l2l3_strat_status_Enum
{
    lss_several_strats,
    lss_one_key_range,
    lss_use_L1_strat
} tak70_l2l3_strat_status_Enum;
typedef tak70_l2l3_strat_status_Enum tak70_l2l3_strat_status_Param;
typedef ENUM_TYPE_MSP00 (          tak70_l2l3_strat_status, tak70_l2l3_strat_status_Enum, lss_use_L1_strat, unsigned char);

typedef struct                     tak70_optimizer_parsinfo
{
    tsp00_Int2          op_keystartcnt;
    tsp00_Int2          op_keystopcnt;
    tak70_in_record     op_keyinfield;
    tsp00_Int2          op_idx_startcnt;
    tsp00_Int2          op_idx_stopcnt;
    tsp00_Int2          op_idx_incnt;
    tsp00_Int2          op_L1termcnt;
    tak70_query_properties op_query_prop;
    tsp00_Int2          op_i_outp_cnt;
    tsp00_Int2          op_i_qual_cnt;
    tsp00_Int2          op_k_outp_cnt;
    tsp00_Int2          op_k_qual_cnt;
    tsp00_Int2          op_ordered_field_cnt;
    tsp00_Int2          op_L1_pred_cnt;
    pasbool             op_unusable_L1_pred;
    pasbool             op_L23_predicates;
    tsp00_Int2          op_filler1;
} tak70_optimizer_parsinfo;
typedef tak70_optimizer_parsinfo  *tak70_optimizer_parsinfo_ptr;

typedef struct                     tak70_stratinforecord
{
    tsp00_Int2          si_reclen;
    tsp00_Int2          si_keylen;
    tsp00_Int2          si_varcol_offset;
    tsp00_Int2          si_varcol_cnt;
    tgg00_Surrogate     si_surrogate;
    tsp00_C2            si_entrytype;
    tsp00_Int2          si_segno;
    tsp00_Int4          si_fullen;
    tgg07_StrategyInfo  si_gg_stratinfo;
} tak70_stratinforecord;

typedef struct                     tak70_col_sort_record
{
    tsp00_Int2          col_id;
    tsp00_Int2          col_next_id_offset;
    tsp00_Int2          col_stpos;
    tsp00_Int2          col_in_valcnt;
    tgg00_StackOpType   col_eop;
    pasbool             col_subq;
    pasbool             col_isdesc;
} tak70_col_sort_record;
typedef ARRAY_TYPE_MSP00 (         tak70_sort_col_arr, tak70_col_sort_record, MAX_STRATEGY_KEYS_GG04);

typedef struct                     tak70_eval_rec
{
    tsp00_Longreal      er_strat_value;
    tsp00_Int4          er_read_pages;
    tsp00_Int4          er_read_primrows;
} tak70_eval_rec;

struct tak70_TemplateDummy {
    tak70_backup         dummy_tak70_backup;
    tak70_sequence_property dummy_tak70_sequence_property;
    tak70_write_needings dummy_tak70_write_needings;
    tak70_query_property dummy_tak70_query_property;
    tak70_l2l3_strat_status dummy_tak70_l2l3_strat_status;
    tak70_sequence_properties dummy_tak70_sequence_properties;
};


#endif
