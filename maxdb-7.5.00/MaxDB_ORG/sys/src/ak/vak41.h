
/* some common prolog for every module
 */

#ifndef VAK41_H
#define VAK41_H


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

#ifndef GAK40_H
#include "gak40.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define showkeylen                              4
#define c_allocatorstatistic            "ALLOCATORSTATISTIC"
#define c_bad_indexes                   "BAD_INDEXES       "
#define c_columns                       "COLUMNS           "
#define c_config                        "CONFIGURATION     "
#define c_connected_users               "CONNECTED_USERS   "
#define c_connect_params                "CONNECTPARAMETERS "
#define c_consistent_views              "CONSISTENTVIEWS   "    /* PTS 1106007 */
#define c_constraints                   "CONSTRAINTS       "
#define c_cons_columns                  "CONSTCOLUMNS      "
#define c_containers                    "CONTAINERS        "
#define c_container_roots               "CONTAINER_ROOTS   "    /* PTS 1115641 FF */
#define c_container_chains              "CONTAINER_CHAINS  "    /* PTS 1115641 FF */
#define c_container_keys                "CONTAINER_KEYS    "    /* PTS 1115641 FF */
    /*      c_ctrl_cache_stats   = 'CTRL_CACHE_STATS  '; */
    /* PTS 1120445 D.T. */
#define c_ctrl_configuration            "CTRL_CONFIGURATION"
#define c_ctrl_volumes                  "CTRL_VOLUMES      "
#define c_ctrl_io_statistics            "CTRL_IO_STATISTICS"
#define c_ctrl_locks                    "CTRL_LOCKS        "
#define c_ctrl_log_statistics           "CTRL_LOG_STATS    "
#define c_dbfunc_params                 "DBFUNCPARAMS      "
#define c_dbfunctions                   "DBFUNCTIONS       "
    /* PTS 1115043 E.Z. */
#define c_dbm_state                     "DBM_STATE         "
#define c_dbprocedures                  "DBPROCEDURES      "
#define c_dbprocparams                  "DBPROCPARAMETERS  "
#define c_db_columns                    "DB_COLUMNS        "
#define c_db_cons_columns               "DB_CONSTCOLS      "
#define c_db_constraints                "DB_CONSTRAINTS    "
#define c_db_fk_keys                    "DB_FOREIGN_KEYS   "
#define c_db_indexes                    "DB_INDEXES        "
#define c_db_new_privileges             "DB_NEW_PRIVILEGES "
#define c_db_objects                    "DB_OBJECTS        "
#define c_db_privileges                 "DB_PRIVILEGES     "
#define c_db_procedures                 "DB_PROCEDURES     "
#define c_db_ref_columns                "DB_REF_COLUMNS    "
#define c_db_roles                      "DB_ROLES          "
#define c_db_sequences                  "DB_SEQUENCES      "
#define c_db_synonyms                   "DB_SYNONYMS       "
#define c_db_tables                     "DB_TABLES         "
#define c_db_triggers                   "DB_TRIGGERS       "
#define c_db_users                      "DB_USERS          "
#define c_db_views                      "DB_VIEWS          "
#define c_db_view_uses_table            "DB_VIEW_USES_TABLE"
#define c_volume_statistic              "VOLUMESTATISTICS  "
#define c_domains                       "DOMAINS           "
#define c_domain_constraints            "DOMAIN_CONSTRAINTS"
#define c_files_old                     "FILES             "
#define c_foreign_keys                  "FOREIGN_KEYS      "
#define c_granted_privileges            "GRANTED_PRIVILEGES"
#define c_heap_content                  "HEAP_CONTENT      "
#define c_history_info                  "HISTORY_INFO      "
#define c_indexes                       "INDEXES           "
#define c_indexpages                    "INDEXPAGES        "
#define c_indexstatistics               "INDEXSTATISTICS   "
    /* PTS 1115043 E.Z. */
#define c_info_gc_stats                 "INFO_GC_STATS     "
    /* PTS 1107717 E.Z. */
