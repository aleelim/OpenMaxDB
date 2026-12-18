
/* some common prolog for every module
 */

#ifndef VKB52_H
#define VKB52_H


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

#ifndef GKB05_H
#include "gkb05.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define MAX_CHECK_ITEMS                        20
    /* */
#define IS_INT4                        true
    /* */
#define CNSVIEW_IS_PROTECTED           true    /*PTS 1137874 FF 15-Sep-2005*/
    /* */
#define MSG01_MAX_LOCKS                 "MAX LOCKS                               "
#define MSG02_TRANS_REGIONS             "TRANS LIST REGIONS                      "
#define MSG03_TAB_REGIONS               "TABLE LIST REGIONS                      "
#define MSG04_ROW_REGIONS               "ROW   LIST REGIONS                      "
#define MSG05_MAX_ENTRIES               "ENTRIES                                 "
#define MSG06_ENTRIES_USED              "USED ENTRIES                            "
#define MSG07_USED_PERCENT              "USED ENTRIES (%)                        "
#define MSG08_AVG_USED                  "AVG USED ENTRIES                        "
#define MSG09_AVG_PERCENT               "AVG USED ENTRIES (%)                    "
#define MSG10_MAX_USED                  "MAX USED ENTRIES                        "
#define MSG11_MAX_PERCENT               "MAX USED ENTRIES (%)                    "
#define MSG12_CONSIST_VIEW              "CONSIST VIEW ENTRIES                    "
#define MSG13_OPEN_TRANS                "OPEN TRANS ENTRIES                      "
#define MSG14_LOCK_ESCAL                "LOCK ESCALATION VALUE                   "
#define MSG15_ESCALATIONS               "LOCK ESCALATIONS                        "
#define MSG16_COLLISIONS                "LOCK COLLISIONS                         "
#define MSG16A_SQL_COLLISIONS           "SQL LOCK COLLISIONS                     "
#define MSG16B_OMS_COLLISIONS           "OMS LOCK COLLISIONS                     "
#define MSG17_DEADLOCKS                 "DEADLOCKS                               "
#define MSG18_SQL_REQTIMEOUT            "SQL REQUEST TIMEOUTS                    "
#define MSG19_OBJ_REQTIMEOUT            "OMS REQUEST TIMEOUTS                    "
#define MSG20_LOCK_TRANS                "TRANSACTIONS HOLDING     LOCKS          "
#define MSG21_REQ_TRANS                 "TRANSACTIONS REQUESTING  LOCKS          "
#define MSG22_OBJ_LOCK_TRANS            "TRANSACTIONS HOLDING OMS LOCKS          "
#define MSG23_CLOSED_LIST               "CHECKPOINT WANTED                       "
#define MSG24_SHUTDOWN                  "SHUTDOWN   WANTED                       "
    /* */
#define DUMPMARK_UNDEF                  "K51UNDEF"
#define DUMPCODE_UNDEF                       1200
#define DUMPMARK_GLOB                   "K51GLOB "
#define DUMPCODE_GLOB                        1201
#define DUMPMARK_LOCK                   "K51LOCK "
#define DUMPCODE_LOCK                        1202
#define DUMPMARK_TRANS                  "K51TRANS"
#define DUMPCODE_TRANS                       1203
#define DUMPMARK_TRANS_ENTRY            "K51ENTRY"
#define DUMPCODE_TRANS_ENTRY                 1204
#define DUMPMARK_TAB_TRANS              "K51TABTR"
#define DUMPCODE_TAB_TRANS                   1205
#define DUMPMARK_ROW_TRANS              "K51ROWTR"
#define DUMPCODE_ROW_TRANS                   1206
#define DUMPMARK_TAB_LOCK               "K51TAB  "
#define DUMPCODE_TAB_LOCK                    1207
#define DUMPMARK_ROW_LOCK               "K51ROW  "
#define DUMPCODE_ROW_LOCK                    1208
#define DUMPMARK_ROWID                  "K51ROWID"
#define DUMPCODE_ROWID                       1209
#define DUMPMARK_REQ                    "K51REQ  "
#define DUMPCODE_REQ                         1210
#define DUMPMARK_TRANS_HASH             "K51HASH "
#define DUMPCODE_TRANS_HASH                  1211
#define DUMPMARK_TAB_HASH               "K51HSTAB"
#define DUMPCODE_TAB_HASH                    1212
#define DUMPMARK_ROW_HASH               "K51HSROW"
#define DUMPCODE_ROW_HASH                    1213
#define DUMPMARK_CONSIST_TR             "K51CNSIS"
#define DUMPCODE_CONSIST_TR                  1214
#define DUMPMARK_OPEN_TRANS             "K51OPENT"
#define DUMPCODE_OPEN_TRANS                  1215
#define DUMPMARK_HASH_OPENTR            "K51HOPNT"
#define DUMPCODE_HASH_OPENTR                 1216
#define DUMPMARK_OBJ_COLL               "K51OCOLL"
#define DUMPCODE_OBJ_COLL                    1217
#define DUMPMARK_REQ_TRANS              "K51REQTR"
#define DUMPCODE_REQ_TRANS                   1218

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     t_Show
{
    tkb05_ShowStatRec   shwBlankRec;
    tkb05_ShowStatRec   shwRec;
    tsp00_Int4          shwRecCount;
    integer             shwCharSize;
    integer             shwInfoLen;
    tsp00_CodeType      shwHostCode;
} t_Show;
typedef tgg00_Rec                 *t_RecPtr;


#endif
