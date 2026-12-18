
/* some common prolog for every module
 */

#ifndef VAK42_H
#define VAK42_H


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

#ifndef GGG01_H
#include "ggg01.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GKB00_H
#include "gkb00.h"
#endif

#ifndef GKB05_H
#include "gkb05.h"
#endif

#ifndef GAK40_H
#include "gak40.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_get_all                      true
    /* h.b. 16.08.1999 always run monitor  */
#define c_monitor_on                   true
    /* */
#define c_100_pct                             100
#define c_undefined                    (- 1)
    /* */
#define c_is_date                      true
#define c_is_null                      true
#define c_null                         true
#define c_to_undef                     true
#define c_reset_statistics             true
#define c_not_in_use                    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
#define n_yes                           "yes         "
#define n_no                            "no          "
#define n_on                            "on          "
#define n_off                           "off         "
#define n_counting                      "counting    "
#define n_ak                            "AK          "
#define n_ascii                         "ASCII       "
#define n_backup                        "BACKUP      "    /* PTS 1103957 JA 1999-09-15 */
#define n_bytestr                       "BYTESTR     "
#define n_datacache                     "DATACACHE   "    /* PTS 1103957 JA 1999-09-15 */
#define n_default                       "DEFAULT     "
#define n_delete                        "DELETE      "
#define n_disabled                      "disabled    "
#define n_eur                           "EUR         "
#define n_index                         "INDEX       "
#define n_insert                        "INSERT      "
#define n_internal                      "INTERNAL    "
#define n_iso                           "ISO         "
#define n_jis                           "JIS         "
#define n_kb_regions                    "KB REGIONS  "    /* PTS 1103957 JA 1999-09-15 */
#define n_lock                          "LOCK        "
#define n_lock_supply                   "LOCK SUPPLY "    /* PTS 1103957 JA 1999-09-15 */
#define n_long                          "LONG        "
#define n_obj_bd                        "OBJECT      "
#define n_obj_free                      "OBJECT FREE "
#define n_obj_new                       "OBJECT ADD  "
#define n_obj_get                       "OBJECT GET  "
#define n_obj_upd                       "OBJECT ALTER"
#define n_optimize                      "OPTIMIZE    "
#define n_order                         "ORDER       "
#define n_order_stndrd                  "ORDER STNDRD"
#define n_pages                         "PAGES       "
#define n_perm                          "perm        "
#define n_select                        "SELECT      "
#define n_table                         "TABLE       "
#define n_temp                          "temp        "
#define n_temp_concurr                  "temp concurr"
#define n_time                          "TIME        "
#define n_translist                     "TRANSLIST   "    /* PTS 1103957 JA 1999-09-15 */
#define n_tree                          "TREE        "    /* PTS 1103957 JA 1999-09-15 */
#define n_tree_locks                    "TREE LOCKS  "    /* PTS 1103957 JA 1999-09-15 */
#define n_unicode                       "UNICODE     "
#define n_unknown                       "unknown     "
#define n_update                        "UPDATE      "
#define n_usa                           "USA         "
    /* */
#define ln_serverdb                     "SERVERDB          "
#define ln_log                          "LOG               "
    /* */
#define u_dba                           "DBA     "
#define u_resource                      "RESOURCE"
#define u_standard                      "STANDARD"
    /* */
    /* statistic text */
    /* */
