
/* some common prolog for every module
 */

#ifndef VAK001_H
#define VAK001_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define cak_unicode_mark               '\x00'
#define cak_del_trigger_linkage         "\x00\x01"
#define cak_ins_trigger_linkage         "\x00\x03"
#define cak_upd_trigger_linkage         "\x00\x05"
#define cak_init_fileversion            "\x00\x00"
#define cak_normal_codeset                      1
#define cak_unicode                             2
#define cak_init_cache_size                    32

#if defined (bit64)

#define cak_max_align                         512

#else

#define cak_max_align                        1024

#endif

#define cak_default_precision                  20
#define cak_max_debug_info                   1000
#define cak_max_debug_mapping                2018
#define cak_maxconstlength                     30
#define cak_maxvarcoliolen                    255
#define cak_max_named_subtrans                 50
#define cak_max_constraints                  1024
#define cak_max_cmd_stack                      16
#define cak_max_proc                           64
#define cak_max_resn                           50
#define cak_max_trigger_level                  64
#define cak_max_mmarray                        21
#define cak_maxlinkpos                 (MAX_COL_PER_TAB_GG00 * 2)
#define mxak_set                       (( ( MAX_COL_PER_TAB_GG00 + 1 + 15 ) / 16 ) * 2)
    /* primary pages via secondary key = 100 / cak_maxpercentage    */
    /* duplicates when more than one strategy is used(random insert)*/
    /* plus building up the result set                              */
#define cak_max_del_qual                       16
#define cak_ak_float                            0
#define cak_complex_view_indicator              4
#define cak_is_undefined               (- 2)
#define cak_check_number_length             10000
#define cak_max_sm_error                       16
#define cak_dbproccache                         5
#define cak_max_trigger_stack                 900
#define cak_e_parameter                     21000
#define cak_e_isolation_join                21001
#define cak_e_union_in_corr                 21002
#define cak_e_expr_in_insert                21003
#define cak_e_receive_error                 21004
#define cak_e_subq_type_diff                21005
#define cak_e_dbproc_call                   21007    /* PTS 1112612 */
#define cak_e_use_fetch_rest           (- 2)
#define cak_e_table_unloaded           (- 106)
#define cak_e_table_or_file_dropped    (- 108)    /* return_code */
#define cak_e_corelated_subquery_not_allowed (- 7011)    /* return_code */
#define cak_e_inv_not_found            (- 9012)
#define cak_e_cache_full               (- 9400)    /* return_code */
#define cak_e_released                      10000
#define cak_e_roll_released                 10001
#define cak_e_kb_net_line_down                600
#define cak_e_kb_ansi_net_line_down    (- 60)
#define cak_sysdba_version                     43
#define mxak_order_errortext                  256
    /* PTS 1109925 E.Z. */
#define cak_utcdiff_len                         4
#define cak_utcdiff_frac                        2
    /****************************************************************/
    /* Default values for the mimikry of the Oracle NLS support     */
#define cak_nls_currency                "$   "
#define cak_nls_date_format             " DD-MON-YY                                        "
#define cak_nls_date_language           "ENG"
#define cak_nls_numeric_chars           ".,"

#if defined (BIT64)

    /*--------------------------------------------------------------*/
    /* BEGIN COMPUTE CONSTANTS */
    /* INCLUDE CONSTANTS FROM XSIZEK */
    /* INCLUDE CONSTANTS FROM VSP00 */
    /* INCLUDE CONSTANTS FROM VGG00 */
#define mxak_cache_dir_entry                   72

#else

#define mxak_cache_dir_entry                   48

#endif

#define mxak_standard_sysk             (SURROGATE_MXGG00 + 4)
    /*                          4=sizeof(sentrytyp)+sizeof(slinkage) */
#define cak_sysbufferoffset            (cgg_rec_key_offset + mxak_standard_sysk)
#define mxak_comment                         8068
#define mxak_full_dml_init                   1280
#define mxak_part_dml_init                    928
#define mxak_entry_type                         2
#define mxak_resname_rec_key                  138    /* SURROGATE_MXGG00 +
      2 + 2 * sizeof (tsp00_KnlIdentifier) */
#define mxak_linkparsinfo                     212    /* &tak_linkparsinfo */
#define mxak_mapset                          1536    /* 3 * 2 * cgg04_mapset_entries */
#define mxak_selfref_link_info                  8    /* &tak_selfref_link_info*/
#define mxak_usage_offset                       8    /* 4 * &tsp00_Int2 */
#define mxak_usertab_offset                     8    /* 4 * &tsp00_Int2 */
#define mxak_usagedef                          12    /* &tak_usagedef */
#define cak_max_usage                  (( MAX_RECLEN_GG00 - cak_sysbufferoffset - 8 ) / mxak_usagedef)
#define mxak_usertabdef                        12    /* &tak_usertabdef */
#define cak_max_usertab                (( MAX_RECLEN_GG00 - cak_sysbufferoffset - 8 ) / mxak_usertabdef)
#define cak_complete_prefix                     3
#define mxak_complex_entry                     12    /* &tak_complex_entry */
#define mxak_complexrecminlength       (cak_sysbufferoffset + 4 + FILE_ID_MXGG00 + mxak_complex_entry)
#define cak_intern_prefix                       4
#define mxak_columnset                 mxak_set    /* &tak_columnset */
    /* PTS 1111574 E.Z. */
#define cak_maxconstraintstack         (( MAX_RECLEN_GG00 - cak_sysbufferoffset - 8 - mxak_columnset - 22 ) / STACK_ENTRY_MXGG00)
#define cak_maxdefaultvalue            (( MAX_RECLEN_GG00 - cak_sysbufferoffset - 4 ))    /* PTS 1108428 */
#define cak_maxpercentage                      15
#define cak_baseindexoffset                    12
    /* PTS 1111576 E.Z. */
    /* sign for dropped columns */
#define cak_cdropped                   (MAX_COL_PER_TAB_GG00 + 1)
#define mxak_commandhead                       20
#define mxak_one_corcolumn                     16    /* &tak_one_corcolumn */
#define mxak_col_uses_offset                   32
#define mxak_domainrec_offset                  56
#define mxak_sequence_offset                  148
#define mxak_userrec_offset                   152
#define mxak_synonymrec_offset                 60
#define cak_frac_offset                         1
#define cak_initrows                        10000
#define cak_initpages                         500
#define cak_initavgrowlen                     200
#define cak_initinvlist                        10
#define cak_into_res_fid                        1
#define cak_intern_res_fid                      2
#define cak_keycol_low_def                      0    /* fp_key_low_handl */
#define cak_keycol_low_trunc           (- 1)    /* fp_key_low_handl */
#define cak_keycol_low_zero                     1    /* fp_key_low_handl */
#define cak_max_param_index                  1024
#define cak_maxkeyfields                      512
#define cak_maxcacherest                      100
    /* correlation_columns of all tables */
#define cak_maxcorcolumns                      64
#define cak_maxcorlevel                         4    /* maxno. of corr-subqueries
      */
#define cak_maxfieldlength                    254    /* max. of n for char (n) */
#define cak_maxdb2fieldlength                4000    /* max. of n for char (n) */
#define cak_maxorafieldlength                8000    /* max. of n for char (n) */
#define cak_maxdeffieldlength                8000    /* max. of n for char (n) */
#define cak_maxresulttables                     2    /* 1 EXTERN, 1 INTERN  */
#define cak_max_role_context                32768
#define cak_maxlinkcolumns                     16
#define cak_maxlinkdef                         30
#define cak_max_litcoldesc                    335
    /* PTS 1111574 E.Z. */
#define mxak_longlit_buf               (MAX_RECLEN_GG00 - 48)
    /* mxak_all_locks = 1604 MAX_QUALBUF_LOCKS_GG00 * LOCK_MXGG04 + 4 */
#define mxak_param_info                       268    /* &tak_param_info */
#define mxak_procrec_offset            (cak_sysbufferoffset + 2 * mxsp_name + 2 + 2)
#define mxak_systembuf                      32760    /* &tak_systembuffer */
#define mxak_mapset_rec                      1580    /* &tak_mapset_record */
#define mxak_domainrec                         76    /* &tak_domainrecord */
    /* PTS 1111574 E.Z. */
#define mxak_constraintrec             (cak_sysbufferoffset + 8 + mxak_columnset + 22 + cak_maxconstraintstack * STACK_ENTRY_MXGG00)    /* &tak_constraintrecord */
#define cak_init_node                         512    /*  pars_tree  */
#define cak_next_node                         256    /*  pars_tree  */
#define cak_max_node                   csp_maxint2    /*  pars_tree  */
#define cak_no_level                            0
#define cak_lo_level                            1
#define cak_sa_level                            2
#define cak_maxnode                           512    /*  pars_tree  */
#define cak_maxorderlength                   1020
#define cak_additional_parsinfos               25    /* for fixedpos and ...*/
    /* PTS 1111574 E.Z. */
#define cak_maxparsfields              (csp_maxvariables + cak_additional_parsinfos)
#define cak_maxshortinfo                      300    /*old_csp_maxvariables*/
#define cak_maxparams                        2700
    /*sizeof(tak_shortinforecord/tak_parsinforecord) <= 32KB */
#define cak_maxpcount                           8    /* needed for parsinfos*/
    /* if max no of stack_entries is 2048 */
    /* PTS 1111574 E.Z. */
#define mxak_colnamesbuf               (MAX_RECLEN_GG00 - cak_sysbufferoffset - 4)
#define mxak_useridrec                         28    /* & tak_useridrecord */
#define mxak_res_keysbuf                    13316
    /* PTS 1111574 E.Z. */
