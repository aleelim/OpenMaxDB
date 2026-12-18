
/* some common prolog for every module
 */

#ifndef VPR00_H
#define VPR00_H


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

#ifndef VSP008_H
#include "vsp008.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

    /*****************************************/
    /* tokens for the lexical analysis */
    /* 1. tokens for all precompilers */
#define cpr_s_unknown                           0
#define cpr_s_colon                             1
#define cpr_s_comma                             2
#define cpr_s_divide                            3
#define cpr_s_eof                               4
#define cpr_s_equal                             5
#define cpr_s_fixed_point_literal               6
#define cpr_s_floating_point_literal            7
#define cpr_s_identifier                        8
#define cpr_s_leftindpar                        9
#define cpr_s_leftpar                          10
#define cpr_s_macro                            11
#define cpr_s_minus                            12
#define cpr_s_parameter_name                   13
#define cpr_s_greater                          14
#define cpr_s_plus                             15
#define cpr_s_point                            16
#define cpr_s_rightindpar                      17
#define cpr_s_rightpar                         18
#define cpr_s_semicolon                        19
#define cpr_s_asterisk                         20
#define cpr_s_string_literal                   21
#define cpr_s_unsigned_integer                 22
#define cpr_s_bufeof                           23
#define cpr_s_cstring_literal                  24
#define cpr_s_question_mark                    25

#if defined (MSDOS)

#define cpr_sqldbcount_one              "01\x020\x000\x000\x000\x000\x000\x000\x000\x00"
#define cpr_parsidnull                  "\x000\x000\x000\x000\x000\x000\x000\x000\x000\x000\x000\x000\x000\x000\x000\x00"
#define cpr_nullchar                   '\x00'
#define cpr_ht_code                    '\x01'    /* tabulator          */
#define cpr_leftind_par                '['    /* eckige klammer auf */
#define cpr_rightind_par               ']'    /* eckige klammer zu  */
#define cpr_backslash                  '\\'
#define cpr_pc_endsign                 '!'
#define cpr_recordchr                  '!'
#define cpr_recordchr2                 '~'    /* tilde */
#define cpr_recordchr3                 '|'    /* senkrechter strich */

#endif


#if defined (VMSP)

#define cpr_sqldbcount_one              "\xC1\x10\x00\x00\x00\x00\x00\x00\x00\x00"
#define cpr_parsidnull                  "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
#define cpr_nullchar                   '\x00'
#define cpr_ht_code                    '\x05'    /* tabulator          */
#define cpr_leftind_par                0xad    /* eckige klammer auf */
#define cpr_rightind_par               0xbd    /* eckige klammer zu  */
#define cpr_backslash                  '\\'
#define cpr_pc_endsign                 '!'
#define cpr_recordchr                  '!'
#define cpr_recordchr2                 '~'    /* tilde */
#define cpr_recordchr3                 '|'    /* senkrechter strich */

#endif


#if defined (VMS)

#define cpr_sqldbcount_one              "\xC1\x10\x00\x00\x00\x00\x00\x00\x00\x00"
#define cpr_parsidnull                  "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
#define cpr_nullchar                   '\x00'
#define cpr_ht_code                    '\x09'    /* tabulator          */
#define cpr_leftind_par                '['    /* eckige klammer auf */
#define cpr_rightind_par               ']'    /* eckige klammer zu  */
#define cpr_backslash                  '\\'
#define cpr_pc_endsign                 '!'
#define cpr_recordchr                  '!'
#define cpr_recordchr2                 '~'    /* tilde */
#define cpr_recordchr3                 '|'    /* senkrechter strich */

#endif


#if defined (UNIX) || defined (OS2) || defined (WIN32)

#define cpr_sqldbcount_one              "\xC1\x10\x00\x00\x00\x00\x00\x00\x00\x00"
#define cpr_parsidnull                  "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
#define cpr_nullchar                   '\x00'
#define cpr_ht_code                    '\x09'    /* tabulator          */
#define cpr_leftind_par                '['    /* eckige klammer auf */
#define cpr_rightind_par               ']'    /* eckige klammer zu  */
#define cpr_backslash                  '\\'
#define cpr_pc_endsign                 '!'
#define cpr_recordchr                  '!'
#define cpr_recordchr2                 '~'    /* tilde */
#define cpr_recordchr3                 '|'    /* senkrechter strich */

#endif

