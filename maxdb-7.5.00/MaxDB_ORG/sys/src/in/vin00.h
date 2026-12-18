
/* some common prolog for every module
 */

#ifndef VIN00_H
#define VIN00_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define mxin_c7                                 7
#define mxin_c45                               45
#define mxin_c250                             250
#define bin_c60                         "                                                            "
#define cin_sysname                     "ADABAS              "
#define mxin_sysname                            6
#define cin_c_undef                     "UNDEF               "
#define cin_v_plus                             12
#define cin_v_minus                            13
#define cin_nullbyte                   '\x00'
#define cin_count_signal               '\x01'
#define cin_sqlnull                    0xff
#define mxin_parsid                            12
#define mxin_databases                          8
#define cin_maxpackets                          2
#define mxin_dbs                       mxin_databases    /* concurrent database sessions */
#define mxin_gh_line                           72
#define mxin_pickobject                      2048
#define mxin_get_buffer                       134
#define mxin_vvalue                           255
#define mxin_prefix                            20
#define cin_cr_byte                    '\x00'
    /* ============================================= */
    /*     Constants for Logical Screen              */
    /* ============================================= */
    /* ls_part */
#define cin_ls_whole_screen                     0
#define cin_ls_basic_window                     1
#define cin_ls_header                           2
#define cin_ls_workarea                         3
#define cin_ls_inputarea                        4
#define cin_ls_functionmenu                     5
#define cin_ls_sysline                          6
#define cin_ls_undef_part                       7
    /* */
#define mxin_sk_labels                         12
#define mxin_key_labels_tab                   120
#define mxin_screens                            2
    /* predefined screen attributes */
#define cin_ls_normal                           0
#define cin_ls_enhanced                         1
#define cin_ls_title                            2
#define cin_ls_blink                            3
#define cin_ls_infomsg                          4
#define cin_ls_errormsg                         5
#define cin_ls_graphic                          6
#define cin_ls_invisible                       11
#define cin_ls_inverse                         12
    /* internal constants for VIN5* */
#define cin_ls_backgr_normal                    6
#define cin_ls_backgr_enhanced                  7
#define cin_ls_backgr_blink                     8
#define cin_ls_grayed                           9
    /* ============================================= */
    /* Constants for Screen Attributes               */
    /* ============================================= */
#define cin_attr1                               0
#define cin_attr2                               1
#define cin_attr3                               2
#define cin_attr4                               3
#define cin_attr5                               4
#define cin_attr6                               5
#define cin_attr7                               6
#define cin_attr8                               7
#define cin_attr9                               8
#define cin_attr10                              9
#define cin_attr11                             10
#define cin_attr12                             11
#define cin_attr13                             12
#define cin_attr14                             13
#define cin_attr15                             14
#define cin_attr16                             15
#define cin_maxattr                            16
#define cin_max_ap                              8    /* max entries in attr/printer */
    /* ============================================= */
    /* Constants for Virtual Printer                 */
    /* and Virtual File                              */
    /* ============================================= */
#define mxin_prline                           256    /* only for edit form */
#define cin_printerfilename             "PRINTER                                                         "
#define mxin_errtext                           40
#define mxin_minoutreclen                       8
    /* ============================================== */
    /* Constants for Tool Editor                      */
    /* ============================================== */
    /* The edit form has to have the width of the     */
    /* largest screen that is supported (SUN, HP9)    */
    /* The maximal screen width is 142. The content   */
    /* of the editor lines is 141 because of attrbyte.*/
    /* ============================================== */
