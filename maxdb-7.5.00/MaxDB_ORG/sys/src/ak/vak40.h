
/* some common prolog for every module
 */

#ifndef VAK40_H
#define VAK40_H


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

#ifndef VSP002_H
#include "vsp002.h"
#endif

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_1_H
#include "gsp03_1.h"
#endif

#ifndef VSP008_H
#include "vsp008.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK40_H
#include "gak40.h"
#endif

#ifndef GAK71_H
#include "gak71.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_to_undef                     true
#define c_change_to_unicode            true
#define count_allocatorstatistic                9
    /* PTS 1115043 E.Z. */
#define count_bad_index                         3
#define count_column_select                    26
#define count_monitor_oms                      75
    /* PTS 1115043 E.Z. */
#define count_connect                           4
#define count_connect_param_s                   5    /* PTS 1105303 / 1115043 E.Z. / 1116602 E.Z. */
#define count_constraint                        3
#define count_container                        13
#define count_container_roots                  10    /* PTS 1115641 F.F. / 1118335 F.F */
#define count_container_chains                  7    /* PTS 1115641 F.F. */
#define count_container_keys                    3    /* PTS 1115641 F.F. */
#define count_consistent_view                   7    /* PTS 1120151 F.F. / 1125502 F.F */
#define count_cons_columns                      6
#define count_ctrl_config                      23    /* PTS 1000211, T.A. 1999-07-12 */
#define count_ctrl_devspaces                    5
#define count_ctrl_io_stats                     5
#define count_ctrl_log_stats                   23
    /*      count_ctrl_cache_stats= 5; */
    /* PTS 1120445 D.T. */
#define count_ctrl_locks                        7
#define count_dbfunction                        7
#define count_dbfunc_params                    11
    /* PTS 1115043 E.Z. */
#define count_dbm_state                        15
#define count_domain_data                       6
#define count_explain                           5
#define count_files_old                         8
#define count_join_explain                      9
#define count_history_info                      7
#define count_sequence_explain                  1
#define count_heap_content                     14
#define count_index_select                     15    /* PTS 1114498 E.Z. */
    /* PTS 1115043 E.Z. */
#define count_info_gc_stats                    17
    /* PTS 1107717 E.Z. */
#define count_internal_state                    3
#define count_link_select                      13
#define count_lock_select                      23
#define count_methods                           7
#define count_mapset_select                     5
#define count_monitor                           3
#define count_objects                           9
#define count_oms_memory                        7
#define count_oms_lock_info                     5    /* PTS 1110315 */
#define count_oms_versions                     11    /* PTS 1112041 */
    /* PTS 1117690 */
#define count_odbc_columns                     12
#define count_odbc_st_index                     6
#define count_odbc_st_table                     4
#define count_optimize_select                   7
#define count_param_select                     14
#define count_parsinfos                         6
#define count_priv_granted_to                   6
#define count_privileges                       10
#define count_dbproc_select                    17
#define count_ref_column                        6
#define count_roots                             7
#define count_roles                             7    /* PTS 1104069 */
#define count_all_roles                         4    /* PTS 1104069 */
#define count_sequence_select                  14
#define count_serverdb_select                   2
#define count_session_roles                     1
#define count_show_view                         3
    /* PTS 1109404 E.Z. */
#define count_spinlocks                         8
#define count_st_config_sel                     3
#define count_st_devspace                       6
#define count_st_index                          7
#define count_st_lock                           2
#define count_st_serverdb                      25    /* CR 1113689 */
#define count_st_table                          5
    /* PTS 1107952 E.Z. */
#define count_st_user                           4
    /* PTS 1114549 E.Z. */
#define count_sm_connection                     8
    /* PTS 1105189 E.Z. */
#define count_sm_region                        10
#define count_sm_storage                        3
#define count_sm_ioaccess                       6
#define count_sm_backupioaccess                 7
#define count_sm_special_thread                 2
#define count_sm_ukthread                      11
#define count_sm_deviothread                    8
#define count_sm_task                          12
#define count_sm_totalcount                    16
    /* PTS 1110965 E.Z. */
    /* PTS 1111217 E.Z. */
#define count_sm_task_detail                   68
    /* END PTS 1105189 E.Z. */
#define count_schema                            4
#define count_synonym_select                   12
#define count_table_select                     28    /* PTS 1117381 E.Z. */
    /* PTS 1109995 E.Z. */
