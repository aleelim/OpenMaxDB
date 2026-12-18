
/* some common prolog for every module
 */

#ifndef VPC00_H
#define VPC00_H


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

#ifndef VSP001_H
#include "vsp001.h"
#endif

#ifndef VSP004_H
#include "vsp004.h"
#endif

#ifndef GSP05_H
#include "gsp05.h"
#endif

#ifndef VPR00_H
#include "vpr00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

    /*****************************************/
    /* from vpc00c   cpcCconst  */
#define cpc_cconst                              8
    /* 2. C  tokens*/
#define cpc_cs_leftbrc                         25
#define cpc_cs_rightbrc                        26
#define cpc_cs_prepcom                         27
#define cpc_cs_unknown                 cpr_s_unknown
#define cpc_cs_identifier              cpr_s_identifier
#define cpc_cs_parameter               cpr_s_parameter_name
#define cpc_cs_unsigned                cpr_s_unsigned_integer
#define cpc_cs_char                    cpr_s_string_literal
#define cpc_cs_string                  cpr_s_cstring_literal
#define cpc_cs_comma                   cpr_s_comma
#define cpc_cs_period                  cpr_s_point
#define cpc_cs_equal                   cpr_s_equal
#define cpc_cs_leftpar                 cpr_s_leftpar
#define cpc_cs_rightpar                cpr_s_rightpar
#define cpc_cs_leftbrk                 cpr_s_leftindpar
#define cpc_cs_rightbrk                cpr_s_rightindpar
#define cpc_cs_asterisk                cpr_s_asterisk
#define cpc_cs_colon                   cpr_s_colon
#define cpc_cs_macro                   cpr_s_macro
#define cpc_cs_minus                   cpr_s_minus
#define cpc_cs_divide                  cpr_s_divide
#define cpc_cs_greater                 cpr_s_greater
#define cpc_cs_eof                     cpr_s_eof
#define cpc_cs_bufeof                  cpr_s_bufeof
    /* COBOL tokens*/
#define cpc_cbs_percent                cpr_s_macro
#define cpc_cbs_unknown                cpr_s_unknown
#define cpc_cbs_identifier             cpr_s_identifier
#define cpc_cbs_parameter              cpr_s_parameter_name
#define cpc_cbs_unsigned               cpr_s_unsigned_integer
#define cpc_cbs_string                 cpr_s_string_literal
#define cpc_cbs_comma                  cpr_s_comma
#define cpc_cbs_period                 cpr_s_point
#define cpc_cbs_semicolon              cpr_s_semicolon
#define cpc_cbs_equal                  cpr_s_equal
#define cpc_cbs_plus                   cpr_s_plus
#define cpc_cbs_minus                  cpr_s_minus
#define cpc_cbs_leftpar                cpr_s_leftpar
#define cpc_cbs_rightpar               cpr_s_rightpar
#define cpc_cbs_leftbrk                cpr_s_leftindpar
#define cpc_cbs_rightbrk               cpr_s_rightindpar
#define cpc_cbs_colon                  cpr_s_colon
#define cpc_cbs_divide                 cpr_s_divide
#define cpc_cbs_eof                    cpr_s_eof
#define cpc_cbs_bufeof                 cpr_s_bufeof
    /* p11getchar input status */
#define cpc_ch_ok                               0
#define cpc_ch_eof                     (- 1)    /* logical end of file reached,*/
    /* no more characters read */
#define cpc_ch_eol                     (- 2)    /* end of line reached,*/
    /* a new line is input and a new character read */
#define cpc_ch_eob                     (- 3)    /* during repeated scan of the same buffer */
    /* buflen is reached (the 2nd, 3rd, ... time) */
    /* ----------------------------------------------- */
    /* werte fuer den typen tpc_cob_section */
#define cpc_cob_none                            0    /* initialzustand                   */
#define cpc_cob_file                            1    /* FILE SECTION gefunden            */
#define cpc_cob_work                            2    /* WORKING-STORAGE SECTION gefunden */
#define cpc_cob_link                            3    /* LINKAGE SECTION gefunden         */
#define cpc_cob_proc                            4    /* PRODEDURE DIVISION gefunden      */
#define cpc_cob_usin                            5    /* innerhalb USING der PROCEDURE DIV*/
#define cpc_cob_decl                            6    /* DECLARATIVES gefunden            */
#define cpc_cob_decen                           7    /* DECLRATIVES Ende                 */
#define cpc_cob_init                            8    /* SQLINIT SECTION einfuegen        */
#define cpc_cob_scre                            9    /* SCREEN SECTION gefunden          */
#define cpc_cob_p_id                           10    /* PROGRAM-ID gefunden              */
#define cpc_f_goback                           11    /* GOBACK     found                 */
#define cpc_cob_insp                           12    /* INSPECT found (runtime args)     */
#define cpc_cob_argl                           13    /* MOVE TO SQLARGL found            */
    /*------------------------------------------*/
    /* Konstanten f?ur enumeration typen        */
    /*------------------------------------------*/
