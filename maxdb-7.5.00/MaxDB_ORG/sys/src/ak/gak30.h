
/* some common prolog for every module
 */

#ifndef GAK30_H
#define GAK30_H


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

    /* constants for DIAGNOSE ANALYZE */
#define cak30_x_clear_data                      1
#define cak30_x_clear_cmd                       2
#define cak30_x_clear_all                       3
    /* constants for DIAGNOSE SWITCH  */
#define cak30_x_switch_off                      4
#define cak30_x_switch_minbuf                   5
#define cak30_x_switch_maxbuf                   6
#define cak30_x_switch_buflimit                 7
#define cak30_x_switch_trace                    8
#define cak30_x_switchlimit_start               9
#define cak30_x_switchlimit_stop               10
#define cak30_x_switchlimit_count              11
#define cak30_x_switch_debug                   12
#define cak30_x_switch_topic_debug             13

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tak30_ddl_kind_Enum
{
    create_sys_parsid,
    create_sys_monitor,
    create_sys_mondata,
    create_syscmd_analyze,
    create_sysdata_analyze
} tak30_ddl_kind_Enum;
typedef tak30_ddl_kind_Enum tak30_ddl_kind_Param;
typedef ENUM_TYPE_MSP00 (          tak30_ddl_kind, tak30_ddl_kind_Enum, create_sysdata_analyze, unsigned char);

struct tak30_TemplateDummy {
    tak30_ddl_kind       dummy_tak30_ddl_kind;
};


#endif
