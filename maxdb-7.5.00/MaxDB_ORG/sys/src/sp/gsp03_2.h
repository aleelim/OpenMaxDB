
/* some common prolog for every module
 */

#ifndef GSP03_2_H
#define GSP03_2_H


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

#define kbMsg_csp03                         52000
#define kbNetErrorText_csp03                52001
#define kbCloseError_csp03                  52002
#define kbInvalidCall_csp03                 52003
#define kbServerTaskErr_csp03               52004
#define kbAllocateFailed_csp03              52005
#define kbInvalidConfig_csp03               52006
#define kbSaveRestoreSysMsg_csp03           52007
#define kbFbmCheckFailed_csp03              52008
#define kbStartedMsg_csp03                  52009
#define kbInvalidHostTape_csp03             52010
#define kbSurprisingBlockCnt_csp03          52011
#define kbEndHeadMaster_csp03               52012
#define kbBadSwapping_csp03                 52013
#define kbBadPageType_csp03                 52014
#define kbTapeError_csp03                   52015
#define kbBadMessType_csp03                 52016
#define kbBadMess2Type_csp03                52017
#define kbBadFirstInfo_csp03                52018
#define kbBadBlockSize_csp03                52019
#define kbBadVolumeNo_csp03                 52020
#define kbWrongHostFile_csp03               52021
#define kbDuplVolume_csp03                  52022
#define kbBadHostFilePage_csp03             52023
#define kbPagesTransferred_csp03            52024
#define kbEndOutcopy_csp03                  52027
#define kbSendError_csp03                   52028
#define kbCancelAutoSave_csp03              52029
#define kbRunAutoSave_csp03                 52030
#define kbEndAutoSave_csp03                 52031
#define kbInvalidRegion_csp03               52032
#define kbLogSegmInvalid_csp03              52033
#define kbRunIndexInvalid_csp03             52034
#define kbXparamPagesMissing_csp03          52035
#define kbBadXparamPage_csp03               52036
#define kbBackupCheck_csp03                 52037
#define kbServerTaskTimeout_csp03           52038
#define kb38AutosaveError_csp3              52039    /* PTS 1000437 UH */
#define kb28x1EmergencyShutd_csp03          52050
#define kb37ShutdRestoreLog_csp03           52080
#define kb35UpdLogInfo_csp03                52055    /* PTS 1000283 UH */
#define kb35LogSaveAborted_csp3             52056    /* PTS 1000360 UH */
#define kb38CheckedFileType_csp03           52101
#define kb38FileTypeInvalid_csp03           52100
#define kb38InvalidQueueSize_csp03          52102
#define kb38InitAutoSave_csp03              52104
#define kb39NoCompatibleLog_csp03           52106
#define kb39Cancelled_csp03                 52108
#define kb38InvalidConfig_csp03             52110    /* PTS 1000283 UH */
#define kb38InvalidConfig2_csp03            52112    /* PTS 1000283 UH */
#define kb38NoFversion_csp03                52114    /* PTS 1000283 UH */
#define kb39BadPage_csp03                   52116    /* PTS 1000283 UH */
#define kb39BadBackupPage_csp03             52118    /* PTS 1000283 UH */
#define kb38ErrXparamRead_csp03             52120    /* PTS 1000791 UH */
#define kb39c1WrongInitConfigId_csp03       52123    /* PTS 1000449 UH 19980909 */
#define kb39c2WrongInitConfigId_csp03       52124    /* PTS 1000449 UH 19980909 */
#define kb50cWrongTransIndex_csp03          52200
#define kb50c1EotCheck_csp03                52202
#define kb50c1OpenTransSetPend_csp03        52204
#define kb50cPrevLogCnt_csp03               52206    /* PTS 1000283 UH */
#define kb51cWrongTransindex_csp03          52250
#define kb51c1CheckInsLock_csp03            52252
#define kb51c2CheckInsLock_csp03            52253
#define kb51c1DelTransEntry_csp03           52255
#define kb51c2DelTransEntry_csp03           52256
#define kb51c1LockOwnRequest_csp03          52258
#define kb51c2LockOwnRequest_csp03          52259
#define kb51c3LockOwnRequest_csp03          52260
#define kb51c1RReleaseRowLock_csp03         52262
#define kb51c2RReleaseRowLock_csp03         52263
#define kb51c1RemoveTransRequest_csp03      52264
#define kb51c1ResetTransEntry_csp03         52266
#define kb51c2ResetTransEntry_csp03         52267
#define kb51c1RmTabTransRemove_csp03        52269
#define kb51c1RowFromTabLock_csp03          52271
#define kb51c2RowFromTabLock_csp03          52272
#define kb51c3RowFromTabLock_csp03          52273
#define kb51c1RtReleaseRow_csp03            52275
#define kb51c2RtReleaseRow_csp03            52276
#define kb51c3RtReleaseRow_csp03            52277
#define kb51c1TReleaseTabLock_csp03         52279
#define kb51c2TReleaseTabLock_csp03         52280
#define kb51c3TReleaseTabLock_csp03         52281
#define kb51c4TReleaseTabLock_csp03         52282
#define kb51c5TReleaseTabLock_csp03         52283
#define kb51c1TryFreeRowLock_csp03          52285
#define kb51c1TryFreeTabLock_csp03          52287
#define kb51c1Unlock1_csp03                 52289
#define kb51c1ItemFree_csp03                52290    /* PTS 1000283 UH */
#define kb51c1ItemWrong_csp03               52291    /* PTS 1000283 UH */
#define kb51c1ItemUsed_csp03                52292    /* PTS 1000283 UH */
#define kb51c1RowWrong_csp03                52293    /* PTS 1000283 UH */
#define kb51c1ReqWrong_csp03                52294    /* PTS 1000283 UH */
#define kb51c2RowWrong_csp03                52295    /* PTS 1000283 UH */
#define kb51c3RowWrong_csp03                52296    /* PTS 1000283 UH */
#define kb51c1TabtransWrong_csp03           52297    /* PTS 1000283 UH */
#define kb51c1TabWrong_csp03                52298    /* PTS 1000283 UH */
#define kb51c1RowtransWrong_csp03           52299    /* PTS 1000283 UH */
#define kb51c1RowidWrong_csp03              52299    /* PTS 1000283 UH */
#define kb51c2TabWrong_csp03                52300    /* PTS 1000283 UH */
#define kb51c2ReqWrong_csp03                52301    /* PTS 1000283 UH */
#define kb51c2TabtransWrong_csp03           52302    /* PTS 1000283 UH */
#define kb51c3TabWrong_csp03                52303    /* PTS 1000283 UH */
#define kb51c4TabWrong_csp03                52304    /* PTS 1000283 UH */
#define kb51c5TabWrong_csp03                52305    /* PTS 1000283 UH */
#define kb51cNotInKb_csp03                  52306    /* PTS 1000283 UH */
#define kb51x1AbortListOverflow_csp03       52329
#define kb52c1XCheck_csp03                  52330
#define kb52c2XCheck_csp03                  52331
#define kb52c1XPtrCheck_csp03               52333
#define kb52c1XSupplyCheck_csp03            52335
#define kb52c2XSupplyCheck_csp03            52336
#define kb52c3XSupplyCheck_csp03            52337
#define kb52c1XPoolCheck_csp03              52339
#define kb52c2XPoolCheck_csp03              52340
#define kb52c3XPoolCheck_csp03              52341
#define kb52c4XPoolCheck_csp03              52342
#define kb55c1InsertLogwait_csp03           52410
#define kb55c1OutputLog_csp03               52412
#define kb55c2OutputLog_csp03               52413
#define kb55c3OutputLog_csp03               52414
#define kb55c1Logwriter_csp03               52416
#define kb55TaskListOverflow_csp03          52420
#define kb55Move1Error_csp03                52422    /* PTS 1000283 UH */
#define kb55Move2Error_csp03                52424    /* PTS 1000283 UH */
    /* kb56CancelShortLogFull_csp03  = 52432; PTS 1000283 UH */