#define cpc_as_var                              0    /* symbolic values for asclause in */
#define cpc_as_type                             1    /* record dclgen */
#define cpc_as_struct                           2
#define cpc_as_record                           3    /* nur fortran */
#define cpc_as_empty                           99
#define cpc_oc_empty                            0    /* c++ optoin */
#define cpc_oc_cansi                            1
#define cpc_oc_cplus                            2
#define cpc_imm_no                              0    /* immediate  */
#define cpc_imm_variable                        1
#define cpc_imm_string                          2
#define cpc_notp                                0    /* Werte fuer optpmon */
#define cpc_pseudoconvers                       1
#define cpc_convers                             2
#define cpc_aim                                 3
#define cpc_utm                                 4
#define cpc_utmconvers                          5
#define cpc_static_link                         0    /* Werte fuer opdyn */
#define cpc_dynamic_link                        1
    /*----------------------------------------------------------*/
    /*  constanten der precompiler                              */
    /*----------------------------------------------------------*/
#define mxpc_const_sec                        100
#define mxpc_vffiles                            8
#define mxpc_varent                          1000
#define mxpc_typent                          1000
#define mxpc_ndarray                            4    /* indices pro hostvariable */
#define mxpc_sqlnd                            100
#define mxpc_sqlva1                    mxpr_sqlva1    /* host-variables addr */
#define mxpc_sqlva2                    mxpr_sqlva2    /* variable datatypes */
#define mxpc_sqlva3                    mxpr_sqlva3    /* variable names */
#define cpc_pclistfile                          1
#define cpc_inputfile                           2
#define cpc_work1file                           3
#define cpc_work2file                           4
#define cpc_work3file                           5
#define cpc_lnoinput                            6
#define cpc_lnooutput                           7
#define cpc_includefile                         8
    /* =================================== */
#define cpc_se_off                              0    /* tsp00_Int2*/
#define cpc_se_const                            1
#define cpc_se_type                             2
#define cpc_se_var                              3
#define cpc_se_record                           4
#define cpc_se_declare                          5
#define cpc_se_structure                        6
    /* =================================== */
#define cpc_ch_no                               0    /* tsp00_Int2    */
#define cpc_ch_syntax                           1
#define cpc_ch_all                              2
    /* =================================== */
#define cpc_usage_empty                         0    /* usage add    */
#define cpc_usage_comm                          1
#define cpc_usage_prep                          2
#define cpc_usage_cancel                        3
    /* =================================== */
    /*  constants for runtime interface code generation */
#define cpc_c_sqllatab                          1
#define cpc_c_prtscall                          1
#define cpc_c_fircon                            1
#define cpc_c_conv                              1
#define cpc_c_tptstcode                         1
#define cpc_c_loadl                             1
#define cpc_c_savel                             1
#define cpc_c_keeputm                           1
#define cpc_c_dosal                             1
#define cpc_c_deletl                            1
#define cpc_c_allocca                           1
#define cpc_c_rlsrc                             1
#define cpc_c_ca_end                            1
#define cpc_c_g_sqllatab                       20
#define cpc_c_g_sqlcheck                        4
#define cpc_c_g_sqladext                        4
#define cpc_c_g_sqladpa                         4
#define cpc_c_g_sql2adpa                        4
#define cpc_c_g_sqladkast                      14
#define cpc_c_g_perfutm                         4
#define cpc_c_g_sqlprts                         4
#define cpc_c_g_tptst                           4
#define cpc_c_g_inheader                       10
#define cpc_c_g_inlowval                       15
#define cpc_c_g_incaenv                         4
#define cpc_c_g_invarinit                      10
#define cpc_c_g_intail                         10
#define cpc_c_g_loadl                           4
#define cpc_c_g_endloadl                        4
#define cpc_c_g_savel                           4
#define cpc_c_g_dosal                           4
#define cpc_c_g_rlsrc                           4
#define cpc_c_g_ca_end                          4
#define cpc_c_g_ca_do                           4
#define cpc_c_g_deletl                          4
#define cpc_c_g_ltheader                       10
#define cpc_c_g_ltsqlext                       10
#define cpc_c_g_ltsqlpa                        10
#define cpc_c_g_lt2sqlpa                       10
#define cpc_c_g_ltkastate                      15
#define cpc_c_g_lttail                         10
#define cpc_c_g_hpgt                           24
    /*-------------------------------------------- */

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef OLDPASCALSTRING_TYPE_MSP00 (  tpc_prelinetype, mxpr_preline);
typedef CSTRING_TYPE_MSP00      (  tpc_prelinetypec, mxpr_preline);