#define c_internal_state                "INTERNAL_STATE    "
#define c_locks_old                     "LOCKS             "
#define c_lockstatistics_old            "LOCKSTATISTICS    "
#define c_mapcharsets                   "MAPCHARSETS       "
#define c_methods                       "METHODS           "
#define c_monitor                       "MONITOR           "
#define c_new_privileges                "NEW_PRIVILEGES    "
#define c_objects                       "OBJECTS           "
#define c_odbc_columns                  "ODBC_COLUMNS      "
#define c_odbc_indexes                  "ODBC_INDEXES      "
#define c_odbc_index_stats              "ODBC_INDEXSTATS   "
#define c_odbc_table_stats              "ODBC_TABLESTATS   "
#define c_oms_lock_obj_info             "OMS_LOCKOBJ_INFO  "    /* PTS 1110315 */
#define c_oms_memory                    "OMS_MEMORY        "
#define c_oms_monitor                   "OMS_MONITOR       "
#define c_oms_versions                  "OMS_VERSIONS      "
#define c_optimizer_stats               "OPTIMIZER_STATS   "
#define c_pages_const                   "PAGES             "
#define c_parameters                    "PARAMETERS        "
#define c_parsinfos                     "PARSINFOS         "
#define c_privileges                    "PRIVILEGES        "
#define c_ref_columns                   "REFERENCED_COLUMNS"
#define c_roles                         "ROLES             "
#define c_roots                         "ROOTS             "
#define c_running_cmds                  "RUNNING_COMMANDS  "
#define c_schemas_old                   "SCHEMAS           "
#define c_sequences                     "SEQUENCES         "
#define c_serverdbs                     "SERVERDBS         "
#define c_serverdb_stat                 "SERVERDB_STATS    "
#define c_serverdb_state                "SERVER_DB_STATE   "
#define c_session_roles                 "SESSION_ROLES     "
#define c_showview                      "SHOWVIEW          "
    /* PTS 1109404 E.Z. */
#define c_spinlocks                     "SPINLOCKS         "
#define c_synonyms                      "SYNONYMS          "
    /* PTS 1114549 E.Z. */
#define c_sysmon_connection             "SYSMON_CONNECTION "
    /* PTS 1105189 E.Z. */
#define c_sysmon_region                 "SYSMON_REGION     "
#define c_sysmon_storage                "SYSMON_STORAGE    "
#define c_sysmon_ioaccess               "SYSMON_IOACCESS   "
#define c_sysmon_backupioaccess         "SYSMON_BACKUPIOACC"
#define c_sysmon_special_thread         "SYSMON_SPECTHREAD "
#define c_sysmon_ukthread               "SYSMON_UKTHREAD   "
#define c_sysmon_iothread               "SYSMON_IOTHREAD   "
#define c_sysmon_task                   "SYSMON_TASK       "
#define c_sysmon_active_task            "SYSMON_ACTIVE_TASK"
#define c_sysmon_runnable               "SYSMON_RUNNABLE   "
#define c_sysmon_us                     "SYSMON_US         "
#define c_sysmon_us_active              "SYSMON_US_ACTIVE  "
#define c_sysmon_us_runnable            "SYSMON_US_RUNNABLE"
#define c_sysmon_sv                     "SYSMON_SV         "
#define c_sysmon_sv_active              "SYSMON_SV_ACTIVE  "
#define c_sysmon_sv_runnable            "SYSMON_SV_RUNNABLE"
#define c_sysmon_dw                     "SYSMON_DW         "
#define c_sysmon_dw_active              "SYSMON_DW_ACTIVE  "
#define c_sysmon_dw_runnable            "SYSMON_DW_RUNNABLE"
#define c_sysmon_totalcount             "SYSMON_TOTALCOUNT "
#define c_sysmon_task_detail            "SYSMON_TASK_DETAIL"
    /* END PTS 1105189 E.Z. */
    /* PTS 1109995 E.Z. */
#define c_tables                        "TABLES            "
#define c_table_stat                    "TABLESTATISTICS   "
#define c_transactions_old              "TRANSACTIONS      "
#define c_trigger_params                "TRIGGERPARAMETERS "
#define c_triggers                      "TRIGGERS          "
#define c_users                         "USERS             "
#define c_user_statistics               "USERSTATISTICS    "
#define c_version_old                   "VERSION           "
#define c_views                         "VIEWS             "
#define c_view_uses_table               "VIEW_USES_TABLE   "
#define c_xparameters                   "XPARAMETERS       "
    /* BEGIN: PTS 1115043 U.J. */