#define mxin_screenline                       256
#define mxin_eline                     mxin_screenline
#define mxin_double_eline                     512    /* mxin_eline * 2 (UNICODE) */
#define mxin_eform_buffer                   24552    /* tin_eform_buffer */
#define mxin_small_eform_buffer             12276    /* tin_small_eform_buffer */
#define mxin_prefix_content                     4
#define cin_eprefix                     "===="
#define cin_eprefix_char               '='
#define cin_bright_cmd                  "****"
#define cin_bright_cmd_char            '*'
#define cin_attention_mark             '!'
#define cin_first_slno                          1
#define cin_first_scol                          1    /* 20.1.88*/
#define cin_vt_hif_line                        25    /*24*/
#define mxin_header_lines                       2    /* header on edit screen */
#define mxin_trailer_lines                      3    /* trailer on edit screen */
#define cin_first_edit_slno                     3    /* screen-line/screen-col,  */
#define cin_firsteditscol                       6    /* where first eline begins */
#define cin_ocmd_scol                           6    /* where command input begins */
#define mxin_min_scr_lines                     10
#define mxin_min_scr_cols                      30
#define mxin_sform_lines                       18
#define mxin_id_field                           8    /* variable fields in */
#define mxin_rel_field                          8
#define bin_id_field                   bsp_c8
#define mxin_mode_field                        12    /* edit screen header */
#define mxin_text_field                        40
#define bin_text_field                 bsp_c40
#define mxin_user_field                        18
#define mxin_format_buffer                    250
#define mxin_cmd_pool                         255
#define cin_max_choice                         15
    /* ============================================= */
    /* Constants for Messages and Help               */
    /* ============================================= */
#define mxin_cursor_cols               mxin_screenline
#define mxin_messages                         120
#define mxin_msgkeys                          120
#define mxin_msgpoolbuf                      3840
#define mxin_msgnos                    mxin_msgkeys
#define mxin_null_string               mxsp_c20
#define mxin_sep_string                mxsp_c20
#define mxin_bool_string               mxsp_c10
    /* ============================================= */
    /* Constants for Virtual Printer                 */
    /* ============================================= */
    /* M.Reinecke 26.06.92 */
#define cin_minpagewidth                        1
#define cin_maxpagewidth               mxin_prline
#define cin_minleftmargin                       0
#define cin_maxleftmargin              cin_maxpagewidth
#define cin_minrightmargin                      0
#define cin_maxrightmargin             cin_maxpagewidth
#define cin_minpagelength                       1
#define cin_maxpagelength                     999
#define cin_mintopmargin                        0
#define cin_maxtopmargin               cin_maxpagelength
#define cin_minbottommargin                     0
#define cin_maxbottommargin            cin_maxpagelength
#define cin_maxtitleline                        3
#define cin_titlechar                  '$'
#define cin_pdtchar                    '%'
#define cin_pagechar                   'P'
#define cin_datechar                   'D'
#define cin_timechar                   'T'
    /**/
#define mxin_copy                             999
#define mxin_helps                             24
#define mxin_parms_buffer                      80
#define mxin_help_text_id                      12
#define bin_parseid                    bsp_c12
#define cin_no_substitution            bin_c60
    /* Languages */
#define cin_k_deu                       "DEU"
#define cin_k_eng                       "ENG"
#define cin_k_fra                       "FRA"
#define cin_k_esp                       "ESP"
    /* Components */
#define cin_k_dbkern                    "DBKERN      "
#define cin_k_domain                    "DOMAIN      "
#define cin_k_easy                      "EASY        "
#define cin_k_edit                      "EDIT        "
#define cin_k_form                      "FORM        "
#define cin_k_help                      "HELP        "
#define cin_k_load                      "LOAD        "
#define cin_k_online                    "ONLINE      "
#define cin_k_plrun                     "PLRUN       "
#define cin_k_plworkbench               "PLWORKBENCH "
#define cin_k_query                     "QUERY       "
#define cin_k_report                    "REPORT      "
#define cin_k_set                       "SET         "
#define cin_k_sql                       "SQL         "
#define cin_k_utility                   "UTILITY     "
#define cin_k_workbench                 "WORKBENCH   "
#define cin_k_pclink                    "PCLINK      "
    /* ============================================== */
    /* Constants for SET (VIN07)                      */
    /*                                                */
    /* Vorgehensweise bei neuem Set Parameter:        */
    /* - SYSSET Definition in SYSSET.ins erweitern    */
    /* - neue cin_set.. Konstante in vin00 definieren */
    /* - neuen cin09_set.. Namen in vin09 definieren  */
    /* - neuen SET.dem und SET.enm Eintrag definieren */
    /* - Konstante mxin_setparms erhoehen.            */
    /* ============================================== */
    /* ============================================== */
    /* general text constants                         */
    /* ============================================== */