typedef enum tpc_local_areas_Enum
{
    a_sqlat,
    a_sqlcu,
    a_sqlda,
    a_sqldi,
    a_sqlfa,
    a_sqlfn,
    a_sqlka,
    a_sqlna,
    a_sqlop,
    a_sqlpa,
    a_sqlpr,
    a_sqlsa,
    a_sqlsd,
    a_sqlsd1,
    a_sqlst,
    a_sqlva,
    a_sqlva1,
    a_sqlva2,
    a_sqlva3,
    a_sqlxa
} tpc_local_areas_Enum;
typedef tpc_local_areas_Enum tpc_local_areas_Param;
typedef ENUM_TYPE_MSP00 (          tpc_local_areas, tpc_local_areas_Enum, a_sqlxa, unsigned char);
    /*----------------------------------------------------------*/
    /*  typen      der precompiler                              */
    /*----------------------------------------------------------*/

typedef enum tpc_pre_errors_Enum
{
    cpc_pre_ok,
    cpc_buffer_overflow,
    cpc_connect_no_syntax_check,
    cpc_const_declare_wrong,
    cpc_const_too_large,
    cpc_datatyp_not_compatible,
    cpc_del_oracle_statement,
    cpc_duplicate_fielddef,
    cpc_duplicate_statementname,
    cpc_duplicate_substructure_name,
    cpc_duplicate_typedef,
    cpc_duplicate_vardef,
    cpc_end_of_lineno_input,
    cpc_extra_block_closure,
    cpc_file_close_error,
    cpc_file_open_error,
    cpc_file_read_error,
    cpc_file_write_error,
    cpc_forloop_not_allowed,
    cpc_include_area_on_wrong_position,
    cpc_include_file_exist,
    cpc_include_file_produced,
    cpc_includefile_allready_open,
    cpc_includefile_open_error,
    cpc_init_keyword_wrong,
    cpc_invalid_cprep_command,
    cpc_invalid_datatype,
    cpc_invalid_declarator,
    cpc_invalid_listname_expansion,
    cpc_invalid_macro_string,
    cpc_invalid_macronumber,
    cpc_invalid_option,
    cpc_invalid_param_indicator,
    cpc_invalid_parametername,
    cpc_invalid_recordname,
    cpc_invalid_rlistname_range,
    cpc_invalid_section_begin_or_end,
    cpc_invalid_sql_command,
    cpc_invalid_stmt_in_section,
    cpc_invalid_type_definition,
    cpc_invalid_unsignedinteger,
    cpc_invalid_var_definition,
    cpc_long_column_exist_in_table,
    cpc_loop_error_count,
    cpc_macro_in_fetch,
    cpc_missing_array,
    cpc_missing_connect_user,
    cpc_missing_dbsname,
    cpc_missing_endsign,
    cpc_missing_indicatorvariable,
    cpc_missing_modulname,
    cpc_nested_comment_not_closed,
    cpc_no_macro_init,
    cpc_no_output_variable,
    cpc_no_pointer_allowed,
    cpc_no_sql_statement_check,
    cpc_only_question_marks_allowed,
    cpc_p_loop_init_wrong,
    cpc_pointer_variable,
    cpc_pre_cmd_not_available,
    cpc_pre_not_implemented,
    cpc_pre_reflex_start_required,
    cpc_pre_request_area_overflow,
    cpc_ptr_comp_not_allowed,
    cpc_session_not_allowed,
    cpc_source_code_truncated,
    cpc_storage_class_not_allowed,
    cpc_too_long_paramlist,
    cpc_too_long_readline,
    cpc_too_long_wheneverstring,
    cpc_too_many_const_declared,
    cpc_too_many_type_declared,
    cpc_too_many_var_declared,
    cpc_too_short_marend,
    cpc_too_short_paramlist,
    cpc_trace_param_no_struc_allowed,
    cpc_unknown_constname,
    cpc_unknown_cursorname,
    cpc_unknown_macronumber,
    cpc_unknown_parametername,
    cpc_unknown_recordname,
    cpc_unknown_sql_command,
    cpc_unknown_statementname,
    cpc_unknown_typename,
    cpc_usage_add_error,
    cpc_usage_on_off_error,
    cpc_variable_may_overflow,
    cpc_variable_not_allowed_as_array,
    cpc_variable_will_be_truncated,
    cpc_whole_table_del_upd,
    cpc_macros_not_allowed
} tpc_pre_errors_Enum;
typedef tpc_pre_errors_Enum tpc_pre_errors_Param;
typedef ENUM_TYPE_MSP00 (          tpc_pre_errors, tpc_pre_errors_Enum, cpc_macros_not_allowed, unsigned char);
typedef tsp00_Int2                 tpc_cob_section;