#define n_bad_volume                    "Bad volume                    "
#define n_reintegration                 "Volume in reintegration       "
#define n_cf_dev_name                   "Data volume       name        "
#define n_cf_dev_size                   "Data volume       size        "
#define n_cf_logdev_name                "LOG name                      "
#define n_cf_logdev_size                "LOG size                      "
#define n_cf01_defaultcode              "Default code                  "
#define n_cf02_date_time                "Date/time format              "
#define n_cf04_sesstimeout              "SESSION TIMEOUT               "
#define n_cf06_req_timeout              "REQUEST TIMEOUT               "
#define n_cf08_no_of_logs               "No of logs                    "
#define n_cf09_no_of_devs               "No of data volumes            "
#define n_cf10_mirror_dev               "Mirrored volumes              "
#define n_cf11_converter_sz             "Converter size                "
#define n_cf12_datacache_sz             "Datacache size                "
#define n_cf13_awe_mapped               "AWE mapped size               "
#define n_cf14_awe_unmapped             "AWE unmapped size             "
#define n_inv01_cnt_seckey              "Secondary keys (index lists)  "
#define n_inv02_avg_seclen              "Avg secondary key length      "
#define n_inv03_min_seclen              "Min secondary key length      "
#define n_inv04_max_seclen              "Max secondary key length      "
#define n_inv05_cnt_prim                "Primary keys                  "
#define n_inv06_avg_listl               "Avg primary keys per list     "
#define n_inv07_min_listl               "Min primary keys per list     "
#define n_inv08_max_listl               "Max primary keys per list     "
#define n_logmode                       "Log mode                      "
#define n_segmsize                      "Log segment size              "
#define n_select_notsel                 "Values with selectivity >  25%"
#define n_select01                      "Values with selectivity <=  1%"
#define n_select05                      "Values with selectivity <=  5%"
#define n_select10                      "Values with selectivity <= 10%"
#define n_select25                      "Values with selectivity <= 25%"
#define n_st020_op_join                 "Able to join w/o temp. results"
#define n_op_join_sort                  "Use operator sort if necessary"
#define n_op_join_costfunc              "Improved join cost function   "
#define n_min_max_optim                 "Optimize MIN/MAX access       "
#define n_outerj_ordered                "Outer Join Ordered            "
#define n_reverse_fetch                 "Use reverse key/index order   "
#define n_first_rows                    "Optimize first rows           "
#define n_join_parallel                 "Optimize join parallel        "
#define n_parallel_minsize              "Optimize join parallel minsize"
#define n_join_hash                     "Optimize join hash            "
#define n_join_hash_ratio               "Optimize join hash ratio      "
#define n_only_index_access             "Only-Index access allowed     "
    /* PTS 1115978 E.Z. */
#define n_st021_monitoring              "Monitoring                    "    /* h.b. PTS  */
#define n_st022_da                      "Diagnose Analyze              "    /* h.b. PTS  */
#define n_st023_da_filter               "Diagnose Analyze Filter       "    /* h.b. PTS  */
#define n_st031_mon_read                "Diagnose monitor read         "
#define n_st032_mon_sel                 "Diagnose monitor selectivity  "
#define n_st033_mon_sec                 "Diagnose monitor time         "
#define n_st034_mon_data                "Monitor data collection       "
#define n_st035_mon_row                 "Monitor rows                  "
#define n_st036_sap_db                  "SERVERDB is for SAP           "
#define n_st04_used                     "Catalog cache pages used      "
#define n_st061_bad_index               "No of bad indexes             "
#define n_st07_vtrace                   "Vtrace                        "
#define n_st08_vtrace_chck              "Vtrace check                  "
#define n_st08a_check                   "Check                         "    /* PTS 1103957 JA 1999-09-15 */
#define n_st10_subtree_locks            "Subtree locks                 "    /* PTS 1119690 E.Z. */
#define n_st11_vtrace_sess              "Vtrace session                "
    /* PTS 1110976 E.Z. */
#define n_st11a_stop_on_err             "Stop on error     "
#define n_st12_db_full                  "SERVERDB full                 "
#define n_st13_connect_poss             "Connect possible              "
#define n_st130_logwriter_suspended     "Logwriter suspended           "    /* PTS 1121939 E.Z. */
    /* PTS 1107118 E.Z. */
#define n_st132_shutd_ok                "Last shutdown finished ok     "
#define m_st133_monitor_oms             "Monitor OMS started           "
#define n_st18_log_write                "Log writing                   "    /* h.b. PTS 1113190 */
#define n_st19_log_auto_overwrite       "Log automatic overwrite       "    /* PTS 1120106 UH 2003-01-20 */
#define n_tab01_root                    "Root pno                      "
#define n_tab02_filetype                "Filetype                      "
#define n_tab03_nodes                   "Used  pages                   "
#define n_tab04_indexnodes              "Index pages                   "
#define n_tab05_leafnodes               "Leaf  pages                   "
#define n_tab06_hight                   "Index levels                  "
#define n_tab07_covering                "Space used in all   pages (%) "
#define n_tab08_croot                   "Space used in root  page  (%) "
#define n_tab09_cindex                  "Space used in index pages (%) "
#define n_tab10_cmin                    "Space used in index pages (%) min       "
#define n_tab11_cmax                    "Space used in index pages (%) max       "
#define n_tab12_cleaf                   "Space used in leaf  pages (%) "
#define n_tab13_lmin                    "Space used in leaf  pages (%) min       "
#define n_tab14_lmax                    "Space used in leaf  pages (%) max       "
#define n_tab15_rows                    "Rows                          "
#define n_tab16_rows_per                "Avg rows per page             "
#define n_tab17_min_rows                "Min rows per page             "
#define n_tab18_max_rows                "Max rows per page             "
#define n_tab19_avg_rowlen              "Avg row length                "
#define n_tab20_min_rowlen              "Min row length                "
#define n_tab21_max_rowlen              "Max row length                "
#define n_tab22_avg_keylen              "Avg key length                "
#define n_tab23_min_keylen              "Min key length                "
#define n_tab24_max_keylen              "Max key length                "
#define n_tab25_avg_seplen              "Avg separator length          "
#define n_tab26_min_seplen              "Min separator length          "
#define n_tab27_max_seplen              "Max separator length          "
#define n_tab28_def_str                 "Defined LONG columns          "
#define n_tab29_avg_strlen              "Avg LONG   column length      "
#define n_tab30_min_strlen              "Min LONG   column length      "
#define n_tab31_max_strlen              "Max LONG   column length      "
#define n_tab32_str_pages               "LONG column pages             "
#define n_tab33_avg_spages              "Avg pages per LONG column     "
#define n_tab34_min_spages              "Min pages per LONG column     "
#define n_tab35_max_spages              "Max pages per LONG column     "
    /* */
