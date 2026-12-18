
/* some common prolog for every module
 */

#ifndef VKB38_H
#define VKB38_H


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

#ifndef GKB03_H
#include "gkb03.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define CSEP                           '|'
#define SEP_LEN                                 1
#define LABEL_LEN                              13
#define SAVE_KIND_LEN                           9
#define TIME_STAMP_LEN                         19
#define NUM_LEN                                10    /* NUMBER_MXSP00 */
    /* */
#define POS_UTILCMD                             1
#define POS_LABEL                      (POS_UTILCMD + 12 + SEP_LEN)
#define POS_SAVE_KIND                  (POS_LABEL + LABEL_LEN + SEP_LEN)
#define POS_DBSTAMP1                   (POS_SAVE_KIND + SAVE_KIND_LEN + SEP_LEN)
#define POS_DBSTAMP2                   (POS_DBSTAMP1 + TIME_STAMP_LEN + SEP_LEN)
#define POS_START_DATE                 (POS_DBSTAMP2 + TIME_STAMP_LEN + SEP_LEN)
#define POS_END_DATE                   (POS_START_DATE + TIME_STAMP_LEN + SEP_LEN)
#define POS_FIRST_IOSEQUENCE           (POS_END_DATE + TIME_STAMP_LEN + SEP_LEN)
#define POS_LAST_IOSEQUENCE            (POS_FIRST_IOSEQUENCE + NUM_LEN + SEP_LEN)
#define POS_LOG_NEEDED                 (POS_LAST_IOSEQUENCE + NUM_LEN + SEP_LEN)
#define POS_MEDIA_NAME                 (POS_LOG_NEEDED + 3 + SEP_LEN)    /* 'YES'|'NO ' */
#define POS_TRANSF_PAGES               (POS_MEDIA_NAME + 64 + SEP_LEN)
#define POS_MAX_VOL_COUNT              (POS_TRANSF_PAGES + NUM_LEN + SEP_LEN)
#define POS_RETURN_CODE                (POS_MAX_VOL_COUNT + NUM_LEN + SEP_LEN)
#define POS_ERRTEXT                    (POS_RETURN_CODE + NUM_LEN + SEP_LEN)
#define MAX_HIST_ENTRY_LEN             (POS_ERRTEXT + 40 + SEP_LEN)
    /* */
#define c_sep                          '|'    /* PTS 1000355 UH */
#define c_num_len                              10    /* PTS 1000355 UH */
#define c_kern_label_len                       13    /* PTS 1000355 UH */
    /**/
#define c_min_pages_to_change_tape            500
#define c_max_log_restore_tapes                 1
#define c_queue_factor                          2
    /**/
#define c_in_not_eq_out                         1
#define c_not_all_free                          2
#define c_child_running                         3
#define c_fbm_error                             4
    /**/
#define c_auto_load                    true
#define c_check_new_tape               true
#define c_backup_successful            true
#define c_complete_log                 true    /* PTS 1000360 UH */
#define c_for_writing                  true
#define c_for_readlabel                true
#define c_for_autosave                 true    /* PTS 1000360 UH */
#define c_force_rewind                 true
#define c_in_region                    true
#define c_is_auto_load                 true
#define c_is_devspace                  true
#define c_is_get_state                 true    /* PTS 1000397 UH */
#define c_is_quick                     true
#define c_label_handling               true
#define c_reset                        true
#define c_rewind                       true
#define c_show_q_only                  true
#define c_with_zeros                   true
#define c_RestoreSuccessful            true
    /**/
#define c_autosave_reader_no                    1
#define c_autosave_writer_no                    2
#define c_autosave_log_device                   1
#define c_autosave_tape_device                  1
#define c_autosave_mirr_device         (c_autosave_tape_device + 1)
    /**/
#define c_autosave_blocksize                    8
#define c_autosave_maxdatadevs                  1
#define c_autosave_num_tapes                    1
    /**/
#define c_undef_fill                   ' '
    /**/
#define c_aborted                       "abort, current save is incomplete       "
#define c_wait_for_completion           "end, wait for completion                "
#define c_standby_off                   "standby mode off                        "
#define c_standby_on                    "standby mode on                         "
#define c_beginning                     "started                                 "
#define c_continue                      "continued                               "
#define c_cannot_send                   "*error* cannot send     "
#define c_task_error                    "*error* autosave task   "
#define c_must_terminate                "terminated, because of  "
#define c_type_not_allowed              "Filetype NOT allowed    "
    /**/
#define c_allocate_failed               "allocate failed                         "
#define c_closeerr                      "close error                             "
#define c_devsp_surprising_blockcnt     "devspace: surprising blk cnt:           "
#define c_fbm1_check_failed             "FBM blocks still in use                 "
#define c_filetype_mismatch             "mismatch: checked and expected type     "
#define c_flush_error                   "flush error                             "
#define c_fversion_not_allowed          "auto numbering only with files          "
#define c_invalid_call                  "invalid command, msgtype                "
#define c_invalid_filetype              "this filetype is not allowed            "
#define c_invalid_hosttape              "xparam: bckup devs < num tapes          "
#define c_invalid_tape_age              "tape label is too young                 "
#define c_invalid_server_tapes          "xparam: inv. servertasks/tapes          "
#define c_is_error                      "error occured, basis_err                "
#define c_is_ok                         "ready                                   "
#define c_is_tapeswap                   "new tape required                       "
#define c_too_many_log_tapes            "currently only 1 tape allowed           "
#define c_tape_missing                  "backup incomplete, next volume required "
#define c_qsize_const_err               "xparam: inv block/pool size             "
#define c_tape_surprising_blockcnt      "tape: surprising blockcount             "
#define c_server_task_err               "xparam serv tasks < num tasks           "

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tkb38_EventType_Enum
{
    Started_ekb38,
    Stopped_ekb38,
    StandbyOn_ekb38,
    StandbyOff_ekb38
} tkb38_EventType_Enum;
typedef tkb38_EventType_Enum tkb38_EventType_Param;
typedef ENUM_TYPE_MSP00 (          tkb38_EventType, tkb38_EventType_Enum, StandbyOff_ekb38, unsigned char);

struct tkb38_TemplateDummy {
    tkb38_EventType      dummy_tkb38_EventType;
};


#endif