#define kb56InitLog_csp03                   52434
#define kb56InitAfterRestoreLog_csp03       52435    /* PTS 1000283 UH */
#define kb56LogFull_csp03                   52436
#define kb56LogfullPid_csp03                52437    /* PTS 1000283 UH */
#define kb56LogUsed_csp03                   52438
    /* kb56SuspendShortLogFull_csp03 = 52440; PTS 1000283 UH */
#define kb56NoLogToSave_csp03               52442    /* PTS 1000283 UH */
#define kb56IncompatibleLog_csp03           52444    /* PTS 1000283 UH */
#define kb56cRedoSeq_csp03                  52450    /* PTS 1000283 UH */
#define kb56c1AllForce_csp03                52452
#define kb56c2AllForce_csp03                52453
#define kb56c1ForceLog_csp03                52455
#define kb56c2ForceLog_csp03                52456
#define kb56c1Inlogpage_csp03               52458
#define kb56c2Inlogpage_csp03               52459
#define kb56c1LogEntryHead_csp03            52461
#define kb56c2LogEntryHead_csp03            52462
#define kb56c3LogEntryHead_csp03            52463
#define kb56c1MoveToLogpage_csp03           52465
#define kb56c2MoveToLogpage_csp03           52466
#define kb56c1NewLogpage_csp03              52468
#define kb56c1SetPendLogsSize_csp03         52470
#define kb56c2SetPendLogsSize_csp03         52471
#define kb56c1SignalCommitLog_csp03         52473
#define kb56c1UnusedLogsDelete_csp03        52475
#define kb56x1MoveToLogpage_csp03           52482
#define kb56x2MoveToLogpage_csp03           52483
#define kb56x3MoveToLogpage_csp03           52484
#define kb56x4MoveToLogpage_csp03           52485    /* PTS 1107759 UH 2000-09-04 */
#define kb56IgnoreLogCopy_csp03             52486    /* PTS 1107759 UH 2000-09-04 */
#define kb56IgnoreTrigAutosave_csp03        52487    /* PTS 1107759 UH 2000-09-04 */
    /* kb56LogHistoryLost_csp03      = 52490; PTS 1000283 UH */
