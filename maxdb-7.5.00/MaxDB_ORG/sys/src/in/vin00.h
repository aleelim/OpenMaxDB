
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

#ifndef GSP00_H
#include "gsp00.h"
#endif

#ifndef GGG00_H
#include "ggg00.h"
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
typedef char                       tin_vt_releasemode;
    /* vt_unknown..vt_end_key   E.Stils 12.08.93 */

typedef enum tin_ls_releasemode_Enum
{
    f1,
    f2,
    f3,
    f4,
    f5,
    f6,
    f7,
    f8,
    f9,
    f10,
    f11,
    f12,
    f_help,
    f_up,
    f_down,
    f_enter,
    f_clear,
    f_left,
    f_right,
    f_pick,
    f_put,
    f_mark,
    f_select,
    f_move,
    f_copy,
    f_insert,
    f_delete,
    f_top,
    f_bottom,
    f_cursor_home,
    f_cursor_end,
    f_cursor_bol,
    f_cursor_eol,
    f_cancel,
    f_undo,
    f_cmd,
    f_file_open,
    f_file_save,
    f_exit,
    f_print,
    f_find,
    f_replace,
    f_local,
    f_hscroll,
    f_vscroll,
    f_mouse_dbl,
    f_mouse_up,
    f_mouse_down,
    f_control,
    f_end
} tin_ls_releasemode_Enum;
typedef tin_ls_releasemode_Enum tin_ls_releasemode_Param;
typedef ENUM_TYPE_MSP00 (          tin_ls_releasemode, tin_ls_releasemode_Enum, f_end, unsigned char);

typedef enum tin_keyboard_type_Enum
{
    k_standard,
    k_extended
} tin_keyboard_type_Enum;
typedef tin_keyboard_type_Enum tin_keyboard_type_Param;
typedef ENUM_TYPE_MSP00 (          tin_keyboard_type, tin_keyboard_type_Enum, k_extended, unsigned char);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_ls_sk_label, csp_lslabel);
typedef CSTRING_TYPE_MSP00      (  tin_ls_sk_labelc, csp_lslabel);
typedef ARRAY_TYPE_MSP00 (         tin_vt_softkeys, tin_ls_sk_label, csp_sk_number);

typedef struct                     tin_display_range
{
    tsp00_Int4          total_begin;
    tsp00_Int4          total_end;
    tsp00_Int4          displ_begin;
    tsp00_Int4          displ_end;
} tin_display_range;

typedef enum tin_ls_fmode_Enum
{
    ls_input,
    ls_dbcs,
    ls_mixed,
    ls_continued
} tin_ls_fmode_Enum;
typedef tin_ls_fmode_Enum tin_ls_fmode_Param;
typedef ENUM_TYPE_MSP00 (          tin_ls_fmode, tin_ls_fmode_Enum, ls_continued, unsigned char);

#if defined (VMSP) || defined (VMS)

    /* ============================================= */
    /*            Range and Set definitions          */
    /* ============================================= */
typedef unsigned short             tin_natural;
typedef char                       tin_screencount;
typedef char                       tin_prefix_col;
typedef char                       tin_title_num;
typedef short                      tin_prtline_pos;
typedef char                       tin_set_id;
typedef char                       tin_sep_length;
typedef short                      tin_copy_range;
typedef char                       tin_ls_part;
typedef char                       tin_ls_attribute_index;
typedef char                       tin_window_level;
typedef SMALLSET_TYPE_MSP00 (      tin_mxin_dbs_set, int, mxin_dbs);
typedef SET_TYPE_MSP00 (           tin_show_set, tin_set_id, mxin_setparms, 7);
typedef SET_TYPE_MSP00 (           tin_ls_key_set, tin_ls_releasemode_Enum, f_end, 8);
typedef SMALLSET_TYPE_MSP00 (      tin_ls_fieldmode, tin_ls_fmode_Enum, ls_continued);

#else


#if defined (SCO)

typedef unsigned short             tin_natural;

#else

typedef tsp00_Int2                 tin_natural;

#endif

typedef char                       tin_screencount;
typedef char                       tin_prefix_col;
typedef char                       tin_title_num;
typedef short                      tin_prtline_pos;
typedef char                       tin_set_id;
typedef char                       tin_sep_length;
typedef short                      tin_copy_range;
typedef char                       tin_ls_part;
typedef char                       tin_ls_attribute_index;
typedef char                       tin_window_level;
typedef SMALLSET_TYPE_MSP00 (      tin_mxin_dbs_set, int, mxin_dbs);
typedef SET_TYPE_MSP00 (           tin_show_set, tin_set_id, mxin_setparms, 7);
typedef SET_TYPE_MSP00 (           tin_ls_key_set, tin_ls_releasemode_Enum, f_end, 8);
typedef SMALLSET_TYPE_MSP00 (      tin_ls_fieldmode, tin_ls_fmode_Enum, ls_continued);

#endif

    /* ============================================= */
    /* Types for the tool-internal editor            */
    /* ============================================= */