#define cpr_macrochr                   '%'
#define cpr_paramchr                   ':'
#define cpr_preparechr                 '?'    /* ?? */
#define cpr_warningchr                 'W'
#define cpr_dquosym                    '\"'
#define cpr_quotsym                    '\''
#define cpr_asterisk                   '*'
#define cpr_cbegin_par                 '{'    /* geschweifte klammer auf */
#define cpr_cend_par                   '}'    /* geschweifte klammer zu  */
#define cpr_numblen_int2                        5    /* int2 : fixed len    */
#define cpr_numblen_int4                       10    /* int4 : fixed len    */
#define cpr_numblen_int8                       18    /* int8 : fixed len    */
#define cpr_numblen_r4                          6    /* real4: float len    */
#define cpr_numblen_r8                         15    /* real8: float len    */
#define cpr_result_xuser_read_err               1
#define cpr_result_system_required              2
#define cpr_result_too_many_users               3
#define cpr_result_user_passw                   4
#define cpr_result_whenever_stop                5
#define cpr_result_option_error                 6
#define cpr_result_trace_error                  7
#define cpr_result_sqlxa_invalid                8
    /* ------------tpr00_TraceParseID_Enum---------------- */
#define TraceParseIDInput_epr00                 1
#define TraceParseIDOutput_epr00                2
#define TraceParseIDChange_epr00                3
#define TraceParseIDNew_epr00                   4
#define TraceParseIDSQLStmt_epr00               5
#define TraceParseIDSQLStmtBlank_epr00          6
#define TraceParseIDUseExecute_epr00            7
#define TraceParseIDFetch_epr00                 8
#define TraceParseIDBlank_epr00                 9
#define TraceParseIDAgain_epr00                10
#define TraceParseIDVersion_epr00              11
#define TraceParseIDSelect_epr00               12
#define TraceParseIDDrop_epr00                 13
#define TraceParseIDFromCache_epr00            14
#define TraceParseIDSQLStmtMass_epr00          15
#define TraceParseIDOther_epr00                99
#define cpr_minint4                    (- 2147483647)
#define cpr_caidconst                   "SQLCA   "
#define cpr_daidconst                   "SQLDA   "
#define cpr_ghatzelcheck                "Hatzel-Check"    /* Ha ha, Hahahaha */
#define cpr_lhatzelcheck                "Check_Hatzel"    /* Ho ho, Hohohoho */
#define cpr_n_parameter                 "PARAMETER                       "
    /*----------------------------------------------------------*/
    /*   constante werden im precomilelauf errechnet muss >= 1  */
    /*----------------------------------------------------------*/
#define mxpr_partbuf                        16000    /* connect kommando buffer */
#define mxpr_sqlva1                         10000    /* host-variables addr */
#define mxpr_sqlva2                          5000    /* variable datatypes */
#define mxpr_sqlva3                         10000    /* variable names */
#define mxpr_sqlpa                           5000    /* parameter */
#define mxpr_sqlsa                            500    /* sequencs  */
#define mxpr_sqlka                           3000    /* kommandos */
#define mxpr_sqlpr                            500    /* prepare   */
#define mxpr_sqlst                           1000    /* statement */
#define mxpr_sqlfa                            200    /* fetch statements */
#define mxpr_sqlsd                             20    /* select direct fast commands */
#define mxpr_sqln                             300    /* anz sqlvar*/
#define mxpr_sqlfn                             50    /* anz include-files im modul  */
#define mxpr_sqlat                            500    /* at-area, oracle at db-cmd */
#define mxpr_sqlcu                            200    /* cursor-area  */
#define mxpr_sqlsn                            100    /* snrsor-area  */
    /*------------------------------------------*/
    /* Konstanten f?ur neu parsid rel 3.0.00    */
    /*------------------------------------------*/
#define cpr_p_precom_index                     11
#define mxpr_knlparsid                         12    /* release 3.0..  */
#define mxpr_parsid                    (mxpr_knlparsid + 4)    /* release 7.1..  */
#define mxpr_errorloop                         10    /* bei error -1,anz wiederholungen */
#define mxpr_sqlline                           52    /* mod 4 */
#define mxpr_macroline                        126
#define mxpr_sqlga                              8    /* anzahl session  */
#define mxpr_sqlma                            128    /* mocros    */
#define mxpr_partkind                          35    /* vpi00c sqlmaxpartkind */
#define mxpr_numb                               6
#define mxpr_errtext                           70
#define mxpr_preline                          512    /* mod 4 */
#define mxpr_value                            254
#define mxpr_mfetch                            18
#define mxpr_mfetchbuffer                      18
#define mxpr_mfetchrecords                    250
#define mxpr_descrlvc                        2000
#define mxpr_sysprof_stmlen                  1950
#define mxpr_buffer                          8488    /* old tsp00_MoveObj */
#define cpr_undefindicator             (- 1)
#define cpr_overflowindicator          (- 2)
#define cpr_defaultparam               (- 3)
#define cpr_kind_empty                          0
#define cpr_kind_internal                       1
#define cpr_kind_db2                            2
#define cpr_kind_ansi                           3
#define cpr_kind_oracle                         4
#define cpr_kind_sapr3                          5
#define cpr_single_byte                         0
#define cpr_multi_sjis                          1
#define cpr_multi_euc                           2
    /*------------------------------------------*/
    /* Konstanten fuer sapdb_errors  und       */
    /* Konstanten fuer sapdb_messagetypen      */
    /*------------------------------------------*/