#define mxak_viewtextrec               MAX_RECLEN_GG00    /* &tak_viewtextrecord */
#define cak_max_screen_cols                    79
#define cak_maxtextlength                      80
#define mxak_multindex                        208    /* &tak_multindex */
#define cak_max_index_per_rec          (( MAX_RECLEN_GG00 - cak_sysbufferoffset - 4 ) / mxak_multindex)
    /* PTS 1111574 E.Z. */
#define mxak_vcolumndesc                       12    /* &tak_vcolumndescription */
#define cak_maxviewdesc                (( MAX_RECLEN_GG00 - cak_sysbufferoffset - 8 ) / mxak_vcolumndesc)
    /* END PTS 1111574 E.Z. */
#define cak_viewdesc_offset            (cak_sysbufferoffset + 8)
#define mxak_viewtext_offset                   12    /* 6 * &tsp00_Int2 */
#define mxak_viewtext                  (MAX_RECLEN_GG00 - cak_sysbufferoffset - mxak_viewtext_offset)
#define mxak_viewtabdef                        44    /* &tak_viewtabdef */
#define mxak_one_viewjoin                      24    /* &tak_one_viewjoin */
#define mxak_one_derived_desc                   8    /* &tak_one_derived_desc */
    /* view qualification parts */
#define mxak_viewqual_basis_offs               12    /* tsp00_C2 + tsp00_Int2 + 4*boolean */
#define mxak_viewqual_stack_offs               14    /* tsp00_C2 + 2*tsp00_Int2+2*tsp00_Int4 */
#define mxak_viewqual_join_offs                 4    /* tsp00_C2 + tsp00_Int2 */
#define mxak_viewqual_basis            (( MAX_RECLEN_GG00 - cak_sysbufferoffset - mxak_viewqual_basis_offs ))
#define mxak_viewqual_stack            (( MAX_RECLEN_GG00 - cak_sysbufferoffset - mxak_viewqual_stack_offs ))
#define mxak_viewqual_join             (( MAX_RECLEN_GG00 - cak_sysbufferoffset - mxak_viewqual_join_offs ))
#define cak_max_viewqual_tab           (mxak_viewqual_basis / mxak_viewtabdef)
#define cak_max_viewqual_join          (mxak_viewqual_join / mxak_one_viewjoin)
#define cak_max_viewqual_stack         (mxak_viewqual_stack / STACK_ENTRY_MXGG00)
#define cak_max_viewqual_data          (cak_max_viewqual_stack * STACK_ENTRY_MXGG00)
#define cak_max_viewqual_derivedcol    (mxak_viewqual_join / mxak_one_derived_desc)
#define mxak_union_header                     184    /* 7 * &tsp00_Int2
            + &tsp00_Name + &tgg00_FileId */
#define mxak_union_entry                       16    /* &tak_union_entry */
#define cak_max_union                  (( MAX_RECLEN_GG00 - cak_sysbufferoffset - mxak_union_header ) / mxak_union_entry)
#define cak_maxcomplex                 (( MAX_RECLEN_GG00 - cak_sysbufferoffset - FILE_ID_MXGG00 - 4 ) / mxak_complex_entry)
#define cak_page80percent              (( MAX_RECLEN_GG00 * 8 ) / 10)
#define mxak_parsbuf                   (MAX_RECLEN_GG00 - cak_sysbufferoffset)
#define mxak_stored_cmd_buf            (MAX_RECLEN_GG00 - cak_sysbufferoffset - 8)
#define mxak_pars_header                      296
#define mxak_parsid                            12
#define mxak_parskey                            6    /* &tak_parskey - 2 */
#define cak_extern_pos                          1
#define cak_intern_pos                          2
#define cak_aux_pos                             3
#define mxak_base_offset                        8    /* 4 * &tsp00_Uint1
            + 2 * &tsp00_Int2 */
#define mxak_change_colinfo                     4    /* &tak_change_colinfo */
#define mxak_vttabdef                          24    /* &tak_vttabdef */
    /* PTS 1111574 E.Z. */
#define mxak_correc                    (cak_maxcorcolumns * mxak_one_corcolumn + 16 * 4 + 8)
#define mxak_serverdbrec                      112    /* &tak_serverdbrecord */
#define mxak_col_func_nesting                  32
#define mxak_col_stats                         12
    /* PTS 1111574 E.Z. */
#define MAX_COL_STATS_AK00             (( MAX_RECLEN_GG00 - cak_sysbufferoffset - 22 - mxak_columnset ) / mxak_col_stats)
    /* PTS 1109291 E.Z. */
#define cak_max_pcounts                       100
    /* END COMPUTE CONSTANTS */
    /*--------------------------------------------------------------*/
#define cak_complex_select                    101
#define cak_temp_user_name              "TEMP              "
#define cak_domain_user                 "DOMAIN            "
#define cak_oms_user                    "OMS               "
#define cak_sys_application             "SYS_PROC          "
#define cak_ln_dual                     "DUAL              "
#define cak_ln_new                      "NEW               "
#define cak_ln_old                      "OLD               "
#define cak_ln_show                     "SHOW              "
#define cak_ln_syscat1                  "SYS%CAT1          "
#define cak_ln_syscat2                  "SYS%CAT2          "
#define cak_ln_syserrormap              "SYSERRORMAP       "
#define cak_ln_sysmessages              "MESSAGES          "
#define cak_ln_sysparseid               "SYSPARSEID        "
#define cak_ln_system                   "SYSTEM            "
#define cak_u_public                    "PUBLIC            "
#define cak_u_superdba                  "SUPERDBA          "
#define cak_u_sys                       "SYSDD             "
#define cak_u_oracle_sys                "SYS               "
#define cak_util_userid                 "\x00\x00\x00\x01"
#define cak_nil_group_id                "\x00\x00\x00\x00\x00\x00\x00\x00"
#define cak_util_user_id                "\xFF\xFF\x00\x00\x00\x00\x00\x01"
#define cak_public_id                   "\x00\x00\x00\x00\x00\x00\x00\x02"
#define cak_public_user_id              "\xFF\xFF\x00\x00\x00\x00\x00\x03"
#define cak_temp_user_id                "\x00\x00\x00\x00\x00\x00\x00\x04"
#define cak_sys_user_id                 "\x00\x00\x00\x00\x00\x00\x00\x05"
#define cak_zerotableid                cgg_zero_id
#define cak_temp_info_linkage           "\xFF\xFF"
#define cak_zero_linkage                "\x00\x00"
#define cak_init_linkage                "\x00\x01"
#define cak_snap_viewbase_linkage       "\x00\x0B"
#define cak_zero_site                   "\x00\x00"
#define cak_fromseltab_site             "\xFF\xFE"
#define cak_temp_table_site             "\xFF\xFD"
#define cak_all_site                    "\xFF\xFC"
#define cak_show_table_site             "\xFF\xFB"
#define cak_type_site                   "\xFF\xF9"
#define cak_class_site                  "\xFF\xF8"
#define cak_dbfunc_site                 "\xFF\xF7"
#define cak_catalog_id                  "\xFF\xF6"
#define cak_max_site                    "\xFF\xFF"
    /* PTS 1115978 E.Z. */
#define cak_ln_column                   "COLUMN            "
#define cak_ln_columnname               "COLUMNNAME        "
#define cak_ln_columntype               "MOD               "
#define cak_ln_datatype                 "DATATYPE          "
#define cak_ln_date                     "DATE              "
#define cak_ln_default                  "DEFAULT           "
#define cak_ln_description              "DESCRIPTION       "
#define cak_ln_domainname               "DOMAINNAME        "
#define cak_ln_frac                     "DEC               "
#define cak_ln_grantor                  "GRANTOR           "
#define cak_ln_indexname                "INDEXNAME         "
#define cak_ln_length                   "LEN               "
#define cak_ln_order                    "SORT              "
#define cak_ln_password                 "PASSWORD          "
#define cak_ln_privileges               "PRIVILEGES        "
#define cak_ln_program                  "PROGRAM           "
#define cak_ln_state                    "STATE             "
#define cak_ln_synonymname              "SYNONYMNAME       "
#define cak_ln_sysdba                   "SYSDBA            "
#define cak_ln_table                    "TABLE             "
#define cak_ln_tablename                "TABLENAME         "
#define cak_ln_text                     "TEXT              "
#define cak_ln_time                     "TIME              "
#define cak_ln_type                     "TYPE              "
#define cak_ln_user                     "USER              "
#define cak_ln_username                 "USERNAME          "
#define cak_ln_value                    "VALUE             "
#define cak_n_tablekey                  "SYSKEY            "
#define cak_return_req                 true
#define cak_x_cascade                           1
#define cak_x_restrict                          2
#define cak_x_set_null                          3
#define cak_x_set_default                       4
#define cak_x_date                             45
#define cak_x_default                          53
#define cak_x_false                            78
#define cak_x_null                            129
#define cak_x_stamp                           192
#define cak_x_sysdba                          445
#define cak_x_time                            205
#define cak_x_timestamp                       211
#define cak_x_timezone                        459
#define cak_x_transaction                     435
#define cak_x_true                            215
#define cak_x_user                            219
#define cak_x_usergroup                       220
#define cak_x_uid                             221
#define cak_x_utcdate                         494
#define cak_x_utcdiff                         495
    /* used in VAK11 and VAK17 */
#define cak_x_beginload                         1
#define cak_x_create_table                      3
#define cak_x_describe_table                    7
#define cak_x_drop_table                        9
#define cak_x_drop_view                        10
#define cak_x_end_load                         12
#define cak_x_like                             15
#define cak_x_load                             16
#define cak_x_restore                          18
#define cak_x_save_init                        19
#define cak_x_restore_string                   20
#define cak_x_save_short_string                21
    /* PTS 1111576 E.Z. */
    /* used in VAK12 */