typedef struct                     tpc_vffileentry
{
    tsp00_Int4          vffileno;
    tsp00_VFilename     vffilen;
    tsp05_RteFileMode   vffilemode;
    pasbool             vfbinary;
    pasbool             vffeof;
    tsp00_Int2          vfreclen2;
    tsp00_Int2          vfcnt;
    tsp00_VfFormat      vfform;
    tsp00_Int2          vfbufcount;
    tsp00_Int2          vffiller;
    tpr_intaddr         vfblock;
    tsp00_Int4          vfreclen4;
} tpc_vffileentry;
typedef ARRAY_TYPE_MSP00 (         tpc_vfentries, tpc_vffileentry, mxpc_vffiles);

typedef struct                     tpc_vffiletype
{
    tsp00_Int2          vfacc;
    tsp00_Int4          vfpoolprt;
    tpc_vfentries       vffn;
} tpc_vffiletype;

typedef struct                     tpc_tprelinerec
{
    tsp00_Int2          llen;
    tsp00_Int2          lbegpos;
    tsp00_Int2          lendpos;
    tsp00_Int2          laccpos;
    tpc_prelinetype     lline;
} tpc_tprelinerec;

typedef struct                     tpc_analysetype
{
    tsp00_Int2          ancomtyp;
    tsp00_Int2          ansection;
    pasbool             anbegin;
    pasbool             ansuccstatem;
    tsp00_Int2          ancheck;
    ARRAY_VAR_MSP00 (         anusage, pasbool, mxpr_sqlga);
} tpc_analysetype;

typedef struct                     tpc_wheneverentry
{
    tsp00_Int2          whlen;
    tsp00_Int2          whact;
    tsp00_C50           whstr;
    tsp00_Int2          whfiller;
} tpc_wheneverentry;
    /*** 1:warning,  2:error,  3:excep,  4:not found ****/
    /*** 5:sqlbegin, 6:sqlend,                       ****/
typedef ARRAY_TYPE_MSP00 (         tpc_whenevertype, tpc_wheneverentry, 6);
    /*********************************/
    /*  const sections angaben       */
    /*********************************/

typedef struct                     tpc_endsentry
{
    tsp00_Sname         ename;
    tsp00_Int2          enaml;
} tpc_endsentry;

typedef struct                     tpc_endstype
{
    tsp00_Int4          ecnt;
    ARRAY_VAR_MSP00 (         eend, tpc_endsentry, 5);
} tpc_endstype;
    /*********************************/
    /*  const sections angaben       */
    /*********************************/

typedef struct                     tpc_const_entry
{
    tsp00_Lname         cname;
    tsp00_Int2          cwert;
} tpc_const_entry;
typedef ARRAY_TYPE_MSP00 (         tpc_csectionp, tpc_const_entry, mxpc_const_sec);

typedef struct                     tpc_const_sec
{
    tsp00_Int2          ccnt;
    tsp00_Int2          cbot;
    tpc_csectionp      *csec;
} tpc_const_sec;
    /***********************************/
    /*  lno lineno auf source quelle   */
    /***********************************/

typedef struct                     tpc_lnorecord
{
    tsp00_Int2          lnoinp;
    tsp00_Int2          lnoout;
    tsp00_Int2          lnoind;
    tsp00_Int2          lnolast;
    tsp00_Int2          lnosrc;
    tsp00_Int2          lnoexp;
    tsp00_C12           lnochr;
} tpc_lnorecord;
    /* types for runtime interface code generation */

typedef struct                     tpc_sqllatab
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_sqllatab);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_sqllatab);
} tpc_sqllatab;

typedef struct                     tpc_prtscall
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_prtscall);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_prtscall);
} tpc_prtscall;

typedef struct                     tpc_fircon
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_fircon);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_fircon);
} tpc_fircon;

typedef struct                     tpc_conv
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_conv);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_conv);
} tpc_conv;

typedef struct                     tpc_tptstcode
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_tptstcode);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_tptstcode);
} tpc_tptstcode;

typedef struct                     tpc_loadl
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_loadl);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_loadl);
} tpc_loadl;

typedef struct                     tpc_savel
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_savel);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_savel);
} tpc_savel;

typedef struct                     tpc_keeputm
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_keeputm);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_keeputm);
} tpc_keeputm;

typedef struct                     tpc_dosal
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_dosal);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_dosal);
} tpc_dosal;