#define cin_k_on40                      "ON                                      "
#define cin_k_off40                     "OFF                                     "
#define cin_k_right                     "RIGHT                                   "
#define cin_k_right_num                 "RIGHT NUM                               "
#define cin_k_left                      "LEFT                                    "
#define cin_k_left_num                  "LEFT NUM                                "
#define cin_k_no                        "NO                                      "
#define cin_k_vax                       "VAX                                     "
#define cin_k_false                    'N'
#define cin_k_true                     'Y'
#define cin_no_thousand_groups         'N'
    /* ============================================= */
    /* Offset of messages for SET menue              */
    /* ============================================= */
#define cin_setmsg_nameoffset               17300
    /* ============================================= */
    /* General messages   &   Start/End  Position    */
    /* ============================================= */
#define cin_setmsg_first                    17801
#define cin_setmsg_last                     17805
#define cin_setmsg_testmsg                  17801
#define cin_setmsg_go_ahead                 17802
#define cin_setmsg_tonly_temp               17803
#define cin_setmsg_storesetparms            17804
#define cin_setmsg_nomsg                    17805
    /* ============================================= */
    /* Message for Label field in header line        */
    /* ============================================= */
#define cin_setmsg_executelabel             17850
    /* ============================================= */
    /* Error message                                 */
    /* ============================================= */
#define cin_setmsg_date_time                17416
#define cin_setmsg_formats_are              17417
#define cin_setmsg_bool_answer              17418
#define cin_setmsg_only_yes_no              17419
#define cin_setmsg_not_numeric              17420
#define cin_setmsg_reduced_to_max           17421
#define cin_setmsg_invalid_input            17422
#define cin_setmsg_positive_number          17423
#define cin_setmsg_missing_ampersand        17424
#define cin_setmsg_too_many_ampersands      17425
#define cin_setmsg_no_blank                 17426
#define cin_setmsg_lang_not_supported       17427
#define cin_setmsg_printformat              17428
#define cin_setmsg_increased_to_min         17429
#define cin_setmsg_wrong_quote              17430
#define cin_setmsg_presentation             17431
#define cin_setmsg_select_pres              17432
    /* ============================================= */
    /* Numeric Constants                             */
    /* ============================================= */
#define cin_set_username                        1
#define cin_set_language                        2
#define cin_set_null                            3
#define cin_set_decimal                         4
#define cin_set_date                            5
#define cin_set_time                            6
#define cin_set_sep                             7
#define cin_set_l_sep                           8
#define cin_set_printformat                     9
#define cin_set_copy                           10
#define cin_set_syseditor                      11
#define cin_set_editor                         12
#define cin_set_lopres                         13
#define cin_set_loadprot                       14
#define cin_set_transize                       15
#define cin_set_yepres                         16
#define cin_set_lt_pres                        17
#define cin_set_le_pres                        18
#define cin_set_gt_pres                        19
#define cin_set_ge_pres                        20
#define cin_set_eq_pres                        21
#define cin_set_ne_pres                        22
#define cin_set_not_pres                       23
#define cin_set_in_pres                        24
#define cin_set_betw_pres                      25
#define cin_set_sounds_pres                    26
#define cin_set_delimiter                      27
#define cin_set_fillchar                       28
#define cin_set_graficchar                     29
#define cin_set_ignore_case                    30
#define cin_set_actualize_menu                 31
#define cin_set_qupres                         32
#define cin_set_queryprot                      33
#define cin_set_autoprot                       34
#define cin_set_plpres                         35
#define cin_set_plprot                         36
#define cin_set_pretty                         37
#define cin_set_nesting                        38
#define cin_set_code_area                      39
#define cin_set_value_area                     40
#define cin_set_dia_version                    41
#define cin_set_dia_target_langs               42
#define cin_set_timestamp                      43
#define cin_set_boolean                        44
#define cin_set_sqltime                        45
#define cin_set_history                        46
#define cin_set_controlpres                    47    /* overrides the plpres message */
    /* ============================================= */
    /* Number of SET Parameters                      */
    /* ============================================= */