#define cak_x_create_domain                    20
#define cak_x_drop_domain                      21
#define cak_x_create_type                      22
#define cak_x_create_dbproc                    24
#define cak_x_create_package                   26
#define cak_x_drop_package                     28
    /* used in VAK11 and VAK13 and VAK14 */
#define cak_x_alter_add                        22
#define cak_x_alter_drop                       23
#define cak_x_alter_alter                      24
#define cak_x_drop_constraint                  26
#define cak_x_add_constraint                   27
#define cak_x_alter_constraint                 28
#define cak_x_default_def                      29
#define cak_x_primary_key                      30
#define cak_x_alter_dynamic                    31
#define cak_x_modify                           32
#define cak_x_sample                           33
#define cak_x_alter_fact                       34
#define cak_x_alter_dimension                  35
#define cak_x_alter_bwhierarchy                36
#define cak_x_alter_type                       37
#define cak_x_alter_bad                        38
    /* PTS 1111576 E.Z. */
#define cak_x_end_restore                      32
#define cak_x_save_string                      33
    /* used in VAK21 */
#define cak_x_create_user                      37
#define cak_x_user_like                        38
#define cak_x_alter_password                   39
#define cak_x_drop_user                        40
#define cak_x_alter_user                       41
#define cak_x_grant_user                       42
#define cak_x_rename_user                      43
#define cak_x_user_group                      100
    /* used in VAK22 */
#define cak_x_one_grant_spec                    3
    /* used in VAK23 */
#define cak_x_create_synonym                   43
#define cak_x_drop_synonym                     44
#define cak_x_create_sequence                  54
#define cak_x_drop_sequence                    55
#define cak_x_create_role                      56
#define cak_x_drop_role                        57
    /* used in VAK24 */
#define cak_x_create_index                     45
#define cak_x_create_unique_index              46
#define cak_x_drop_index                       47
#define cak_x_recreate_bad_index               48
    /* used in VAK25 */
#define cak_x_create_link                      49
#define cak_x_drop_link                        50
#define cak_x_drop_foreign_key                 51
    /* constants for create sequence */
#define cak_x_start                             2
    /* constants for utility syntax VAK30, VAK36, VAK37 */
#define cak_x_util_commit                       2
#define cak_x_commit_release                    3
#define cak_x_clear_log                         6
#define cak_x_get_config                        7
#define cak_x_get_dev_config                    8
#define cak_x_init_config                       9
#define cak_x_restart                          10
#define cak_x_restore_db                       11
#define cak_x_restore_pages                    12
#define cak_x_restore_log                      13
#define cak_x_restore_config                   14
#define cak_x_save_log                         15
#define cak_x_save_database                    16
#define cak_x_save_pages                       17
#define cak_x_save_log_cold                    18
#define cak_x_verify                           19
#define cak_x_rest_log_from                    20
#define cak_x_optimize                         21
#define cak_x_extended_check                   24
    /* PTS 1115982 E.Z. */
#define cak_x_init_after_load                  37
#define cak_x_upd_statistics                   38
    /* PTS 1111289 E.Z. */
#define cak_x_shutdown                         42
#define cak_x_write_on                         45
#define cak_x_write_off                        46
    /* PTS 1111576 E.Z. */
    /* PTS 1120104 E.Z. */
    /* PTS 1115978 E.Z. */
#define cak_x_set_nolog_off                    57
#define cak_x_add_devspace                     58
#define cak_x_timeout_on                       62
#define cak_x_timeout_off                      63
#define cak_x_diagnose                         80
#define cak_x_vtrace_on                        97
#define cak_x_vtrace_off                       98
#define cak_x_diag_index                      101
#define cak_x_diag_dump                       102
#define cak_x_activate                        122
#define cak_x_upd_stat_col                    123
#define cak_x_upd_stat_system_table           124
#define cak_x_tab_on_write                    129
#define cak_x_tab_off_write                   130
#define cak_x_alter_mapset                    135
#define cak_x_create_mapset                   136
#define cak_x_drop_mapset                     137
#define cak_x_get_mapset                      138
#define cak_x_on_diag_parse                   147
#define cak_x_off_diag_parse                  148
    /* PTS 1115978 E.Z. */
#define cak_x_read_label                      150
#define cak_x_end                             152
#define cak_x_autosave                        155
#define cak_x_monitor                         156
#define cak_x_force_checkpoint                157
#define cak_x_get_restart_version             158
#define cak_x_set_event                       159
#define cak_x_delete_event                    160
#define cak_x_diagnose_analyze                161
#define cak_x_switch                          162
#define cak_x_set_parameter                   163
#define cak_x_delete_log_from_to              164    /* PTS 1108247 E.Z. */
#define cak_x_init_standby                    165    /* PTS 1111229 E.Z. */
#define cak_x_prepare_standby                 166    /* PTS 1111229 E.Z. */
#define cak_x_restart_standby                 167    /* PTS 1111229 E.Z. */
#define cak_x_register_standby                168    /* PTS 1111229 E.Z. */
#define cak_x_insert_standby                  169    /* PTS 1111229 E.Z. */
#define cak_x_remove_standby                  170    /* PTS 1111229 E.Z. */
#define cak_x_takeover                        171    /* PTS 1111229 E.Z. */
#define cak_x_synchronize_log                 172    /* PTS 1111229 E.Z. */
#define cak_x_write_backuphistory             173    /* PTS 1129960 mb   */
#define cak_x_write_backupmedium              174    /* PTS 1129960 mb   */
#define cak_x_log_devspace_on                 180    /* PTS 1113190 E.Z. */
#define cak_x_log_devspace_off                181    /* PTS 1113190 E.Z. */
#define cak_x_migrate_database                190    /* PTS 1117050 E.Z. */
#define cak_x_migrate_to_unicode              191    /* PTS 1117050 E.Z. */
#define cak_x_get_bad_log_volume              200    /* PTS 1117472 E.Z. */
#define cak_x_restore_bad_log                 201    /* PTS 1117472 E.Z. */
#define cak_x_auto_overwrite_on               210    /* PTS 1120104 E.Z. */
#define cak_x_auto_overwrite_off              211    /* PTS 1120104 E.Z. */
#define cak_x_get_block                       212    /* PTS 1119691 E.Z. */
#define cak_x_set_block                       213    /* PTS 1119691 E.Z. */
#define cak_x_delete_block                    214    /* PTS 1119691 E.Z. */
#define cak_x_create_snapshot                 215
#define cak_x_drop_snapshot                   216
#define cak_x_restore_snapshot                217
#define cak_x_recreate_index                  218    /* PTS 1134856 FF */
#define cak_x_check_index                     219    /* PTS 1134856 FF */
    /* used together with a43 */
#define cak_x_explain                           4
    /* used together with a51 */
#define cak_x_connect                           1
#define cak_x_current_user                      2
#define cak_x_set_lang                          3
#define cak_x_set_format                        6
#define cak_x_set_degree                        7
#define cak_x_get_special_register              8
#define cak_x_set_isolevel                      9
#define cak_x_nls_date_format                  11
#define cak_x_set_session_trace                14
#define cak_x_set_role                         15
    /* PTS 1118840 T.A. */
#define cak_x_set_session_unicode              20
#define cak_x_set_session_replication          21
    /* used together with a52 */
#define cak_x_commit                            1
#define cak_x_rollback                          2
#define cak_x_release                           3
#define cak_x_lock                              4
#define cak_x_nowait                            5
#define cak_x_table                             6
#define cak_x_rows                              7
#define cak_x_row                               8
#define cak_x_exclusive                         9
#define cak_x_share                            10
#define cak_x_unlock                           12
#define cak_x_begin_subtrans                   13
#define cak_x_end_subtrans                     14
#define cak_x_rollback_subtrans                15
#define cak_x_optimistic                       16
#define cak_x_force_savepoint                  17
    /* used together with a55 */
#define cak_x_search_clause                     1
#define cak_x_keyspec_list                      2
#define cak_x_keyspec                           3
#define cak_x_current_of                        4
#define cak_x_pos_of                            5
    /* used together with a56 */
#define cak_x_normal_insert                     1
#define cak_x_enum_values                       2
#define cak_x_column_list                       3
#define cak_x_value_list                        4
#define cak_x_ignore_dupl                       5
#define cak_x_update_dupl                       6
#define cak_x_reject_dupl                       7
#define cak_x_named_values                      8
#define cak_x_set_clause                        9
#define cak_x_insert_select                    10
#define cak_x_minsert                          11
#define cak_x_pseudo_ins_select                12
    /* used together with a57 */
#define cak_x_update                            1
#define cak_x_update_set                        2
#define cak_x_one_update_col                    3
#define cak_x_mupdate                           4
    /* PTS 1111576 E.Z. */
#define cak_x_append                            7
    /* used together with a58 */
#define cak_x_delete                            1
#define cak_x_mdelete                           2
    /* used together with a60 */
#define cak_x_select_list                       1
#define cak_x_select_column                     2
#define cak_x_single_select                     3
#define cak_x_lock_nowait                       4
#define cak_x_lock_exclusive                    5
#define cak_x_lock_share                        6
#define cak_x_lock_optimistic                   7
#define cak_x_lock_ignore                       8
    /* used together with a62 */
#define cak_x_select_direct                     1
    /* used together with a63 */
#define cak_x_mass_select                       1
#define cak_x_distinct                          2
#define cak_x_from_part                         3
#define cak_x_decl_cursor                       4
#define cak_x_order                             5
#define cak_x_for_update                        6
#define cak_x_group_by                          7
#define cak_x_having                            8
#define cak_x_sort_spec                         9
#define cak_x_search_condition                 10
#define cak_x_for_reuse                        11
#define cak_x_subquery                         12
#define cak_x_start_union                      13
#define cak_x_union                            14
#define cak_x_union_all                        15
#define cak_x_except                           16
#define cak_x_except_all                       17
#define cak_x_intersect                        18
#define cak_x_intersect_all                    19
#define cak_x_res_delete                       20
#define cak_x_res_no_delete                    21
#define cak_x_for_fetch_only                   23
#define cak_x_recursive_select                 24
#define cak_x_new_columnname_list              26
#define cak_x_one_val_subquery                 27
#define cak_x_arith_with_subquery              28
#define cak_x_corr_subquery                    29
#define cak_x_one_val_corr_sub                 30
    /* used together with a64 */