typedef enum tin_edit_key_Enum
{
    edk_nothing,
    edk_enter,
    edk_mark,
    edk_clear,
    edk_insert,
    edk_delete,
    edk_pick,
    edk_put,
    edk_splitjoin,
    edk_print,
    edk_down,
    edk_up,
    edk_top,
    edk_bottom,
    edk_home,
    edk_end,
    edk_left,
    edk_right,
    edk_hscroll,
    edk_vscroll,
    edk_save,
    edk_open
} tin_edit_key_Enum;
typedef tin_edit_key_Enum tin_edit_key_Param;
typedef ENUM_TYPE_MSP00 (          tin_edit_key, tin_edit_key_Enum, edk_open, unsigned char);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_screenline, mxin_screenline);
typedef CSTRING_TYPE_MSP00      (  tin_screenlinec, mxin_screenline);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_eform_buffer, mxin_eform_buffer);
typedef CSTRING_TYPE_MSP00      (  tin_eform_bufferc, mxin_eform_buffer);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_small_eform_buffer, mxin_small_eform_buffer);
typedef CSTRING_TYPE_MSP00      (  tin_small_eform_bufferc, mxin_small_eform_buffer);
typedef tin_screenline             tin_eline;
typedef tin_screenlinec            tin_elinec;
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_double_eline, mxin_double_eline);
typedef CSTRING_TYPE_MSP00      (  tin_double_elinec, mxin_double_eline);

typedef enum tin_edit_cmd_type_Enum
{
    e_no_cmd,
    e_ins,
    e_del,
    e_copy,
    e_move,
    e_rshift,
    e_lshift,
    e_dupl,
    e_ftarget,
    e_ptarget,
    e_center,
    e_illegal_cmd,
    e_dark,
    e_visible
} tin_edit_cmd_type_Enum;
typedef tin_edit_cmd_type_Enum tin_edit_cmd_type_Param;
typedef ENUM_TYPE_MSP00 (          tin_edit_cmd_type, tin_edit_cmd_type_Enum, e_visible, unsigned char);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_prefix_content, mxin_prefix_content);
typedef CSTRING_TYPE_MSP00      (  tin_prefix_contentc, mxin_prefix_content);

typedef struct                     tin_prefix_line
{
    tin_prefix_content  content;
    tin_edit_cmd_type   op;
    pasbool             block_cmd;
    tsp00_C2            filler;
    tin_natural         arg;
    tin_natural         eline_nr;
} tin_prefix_line;
typedef ARRAY_TYPE_MSP00 (         tin_prefix_lines, tin_prefix_line, mxin_prefix);

typedef struct                     tin_prefix_type
{
    tin_natural         length;
    tin_prefix_lines    line;
} tin_prefix_type;

typedef struct                     tin_screen_position
{
    tin_natural         lines;
    tin_natural         cols;
    tin_natural         line_pos;
    tin_natural         col_pos;
} tin_screen_position;
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_cmd_pool, mxin_cmd_pool);
typedef CSTRING_TYPE_MSP00      (  tin_cmd_poolc, mxin_cmd_pool);
typedef ARRAY_TYPE_MSP00 (         tin_sform, tin_screenline, mxin_sform_lines);
typedef tsp00_C12                  tin_mode_field;
typedef tsp00_C40                  tin_text_field;
typedef tsp00_KnlIdentifier        tin_user_field;
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_pickobject, mxin_pickobject);
typedef CSTRING_TYPE_MSP00      (  tin_pickobjectc, mxin_pickobject);

typedef struct                     tin_eform_vars
{
    tin_natural         size;
    tin_natural         elength;
    tin_natural         lines;
    tin_natural         act_line;
    tin_natural         act_pos;
    tin_natural         text_offset;
} tin_eform_vars;

typedef struct                     tin_pick_buffer
{
    tin_eform_vars      pick_vars;
    tin_pickobject      content;
    tsp00_Int2          blockwidth;
    tsp00_Int2          filler;
} tin_pick_buffer;

typedef struct                     tin_cmd_type
{
    tin_natural         length;
    tin_screenline      content;
    pasbool             filler;
} tin_cmd_type;

typedef struct                     tin_cmd_stack
{
    tin_eform_vars      cvars;
    tin_natural         cp;
    tin_cmd_pool        cbuf;
    tsp00_C3            filler;
} tin_cmd_stack;
    /* ============================================= */
    /* Types of editor source global variables       */
    /* ============================================= */

typedef enum tin_edit_msg_Enum
{
    ok_msg,
    unknown_ecmd,
    unknown_relkey,
    copy_pending,
    move_pending,
    del_pending,
    dupl_pending,
    shift_pending,
    target_pending,
    dark_pending,
    ambiguous_targets,
    eform_overflow,
    eform_underflow,
    left_truncated,
    right_truncated,
    top_reached,
    bottom_reached,
    printer_not_ok,
    file_error,
    default_pf,
    no_target,
    option_error,
    slash_missing,
    no_copy,
    not_implemented,
    prefix_overflow,
    no_pick,
    pick_done,
    buf_empty,
    no_info,
    ok_change,
    no_change,
    li_trunc,
    print_enqueued,
    print_out,
    no_print,
    eform_empty,
    ok_copy,
    red_cmd,
    wrap_on,
    wrap_off,
    wrap_overflow,
    line_overflow,
    pr_prot,
    wrong_csrpos
} tin_edit_msg_Enum;
typedef tin_edit_msg_Enum tin_edit_msg_Param;
typedef ENUM_TYPE_MSP00 (          tin_edit_msg, tin_edit_msg_Enum, wrong_csrpos, unsigned char);
typedef tsp00_C3                   tin_eline_no;
typedef tsp00_C6                   tin_erg_no;

typedef enum tin00_target_kind__Enum
{
    ptarget,
    ftarget
} tin00_target_kind__Enum;
typedef tin00_target_kind__Enum tin00_target_kind__Param;

typedef enum tin00_error_type__Enum
{
    cmd_error,
    relkey_error,
    ocmd_error
} tin00_error_type__Enum;
typedef tin00_error_type__Enum tin00_error_type__Param;

