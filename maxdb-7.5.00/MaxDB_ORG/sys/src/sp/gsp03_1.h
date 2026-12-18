
/* some common prolog for every module
 */

#ifndef GSP03_1_H
#define GSP03_1_H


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

#define csp3_ak_msg                         51000
#define csp3_a07_system_error               51080
#define csp3_a10_clean_cache                51101
#define csp3_a10_cmd_rollback               51102
#define csp3_a10_all_release                51103
#define csp3_a10_rm_parsinfos               51104
#define csp3_a10_cache_dump                 51105
#define csp3_a10_cache_dir_full             51106
#define csp3_a10_get_mem                    51107
#define csp3_a10_hit_rate                   51108
#define csp3_a10_cache_supplement           51109
#define csp3_a10_cache_wrong_lru            51110
#define csp3_a10_cache_wrong_less           51111
#define csp3_a10_cache_wrong_greater        51112
#define csp3_a10_cache_verify               51113
#define csp3_a10_cache_error                51114
#define csp3_a24_bad_index                  51240    /* PTS 1126823 */
#define csp3_a260_hresult                   51260
#define csp3_a262_invalid_part_ptr          51262
#define csp3_a35_crash_called               51351
#define csp3_a36_control_exists             51361
#define csp3_a36_ascii_msg_expected         51362
#define csp3_a361_no_direct_migration       51381
#define csp3_a362_migrate_ascii_to_uni      51382    /* PTS 1117498 M.Ki. */
#define csp3_a361_migrate_check_catalog      51283
#define csp3_a40_move                       51401
#define csp3_a40_move_const                 51402
#define csp3_a40_move_i4                    51403
#define csp3_a663_too_few_result_sets       51663
#define csp3_a680_mt_join_impossible        51681
#define csp3_a680_best_join_invalid         51682
#define csp3_a680_too_small_fieldcount      51683
#define csp3_a680_inconsistent_lengths      51684
#define csp3_a682_sysinfo_kind_invalid      51690
#define csp3_a91_no_copyright               51911
#define csp3_a92_invalid_part_kind          51921
#define csp3_a92_incorrect_part_header      51922
    /* PTS 1111537 E.Z. */
#define csp3_a92_incorrect_partbuf_len      51923
#define csp3_a93_unknown_part_kind          51931
#define csp3_a93_result_too_long            51932
#define csp3_a93_invalid_messtype_afile      51933
#define csp3_a93_unknown_messtype           51934
#define csp3_a94_drop_serverdb_failed       51941
#define csp3_a94_restart_failed             51942
#define csp3_a94_shutdown_failed            51943
#define csp3_a94_release_failed             51944

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