#define count_trans                            17
#define count_trig_param_sel                   12
#define count_trigger_select                   11
#define count_u_domain_select                  16
#define count_user_select                      22    /* PTS 1117216 E.Z. */
#define count_user_tasks                        2
#define count_version_old                       2
#define count_view_select                       5
#define count_view_uses_tab                     6
#define count_xparam                            2
#define showkeylen                              4
#define shinfooffset                   (cgg_rec_key_offset + showkeylen)
#define ln_action                       "ACTION            "
#define ln_active                       "ACTIVE            "
#define ln_active_gc_taskid             "ACTIVE_GC_TASKID  "    /* PTS 1115641 F.F. */
#define ln_activateCount                "ACTIVATE_COUNT    "
#define ln_allocated_bytes              "ALLOCATED_BYTES   "
#define ln_allocates                    "ALLOCATES         "
#define ln_allocator                    "ALLOCATOR         "
#define ln_allocator_base               "ALLOCATOR_BASE    "
#define ln_alterdate                    "ALTERDATE         "
#define ln_altertime                    "ALTERTIME         "
#define ln_appl_process                 "APPL_PROCESS      "
#define ln_appl_node                    "APPL_NODEID       "
#define ln_archive                      "ARCHIVE           "
#define ln_ascii_offset                 "ASCII_OFFSET      "
#define ln_avgWaitForLockobj            "LOCKOBJAVGWAITTIME"
#define ln_avgvarobjsize                "AVG_VAR_OBJ_SIZE  "
#define ln_avg_strbuf_read              "AVG_STRBUF_READ   "
#define ln_avg_strbuf_write             "AVG_STRBUF_WRITTEN"
#define ln_avg_strrow_read              "AVG_STRROW_READ   "
#define ln_avg_strrow_write             "AVG_STRROW_WRITTEN"
#define ln_base_allocates               "BASE_ALLOCATES    "
#define ln_base_deallocates             "BASE_DEALLOCATES  "
#define ln_bwhierarchy                  "BWHIERARCHY       "
#define ln_cache_size                   "CACHE_SIZE        "
#define ln_call_cnt                     "CALL_CNT          "
#define ln_call_stack_id                "CALL_STACK_ID     "
#define ln_call_stack                   "CALL_STACK        "
#define ln_cancelled                    "CANCELLED         "    /* PTS 1120151 FF 2003-01-29 */
#define ln_chain_id                     "CHAIN_ID          "    /* PTS 1115641 F.F. */
#define ln_checkpoints                  "CHECKPOINTS       "
#define ln_close_version                "CLOSE_VERSION     "
#define ln_coclsid                      "COCLSID           "
#define ln_code                         "CODE              "
#define ln_colcount                     "COLCOUNT          "
#define ln_columnno                     "COLUMNNO          "
#define ln_column_index                 "COLUMN_OR_INDEX   "
#define ln_column_priv                  "COLUMNPRIVILEGES  "
#define ln_comment                      "COMMENT           "
    /* PTS 1107717 E.Z. */
