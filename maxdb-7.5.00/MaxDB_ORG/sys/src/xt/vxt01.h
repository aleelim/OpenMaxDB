
/* some common prolog for every module
 */

#ifndef VXT01_H
#define VXT01_H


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

#ifndef VSP004_H
#include "vsp004.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define msg_diagnose                    "DIAGNOSE            "
#define msg_editbuf                     "EDITBUF             "
#define msg_hexint                      "HEXINT              "
#define msg_kernprot                    "KERNPROT            "
#define msg_typebuf                     "TYPEBUF             "
#define msg_utility                     "UTILITY             "
#define msg_util_diag                   "KERNEL/DIAGNOSE     "
#define msg_version                     "DIAGNOSE VERSION    "
#define n_version                       "VERSION           "
    /* */
#define c_default_prot                  "diag.prt          "
    /* */
#define prot_linesize                          72
#define rc_req_failed                       10000
#define rc_sqlnotok                    (- 8888)
#define rc_sqltasklimit                (- 8026)
#define rc_sqltimeout                         700
#define retcode_undefined              (- 1)
#define retcode_sql_error                       1
#define retcode_rte_error                       2
#define retcode_sys_error                       9
    /* */
#define c_adbs_session                 true
#define c_append                       true
#define c_immediate_displ              true
#define c_on                           true
#define c_upper_case                   true
#define c_warning                      true
#define c_write_prot                   true
#define c_write_term                   true
#define c_write_time                   true
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
