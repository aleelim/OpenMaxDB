
/* some common prolog for every module
 */

#ifndef VUT02_H
#define VUT02_H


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

#ifndef VSP004_H
#include "vsp004.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_immediate_displ              true
#define c_on                           true
#define c_req_only                     true
#define c_warning                      true
#define c_upper_case                   true
#define display_msg                             1
#define max_connect_count                       3
#define mx_yes_no                               1
#define program_name                    "DIAGNOSE"    /* PTS 1104396 JA 1999-10-28 */
#define retcode_dev_invalid            (- 3037)
#define retcode_devsize_invalid        (- 3038)
#define retcode_dupl_devname           (- 6010)
#define retcode_host_wrong             (- 3004)
#define retcode_incomplete             (- 9212)
#define retcode_invalid_cmd            (- 3005)
#define retcode_io_error               (- 902)
#define retcode_io_error2              (- 914)
#define retcode_io_err_host            (- 903)
#define retcode_net_rollb                     650
#define retcode_next_file              (- 8020)
#define retcode_not_in_xparam          (- 3032)
#define retcode_rolled_back                   600
#define retcode_row_not_found                 100
#define retcode_small_devsize          (- 2008)
#define retcode_sysdev_invalid         (- 3001)
#define retcode_wrong_mode             (- 101)
#define suppress_msg                            0
#define suppress_not_found_msg                  2
#define suppress_next_file_msg                  3
#define suppress_wrong_mode_msg                 4
    /*
      N A M E  */
#define utn_by                          "BY                "
#define utn_catalog                     "CATALOG           "
#define utn_connect                     "CONNECT           "
#define utn_diagnose                    "DIAGNOSE          "
#define utn_edit                        "EDIT              "
#define utn_exit                        "EXIT              "
#define utn_exit2                       "VDNEXIT           "
#define utn_extract                     "EXTRACT           "
#define utn_identified                  "IDENTIFIED        "
#define utn_layer                       "LAYER             "
#define utn_repair                      "REPAIR            "
#define utn_show                        "SHOW              "
#define utn_switch                      "SWITCH            "
#define utn_typedata                    "TYPEDATA          "
#define utn_utility                     "UTILITY           "
#define utn_verify                      "VERIFY            "
#define utn_version                     "VERSION           "
#define utn_vtrace                      "VTRACE            "
#define utn_sel_dual                    "SELECT * FROM DUAL"
#define yes_answer                      "y                 "
    /*
      C O M M A N D */
#define cmd_commit_rel                  "COMMIT WORK RELEASE "
#define cmd_exit                        "EXIT                "
    /*
      M E S S A G E */
#define msg_cmd_cancelled               "COMMAND CANCELLED   "
#define msg_connecting                  "CONNECTING ...      "
#define msg_diag_extract                "DIAGNOSE EXTRACT    "
#define msg_diag_switch                 "DIAGNOSE SWITCH     "
#define msg_diag_typedata               "DIAGNOSE TYPEDATA   "
#define msg_diagnose                    "DIAGNOSE            "
#define msg_session_end                 "SESSION END         "
#define qmsg_execution                  "EXECUTION?  (y/n)   "
    /*
      M E S S A G E  30 */
#define msg30_cold_function             "      admin mode              "
#define msg30_execute                   "           EXECUTE            "
#define msg30_primary_function          "      online mode             "
#define msg40_leave1                    "If you want to leave the DIAGNOSE sessio"
#define msg40_leave2                    "n, restrike the END key                 "

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum util_cmd_type_Enum
{
    ut_none,
    ut_dbs,
    ut_exit,
    ut_invalid,
    ut_output,
    ut_get_block_addr,
    ut_show,
    ut_show_cmdline,
    ut_standard,
    ut_verify_catalog
} util_cmd_type_Enum;
typedef util_cmd_type_Enum util_cmd_type_Param;
typedef ENUM_TYPE_MSP00 (          util_cmd_type, util_cmd_type_Enum, ut_verify_catalog, unsigned char);
    /* */

typedef enum util_menu_type_Enum
{
    utmenu_none,
    utmenu_diag,
    utmenu_exit
} util_menu_type_Enum;
typedef util_menu_type_Enum util_menu_type_Param;
typedef ENUM_TYPE_MSP00 (          util_menu_type, util_menu_type_Enum, utmenu_exit, unsigned char);
    /* */

typedef enum database_state_Enum
{
    is_cold,
    is_warm
} database_state_Enum;
typedef database_state_Enum database_state_Param;
typedef ENUM_TYPE_MSP00 (          database_state, database_state_Enum, is_warm, unsigned char);

struct tut02_TemplateDummy {
    util_cmd_type        dummy_util_cmd_type;
    util_menu_type       dummy_util_menu_type;
    database_state       dummy_database_state;
};


#endif
