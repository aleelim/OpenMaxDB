
/* some common prolog for every module
 */

#ifndef VSP0011_H
#define VSP0011_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define csp11_INSTANCE_TYPE             "INSTANCE_TYPE                   "
#define csp11_PARAM_KERNELVERSION       "KERNELVERSION                   "
#define csp11_SERVERDB                  "SERVERDB                        "
#define csp11_SYSDEV                    "SYSDEVSPACE                     "
#define csp11_MIRR_SYSDEV               "MIRR_SYSDEVSPACE                "
#define csp11_TARNSACTION_LOG           "TRANSACTION_LOG                 "
#define csp11_TARNSACTION_LOG_SIZE      "TRANS_LOG_SIZE                  "
#define csp11_ARCHIVE_LOG               "ARCHIVE_LOG                     "
#define csp11_MIRR_ARCHIVE_LOG          "MIRR_ARCHIVE_LOG                "
#define csp11_CONTROLID                 "CONTROLUSERID                   "
#define csp11_CONTROLPW                 "CONTROLPASSWORD                 "
#define csp11_MAXBACKUPDEVS             "MAXBACKUPDEVS                   "
#define csp11_ALLOW_LBACK_TO_PIPE       "LOG_BACKUP_TO_PIPE              "
#define csp11_MAXTRANS                  "_MAXTRANS                       "
#define csp11_DATA_CACHE_PAGS           "DATA_CACHE                      "
#define csp11_SEQUENCE_CACHE            "SEQUENCE_CACHE                  "
#define csp11_CATALOG_CACHE             "CAT_CACHE_SUPPLY                "
#define csp11_SERVER_DESC_CACHE         "_SERVER_DESC_CACHE              "
#define csp11_SERVER_CMD_CACHE          "_SERVER_CMD_CACHE               "
#define csp11_USE_THRD_FOR_TSK          "_USE_THRD_FOR_TSK               "    /* PTS 1108525 */
#define csp11_USE_PROC_SCOPE            "_USE_PROC_SCOPE                 "    /* PTS 1109046 */
#define csp11_MAXACTIVE                 "MAXUSERTASKS                    "
#define csp11_MAXSERVERDB               "_MAXSERVERDB                    "
#define csp11_MIN_SERVER_DESC           "_MIN_SERVER_DESC                "
#define csp11_MAXSERVER                 "MAXSERVERTASKS                  "
#define csp11_LOG_IO_QUEUE              "LOG_IO_QUEUE                    "
#define csp11_MAXLOCKS                  "MAXLOCKS                        "
#define csp11_DEADLOCK_DETECTION        "DEADLOCK_DETECTION              "
#define csp11_LOCK_SUPPLY_BLOCK         "_LOCK_SUPPLY_BLOCK              "
#define csp11_FBM_CACHE_PAGES           "_FBM_CACHE                      "
#define csp11_CONV_CACHE_PAGES          "CONVERTER_CACHE                 "
#define csp11_USM_CACHE_PAGES           "_USM_CACHE                      "
#define csp11_BACKUP_BLOCK_CNT          "BACKUP_BLOCK_CNT                "
#define csp11_DEFAULT_LRU               "LRU_FOR_SCAN                    "
#define csp11_CHECK_TABLE_WIDTH         "CHECK_TABLE_WIDTH               "
#define csp11_JOIN_SEARCH_LEVEL         "JOIN_SEARCH_LEVEL               "
#define csp11_JOIN_MAXTAB_LEVEL4        "JOIN_MAXTAB_LEVEL4              "
#define csp11_JOIN_MAXTAB_LEVEL9        "JOIN_MAXTAB_LEVEL9              "
#define csp11_HASHED_RESULTSET          "HASHED_RESULTSET                "
#define csp11_OPTIM_JOIN_FETCH          "OPTIM_JOIN_FETCH                "
#define csp11_OPTIM_MAX_MERGE           "OPTIM_MAX_MERGE                 "
#define csp11_OPTIM_INV_ONLY            "OPTIM_INV_ONLY                  "
#define csp11_OPTIM_FIRST_ROWS          "OPTIM_FIRST_ROWS                "
#define csp11_OPTIM_CACHE               "OPTIM_CACHE                     "
#define csp11_OPTIMIZE_JOIN_OUTER       "OPTIMIZE_JOIN_OUTER             "
#define csp11_OPTIMIZE_JOIN_PARALLEL_SERVERS  "OPTIMIZE_JOIN_PARALLEL_SERVERS  "
#define csp11_OPTIMIZE_FETCH_REVERSE    "OPTIMIZE_FETCH_REVERSE          "
#define csp11_OPTIMIZE_JOIN_OPERATOR_SORT  "OPTIMIZE_JOIN_OPERATOR_SORT     "
#define csp11_DYNDATA                   "_SHAREDDYNDATA                  "
#define csp11_DYNPOOL                   "_SHAREDDYNPOOL                  "
#define csp11_PNOPOOLSIZE               "_PNO_SUPPLY_SIZE                "
#define csp11_RUNDIR                    "RUNDIRECTORY                    "
#define csp11_MAXDEVSPACES              "MAXVOLUMES                      "
#define csp11_TASKCLUSTER_N             "_TASKCLUSTER_                   "
#define csp11_TASKCLUSTER_N_LN                 13
#define csp11_MAXSYSDEVSPACES           "_MAXSYSDEVSPACES                "
#define csp11_SYS_N                     "SYSDEV_                         "
#define csp11_SYS_N_LN                          7
#define csp11_SYS_N_SIZE                "SYS_SIZE_                       "
#define csp11_SYS_N_SIZE_LN                     8
#define csp11_M_SYS_N                   "M_SYSDEV_                       "
#define csp11_M_SYS_N_LN                        9
#define csp11_MAXARCHIVELOGS            "MAXLOGVOLUMES                   "
#define csp11_ARCHIVE_LOG_N             "LOG_VOLUME_NAME_                "
#define csp11_ARCHIVE_LOG_N_LN                 16
#define csp11_ARCHIVE_LOG_N_SIZE        "LOG_VOLUME_SIZE_                "
#define csp11_ARCHIVE_LOG_N_SIZE_LN            16
#define csp11_M_ARCHIVE_LOG_N           "M_LOG_VOLUME_NAME_              "
#define csp11_M_ARCHIVE_LOG_N_LN               18
#define csp11_LOG_MODE                  "LOG_MODE                        "
#define csp11_LOG_SEGMENT_SIZE          "LOG_SEGMENT_SIZE                "
#define csp11_DEFAULT_CODE              "DEFAULT_CODE                    "
#define csp11_DATE_TIME_FORMAT          "DATE_TIME_FORMAT                "
#define csp11_SESSION_TIMEOUT           "SESSION_TIMEOUT                 "
#define csp11_LOCK_TIMEOUT              "LOCK_TIMEOUT                    "
#define csp11_REQUEST_TIMEOUT           "REQUEST_TIMEOUT                 "
#define csp11_NET_TIMEOUT               "_NET_MINTIMEOUT                 "
#define csp11_RESTART_TIME              "_RESTART_TIME                   "
#define csp11_MAXDATADEVSPACES          "MAXDATAVOLUMES                  "
#define csp11_DATADEV_N                 "DATA_VOLUME_NAME_               "
#define csp11_DATADEV_N_LN                     17
#define csp11_DATADEV_N_SIZE            "DATA_VOLUME_SIZE_               "
#define csp11_DATADEV_N_SIZE_LN                17
#define csp11_MIRR_DATA                 "_MIRRORED_DATA                  "
#define csp11_M_DATADEV_N               "M_DATA_VOLUME_NAME_             "
#define csp11_M_DATADEV_N_LN                   19
#define csp11_USE_ASYNC_IO              "_USE_ASYNC_IO                   "
#define csp11_MAXIOTHREADS              "_IOPROCS_PER_DEV                "
#define csp11_IOTHREADS_FOR_PRIO        "_IOPROCS_FOR_PRIO               "
#define csp11_DEV_QUEUE                 "_IOPROCS_SWITCH                 "
#define csp11_USE_IOTHREAD_ONLY         "_USE_IOPROCS_ONLY               "
#define csp11_MAXDATAPAGES              "MAXDATAPAGES                    "
#define csp11_MAXCPU                    "MAXCPU                          "
#define csp11_PRIO_BASE_U2U             "_PRIO_BASE_U2U                  "
#define csp11_PRIO_BASE_IOC             "_PRIO_BASE_IOC                  "
#define csp11_PRIO_BASE_RAV             "_PRIO_BASE_RAV                  "
#define csp11_PRIO_BASE_COM             "_PRIO_BASE_COM                  "
#define csp11_PRIO_BASE_REX             "_PRIO_BASE_REX                  "
#define csp11_PRIO_FACTOR               "_PRIO_FACTOR                    "
#define csp11_DELAY_LW                  "_DELAY_LOGWRITER                "
#define csp11_DELAY_COMMIT              "_DELAY_COMMIT                   "
#define csp11_SUBTREE                   "SUBTREE                         "
#define csp11_MAXRGN_REQUEST            "MAXRGN_REQUEST                  "
#define csp11_MP_RGN_LOOP               "MP_RGN_LOOP                     "
#define csp11_MP_RGN_QUEUE              "_MP_RGN_QUEUE                   "
#define csp11_MP_RGN_BUSY_WAIT          "_MP_RGN_BUSY_WAIT               "
#define csp11_MP_RGN_PRIO               "_MP_RGN_PRIO                    "
#define csp11_MP_RGN_DIRTY_READ         "_MP_RGN_DIRTY_READ              "
#define csp11_MP_DISP_PRIO              "_MP_DISP_PRIO                   "
#define csp11_MP_DISP_LOOPS             "_MP_DISP_LOOPS                  "
#define csp11_DATACACHE_REGIONS         "_DATA_CACHE_RGNS                "
#define csp11_TRANS_REGIONS             "_TRANS_RGNS                     "
#define csp11_TAB_REGIONS               "_TAB_RGNS                       "
#define csp11_ROW_REGIONS               "_ROW_RGNS                       "
#define csp11_OMS_REGIONS               "_OMS_RGNS                       "
#define csp11_MAXUSERSTACK              "_MAXTASK_STACK                  "
#define csp11_MAXDATAWRITER             "MAXPAGER                        "
#define csp11_COPY_IO_BLOCK_CNT         "_COPY_IO_BLOCK_CNT              "
#define csp11_MULT_IO_BLOCK_CNT         "_MULT_IO_BLOCK_CNT              "
#define csp11_REALTIME_PRIO             "REALTIME_PRIO                   "
#define csp11_UNICODE_CATALOG           "_UNICODE                        "
#define csp11_PACKET_SIZE               "_PACKET_SIZE                    "
#define csp11_MIN_REPLY_SIZE            "_MINREPLY_SIZE                  "
#define csp11_MB_DATA_SIZE              "_MBLOCK_DATA_SIZE               "
#define csp11_MB_QUAL_SIZE              "_MBLOCK_QUAL_SIZE               "
#define csp11_MB_STACK_SIZE             "_MBLOCK_STACK_SIZE              "
#define csp11_MB_STRAT_SIZE             "_MBLOCK_STRAT_SIZE              "
#define csp11_KB_WORK_ST_SIZE           "_WORKSTACK_SIZE                 "
#define csp11_KB_WORKBUF_SIZE           "_WORKDATA_SIZE                  "
#define csp11_CATALOG_CACHE_SIZE        "_CAT_CACHE_MINSIZE              "
#define csp11_GATEWAYTYPE               "GATEWAYTYPE                     "
#define csp11_DW_COPY_BOUNDARY          "_DW_COPY_BOUNDARY               "
#define csp11_DW_IO_AREA_SIZE           "_DW_IO_AREA_SIZE                "
#define csp11_DW_IO_AREA_FLUSH          "_DW_IO_AREA_FLUSH               "
#define csp11_DW_LRU_TAIL_FLUSH         "_DW_LRU_TAIL_FLUSH              "
#define csp11_FBM_DEVSP_BALANCE         "FBM_VOLUME_BALANCE              "
#define csp11_FBM_DEVSP_COMPR           "FBM_VOLUME_COMPRESSION          "
#define csp11_FBM_LOW_IO_RATE           "_FBM_LOW_IO_RATE                "
#define csp11_BACKUP_HISTFILE           "_BACKUP_HISTFILE                "
#define csp11_BACKUP_MED_DEF            "_BACKUP_MED_DEF                 "
#define csp11_KERNELDUMPFILE            "_KERNELDUMPFILE                 "
#define csp11_KERNELTRACEFILE           "_KERNELTRACEFILE                "
#define csp11_KERNELTRACESIZE           "KERNELTRACESIZE                 "
#define csp11_DIAGFILE                  "_KERNELDIAGFILE                 "
#define csp11_DIAG_SIZE                 "KERNELDIAGSIZE                  "
#define csp11_UTILITY_PROTFILE          "_UTILITY_PROTFILE               "
#define csp11_UTILITY_PROTSIZE          "UTILITY_PROTSIZE                "
#define csp11_SVP_1_CONV_FLUSH          "_SVP_1_CONV_FLUSH               "
#define csp11_RTEDUMPFILE               "_RTEDUMPFILE                    "
#define csp11_FORMAT_DEVSPACE           "FORMAT_DEVSPACE                 "
#define csp11_EVENTFILE                 "_EVENTFILE                      "
#define csp11_EVENT_SIZE                "_EVENTSIZE                      "
#define csp11_MAXEVENTTASKS             "_MAXEVENTTASKS                  "
#define csp11_EVENTPRIO                 "_EVENTPRIO                      "
#define csp11_MAXEVENTS                 "_MAXEVENTS                      "
    /*        csp11_XPARAM_CHANGED            =XP_PARAM_CHANGED;*/
    /*        csp11_PARAM_VERSION_TIME        =XP_PARAM_VERSION_TIME;*/
