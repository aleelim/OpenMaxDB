
/* some common prolog for every module
 */

#ifndef VKB57_H
#define VKB57_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_is_restart                   true
#define ckb57_seq_hash_value                   97
    /* */
#define VERSION                         "version             "    /* UH 2003-07-04 */
#define SVP                             "savepoint           "    /* PTS 1119276 UH 2002-12-10 */
#define RREC                            "restart record      "    /* PTS 1108435 JA 2000-11-30 */
#define LOGINFO                         "log info            "
    /* */
#define D01_PAGE_NO                     "checkpoint page no                      "
#define D03_CONFIG_PHASE                "config phase                            "
#define D04_SET_END_READ_ONLY           "set end read only                       "
#define D05_LAST_SAVE_DATA              "last save data successful               "
#define D06_CONVERTER_VERS              "converter version                       "
#define D07_PREV_CONV_VERS              "previous converter version              "
#define D08_CURR_BACKUP_VERS            "current backup version                  "
#define D09_PREV_BACKUP_VERS            "previous backup version                 "
    /* */
#define D21_CONF_FDIR_ROOT              "file directory root                     "
#define D22_CONF_LONGDIR_ROOT           "long directory root                     "
#define D23_CONF_MAX_DYN_PNO            "max dynamic data pno                    "
#define D24_CONF_MAX_STAT_PNO           "max static data pno                     "
    /* */
#define D50_SVP_ID                      "savepoint id                            "
#define D51_SVP_REASON                  "savepoint reason                        "
#define D52_SVP_OPEN_TRANS              "savepoint open trans count              "
#define D53_SVP_IOSEQUENCE              "savepoint start iosequence              "
#define D54_SVP_STARTOFFSET             "savepoint start offset of page on device"
#define D55_SVP_STARTENTRYOFF           "savepoint start offset of entry in page "
#define D56_SVP_DATE                    "savepoint date                          "
#define D57_SVP_TIME                    "savepoint time                          "
#define D58_SVP_OPEN_TRANS_ROOT         "savepoint open trans file root          "
#define D59_SVP_HISTORY_ROOT            "savepoint history directory root        "
#define D60_SVP_ENTRY_TYPE              "savepoint start entry type              "
#define D61_SVP_ENTRY_DATE              "savepoint start entry date              "
#define D62_SVP_ENTRY_TIME              "savepoint start entry time              "
    /* */
#define D60_LOG_LASTFLUSHDATE           "last flush date                         "
#define D61_LOG_LASTFLUSHTIME           "last flush time                         "
#define D62_LOG_FLUSHMODE               "flush mode                              "
#define D63_LOG_DEVICESTATE             "device state                            "
#define D64_LOG_QUEUECOUNT              "queue count                             "
#define D65_LOG_CYCLEENDOFFSET          "cycle related end offset                "
#define D66_LOG_NOTSAVEDOFFSET          "oldest not saved offset                 "
#define D67_LOG_NOTSAVEDSEQ             "oldest not saved sequence               "
#define D68_LOG_LASTKNOWNOFFSET         "last known offset                       "
#define D69_LOG_LASTKNOWNSEQ            "last known sequence                     "
#define D70_LOG_BACKUPCOUNT             "log backup count                        "
#define D71_LOG_SAVEPOINTSEQ            "last savepoint sequence                 "
#define D72_LOG_SAVEPOINTDEVOFF         "last savepoint offset on device         "
#define D73_LOG_SAVEPOINTOFFSET         "last savepoint offset in page           "
#define D74_SVP_DURATION_SEC            "last duration (sec)                     "
#define D75_SVP_DURATION_MSEC           "last duration (microsec)                "
#define D76_SVP_LAST_WRITTEN            "last written page count                 "
#define D77_SVP_LAST_IO                 "last io count                           "
#define D78_SVP_AVG_WRITTEN             "average written page count              "
#define D79_SVP_AVG_IO                  "average io count                        "
    /* */
#define D80_SURR_SESSION                "max used session no                     "
#define D81_SURR_SURROGATE              "max used surrogate                      "
#define D82_SURR_SYSKEY                 "max used syskey                         "
#define D83_SURR_TRANS                  "max used transaction no                 "
    /* */
#define D91_DATA_BACKUP_CNT             "data backup count                       "
#define D92_LAST_DATA_BACKUP            "last data backup page no                "
#define D93_DB_IDENT                    "database identifier                     "
#define D94_RELEASE_VERSION             "last savepoint release version          "
#define D95_CONF_RELEASE_VERS           "install serverdb release version        "
    /* */