#define cak_x_or_operator                       1
#define cak_x_and_operator                      2
#define cak_x_predicate                         3
#define cak_x_add_operator                      4
#define cak_x_mult_operator                     5
#define cak_x_between_pred                      6
#define cak_x_in_pred                           7
#define cak_x_in_pred_list                      8
#define cak_x_like_pred                         9
#define cak_x_sounds_pred                      10
#define cak_x_duration                         11
#define cak_x_left_outer_join                  12
#define cak_x_right_outer_join                 13
#define cak_x_full_outer_join                  14
#define cak_x_escape                           15
#define cak_x_truth_value                      16
#define cak_x_value_expression                 17
    /* used together with a66 */
#define cak_x_given_sequence                    1
#define cak_x_table_spec                        2
#define cak_x_select_in_from_part               3
    /* used together with a73 */
#define cak_x_fetch                             1
#define cak_x_mfetch                            2
#define cak_x_first                             3
#define cak_x_next                              4
#define cak_x_last                              5
#define cak_x_prev                              6
#define cak_x_same                              7
#define cak_x_pos                               8
#define cak_x_params                            9
#define cak_x_close                            10
#define cak_x_describe                         11
#define cak_x_drop                             12
#define cak_x_stamp_get                        13
    /* PTS 1111576 E.Z. */
#define cak_x_describe_parsid                  15
#define cak_x_relative                         17
    /* used together with a80 */
#define cak_x_select_hint                       1
#define cak_x_delete_hint                       2
#define cak_x_update_hint                       4
#define cak_x_join_hint                         5
#define cak_x_buildresult_hint                  6
#define cak_x_keyaccess_hint                    7
#define cak_x_keyscan_hint                      8
#define cak_x_indexaccess_hint                  9
#define cak_x_indexscan_hint                   10
#define cak_x_enablemerge_hint                 11
#define cak_x_disableinvonly_hint              12
#define cak_x_trace_hint                       13
#define cak_x_L1_strat_hint                    14
#define cak_x_L2_strat_hint                    15
#define cak_x_L2_more_strat_hint               16
#define cak_x_L2_range_strat_hint              17
#define cak_x_L2_strat_no_optim_hint           18
#define cak_x_in_strat_hint                    19
#define cak_x_subq_strat_hint                  20
#define cak_x_fetchresult_hint                 21
#define cak_x_nopath_hint                      22
#define cak_x_ordered_hint                     23
#define cak_x_access_hint                      24
#define cak_x_keyrange_hint                    25
#define cak_x_indexrange_hint                  26
#define cak_x_coordinator_join_hint            27
#define cak_x_operator_join_hint               28
#define cak_x_buffersize_hint                  29
#define cak_x_pretend_param_hint               30
#define cak_x_parallel_serv_hint               31
    /* fp_consts */
#define cak_fp_date                    (- 1)
#define cak_fp_time                    (- 2)
#define cak_fp_timestamp               (- 3)
#define cak_fp_utcdate                 (- 4)
#define cak_fp_utcdiff                 (- 5)
#define cak_fp_timezone                (- 6)
#define cak_fp_stamp                   (- 7)
#define cak_fp_transaction             (- 8)
#define cak_fp_nextval                 (- 9)    /* must be last of cak_fp_..*/
#define cak_time_durationlen                    6
    /* consts in parsid together with m_usage */
#define cak_usage_on                            1
#define cak_usage_on_except_trigger             2
#define cak_usage_off                           3
#define cak_usage_add                           4
    /* char-constants */
#define cak_tempinfo_byte              csp_undef_byte
    /* entrytyp */
#define cak_edummy                      "\x00\x00"
#define cak_etable                      "\x00\x01"
#define cak_ctable                     '\x01'
#define cak_eunused                     "\x00\x05"
#define cak_epriv                       "\x00\x06"
#define cak_cpriv                      '\x06'
#define cak_eprivuser                   "\x00\x07"
#define cak_cprivuser                  '\x07'
#define cak_eviewtext                   "\x00\x08"
#define cak_cviewtext                  '\x08'
#define cak_eviewdesc                   "\x00\x0A"
#define cak_cviewdesc                  '\n'
    /*   evfile                =  '\00\0E' in vgg00   */
#define cak_elinkdef                    "\x00\x0F"
#define cak_clinkdef                   '\x0F'
#define cak_eprivproc                   "\x00\x10"
#define cak_cprivproc                  '\x10'
#define cak_edefault                    "\x00\x11"
#define cak_cdefault                   '\x11'
#define cak_econstraint                 "\x00\x12"
#define cak_cconstraint                '\x12'
#define cak_eforeignkey                 "\x00\x13"
#define cak_cforeignkey                '\x13'
#define cak_eprimarykey                 "\x00\x14"
#define cak_cprimarykey                '\x14'
#define cak_etrigger                    "\x00\x15"
#define cak_ctrigger                   '\x15'
#define cak_econstraintname             "\x00\x16"
#define cak_cconstraintname            '\x16'
#define cak_ealterdate                  "\x00\x17"
#define cak_calterdate                 '\x17'
#define cak_epermmessblock              "\x00\x18"
#define cak_cpermmessblock             '\x18'
#define cak_econtainer                  "\x00\x19"
#define cak_ccontainer                 '\x19'
#define cak_eviewqual_basis             "\x00\x20"
#define cak_cviewqual_basis            ' '
#define cak_eviewqual_join              "\x00\x21"
#define cak_cviewqual_join             '!'
#define cak_eviewqual_stack             "\x00\x22"
#define cak_cviewqual_stack            '\"'
#define cak_eviewqual_expcol            "\x00\x23"
#define cak_cviewqual_expcol           '#'
#define cak_eviewqual_derivedcol        "\x00\x24"
#define cak_cviewqual_derivedcol       '$'
#define cak_esysfile2                   "\x00\x40"
#define cak_etableref                   "\x00\x41"
#define cak_ctableref                  'A'
#define cak_euser                       "\x00\x42"
#define cak_cuser                      'B'
#define cak_eserverdb                   "\x00\x43"
#define cak_cserverdb                  'C'
#define cak_esiteset                    "\x00\x44"
#define cak_csiteset                   'D'
#define cak_eserverdbname               "\x00\x45"
#define cak_cserverdbname              'E'
#define cak_edomain                     "\x00\x46"
#define cak_cdomain                    'F'
#define cak_eusertab                    "\x00\x47"
#define cak_cusertab                   'G'
#define cak_eusage                      "\x00\x48"
#define cak_cusage                     'H'
#define cak_esysdba                     "\x00\x49"
#define cak_csysdba                    'I'
#define cak_eprocpriv                   "\x00\x4B"
#define cak_cprocpriv                  'K'
#define cak_euserref                    "\x00\x4D"
#define cak_cuserref                   'M'
#define cak_edomainref                  "\x00\x4E"
#define cak_cdomainref                 'N'
#define cak_emapset                     "\x00\x51"
#define cak_cmapset                    'Q'
#define cak_esequence                   "\x00\x52"
#define cak_csequence                  'R'
#define cak_esequencepriv               "\x00\x53"
#define cak_csequencepriv              'S'
#define cak_db2esiteset                 "\x00\x54"
#define cak_db2csiteset                'T'
#define cak_euserid                     "\x00\x55"
#define cak_cuserid                    'U'
    /* PTS 1111576 E.Z. */
#define cak_eseqfree                    "\x00\x57"
#define cak_cseqfree                   'W'
#define cak_efuncref                    "\x00\x58"
#define cak_cfuncref                   'X'
#define cak_efunccode                   "\x00\x59"
#define cak_cfunccode                  'Y'
#define cak_ecomment                    "\x00\x60"
#define cak_ccomment                   '`'
#define cak_edomainusage                "\x00\x61"
#define cak_cdomainusage               'a'
    /* PTS 1111576 E.Z. */
#define cak_estatistics                 "\x00\x66"
#define cak_cstatistics                'f'
#define cak_emindex                     "\x00\x67"
#define cak_cmindex                    'g'
#define cak_eroletab                    "\x00\x68"
#define cak_croletab                   'h'
#define cak_emethod                     "\x00\x69"
#define cak_cmethod                    'i'
#define cak_emethodref                  "\x00\x70"
#define cak_cmethodref                 'p'
#define cak_etype_uid                   "\x00\x71"
#define cak_ctype_uid                  'q'
#define cak_emethodinfo                 "\x00\x72"
#define cak_cmethodinfo                'r'
#define cak_eclassmap                   "\x00\x73"
#define cak_cclassmap                  's'
#define cak_eversion                    "\x00\x74"
#define cak_cversion                   't'
#define cak_eschemaref                  "\x00\x75"
#define cak_cschemaref                 'u'
#define cak_eschema                     "\x00\x76"
#define cak_cschema                    'v'
#define cak_emethodfileinfo             "\x00\x77"
#define cak_cmethodfileinfo            'w'
#define cak_emethoddebuginfo            "\x00\x78"
#define cak_cmethoddebuginfo           'x'
#define cak_etemp                       "\x00\x80"
#define cak_ctemp                      0x80
#define cak_eparsinfo                   "\x00\x81"
#define cak_cparsinfo                  0x81
#define cak_ejparsinfo                  "\x00\x82"
#define cak_cjparsinfo                 0x82
#define cak_ecorrinfo                   "\x00\x83"
#define cak_ccorrinfo                  0x83
#define cak_eshortinfo                  "\x00\x84"
#define cak_cshortinfo                 0x84
#define cak_ehint                       "\x00\x85"
#define cak_chint                      0x85
#define cak_estratinfo                  "\x00\x86"
#define cak_cstratinfo                 0x86
#define cak_eunionrec                   "\x00\x87"
#define cak_cunionrec                  0x87
#define cak_eviewkey                    "\x00\x88"
#define cak_cviewkey                   0x88
#define cak_ecomplex                    "\x00\x89"
#define cak_ccomplex                   0x89
    /* PTS 1111575 E.Z. */