#define ln_component                    "COMPONENT         "
#define ln_connect                      "CONNECT           "
#define ln_consistent_view              "CONSISTENT_VIEW   "
#define ln_constraintname               "CONSTRAINTNAME    "
#define ln_container_sequel_no          "SEQUELCONTAINER   "    /* PTS 1115641 F.F. */
#define ln_container_no                 "CONTAINERNO       "
#define ln_coordinator                  "COORDINATOR       "
#define ln_costwarning                  "COSTWARNING       "
#define ln_costlimit                    "COSTLIMIT         "
#define ln_number                       "NUMBER            "
#define ln_create_version               "CREATE_VERSION    "
#define ln_creator_trans                "CREATOR_TRANSCOUNT"    /* PTS 1125502 FF 2003-12-03 */
#define ln_cycle_flag                   "CYCLE_FLAG        "
#define ln_class_id                     "CLASS_ID          "
#define ln_class_name                   "CLASS_NAME        "
#define ln_date_format                  "DATE_FORMAT       "
#define ln_dbfunction                   "DBFUNCTION        "
#define ln_dbproc                       "DBPROCEDURE       "
#define ln_deallocates                  "DEALLOCATES       "
#define ln_defaultcode                  "DEFAULTCODE       "    /* PTS 1117216 E.Z. */
#define ln_defaultrole                  "DEFAULTROLE       "    /* PTS 1104069 */
#define ln_defaultfunction              "DEFAULTFUNCTION   "
#define ln_definition                   "DEFINITION        "
#define ln_delete                       "DELETE            "
#define ln_delete_flag                  "DELETED           "    /* PTS 1115641 FF */
#define ln_delete_in_version            "DELETE_IN_VERSION "
#define ln_delete_obj                   "DELETE_OBJ        "
#define ln_delete_oms                   "OMS_DELETE        "
#define ln_delete_lc                    "LC_DELETE         "
#define ln_delete_var_obj               "DELETE_VAR_OBJ    "
#define ln_delta_alloc_min              "DELTA_ALLOC_MIN   "
#define ln_delta_alloc_max              "DELTA_ALLOC_MAX   "
#define ln_delta_alloc_avg              "DELTA_ALLOC_AVG   "
#define ln_deref                        "DEREF             "
#define ln_deref_iter                   "DEREF_ITERATOR_LC "    /* PTS 1107819 T.A 2000-09-13 */
#define ln_deref_lc                     "DEREF_VIA_LC      "
#define ln_deref_key                    "DEREF_VIA_KEY     "
#define ln_dimension                    "DIMENSION         "
#define ln_disabled                     "DISABLED          "
#define ln_dist_values                  "DISTINCTVALUES    "
#define ln_dispid                       "DISPID            "
#define ln_domainowner                  "DOMAINOWNER       "
#define ln_dropFile                     "DROP_FILE         "
#define ln_drop_version                 "DROP_VERSION      "
#define ln_dynamic                      "DYNAMIC           "
#define ln_emergency                    "EMERGENCYCHUNKSIZE"
#define ln_emergencyInUse               "EMERGENCYINUSE    "
#define ln_emergencyMaxUsed             "EMERGENCYMAXUSED  "
#define ln_empty_pages                  "EMPTY_PAGES       "
#define ln_error_count                  "FOUNDERRORCOUNT   "
#define ln_estimated_pages              "ESTIMATED_PAGES   "
#define ln_exceptions                   "EXCEPTIONS        "
#define ln_execution_kind               "EXECUTION_KIND    "
#define ln_fact                         "FACT              "
#define ln_file                         "FILE              "
#define ln_file_empty                   "FILE_EMPTY        "
#define ln_file_no                      "FILE_NO           "
#define ln_file_id                      "FILE_ID           "
#define ln_first_trans                  "FIRST_TRANS       "
#define ln_first_trans_used             "FIRST_TRANS_USED  "
#define ln_free                         "BYTES_IN_FREELIST "
#define ln_free_cnt                     "FREE_CNT          "
#define ln_free_max                     "FREE_MAX          "
#define ln_free_min                     "FREE_MIN          "
#define ln_free_sum                     "FREE_SUM          "
#define ln_freepages                    "FREE_PAGES        "
#define ln_garbage_obj_checked          "GARBAGEOBJCHECKED "
#define ln_garbage_obj_released         "GARBAGEOBJRELEASED"
#define ln_granted                      "GRANTED           "
#define ln_grantee                      "GRANTEE           "
#define ln_granteeowner                 "GRANTEEOWNER      "
#define ln_groupname                    "GROUPNAME         "
#define ln_guid                         "GUID              "
#define ln_iid                          "IID               "
#define ln_increment                    "INCREMENT_BY      "
#define ln_insert                       "INSERT            "
#define ln_intern                       "INTERN            "
#define ln_in_out                       "IN/OUT-TYPE       "
#define ln_isolevel                     "ISOLEVEL          "
#define ln_kb                           "HEAPSIZE (BYTES)  "
#define ln_kernel                       "KERNEL            "
#define ln_keycolumnno                  "KEYCOLUMNNO       "
#define ln_keyleafpages                 "KEY_LEAF_PAGES    "    /* PTS 1107153, T.A. 17.07.2000 */
#define ln_key_in_version               "DEREFKEYIN_VERSION"
#define ln_key_part_count               "KEY_PARTITIONCOUNT"    /* PTS 1115641 F.F. */
#define ln_key_root                     "KEY_ROOT          "    /* PTS 1115641 F.F. */
#define ln_key_seq                      "KEY_SEQ           "
#define ln_language                     "LANGUAGE          "
#define ln_last_number                  "LAST_NUMBER       "
#define ln_last_trans                   "LAST_TRANS        "
#define ln_last_trans_used              "LAST_TRANS_USED   "
#define ln_last_used                    "LAST_USED         "
#define ln_last_write                   "LAST_WRITE        "
#define ln_level0                       "CALL_STACK_LVL_0  "
#define ln_level1                       "CALL_STACK_LVL_1  "
#define ln_level2                       "CALL_STACK_LVL_2  "
#define ln_level3                       "CALL_STACK_LVL_3  "
#define ln_level4                       "CALL_STACK_LVL_4  "
#define ln_level5                       "CALL_STACK_LVL_5  "
#define ln_level6                       "CALL_STACK_LVL_6  "
#define ln_level7                       "CALL_STACK_LVL_7  "
#define ln_level8                       "CALL_STACK_LVL_8  "
#define ln_level9                       "CALL_STACK_LVL_9  "
#define ln_loadvarobj                   "LOAD_VAR_OBJ      "
#define ln_log_hops                     "LC_LOG_HOPS       "
#define ln_log_hops_iter                "LC_LOG_HOPS_ITER  "    /* PTS 1107819 T.A 2000-09-13 */
#define ln_lock                         "LC_LOCK           "
#define ln_lock_handle                  "LOCK_HANDLE       "    /* PTS 1110315 */
#define ln_lock_mode                    "LOCK_MODE         "
#define ln_lock_state                   "LOCK_STATE        "
#define ln_lock_timeout                 "LOCK_TIMEOUT      "
#define ln_log_not_saved                "LOG_NOT_SAVED     "
#define ln_log_pages                    "LOG_PAGES         "
#define ln_log_since_bup                "LOG_SINCE_BACKUP  "
#define ln_log_segment_size             "LOG_SEGMENT_SIZE  "
#define ln_max_chains                   "MAX_CHAINS        "    /* PTS 1115641 F.F. */
#define ln_max_obj_body_size            "MAX_OBJBODYSIZE   "    /* PTS 1115641 F.F. */
#define ln_max_obj_per_page             "MAX_OBJPERPAGE    "    /* PTS 1115641 F.F. */
#define ln_max_used_pages               "MAX_USED_PAGES    "    /* PTS 1113689/1121965 */
#define ln_max_strbuf_read              "MAX_STRBUF_READ   "
#define ln_max_strbuf_write             "MAX_STRBUF_WRITTEN"
#define ln_max_strrow_read              "MAX_STRROW_READ   "
#define ln_max_strrow_write             "MAX_STRROW_WRITTEN"
#define ln_malloc_cnt                   "MALLOC_CNT        "
#define ln_malloc_max                   "MALLOC_MAX        "
#define ln_malloc_min                   "MALLOC_MIN        "
#define ln_malloc_sum                   "MALLOC_SUM        "
#define ln_mallocated                   "USED_BY_OMS_MALLOC"
#define ln_mapsetname                   "MAPCHARSETNAME    "
#define ln_map_char                     "MAP CHARACTER     "
#define ln_map_code                     "MAP CODE          "
#define ln_marked                       "MARKED            "    /* JA 1998-11-13 */
#define ln_max_pno                      "MAX_DATA_PAGE_NO  "
#define ln_max_perm                     "MAX_PERM_PAGES    "
#define ln_max_subtrans_lvl             "MAX_SUBTRANS_LEVEL"
#define ln_max_value                    "MAX_VALUE         "
#define ln_method                       "METHODNAME        "
#define ln_min_strbuf_read              "MIN_STRBUF_READ   "
#define ln_min_strbuf_write             "MIN_STRBUF_WRITTEN"
#define ln_min_strrow_read              "MIN_STRROW_READ   "
#define ln_min_strrow_write             "MIN_STRROW_WRITTEN"
#define ln_min_value                    "MIN_VALUE         "
#define ln_name1                        "NAME1             "
#define ln_name2                        "NAME2             "
#define ln_new_old                      "NEW/OLD_TYPE      "
#define ln_new_cons_view_avg            "NEWCONSVIEWAVGWAIT"
#define ln_new_cons_view_max            "NEWCONSVIEWMAXWAIT"
#define ln_new_cons_view_min            "NEWCONSVIEWMINWAIT"
#define ln_no                           "NO                "
#define ln_nullable                     "NULLABLE          "
#define ln_num_key_part                 "KEY_PARTITION     "    /* PTS 1115641 F.F. */
#define ln_num_value                    "NUMERIC_VALUE     "
#define ln_objectcount                  "OBJECTCOUNT       "    /* PTS 1115641 F.F. */
#define ln_objectid                     "OBJECTID          "
#define ln_objectname                   "OBJECTNAME        "
#define ln_objecttype                   "OBJECTTYPE        "
#define ln_occupancy                    "OCCUPANCY         "
#define ln_offset                       "OFFSET            "
#define ln_oms_avgHashChain             "OMS_AVG_HASH_CHAIN"    /* PTS 1133312  */
#define ln_oms_max_chain_len            "OMS_MAX_CHAIN_LEN "    /* PTS 1118855 */
#define ln_oms_read_cache_hit           "OMS_KEY_CACHE_HIT "    /* PTS 1117571 */
#define ln_oms_read_cache_miss          "OMS_KEY_CACHE_MISS"    /* PTS 1117571 */
#define ln_oms_read_version             "OMS_KEY_VERSION   "    /* PTS 1117571 */
#define ln_oms_rehash                   "OMS_REHASH        "    /* PTS 1118855 */
#define ln_omsRelease                   "OMS_RELEASE       "    /* PTS 1133312  */
#define ln_omsReleaseDone               "OMS_RELEASE_DONE  "    /* PTS 1133312  */
#define ln_oms_log_pages                "OMS_LOG_USED      "
#define ln_oms_log_min_free             "OMS_LOG_MIN_FREE  "
#define ln_oms_terminate                "OMS_TERMINATE     "
#define ln_open                         "OPEN              "
#define ln_open_date                    "OPEN_DATE         "
#define ln_open_time                    "OPEN_TIME         "
#define ln_open_trans                   "OPEN_TRANS        "
#define ln_open_version                 "OPEN_VERSION      "
#define ln_out_of_date                  "OUT_OF_DATE       "
#define ln_owner                        "OWNER             "
#define ln_ownerid                      "OWNERID           "
#define ln_owner_owner                  "OWNER_OWNER       "
#define ln_order_flag                   "ORDER_FLAG        "
#define ln_package                      "PACKAGE           "
#define ln_pagecount                    "PAGECOUNT         "
#define ln_pages                        "PAGES             "
#define ln_param_no                     "PARAM_NO          "
#define ln_parameter                    "PARAMETER         "
#define ln_parametername                "PARAMETERNAME     "
#define ln_parameter1                   "PARAM1            "
#define ln_parameter2                   "PARAM2            "
#define ln_parameter3                   "PARAM3            "
#define ln_parameter4                   "PARAM4            "
#define ln_parseid                      "PARSEID           "
#define ln_partner                      "PARTNER SERVERDB  "
#define ln_pct_log_not_saved            "PCT_LOG_NOT_SAVED "
#define ln_pct_unused                   "PCT_PAGES_UNUSED  "
#define ln_pct_used_pages               "PCT_USED_PAGES    "
#define ln_pct_used_log                 "PCT_LOGUSED       "
#define ln_pct_used_perm                "PCT_PERM_USED     "
#define ln_pct_used_temp                "PCT_TEMP_USED     "
#define ln_physicalcolno                "PHYSICAL_COLUMNNO "
#define ln_permpages                    "PERMCOUNT         "
#define ln_precision                    "PRECISION         "
#define ln_process                      "PROCESS           "
#define ln_prog_id                      "PROG_ID           "
#define ln_public                       "PUBLIC            "
#define ln_pwcreatedate                 "PWCREATEDATE      "
#define ln_pwcreatetime                 "PWCREATETIME      "
#define ln_radix                        "RADIX             "
#define ln_read_in_version              "DEREF_IN_VERSION  "
#define ln_read_only                    "READONLY          "
#define ln_refcolumnname                "REFCOLUMNNAME     "
#define ln_refname                      "REFNAME           "
#define ln_reftablen                    "REFTABLENAME      "
#define ln_refowner                     "REFOWNER          "
#define ln_refkind                      "REFKIND           "
#define ln_release_empty_pages          "RELEASEEMPTYPAGES "    /* PTS 1115641 F.F. */
#define ln_relHistCreateObjFile         "HIST_CREATE_FILE  "
#define ln_relHistDeleteObj             "HIST_DELETE_OBJ   "
#define ln_relHistDropObjFile           "HIST_DROP_FILE    "
#define ln_relHistEntryNormal           "RELHIST_NORMAL    "
#define ln_relHistEntrySensitive        "RELHIST_SENSITIVE "
#define ln_relHistEntryTrunc            "RELHIST_TRUNCATE  "
#define ln_relHistLockObj               "HIST_LOCK_OBJ     "
#define ln_relHistInsertObj             "HIST_INSERT_OBJ   "
#define ln_relHistNewObj                "HIST_NEW_OBJ      "
#define ln_relHistUpdateObj             "HIST_UPDATE_OBJ   "
#define ln_relPageEmpty                 "RELPAGE_EMPTY     "
#define ln_relPageDrop                  "RELPAGE_DROPFILE  "
#define ln_remote_loc                   "REMOTE_LOCATION   "
#define ln_replication                  "REPLICATION       "
#define ln_req_mode                     "REQ_MODE          "
#define ln_req_state                    "REQ_STATE         "
#define ln_req_timeout                  "REQ_TIMEOUT       "
#define ln_reserved                     "RESERVED          "
#define ln_role                         "ROLE              "
#define ln_root                         "ROOT              "
#define ln_rows                         "ROWS              "
#define ln_rowid                        "ROWID             "
#define ln_rowid_hex                    "ROWID_HEX         "
#define ln_rowid_len                    "ROWID_LENGTH      "
#define ln_rte                          "RUNTIMEENVIRONMENT"
#define ln_rule                         "RULE              "
#define ln_runtime                      "RUNTIME           "
#define ln_runtime_max                  "RUNTIME_MAX       "
#define ln_runtime_min                  "RUNTIME_MIN       "
#define ln_sample_percent               "SAMPLE_PERCENT    "
#define ln_sample_rows                  "SAMPLE_ROWS       "
#define ln_savepoints                   "SAVEPOINTS        "
#define ln_schema                       "SCHEMA            "
#define ln_schema_handle                "SCHEMA_HANDLE     "    /* PTS 1113287 */
#define ln_sequence_name                "SEQUENCE_NAME     "
#define ln_serverdb                     "SERVERDB          "
#define ln_serverdb_full                "SERVERDB_FULL     "
#define ln_servernode                   "SERVERNODE        "
#define ln_session                      "SESSION           "
#define ln_session_roles                "SESSION_ROLES     "
#define ln_shortcol_pages               "SHORT_COLUMN_PAGES"    /* h.b. PTS 1107061 */
#define ln_size                         "SIZE              "
#define ln_sort                         "SORT              "
#define ln_sqlmode                      "SQLMODE           "
#define ln_sql_support                  "SQL_SUPPORT       "
#define ln_store                        "OMS_STORE         "
#define ln_store_lc                     "LC_STORE          "
#define ln_storevarobj                  "STORE_VAR_OBJ     "
#define ln_subroot                      "SUBROOT           "    /* PTS 1115641 F.F. */
#define ln_sub_commit                   "SUBTRANS_COMMIT   "
#define ln_sub_rollback                 "SUBTRANS_ROLLBACK "
#define ln_sub_trans                    "SUB_TRANS         "    /* PTS 1108234 JA 2001-01-19 */
#define ln_store_in_version             "STORE_IN_VERSION  "
#define ln_strat                        "STRATEGY          "
#define ln_synowner                     "SYNONYMOWNER      "
#define ln_sysinfokey                   "SYSINFOKEY        "
#define ln_system                       "SYSTEM            "
#define ln_t                            "T                 "
#define ln_tabletype                    "TABLETYPE         "
#define ln_tabid                        "TABLEID           "
#define ln_taskid                       "TASKID            "
#define ln_templimit                    "TEMPLIMIT         "
#define ln_temppages                    "TEMPCOUNT         "
#define ln_termid                       "TERMID            "
#define ln_timeout                      "TIMEOUT           "
#define ln_out_of_memory                "OUT_OF_MEMORY     "
#define ln_timeout_upb                  "MAXTIMEOUT        "
#define ln_transid                      "TRANSCOUNT        "
#define ln_transstate                   "TRANSSTATE        "
#define ln_trans_version                "TRANSVERSION      "
#define ln_trigger                      "TRIGGERNAME       "
#define ln_type_uid                     "TYPE_UID          "
#define ln_unloaded                     "UNLOADED          "
#define ln_unicode_offset               "UNICODE_OFFSET    "
#define ln_unused                       "UNUSED_PAGES      "
#define ln_unused_byte_per_page         "UNUSED_BYTEPERPAGE"    /* PTS 1118335 FF */
#define ln_update                       "UPDATE            "
#define ln_updated                      "UPDATED_PERM_PAGES"
#define ln_upddate                      "UPDSTATDATE       "
#define ln_updtime                      "UPDSTATTIME       "
#define ln_used_bytes                   "USED_BYTES        "
#define ln_used                         "INDEX_USED        "
#define ln_used_blocks                  "USED_BLOCKS       "
#define ln_used_log_pages               "USED_LOG_PAGES    "
#define ln_used_pages                   "USED_PAGES        "
#define ln_used_perm                    "USED_PERM_PAGES   "
#define ln_used_temp                    "USED_TEMP_PAGES   "
#define ln_user_cache                   "CATALOG_CACHE_SIZE"
#define ln_usermode                     "USERMODE          "
#define ln_user_id                      "USER_ID           "
#define ln_version_id                   "OMS_VERSION_ID    "
#define ln_version_desc                 "VERSION_DESC      "    /* PTS 1117690 */
#define ln_volume                       "VOLUMENAME        "
#define ln_waitForChckpt                "WAIT_FOR_CHKPT    "
#define ln_wait_for_lockobj             "LOCKOBJ_WAITS     "
#define ln_withCheckOption              "WITH_CHECK_OPTION "
#define ln_write_trans                  "WRITE_TRANS       "    /* PTS 1108234 JA 2001-01-19 */
#define ln_spinlock_name                "SPINLOCK_NAME     "    /* PTS 1109404 E.Z. */
#define ln_locks                        "LOCKS             "    /* PTS 1109404 E.Z. */
#define ln_total_spin_loops             "TOTAL_SPIN_LOOPS  "    /* PTS 1109404 E.Z. */
#define ln_total_yield_loops            "TOTAL_YIELD_LOOPS "    /* PTS 1109404 E.Z. */
#define ln_max_spin_loops               "MAX_SPIN_LOOPS    "    /* PTS 1109404 E.Z. */
#define ln_max_yield_loops              "MAX_YIELD_LOOPS   "    /* PTS 1109404 E.Z. */
#define ln_current_loops                "CURRENT_LOOPS     "    /* PTS 1109404 E.Z. */
#define ln_var_container                "VAROBJ_CONTAINER  "    /* PTS 1115641 F.F. */
#define ln_variable_columns             "VARIABLE_COLUMNS  "    /* PTS 1126711 E.Z. */
    /*------------------ ctrl_configuration + dbm_state ------------------------*/