typedef struct                     tin_edit_work_area
{
    tin_prefix_type     prefix;
    tin_keyboard_type   term_type;
    pasbool             csr_set_by_user;
    pasbool             csr_switch;
    pasbool             insert_mode;
    tin_natural         ecols_on_screen;
    tin_natural         first_edit_scol;
    tin_natural         insert_line;
    tin_natural         insert_scol;
    tin_natural         target_line;
    tin_natural         error_line;
    pasbool             insert_before;
    pasbool             target_found;
    ENUM_VAR_MSP00 (          target_kind, tin00_target_kind__Enum, ftarget, unsigned char);
    pasbool             error_found;
    tin_edit_msg        msg_id;
    ENUM_VAR_MSP00 (          error_type, tin00_error_type__Enum, ocmd_error, unsigned char);
    pasbool             mark1;
    pasbool             mark2;
    tin_natural         mark1_line;
    tin_natural         mark1_scol;
    tin_natural         mark2_line;
    tin_natural         mark2_scol;
    tin_natural         cmd_line;
    tin_natural         last_search_line;
    tin_natural         last_search_col;
    tin_cmd_type        last_search_cmd;
    tin_natural         pf_msg_pos;
    tin_natural         lines_on_screen;
    tin_natural         cols_on_screen;
    pasbool             e_cmd;
    pasbool             print_now;
    pasbool             double_edit;
    tsp00_Uint1         current_eform;
    tsp00_Uint1         screen_no;
    pasbool             print_prot;
    tsp00_C2            filler2;
} tin_edit_work_area;

typedef struct                     tin_ed_winmark_type
{
    tsp00_VtMark        mode;
    tsp00_VtRectangle   mark;
} tin_ed_winmark_type;
    /* ============================================= */
    /* Popup types VIN17                             */
    /* ============================================= */

typedef struct                     tin_popup_record
{
    integer             used;
    ARRAY_VAR_MSP00 (         popup_set, pasbool, cin_max_choice);
    pasbool             only_one;
} tin_popup_record;
    /*============================== */
    /*  M E S S A G E   C A L L S   */
    /*============================== */
typedef integer                    tin_msg_number;
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_parms_buffer, mxin_parms_buffer);
typedef CSTRING_TYPE_MSP00      (  tin_parms_bufferc, mxin_parms_buffer);

typedef struct                     tin_msg_parms
{
    tin_natural         length;
    tin_parms_buffer    buffer;
} tin_msg_parms;
typedef tsp00_C3                   tin_language_id;
typedef tsp00_C12                  tin_component_id;

typedef enum tin_msg_type_Enum
{
    long_msg,
    short_msg,
    crash_msg
} tin_msg_type_Enum;
typedef tin_msg_type_Enum tin_msg_type_Param;
typedef ENUM_TYPE_MSP00 (          tin_msg_type, tin_msg_type_Enum, crash_msg, unsigned char);

typedef struct                     tin_msg_key
{
    tsp00_Int2          next;
    tsp00_Int2          prev;
    tsp00_Int2          key;
    tsp00_Int2          index;
} tin_msg_key;
    /*==============================*/
    /*     H E L P   C A L L S      */
    /*==============================*/
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_help_text_id, mxin_help_text_id);
typedef CSTRING_TYPE_MSP00      (  tin_help_text_idc, mxin_help_text_id);

typedef struct                     tin_bookmark_hid
{
    tin_help_text_id    bookmark_hid;
    pasbool             bookmark_act;
    tsp00_C3            filler1;
} tin_bookmark_hid;

typedef struct                     tin_example_hid
{
    tin_help_text_id    example_hid;
    tin_natural         example_first;
    tin_natural         example_last;
    pasbool             example_set;
    tsp00_C3            filler1;
} tin_example_hid;
    /*================================*/
    /* identifiziert einen Help-Text  */
    /* fuer eine bestimmte Komponente */
    /*================================*/
    /*============================== */
    /*   R E P O R T    C A L L S    */
    /*============================== */
    /* ========================================================= */
    /* the following types are used in the i50report interface   */
    /* ========================================================= */
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_format_buffer, mxin_format_buffer);
typedef CSTRING_TYPE_MSP00      (  tin_format_bufferc, mxin_format_buffer);

typedef enum tin_connect_status_Enum
{
    rc_ok,
    rc_dbms_start_required,
    rc_too_many_users,
    rc_restart_required,
    rc_logon_required,
    rc_user_or_pswd_illegal,
    rc_crash,
    rc_timeout,
    rc_too_many_databases,
    rc_unknown_symbolic_dbname,
    rc_implicit_release
} tin_connect_status_Enum;
typedef tin_connect_status_Enum tin_connect_status_Param;
typedef ENUM_TYPE_MSP00 (          tin_connect_status, tin_connect_status_Enum, rc_implicit_release, unsigned char);

typedef struct                     tin_easydiarep_parms
{
    tin_connect_status  d_db_status;
    pasbool             d_session_end;
    tin_ls_key_set      e_ret_keys;
    tin_ls_releasemode  e_rel_key;
    tsp00_Int4          ul_rowno;
    tsp00_Int4          ul_colno;
} tin_easydiarep_parms;
    /*================================== */
    /*  G L O B A L  V A R I A B L E S  */
    /*================================== */
typedef tsp00_C20                  tin_null_string;
typedef tsp00_C20                  tin_sep_string;

typedef struct                     tin_bool_presentation
{
    tsp00_C10           truestr;
    tsp00_C10           falsestr;
} tin_bool_presentation;
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_msgpoolbuf, mxin_msgpoolbuf);
typedef CSTRING_TYPE_MSP00      (  tin_msgpoolbufc, mxin_msgpoolbuf);