#define cak_etemppriv                   "\x00\x8B"
#define cak_ctemppriv                  0x8b
#define cak_eressiteinfo                "\x00\x8D"
#define cak_cressiteinfo               0x8d
#define cak_elinkparsinfo               "\x00\x94"
#define cak_clinkparsinfo              0x94
#define cak_etriggerparsinfo            "\x00\x95"
#define cak_ctriggerparsinfo           0x95
#define cak_esubtrans                   "\x00\x96"
#define cak_csubtrans                  0x96
#define cak_estored_cmd                 "\x00\x97"
#define cak_cstored_cmd                0x97
#define cak_echangeinfos                "\x00\x98"
#define cak_cchangeinfos               0x98
#define cak_elongliteral                "\x00\x99"
#define cak_clongliteral               0x99
#define cak_elogged_temp                "\x00\xB0"
#define cak_clogged_temp               0xb0
#define cak_eresult                     "\x00\xB1"
#define cak_cresult                    0xb1
#define cak_ereskey                     "\x00\xB2"
#define cak_creskey                    0xb2
#define cak_eresname                    "\x00\xB5"
#define cak_cresname                   0xb5
#define cak_etempprocref                "\x00\xB6"
#define cak_ctempprocref               0xb6
#define cak_etemptableref               "\x00\xB7"
#define cak_ctemptableref              0xb7
#define cak_etempdefault                "\x00\xB8"
#define cak_ctempdefault               0xb8
#define cak_etempconstraint             "\x00\xB9"
#define cak_ctempconstraint            0xb9
#define cak_etempviewdesc               "\x00\xBA"
#define cak_ctempviewdesc              0xba
#define cak_etempscoldesc               "\x00\xBB"
#define cak_ctempscoldesc              0xbb
#define cak_etempviewtext               "\x00\xBC"
#define cak_ctempviewtext              0xbc
#define cak_etmpconstraintname          "\x00\xBD"
#define cak_ctmpconstraintname         0xbd
#define cak_elinkpos                    "\x00\xBE"
#define cak_clinkpos                   0xbe
#define cak_edbprocparsinfo             "\x00\xBF"
#define cak_cdbprocparsinfo            0xbf
#define cak_ecolnames                   "\x00\xC0"
#define cak_ccolnames                  0xc0
#define cak_emessblock                  "\x00\xC1"
#define cak_cmessblock                 0xc1
#define cak_ecommand_info               "\x00\xC2"
#define cak_ccommand_info              0xc2
#define cak_esharedSQL_info             "\x00\xC3"
#define cak_csharedSQL_info            0xc3
#define cak_emax                              196    /* '00C4' */
#define cak_i_no_keyword                        0
#define cak_i_abs                               1
#define cak_i_absolute                          2
#define cak_i_acos                              3
#define cak_i_add                               4
#define cak_i_adddate                           5
#define cak_i_address                           6
#define cak_i_addtime                           7
#define cak_i_add_months                        8
#define cak_i_after                             9
#define cak_i_all                              10
#define cak_i_alpha                            11
#define cak_i_alter                            12
#define cak_i_analyze                          13
#define cak_i_and                              14
#define cak_i_ansi                             15
#define cak_i_any                              16
#define cak_i_append                           17
#define cak_i_archive                          18
#define cak_i_as                               19
#define cak_i_asc                              20
#define cak_i_ascii                            21
#define cak_i_asin                             22
#define cak_i_at                               23
#define cak_i_atan                             24
#define cak_i_atan2                            25
#define cak_i_auto                             26
#define cak_i_autosave                         27
#define cak_i_avg                              28
#define cak_i_backup_pages                     29
#define cak_i_bad                              30
#define cak_i_before                           31
#define cak_i_begin                            32
#define cak_i_beginload                        33
#define cak_i_beginproc                        34
#define cak_i_between                          35
#define cak_i_binary                           36
#define cak_i_bit                              37
#define cak_i_block                            38
#define cak_i_blocksize                        39
#define cak_i_boolean                          40
#define cak_i_both                             41
#define cak_i_break                            42
#define cak_i_buffer                           43
#define cak_i_bufferpool                       44
#define cak_i_bwhierarchy                      45
#define cak_i_by                               46
#define cak_i_byte                             47
#define cak_i_cache                            48
#define cak_i_cachelimit                       49
#define cak_i_caches                           50
#define cak_i_call                             51
#define cak_i_cancel                           52
#define cak_i_cascade                          53
#define cak_i_case                             54
#define cak_i_catalog                          55
#define cak_i_catch                            56
#define cak_i_ceil                             57
#define cak_i_ceiling                          58
#define cak_i_char                             59
#define cak_i_character                        60
#define cak_i_check                            61
#define cak_i_checkpoint                       62
#define cak_i_chr                              63
#define cak_i_clear                            64
#define cak_i_close                            65
#define cak_i_cluster                          66
#define cak_i_column                           67
#define cak_i_comment                          68
#define cak_i_commit                           69
#define cak_i_compute                          70
#define cak_i_concat                           71
#define cak_i_config                           72
#define cak_i_connect                          73
#define cak_i_constraint                       74
#define cak_i_constraints                      75
#define cak_i_container                        76
#define cak_i_continue                         77
#define cak_i_cos                              78
#define cak_i_cosh                             79
#define cak_i_costlimit                        80
#define cak_i_costwarning                      81
#define cak_i_cot                              82
#define cak_i_count                            83
#define cak_i_create                           84
#define cak_i_cross                            85
#define cak_i_curdate                          86
#define cak_i_current                          87
#define cak_i_current_date                     88
#define cak_i_current_schema                   89
#define cak_i_current_time                     90
#define cak_i_current_timestamp                91
#define cak_i_currval                          92
#define cak_i_cursor                           93
#define cak_i_curtime                          94
#define cak_i_cycle                            95
#define cak_i_data                             96
#define cak_i_database                         97
#define cak_i_date                             98
#define cak_i_datediff                         99
#define cak_i_day                             100
#define cak_i_dayname                         101
#define cak_i_dayofmonth                      102
#define cak_i_dayofweek                       103
#define cak_i_dayofyear                       104
#define cak_i_days                            105
#define cak_i_db2                             106
#define cak_i_dba                             107
#define cak_i_dbproc                          108
#define cak_i_dbprocedure                     109
#define cak_i_db_above_limit                  110
#define cak_i_db_below_limit                  111
#define cak_i_debug                           112
#define cak_i_dec                             113
#define cak_i_decimal                         114
#define cak_i_declare                         115
#define cak_i_decode                          116
#define cak_i_default                         117
#define cak_i_defaultcode                     118
#define cak_i_degree                          119
#define cak_i_degrees                         120
#define cak_i_delete                          121
#define cak_i_desc                            122
#define cak_i_describe                        123
#define cak_i_device                          124
#define cak_i_diagnose                        125
#define cak_i_digits                          126
#define cak_i_dimension                       127
#define cak_i_disable                         128
#define cak_i_distinct                        129
#define cak_i_div                             130
#define cak_i_do                              131
#define cak_i_domain                          132
#define cak_i_double                          133
#define cak_i_drop                            134
#define cak_i_dsetpass                        135
#define cak_i_duplicates                      136
#define cak_i_dynamic                         137
#define cak_i_editproc                        138
#define cak_i_else                            139
#define cak_i_enable                          140
#define cak_i_end                             141
#define cak_i_endload                         142
#define cak_i_endproc                         143
#define cak_i_error                           144
#define cak_i_escape                          145
#define cak_i_estimate                        146
#define cak_i_eur                             147
#define cak_i_event                           148
#define cak_i_except                          149
#define cak_i_exclusive                       150
#define cak_i_execute                         151
#define cak_i_exists                          152
#define cak_i_exp                             153
#define cak_i_expand                          154
#define cak_i_explain                         155
#define cak_i_explicit                        156
#define cak_i_extended                        157
#define cak_i_fact                            158
#define cak_i_false                           159
#define cak_i_fetch                           160
#define cak_i_file                            161
#define cak_i_first                           162
#define cak_i_fixed                           163
#define cak_i_float                           164
#define cak_i_floor                           165
#define cak_i_flush                           166
#define cak_i_for                             167
#define cak_i_force                           168
#define cak_i_foreign                         169
#define cak_i_format                          170
#define cak_i_freepage                        171
#define cak_i_from                            172
#define cak_i_full                            173
#define cak_i_function                        174
#define cak_i_fversion                        175
#define cak_i_get                             176
#define cak_i_get_objectname                  177
#define cak_i_get_owner                       178
#define cak_i_grant                           179
#define cak_i_graphic                         180
#define cak_i_greatest                        181
#define cak_i_group                           182
#define cak_i_having                          183
#define cak_i_hex                             184
#define cak_i_hextoraw                        185
#define cak_i_high                            186
#define cak_i_history                         187
#define cak_i_hold                            188
#define cak_i_hour                            189
#define cak_i_hours                           190
#define cak_i_identified                      191
#define cak_i_if                              192
#define cak_i_ifnull                          193
#define cak_i_ignore                          194
#define cak_i_implicit                        195
#define cak_i_in                              196
#define cak_i_increment                       197
#define cak_i_index                           198
#define cak_i_indexname                       199
#define cak_i_indicator                       200
#define cak_i_info                            201
#define cak_i_init                            202
#define cak_i_initcap                         203
#define cak_i_initrans                        204
#define cak_i_inner                           205
#define cak_i_inout                           206
#define cak_i_inproc                          207
#define cak_i_insert                          208
#define cak_i_instance                        209
#define cak_i_instr                           210
#define cak_i_int                             211
#define cak_i_integer                         212
#define cak_i_internal                        213
#define cak_i_intersect                       214
#define cak_i_into                            215
#define cak_i_is                              216
#define cak_i_iso                             217
#define cak_i_isolation                       218
#define cak_i_isupdatedcolumn                 219
#define cak_i_java                            220
#define cak_i_jis                             221
#define cak_i_join                            222
#define cak_i_key                             223
#define cak_i_label                           224
#define cak_i_language                        225
#define cak_i_last                            226
#define cak_i_last_day                        227
#define cak_i_lcase                           228
#define cak_i_least                           229
#define cak_i_left                            230
#define cak_i_length                          231
#define cak_i_level                           232
#define cak_i_lfill                           233
#define cak_i_like                            234
#define cak_i_list                            235
#define cak_i_ln                              236
#define cak_i_load                            237
#define cak_i_local                           238
#define cak_i_locate                          239
#define cak_i_lock                            240
#define cak_i_log                             241
#define cak_i_log10                           242
#define cak_i_logfull                         243
#define cak_i_logwriter                       244
#define cak_i_log_above_limit                 245
#define cak_i_long                            246
#define cak_i_longfile                        247
#define cak_i_low                             248
#define cak_i_lower                           249
#define cak_i_lpad                            250
#define cak_i_ltrim                           251
#define cak_i_makedate                        252
#define cak_i_maketime                        253
#define cak_i_mapchar                         254
#define cak_i_max                             255
#define cak_i_maxtrans                        256
#define cak_i_maxvalue                        257
#define cak_i_mbcs                            258
#define cak_i_medianame                       259
#define cak_i_medium                          260
#define cak_i_microsec                        261
#define cak_i_microsecs                       262
#define cak_i_migrate                         263
#define cak_i_min                             264
#define cak_i_minus                           265
#define cak_i_minute                          266
#define cak_i_minutes                         267
#define cak_i_minvalue                        268
#define cak_i_mod                             269
#define cak_i_mode                            270
#define cak_i_modify                          271
#define cak_i_monitor                         272
#define cak_i_month                           273
#define cak_i_monthname                       274
#define cak_i_months                          275
#define cak_i_months_between                  276
#define cak_i_name                            277
#define cak_i_natural                         278
#define cak_i_nchar                           279
#define cak_i_new                             280
#define cak_i_new_time                        281
#define cak_i_next                            282
#define cak_i_nextval                         283
#define cak_i_next_day                        284
#define cak_i_nlssort                         285
#define cak_i_nls_currency                    286
#define cak_i_nls_date_format                 287
#define cak_i_nls_date_language               288
#define cak_i_nls_language                    289
#define cak_i_nls_numeric_chars               290
#define cak_i_nls_sort                        291
#define cak_i_no                              292
#define cak_i_nocache                         293
#define cak_i_nocycle                         294
#define cak_i_nolog                           295
#define cak_i_nomaxvalue                      296
#define cak_i_nominvalue                      297
#define cak_i_none                            298
#define cak_i_noorder                         299
#define cak_i_norewind                        300
#define cak_i_normal                          301
#define cak_i_noround                         302
#define cak_i_nosort                          303
#define cak_i_not                             304
#define cak_i_now                             305
#define cak_i_nowait                          306
#define cak_i_null                            307
#define cak_i_num                             308
#define cak_i_number                          309
#define cak_i_numeric                         310
#define cak_i_nvl                             311
#define cak_i_obid                            312
#define cak_i_object                          313
#define cak_i_of                              314
#define cak_i_off                             315
#define cak_i_on                              316
#define cak_i_only                            317
#define cak_i_open                            318
#define cak_i_optimistic                      319
#define cak_i_optimize                        320
#define cak_i_option                          321
#define cak_i_or                              322
#define cak_i_oracle                          323
#define cak_i_order                           324
#define cak_i_out                             325
#define cak_i_outer                           326
#define cak_i_overwrite                       327
#define cak_i_package                         328
#define cak_i_packed                          329
#define cak_i_page                            330
#define cak_i_pages                           331
#define cak_i_param                           332
#define cak_i_parse                           333
#define cak_i_parseid                         334
#define cak_i_password                        335
#define cak_i_pctfree                         336
#define cak_i_pctused                         337
#define cak_i_per                             338
#define cak_i_percent                         339
#define cak_i_pi                              340
#define cak_i_ping                            341
#define cak_i_pipe                            342
#define cak_i_pos                             343
#define cak_i_power                           344
#define cak_i_precision                       345
#define cak_i_prepare                         346
#define cak_i_prev                            347
#define cak_i_primary                         348
#define cak_i_priv                            349
#define cak_i_privileges                      350
#define cak_i_proc                            351
#define cak_i_procedure                       352
#define cak_i_psm                             353
#define cak_i_public                          354
#define cak_i_quick                           355
#define cak_i_radians                         356
#define cak_i_range                           357
#define cak_i_raw                             358
#define cak_i_rawtohex                        359
#define cak_i_read                            360
#define cak_i_real                            361
#define cak_i_recursive                       362
#define cak_i_references                      363
#define cak_i_register                        364
#define cak_i_reject                          365
#define cak_i_relative                        366
#define cak_i_release                         367
#define cak_i_remote                          368
#define cak_i_remove                          369
#define cak_i_rename                          370
#define cak_i_replace                         371
#define cak_i_replication                     372
#define cak_i_resource                        373
#define cak_i_restart                         374
#define cak_i_restore                         375
#define cak_i_restrict                        376
#define cak_i_resume                          377
#define cak_i_return                          378
#define cak_i_returns                         379
#define cak_i_reuse                           380
#define cak_i_revoke                          381
#define cak_i_rfill                           382
#define cak_i_right                           383
#define cak_i_role                            384
#define cak_i_rollback                        385
#define cak_i_round                           386
#define cak_i_row                             387
#define cak_i_rowid                           388
#define cak_i_rowno                           389
#define cak_i_rownum                          390
#define cak_i_rows                            391
#define cak_i_rpad                            392
#define cak_i_rtrim                           393
#define cak_i_same                            394
#define cak_i_sample                          395
#define cak_i_sapr3                           396
#define cak_i_save                            397
#define cak_i_savepoint                       398
#define cak_i_schema                          399
#define cak_i_second                          400
#define cak_i_seconds                         401
#define cak_i_select                          402
#define cak_i_selectivity                     403
#define cak_i_selupd                          404
#define cak_i_sequence                        405
#define cak_i_serial                          406
#define cak_i_serverdb                        407
#define cak_i_session                         408
#define cak_i_set                             409
#define cak_i_share                           410
#define cak_i_show                            411
#define cak_i_shutdown                        412
#define cak_i_sign                            413
#define cak_i_sin                             414
#define cak_i_sinh                            415
#define cak_i_smallint                        416
#define cak_i_snapshot                        417
#define cak_i_some                            418
#define cak_i_soundex                         419
#define cak_i_sounds                          420
#define cak_i_space                           421
#define cak_i_sqlid                           422
#define cak_i_sqlmode                         423
#define cak_i_sqrt                            424
#define cak_i_stamp                           425
#define cak_i_standard                        426
#define cak_i_standby                         427
#define cak_i_start                           428
#define cak_i_startpos                        429
#define cak_i_stat                            430
#define cak_i_state                           431
#define cak_i_static                          432
#define cak_i_statistics                      433
#define cak_i_stddev                          434
#define cak_i_stop                            435
#define cak_i_storage                         436
#define cak_i_subdate                         437
#define cak_i_subpages                        438
#define cak_i_substr                          439
#define cak_i_substring                       440
#define cak_i_subtime                         441
#define cak_i_subtrans                        442
#define cak_i_sum                             443
#define cak_i_suspend                         444
#define cak_i_switch                          445
#define cak_i_synchronize                     446
#define cak_i_synonym                         447
#define cak_i_sysdate                         448
#define cak_i_sysdba                          449
#define cak_i_system                          450
#define cak_i_tabid                           451
#define cak_i_table                           452
#define cak_i_tablespace                      453
#define cak_i_takeover                        454
#define cak_i_tan                             455
#define cak_i_tanh                            456
#define cak_i_tape                            457
#define cak_i_temp                            458
#define cak_i_then                            459
#define cak_i_time                            460
#define cak_i_timediff                        461
#define cak_i_timeout                         462
#define cak_i_timestamp                       463
#define cak_i_timezone                        464
#define cak_i_to                              465
#define cak_i_toidentifier                    466
#define cak_i_topic                           467
#define cak_i_to_char                         468
#define cak_i_to_date                         469
#define cak_i_to_number                       470
#define cak_i_trace                           471
#define cak_i_transaction                     472
#define cak_i_translate                       473
#define cak_i_trigger                         474
#define cak_i_trim                            475
#define cak_i_true                            476
#define cak_i_trunc                           477
#define cak_i_truncate                        478
#define cak_i_try                             479
#define cak_i_type                            480
#define cak_i_ucase                           481
#define cak_i_uid                             482
#define cak_i_unicode                         483
#define cak_i_union                           484
#define cak_i_unique                          485
#define cak_i_unknown                         486
#define cak_i_unload                          487
#define cak_i_unlock                          488
#define cak_i_until                           489
#define cak_i_unused                          490
#define cak_i_update                          491
#define cak_i_upper                           492
#define cak_i_usa                             493
#define cak_i_usage                           494
#define cak_i_user                            495
#define cak_i_usergroup                       496
#define cak_i_userid                          497
#define cak_i_using                           498
#define cak_i_utcdate                         499
#define cak_i_utcdiff                         500
#define cak_i_validproc                       501
#define cak_i_value                           502
#define cak_i_values                          503
#define cak_i_varchar                         504
#define cak_i_varchar2                        505
#define cak_i_vargraphic                      506
#define cak_i_variance                        507
#define cak_i_verify                          508
#define cak_i_version                         509
#define cak_i_view                            510
#define cak_i_volume                          511
#define cak_i_vsize                           512
#define cak_i_vtrace                          513
#define cak_i_wait                            514
#define cak_i_week                            515
#define cak_i_weekofyear                      516
#define cak_i_when                            517
#define cak_i_whenever                        518
#define cak_i_where                           519
#define cak_i_while                           520
#define cak_i_with                            521
#define cak_i_work                            522
#define cak_i_write                           523
#define cak_i_writer                          524
#define cak_i_year                            525
#define cak_i_years                           526
#define cak_i_zoned                           527
#define cak_maxkeyword                        527
    /*=======================================================*/
    /* fileserver constants                                  */
    /*=======================================================*/
