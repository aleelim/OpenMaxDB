
/* some common prolog for every module
 */

#ifndef VUT05_H
#define VUT05_H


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

#ifndef VSP002_H
#include "vsp002.h"
#endif

#ifndef GGG04_H
#include "ggg04.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define comment_sign1                  '/'
#define comment_sign2                  '*'
#define c_at_sign                      '@'
#define c_double_quote                 '\"'
#define c_dollar                       '$'
#define c_hash                         '#'
#define c_msg                                   1
#define c_in                                    2
#define display_msg                             1
#define first_loc                       "0                 "
#define int2_length                             5
#define int4_length                            10
#define mx_yes_no                               2
#define retcode_row_not_found                 100
#define string_delimiter               '\''
#define suppress_not_found_msg                  2
#define unix_cmd_sign                  '!'
    /* */
#define c_immediate_displ              true
#define c_on                           true
#define c_perm                         true
#define c_req_only                     true
#define c_return_pfkey                 true
#define c_upper_case                   true
#define c_warning                      true
#define c_write_prot                   true
    /*
      N A M E */
#define utn_catalog                     "CATALOG           "
#define utn_clear                       "CLEAR             "
#define utn_column                      "COLUMN            "
#define utn_connect                     "CONNECT           "
#define utn_data                        "DATA              "
#define utn_diagnose                    "DIAGNOSE          "
#define utn_exec                        "EXEC              "
#define utn_exit                        "EXIT              "
#define utn_extract                     "EXTRACT           "
#define utn_fdir1                       "FIRST             "
#define utn_fdir2                       "SECOND            "
#define utn_for                         "FOR               "
#define utn_get_block                   "GET BLOCK ADDRESS "
#define utn_index                       "INDEX             "
#define utn_perm                        "PERMANENT         "
#define utn_off                         "OFF               "
#define utn_on                          "ON                "
#define utn_page                        "PAGE              "
#define utn_repair                      "REPAIR            "
#define utn_run                         "RUN               "
#define utn_serverdb                    "SERVERDB          "
#define utn_session                     "SESSION           "
#define utn_switch                      "SWITCH            "
#define utn_table                       "TABLE             "
#define utn_temp                        "TEMP              "
#define utn_to                          "TO                "
#define utn_static                      "STATIC            "
#define utn_unix                        "UNIX              "
#define utn_use                         "USE               "
#define utn_vtrace                      "VTRACE            "
#define no_answer                       "n                 "
#define utn_flush                       "FLUSH             "
    /*
      D U M P L A B E L */
#define dpl_filedirectory               "FILEDIRECTORY       "
#define dpl_configuration               "CONFIGURATION       "
#define dpl_converter                   "CONVERTER           "
#define dpl_converter_cache             "CONVERTERCACHE      "
#define dpl_data_cache                  "DATACACHE           "
#define dpl_data_writer                 "PAGERWRITER         "
#define dpl_fbm                         "FBM                 "
#define dpl_headmaster                  "HEADMASTER          "
#define dpl_kb_locklist                 "KBLOCKLIST          "
#define dpl_netserver                   "SERVER              "
#define dpl_restartrec                  "RESTARTRECORD       "
#define dpl_garbagecollection           "GARBAGECOLLECTION   "
    /*
      C O M M A N D */
#define cmd_fetch_show                  "FETCH SHOW INTO :X  "
    /*
      M E S S A G E */
#define msg_buf_len                     "BUFFER LENGTH       "
#define msg_blockAddr                   "GET BLOCK ADDRESS   "
#define msg_data_perm                   "DATA PERM           "
#define msg_data_static                 "DATA STATIC         "
#define msg_data_temp                   "DATA TEMP           "
#define msg_diag_switch                 "DIAGNOSE SWITCH     "
#define msg_dump_full                   "FULL DUMP           "
#define msg_dump_partial                "PARTIAL DUMP        "
#define msg_hostfn                      "HOST FILE NAME      "
#define msg_illegal_input               "Illegal input:      "
#define msg_perm_page_no                "DATA PERM PAGENO    "
#define msg_static_page_no              "DATA STATIC PAGENO  "
#define msg_temp_page_no                "DATA TEMP PAGENO    "
#define msg_return                      "RETURN              "
#define msg_vtr_check                   "CHECK               "
#define msg_vtr_default                 "DEFAULT             "
#define msg_vtr_delete                  "DELETE              "
#define msg_vtr_index                   "INDEX               "
#define msg_vtr_insert                  "INSERT              "
#define msg_vtr_lock                    "LOCK                "
#define msg_vtr_long                    "LONG                "
#define msg_vtr_object                  "OBJECT              "
#define msg_vtr_OmsFree                 "FREEPAGE            "
#define msg_vtr_OmsGet                  "GET                 "
#define msg_vtr_OmsNew                  "ADD                 "
#define msg_vtr_OmsUpd                  "ALTER               "
#define msg_vtr_optimize                "OPTIMIZE            "
#define msg_vtr_order                   "ORDER               "
#define msg_vtr_order_st                "ORDER STANDARD      "
#define msg_vtr_pages                   "PAGES               "
#define msg_vtr_select                  "SELECT              "
#define msg_vtr_table                   "TABLE               "
#define msg_vtr_time                    "TIME                "
#define msg_vtr_update                  "UPDATE              "
#define msg_sql_vtrace_on               "SQL VTRACE ON       "
#define msg_oms_vtrace_on               "OMS VTRACE ON       "
#define msg_vtrace_off                  "    VTRACE OFF      "
#define msg_vtrace_clear                "VTRACE CLEAR        "
#define msg_vtrace_flush                "VTRACE FLUSH        "
#define msg_vtrace_session              "VTRACE FOR SESSION  "
    /*
      M E S S A G E  30 */
#define msg30_diag_extract              "    Diagnose Extract Pages    "
#define msg30_diag_vtrace               "       Diagnose Vtrace        "
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
