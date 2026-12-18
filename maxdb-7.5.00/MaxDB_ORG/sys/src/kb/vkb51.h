
/* some common prolog for every module
 */

#ifndef VKB51_H
#define VKB51_H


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

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_2_H
#include "gsp03_2.h"
#endif

#ifndef GGG11_H
#include "ggg11.h"
#endif

#ifndef GKB05_H
#include "gkb05.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define AVERAGE_ROW_LOCKS_PER_TAB               5
#define ESCALATION_INTERVAL                   100
#define ITEMS_PER_ROW_LOCK                      3    /* RowTrans + RowLock + RowId */
#define MAX_CHECKPT_WAIT                      600    /* 10 min */
#define MIN_EXTENT_SEGMS_PER_RGN                3
#define MIN_HASH_PER_REGION                     3
#define MIN_SUPPLY_ITEMS_PER_RGN              100
#define MIN_TRANS_PER_REGION                    5
#define USER_LOCK_PRIO                          1
    /* */
#define ENTER_TRANS_REGION             true
#define HOLD_TAB_LOCK                  true
#define IGNORE_REQ_PRIORITY            true
#define IN_TRANS_REGION                true
#define IS_OK                          true
#define LOG_FULL                       true
#define RELEASE_ROW_LOCKS              true
#define REMOVE_EXCL_ROWS               true
#define REQUEST_TIMEOUT                true
#define SATISFY_REQUESTS               true
#define SET_PRIO                       true
    /* PTS 1106064 JA 2000-03-21 */
    /* PTS 1114187 */
    /* PTS 1116157 FF 2002-06-07 */
#define IF_GC_WAITTIME_DONE            true
    /* */
#define ERR_DEADLOCK                    "DEADLOCK DETECTED   "
#define ERR_LOG_FULL                    "LOG FULL            "
#define ERR_SHUTDOWN                    "SHUTDOWN            "
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