typedef struct                     tin_msgpool
{
    tin_msgpoolbuf      buf;
    tin_eform_vars      evars;
} tin_msgpool;
typedef ARRAY_TYPE_MSP00 (         tin_msgkeys, tin_msg_key, mxin_msgkeys);

typedef struct                     tin_msg_tab
{
    tin_language_id     lang;
    pasbool             table_ok;
    pasbool             packet_free;
    tsp00_C1            filler;
    tsp00_Int2          first;
    tsp00_Int2          last;
    tsp00_Int2          empty;
    tin_parsid          parsid;
    ARRAY_VAR_MSP00 (         bufpos, tsp00_Int2, 4);
    tin_msgkeys         messages;
    tin_msgpool         msgpool;
} tin_msg_tab;

typedef struct                     tin_msgnos
{
    tsp00_Int2          len;
    ARRAY_VAR_MSP00 (         buf, tsp00_Int2, mxin_msgnos);
} tin_msgnos;

typedef enum tin_user_privilege_Enum
{
    no_data,
    private_data,
    public_data
} tin_user_privilege_Enum;
typedef tin_user_privilege_Enum tin_user_privilege_Param;
typedef ENUM_TYPE_MSP00 (          tin_user_privilege, tin_user_privilege_Enum, public_data, unsigned char);
    /**/
    /* virtueller Drucker  */
    /* M.Reinecke 26.06.92 */
    /**/

typedef enum tin_vp_status_Enum
{
    vp_not_open,
    vp_open,
    vp_reset,
    vp_used
} tin_vp_status_Enum;
typedef tin_vp_status_Enum tin_vp_status_Param;
typedef ENUM_TYPE_MSP00 (          tin_vp_status, tin_vp_status_Enum, vp_used, unsigned char);

typedef enum tin_vp_style_Enum
{
    vp_trunc,
    vp_split,
    vp_wrap
} tin_vp_style_Enum;
typedef tin_vp_style_Enum tin_vp_style_Param;
typedef ENUM_TYPE_MSP00 (          tin_vp_style, tin_vp_style_Enum, vp_wrap, unsigned char);

typedef enum tin_vp_titletyp_Enum
{
    vp_toptitle,
    vp_bottitle
} tin_vp_titletyp_Enum;
typedef tin_vp_titletyp_Enum tin_vp_titletyp_Param;
typedef ENUM_TYPE_MSP00 (          tin_vp_titletyp, tin_vp_titletyp_Enum, vp_bottitle, unsigned char);

typedef struct                     tin_vp_pdtpos
{
    tin_vp_titletyp     tlinetyp;
    tin_title_num       tlinenum;
    tin_prtline_pos     tlinepos;
} tin_vp_pdtpos;

typedef struct                     tin_vp_title
{
    ARRAY_VAR_MSP00 (         tline, tsp00_PrtLine, cin_maxtitleline);
    ARRAY_VAR_MSP00 (         tlinelen, tin_natural, cin_maxtitleline);
    tin_natural         fill_nat;
    ARRAY_VAR_MSP00 (         tlinefeed, tsp00_VpLinefeeds, cin_maxtitleline);
    pasbool             fill_enum;
} tin_vp_title;

typedef struct                     tin_vp_record
{
    tsp00_PrtName       pr_name;
    tin_natural         act_page;
    tin_natural         act_line;
    tin_vp_title        top_title;
    tin_vp_title        bot_title;
    tin_vp_pdtpos       page_pos;
    tin_vp_pdtpos       date_pos;
    tin_vp_pdtpos       time_pos;
    tin_vp_status       status;
    tin_vp_style        style;
    tsp00_C2            filler;
} tin_vp_record;
    /* virtuelles Terminal */

typedef struct                     tin_ed_record
{
    tin_natural         elines_on_screen;
    tin_natural         ecols_on_screen;
    tin_natural         first_edit_scol;
    tsp00_C2            filler;
} tin_ed_record;
    /*================================================ */
    /*   Types for VIN40/VIN41 (format masks)          */
    /*================================================ */

typedef enum tin_mk_p_error_Enum
{
    mk_ok,
    empty,
    wrong_digitnumber,
    double_definition,
    quotes_not_closed,
    wrong_pos,
    mask_too_long
} tin_mk_p_error_Enum;
typedef tin_mk_p_error_Enum tin_mk_p_error_Param;
typedef ENUM_TYPE_MSP00 (          tin_mk_p_error, tin_mk_p_error_Enum, mask_too_long, unsigned char);

typedef enum tin_mk_w_error_Enum
{
    mk_w_ok,
    var_too_long,
    mk_ill_var
} tin_mk_w_error_Enum;
typedef tin_mk_w_error_Enum tin_mk_w_error_Param;
typedef ENUM_TYPE_MSP00 (          tin_mk_w_error, tin_mk_w_error_Enum, mk_ill_var, unsigned char);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tin_date_mask_string, mxin_date_mask_string);
typedef CSTRING_TYPE_MSP00      (  tin_date_mask_stringc, mxin_date_mask_string);

typedef enum tin_dmtype_Enum
{
    dm_free,
    dm_iso,
    dm_usa,
    dm_eur,
    dm_jis,
    dm_int
} tin_dmtype_Enum;
typedef tin_dmtype_Enum tin_dmtype_Param;
typedef ENUM_TYPE_MSP00 (          tin_dmtype, tin_dmtype_Enum, dm_int, unsigned char);

typedef struct                     tin_date_mask
{
    tin_natural         mlen;
    tin_natural         tlen;
    tin_dmtype          dm_type;
    tin_date_mask_string msk;
    tsp00_C1            filler;
} tin_date_mask;
    /*=============================================== */
    /* Check for not allowed SQL statements (VIN20/21 */
    /*=============================================== */

