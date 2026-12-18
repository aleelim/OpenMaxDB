
/* some common prolog for every module
 */

#ifndef VSP002_H
#define VSP002_H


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

#define csp2_dual_log                           1
#define csp2_single_log                         2
#define csp2_demo_log                           3
#define csp2_max_log_devs                      32
#define csp2_max_data_devs                   4096    /* power (2, 12) see cserv.pcf */

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef tsp00_VFilename            tsp2_devname;
    /**/

typedef enum tsp2_dev_type_Enum
{
    sp2dt_sys,
    sp2dt_mirr_sys,
    sp2dt_log,
    sp2dt_mirr_log,
    sp2dt_filler,
    sp2dt_data,
    sp2dt_mirr_data,
    sp2dt_trace
} tsp2_dev_type_Enum;
typedef tsp2_dev_type_Enum tsp2_dev_type_Param;
typedef ENUM_TYPE_MSP00 (          tsp2_dev_type, tsp2_dev_type_Enum, sp2dt_trace, unsigned char);
    /**/
typedef SMALLSET_TYPE_MSP00 (      tsp2_dev_type_set, tsp2_dev_type_Enum, sp2dt_trace);
    /**/

typedef enum tsp2_io_op_code_Enum
{
    sp2ioc_read,
    sp2ioc_write
} tsp2_io_op_code_Enum;
typedef tsp2_io_op_code_Enum tsp2_io_op_code_Param;
typedef ENUM_TYPE_MSP00 (          tsp2_io_op_code, tsp2_io_op_code_Enum, sp2ioc_write, unsigned char);
    /**/

typedef enum tsp2_v2_return_Enum
{
    sp2v2r_ok,
    sp2v2r_notok,
    sp2v2r_nosupport
} tsp2_v2_return_Enum;
typedef tsp2_v2_return_Enum tsp2_v2_return_Param;
typedef ENUM_TYPE_MSP00 (          tsp2_v2_return, tsp2_v2_return_Enum, sp2v2r_nosupport, unsigned char);
    /**/

typedef enum tsp2_v2_devno_Enum
{
    sp2v2d_dev,
    sp2v2d_mirr_dev,
    sp2v2d_all
} tsp2_v2_devno_Enum;
typedef tsp2_v2_devno_Enum tsp2_v2_devno_Param;
typedef ENUM_TYPE_MSP00 (          tsp2_v2_devno, tsp2_v2_devno_Enum, sp2v2d_all, unsigned char);
    /**/

typedef enum tsp2_process_type_Enum
{
    sp2pt_rte,
    sp2pt_utility,
    sp2pt_timeout,
    sp2pt_user,
    sp2pt_filler,
    sp2pt_log_writer,
    sp2pt_trace_writer,
    sp2pt_sender,
    sp2pt_receiver,
    sp2pt_server,
    sp2pt_data_writer,
    sp2pt_conv_scanner,
    sp2pt_event,
    sp2pt_backup,
    sp2pt_garbage_collector,
    sp2pt_objlog_writer
} tsp2_process_type_Enum;
typedef tsp2_process_type_Enum tsp2_process_type_Param;
typedef ENUM_TYPE_MSP00 (          tsp2_process_type, tsp2_process_type_Enum, sp2pt_objlog_writer, unsigned char);

struct tsp002_TemplateDummy {
    tsp2_dev_type        dummy_tsp2_dev_type;
    tsp2_io_op_code      dummy_tsp2_io_op_code;
    tsp2_v2_return       dummy_tsp2_v2_return;
    tsp2_v2_devno        dummy_tsp2_v2_devno;
    tsp2_process_type    dummy_tsp2_process_type;
    tsp2_dev_type_set    dummy_tsp2_dev_type_set;
};


#endif