#define c_activeconfiguration           "ACTIVECONFIGURATION             "
#define c_backupinformation             "BACKUPINFORMATION               "
#define c_backupthreads                 "BACKUPTHREADS                   "
#define c_cachestatistics               "CACHESTATISTICS                 "
#define c_cachestatisticsreset          "CACHESTATISTICSRESET            "
#define c_classcontainers               "CLASSCONTAINERS                 "
#define c_classcontainerstatistics      "CLASSCONTAINERSTATISTICS        "
#define c_classcontainerstatisticsreset  "CLASSCONTAINERSTATISTICSRESET   "
#define c_commandcachestatistics        "COMMANDCACHESTATISTICS          "
#define c_commandcachestatisticsreset   "COMMANDCACHESTATISTICSRESET     "
#define c_commandstatistics             "COMMANDSTATISTICS               "
#define c_commandstatisticsreset        "COMMANDSTATISTICSRESET          "
#define c_datacache                     "DATACACHE                       "
#define c_datastatistics                "DATASTATISTICS                  "
#define c_datastatisticsreset           "DATASTATISTICSRESET             "
#define c_datavolumes                   "DATAVOLUMES                     "
#define c_events                        "EVENTS                          "
#define c_files                         "FILES_NEW                       "
#define c_historycleanupstatistics      "HISTORYCLEANUPSTATISTICS        "
#define c_historycleanupstatisticsreset  "HISTORYCLEANUPSTATISTICSRESET   "
#define c_hotstandbycomponent           "HOTSTANDBYCOMPONENT             "
#define c_hotstandbygroup               "HOTSTANDBYGROUP                 "
#define c_indexsizedetails              "INDEXSIZEDETAILS                "
#define c_instance                      "INSTANCE                        "
#define c_iothreadstatistics            "IOTHREADSTATISTICS              "
#define c_iothreadstatisticsreset       "IOTHREADSTATISTICSRESET         "
#define c_kernelmessages                "KERNELMESSAGES                  "
#define c_locks                         "LOCKS_NEW                       "
#define c_lockstatistics                "LOCKSTATISTICS_NEW              "
#define c_lockstatisticsreset           "LOCKSTATISTICSRESET             "
#define c_logstatistics                 "LOGSTATISTICS                   "
#define c_logstatisticsreset            "LOGSTATISTICSRESET              "
#define c_logvolumes                    "LOGVOLUMES                      "
#define c_machineconfiguration          "MACHINECONFIGURATION            "
#define c_machineutilization            "MACHINEUTILIZATION              "
#define c_memoryallocatorstatistics     "MEMORYALLOCATORSTATISTICS       "
#define c_memoryallocatorstatisticsreset  "MEMORYALLOCATORSTATISTICSRESET  "
#define c_memoryholders                 "MEMORYHOLDERS                   "
#define c_miscellaneous                 "MISCELLANEOUS                   "
#define c_objectlocks                   "OBJECTLOCKS                     "
#define c_omslocks                      "OMSLOCKS                        "
#define c_omsprocedurestatistics        "OMSPROCEDURESTATISTICS          "
#define c_omsprocedurestatisticsreset   "OMSPROCEDURESTATISTICSRESET     "
#define c_omsversions                   "OMSVERSIONS                     "
#define c_optimizerinformation          "OPTIMIZERINFORMATION            "
#define c_pagelocks                     "PAGELOCKS                       "
#define c_readerwriterlockstatistics    "READERWRITERLOCKSTATISTICS      "
#define c_readerwriterlockstatisticsreset  "READERWRITERLOCKSTATISTICSRESET "
#define c_regionlocks                   "REGIONLOCKS                     "
#define c_regionstatistics              "REGIONSTATISTICS                "
#define c_regionstatisticsreset         "REGIONSTATISTICSRESET           "
#define c_restartinformation            "RESTARTINFORMATION              "
#define c_schemas                       "SCHEMAS_NEW                     "
#define c_sessions                      "SESSIONS                        "
#define c_snapshots                     "SNAPSHOTS                       "
#define c_spinlockpoolstatistics        "SPINLOCKPOOLSTATISTICS          "
#define c_spinlockpoolstatisticsreset   "SPINLOCKPOOLSTATISTICSRESET     "
#define c_spinlockstatistics            "SPINLOCKSTATISTICS              "
#define c_spinlockstatisticsreset       "SPINLOCKSTATISTICSRESET         "
#define c_tablesizedetails              "TABLESIZEDETAILS                "
#define c_taskgroupstatistics           "TASKGROUPSTATISTICS             "
#define c_taskgroupstatisticsreset      "TASKGROUPSTATISTICSRESET        "
#define c_taskstatistics                "TASKSTATISTICS                  "
#define c_taskstatisticsreset           "TASKSTATISTICSRESET             "
#define c_transactions                  "TRANSACTIONS_NEW                "
#define c_version                       "VERSION_NEW                     "
    /* END: PTS 1115043 U.J. */

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