typedef enum tin_check_sql_Enum
{
    cs_nothing_special,
    cs_commit,
    cs_connect,
    cs_crosstab,
    cs_dbproc,
    cs_delete,
    cs_explain,
    cs_fetch,
    cs_mfetch,
    cs_release,
    cs_rollback,
    cs_select,
    cs_select_direct,
    cs_select_first,
    cs_select_last,
    cs_select_next,
    cs_select_prev,
    cs_set_format,
    cs_set_language,
    cs_set_role,
    cs_set_session,
    cs_set_others,
    cs_show,
    cs_update,
    cs_update_stat
} tin_check_sql_Enum;
typedef tin_check_sql_Enum tin_check_sql_Param;
typedef ENUM_TYPE_MSP00 (          tin_check_sql, tin_check_sql_Enum, cs_update_stat, unsigned char);
    /*========================================== */
    /* Types for SET (VIN06 - 09)                */
    /*========================================== */

typedef enum tin_editor_type_Enum
{
    prefix_left,
    prefix_right,
    no_prefix,
    vax
} tin_editor_type_Enum;
typedef tin_editor_type_Enum tin_editor_type_Param;
typedef ENUM_TYPE_MSP00 (          tin_editor_type, tin_editor_type_Enum, vax, unsigned char);
    /* ========================================= */
    /* including types for Screen Attributes     */
    /* ========================================= */

typedef struct                     tin_attr_record
{
    tsp00_VtAttrib      attribut;
    tsp00_VtColor       foreground;
    tsp00_VtColor       background;
    tsp00_C1            filler;
} tin_attr_record;
typedef ARRAY_TYPE_MSP00 (         tin_attr_array, tin_attr_record, cin_maxattr);

typedef struct                     tin_attrparm
{
    tsp00_Name          attr_name;
    tsp00_C2            filler;
    tin_attr_array      attr_array;
} tin_attrparm;

typedef struct                     tin_attrset_type
{
    integer             count;
    integer             act_attr;
    ARRAY_VAR_MSP00 (         attrset, tin_attrparm, cin_max_ap);
} tin_attrset_type;

typedef struct                     tin_printerparms
{
    tsp00_Name          formatname;
    tsp00_C2            filler1;
    tsp00_PrtName       printer;
    integer             pagelength;
    integer             pagewidth;
    integer             tmargin;
    integer             bmargin;
    integer             lmargin;
    integer             rmargin;
    pasbool             newpage;
    tsp00_C3            filler2;
} tin_printerparms;

typedef struct                     tin_pset_type
{
    integer             count;
    integer             act_print;
    ARRAY_VAR_MSP00 (         printerset, tin_printerparms, cin_max_ap);
} tin_pset_type;

typedef struct                     tin_set_parms_record
{
    pasbool             change;
    tin_language_id     language;
    tin_null_string     null;
    tin_bool_presentation bool_presentation;
    tsp_decimal_presentation decimal;
    tin_date_mask       date;
    tin_date_mask       time;
    tin_date_mask       timestamp;
    tin_sep_string      sep;
    tin_sep_length      l_sep;
    tsp00_Name          act_print_name;
    tin_pset_type       printformat;
    tin_copy_range      copy;
    tin_attrset_type    presentation;
    tsp00_C40           syseditor;
    tin_editor_type     editor;
    pasbool             numeric_prefix;
    tsp00_Name          lopres;
    tsp00_VFilename     loadprot;
    tsp00_Int4          transize;
    tsp00_Name          yepres;
    tsp00_C40           lt_pres;
    tsp00_C40           le_pres;
    tsp00_C40           gt_pres;
    tsp00_C40           ge_pres;
    tsp00_C40           eq_pres;
    tsp00_C40           ne_pres;
    tsp00_C40           not_pres;
    tsp00_C40           in_pres;
    tsp00_C40           betw_pres;
    tsp00_C40           sounds_pres;
    char                delimiter;
    char                fillchar;
    char                graficchar;
    pasbool             ignore_case;
    pasbool             actualize_menu;
    tsp00_Name          qupres;
    tsp00_VFilename     queryprot;
    pasbool             autoprot;
    tsp00_Name          plpres;
    tsp00_VFilename     plprot;
    pasbool             pretty;
    tsp00_Uint1         nesting;
    pasbool             sqltime;
    pasbool             history;
    tsp00_Int4          code_area;
    tsp00_Int4          value_area;
    tsp00_C4            dia_version;
    tsp00_C24           dia_target_langs;
} tin_set_parms_record;
    /*========================================== */
    /* Types for code mapping tables             */
    /*========================================== */
    /* for ASCII/EBCDIC, UPPER/LOWER   */
    /* and Standard/Charset variants    */
typedef ARRAY_TYPE_MSP00 (         tin_code_tables, tsp00_Ctable, cin_std_to_charset - cin_to_small + 1);
    /* for Multibyte <-> UNICODE       */

typedef struct                     tin_multibyte_tables
{
    tsp8_encodings_ptr  encodings_ptr;
    tsp00_Int2          encoding_cnt;
    tsp00_KnlIdentifier dblang;
    tsp00_Int2          dblang_idx;
    tsp00_Uint1         unicode_type;
    tsp00_Uint1         filler;
} tin_multibyte_tables;
    /*========================================== */
    /* Types for the Logical Screen              */
    /*========================================== */
typedef char                       tin_prog_function;
typedef ARRAY_TYPE_MSP00 (         tin_key_labels_tab, tin_ls_sk_label, f_down - f1 + 1);
typedef ARRAY_TYPE_MSP00 (         tin_key_comments_tab, tsp00_Int2, f_down - f1 + 1);
typedef ARRAY_TYPE_MSP00 (         tin_key_map, tin_vt_releasemode, f_down - f1 + 1);