typedef struct                     tpc_deletl
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_deletl);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_deletl);
} tpc_deletl;

typedef struct                     tpc_allocca
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_allocca);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_allocca);
} tpc_allocca;

typedef struct                     tpc_rlsrc
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_rlsrc);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_rlsrc);
} tpc_rlsrc;

typedef struct                     tpc_ca_end
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_ca_end);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_ca_end);
} tpc_ca_end;

typedef struct                     tpc_g_sqllatab
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_sqllatab);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_sqllatab);
    OLDPASCALSTRING_VAR_MSP00 (  srcflag, cpc_c_g_sqllatab);
} tpc_g_sqllatab;

typedef struct                     tpc_g_sqlcheck
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_sqlcheck);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_sqlcheck);
} tpc_g_sqlcheck;

typedef struct                     tpc_g_sqladext
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_sqladext);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_sqladext);
} tpc_g_sqladext;

typedef struct                     tpc_g_sqladpa
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_sqladpa);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_sqladpa);
} tpc_g_sqladpa;

typedef struct                     tpc_g_sql2adpa
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_sql2adpa);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_sql2adpa);
    OLDPASCALSTRING_VAR_MSP00 (  srcflag, cpc_c_g_sql2adpa);
} tpc_g_sql2adpa;

typedef struct                     tpc_g_sqladkast
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_sqladkast);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_sqladkast);
} tpc_g_sqladkast;

typedef struct                     tpc_g_perfutm
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_perfutm);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_perfutm);
} tpc_g_perfutm;

typedef struct                     tpc_g_sqlprts
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_sqlprts);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_sqlprts);
} tpc_g_sqlprts;

typedef struct                     tpc_inlowval
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_inlowval);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_inlowval);
} tpc_inlowval;

typedef struct                     tpc_incaenv
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_incaenv);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_incaenv);
} tpc_incaenv;

typedef struct                     tpc_inheader
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_inheader);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_inheader);
    OLDPASCALSTRING_VAR_MSP00 (  srcflag, cpc_c_g_inheader);
} tpc_inheader;

typedef struct                     tpc_invarinit
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_invarinit);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_invarinit);
    OLDPASCALSTRING_VAR_MSP00 (  srcflag, cpc_c_g_invarinit);
} tpc_invarinit;

typedef struct                     tpc_intail
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_intail);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_intail);
    OLDPASCALSTRING_VAR_MSP00 (  srcflag, cpc_c_g_intail);
} tpc_intail;

typedef struct                     tpc_g_appinit
{
    tpc_inheader        inheader;
    tpc_inlowval        inlowval;
    tpc_incaenv         incaenv;
    tpc_invarinit       invarinit;
    tpc_intail          intail;
} tpc_g_appinit;

typedef struct                     tpc_g_tptst
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_tptst);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_tptst);
} tpc_g_tptst;

typedef struct                     tpc_g_endloadl
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_endloadl);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_endloadl);
} tpc_g_endloadl;

typedef struct                     tpc_g_loadl
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_loadl);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_loadl);
} tpc_g_loadl;

typedef struct                     tpc_g_savel
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_savel);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_savel);
} tpc_g_savel;

typedef struct                     tpc_g_dosal
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_dosal);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_dosal);
} tpc_g_dosal;

typedef struct                     tpc_g_deletl
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_deletl);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_deletl);
} tpc_g_deletl;

typedef struct                     tpc_ltheader
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_ltheader);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_ltheader);
    OLDPASCALSTRING_VAR_MSP00 (  srcflag, cpc_c_g_ltheader);
} tpc_ltheader;

typedef struct                     tpc_ltsqlext
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_ltsqlext);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_ltsqlext);
    OLDPASCALSTRING_VAR_MSP00 (  srcflag, cpc_c_g_ltsqlext);
} tpc_ltsqlext;

typedef struct                     tpc_ltsqlpa
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_ltsqlpa);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_ltsqlpa);
    OLDPASCALSTRING_VAR_MSP00 (  srcflag, cpc_c_g_ltsqlpa);
} tpc_ltsqlpa;

typedef struct                     tpc_lt2sqlpa
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_lt2sqlpa);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_lt2sqlpa);
    OLDPASCALSTRING_VAR_MSP00 (  srcflag, cpc_c_g_lt2sqlpa);
} tpc_lt2sqlpa;

typedef struct                     tpc_ltkastate
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_ltkastate);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_ltkastate);
    OLDPASCALSTRING_VAR_MSP00 (  srcflag, cpc_c_g_ltkastate);
} tpc_ltkastate;

typedef struct                     tpc_lttail
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_lttail);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_lttail);
    OLDPASCALSTRING_VAR_MSP00 (  srcflag, cpc_c_g_lttail);
} tpc_lttail;