#define kb56RestartWithRestore_csp03        52492
    /* kb561SegmentCompleted_csp03   = 52502; PTS 1000283 UH */
#define kb561Shutdown_csp03                 52504
    /* kb561TransLogList_csp03       = 52510; PTS 1000283 UH */
    /* kb561c1FreeLog_csp03          = 52512; PTS 1000283 UH */
#define kb561c1SavepointStart_csp03         52514
#define kb561c2SavepointStart_csp03         52515
#define kb561c1CheckStartedLpno_csp03       52517
#define kb561c2CheckStartedLpno_csp03       52518
#define kb561x1CwaitForCheckpt_csp03        52532
#define kb561x1CwaitForSavept_csp03         52533
#define kb5612ndSaveptWait_csp03            52534    /* PTS 1000283 UH */
#define kb562cBadFirstRedoTrans_csp03       52536    /* PTS 1000283 UH */
#define kb562CopyTrans_csp03                52538    /* PTS 1000283 UH */
#define kb562TransCopied_csp03              52540    /* PTS 1000283 UH */
#define kb562CopyLogpos_csp03               52542    /* PTS 1000283 UH */
#define kb562cWrongLogentry_csp03           52544    /* PTS 1000283 UH */
#define kb562cWrongFileForTrId_csp03        52546    /* PTS 1000283 UH */
#define kb57x1Allocate_csp03                52580
#define kb81DistribFailed_csp03             52602
#define kb81DistribIncomplete_csp03         52604
#define kb81DistribReady_csp03              52606
#define kb81LocalFailed_csp03               52608
#define kb81LocalIncomplete_csp03           52610
#define kb81LocalReady_csp03                52612
#define kb81RestartErrmsg_csp03             52614    /* PTS 1000283 UH */
#define kb81InvalidUntil_csp03              52616    /* PTS 1000283 UH */
#define kb81StartPos_csp03                  52618    /* PTS 1000283 UH */
#define kb81ParamNotSaved_csp03             52620
#define kb82RestartRestore_csp03            52650
#define kb82UntilTimeStamp_csp03            52651    /* PTS 1103942 UH 08-10-1999 */
#define kb85cInvalidLen_csp03               52660    /* PTS 1000283 UH */
#define kb85cInvalidEndpos_csp03            52661    /* PTS 1000283 UH */
#define kb85cContinuedEntry_csp03           52662    /* PTS 1000283 UH */
#define kb88Restart_csp03                   52680
#define kb90InvalidLen_csp03                52690    /* PTS 1000283 UH */
#define kb90Vnclear_csp03                   52691    /* PTS 1000283 UH */
#define kb90cParentWait_csp03               52692    /* PTS 1104043 JA 1999-10-08 */
#define kb92x1ServerProcess_csp03           52740
#define kb96NetVtrace_csp03                 52780

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