#define n_sys2_cat                      "SYS_2_CATALOG     "
#define n_obj_file                      "OBJECT            "

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak42_oms_monitor_rec
{
    union
    {
    /* 1 */
        struct tak42_oms_monitor_rec_1
        {
            tsp00_Addr          align_F;
        } C_1;
    /* 2 */
        struct tak42_oms_monitor_rec_2
        {
            tgg00_Rec           rec_F;
        } C_2;
    /* 3 */
        struct tak42_oms_monitor_rec_3
        {
            OLDPASCALSTRING_VAR_MSP00 (  offset_F, cgg_rec_key_offset);
            tsp00_C16           iid_F;
            tsp00_Int4          dispid_F;
            tsp00_Int4          filler_F;
            tgg01_COMMonitorInfo info_F;
        } C_3;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Addr         &align                  ()  { return this->variant.C_1.align_F; };
    tgg00_Rec          &rec                    ()  { return this->variant.C_2.rec_F; };
    tsp00_OldPascalString<cgg_rec_key_offset> &offset                 ()  { return this->variant.C_3.offset_F; };
    tsp00_C16          &iid                    ()  { return this->variant.C_3.iid_F; };
    tsp00_Int4         &dispid                 ()  { return this->variant.C_3.dispid_F; };
    tsp00_Int4         &filler                 ()  { return this->variant.C_3.filler_F; };
    tgg01_COMMonitorInfo &info                   ()  { return this->variant.C_3.info_F; };
    /* const accessor functions */
    const tsp00_Addr   &align                  () const  { return this->variant.C_1.align_F; };
    const tgg00_Rec    &rec                    () const  { return this->variant.C_2.rec_F; };
    const tsp00_OldPascalString<cgg_rec_key_offset> &offset                 () const  { return this->variant.C_3.offset_F; };
    const tsp00_C16    &iid                    () const  { return this->variant.C_3.iid_F; };
    const tsp00_Int4   &dispid                 () const  { return this->variant.C_3.dispid_F; };
    const tsp00_Int4   &filler                 () const  { return this->variant.C_3.filler_F; };
    const tgg01_COMMonitorInfo &info                   () const  { return this->variant.C_3.info_F; };
#endif    /* defined (__cplusplus) */
} tak42_oms_monitor_rec;

typedef struct                     tak42_monitor_rec_key
{
    union
    {
    /* true */
        struct tak42_monitor_rec_key_true
        {
            tgg00_Lkey          lkey_F;
        } C_true;
    /* false */
        struct tak42_monitor_rec_key_false
        {
            OLDPASCALSTRING_VAR_MSP00 (  offset_F, cgg_rec_key_offset);
            tsp00_C16           iid_F;
            tsp00_Int4          dispid_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tgg00_Lkey         &lkey                   ()  { return this->variant.C_true.lkey_F; };
    tsp00_OldPascalString<cgg_rec_key_offset> &offset                 ()  { return this->variant.C_false.offset_F; };
    tsp00_C16          &iid                    ()  { return this->variant.C_false.iid_F; };
    tsp00_Int4         &dispid                 ()  { return this->variant.C_false.dispid_F; };
    /* const accessor functions */
    const tgg00_Lkey   &lkey                   () const  { return this->variant.C_true.lkey_F; };
    const tsp00_OldPascalString<cgg_rec_key_offset> &offset                 () const  { return this->variant.C_false.offset_F; };
    const tsp00_C16    &iid                    () const  { return this->variant.C_false.iid_F; };
    const tsp00_Int4   &dispid                 () const  { return this->variant.C_false.dispid_F; };
#endif    /* defined (__cplusplus) */
} tak42_monitor_rec_key;


#endif