typedef struct                     tpc_g_latabind
{
    tpc_ltheader        ltheader;
    tpc_ltsqlext        ltsqlext;
    tpc_ltsqlpa         ltsqlpa;
    tpc_lt2sqlpa        lt2sqlpa;
    tpc_ltkastate       ltkastate;
    tpc_lttail          lttail;
} tpc_g_latabind;

typedef struct                     tpc_g_rlsrc
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_rlsrc);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_rlsrc);
} tpc_g_rlsrc;

typedef struct                     tpc_g_ca_end
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_ca_end);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_ca_end);
} tpc_g_ca_end;

typedef struct                     tpc_g_ca_do
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_ca_do);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_ca_do);
} tpc_g_ca_do;

typedef struct                     tpc_g_hpgt
{
    ARRAY_VAR_MSP00 (         srccode, tsp00_C66, cpc_c_g_hpgt);
    ARRAY_VAR_MSP00 (         srclen, tsp00_Int4, cpc_c_g_hpgt);
} tpc_g_hpgt;

typedef struct                     tpc_pass1codestruc
{
    tpc_sqllatab        sqllatab;
    tpc_prtscall        prtscall;
    tpc_fircon          fircon;
    tpc_conv            conv;
    tpc_tptstcode       tptstcode;
    tpc_loadl           loadl;
    tpc_savel           savel;
    tpc_dosal           dosal;
    tpc_deletl          deletl;
    tpc_rlsrc           rlsrc;
    tpc_ca_end          ca_end;
    tpc_allocca         allocca;
    tpc_keeputm         keeputm;
} tpc_pass1codestruc;

typedef struct                     tpc_tpcodestruc
{
    char                stmt_sep;
    char                str_delim;
    tpc_g_sqllatab      sqllatab;
    tpc_g_sqlcheck      sqlcheck;
    tpc_g_sqladext      sqladext;
    tpc_g_sqladpa       sqladpa;
    tpc_g_sql2adpa      sql2adpa;
    tpc_g_sqladkast     sqladkast;
    tpc_g_perfutm       perfutm;
    tpc_g_sqlprts       sqlprts;
    tpc_g_appinit       appinit;
    tpc_g_tptst         tptst;
    tpc_g_endloadl      endloadl;
    tpc_g_loadl         loadl;
    tpc_g_savel         savel;
    tpc_g_dosal         dosal;
    tpc_g_deletl        deletl;
    tpc_g_latabind      latabind;
    tpc_g_rlsrc         rlsrc;
    tpc_g_ca_end        ca_end;
    tpc_g_ca_do         ca_do;
    tpc_g_hpgt          hpgt;
} tpc_tpcodestruc;

typedef struct                     tpc_varent
{
    tsp00_Lname         vaname;
    tsp00_Int2          vanaml;
    tsp00_Int2          vacnt;
    tsp00_Int2          vastrix;
    tsp00_Int2          vatypix;
    tsp00_Int2          vasqlix;
    tsp00_Int2          vaglobl;
    tsp00_Int2          vablockid;
    tsp00_Int2          vafiller;
} tpc_varent;

