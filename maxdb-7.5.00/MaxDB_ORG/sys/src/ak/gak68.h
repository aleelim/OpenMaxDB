
/* some common prolog for every module
 */

#ifndef GAK68_H
#define GAK68_H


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

    /* methods for join sequence search */
#define cak68_heuristic_search                  0
#define cak68_greedy_search                     1
#define cak68_permutation_search                2
    /*  */
#define cak68_left                              1
#define cak68_right                             2
    /*  */
#define cak68_join_value                       99
    /* mxak68_joinparsbuf:                                         */
    /* csp_maxint2 - length of other parts in tak68_joinparsrecord */
#define mxak68_joinparsbuf                  22412
#define mxak68_mt_arr                         512
    /* *** vak680, vak681, vak682 const *** */
#define cak68_contextconstoffset               84
#define cak68_max_real                 (1.0 E + 38)
    /* cak_max_real - VM : 1.0E+75, UNIX 1.0E+38     */
#define cak68_max_valid_real           (1.0 E + 18)
    /* cak_max_valid_real - highest estimation value used  */
#define cak68_sup_field_factor         1.2
#define cak68_cartesian_product        (MAX_JOINS_GG04 + 1)
#define cak68_updstat_minpages                200
#define cak68_updstat_factor           1.2
#define cak68_inv_overhead             1.3
    /* */
#define cak68_only_field_multiplier             1
#define cak68_index_field_multiplier            5
#define cak68_eq_field_multiplier              20
#define cak68_unknown_multiplier                5
    /* *** end vak680, vak681,vak682 types *** */
#define MAX_EVALRECORDS_IDX_AK68       cak00_maxsources
#define MAX_RESCHEDULE_CNT_AK68              1500    /* <= MAX_INT2_SP00 */

/******************************************
 *               T Y P E S                *
 ******************************************/

    /*---------------- basic types ---------------------*/

typedef enum tak68_mbuf_to_tmpbuf_context_Enum
{
    mtc_search_sequence,
    mtc_generate_join_info,
    mtc_generate_join_info_operator_join,
    mtc_save_context
} tak68_mbuf_to_tmpbuf_context_Enum;
typedef tak68_mbuf_to_tmpbuf_context_Enum tak68_mbuf_to_tmpbuf_context_Param;
typedef ENUM_TYPE_MSP00 (          tak68_mbuf_to_tmpbuf_context, tak68_mbuf_to_tmpbuf_context_Enum, mtc_save_context, unsigned char);
    /*--------------------------------------------------*/

typedef enum tak68_one_jointype_Enum
{
    to_single_keyfield,
    to_key,
    to_unique_field,
    to_keypart,
    to_first_keyfield,
    to_all_invfields,
    to_invpart,
    to_invfield,
    to_mt_join,
    to_eq_field,
    to_lt_gt_field,
    to_ne_field,
    to_cartesian_prod,
    to_illegal
} tak68_one_jointype_Enum;
typedef tak68_one_jointype_Enum tak68_one_jointype_Param;
typedef ENUM_TYPE_MSP00 (          tak68_one_jointype, tak68_one_jointype_Enum, to_illegal, unsigned char);
    /*--------------------------------------------------*/
typedef tsp00_Int2                 tak68_joinarr_index;
    /*------------- combined types ---------------------*/

typedef struct                     tak68_evaluation_rec
{
    tsp00_Longreal      ev_strat_value;
    tsp00_Int4          ev_readIO_pages;
    tsp00_Int4          ev_wholeIO_pages;
    pasbool             ev_inv_only;
    pasbool             ev_fill1;
    tsp00_C2            ev_fill2;
} tak68_evaluation_rec;
typedef ARRAY_TYPE_MSP00 (         tak68_evaluation_records, tak68_evaluation_rec, MAX_EVALRECORDS_IDX_AK68);

typedef struct                     tak68_njinfo
{
    tgg07_KbJoinRec     nj_kbjrec;
    tsp00_Int2          nj_joincols_to_be_shifted;
    tsp00_Int2          nj_nxt_klen_filled;
    tsp00_Int2          nj_r_len;
    tsp00_Int2          nj_nk_len;
    tsp00_Int2          nj_nxttabno;
    tak_joinset         nj_left_side;
    pasbool             nj_clefill;
    pasbool             nj_fill1;
    tsp00_C2            nj_fill2;
} tak68_njinfo;