#define ln_default_code                 "DEFAULTCODE       "
#define ln_time_format                  "DATETIMEFORMAT    "
#define ln_logmode                      "LOGMODE           "
#define ln_mirrored_volumes             "MIRROREDVOLUMES   "
#define ln_database_full                "DATABASEFULL      "
    /* PTS 1112568 E.Z. */
#define ln_log_full                     "LOGFULL           "
#define ln_connect_possible             "CONNECTPOSSIBLE   "
#define ln_diagnose_monitor             "DIAGMONITOR       "
#define ln_monitor                      "MONITOR           "
#define ln_knltrace                     "KNLTRACE          "
#define ln_autosave_standby             "AUTOSAVESTANDBY   "
#define ln_autosave_media               "AUTOSAVEMEDIA     "    /* PTS 1000211, T.A. 1999-07-12 */
#define ln_checkpoint_wanted            "CHECKPOINTWANTED  "
#define ln_max_users                    "MAXUSERS          "
#define ln_max_cpu                      "MAXCPU            "
#define ln_no_of_log_volumes            "LOGVOLUMES        "
#define ln_no_of_data_volumes           "DATAVOLUMES       "
#define ln_no_of_bad_indexes            "BADINDEXES        "
#define ln_no_of_bad_volumes            "BADVOLUMES        "
#define ln_converter_cache_size         "CONVERTERCACHESIZE"
#define ln_data_cache_size              "DATACACHESIZE     "
#define ln_data_oms_hitrate             "DATA_OMS_HITRATE  "
#define ln_log_oms_hitrate              "LOG_OMS_HITRATE   "
#define ln_log_queue_size               "LOGI/OQUEUESIZE   "
#define ln_pagesize_in_kb               "PAGESIZE_IN_KB    "
#define ln_active_sessions              "ACTIVE_SESSIONS   "
#define ln_datacache_hitrate            "DATACACHE_HITRATE "
    /*------------------- ctrl_volumes ---------------------------*/