#define csp11_PAGE_SIZE                 "_PAGE_SIZE                      "
#define csp11_OMS_HEAP_LIMIT            "OMS_HEAP_LIMIT                  "
    /* PTS 1110149 */
#define csp11_OMS_HEAP_THRESHOLD        "OMS_HEAP_THRESHOLD              "
#define csp11_OMS_VERS_THRESHOLD        "OMS_VERS_THRESHOLD              "
    /* END PTS 1110149 */
#define csp11_OMS_HEAP_COUNT            "OMS_HEAP_COUNT                  "
#define csp11_OMS_HEAP_BLOCKSIZE        "OMS_HEAP_BLOCKSIZE              "
    /* PTS 1115635 */
#define csp11_OMS_STREAM_TIMEOUT        "OMS_STREAM_TIMEOUT              "
#define csp11_MAXGARBAGE_COLLECTOR      "_MAXGARBAGE_COLL                "
#define csp11_MAX_BACKUP_TASKS          "_MAX_BACKUP_TASKS               "
#define csp11_READAHEAD_BLOBS           "_READAHEAD_BLOBS                "
#define csp11_SERVERDB_FOR_SAP          "_SERVERDB_FOR_SAP               "
#define csp11_EVENT_ALIVE_CYCLE         "_EVENT_ALIVE_CYCLE              "
#define csp11_INDEXFILE_LIST_SIZE       "_IDXFILE_LIST_SIZE              "
#define csp11_AK_DUMP_ALLOWED           "_AK_DUMP_ALLOWED                "
#define csp11_MAX_MESSAGE_FILES         "_MAX_MESSAGE_FILES              "
#define csp11_TASK_STACK_AREA           "_TASK_STACK_AREA                "
    /* PTS 1120718 */
