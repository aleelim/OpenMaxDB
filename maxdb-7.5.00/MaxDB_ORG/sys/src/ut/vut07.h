
/* some common prolog for every module
 */

#ifndef VUT07_H
#define VUT07_H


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

#ifndef VSP001_H
#include "vsp001.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_msg                                   1
#define c_in                                    2
#define c_default_devno                         1
#define c_display_msg                           1
#define c_max_buffers                          10
#define maxbuf_bytes_per_ln                    20
#define minbuf_bytes_per_ln                    30
#define mx_yes_no                               2
#define int4_length                            10
#define first_loc                       "0                 "
#define program_name                    "REPAIR  "
#define retcode_repair_end                  10001
#define string_delimiter               '\''
#define c_yes_answer                    "y                 "
    /* */
#define c_header_only                  true
#define c_immed_displ                  true
#define c_int2                         true
#define c_perm                         true
#define c_read_page                    true
#define c_req_only                     true
#define c_return_pfkey                 true
#define c_upper_case                   true
#define c_warning                      true
#define c_write_time                   true
    /*
      N A M E  */
#define utn_data                        "DATA              "
#define utn_volume                      "VOLUME            "
#define utn_diagnose                    "DIAGNOSE          "
#define utn_from                        "FROM              "
#define utn_for                         "FOR               "
#define utn_log                         "LOG               "
#define utn_loginfo                     "LOGFULL           "
#define utn_mirrored                    "SECOND            "
#define utn_page                        "PAGE              "
#define utn_perm                        "PERMANENT         "
#define utn_static                      "STATIC            "
#define utn_restart                     "RESTART           "
#define utn_restore                     "RESTORE           "
#define utn_to                          "TO                "
#define utn_set_block                   "  SET BLOCK ADDR  "
#define utn_del_block                   "DELETE BLOCK ADDR "
#define utn_set                         "SET               "
#define utn_delete                      "DELETE            "
#define utn_block                       "BLOCK             "
#define utn_block_addr                  "BLOCK ADDRESS     "
    /*
      M E S S A G E */
#define msg_set_data_perm               "SET DATA PERM       "
#define msg_del_data_perm               "DELETE DATA PERM    "
#define msg_set_data_static             "SET DATA STATIC     "
#define msg_del_data_static             "DELETE DATA STATIC  "
#define msg_data_perm                   "DATA PERM           "
#define msg_data_static                 "DATA STATIC         "
#define msg_data_perm_pno               "DATA PERM PAGENO    "
#define msg_data_static_pno             "DATA STATIC PAGENO  "
#define msg_dev_name                    "VOLUME NAME         "
#define msg_block_no                    "BLOCKNO             "
#define msg_volume_name                 "VOLUME              "
#define msg_volume_id                   "VOLUME ID           "
#define msg_dupl_name                   "Duplicate page name "
#define msg_illegal_input               "Illegal input       "
#define msg_illegal_len                 "Illegal length      "
#define msg_illegal_pos                 "Illegal position    "
#define msg_log                         "LOG                 "
#define msg_log_volume_id               "LOG VOLUME ID       "
#define msg_loginfo_page                "LOG INFO PAGE       "
#define msg_mirr_log                    "MIRRORED LOG        "
#define msg_not_defined                 "No pages defined    "
#define msg_page_saved                  "PAGE SAVED          "
#define msg_conv_updated                "CONVERTER UPDATED   "
#define msg_restart_rec                 "RESTART RECORD      "
#define msg_return                      "RETURN              "
#define msg_too_many_pages              "Too many pages used "
#define msg_unknown_name                "Unknown page name   "
#define msg_execution                   "EXECUTION?  (y/n)   "
#define msg_cmd_cancelled               "COMMAND CANCELLED   "
#define msg30_edit_page                 "          EDIT PAGE           "
#define msg30_edit_conv                 "     EDIT CONVERTER ENTRY     "
#define msg30_execute                   "           EXECUTE            "
#define msg30_show                      "          SHOW PAGES          "

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         t_bufnames, tsp00_Name, c_max_buffers);

typedef struct                     t_read_param
{
    tut_dev_type        rd_dev_type;
    pasbool             rd_filler;
    tsp00_Int2          rd_devno;
    tsp00_Int4          rd_pno;
    tsp00_VFilename     rd_devname;
} t_read_param;


#endif