#define ln_locklist_size                "MAXLOCKS          "
#define ln_volume_kind                  "VOLUMEKIND        "
#define ln_volume_no                    "VOLUMENO          "
#define ln_volume_name                  "VOLUMENAME        "
#define ln_volume_size                  "VOLUMESIZE        "
#define ln_volume_state                 "VOLUMESTATE       "
    /*------------------- ctrl_io_statistics -----------------------*/
#define ln_object_name                  "OBJECTNAME        "
#define ln_logical_io_read              "LOGICAL READ      "
#define ln_logical_io_write             "LOGICAL WRITE     "
#define ln_physical_io_read             "PHYSICAL READ     "
#define ln_physical_io_write            "PHYSICAL WRITE    "
    /*------------------- ctrl_locks -------------------------------*/
#define ln_max_entries                  "MAXENTRIES        "
#define ln_avg_entries                  "AVGENTRIES        "
#define ln_collisions                   "COLLISIONS        "
#define ln_escalations                  "ESCALATIONS       "
#define ln_row_locks                    "ROWLOCKS          "
#define ln_table_entries                "TABLELOCKS        "
    /*------------------- ctrl_log_statistics ----------------------*/
#define ln_save_segm_size               "SAVE_SEGM_SIZE    "
#define ln_used_size                    "USED_SIZE         "
#define ln_used_percent                 "USED_SIZE_PERCENT "
#define ln_not_saved_size               "NOT_SAVED_SIZE    "
#define ln_not_saved_percent            "NOT_SAVED_PERCENT "
#define ln_last_data_backup             "LAST_DATA_BACKUP  "
#define ln_segm_completed               "SEGMENTS_COMPLETED"
#define ln_physical_reads               "PHYSICAL_READS    "
#define ln_physical_writes              "PHYSICAL_WRITES   "
#define ln_queue_size                   "QUEUE_SIZE        "
#define ln_queue_allocated              "QUEUE_ALLOCATED   "
#define ln_queue_entries                "QUEUE_ENTRIES     "
#define ln_queue_overflows              "QUEUE_OVERFLOWS   "
#define ln_group_commits                "GROUP_COMMITS     "
#define ln_wait_for_logwriter           "WAIT_FOR_LOGWRITER"
#define ln_max_waits                    "MAX_WAITS         "
#define ln_avg_waits                    "AVG_WAITS         "
#define ln_oms_log_used                 "OMS_LOG_USED_PAGES"
    /*------------------- ctrl_cache_statistics ---------------------*/