#define cak_l_ascii_sq_bracket         '['
#define cak_r_ascii_sq_bracket         ']'
#define mxak_dm_filler1                        18

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tak_complex_call_reason_Enum
{
    c_increment,
    c_set_last_key,
    c_set_last_pars,
    c_set_p_no,
    c_set_recursive
} tak_complex_call_reason_Enum;
typedef tak_complex_call_reason_Enum tak_complex_call_reason_Param;
typedef ENUM_TYPE_MSP00 (          tak_complex_call_reason, tak_complex_call_reason_Enum, c_set_recursive, unsigned char);

typedef enum tak_object_type_Enum
{
    obj_domain,
    obj_table,
    obj_temp_table,
    obj_trigger
} tak_object_type_Enum;
typedef tak_object_type_Enum tak_object_type_Param;
typedef ENUM_TYPE_MSP00 (          tak_object_type, tak_object_type_Enum, obj_trigger, unsigned char);

typedef enum tak_allow_type_Enum
{
    at_has_to_be_there,
    at_may_be_there,
    at_not_allowed
} tak_allow_type_Enum;
typedef tak_allow_type_Enum tak_allow_type_Param;
typedef ENUM_TYPE_MSP00 (          tak_allow_type, tak_allow_type_Enum, at_not_allowed, unsigned char);