typedef struct                     tin_ls_key_type
{
    tin_ls_key_set      activated;
    tin_ls_key_set      active_marked;
    tin_ls_key_set      highlighted;
    tin_key_labels_tab  key_labels;
    tin_key_comments_tab key_comments;
    tsp00_C2            filler1;
    tin_key_map         key_map;
    pasbool             filler2;
} tin_ls_key_type;

typedef struct                     tin_ls_position
{
    tin_screencount     screen_nr;
    tin_ls_part         screen_part;
    tsp00_C2            filler;
    tin_natural         scol;
    tin_natural         sline;
} tin_ls_position;

typedef struct                     tin_ls_fieldtype
{
    tin_ls_attribute_index field_att;
    tin_ls_fieldmode    fieldmode;
    tsp00_C2            filler;
} tin_ls_fieldtype;

typedef struct                     tin_ls_fieldatt
{
    tsp00_VtColor       background;
    tin_ls_fieldmode    fieldmode;
    tsp00_VtColor       foreground;
    tsp00_VtAttrib      field_att;
} tin_ls_fieldatt;

typedef struct                     tin_screen_window
{
    tin_ls_position     first_pos;
    tin_natural         lines;
    tin_natural         cols;
} tin_screen_window;

typedef struct                     tin_win_options
{
    tin_ls_fieldtype    frame_ft;
    tin_ls_fieldtype    background_ft;
    pasbool             with_frame;
    tin_ls_part         background_part;
    tsp00_C2            filler;
} tin_win_options;

typedef struct                     tin_ls_parms
{
    pasbool             reset_changed_bit;
    pasbool             standard_attributes;
    pasbool             change_backgr_attr;
    tsp00_C1            filler;
    tin_ls_position     mark_begin;
    tin_ls_position     mark_end;
    tsp00_VtKeyStroke   key;
    tin_ls_position     mouse_pos;
    tsp00_Int4          scroll_dir;
} tin_ls_parms;

typedef struct                     tin_vt_record
{
    tsp00_Int4          vt_ref;
    pasbool             ok;
    tsp00_C3            filler;
    tsp00_VtOptions     opt;
    tin_ls_parms        parms;
    tin_win_options     wopt;
    tsp00_TerminalDescription desc;
    tsp00_ErrText       vt_errtxt;
} tin_vt_record;

typedef struct                     tin_ls_window
{
    tsp00_Int4          first_line;
    tsp00_Int4          last_line;
    tsp00_Int4          first_col;
    tsp00_Int4          last_col;
} tin_ls_window;
typedef ARRAY_TYPE_MSP00 (         tin_ls_description, tin_ls_window, cin_ls_sysline - cin_ls_basic_window + 1);

typedef struct                     tin_ls_record
{
    tin_screencount     nr_screens;
    ARRAY_VAR_MSP00 (         description, tin_ls_description, mxin_screens);
    tin_ls_position     cursorpos;
    tin_ls_releasemode  fctline_cursor;
    tsp00_C3            filler;
} tin_ls_record;

typedef struct                     tin_ls_input_field
{
    pasbool             changed;
    tin_screenline      buf;
    tsp00_Int2          len;
    tin_ls_position     fld_pos;
    tin_natural         left_trunc;
    tin_natural         right_trunc;
} tin_ls_input_field;

typedef struct                     tin_screen_frame
{
    tsp00_OnlineHeader  header;
    tin_screenline      info_msg;
    tin_screenline      sys_msg;
    tin_natural         upper_margin;
    tin_natural         left_margin;
    tin_natural         bright_line;
    tin_natural         max_lines;
    tin_natural         max_cols;
    pasbool             is_error;
    tsp00_C3            filler1;
} tin_screen_frame;

typedef struct                     tin_display_parms
{
    ARRAY_VAR_MSP00 (         frame, tin_screen_frame, mxin_screens);
    tin_screen_position screen_pos;
    tin_ls_position     csr_pos;
    tin_screencount     active_screen;
    tin_pick_buffer     pick;
    pasbool             split_screen;
    pasbool             my_layout;
    pasbool             changed;
    pasbool             wrap;
    tsp00_C2            filler;
} tin_display_parms;
    /* This is a help type for the VIN5* procedures */

typedef enum tin_terminal_type_Enum
{
    t_3270,
    dap4x,
    pc_terminal,
    win_terminal,
    unknown_terminal
} tin_terminal_type_Enum;
typedef tin_terminal_type_Enum tin_terminal_type_Param;
typedef ENUM_TYPE_MSP00 (          tin_terminal_type, tin_terminal_type_Enum, unknown_terminal, unsigned char);
typedef tsp00_Line                *tin_lineaddr;
typedef ARRAY_TYPE_MSP00 (         tin_packet_stat_array, tsp00_Uint1, 2);
    /**/
    /* alternate use of both packets in LOAD, prevent access */
    /* by SET, HELP, MESSAGE-READ etc.                       */
    /* tsp00_Uint1: See the constants for tin_packet_status     */
    /*           p_waiting, p_reset, p_requested, p_received */

typedef struct                     tin_i20_vars
{
    tsp00_SwapKind      swap;
    tsp00_CodeType      code_type;
    tin_component_id    comp;
    tsp4_component      comp_enum;
    tsp00_C3            filler1;
    tsp00_C5            appl_version;
    tsp00_C3            application;
    tsp00_Int2          errcode;
    tsp00_C70           errmsg;
} tin_i20_vars;