#define mxin_setparms                          47
    /* ============================================= */
    /*     Constants for DATE and TIME masks         */
    /* ============================================= */
#define mxin_date_mask_string          mxsp_c50
#define cin_key_iso                     "ISO                                               "
#define mxin_key_iso                            3
#define cin_key_usa                     "USA                                               "
#define mxin_key_usa                            3
#define cin_key_eur                     "EUR                                               "
#define mxin_key_eur                            3
#define cin_key_jis                     "JIS                                               "
#define mxin_key_jis                            3
#define cin_key_int                     "INTERNAL                                          "
#define mxin_key_int                            8
    /* ============================================= */
    /*     Constants for Programm Version (xpl)      */
    /* ============================================= */
#define cin_k_prod                      "PROD"
#define cin_k_hist                      "HIST"
#define cin_k_test                      "TEST"
#define cin_k_work                      "WORK"
#define cin_k_all                       "ALL "
    /* ============================================= */
    /*     Constants for tin_packet_status           */
    /* ============================================= */
#define p_waiting                               0
#define p_reset                                 1
#define p_requested                             2
#define p_received                              3
    /* ============================================= */
    /*     Constants for I32 CODE MAPPING TABLES     */
    /* ============================================= */
#define cin_to_small                            1
#define cin_to_capital                          2
#define cin_to_ebcdic                           3
#define cin_to_ascii                            4
#define cin_charset_to_std                      5
#define cin_std_to_charset                      6
    /*========================================== */
    /* Constants for Logical Screen (VIN50)      */
    /*========================================== */
#define mxin_window_stack                       4

#if defined (MSDOS) || defined (WIN32)

    /*========================================== */
    /* for PC Config File                        */
    /*========================================== */
#define cin_pcconfiglist                       10
    /*========================================== */
    /* Windows Dialog Box IDs and other consts.  */
    /*========================================== */
#define cin_dlg_confirm1                    18001
#define cin_dlg_confirm2                    18002
#define cin_dlg_confirm3                    18003
#define cin_dlg_confirm4                    18004
#define cin_dlg_confirm5                    18005
#define cin_dlg_exitbox                     18100
#define cin_dlgexit_textfield                 101
#define cin_switch_logon                    18202
#define cin_dlg_logon                       18202
#define cin_dlg_standardbox                 18101
#define cin_win_modefield_end                  15

#endif

    /* Constants for vin25 */
#define cin_logon_nam_col                       2
#define cin_logon_inp_col                      17
#define cin_logon_un_line                      20
#define cin_logon_pw_line                      21
#define cin_logon_db_line                      22
#define cin_logon_locline                      23
    /* Calculate these constants using those above */
#define cin_logon_un_prefix                  2000    /* 100 * cin_logon_un_line */
#define cin_logon_pw_prefix                  2100    /* 100 * cin_logon_pw_line */
#define cin_logon_db_prefix                  2200    /* 100 * cin_logon_db_line */
#define cin_logon_locprefix                  2300    /* 100 * cin_logon_locline */

/******************************************
 *               T Y P E S                *
 ******************************************/

    /* ========================================= */
    /*  Initalize file names (see VIN60)         */
    /* ========================================= */