typedef struct                     tak68_joininfos
{
    tgg00_FileId        ji_old_tree;
    tak68_njinfo        ji_nxtjinfo;
    tsp00_Int2          ji_acttabno;
    tsp00_Int2          ji_outpos;
    tsp00_Int2          ji_keylen;
    tsp00_Int2          ji_act_join;
    tgg00_StackDesc     ji_stack_desc;
    tsp00_Int2          ji_mb_data_len;
    tgg07_opjoin_usage  ji_use_operator_join;
    pasbool             ji_set_output_filter;
    tgg00_StackListPtr  ji_st_addr;
    tak_parskey         ji_parskey;
} tak68_joininfos;
    /* eqt_whole :   for quick compare of (tabno1,colno1) = (tabno2,colno2) */
    /* eqt_tabno :   index in tak_all_from_tables (dmli.d_tabarr)           */
    /* eqt_colno :   record column position                                 */

typedef struct                     tak68_eqfieldid_type
{
    union
    {
    /* true */
        struct tak68_eqfieldid_type_true
        {
            tsp00_Int4          eqt_whole_F;
        } C_true;
    /* false */
        struct tak68_eqfieldid_type_false
        {
            tsp00_Int2          eqt_tabno_F;
            tsp00_Int2          eqt_colno_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Int4         &eqt_whole              ()  { return this->variant.C_true.eqt_whole_F; };
    tsp00_Int2         &eqt_tabno              ()  { return this->variant.C_false.eqt_tabno_F; };
    tsp00_Int2         &eqt_colno              ()  { return this->variant.C_false.eqt_colno_F; };
    /* const accessor functions */
    const tsp00_Int4   &eqt_whole              () const  { return this->variant.C_true.eqt_whole_F; };
    const tsp00_Int2   &eqt_tabno              () const  { return this->variant.C_false.eqt_tabno_F; };
    const tsp00_Int2   &eqt_colno              () const  { return this->variant.C_false.eqt_colno_F; };
#endif    /* defined (__cplusplus) */
} tak68_eqfieldid_type;

typedef struct                     tak68_eqfieldinfo
{
    tak68_eqfieldid_type eqi_fieldid;
    tsp00_Int2          eqi_stackpos;
    tak68_joinarr_index eqi_joinno;
    tsp00_CodeType      eqi_codetype;
    tsp00_Uint1         eqi_jrecs;
    tsp00_Int2          eqi_jrfill1;
} tak68_eqfieldinfo;
typedef ARRAY_TYPE_MSP00 (         tak68_eqfield, tak68_eqfieldinfo, cak68_right - cak68_left + 1);
typedef ARRAY_TYPE_MSP00 (         tak68_eq_arr, tak68_eqfield, MAX_JOINS_GG04);

typedef struct                     tak68_eq_record
{
    tak68_eq_arr        eqr_arr;
    tsp00_Int2          eqr_cnt;
    tsp00_Int2          eqr_fill;
} tak68_eq_record;

typedef struct                     tak68_one_table_stat
{
    tsp00_Longreal      ts_pages_searched;
    tsp00_Longreal      ts_strat_value;
    tsp00_Int4          ts_all_pages;
    tsp00_Int4          ts_wholeIO_pages;
    tsp00_Int2          ts_recs_per_page;
    tgg07_StratEnum     ts_strategy;
    pasbool             ts_inv_only_strat;
    tsp00_C4            ts_filler;
} tak68_one_table_stat;
typedef ARRAY_TYPE_MSP00 (         tak68_table_stats, tak68_one_table_stat, cak00_maxsources);

typedef struct                     tak68_join_transition
{
    tsp00_Int4          jt_multipl;
    tak68_joinarr_index jt_joinno;
    tsp00_Int2          jt_indexno;
    tak68_one_jointype  jt_jointype;
    tsp00_C3            jt_filler;
} tak68_join_transition;
typedef ARRAY2_TYPE_MSP00 (        tak68_join_transitions, tak68_join_transition, cak00_maxsources, cak00_maxsources);
    /* data structure for join sequence */

typedef struct                     tak68_one_seq_join
{
    tgg07_StratEnum     jos_joinstrat;
    pasbool             jos_predefined_buf;
    tsp00_Int2          jos_source;
    tsp00_Int2          jos_fieldcnt;
    tsp00_Int2          jos_indexno;
    tsp00_Int4          jos_invlen;
    tak68_joinarr_index jos_joinno;
    tgg07_StratAccessModSet jos_access_mod;
    pasbool             jos_filler;
    tsp00_Int4          jos_table_buffer;
    tsp00_Int4          jos_expected_recs;
    tsp00_Int4          jos_expected_table_rec_reads;
    tsp00_Int4          jos_parallel_server;
} tak68_one_seq_join;
typedef ARRAY_TYPE_MSP00 (         tak68_sequence, tak68_one_seq_join, cak00_maxsources);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tak68_joinparsbuf, mxak68_joinparsbuf);
typedef CSTRING_TYPE_MSP00      (  tak68_joinparsbufc, mxak68_joinparsbuf);

typedef struct                     tak68_joinview_rec
{
    tgg00_Surrogate     jv_tabid;
    tak_sysbufferaddress jv_keybuf;
    tsp00_Int2          jv_maxkeyl;
    pasbool             jv_checkview;
} tak68_joinview_rec;

typedef struct                     tak68_joinparsrecord
{
    tsp00_Int2          jp_reclen;
    tsp00_Int2          jp_keylen;
    tsp00_Int2          jp_varcol_offset;
    tsp00_Int2          jp_varcol_cnt;
    tgg00_Surrogate     jp_surrogate;
    tsp00_C2            jp_entrytype;
    tsp00_Int2          jp_segno;
    tsp00_Int4          jp_fullen;
    tgg00_FileId        jp_restree;
    tsp00_Int2          jp_d_inoutpos;
    tsp00_Int2          jp_d_cntfromtab;
    tsp00_Int2          jp_d_reclen;
    tsp00_Int2          jp_d_keylen;
    tsp00_Int2          jp_eq_cnt;
    tgg07_StratEnum     jp_sr_strategy;
    pasbool             jp_sr_use_rowno;
    pasbool             jp_filler1;
    pasbool             jp_sr_distinct_bytes;
    pasbool             jp_d_standard;
    pasbool             jp_d_single;
    tgg04_Distinct      jp_d_distinct;
    pasbool             jp_d_union;
    pasbool             jp_search_sequence;
    pasbool             jp_a_outer_join;
    pasbool             jp_nextexist;
    pasbool             jp_d_pseudo_ins_select;
    tsp00_Int2          jp_d_order_cnt;
    tsp00_Int2          jp_d_rowno;
    tgg00_HandlingSet   jp_d_globstate;
    tsp00_Uint1         jp_d_session_isolevel;
    pasbool             jp_d_use_session_isolevel;
    pasbool             jp_d_one_join_phase;
    tgg07_opjoin_usage  jp_use_operator_join;
    tsp00_Int2          jp_joincnt;
    tsp00_C6            jp_d_filler2;
    tak68_joinparsbuf   jp_d_buffer;
} tak68_joinparsrecord;

typedef struct                     tak68_joinparsrecord_hybrid
{
    union
    {
    /* true */
        struct tak68_joinparsrecord_hybrid_true
        {
            tak_sysbufferaddress jph_uniptr_F;
        } C_true;
    /* false */
        struct tak68_joinparsrecord_hybrid_false
        {
            tak68_joinparsrecord *jph_joinpars_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tak_sysbufferaddress &jph_uniptr             ()  { return this->variant.C_true.jph_uniptr_F; };
    tak68_joinparsrecord *  &jph_joinpars           ()  { return this->variant.C_false.jph_joinpars_F; };
    /* const accessor functions */
    const tak_sysbufferaddress &jph_uniptr             () const  { return this->variant.C_true.jph_uniptr_F; };
    tak68_joinparsrecord * const  &jph_joinpars           () const  { return this->variant.C_false.jph_joinpars_F; };
#endif    /* defined (__cplusplus) */
} tak68_joinparsrecord_hybrid;
    /* data structure for possible join access path */

typedef struct                     tak68_mul_tab_rec
{
    tsp00_Int2          mtr_dst_table;
    tsp00_Int2          mtr_tablecnt;
    tsp00_Int4          mtr_multipl;
    tsp00_Int4          mtr_combdist;
    tak_joinset         mtr_tab_seq;
    tsp00_Int2          mtr_fieldcnt;
    tak68_joinarr_index mtr_joinno;
    tsp00_Int2          mtr_indexno;
    tak68_one_jointype  mtr_jointype;
    tsp00_Uint1         mtr_filler;
} tak68_mul_tab_rec;
typedef ARRAY_TYPE_MSP00 (         tak68_mult_tab_arr, tak68_mul_tab_rec, mxak68_mt_arr);

typedef struct                     tak68_mult_tabs
{
    tsp00_Int2          mt_cnt;
    tsp00_Int2          mt_pos;
    tak68_mult_tab_arr  mt_arr;
} tak68_mult_tabs;

typedef struct                     tak68_result_info
{
    tsp00_Int2          ri_rec_len;
    tsp00_Int2          ri_recs_per_page;
    tsp00_Int2          ri_old_recs_per_page;
    tsp00_Int2          ri_filler;
    ARRAY_VAR_MSP00 (         ri_one_tab_len, tsp00_Int2, cak00_maxsources);
} tak68_result_info;

typedef struct                     tak68_succ
{
    tsp00_Int2          s_backup;
    tsp00_Int2          s_tableno;
} tak68_succ;
typedef ARRAY_TYPE_MSP00 (         tak68_succession, tak68_succ, cak00_maxsources);

typedef struct                     tak68_sequence_info
{
    tsp00_Longreal      si_sum;
    tsp00_Longreal      si_pages;
    tak68_succession    si_sequence;
} tak68_sequence_info;

typedef struct                     tak68_last_values
{
    tsp00_Longreal      lv_newsum;
    tsp00_Longreal      lv_newpages;
    tsp00_Int2          lv_res_rec_len;
    tsp00_Int2          lv_recs_per_respage;
    tsp00_Int2          lv_old_recs_per_respage;
    tsp00_Int2          lv_filler;
} tak68_last_values;

typedef struct                     tak68_lastsuccession
{
    ARRAY_VAR_MSP00 (         ls_values, tak68_last_values, cak00_maxsources);
    tak68_succession    ls_sequence;
} tak68_lastsuccession;

typedef struct                     tak68_best_jstrat
{
    tsp00_Int2          bj_srctab;
    tsp00_Int2          bj_fieldcnt;
    tsp00_Int4          bj_multiplier;
    tsp00_Int2          bj_indexno;
    tak68_one_jointype  bj_jtype;
    pasbool             bj_filler;
} tak68_best_jstrat;

typedef struct                     tak68_outcol
{
    tsp00_Int2          oc_srctab;
    tsp00_Int2          oc_srcpos;
    tsp00_Int2          oc_dstpos;
    tsp00_Int2          oc_len;
} tak68_outcol;
typedef ARRAY_TYPE_MSP00 (         tak68_outcols, tak68_outcol, MAX_INT2_SP00 - 0 + 1);
typedef tak68_outcols             *tak68_outcols_ptr;

typedef struct                     tak68_output_desc
{
    tak68_outcols_ptr   od_outcols;
    tsp00_Int2          od_capacity;
    tsp00_Int2          od_size;
    tsp00_Int4          od_outreclen;
} tak68_output_desc;

typedef struct                     tak68_join
{
    tsp00_Int4          jn_res_rec_len;
    tsp00_Int4          jn_rec_len;
    tsp00_Int4          jn_res_key_len;
    tsp00_Int4          jn_key_len;
    tsp00_Int2          jn_jarr_cnt;
    tsp00_Int2          jn_jarr_path;
    pasbool             jn_leftoj;
    pasbool             jn_rightoj;
    tsp00_Int2          jn_filler;
    ARRAY_VAR_MSP00 (         jn_jarr, tsp00_Int2, MAX_JOINS_GG04);
} tak68_join;
typedef tak68_join                *tak68_join_ptr;

typedef struct                     tak68_join_context
{
    tsp00_Int2          jc_act_join;
    tsp00_Int2          jc_acttabno;
    tsp00_Int2          jc_nxttabno;
    tsp00_Int2          jc_mb_data_len;
    tsp00_Int4          jc_outpos;
    tsp00_Int4          jc_sortkeylen;
    tak_joinset         jc_left_side;
    tgg00_StackListPtr  jc_st_addr;
    tgg00_StackDesc     jc_stack_desc;
    tak_parskey         jc_parskey;
    tak68_output_desc   jc_outdesc;
    tak68_join          jc_joininfo;
    pasbool             jc_tempresult;
} tak68_join_context;

struct tak68_TemplateDummy {
    tak68_mbuf_to_tmpbuf_context dummy_tak68_mbuf_to_tmpbuf_context;
    tak68_one_jointype   dummy_tak68_one_jointype;
};


#endif