typedef struct                     tin_i32_vars
{
    tin_code_tables     transtables;
} tin_i32_vars;
    /* i50_vars */

typedef struct                     tin_ls_internal_window
{
    tin_natural         first_line;
    tin_natural         first_col;
    tin_natural         length;
    tin_natural         width;
} tin_ls_internal_window;

typedef struct                     tin_win_stack_element
{
    tin_screencount     screen_nr;
    tin_ls_description  description;
    tin_ls_part         defined_part;
    pasbool             with_windowframe;
    tsp00_C2            filler;
} tin_win_stack_element;

typedef struct                     tin_win_stack
{
    tin_window_level    level;
    ARRAY_VAR_MSP00 (         stack, tin_win_stack_element, mxin_window_stack);
} tin_win_stack;

typedef struct                     tin_i50_vars
{
    tin_ls_internal_window window;
    tsp00_Int4          curr_sno;
    tsp00_Int4          curr_row;
    tsp00_Int4          curr_col;
    tsp00_HifParms      hif;
    tin_win_stack       stack;
    pasbool             new_value;
    tin_ls_part         defined_part;
    pasbool             with_windowframe;
    tsp00_C1            filler;
} tin_i50_vars;
typedef tsp00_C4                   tin_kernel_session;

typedef struct                     tin_packet_control
{
    tsp1_packet_ptr     snd_packet_ptr;
    tsp1_packet_ptr     rcv_packet_ptr;
    tsp1_segment_ptr    curr_segm_ptr;
    tsp1_part_ptr       curr_part_ptr;
    tsp00_Uint1         packet_stat;
    tsp00_C3            filler;
} tin_packet_control;
typedef tin_packet_control        *tin_packet_control_ptr;

typedef struct                     tin_sql_session
{
    pasbool             is_connected;
    tsp00_Service       service;
    tsp00_Int4          reference;
    tin_kernel_session  ksession;
    tsp00_NodeId        nodeid;
    tsp00_KnlIdentifier user_ident;
    tsp00_KnlIdentifier group_id;
    tsp00_KnlIdentifier connect_id;
    tsp00_KnlIdentifier local_sysdba;
    tsp00_KnlIdentifier system_user;
    tin_user_privilege  user_priv;
    tsp00_CryptPw       password;
    tsp00_DbName        serverdb;
    tsp00_DbName        symbolic_dbname;
    tsp00_Int2          isolationlevel;
    tsp00_Int2          timeout;
    tsp00_Int2          cachelimit;
    tsp00_SqlMode       sqlmode;
    tsp1_sqlmode        sql_mode;
    tin_connect_status  connect_status;
    pasbool             as_utility;
    pasbool             nolog_session;
    integer             curr_packet;
    integer             packet_nesting;
    pasbool             is_unicode_db;
    tsp00_C3            sfiller1;
    tsp00_Int4          sfiller2;
    ARRAY_VAR_MSP00 (         packet_control, tin_packet_control, cin_maxpackets);
} tin_sql_session;
    /*========================================== */
    /*        Global Variable i01_g^             */
    /*========================================== */
typedef tsp00_Addr                 tin_acv_address;
    /* Dummy Pointer for all_command_glob ( VAK00 ) */

typedef struct                     tin_global_in_record
{
    tsp00_Int4          dbno;
    ARRAY_VAR_MSP00 (         session, tin_sql_session, mxin_dbs);
    tin_packet_control_ptr sql_ptr;
    tin_set_parms_record set_parms;
    tin_i20_vars        i20;
    tin_i32_vars        i32;
    tin_multibyte_tables multibyte;
    tin_bookmark_hid    bookmark;
    tin_example_hid     example;
    tsp00_BoolAddr      cancelb_ptr;
    tin_msg_tab         msg_tab;
    tin_vp_record       vp;
    tin_vt_record       vt;
    tin_ls_record       ls;
    tin_i50_vars        i50;
    tin_ls_key_type     key_type;
    tsp00_C2            filler2;
    tin_cmd_stack       com_stack;
    pasbool             is_batch;
    tsp00_Int4          vf_pool_ptr;
    integer             global_end;
} tin_global_in_record;
typedef tin_global_in_record      *tin_global_in_vars;
    /*========================================== */
    /* Types for TEST/TRACE (VMT90ff.)           */
    /*========================================== */
typedef ARRAY_TYPE_MSP00 (         tin_name_array, tsp00_Name, 20);
typedef ARRAY_TYPE_MSP00 (         tin_filename_array, tsp00_VFilename, 10);
    /* ============================================= */
    /*     Types for VMT time measuring              */
    /* ============================================= */

typedef struct                     tin_td_layer
{
    tsp00_VFilename     fname;
    tsp00_Int4          file_no;
    tsp00_ErrText       hostfile_err;
    pasbool             open;
    pasbool             printer;
    tsp00_C2            filler;
} tin_td_layer;
    /* ============================================= */
    /* Types for TEST                                */
    /* ============================================= */

typedef enum tin_prot_filerec_Enum
{
    notest,
    tprot,
    single_test,
    multi_test
} tin_prot_filerec_Enum;
typedef tin_prot_filerec_Enum tin_prot_filerec_Param;
typedef ENUM_TYPE_MSP00 (          tin_prot_filerec, tin_prot_filerec_Enum, multi_test, unsigned char);

typedef struct                     tin_testmode
{
    tin_prot_filerec    mode;
} tin_testmode;
    /* ============================================= */
    /* Types for menus (VIN45)                       */
    /* ============================================= */

typedef enum tin_global_test_vars_Enum
{
    no_comments,
    act_comment,
    all_comments
} tin_global_test_vars_Enum;
typedef tin_global_test_vars_Enum tin_global_test_vars_Param;
typedef ENUM_TYPE_MSP00 (          tin_global_test_vars, tin_global_test_vars_Enum, all_comments, unsigned char);