#define D100_OLDEST_COMPATIBLE_VERSION  "oldest compatible version               "

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef struct tkb57_seq_cache_entry tkb57_seq_cache_entry;
typedef tkb57_seq_cache_entry     *tkb57_seq_cache_ptr;

 struct                     tkb57_seq_cache_entry
{
    tgg00_Surrogate     sqc_surrogate;
    tsp00_Number        sqc_value;
    tsp00_Number        sqc_log_value;
    pasbool             sqc_flush;
    pasbool             sqc_log;
    pasbool             sqc_first;
    pasbool             sqc_filler;
    tsp00_Int4          sqc_lru_ts;
    union
    {
    /* true */
        struct tkb57_seq_cache_entry_true
        {
            tkb57_seq_cache_ptr sqc_hash_next_F;
            tkb57_seq_cache_ptr sqc_log_next_F;
        } C_true;
    /* false */
        struct tkb57_seq_cache_entry_false
        {
            tkb57_seq_cache_ptr sqc_next_free_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tkb57_seq_cache_ptr &sqc_hash_next          ()  { return this->variant.C_true.sqc_hash_next_F; };
    tkb57_seq_cache_ptr &sqc_log_next           ()  { return this->variant.C_true.sqc_log_next_F; };
    tkb57_seq_cache_ptr &sqc_next_free          ()  { return this->variant.C_false.sqc_next_free_F; };
    /* const accessor functions */
    const tkb57_seq_cache_ptr &sqc_hash_next          () const  { return this->variant.C_true.sqc_hash_next_F; };
    const tkb57_seq_cache_ptr &sqc_log_next           () const  { return this->variant.C_true.sqc_log_next_F; };
    const tkb57_seq_cache_ptr &sqc_next_free          () const  { return this->variant.C_false.sqc_next_free_F; };
#endif    /* defined (__cplusplus) */
} ;
typedef ARRAY_TYPE_MSP00 (         tkb57_seq_cache, tkb57_seq_cache_entry, MAX_INT2_SP00);

typedef struct                     tkb57_seq_hash_entry
{
    tkb57_seq_cache_ptr sqh_first;
    tkb57_seq_cache_ptr sqh_last;
} tkb57_seq_hash_entry;

typedef struct                     tkb57_glob
{
    pasbool             surrogate_upd;
    pasbool             surrog_logging;
    tsp00_Int2          filler2;
    tsp00_Int4          lru_timestamp;
    tsp00_8ByteCounter  seq_hit;
    tsp00_8ByteCounter  seq_miss;
    tkb57_seq_cache    *seq;
    tkb57_seq_cache_ptr seq_free;
    tkb57_seq_cache_ptr seq_log;
    ARRAY_VAR_MSP00 (         seq_head, tkb57_seq_hash_entry, ckb57_seq_hash_value - 0 + 1);
} tkb57_glob;

typedef struct                     tkb57_OldConfigRestartParam
{
    tsp00_Int4          crMaxDataPno_kb57;
    tsp00_PageNo        crFdirRoot_kb57;
    tsp00_PageNo        crLongDirRoot_kb57;
    tsp00_PageNo        crUsmRoot_kb57;
    tsp00_Version       crReleaseVers_kb57;
    tsp00_PageNo        crMaxUsedDataPno_kb57;
    tsp00_Int4          crFiller1_kb57;
    tsp00_Int4          crFiller2_kb57;
    tsp00_Int4          crFiller3_kb57;
} tkb57_OldConfigRestartParam;

typedef struct                     tkb57_SaveptParam
{
    tsp00_Int4          svpId_kb57;
    tgg00_MessType      svpReason_kb57;
    tgg00_MessType2     svpReason2_kb57;
    pasbool             svpIsCheckpt_kb57;
    pasbool             svpFiller1_kb57;
    tgg00_LogPos        svpStartLogPos_kb57;
    tgg00_LogPos        svpFirstUsed_kb57;
    tgg00_LogPos        svpPrevSavept_kb57;
    tgg90_Cint6         svpSeqStart_kb57;
    tgg90_Cint6         svpSeqRedoStart_kb57;
    tgg90_Cint6         svpSeqRollbTrunc_kb57;
    tsp00_Int2          svpOpenTransCnt_kb57;
    tsp00_PageNo        svpPrevCheckptId_kb57;
    tsp00_Int4          svpSaveptCnt_kb57;
    tsp00_Int4          svpCheckptCnt_kb57;
    tsp00_Int4          svpFiller2_kb57;
    tsp00_Int4          svpFiller3_kb57;
    tsp00_Int4          svpFiller4_kb57;
    tsp00_Int4          svpInfoLogBupCnt_kb57;
    tsp00_Int4          svpFiller5_kb57;
    tsp00_Int4          svpDate_kb57;
    tsp00_Int4          svpTime_kb57;
} tkb57_SaveptParam;

typedef struct                     tkb57_OldRestarRecord
{
    tgg00_LogPos        rstLogPos_kb57;
    tsp00_Int4          rstFiller1_kb57;
    pasbool             rstIsConsistentDb_kb57;
    tkb00_ConfigPhase   rstConfigPhase_kb57;
    pasbool             rstSetEndReadOnly_kb57;
    pasbool             rstMigrationDone_kb57;
    tsp00_Int4          rstFiller3_kb57;
    tsp00_Int4          rstConverterVersion_kb57;
    tsp00_Int4          rstPrevConverterVers_kb57;
    tsp00_Int4          rstCurrBackupVersion_kb57;
    tsp00_Int4          rstPrevBackupVersion_kb57;
    tsp00_Int4          rstFormerUpdatedDataPages_kb57;
    tsp00_Int4          rstPreparedBupVers_kb57;
    tkb57_OldConfigRestartParam rstConfigParam_kb57;
    tsp00_C80           rstFurtherUse1_kb57;
    tkb57_SaveptParam   rstLastSavept_kb57;
    tsp00_C64           rstFurtherUse2_kb57;
    tkb00_SurrogateParam rstLastSurrogate_kb57;
    tsp00_C70           rstFurtherUse3_kb57;
    tsp00_C2            rstFurtherUse4_kb57;
    tsp00_C70           rstFurtherUse5_kb57;
    tsp00_C70           rstFurtherUse6_kb57;
    tsp00_Int4          rstTotalLogDevSize_kb57;
    tsp00_Int4          rstDataBackupCnt_kb57;
    tsp00_PageNo        rstLastDataBackup_kb57;
    tsp00_Version       rstReleaseVersion_kb57;
    tsp00_Line          rstDbIdent_kb57;
} tkb57_OldRestarRecord;
typedef tkb57_OldRestarRecord     *tkb57_OldRestarRecordPtr;


#endif