typedef enum tak_progusagetyp_Enum
{
    p_notyp,
    p_column,
    p_file,
    p_index,
    p_synonym,
    p_table,
    p_user,
    p_view,
    p_domain,
    p_procedure,
    p_foreign_key
} tak_progusagetyp_Enum;
typedef tak_progusagetyp_Enum tak_progusagetyp_Param;
typedef ENUM_TYPE_MSP00 (          tak_progusagetyp, tak_progusagetyp_Enum, p_foreign_key, unsigned char);

typedef enum tak_sc_symbol_Enum
{
    s_unknown,
    s_comma,
    s_divide,
    s_eof,
    s_equal,
    s_greater,
    s_greater_or_eq,
    s_leftpar,
    s_less,
    s_less_or_eq,
    s_minus,
    s_plus,
    s_point,
    s_rightpar,
    s_semicolon,
    s_asterisk,
    s_unequal,
    s_key,
    s_not_null,
    s_ascii,
    s_updated,
    s_byte,
    s_byte_string,
    s_date,
    s_time,
    s_user,
    s_notin,
    s_in,
    s_notbetween,
    s_between,
    s_default,
    s_character,
    s_fixed,
    s_float,
    s_file,
    s_smallint,
    s_varchar,
    s_longvarchar,
    s_integer,
    s_fixed_point_literal,
    s_floating_point_literal,
    s_identifier,
    s_authid,
    s_tablename,
    s_columnname,
    s_parameter_name,
    s_special_identifier,
    s_string_literal,
    s_unsigned_integer,
    s_null,
    s_desc,
    s_or,
    s_not,
    s_and,
    s_is_not_null,
    s_is_null,
    s_count,
    s_avg,
    s_min,
    s_max,
    s_sum,
    s_abs,
    s_trunc,
    s_div,
    s_mod,
    s_concat,
    s_substr,
    s_trim,
    s_length,
    s_vsize,
    s_upper,
    s_lower,
    s_lpad,
    s_rpad,
    s_num,
    s_chr,
    s_all,
    s_any,
    s_reference_name,
    s_asc,
    s_all_priv,
    s_owner,
    s_insert,
    s_delete,
    s_update,
    s_select,
    s_selupd,
    s_index,
    s_rfill,
    s_lfill,
    s_dis_count,
    s_dis_avg,
    s_dis_sum,
    s_vs_decimal,
    s_vs_zoned,
    s_all_count,
    s_adddate,
    s_subdate,
    s_datediff,
    s_dayofweek,
    s_weekofyear,
    s_dayofyear,
    s_addtime,
    s_subtime,
    s_timediff,
    s_next_day,
    s_rowno,
    s_maketime,
    s_round,
    s_mapchar,
    s_usergroup,
    s_packed,
    s_binary,
    s_makedate,
    s_exists,
    s_expand,
    s_stamp,
    s_mult,
    s_like,
    s_notlike,
    s_sounds,
    s_notsounds,
    s_value,
    s_func_char,
    s_day,
    s_days,
    s_digits,
    s_hex,
    s_hour,
    s_microsecond,
    s_minute,
    s_month,
    s_second,
    s_timestamp,
    s_year,
    s_timezone,
    s_alter,
    s_outer_join,
    s_soundex,
    s_double_precision,
    s_link,
    s_number,
    s_sysdba,
    s_func_date,
    s_func_time,
    s_func_timestamp,
    s_colon,
    s_hostfilename,
    s_midnight,
    s_graphic,
    s_vargraphic,
    s_long_varchar,
    s_long_vargraphic,
    s_noround,
    s_is_true,
    s_is_not_true,
    s_is_false,
    s_is_not_false,
    s_to_number,
    s_ltrim,
    s_rtrim,
    s_initcap,
    s_translate,
    s_replace,
    s_ceil,
    s_floor,
    s_sign,
    s_mod_func,
    s_sqrt,
    s_power,
    s_exp,
    s_ln,
    s_log,
    s_sin,
    s_cos,
    s_tan,
    s_sinh,
    s_cosh,
    s_tanh,
    s_greatest,
    s_least,
    s_decode,
    s_stddev,
    s_dis_stddev,
    s_variance,
    s_dis_variance,
    s_chr_ora,
    s_hextoraw,
    s_add_months,
    s_last_day,
    s_months_between,
    s_dba,
    s_nextval,
    s_sequence,
    s_to_24_char,
    s_uid,
    s_rowid,
    s_user_func,
    s_currval,
    s_real,
    s_new_time,
    s_to_date,
    s_to_char,
    s_old_long,
    s_acos,
    s_asin,
    s_atan,
    s_atan2,
    s_cot,
    s_log10,
    s_pi,
    s_radians,
    s_degrees,
    s_left,
    s_right,
    s_space,
    s_dayofmonth,
    s_monthname,
    s_boolean,
    s_true,
    s_false,
    s_toidentifier,
    s_degree,
    s_cast,
    s_database,
    s_where,
    s_having,
    s_dayname,
    s_unicode,
    s_mbcs,
    s_transaction,
    s_serial,
    s_method_call,
    s_hint,
    s_utcdiff,
    s_utcdate,
    s_get_owner,
    s_get_name,
    s_case,
    s_now
} tak_sc_symbol_Enum;
typedef tak_sc_symbol_Enum tak_sc_symbol_Param;
typedef ENUM_TYPE_MSP00 (          tak_sc_symbol, tak_sc_symbol_Enum, s_now, unsigned char);

typedef enum tak_procs_Enum
{
    no_proc,
    a10,
    a11,
    a12,
    a13,
    a14,
    a15,
    a16,
    a17,
    a18,
    a19,
    a20,
    a21,
    a22,
    a23,
    a24,
    a25,
    a26,
    a27,
    a28,
    a29,
    a30,
    a31,
    a32,
    a33,
    a34,
    a35,
    a36,
    a37,
    a38,
    a39,
    a40,
    a41,
    a42,
    a43,
    a44,
    a45,
    a46,
    a47,
    a48,
    a49,
    a50,
    a51,
    a52,
    a53,
    a54,
    a55,
    a56,
    a57,
    a58,
    a59,
    a60,
    a61,
    a62,
    a63,
    a64,
    a65,
    a66,
    a67,
    a68,
    a69,
    a70,
    a71,
    a72,
    a73,
    a74,
    a75,
    a76,
    a77,
    a78,
    a79,
    a80,
    a81,
    a82,
    a83,
    a84,
    a85,
    a86,
    a87,
    a88,
    a89,
    a90,
    a63query_spec,
    a92fromsel,
    a260,
    a261,
    a262,
    a264,
    a641,
    a999ptr_node
} tak_procs_Enum;
typedef tak_procs_Enum tak_procs_Param;
typedef ENUM_TYPE_MSP00 (          tak_procs, tak_procs_Enum, a999ptr_node, unsigned char);

typedef enum tak_usertyp_Enum
{
    usuperdba,
    udba,
    uprivate,
    unoprivate,
    usysdba,
    ucontroluser
} tak_usertyp_Enum;
typedef tak_usertyp_Enum tak_usertyp_Param;
typedef ENUM_TYPE_MSP00 (          tak_usertyp, tak_usertyp_Enum, ucontroluser, unsigned char);