#define ln_cache_kind                   "CACHE_KIND        "
#define ln_accesses                     "ACCESSES          "
#define ln_accesses_succ                "ACCESSES_SUCCESS  "
#define ln_accesses_miss                "ACCESSES_UNSUCCESS"
#define ln_hit_rate                     "HIT_RATE_PERCENT  "
    /* PTS 1114549 E.Z. */
#define ln_sysmon_taskindex             "TASKINDEX         "
#define ln_sysmon_uktid                 "UKTID             "
#define ln_sysmon_applpid               "APPLPID           "
#define ln_sysmon_peerpid               "PEERPID           "
#define ln_sysmon_connectstate          "CONNECTSTATE      "
#define ln_sysmon_connecttime           "CONNECTTIME       "
#define ln_sysmon_remoteapplnode        "REMOTEAPPLNODE    "
    /* PTS 1105189 E.Z. */
    /* PTS 1111217 E.Z. names with 'TOT' in it */
    /*------------------------ sysmon -------------------------------*/
#define ln_sysmon_accesses              "ACCESSES          "
#define ln_sysmon_appid                 "APPID             "
#define ln_sysmon_avgcmdexecutetime     "AVGCMDEXECUTETIME "
#define ln_sysmon_totcmdexecutetime     "TOTCMDEXECUTETIME "
#define ln_sysmon_avgcmdwaitreltime     "AVGCMDWAITRELTIME "
#define ln_sysmon_avgcmdwaitabstime     "AVGCMDWAITABSTIME "
#define ln_sysmon_totcmdwaitabstime     "TOTCMDWAITABSTIME "
#define ln_sysmon_totcmdwaitreltime     "TOTCMDWAITRELTIME "
#define ln_sysmon_backuppages           "BACKUPPAGES       "
#define ln_sysmon_backupreads           "BACKUPREADS       "
#define ln_sysmon_backupwrites          "BACKUPWRITES      "
#define ln_sysmon_bkpreadavgabstime     "BKPREADAVGABSTIME "
#define ln_sysmon_bkpreadavgreltime     "BKPREADAVGRELTIME "
#define ln_sysmon_bkpreadcnt            "BKPREADCNT        "
#define ln_sysmon_bkpreadpages          "BKPREADPAGES      "
#define ln_sysmon_bkpreadtotabstime     "BKPREADTOTABSTIME "
#define ln_sysmon_bkpreadtotreltime     "BKPREADTOTRELTIME "
#define ln_sysmon_bkpwriteavgabstime    "BKPWRITEAVGABSTIME"
#define ln_sysmon_bkpwriteavgreltime    "BKPWRITEAVGRELTIME"
#define ln_sysmon_bkpwritecnt           "BKPWRITECNT       "
#define ln_sysmon_bkpwritepages         "BKPWRITEPAGES     "
#define ln_sysmon_bkpwritetotabstime    "BKPWRITETOTABSTIME"
#define ln_sysmon_bkpwritetotreltime    "BKPWRITETOTRELTIME"
#define ln_sysmon_cancel_flag           "CANCEL_FLAG       "
#define ln_sysmon_cmdcnt                "CMDCNT            "
#define ln_sysmon_collision_rate        "COLLISION_RATE    "
#define ln_sysmon_collisions            "COLLISIONS        "
#define ln_sysmon_commandcnt            "COMMANDCNT        "
#define ln_sysmon_dbpid                 "DBPID             "
#define ln_sysmon_desc                  "DESC              "
#define ln_sysmon_deviceid              "DEVICEID          "
#define ln_sysmon_devicename            "DEVICENAME        "
#define ln_sysmon_dispatchcnt           "DISPATCHCNT       "
#define ln_sysmon_extendedtaskstate     "EXTENDEDTASKSTATE "
#define ln_sysmon_idlecount             "IDLECOUNT         "
#define ln_sysmon_iocnt                 "IOCNT             "
#define ln_sysmon_ioreadavgabstime      "IOREADAVGABSTIME  "
#define ln_sysmon_ioreadavgreltime      "IOREADAVGRELTIME  "
#define ln_sysmon_ioreadcnt             "IOREADCNT         "
#define ln_sysmon_ioreadpages           "IOREADPAGES       "
#define ln_sysmon_ioreadtotabstime      "IOREADTOTABSTIME  "
#define ln_sysmon_ioreadtotreltime      "IOREADTOTRELTIME  "
#define ln_sysmon_iowriteavgabstime     "IOWRITEAVGABSTIME "
#define ln_sysmon_iowriteavgreltime     "IOWRITEAVGRELTIME "
#define ln_sysmon_iowritecnt            "IOWRITECNT        "
#define ln_sysmon_iowritepages          "IOWRITEPAGES      "
#define ln_sysmon_iowritetotabstime     "IOWRITETOTABSTIME "
#define ln_sysmon_iowritetotreltime     "IOWRITETOTRELTIME "
#define ln_sysmon_locked                "LOCKED            "
    /* PTS 1115172 E.Z. */