typedef enum tin_standardfiles_Enum
{
    tracefile,
    loadprotfile,
    dialogprotfile,
    queryprotfile,
    xuserfile,
    xparamfile,
    testprotfile,
    installprotfile,
    dbloadlogfile,
    dbextractlogfile
} tin_standardfiles_Enum;
typedef tin_standardfiles_Enum tin_standardfiles_Param;
typedef ENUM_TYPE_MSP00 (          tin_standardfiles, tin_standardfiles_Enum, dbextractlogfile, unsigned char);
    /* ================================ */
    /*     String Types                */
    /* ================================ */
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_c7, mxin_c7);
typedef CSTRING_TYPE_MSP00      (  tin_c7c, mxin_c7);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_c45, mxin_c45);
typedef CSTRING_TYPE_MSP00      (  tin_c45c, mxin_c45);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_c250, mxin_c250);
typedef CSTRING_TYPE_MSP00      (  tin_c250c, mxin_c250);
    /* ================================ */
    /*     Numeric Types               */
    /* ================================ */
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_parsid, mxin_parsid);
typedef CSTRING_TYPE_MSP00      (  tin_parsidc, mxin_parsid);

typedef struct                     tin_eget_options
{
    char                thoustoken;
    char                dectoken;
    tsp00_C2            filler;
    tsp00_Int4          scale;
    tsp00_Int4          scale_len;
    tsp00_Int4          scale_frac;
} tin_eget_options;
    /* ================================ */
    /*     Types for the Kernel        */
    /* ================================ */
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_vvalue, mxin_vvalue);
typedef CSTRING_TYPE_MSP00      (  tin_vvaluec, mxin_vvalue);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_get_buffer, mxin_get_buffer);
typedef CSTRING_TYPE_MSP00      (  tin_get_bufferc, mxin_get_buffer);

typedef enum tin_switch_type_Enum
{
    switch_on,
    switch_off
} tin_switch_type_Enum;
typedef tin_switch_type_Enum tin_switch_type_Param;
typedef ENUM_TYPE_MSP00 (          tin_switch_type, tin_switch_type_Enum, switch_off, unsigned char);

typedef enum tin_fetch_dir_Enum
{
    mf_first,
    mf_last,
    mf_next,
    mf_prev,
    mf_rest,
    mf_pos
} tin_fetch_dir_Enum;
typedef tin_fetch_dir_Enum tin_fetch_dir_Param;
typedef ENUM_TYPE_MSP00 (          tin_fetch_dir, tin_fetch_dir_Enum, mf_pos, unsigned char);
    /* ================================ */
    /*     Types for Logon (VIN25)      */
    /* ================================ */
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_gh_line, mxin_gh_line);
typedef CSTRING_TYPE_MSP00      (  tin_gh_linec, mxin_gh_line);
typedef tsp00_C20                  tin_comp_label;
    /* =================================== */
    /*     Types for switch to OS (VIN71)  */
    /* =================================== */

typedef enum tin_i71_state_Enum
{
    i71_no_exec,
    i71_is_exec,
    i71_executed,
    i71_error
} tin_i71_state_Enum;
typedef tin_i71_state_Enum tin_i71_state_Param;
typedef ENUM_TYPE_MSP00 (          tin_i71_state, tin_i71_state_Enum, i71_error, unsigned char);
    /* =================================== */
    /*     Types for REPORT                */
    /* =================================== */

typedef enum tin_report_mode_Enum
{
    r_master,
    r_detail,
    r_normal,
    r_dialog
} tin_report_mode_Enum;
typedef tin_report_mode_Enum tin_report_mode_Param;
typedef ENUM_TYPE_MSP00 (          tin_report_mode, tin_report_mode_Enum, r_dialog, unsigned char);
    /* ====================================== */
    /*     Types for the virtual terminal     */
    /* ====================================== */
