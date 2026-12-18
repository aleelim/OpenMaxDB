
/* some common prolog for every module
 */

#ifndef VXT03_H
#define VXT03_H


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

#ifndef VSP0031_H
#include "vsp0031.h"
#endif

#ifndef GKB00_H
#include "gkb00.h"
#endif

#ifndef GKB03_H
#include "gkb03.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_default_dump_upb                  10001
#define c_display_block_no                     10
#define c_display_interval                      5    /* seconds */
#define c_ptype_pos                             5
#define c_ptype2_pos                   (c_ptype_pos + 1)
#define mx_maxbuf_displ_byte                    3
#define mx_maxbuf_prefix                        4
#define eof_msg                         "END OF FILE         "
#define data_perm_page_no               "PERM DATA PAGENO    "
#define data_static_page_no             "STATIC DATA PAGENO  "
#define displ_msg                       "DISPLAY             "
#define displ_shadow_msg                "-DISPLAY            "
#define dump_not_found_msg              "DUMP INFO NOT FOUND "
#define maxbuf_msg                      "MAXBUF              "
#define maxbuf_shadow_msg               "-MAXBUF             "
#define minbuf_msg                      "MINBUF              "
#define minbuf_shadow_msg               "-MINBUF             "
#define nodispl_msg                     "NODISPLAY           "
#define nodispl_shadow_msg              "-NODISPLAY          "
#define not_found_msg                   "NOT FOUND           "
#define page_saved_msg                  "PAGE SAVED          "
#define return_msg                      "RETURN              "
#define scanning_msg                    "SCANNING ...        "
    /* */
#define c_edit_msgheader                "         PAGE EDITOR          "
#define c_view_msgheader                "   PAGE EDITOR (read only)    "
    /* */
#define c_immediate_displ              true
#define c_init                         true
#define c_int2                         true
#define c_loginfo_wanted               true
#define c_on                           true
#define c_only_from                    true
#define c_perm                         true
#define c_rewind_option                true    /* PTS 1103859 JA 1999-09-02 */
#define c_read_only                    true
#define c_skip_mask                    true
#define c_trim                         true
#define c_upper                        true
#define c_warning                      true
#define c_write_open                   true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     display_info
{
    tsp00_Int4          di_default_trunc;
    tsp00_Int4          di_trunc_buflength;
    tsp00_Int4          di_lwb;
    tsp00_Int4          di_upb;
    tut_diag_scan       di_scan;
    pasbool             di_edit_file;
    pasbool             di_typebuf;
} display_info;

typedef struct                     t_undo_head
{
    tsp00_Int4          udh_block_no;
    tsp00_Int4          udh_page_no;
    tsp00_Date          udh_date;
    tsp00_Time          udh_time;
} t_undo_head;
typedef t_undo_head               *t_undo_head_addr;


#endif