#define ln_sysmon_lockedpageno          "LOCKEDPAGENO      "
    /* PTS 1110956 E.Z. */
#define ln_sysmon_omscomroutinename     "OMSCOMROUTINENAME "
    /* PTS 1111217 E.Z. */
#define ln_sysmon_omscallactive         "OMSCALLACTIVE     "
#define ln_sysmon_omscallbackcount      "OMSCALLBACKCOUNT  "
#define ln_sysmon_omscallbackmethod     "OMSCALLBACKMETHOD "
#define ln_sysmon_ospid                 "OSPID             "
#define ln_sysmon_ownerdbpid            "OWNERDBPID        "
#define ln_sysmon_priocnt               "PRIOCNT           "
#define ln_sysmon_queuelen              "QUEUELEN          "
#define ln_sysmon_queuemax              "QUEUEMAX          "
#define ln_sysmon_reads                 "READS             "
#define ln_sysmon_readpages             "READPAGES         "
#define ln_sysmon_regid                 "REGID             "
#define ln_sysmon_regionaccesscnt       "REGIONACCESSCNT   "
#define ln_sysmon_regioncollcnt         "REGIONCOLLCNT     "
#define ln_sysmon_regionname            "REGIONNAME        "
#define ln_sysmon_regionwaitcnt         "REGIONWAITCNT     "
#define ln_sysmon_reqstdbpid            "REQSTDBPID        "
#define ln_sysmon_sioreadavgabstime     "SIOREADAVGABSTIME "
#define ln_sysmon_sioreadcnt            "SIOREADCNT        "
#define ln_sysmon_sioreadpages          "SIOREADPAGES      "
#define ln_sysmon_sioreadtotabstime     "SIOREADTOTABSTIME "
#define ln_sysmon_siowriteavgabstime    "SIOWRITEAVGABSTIME"
#define ln_sysmon_siowritecnt           "SIOWRITECNT       "
#define ln_sysmon_siowritepages         "SIOWRITEPAGES     "
#define ln_sysmon_siowritetotabstime    "SIOWRITETOTABSTIME"
#define ln_sysmon_special_flag          "SPECIAL_FLAG      "
#define ln_sysmon_statedesc             "STATEDESC         "
#define ln_sysmon_symbolresolvecnt      "SYMBOLRESOLVECNT  "
#define ln_sysmon_taskcluster           "TASKCLUSTER       "
#define ln_sysmon_taskiocnt             "TASKIOCNT         "
#define ln_sysmon_taskname              "TASKNAME          "
#define ln_sysmon_tasks_active          "TASKS_ACTIVE      "
#define ln_sysmon_tasks_total           "TASKS_TOTAL       "
#define ln_sysmon_taskselfsuspcnt       "TASKSELFSUSPCNT   "
#define ln_sysmon_taskswitchcnt         "TASKSWITCHCNT     "
#define ln_sysmon_tasktype              "TASKTYPE          "
#define ln_sysmon_test_and_set          "TEST_AND_SET      "
#define ln_sysmon_threadname            "THREADNAME        "
#define ln_sysmon_threadstate           "THREADSTATE       "
#define ln_sysmon_timeout               "TIMEOUT           "
#define ln_sysmon_usedrunqueuelength    "USEDRUNQUEUELENGTH"
#define ln_sysmon_usertaskreadcnt       "USERTASKREADCNT   "
#define ln_sysmon_usertaskwritecnt      "USERTASKWRITECNT  "
#define ln_sysmon_val                   "VAL               "
#define ln_sysmon_vbegexcltascollcnt    "VBEGEXCLTASCOLLCNT"
#define ln_sysmon_vdesc                 "VDESC             "
#define ln_sysmon_vendexcltascollcnt    "VENDEXCLTASCOLLCNT"
#define ln_sysmon_volumeid              "VOLUMEID          "
#define ln_sysmon_volumename            "VOLUMENAME        "
#define ln_sysmon_vrcvreplavgabstime    "VRCVREPLAVGABSTIME"
#define ln_sysmon_vrcvreplavgreltime    "VRCVREPLAVGRELTIME"
#define ln_sysmon_vrcvreplcnt           "VRCVREPLCNT       "
#define ln_sysmon_vreplrcvavgabstime    "VREPLRCVAVGABSTIME"
#define ln_sysmon_vreplrcvavgreltime    "VREPLRCVAVGRELTIME"
#define ln_sysmon_vreplrcvcnt           "VREPLRCVCNT       "
#define ln_sysmon_vsleepavgabstime      "VSLEEPAVGABSTIME  "
#define ln_sysmon_vsleepavgreltime      "VSLEEPAVGRELTIME  "
#define ln_sysmon_vsleepcnt             "VSLEEPCNT         "
#define ln_sysmon_vsleeptotabstime      "VSLEEPTOTABSTIME  "
#define ln_sysmon_vsleeptotreltime      "VSLEEPTOTRELTIME  "
#define ln_sysmon_vsuspendavgabstime    "VSUSPENDAVGABSTIME"
#define ln_sysmon_vsuspendavgreltime    "VSUSPENDAVGRELTIME"
#define ln_sysmon_vsuspendcnt           "VSUSPENDCNT       "
#define ln_sysmon_vsuspendtotabstime    "VSUSPENDTOTABSTIME"
#define ln_sysmon_vsuspendtotreltime    "VSUSPENDTOTRELTIME"
#define ln_sysmon_vwaitavgabstime       "VWAITAVGABSTIME   "
#define ln_sysmon_vwaitavgreltime       "VWAITAVGRELTIME   "
#define ln_sysmon_vwaitcnt              "VWAITCNT          "
#define ln_sysmon_vwaittotabstime       "VWAITTOTABSTIME   "
#define ln_sysmon_vwaittotreltime       "VWAITTOTRELTIME   "
#define ln_sysmon_waiting4root          "WAITING4ROOT      "
#define ln_sysmon_waiting4task          "WAITING4TASK      "
#define ln_sysmon_waits                 "WAITS             "
#define ln_sysmon_writes                "WRITES            "
#define ln_sysmon_writepages            "WRITEPAGES        "
    /* END PTS 1105189 E.Z. */

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         tak40_role_arr, tgg00_Surrogate, csp_maxint2);