typedef struct                     tpc_typent
{
    tsp00_Int2          tyref;
    tsp00_Int2          typtr;
    tsp00_Int2          tydigit;
    union
    {
    /* tsp00_Int2 */
        struct tpc_typent_tsp00_Int2
        {
            tsp00_Int2          tycmcnt_F;
            tsp00_Int2          tycmpix_F;
            tsp00_Int2          tyvacnt_F;
            tsp00_Int2          tyfill1_F;
        } C_tsp00_Int2;
    /* cpr_varray */
        struct tpc_typent_cpr_varray
        {
            tsp00_Int4          tydim_F;
            tsp00_Int2          tyfix_F;
            tsp00_Int2          tytypix_F;
        } C_cpr_varray;
    /* cpr_vint2 */
        struct tpc_typent_cpr_vint2
        {
            tsp00_Int4          tysize_F;
            tsp00_Int2          tyfrac_F;
            tsp00_Int2          tyfill3_F;
        } C_cpr_vint2;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Int2         &tycmcnt                ()  { return this->variant.C_tsp00_Int2.tycmcnt_F; };
    tsp00_Int2         &tycmpix                ()  { return this->variant.C_tsp00_Int2.tycmpix_F; };
    tsp00_Int2         &tyvacnt                ()  { return this->variant.C_tsp00_Int2.tyvacnt_F; };
    tsp00_Int2         &tyfill1                ()  { return this->variant.C_tsp00_Int2.tyfill1_F; };
    tsp00_Int4         &tydim                  ()  { return this->variant.C_cpr_varray.tydim_F; };
    tsp00_Int2         &tyfix                  ()  { return this->variant.C_cpr_varray.tyfix_F; };
    tsp00_Int2         &tytypix                ()  { return this->variant.C_cpr_varray.tytypix_F; };
    tsp00_Int4         &tysize                 ()  { return this->variant.C_cpr_vint2.tysize_F; };
    tsp00_Int2         &tyfrac                 ()  { return this->variant.C_cpr_vint2.tyfrac_F; };
    tsp00_Int2         &tyfill3                ()  { return this->variant.C_cpr_vint2.tyfill3_F; };
    /* const accessor functions */
    const tsp00_Int2   &tycmcnt                () const  { return this->variant.C_tsp00_Int2.tycmcnt_F; };
    const tsp00_Int2   &tycmpix                () const  { return this->variant.C_tsp00_Int2.tycmpix_F; };
    const tsp00_Int2   &tyvacnt                () const  { return this->variant.C_tsp00_Int2.tyvacnt_F; };
    const tsp00_Int2   &tyfill1                () const  { return this->variant.C_tsp00_Int2.tyfill1_F; };
    const tsp00_Int4   &tydim                  () const  { return this->variant.C_cpr_varray.tydim_F; };
    const tsp00_Int2   &tyfix                  () const  { return this->variant.C_cpr_varray.tyfix_F; };
    const tsp00_Int2   &tytypix                () const  { return this->variant.C_cpr_varray.tytypix_F; };
    const tsp00_Int4   &tysize                 () const  { return this->variant.C_cpr_vint2.tysize_F; };
    const tsp00_Int2   &tyfrac                 () const  { return this->variant.C_cpr_vint2.tyfrac_F; };
    const tsp00_Int2   &tyfill3                () const  { return this->variant.C_cpr_vint2.tyfill3_F; };
#endif    /* defined (__cplusplus) */
} tpc_typent;
typedef ARRAY_TYPE_MSP00 (         tpc_vartable, tpc_varent, mxpc_varent);
typedef ARRAY_TYPE_MSP00 (         tpc_typtable, tpc_typent, mxpc_typent);
typedef ARRAY_TYPE_MSP00 (         tpc_cmpindex, tsp00_Int2, mxpc_varent);
typedef tpc_vartable              *tpc_vartablep;
typedef tpc_typtable              *tpc_typtablep;
typedef tpc_cmpindex              *tpc_cmpindexp;

typedef struct                     tpc_symtab
{
    tsp00_Int2          varcnt;
    tsp00_Int2          varsav;
    tsp00_Int2          varbot;
    tsp00_Int2          typcnt;
    tsp00_Int2          cmpcnt;
    tsp00_Int2          pcfiller;
    tpc_vartablep       vartablep;
    tpc_typtablep       typtablep;
    tpc_cmpindexp       cmpindexp;
} tpc_symtab;
    /***************************/
    /**    sqlnd entry        **/
    /**  NameDescriptor entry **/
    /**  neu hostvar analyse  **/
    /** alte ex_table erweitert*/
    /***************************/

typedef struct                     tpc_nd_entry
{
    tsp00_Int2          ndvarmainix;
    tsp00_Int2          ndvararrix;
    tsp00_Int2          ndvarentix;
    tsp00_Int2          ndtypentix;
    tsp00_Int2          ndmaintyindi;
    tsp00_Int2          ndcompexpan;
    tsp00_Int2          ndarraycnt;
    ARRAY_VAR_MSP00 (         ndarrayix, tsp00_Int2, mxpc_ndarray);
    tsp00_Int4          ndsqlva1st;
    tsp00_Int4          ndsqlva1ix;
    tsp00_Int4          ndsqlva1cnt;
    tsp00_Int2          ndBlockId;
    tsp00_Int2          ndkano;
    tsp00_Int2          ndLoopPar;
    tsp00_Int2          ndExpanlen;
    tsp00_Int2          ndCompIx;
    tsp00_Int2          ndNamelen;
    tpr_intaddr         ndNamePtr;
} tpc_nd_entry;
typedef ARRAY_TYPE_MSP00 (         tpc_arrndtype, tpc_nd_entry, mxpc_sqlnd);
typedef tpc_arrndtype             *tpc_nd_entryp;

typedef struct                     tpc_pc_sqlva
{
    tsp00_Int2          va1cnt;
    tsp00_Int2          va2cnt;
    tsp00_Int2          va3cnt;
    tsp00_Int2          ndmax;
    tsp00_Int2          ndcnt;
    tsp00_Int2          ndfiller;
    tpc_nd_entryp       ndtabp;
} tpc_pc_sqlva;

typedef struct                     tpc_dclclause
{
    tsp00_C132          dclattr;
    tsp00_Int2          dclattrl;
    tsp00_Int2          dclfnlen;
} tpc_dclclause;

typedef struct                     tpc_dclgen
{
    tsp00_Int2          tabclause;
    tsp00_Int2          asclause;
    tsp00_Int2          indclause;
    tsp00_KnlIdentifier dcluser;
    tsp00_KnlIdentifier dcltab;
    tsp00_KnlIdentifier dclmodul;
    tsp00_Int2          dcltabl;
    ARRAY_VAR_MSP00 (         clause, tpc_dclclause, 2);
} tpc_dclgen;
typedef ARRAY_TYPE_MSP00 (         tpc_a_dclen, tsp00_Int2, 2);

typedef struct                     tpc_pc_cics
{
    tsp00_Name          progid;
    tsp00_Name          partptst;
    tsp00_Int4          cicscount;
    pasbool             iscics;
    pasbool             pass1;
} tpc_pc_cics;

typedef struct                     tpc_pc_usage
{
    tsp00_Int2          uscom;
    tsp00_KnlIdentifier usdobjn1;
    tsp00_Int2          usfiller;
    tsp00_KnlIdentifier usdobjn2;
} tpc_pc_usage;
typedef OLDPASCALSTRING_TYPE_MSP00 (  tpc_partbuffer, mxpr_partbuf);
typedef CSTRING_TYPE_MSP00      (  tpc_partbufferc, mxpr_partbuf);
typedef tpc_partbuffer            *tpc_partbufptr;

typedef struct                     tpc_cmd_part
{
    tsp00_Int4          part1len;
    tsp00_Int4          part2len;
    tsp00_Int4          partmaxlen;
    tsp00_Int4          partsizlen;
    tpc_partbufptr      partbufp;
} tpc_cmd_part;

typedef struct                     tpc_globals
{
    tpc_pre_errors      pcerror;
    tsp00_Int2          pcerrcnt;
    tsp00_Int2          pcwrncnt;
    tsp4_xuserset       pcxuserset;
    tsp00_Int2          pcendsymlen;
    tsp00_Sname         pcendsym;
    tsp00_C2            pcendcmd;
    tpc_endstype        pcendse;
    tsp00_Int4          pclineperpage;
    tsp00_Int4          pccharperline;
    tsp00_KnlIdentifier pcfilen;
    tsp00_Name          pcfilet;
    tsp00_Name          pcfilem;
    tsp4_argline        pcargs;
    tsp00_Int2          pcexecsql;
    tsp00_Int2          pcstmax;
    tsp00_Int2          pcststm;
    tsp00_Int4          pcpaloop;
    tsp00_Int2          pckaatind;
    tsp00_Int2          pckacuind;
    tsp00_Int2          pcat;
    tsp00_Int2          pccu;
    tsp00_Int2          pcatgacnt;
    tsp00_Int2          pcpa;
    tsp00_Int2          pcsa;
    tsp00_Int2          pcka;
    tsp00_Int2          pcpr;
    tsp00_Int2          pcst;
    tsp00_Int2          pcfa;
    tsp00_Int2          pcfn;
    tsp00_Int2          pcdi;
    tsp00_Int2          pcna;
    tsp00_Int2          pcop;
    tsp00_Int2          pcda;
    tsp00_Int2          pcbnddsc;
    tsp00_Int2          pcseldsc;
    tsp4_args_options   pcopts;
    tpc_vffiletype      pcvf;
    tsp00_Int2          pccodeind;
    tsp00_Int2          pcinpind;
    tpc_tprelinerec     pcinpline;
    tpc_tprelinerec     pcoutline;
    pasbool             pcinpeof;
    pasbool             pcsqlcom;
    pasbool             pccomment;
    tpr_scannertype     pcscan;
    tpc_analysetype     pcan;
    tpc_cob_section     pccobsect;
    tpc_whenevertype    pcwhe;
    tsp00_Int2          pcwheset;
    tsp00_Int2          pcwheno;
    tpc_const_sec       pccse;
    tsp00_Int2          pccmcnt;
    tpc_lnorecord       pclno;
    sqlcatype           sqlca;
    sqlxatype           sqlxa;
    tpc_symtab          pcsymtab;
    tpc_pc_sqlva        pcsqlva;
    tpc_dclgen          pcdclgen;
    tpc_pc_cics         pccics;
    tpc_pc_usage        pcusage;
    tpc_cmd_part        pccmdpart;
} tpc_globals;

struct tpc00_TemplateDummy {
    tpc_local_areas      dummy_tpc_local_areas;
    tpc_pre_errors       dummy_tpc_pre_errors;
};


#endif
