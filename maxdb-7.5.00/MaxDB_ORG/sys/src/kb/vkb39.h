
/* some common prolog for every module
 */

#ifndef VKB39_H
#define VKB39_H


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

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_2_H
#include "gsp03_2.h"
#endif

#ifndef GGG11_H
#include "ggg11.h"
#endif

#ifndef GKB03_H
#include "gkb03.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_msg_pagecnt                         100
#define c_sequential_access            (- 1)    /* for vasynio */
#define c_dev_type_tape                        20
#define mx_io_vtrace                           14    /* JA 1998-08-06 */
    /* */
#define c_force_rewind                 true
#define c_auto_load                    true    /* PTS 1109736 mb 2002-08-05 */
#define c_from_remote                  true
#define c_in_region                    true
#define c_io_outside_region            true
#define c_read_wait                    true
#define c_show_q_only                  true
#define c_time_check                   true
#define c_write_io                     true
#define c_for_writing                  true    /* PTS 1109736 mb 2002-09-03 */
#define c_for_readlabel                true    /* PTS 1109736 mb 2002-09-03 */
    /* */
#define c_bad_bitmap_page               "bad format of bitmap page               "
#define c_bad_conv_page                 "bad format of converter page            "
#define c_bad_blocksize                 "blocksize SAVE/RESTORE must be equal    "
#define c_bad_check_cnt                 "write/check count mismatch              "
#define c_bad_firstinfo                 "first backup page missing               "
#define c_bad_info_page                 "bad info page                           "
#define c_bad_info_pagekind             "bad info page kind                      "
#define c_bad_info_pagetype             "no backup host file (wrong page type)   "
#define c_bad_msgtype                   "backup is not parallel saved            "
#define c_bad_msg2type                  "save/restore type mismatch              "
#define c_bad_nil_page                  "first page of block is nil              "
#define c_bad_page_msg                  "*** bad page, pno                       "
#define c_bad_pagetype                  "bad page (wrong page type)              "
#define c_bad_pagetype_err              "bad page type                           "
#define c_bad_restartrec                "bad restart record                      "
#define c_bad_swapping                  "wrong hostfile swapping                 "
#define c_bad_volume                    "volume is not part of backup            "
#define c_dbident_mismatch              "invalid backup: DBIdent mismatch        "    /* PTS 1113550 mb 2002-05-14 */
#define c_bad_volume_no                 "illegal volume number                   "
#define c_cancelled_msg                 "cancelled by user                       "
#define c_dupl_volume                   "duplicate volume                        "
#define c_lpno_mismatch                 "mismatch of log range                   "
#define c_invalid_sequence              "invalid log-backup: IOSequence mismatch "    /* PTS 1113550 mb 2002-05-14 */
#define c_negative_pno                  "negative page no                        "
#define c_incomplete_segment            "unexpected end of LogSegment found      "
    /* */
#define c_bad_xparam_page               "bad format of xparam page               "
#define c_prev_restore_useless          "previous restore pages was useless      "
#define c_database_size_mismatch        "Configured data area is too small       "
#define c_cache_size_to_small           "Configured CACHE_SIZE is too small      "
#define c_increase_cache_size           "ACTION: Increase CACHE_SIZE             "
#define c_increase_data_area_size       "ACTION: Increase data area (add volumes)"

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     t_io_vtrace
{
    union
    {
    /* 1 */
        struct t_io_vtrace_1
        {
            tsp00_Line          vtr_line_F;
        } C_1;
    /* 2 */
        struct t_io_vtrace_2
        {
            tsp00_Uint1         vtr_dev_type_F;
            tgg00_PageType      vtr_page_type_F;
            tgg00_PageType2     vtr_page_type2_F;
            tsp00_Uint1         vtr_buf_no_F;
            tsp00_PageNo        vtr_pno_F;
            tsp00_Int4          vtr_dev_offset_F;
            tsp00_Int2          vtr_dev_no_F;
        } C_2;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Line         &vtr_line               ()  { return this->variant.C_1.vtr_line_F; };
    tsp00_Uint1        &vtr_dev_type           ()  { return this->variant.C_2.vtr_dev_type_F; };
    tgg00_PageType     &vtr_page_type          ()  { return this->variant.C_2.vtr_page_type_F; };
    tgg00_PageType2    &vtr_page_type2         ()  { return this->variant.C_2.vtr_page_type2_F; };
    tsp00_Uint1        &vtr_buf_no             ()  { return this->variant.C_2.vtr_buf_no_F; };
    tsp00_PageNo       &vtr_pno                ()  { return this->variant.C_2.vtr_pno_F; };
    tsp00_Int4         &vtr_dev_offset         ()  { return this->variant.C_2.vtr_dev_offset_F; };
    tsp00_Int2         &vtr_dev_no             ()  { return this->variant.C_2.vtr_dev_no_F; };
    /* const accessor functions */
    const tsp00_Line   &vtr_line               () const  { return this->variant.C_1.vtr_line_F; };
    const tsp00_Uint1  &vtr_dev_type           () const  { return this->variant.C_2.vtr_dev_type_F; };
    const tgg00_PageType &vtr_page_type          () const  { return this->variant.C_2.vtr_page_type_F; };
    const tgg00_PageType2 &vtr_page_type2         () const  { return this->variant.C_2.vtr_page_type2_F; };
    const tsp00_Uint1  &vtr_buf_no             () const  { return this->variant.C_2.vtr_buf_no_F; };
    const tsp00_PageNo &vtr_pno                () const  { return this->variant.C_2.vtr_pno_F; };
    const tsp00_Int4   &vtr_dev_offset         () const  { return this->variant.C_2.vtr_dev_offset_F; };
    const tsp00_Int2   &vtr_dev_no             () const  { return this->variant.C_2.vtr_dev_no_F; };
#endif    /* defined (__cplusplus) */
} t_io_vtrace;


#endif