typedef struct                     tak40_role_info
{
    integer             rl_max;
    tak40_role_arr      rl_ids;
} tak40_role_info;
typedef tak40_role_info           *tak40_role_info_ptr;

typedef struct                     tak40_LongColIdentifier
{
    union
    {
    /* true */
        struct tak40_LongColIdentifier_true
        {
            tsp00_Int4          lci_fileId_F;
            tsp00_Int4          lci_rowId_F;
        } C_true;
    /* false */
        struct tak40_LongColIdentifier_false
        {
            tgg00_Surrogate     lci_surrogate_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Int4         &lci_fileId             ()  { return this->variant.C_true.lci_fileId_F; };
    tsp00_Int4         &lci_rowId              ()  { return this->variant.C_true.lci_rowId_F; };
    tgg00_Surrogate    &lci_surrogate          ()  { return this->variant.C_false.lci_surrogate_F; };
    /* const accessor functions */
    const tsp00_Int4   &lci_fileId             () const  { return this->variant.C_true.lci_fileId_F; };
    const tsp00_Int4   &lci_rowId              () const  { return this->variant.C_true.lci_rowId_F; };
    const tgg00_Surrogate &lci_surrogate          () const  { return this->variant.C_false.lci_surrogate_F; };
#endif    /* defined (__cplusplus) */
} tak40_LongColIdentifier;


#endif
