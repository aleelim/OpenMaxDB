
/* some common prolog for every module
 */

#ifndef GSP200_H
#define GSP200_H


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


/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tsp200_vcold_result_Enum
{
    sp200vcr_ok,
    sp200vcr_no_xparam,
    sp200vcr_incomplete_xparam,
    sp200vcr_spoiled_xparam
} tsp200_vcold_result_Enum;
typedef tsp200_vcold_result_Enum tsp200_vcold_result_Param;
typedef ENUM_TYPE_MSP00 (          tsp200_vcold_result, tsp200_vcold_result_Enum, sp200vcr_spoiled_xparam, unsigned char);

typedef struct                     tsp200_xparam_rec
{
    tsp00_DbName        sp2xp_serverdb;
    tsp00_NodeId        sp2xp_servernode;
    tsp00_C64           sp2xp_rundirectory;
    tsp00_C64           sp2xp_opmsg1;
    tsp00_C64           sp2xp_opmsg2;
    tsp00_CryptPw       sp2xp_controlpassword;
    tsp00_KnlIdentifier sp2xp_controluser;
    tsp00_Int4          sp2xp_no_of_backup_devs;
    tsp00_Int4          sp2xp_maxsysdevspaces;
    tsp00_Int4          sp2xp_maxlogdevspaces;
    tsp00_Int4          sp2xp_maxdatadevspaces;
    tsp00_Int4          sp2xp_maxcpu;
    tsp00_Int4          sp2xp_maxdatapages;
    tsp00_Int4          sp2xp_maxdevspaces;
    tsp00_Int4          sp2xp_maxlocks;
    tsp00_Int4          sp2xp_maxserverdb;
    tsp00_Int4          sp2xp_min_server_desc;
    tsp00_Int4          sp2xp_maxservertask;
    tsp00_Int4          sp2xp_maxtrans;
    tsp00_Int4          sp2xp_maxuser;
    tsp00_Int4          sp2xp_maxuserstack;
    tsp00_Int4          sp2xp_ccp_catalog_cache_pages;
    tsp00_Int4          sp2xp_conv_cache_pages;
    tsp00_Int4          sp2xp_data_cache_pages;
    tsp00_Int4          sp2xp_sequence_cache_pages;
    tsp00_Int4          sp2xp_fbm_cache_pages;
    tsp00_Int4          sp2xp_fbm_devsp_compr;
    tsp00_Int4          sp2xp_fbm_devsp_balance;
    tsp00_Int4          sp2xp_fbm_low_io_rate;
    tsp00_Int4          sp2xp_log_queue_pages;
    tsp00_Int4          sp2xp_temp_cache_pages;
    tsp00_Int4          sp2xp_usm_cache_pages;
    tsp00_Int4          sp2xp_distrib_desc_cache;
    tsp00_Int4          sp2xp_join_prefetch_percent;
    tsp00_Int4          sp2xp_filler4;
    tsp00_Int4          sp2xp_max_merge;
    tsp00_Int4          sp2xp_delay_lw;
    tsp00_Int4          sp2xp_distrib_cmd_cache;
    tsp00_Int4          sp2xp_data_regions;
    tsp00_Int4          sp2xp_tree_regions;
    tsp00_Int4          sp2xp_trans_regions;
    tsp00_Int4          sp2xp_tab_regions;
    tsp00_Int4          sp2xp_row_regions;
    tsp00_Int4          sp2xp_oms_regions;
    tsp00_Int4          sp2xp_backup_block_count;
    tsp00_Int4          sp2xp_multi_io_block_count;
    tsp00_Int4          sp2xp_dw_io_block_count;
    tsp00_Int4          sp2xp_default_lru;
    tsp00_Int4          sp2xp_delay_commit;
    tsp00_Int4          sp2xp_log_mode;
    tsp00_Int4          sp2xp_log_segment_size;
    tsp00_Int4          sp2xp_session_timeout;
    tsp00_Int4          sp2xp_request_timeout;
    tsp00_Int4          sp2xp_lock_timeout;
    tsp00_Int4          sp2xp_restart_time;
    tsp00_Int4          sp2xp_net_timeout;
    tsp00_Int4          sp2xp_maxdatawriter;
    tsp00_Int4          sp2xp_dw_sleeptime;
    tsp00_Int4          sp2xp_dw_io_cnt;
    tsp00_Int4          sp2xp_pno_pool_size;
    tsp00_Int4          sp2xp_packet_size;
    tsp00_Int4          sp2xp_mb_data_size;
    tsp00_Int4          sp2xp_mb_qual_size;
    tsp00_Int4          sp2xp_mb_stack_size;
    tsp00_Int4          sp2xp_kb_work_st_size;
    tsp00_Int4          sp2xp_kb_workbuf_size;
    tsp00_Int4          sp2xp_ccs_catalog_cache_size;
    tsp00_C18           sp2xp_default_code;
    tsp00_C18           sp2xp_date_time_format;
    pasbool             sp2xp_unicode;
    pasbool             sp2xp_mirrored_data;
    tsp00_Int4          sp2xp_lock_supply_block;
    tsp00_Int4          sp2xp_deadlock_detection;
    tsp00_Int4          sp2xp_dw_copy_boundary;
    tsp00_Int4          sp2xp_dw_io_area_size;
    tsp00_Int4          sp2xp_dw_io_area_flush;
    tsp00_Int4          sp2xp_dw_lru_tail_flush;
    pasbool             sp2xp_svp_1_conv_flush;
    pasbool             sp2xp_db_for_sap;
    pasbool             sp2xp_optim_cache;
    pasbool             sp2xp_optim_inv_only;
    tsp00_Int4          sp2xp_page_size;
    tsp00_Int4          sp2xp_obj_hash_size;
    tsp00_Int4          sp2xp_obj_log_size;
    tsp00_Int4          sp2xp_obj_hash_regions;
    tsp00_Int4          sp2xp_maxeventtask;
    tsp00_Int4          sp2xp_maxbackuptask;
    tsp00_Int4          sp2xp_maxgarbage_collector;
    tsp00_Int4          sp2xp_readahead_blobs_gt;
    tsp00_Int4          sp2xp_indexfile_list_size;
    tsp00_Int2          sp2xp_join_search_level;
    tsp00_Int2          sp2xp_join_maxtab_level4;
    tsp00_Int2          sp2xp_join_maxtab_level9;
    tsp00_Int2          sp2xp_filler2;
    tsp00_Int4          sp2xp_oms_heap_limit;
    tsp00_C8            sp2xp_instance_type;
    tsp00_Int4          sp2xp_devno_bit_count;
    tsp00_Int4          sp2xp_converter_regions;
    tsp00_Int4          sp2xp_stat_freepool_size;
    tsp00_Int4          sp2xp_dyn_freepool_size;
    tsp00_Int4          sp2xp_cache_size;
    tsp00_Int4          sp2xp_max_ukt;
    pasbool             sp2xp_log_backup_to_pipe;
    pasbool             sp2xp_filler3;
    tsp00_Int2          sp2xp_oms_heap_usage_threshold;
    tsp00_Int4          sp2xp_oms_vers_free_threshold;
    tsp00_Int4          sp2xp_oms_heap_count;
    tsp00_Int4          sp2xp_oms_heap_blocksize;
    tsp00_Int4          sp2xp_oms_stream_timeout;
} tsp200_xparam_rec;

struct tsp200_TemplateDummy {
    tsp200_vcold_result  dummy_tsp200_vcold_result;
};


#endif