#define cpr_pointerlen                          0
#define cpr_file_or_table_droped       (- 108)
#define cpr_err_cmd_not_available      (- 101)
#define cpr_database_crash                    800
    /* messagetypen nicht im precompiler erlaubt */
    /* parsid  [5]  wert */
#define cpr_m_nolog                            36    /* Thomas A. fragen */
    /*------------------------------------------*/
    /* Konstanten f?ur enumeration typen        */
    /*------------------------------------------*/
#define cpr_tr_inp                              0    /* trace text */
#define cpr_tr_outp                             1
#define cpr_tr_loop                             2
#define cpr_tr_longvar                          3
#define cpr_tr_arrcnt                           4
#define cpr_is_empty                   (- 1)    /* tsp00_Int2 */
#define cpr_is_false                            0
#define cpr_is_true                             1    /* tsp00_Int2 */
#define cpr_is_init                             2
#define cpr_is_describe                         3
#define cpr_is_loop_cnt                         4    /* 1.entry for loop sa-entries.sastruc*/
#define cpr_is_loop                             5    /* next sa-enties.sastruc for loop */
#define cpr_is_first                            6    /* clock mess time begin           */
#define cpr_is_end                              7    /* clock mess time end             */
#define cpr_is_only_pc                          8    /* prof.time without sqldbkerneltime*/
#define cpr_is_statement                        9    /* hostvarname is statementname */
#define cpr_vstruct                    (- 1)
#define cpr_vint2                               0    /* tsp00_Int2 */
#define cpr_vint4                               1
#define cpr_vreal4                              2
#define cpr_vreal8                              3
#define cpr_vdecimal                            4
#define cpr_vzoned                              5
#define cpr_vchar                               6
#define cpr_vcharc                              7
#define cpr_vbchar                              8
#define cpr_vdbchar                             9
#define cpr_vbuf                               10
#define cpr_vscalar                            11
#define cpr_vintarr                            12
#define cpr_vrec                               13
#define cpr_vnone                              14
#define cpr_vstring                            15
#define cpr_vuns2                              16
#define cpr_vuns4                              17
#define cpr_vdecrec                            18
#define cpr_varray                             19
#define cpr_vstring1                           20
#define cpr_vdbcharc                           21
#define cpr_vlzone                             22
#define cpr_vlszon                             23
#define cpr_vtszon                             24
#define cpr_vnumber                            25    /* visual basic */
#define cpr_vbyte                              26    /* visual basic */
#define cpr_vdbyte                             27    /* visual basic */
#define cpr_vansicharc                         28    /* ansi char for C with blanks */
#define cpr_vreal8sun                          29    /* real pascal sun */
#define cpr_vstringc                           30
#define cpr_vansichar                          31    /* ansi char */
#define cpr_vr3charnull                        32    /* R3 intern datentyp */
    /* only in sqlda, char with len=0 */
#define cpr_vint8                              33
#define cpr_vuns8                              34
#define cpr_vstring4                           35
#define cpr_viaddr                             36
#define cpr_vraw                               37
#define cpr_vrawc                              38
#define cpr_vfile                              39    /* datafile Cobol */
#define cpr_vfilec                             40    /* datafile C */
#define cpr_vunicode                           41    /* unicode   */
#define cpr_vunicodec                          42    /* unicode C */
#define cpr_vcharz                             43
#define cpr_vonumber                           44
#define cpr_vovarnum                           45
#define cpr_vodate                             46
#define cpr_vabaphandle                        47
#define cpr_vvarchar_without_len               48
#define cpr_vint1                              49
#define cpr_vuns1                              50
#define cpr_vlong_desc                         51
#define cpr_vucs2                              52
#define cpr_vutf16                             53
#define cpr_vstringunicode                     54    /* ora-varchar  contains UCS2 */
#define cpr_vstringunicode4                    55    /* ora-varchar4 contains UCS2 */
    /*------------------------------------------*/
    /* Konstanten Oracle Datentypen             */
    /*     nur in vpr00c                        */
    /*------------------------------------------*/
    /*------------------------------------------*/
    /* Konstanten f?ur include Dateien describe */
    /*------------------------------------------*/
#define cpr_info_input                          0    /* colio */
#define cpr_info_output                         1
#define cpr_info_inout                          2
    /* festgelegte dataentypen des precompilers */
#define cpr_vshort                     cpr_vint2    /* c */
#define cpr_vunsshort                  cpr_vuns2    /* c */