typedef enum tak_ddl_descriptor_Enum
{
    no_ddl,
    ddl_alter_password,
    ddl_alter_tab_add,
    ddl_alter_tab_alter,
    ddl_alter_tab_drop,
    ddl_alter_user,
    ddl_unused9,
    ddl_begin_end_load,
    ddl_comment_on,
    ddl_create_domain,
    ddl_create_index,
    ddl_create_link,
    ddl_create_filler2,
    ddl_create_package,
    ddl_create_procedure,
    ddl_create_role,
    ddl_create_filler1,
    ddl_create_synonym,
    ddl_create_table,
    ddl_create_user,
    ddl_create_view,
    ddl_db2,
    ddl_drop_domain,
    ddl_drop_index,
    ddl_drop_link,
    ddl_drop_filler2,
    ddl_drop_package,
    ddl_drop_procedure,
    ddl_drop_role,
    ddl_drop_filler1,
    ddl_drop_synonym,
    ddl_drop_table,
    ddl_drop_user,
    ddl_drop_view,
    ddl_grant_execute,
    ddl_grant_privilege,
    ddl_grant_user,
    ddl_unused10,
    ddl_rename_column,
    ddl_rename_synonym,
    ddl_rename_table,
    ddl_rename_view,
    ddl_restore_schema,
    ddl_revoke_execute,
    ddl_revoke_privilege,
    ddl_save_restore_cmd,
    ddl_store_procedure,
    ddl_usage_off,
    ddl_update_statistics,
    ddl_create_trigger,
    ddl_create_as_select,
    ddl_drop_trigger,
    ddl_add_constraint,
    ddl_drop_constraint,
    ddl_alter_constraint,
    ddl_create_sequence,
    ddl_drop_sequence,
    ddl_alter_key,
    ddl_rename_index,
    ddl_unused2,
    ddl_unused3,
    ddl_unused4,
    ddl_truncate,
    ddl_unused5,
    ddl_unused6,
    ddl_create_schema,
    ddl_alter_table,
    ddl_unused7,
    ddl_unused8,
    ddl_alter_dbproc,
    ddl_rename_user,
    ddl_create_dbfunc,
    ddl_alter_trigger
} tak_ddl_descriptor_Enum;
typedef tak_ddl_descriptor_Enum tak_ddl_descriptor_Param;
typedef ENUM_TYPE_MSP00 (          tak_ddl_descriptor, tak_ddl_descriptor_Enum, ddl_alter_trigger, unsigned char);

typedef enum tak_proc_compile_type_Enum
{
    pct_none,
    pct_dbproc,
    pct_function,
    pct_insert_trigger,
    pct_update_trigger,
    pct_delete_trigger,
    pct_multi_trigger
} tak_proc_compile_type_Enum;
typedef tak_proc_compile_type_Enum tak_proc_compile_type_Param;
typedef ENUM_TYPE_MSP00 (          tak_proc_compile_type, tak_proc_compile_type_Enum, pct_multi_trigger, unsigned char);

typedef enum tak_convert_type_Enum
{
    conv_none,
    conv_ascii_to_unicode,
    conv_unicode_to_ascii,
    conv_ascii_to_num,
    conv_unicode_to_num,
    conv_num_to_ascii,
    conv_num_to_unicode
} tak_convert_type_Enum;
typedef tak_convert_type_Enum tak_convert_type_Param;
typedef ENUM_TYPE_MSP00 (          tak_convert_type, tak_convert_type_Enum, conv_num_to_unicode, unsigned char);
    /* */

typedef enum tak_table_attribute_set__Enum
{
    ta_fact,
    ta_dimension,
    ta_bwhierarchy,
    ta_no_references_view,
    ta_no_fixed_length_column
} tak_table_attribute_set__Enum;
typedef tak_table_attribute_set__Enum tak_table_attribute_set__Param;
typedef SMALLSET_TYPE_MSP00 (      tak_table_attribute_set, tak_table_attribute_set__Enum, ta_no_fixed_length_column);
    /* */
typedef ARRAY_TYPE_MSP00 (         tak_two_int2, tsp00_Int2, 2);

typedef struct                     tak_connect_rec
{
    tsp00_KnlIdentifier cn_username;
    tsp00_Int2          cn_timeout;
    tsp00_CryptPw       cn_password;
    tgg00_HandlingSet   cn_global_state;
    tsp00_Int4          cn_tmp_cache_size;
    tsp00_C8            cn_receivedPw;
    tsp00_Uint1         cn_messcode;
    pasbool             cn_internal;
    pasbool             cn_mysql_connect;
    pasbool             cn_oldVersion;
} tak_connect_rec;

typedef struct                     tak_sm_description
{
    tsp00_Int2          sm_error_cnt;
    pasbool             sm_must_local;
    pasbool             sm_return_req;
    pasbool             sm_not_local;
    pasbool             sm_filler1;
    tgg00_BasisError    sm_expected_error;
    ARRAY_VAR_MSP00 (         sm_errorlist, tgg00_BasisError, cak_max_sm_error);
} tak_sm_description;

typedef struct                     tak_user_info
{
    tgg00_Surrogate     ui_id;
    tgg00_Surrogate     ui_owner;
    pasbool             ui_is_role;
    tak_usertyp         ui_kind;
} tak_user_info;

typedef struct                     tak_parskey
{
    tsp00_C3            p_count;
    tsp00_C1            p_id;
    tgg00_MessType      p_kind;
    tsp00_Uint1         p_no;
    tsp00_Int2          p_filler;
} tak_parskey;

typedef struct                     tak_parsid
{
    tgg91_SessionNo     pid_session;
    union
    {
    /* true */
        struct tak_parsid_true
        {
            tak_parskey         pid_parsk_F;
        } C_true;
    /* false */
        struct tak_parsid_false
        {
            tsp00_C4            pid_fill1_F;
            tsp00_C2            pid_fill2_F;
            tsp00_C1            pid_appl_info_F;
            tsp00_C1            pid_dtime_info_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tak_parskey        &pid_parsk              ()  { return this->variant.C_true.pid_parsk_F; };
    tsp00_C4           &pid_fill1              ()  { return this->variant.C_false.pid_fill1_F; };
    tsp00_C2           &pid_fill2              ()  { return this->variant.C_false.pid_fill2_F; };
    tsp00_C1           &pid_appl_info          ()  { return this->variant.C_false.pid_appl_info_F; };
    tsp00_C1           &pid_dtime_info         ()  { return this->variant.C_false.pid_dtime_info_F; };
    /* const accessor functions */
    const tak_parskey  &pid_parsk              () const  { return this->variant.C_true.pid_parsk_F; };
    const tsp00_C4     &pid_fill1              () const  { return this->variant.C_false.pid_fill1_F; };
    const tsp00_C2     &pid_fill2              () const  { return this->variant.C_false.pid_fill2_F; };
    const tsp00_C1     &pid_appl_info          () const  { return this->variant.C_false.pid_appl_info_F; };
    const tsp00_C1     &pid_dtime_info         () const  { return this->variant.C_false.pid_dtime_info_F; };
#endif    /* defined (__cplusplus) */
} tak_parsid;

typedef enum tak_special_node_info__Enum
{
    ni_complex_predicate,
    ni_complex_string_id,
    ni_info_node,
    ni_skip_node,
    ni_blank_skip
} tak_special_node_info__Enum;
typedef tak_special_node_info__Enum tak_special_node_info__Param;
typedef SMALLSET_TYPE_MSP00 (      tak_special_node_info, tak_special_node_info__Enum, ni_blank_skip);

typedef struct                     tak_ap_node
{
    tak_procs           n_proc;
    tak_special_node_info n_special;
    tak_sc_symbol       n_symb;
    tsp00_DataType      n_datatype;
    tsp00_Int2          n_subproc;
    tsp00_Int2          n_length;
    tsp00_Int4          n_pos;
    tsp00_Int2          n_lo_level;
    tsp00_Int2          n_sa_level;
} tak_ap_node;
typedef ARRAY_TYPE_MSP00 (         tak_ap_max_tree, tak_ap_node, cak_max_node - 0 + 1);
typedef tak_ap_max_tree           *tak_ap_max_tree_ptr;

typedef enum tak_scanner_states__Enum
{
    scs_reserved_check,
    scs_pack,
    scs_hint_allowed
} tak_scanner_states__Enum;
typedef tak_scanner_states__Enum tak_scanner_states__Param;
typedef SMALLSET_TYPE_MSP00 (      tak_scanner_states, tak_scanner_states__Enum, scs_hint_allowed);

typedef struct                     tak_scanner_glob
{
    tak_sc_symbol       sc_symb;
    tak_sc_symbol       sc_eof_symb;
    tsp00_Int2          sc_sylength;
    tsp00_Int4          sc_sypos;
    tsp00_Int4          sc_newpos;
    tsp00_Int4          sc_lastpos;
    tsp00_Int4          sc_missing_kw_pos;
    tsp00_Int2          sc_double_quote;
    tak_scanner_states  sc_states;
    pasbool             sc_filler;
    tsp00_Int2          sc_eof_kw;
} tak_scanner_glob;
    /* PTS 1111575 E.Z. */

typedef enum tak_execution_kind_Enum
{
    only_parsing,
    only_executing,
    parsing_executing,
    pars_then_execute,
    only_syntax
} tak_execution_kind_Enum;
typedef tak_execution_kind_Enum tak_execution_kind_Param;
typedef ENUM_TYPE_MSP00 (          tak_execution_kind, tak_execution_kind_Enum, only_syntax, unsigned char);
typedef SET_TYPE_MSP00 (           tak_charset, unsigned char, 255, 33);
typedef ARRAY_TYPE_MSP00 (         tak_sqlm_charset, tak_charset, tsp00_SqlMode);