#define csp11_JOIN_TABLEBUFFER          "JOIN_TABLEBUFFER                "
#define csp11_JOIN_OPERATOR_IMPLEMENTATION  "JOIN_OPERATOR_IMPLEMENTATION    "
#define csp11_OPTIMIZE_OPERATOR_JOIN_COSTFUNC  "OPTIMIZE_OPERATOR_JOIN_COSTFUNC "
    /* New Converter ... */
#define csp11_DEVNO_BIT_COUNT           "VOLUMENO_BIT_COUNT              "
#define csp11_CONVERTER_REGIONS         "CONVERTER_REGIONS               "
#define csp11_STAT_FREEPOOL_SIZE        "STAT_FREEPOOL_SIZE              "
#define csp11_DYN_FREEPOOL_SIZE         "DYN_FREEPOOL_SIZE               "
#define csp11_CACHE_SIZE                "CACHE_SIZE                      "
#define csp11_CRASH_HISTORY_NUM         "DIAG_HISTORY_NUM                "
#define csp11_CRASH_HISTORY_PATH        "DIAG_HISTORY_PATH               "
#define csp11_CRASH_SEM                 "_DIAG_SEM                       "
    /***************************************************************/
    /*#if defined(_WIN32)*/
    /***************************************************************/
#define csp11_DYNAMIC_SERVER            "DYNAMIC_SERVER                   "
#define csp11_ALLOW_COMPR_DEVSP         "ALLOW_COMPR_DEVSP                "
#define csp11_RESTART_SHUTDOWN          "RESTART_SHUTDOWN                 "
#define csp11_DCOM_DEBUG                "DCOM_DEBUG                       "
#define csp11_USE_MEM_ENHANCEMENT       "USE_MEM_ENHANCE                  "
#define csp11_MEM_ENHANCEMENT_LIM       "MEM_ENHANCE_LIMIT                "
#define csp11_USE_FIBERS                "USE_FIBERS                       "
    /***************************************************************/
    /*#else*/
    /***************************************************************/