typedef enum tin_menu_comment_Enum
{
    display_only,
    interactive_menu,
    position_result_only
} tin_menu_comment_Enum;
typedef tin_menu_comment_Enum tin_menu_comment_Param;
typedef ENUM_TYPE_MSP00 (          tin_menu_comment, tin_menu_comment_Enum, position_result_only, unsigned char);

typedef struct                     tin_menu_display_option
{
    tin_screencount     screen_nr;
    tin_ls_position     selection_pos;
    tsp00_Int4          maxcols;
    tin_ls_part         part;
    tin_menu_comment    display;
    pasbool             centered;
    tin_global_test_vars comment;
    pasbool             confirm_with_enter;
    tin_ls_key_set      show_selection;
    tin_ls_key_set      mand_selection;
    tsp00_C1            filler;
    tin_screenline      errmsg;
    tin_screenline      sysmsg;
    tsp00_C8            range_lbl;
    tin_ls_position     promptpos;
    tsp00_Int4          init_itemno;
} tin_menu_display_option;

typedef struct                     tin_menu_returnparms
{
    tsp00_Int4          itemno;
    tin_screenline      item;
    tin_ls_releasemode  rf;
    tsp00_C2            filler;
} tin_menu_returnparms;
    /* ============================================= */
    /* Types for i04literal                         */
    /* ============================================= */

typedef struct                     tin_menu_result
{
    tin_parsid          dbpid;
    ARRAY_VAR_MSP00 (         dbpos, tsp00_Int2, 7);
    tsp00_C8            s_label;
    tsp00_C12           m_label;
    tsp00_C18           l_label;
    tsp00_C80           xl_label;
    pasbool             tab_exists;
    tsp00_C3            filler;
} tin_menu_result;
    /* ============================================= */
    /* Types for long handling                       */
    /* ============================================= */

typedef struct                     tin_long_desc_type
{
    pasbool             lt_newlong;
    tsp00_C1            lt_fillchar;
    OLDPASCALSTRING_VAR_MSP00 (  lt_fill1, 6);
    union
    {
    /* true */
        struct tin_long_desc_type_true
        {
            tsp00_LongDescriptor lt_old_F;
            tsp00_C16           lt_fill2_F;
        } C_true;
    /* false */
        struct tin_long_desc_type_false
        {
            tsp00_LongDescBlock lt_new_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_LongDescriptor &lt_old                 ()  { return this->variant.C_true.lt_old_F; };
    tsp00_C16          &lt_fill2               ()  { return this->variant.C_true.lt_fill2_F; };
    tsp00_LongDescBlock &lt_new                 ()  { return this->variant.C_false.lt_new_F; };
    /* const accessor functions */
    const tsp00_LongDescriptor &lt_old                 () const  { return this->variant.C_true.lt_old_F; };
    const tsp00_C16    &lt_fill2               () const  { return this->variant.C_true.lt_fill2_F; };
    const tsp00_LongDescBlock &lt_new                 () const  { return this->variant.C_false.lt_new_F; };
#endif    /* defined (__cplusplus) */
} tin_long_desc_type;

#if defined (MSDOS) || defined (WIN32)

    /**/
    /* ======================== */
    /* Types for PC Config File */
    /* ======================== */

typedef struct                     tin_pcconfig
{
    tsp00_C24           key;
    tsp00_C40           result;
} tin_pcconfig;

typedef struct                     tin_pcconfiglist
{
    tsp00_Int4          length;
    ARRAY_VAR_MSP00 (         arr, tin_pcconfig, cin_pcconfiglist);
} tin_pcconfiglist;

#endif


struct tin00_TemplateDummy {
    tin_standardfiles    dummy_tin_standardfiles;
    tin_switch_type      dummy_tin_switch_type;
    tin_fetch_dir        dummy_tin_fetch_dir;
    tin_i71_state        dummy_tin_i71_state;
    tin_report_mode      dummy_tin_report_mode;
    tin_ls_releasemode   dummy_tin_ls_releasemode;
    tin_keyboard_type    dummy_tin_keyboard_type;
    tin_ls_fmode         dummy_tin_ls_fmode;
    tin_edit_key         dummy_tin_edit_key;
    tin_edit_cmd_type    dummy_tin_edit_cmd_type;
    tin_edit_msg         dummy_tin_edit_msg;
    tin_msg_type         dummy_tin_msg_type;
    tin_connect_status   dummy_tin_connect_status;
    tin_user_privilege   dummy_tin_user_privilege;
    tin_vp_status        dummy_tin_vp_status;
    tin_vp_style         dummy_tin_vp_style;
    tin_vp_titletyp      dummy_tin_vp_titletyp;
    tin_mk_p_error       dummy_tin_mk_p_error;
    tin_mk_w_error       dummy_tin_mk_w_error;
    tin_dmtype           dummy_tin_dmtype;
    tin_check_sql        dummy_tin_check_sql;
    tin_editor_type      dummy_tin_editor_type;
    tin_terminal_type    dummy_tin_terminal_type;
    tin_prot_filerec     dummy_tin_prot_filerec;
    tin_global_test_vars dummy_tin_global_test_vars;
    tin_menu_comment     dummy_tin_menu_comment;
    tin_mxin_dbs_set     dummy_tin_mxin_dbs_set;
    tin_show_set         dummy_tin_show_set;
    tin_ls_key_set       dummy_tin_ls_key_set;
    tin_ls_fieldmode     dummy_tin_ls_fieldmode;
};


#endif