#define csp11_SHMCHUNK                  "_SHMCHUNK                       "
#define csp11_SHMKERNEL                 "_SHMKERNEL                      "
#define csp11_DYNAMIC_TASK_STACK        "_DYN_TASK_STACK                 "
#define csp11_OPMSG1                    "OPMSG1                          "
#define csp11_OPMSG2                    "OPMSG2                          "
    /***************************************************************/
    /*#endif*/
    /* PTS 1108976 Trace Size for each task type in pages */
#define csp11_TRACE_PAGES_TI            "TRACE_PAGES_TI                  "
#define csp11_TRACE_PAGES_GC            "TRACE_PAGES_GC                  "
#define csp11_TRACE_PAGES_AL            "TRACE_PAGES_LW                  "
#define csp11_TRACE_PAGES_DW            "TRACE_PAGES_PG                  "
#define csp11_TRACE_PAGES_US            "TRACE_PAGES_US                  "
#define csp11_TRACE_PAGES_UT            "TRACE_PAGES_UT                  "
#define csp11_TRACE_PAGES_SV            "TRACE_PAGES_SV                  "
#define csp11_TRACE_PAGES_EV            "TRACE_PAGES_EV                  "
#define csp11_TRACE_PAGES_TW            "TRACE_PAGES_TW                  "
#define csp11_TRACE_PAGES_CS            "TRACE_PAGES_CS                  "
#define csp11_TRACE_PAGES_BUP           "TRACE_PAGES_BUP                 "
#define csp11_SHOW_MAX_STACK_USE        "SHOW_MAX_STACK_USE              "
#define csp11_MMAP_MEM_POOL             "MMAP_MEM_POOL                   "
#define csp11_SHM_MEM_POOL              "SHM_MEM_POOL                    "
#define csp11_VALLOC_MEM_POOL           "VALLOC_MEM_POOL                 "
#define csp11_HEAP_MEM_POOL             "HEAP_MEM_POOL                   "
#define csp11_MEMORY_SLOT_SIZE          "MEMORY_SLOT_SIZE                "
#define csp11_PROTECT_MEMORY            "PROTECT_MEMORY                  "
#define csp11_MEM_SIZE_HEAP             "MEM_SIZE_HEAP                   "
#define csp11_MEM_SIZE_MMAP             "MEM_SIZE_MMAP                   "
#define csp11_MEM_SIZE_SHARED           "MEM_SIZE_SHARED                 "
#define csp11_MEM_SIZE_VIRTUAL          "MEM_SIZE_VIRTUAL                "
#define csp11_COMMENT                   "_COMMENT                        "
#define csp11_SUPPRESS_CORE             "SUPPRESS_CORE                   "
#define csp11_FORMATTING_MODE           "FORMATTING_MODE                 "
#define csp11_AUTO_RECREATE_BAD_INDEXES  "AUTO_RECREATE_BAD_INDEXES       "
#define csp11_UPDATESTAT_SAMPLE_ALGO    "UPDATESTAT_SAMPLE_ALGO          "

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef tsp00_XpKeyType            tsp11_ConfParamName;
typedef OLDPASCALSTRING_TYPE_MSP00 (  tsp11_ConfParamValue, 256);
typedef CSTRING_TYPE_MSP00      (  tsp11_ConfParamValuec, 256);

typedef enum tsp11_ConfParamReturnValue_Enum
{
    ok_sp11,
    key_not_found_sp11,
    eof_sp11,
    not_ok_sp11
} tsp11_ConfParamReturnValue_Enum;
typedef tsp11_ConfParamReturnValue_Enum tsp11_ConfParamReturnValue_Param;
typedef ENUM_TYPE_MSP00 (          tsp11_ConfParamReturnValue, tsp11_ConfParamReturnValue_Enum, not_ok_sp11, unsigned char);

struct tsp0011_TemplateDummy {
    tsp11_ConfParamReturnValue dummy_tsp11_ConfParamReturnValue;
};


#endif
