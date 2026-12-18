/*!
  @file           vos74k.c
  @author         RaymondR
  @brief          dispatcher
  @see            

\if EMIT_LICENCE
    ========== licence begin  GPL
    Copyright (c) 2001-2005 SAP AG

    This program is free software; you can redistribute it and/or
    modify it under the terms of the GNU General Public License
    as published by the Free Software Foundation; either version 2
    of the License, or (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
    ========== licence end

\endif
*/




/*
 * INCLUDE FILES
 */
//#include "gos00.h"
#include "geo00_1.h"
#include "geo00_3.h"
#include "gos41.h"
#include "heo00.h"
#include "heo46.h"
#include "geo007_1.h"
#include "geo50_0.h"
#include "geo002.h"
#include "gos003.h"
#include "heo52.h"
#include "heo69.h"
#include "heo92.h"
#include "heo670.h"
#include "RunTime/System/RTESys_MicroTime.h"
#include "gos74.h"
#include "Trace/Trace_Manager.h"
#include "RunTime/System/RTESys_MemoryBarrier.h"

/*
 *  DEFINES
 */
#define MOD__  "VOS74KC : "
#define MF__   MOD__"UNDEFINED"

#define INFINIT_TIME_VAL         (SAPDB_UInt8)-1

#define DO_NOT_POST_FLAG 1
/*
 *  MACROS
 */

#define LOOP_CNT()                                                            \
        ( pUKT->ulNumRegWait &&                                               \
        ( XPARAM(ulRegionCollisionLoop) > XPARAM(ulDispLoopsBefSemop) ))\
        ? XPARAM(ulRegionCollisionLoop) : XPARAM(ulDispLoopsBefSemop)

// --  At system termination, ignore all requests
//     except for tracewriter
//
#define IGNORE_SOME_REQUESTS_AT_SYSTEM_END( _pTaskCtrl, _leave )             \
        if (( *kgs.pDBState      >= SERVER_SHUTDOWN) &&                      \
            ( (_pTaskCtrl)->TaskType != TT_TW ))                             \
          {                                                                  \
          (_pTaskCtrl)->TaskState = TSK_LOCKED;                              \
          *ppCTask                = NULL;                                    \
          _leave;                                                            \
          }


#define CHECK_RESCHEDULE_INACT_TASK( _pTaskCtrl )                            \
        if ((( (_pTaskCtrl)->TaskState == TSK_INITIALIZED ) ||               \
             ( (_pTaskCtrl)->TaskState == TSK_MARKED_FOR_STARTUP )) &&       \
            (( (_pTaskCtrl)->TaskType  == TT_US )           ||               \
             ( (_pTaskCtrl)->TaskType  == TT_EV )           ||               \
             ( (_pTaskCtrl)->TaskType  == TT_SV )))                          \
          {                                                                  \
          MSGCD (( ERR_RESCHEDULE_INACT_TASK, (_pTaskCtrl)->ulTaskIndex ));  \
          DBG1 (( MF__, "Tried to reschedule inactive task" ));              \
          ABORT ();                                                          \
          }

#ifdef DEB_RUNQ
#define PRINT_ENQU(_Task, _FromTask, _Req)                                   \
{         if ( _FromTask )                                                   \
            MSG7 (( 11111,"disp: T%d added from T%d(%s) to r_que, len %d\n", \
                 _Task->index,                                               \
                  this_kp->RunQueue[this_kp->RunQueueLen].pFromTask->index , \
                  e38_req_name ( _Req->req_type ),                           \
                  this_kp->RunQueueLen+1 ))                                  \
          else                                                               \
            MSG7 (( 11111,"disp: T%d added from T? to r_que, len %d\n",      \
                 _Task->index, this_kp->RunQueueLen+1 ))                     \
}
#else
#define PRINT_ENQU
#endif

/*
 *  LOCAL TYPE AND STRUCT DEFINITIONS
 */
typedef WINBASEAPI BOOL (WINAPI tIsDbgPresent)( VOID );


/*
 * EXTERNAL VARIABLES
 */


/*
 *  EXPORTED VARIABLES
 */


/*
 * LOCAL VARIABLES
 */

/*
 * LOCAL FUNCTION PROTOTYPES
 */
static  BOOL os74kIsDebuggerPresent     ();
static  VOID os74kTerminationCleanup    ( PUKT_CTRL_REC    pUKT );
_INLINE VOID __os74SearchCOM            ( PUKT_CTRL_REC    pUKT,
                                          PPTASK_CTRL_REC  ppCTask,
                                          tsp00_Longuint   *pulCurrTime,
                                          tsp00_Longuint   *pulNewTimeOut );
_INLINE VOID __os74SearchUKTtoUKT       ( PUKT_CTRL_REC    pUKT,
                                          PPTASK_CTRL_REC  ppCTask );
_INLINE VOID __os74SearchUKT            ( PUKT_CTRL_REC    pUKT,
                                          PPTASK_CTRL_REC  ppCTask );
_INLINE VOID __os74SearchRUN            ( PUKT_CTRL_REC    pUKT,
                                          PTASK_CTRL_REC   pLastRunningTaskCtrl,
                                          PPTASK_CTRL_REC  ppCTask );
_INLINE VOID __os74EnquRUNQueue         ( PUKT_CTRL_REC    pUKT,
                                          PTASK_CTRL_REC   pTask,
                                          PTASK_CTRL_REC   pFromTask,
                                          PDLQ_REC         pReq,
                                          ULONG            ulBasePrio ) ;
_INLINE SAPDB_Bool __os74TaskMoveCheck  ( PUKT_CTRL_REC    *ppSrcUKT, 
                                          PUKT_CTRL_REC    *ppDstUKT );

VOID __os74SendMoveMeassIntRequest      ();

VOID __os74SendMoveRequest              ( PUKT_CTRL_REC    pSrcUKT,
                                          PUKT_CTRL_REC    pDstUKT,
                                          SAPDB_UInt8      StopWaitForBestFitTaskAt );

_INLINE void __os74DoEnterDispatcherTiming  ( PUKT_CTRL_REC    pUKT,
                                              PTASK_CTRL_REC   pCurrTaskCtrl );
_INLINE void __os74DoLeaveDispatcherTiming  ( PTASK_CTRL_REC   pCurrTaskCtrl );
_INLINE void __os74WaitForWakeup            ( PUKT_CTRL_REC    pUKT, 
                                              SAPDB_UInt4      ulTimeOut);
_INLINE VOID __os74MoveTask                 ( PTASK_CTRL_REC   pCTask,
                                              PDLQ_REC         pRequest );

/*
 * ========================== GLOBAL FUNCTIONS ================================
 */

VOID  sql74k_dispatcher ( PUKT_CTRL_REC   pUKT )
  {
  #undef  MF__
  #define MF__ MOD__"sql74k_dispatcher"
  tsp00_Longuint                ulTimeOut;
  tsp00_Longuint                ulCurrTime;
  PPTASK_CTRL_REC               ppCTask              = &pUKT->pCTask;
  PTASK_CTRL_REC                pLastRunningTaskCtrl = pUKT->pCTask;

  // --- don't insert new variables behind 'ulLoopCnt'.
  //     'ulLoopCnt' is used for stack checks
  ULONG                         ulLoopCnt = LOOP_CNT();

  pUKT->m_IsWaitingForNextScheduledTask = true; /* enforce spinlocks to use giveup timeslice while in dispatcher */

  // - Signal that it's necessary to post the UKT-semaphore!
  //   This flag is used by the client applications only.
  kgs.pulSemaFlags[pUKT->ulSemaNo] = POST_SEM;

  // --- dispatcher called with information about current task?
  if (*ppCTask)
    {
    PTASK_CTRL_REC pCurrTaskCtrl = *ppCTask;

    DBGIN_T ((*ppCTask)->ulTaskIndex);


    (*ppCTask)->ulDispatcherCalls++;

    __os74DoEnterDispatcherTiming(pUKT, (*ppCTask));

    // --- get stack pointer to set the console storage info
    pCurrTaskCtrl->pCurrStackPointer = (PUCHAR) &ulLoopCnt;

    // PTS 1110953
    if ( pCurrTaskCtrl->maxStackPointer > (SAPDB_UInt4 *)&ulLoopCnt )
    {
        pCurrTaskCtrl->maxStackPointer = (SAPDB_UInt4 *)&ulLoopCnt;
    }

    *ppCTask = NULL;
    }
  else
    DBGIN;

  //
  // --- set dispatcher counter
  //

#ifdef SRCH_HAENGER
  for (;;)
#endif
  {
  pUKT->DispatcherCalls++;

#ifndef SRCH_HAENGER
  for (;;)
#endif
  {
    if ( *kgs.pDBState >= SERVER_SHUTDOWN )
      os74kTerminationCleanup ( pUKT );

    //
    // +------------------------------------------------------------+
    // ³  Calculate queue search strategy                           ³
    // +------------------------------------------------------------+
    //

    //
    // +------------------------------------------------------------+
    // ³  Search queues                                             ³
    // +------------------------------------------------------------+
    //
    if ( kgs.ulNumOfUKTs > 0 )
      __os74SearchUKTtoUKT ( pUKT, ppCTask );

    __os74SearchUKT ( pUKT, ppCTask );

    if (( BASE_PRIO_COM > 0 || pUKT->ulRUNQueueLen <= 1 ) &&  
        ( false == kgs.fServicePaused ))
    {
      __os74SearchCOM ( pUKT, ppCTask, &ulCurrTime, &ulTimeOut );
    }
    else
      ulTimeOut = MAXTIMEVALUE;

    __os74SearchRUN ( pUKT, pLastRunningTaskCtrl, ppCTask );

    if ( *ppCTask )
      {
      CHECK_RESCHEDULE_INACT_TASK( *ppCTask );

      #if !defined ( DO_NOT_POST_FLAG )
        // - Posting the UKT-semaphore is not necessary!
        //   This flag is used by the client applications only.
        kgs.pulSemaFlags[pUKT->ulSemaNo] = DO_NOT_POST_SEM;
      #endif

      __os74DoLeaveDispatcherTiming(*ppCTask);

      pUKT->m_IsWaitingForNextScheduledTask = false; /* enforce spinlocks to use giveup timeslice while in dispatcher */

      DBGOUT_T ((*ppCTask)->ulTaskIndex);

      return;
      }

    if ( *kgs.pDBState >= SERVER_SHUTDOWN )
      os74kTerminationCleanup ( pUKT );

    //
    // +------------------------------------------------------------+
    // ³  SLEEP on UKT's Semaphore                                  ³
    // +------------------------------------------------------------+
    //
    if ( ulTimeOut != MAXTIMEVALUE)
      ulTimeOut = (ulTimeOut - ulCurrTime) * 1000;

    if (--ulLoopCnt == 0 )
      {
      ulLoopCnt = XPARAM(ulDispLoopsBefSemop);

      // --- signal that there are no activities
      pUKT->ThrdCtrlHeader.ThrdState = KT_SLEEPING;

      __os74WaitForWakeup(pUKT, (SAPDB_UInt4)ulTimeOut);

      pUKT->ThrdCtrlHeader.ThrdState = KT_RUNNING;
      }
    
    } 
  } /* End of for loop (doubled because SRCH_HAENGER macros) */

  #if !defined ( DO_NOT_POST_FLAG )
    // - Posting the UKT-semaphore is not necessary!
    //   This flag is used by the client applications only.
    kgs.pulSemaFlags[pUKT->ulSemaNo] = DO_NOT_POST_SEM;
  #endif

    __os74DoLeaveDispatcherTiming(*ppCTask);

    pUKT->m_IsWaitingForNextScheduledTask = false; /* enforce spinlocks to use giveup timeslice while in dispatcher */

    DBGOUT_T ((*ppCTask)->ulTaskIndex);

    return;
  }

/*------------------------------*/

BOOL sql74k_checkcom ( PUKT_CTRL_REC    pUKT )
  {
  #undef  MF__
  #define MF__ MOD__"sql74k_checkcom"
  PPTASK_CTRL_REC                ppTmpTaskCtrl;

  DBGPAS;

  //
  // --- check local connections
  //
  for ( ppTmpTaskCtrl = &pUKT->pFirstInCOMQue;
        *ppTmpTaskCtrl;
        ppTmpTaskCtrl = &(*ppTmpTaskCtrl)->pNextInCOMQue )
    {
    if ( kgs.pulCommFlags[(*ppTmpTaskCtrl)->ulCommFlagNo] != 0 )
      return ( TRUE );
    }

  return ( FALSE );
  }

/*------------------------------*/

VOID  sql74k_RUN_enqu ( PUKT_CTRL_REC        pUKT,
                        PTASK_CTRL_REC       pReqTaskCtrl,
                        PDLQ_REC             pRequest,
                        ULONG                ulBasePrio)
  {
  #undef  MF__
  #define MF__ MOD__"sql73k_RUN_enqu"
  #ifdef DEBUG_RTE
   PTASK_CTRL_REC                pTaskCtrl = THIS_UKT_CTRL->pCTask;
  #endif

  DBGPAS_T (pTaskCtrl->ulTaskIndex);


  DBG4 (( MF__, "[T:0x%03u] Send pRequest 0x%x, (type %u) to [T:0x%03u]",
          pTaskCtrl->ulTaskIndex,
          pRequest,
          pRequest->ulReqType,
          pReqTaskCtrl->ulTaskIndex ));

  __os74EnquRUNQueue( pUKT, pReqTaskCtrl, pUKT->pCTask, pRequest, 
                          ulBasePrio) ;

  return;
  }

/*------------------------------*/

void sql74k_FastRUN_enqu ( PUKT_CTRL_REC        pUKT,
                           PDLQ_REC             pRequest ,
                           ULONG                ulBasePrio)
  {
  #undef  MF__
  #define MF__ MOD__"sql74k_FastRUN_enqu"

  PTASK_CTRL_REC                pReqTaskCtrl = pUKT->pCTask;
#ifdef DEBUG_RTE
  PTASK_CTRL_REC                pTaskCtrl = THIS_UKT_CTRL->pCTask;

  DBGPAS_T (pTaskCtrl->ulTaskIndex);

  DBG4 (( MF__, "[T:0x%03u] Send pRequest 0x%x, (type %u) to [T:0x%03u]",
          pTaskCtrl->ulTaskIndex,
          pRequest,
          pRequest->ulReqType,
          pReqTaskCtrl->ulTaskIndex ));
#endif

  pReqTaskCtrl->QueLocation = TASK_IS_IN_RUN_QUEUE ; 
  pReqTaskCtrl->ulDynPrio = ulBasePrio + pReqTaskCtrl->PrioFlag * PRIO_FACTOR ; 
  pUKT->RUNQue[pUKT->ulRUNQueueLen].pTaskCtrl     = pReqTaskCtrl; 
  pUKT->RUNQue[pUKT->ulRUNQueueLen].pFromTaskCtrl = pReqTaskCtrl; 
  pUKT->RUNQue[pUKT->ulRUNQueueLen].pRequest  = pRequest ;
  pUKT->ulRUNQueueLen++ ;

#ifdef DEBUG_RTE
  DBG3 (( MF__, "T%d (Self) added request type %u, len %d",
                 pReqTaskCtrl->ulTaskIndex,
                 pRequest->ulReqType,
                 pUKT->ulRUNQueueLen)); 

  DBGOUT;
#endif
  
  return;
  }

/*------------------------------*/

VOID sql74k_on_task_debug_request ( PUKT_CTRL_REC    *ppUKT )
  {
  #undef  MF__
  #define MF__ MOD__"sql74k_on_task_debug_request"

  do
    {
      if ( os74kIsDebuggerPresent() )
        DebugBreak();
      else
        {
        MSGD(( ERR_DUMP_CALLSTACK_TASK, (*ppUKT)->pCTask->ulTaskIndex ));
        eo670_CTraceStack();
        }

      RELEASE_FREELIST_ELEM ( (*ppUKT)->pCurrReq );
      (*ppUKT)->pCTask->fDebugTask = FALSE;

      __GOTO_DISPATCHER( ppUKT );
    } 
  while ( (*ppUKT)->pCTask->fDebugTask );

  DBGOUT;
  return;
  }

/*------------------------------*/

tsp00_Longuint sql74k_load_balancing()
  {
  #undef  MF__
  #define MF__ MOD__"sql74k_load_balancing"
  static SAPDB_Bool    MeasInterval = false;
  tsp00_Longuint       SleepTime = XPARAM(uLoadBalancingCheck);

  if ( *kgs.pDBState == SERVER_WARM )
    {
    if ( kgs.TaskMoveMeasIntervals < 2 )
      { // we don't have enough statistic data!
      __os74SendMoveMeassIntRequest ();  
      SleepTime = XPARAM(uLoadBalancingCheck);
      }
    else if ( MeasInterval == true ) 
      {
      __os74SendMoveMeassIntRequest();

      if ( kgs.TaskMoved ) 
        { // A task has been moved during last measurement interval. Interval
          // statistics will be ignored. Don't make a move check next time.
        kgs.TaskMoved = false;
        SleepTime     = XPARAM(uLoadBalancingCheck);
        }
      else
        {
        MeasInterval  = false; // Next time we do a move check.
        SleepTime     = XPARAM(uLoadBalancingCheck) / 2;
        }
      }
    else
      {
      PUKT_CTRL_REC pSrcUKT, pDstUKT;

      if (__os74TaskMoveCheck( &pSrcUKT, &pDstUKT ))
      {
        __os74SendMoveRequest ( pSrcUKT, pDstUKT, XPARAM(uLoadBalancingCheck) / 2 + kgs.ulCurrTime );

        SleepTime = XPARAM(uLoadBalancingCheck);
      }
      else
        SleepTime = XPARAM(uLoadBalancingCheck) - (XPARAM(uLoadBalancingCheck) / 2);

      MeasInterval = true;   // Next time we start a new measurement interval.
      }
    }

  return SleepTime;
  }

/*------------------------------*/

VOID sql74k_remote_func_error ( PPTASK_CTRL_REC ppCTask,
                                PTASK_CTRL_REC  pFromTask,
                                PPDLQ_REC       ppCurrReq,
                                ULONG           ulFuncParam )
  {
  #undef  MF__
  #define MF__ MOD__"sql74k_remote_func_error"

  MSGD(( WRN_REMOTEFUNC_ERROR_CALLED, (*ppCTask)->ulTaskIndex, ulFuncParam)) ;    

  *ppCurrReq                         = &((*ppCTask)->SpecDLQElem1);
  (*ppCTask)->SpecDLQElem1.ulReqType = 99 ;

  }

/*------------------------------*/

VOID  sql74k_alter_task_cnt( PTASK_CTRL_REC   pCTask,
                             SAPDB_UInt2      AlterType )
{
  #undef  MF__
  #define MF__ MOD__"sql74k_alter_task_cnt"

  PUKT_CTRL_REC    pUKT = pCTask->pUKT;
  SAPDB_Int2       AlterVal = COUNTER_SUB & AlterType ? -1 : 1;

  if ( AlterType & TOTAL_COUNTER )
  {
    // alter total counter 
    switch ( pCTask->TaskType )
    {
    case TT_EV:
      pUKT->ulNumConnectableTasks += AlterVal;
      pUKT->ulNumEventTasks       += AlterVal;
      break;
    case TT_UT:
      pUKT->ulNumConnectableTasks += AlterVal;
      pUKT->ulNumUtilityTasks     += AlterVal;
      break;
    case TT_US:
      pUKT->ulNumConnectableTasks += AlterVal;
      pUKT->ulNumUserTasks        += AlterVal;
      break;
    case TT_SV:
      pUKT->ulNumServTasks    += AlterVal;
      break;
    }
  }

  if ( AlterType & ACTIVE_COUNTER )
  {
    if ( pCTask->MoveLock.Val == 0 )
      pUKT->NumOfMovableTasks += AlterVal;

    pUKT->ulActiveTasks += AlterVal;

    switch ( pCTask->TaskType )
    {
    case TT_EV:
      pUKT->ulActiveEventTasks    += AlterVal;
      break;
    case TT_UT:
      pUKT->ulActiveUtilityTasks  += AlterVal;
      break;
    case TT_US:
      pUKT->ulActiveUserTasks     += AlterVal;
      kgs.ulActiveUserTasks       += AlterVal;
      break;
    case TT_SV:
      pUKT->ulActiveServTasks     += AlterVal;
      break;
    }
  }
}

/*------------------------------*/

VOID sql74k_temp_move_lock( PTASK_CTRL_REC pTaskCtrl,
                            SAPDB_UInt2    Cnt,
                            SAPDB_Bool     SetLock )
  {
  #undef  MF__
  #define MF__ MOD__"sql74k_temp_move_lock"

  if (SetLock)
    {
    if ( pTaskCtrl->MoveLock.Val == 0 )
      pTaskCtrl->pUKT->NumOfMovableTasks--;

    pTaskCtrl->MoveLock.Type.Temporary += Cnt;
    }
  else if ( pTaskCtrl->MoveLock.Type.Temporary != 0 )
    {
#   if defined (CHECK_MOVELOCK_UNDERRUN)
     if ( pTaskCtrl->MoveLock.Type.Temporary < Cnt )
         ABORT ();
#   endif

    pTaskCtrl->MoveLock.Type.Temporary -= Cnt;

    if ( pTaskCtrl->MoveLock.Val == 0 )
      pTaskCtrl->pUKT->NumOfMovableTasks++;
    }
  }

  /*------------------------------*/

VOID sql74k_long_term_move_lock( PTASK_CTRL_REC pTaskCtrl,
                                 SAPDB_UInt2    LockType,
                                 SAPDB_Bool     SetLock )
  {
  #undef  MF__
  #define MF__ MOD__"sql74k_long_term_move_lock"

  if (SetLock)
    {
    if ( pTaskCtrl->MoveLock.Val == 0 )
      pTaskCtrl->pUKT->NumOfMovableTasks--;

    pTaskCtrl->MoveLock.Type.LongTerm |= LockType;
    }
  else if (( pTaskCtrl->MoveLock.Type.LongTerm & LockType ) != 0 )
    {
    pTaskCtrl->MoveLock.Type.LongTerm &= ~LockType;

    if ( pTaskCtrl->MoveLock.Val == 0 )
      pTaskCtrl->pUKT->NumOfMovableTasks++;
    }
  }

/*------------------------------*/

// Since load balancing is implemented only this function should be used to 
// enqueue requests to the 'UToU-queue'.
VOID sql74k_UToU_enqu_and_wake ( PUKT_CTRL_REC   pFromUKT,
                                 PTASK_CTRL_REC  pFromTaskCtrl,
                                 PUKT_CTRL_REC   pRemoteUKTCtrl,
                                 PTASK_CTRL_REC  pRemoteTaskCtrl,
                                 PFNREMOTEFUNC   pFuncToExecute,
                                 ULONG           ulFuncParam )
  {
  #undef  MF__
  #define MF__ MOD__"sql74k_UToU_enqu_and_wake"

  /* If the task is move to another UKT during enqueue operation, 
     the '__os74SearchUKTtoUKT' function is forwarding this request to
     the new UKT.
   */
  sql73k_UToU_enqu ( pFromUKT, pFromTaskCtrl, pRemoteUKTCtrl, pRemoteTaskCtrl, 
                     pFuncToExecute, ulFuncParam );
  sql72k_wake_ukt ( pRemoteUKTCtrl );
  }

/*------------------------------*/

// Since load balancing is implemented only this function should be used to 
// enqueue requests to the 'UKT-queue'.
VOID sql74k_UKT_enqu_and_wake ( PUKT_CTRL_REC   pRemoteUKTCtrl,
                                PTASK_CTRL_REC  pRemoteTaskCtrl,
                                PDLQ_REC        pRequest )
  {
  #undef  MF__
  #define MF__ MOD__"sql74k_UKT_enqu_and_wake"

  /* If the task is move to another UKT during enqueue operation, 
     the '__os74SearchUKT' function is forwarding this request to
     the new UKT.
   */
  sql73k_UKT_enqu ( pRemoteUKTCtrl, pRemoteTaskCtrl, pRequest );
  sql72k_wake_ukt ( pRemoteUKTCtrl );
  }


/*
 * ========================== LOCAL FUNCTIONS =================================
 */

_INLINE VOID __os74EnquRUNQueue ( PUKT_CTRL_REC    pUKT,
                                  PTASK_CTRL_REC   pTask,
                                  PTASK_CTRL_REC   pFromTask,
                                  PDLQ_REC         pReq,
                                  ULONG            ulBasePrio ) 
  {
  #undef  MF__
  #define MF__ MOD__"__os74EnquRUNQueue"
  DBGIN;

  if ( pUKT != pTask->pUKT )
    { DBG3 (( MF__, "T%d not in this UKT ", pTask->ulTaskIndex)); 
      ABORT(); 
    } 

  pTask->QueLocation                              = TASK_IS_IN_RUN_QUEUE ; 
  pTask->ulDynPrio                                = ulBasePrio + pTask->PrioFlag * PRIO_FACTOR ; 
  pTask->TaskStateStat.runqueueEnqueueTime        = RTESys_MicroSecTimer();
  pUKT->RUNQue[pUKT->ulRUNQueueLen].pTaskCtrl     = pTask; 
  pUKT->RUNQue[pUKT->ulRUNQueueLen].pFromTaskCtrl = pFromTask; 
  pUKT->RUNQue[pUKT->ulRUNQueueLen].pRequest      = pReq;
  PRINT_ENQU(pTask, pFromTask, pReq) ;
  pUKT->ulRUNQueueLen++ ;


  DBG3 (( MF__, "T%d (REQ: %d) added request type %u, len %d",
                 pTask->ulTaskIndex,
                 pFromTask ? pFromTask->ulTaskIndex : 00, 
                 pReq      ?  pReq->ulReqType       : 00,
                 pUKT->ulRUNQueueLen)); 

  DBGOUT;
  return;
  }

/*------------------------------*/

_INLINE VOID __os74SearchRUN ( PUKT_CTRL_REC    pUKT,
                               PTASK_CTRL_REC   pLastRunningTaskCtrl,
                               PPTASK_CTRL_REC  ppCTask )
  {
  #undef  MF__
  #define MF__ MOD__"__os74SearchRUN"
  ULONG                         uldx, ulRunQueueLen;
  PUKT_RUN_QUEUE_REC            pRUNQue;
  APIRET                        rc = NO_ERROR;

  DBGIN;

  pRUNQue = pUKT->RUNQue;

  if ( (ulRunQueueLen = pUKT->ulRUNQueueLen) > 0 )
    { 
    int             RunIndex        = 0;
    PTASK_CTRL_REC  HighestPrioTask;
    PTASK_CTRL_REC  pTempTaskCtrl, pMoveTask = NULL;

    if (( pUKT->pMoveTaskToUKT != NULL ) && ( pUKT->NumOfMovableTasks != 0 ))
      {
      SAPDB_UInt8  MaxRunnableMicroSeconds = 0;
      SAPDB_UInt8  TaskMaxRunnableMicroSeconds;
      SAPDB_UInt2  PrevTimeVar             = PREV_TIME_VAR(pUKT->CurrTimeVar);

      for ( uldx = 0; uldx < ulRunQueueLen; uldx++ )
        {
        pTempTaskCtrl               = pRUNQue[uldx].pTaskCtrl;
        TaskMaxRunnableMicroSeconds = pTempTaskCtrl->MaxRunnableMicroSeconds[PrevTimeVar];  

        if (( pTempTaskCtrl->MoveLock.Val == 0 ) && ( pTempTaskCtrl != pLastRunningTaskCtrl ))
          {
          if ( pUKT->StopWaitForBestFitTaskAt > kgs.ulCurrTime )
          { // we are searching for the UKTs task with maximum runnable time 
            if ( TaskMaxRunnableMicroSeconds == pUKT->MaxRunnableMicroSeconds[PrevTimeVar] )
              {
              pMoveTask = pTempTaskCtrl;
              break;
              }
          }
          else if (( MaxRunnableMicroSeconds                                    < TaskMaxRunnableMicroSeconds ) &&
                   ( pUKT->pMoveTaskToUKT->MaxRunnableMicroSeconds[PrevTimeVar] < TaskMaxRunnableMicroSeconds ))
            {
            pMoveTask                = pTempTaskCtrl;
            MaxRunnableMicroSeconds  = TaskMaxRunnableMicroSeconds;
            }
          }
        }
      }

    for ( uldx = 0, pUKT->ulImmediateDispatch = 0, HighestPrioTask = pRUNQue[0].pTaskCtrl; 
          uldx < ulRunQueueLen; 
          uldx++ )
      { 
      PDLQ_REC        pTempRequest;

      pTempTaskCtrl = pRUNQue[uldx].pTaskCtrl;
      pTempRequest  = pRUNQue[uldx].pRequest;

      if ( pTempTaskCtrl == pMoveTask )
        {
        pTempTaskCtrl->QueLocation    = TASK_IS_IN_NON_QUEUE;
        pTempTaskCtrl->ulDynPrio      = 0;

        __os74MoveTask( pTempTaskCtrl, pTempRequest );

        if ( (pUKT->ulRUNQueueLen = --ulRunQueueLen) )
          {
            if ( ulRunQueueLen > uldx )
            {
              if ( uldx == 0 )
                HighestPrioTask = pRUNQue[ulRunQueueLen].pTaskCtrl;

              pRUNQue[uldx--] = pRUNQue [ulRunQueueLen];
            }
            else
            {
              pTempTaskCtrl = pRUNQue[--uldx].pTaskCtrl;
              pTempRequest  = pRUNQue[uldx].pRequest;
            }
            continue;
          }
        else
          {
          *ppCTask = NULL;
          DBGOUT;
          return;
          }
        }
      
      pTempTaskCtrl->ulDynPrio++;

      if ( pTempTaskCtrl->PrioFlag ) 
        pUKT->ulImmediateDispatch++;

      if ( HighestPrioTask == pTempTaskCtrl )  // More than one queue element for the same task found?
        {
        if ( REQ_RESCHEDULE_EO00 == pRUNQue[uldx].pRequest->ulReqType ) // Yield request?
          {   // We have use the yield element first because the task 
              // is waiting for the yield request first.
          HighestPrioTask = pTempTaskCtrl;
          RunIndex        = uldx;
          }
        }
      else if ( HighestPrioTask->ulDynPrio < pTempTaskCtrl->ulDynPrio ) 
        { 
        HighestPrioTask = pTempTaskCtrl;
        RunIndex        = uldx;
        }
      }

    HighestPrioTask->QueLocation = TASK_IS_IN_NON_QUEUE;
    HighestPrioTask->ulDynPrio   = 0;

    if ( HighestPrioTask->PrioFlag ) pUKT->ulImmediateDispatch--;

    *ppCTask       = HighestPrioTask ;
    pUKT->pCurrReq = pRUNQue [ RunIndex ].pRequest;

    if ( (pUKT->ulRUNQueueLen = --ulRunQueueLen) )
      pRUNQue [ RunIndex ] = pRUNQue [ ulRunQueueLen ];
    }
  else
    *ppCTask = NULL;

  DBGOUT;
  return;
  }

/*------------------------------*/

_INLINE VOID __os74SearchUKTtoUKT ( PUKT_CTRL_REC    pUKT,
                                    PPTASK_CTRL_REC  ppCTask )
  {
  #undef  MF__
  #define MF__ MOD__"__os74SearchUKTtoUKT"
  PUKT_TO_UKT_QUEUE_REC         pUToUQueElem;
  PUKT_TO_UKT_QUEUE_HEAD_REC    pUToUQueHead;
  LONG                          i;
  bool                          fTaskFound;
  PFNREMOTEFUNC                 pSvFuncToExecute;

  DBGIN;

  // -- they are only of interest when more than one UKT is active
  for ( i = kgs.ulNumOfUKTs - 1; i >= 0; i-- )
    {
    do
      {
      fTaskFound = FALSE ;

      if ( i == (LONG)pUKT->ulUKTIndex - 1 )
        continue;

      // --- 'pUToUQueHead' is the pointer to the indexed queue head.
      pUToUQueHead = &pUKT->pUToUQueHeads[ i ];

      // --- 'pUToUQueElem' is a pointer to the first queue element.
      while ( (*ppCTask = pUToUQueHead->pWork->pTaskCtrl) != NULL )
        {
        bool   fLoopEnd ;
        ULONG  ulLoopCnt = 0 ;

        RTESys_ReadMemoryBarrier();

        pUToUQueElem     = pUToUQueHead->pWork;

        do
          {
          if (( ((pSvFuncToExecute = pUToUQueElem->pFuncToExecute) == sql74k_remote_func_error ) ||
                 pUToUQueElem->pFromTaskCtrl == NULL ))
            { 
            MSGD(( ERR_REMOTEFUNC_NOT_SET, (*ppCTask)->ulTaskIndex, pUToUQueElem->ulFuncParam )) ;    
            fLoopEnd = ++ulLoopCnt == 10 ;
            SLEEP(3000) ;
            }
          else
            fLoopEnd = TRUE ;
          }
        while ( !fLoopEnd ) ;

        /*
         *  Execute the request
         */
        IGNORE_SOME_REQUESTS_AT_SYSTEM_END( *ppCTask, return );

        if ( pUKT != (*ppCTask)->pUKT )
        {
          // The load balancing has moved the task to another UKT during
          // 'UKTtoUKT' enqueue operation. Now we forward this request..
          sql74k_UToU_enqu_and_wake ( pUKT, pUToUQueElem->pFromTaskCtrl,
                                      (*ppCTask)->pUKT, (*ppCTask),
                                      pSvFuncToExecute, pUToUQueElem->ulFuncParam );
          *ppCTask = NULL;
        } 
        else
        {
          pSvFuncToExecute( ppCTask, pUToUQueElem->pFromTaskCtrl, 
                            &pUKT->pCurrReq, pUToUQueElem->ulFuncParam ); 
        }

        // ---  Dequeue the request
        pUToUQueElem->pFuncToExecute = sql74k_remote_func_error ;
        pUToUQueElem->pTaskCtrl      = NULL;
        pUToUQueHead->pWork          = pUToUQueElem->pNextElem;

        // ---  On behalf of the request a task could become runnable
        if ( *ppCTask != NULL )
          {
          fTaskFound = TRUE;

		  if ( pUKT->pCurrReq )
		    pUKT->pCurrReq->pFromTaskCtrl = pUToUQueElem->pFromTaskCtrl ;

          DBG5 (( MF__, "[T:0x%03u] pUKT->pCurrReq 0x%x, (type %u) <UKT to UKT>",
                  (*ppCTask)->ulTaskIndex, pUKT->pCurrReq,
                  pUKT->pCurrReq->ulReqType ));
          __os74EnquRUNQueue( pUKT, (*ppCTask), pUToUQueElem->pFromTaskCtrl,
                                  pUKT->pCurrReq, BASE_PRIO_U2U ) ;

          }
        }
      }
    while ( fTaskFound );
    }

  DBGOUT;
  return;
  }

/*------------------------------*/

_INLINE VOID __os74SearchUKT ( PUKT_CTRL_REC    pUKT,
                               PPTASK_CTRL_REC  ppCTask )
  {
  #undef  MF__
  #define MF__ MOD__"__os74SearchUKT"
  UKT_QUEUE_HEAD_REC            *pUKTQue;
  PDLQ_REC                      pCurrReq;
  APIRET                        rc         = NO_ERROR;
  ULONG                         ulBasePrio = BASE_PRIO_UKT;

  DBGIN;

  pUKTQue = &pUKT->UKTQue;

  if ( pUKTQue->pLastUsedElem != NULL )
    {
    while ( (pUKT->pCurrReq = pUKTQue->pLastUsedElem->pRequest) != NULL )
      {
      RTESys_ReadMemoryBarrier();

      // --- dequeue the request
      pUKTQue->pLastUsedElem->pRequest = NULL;
      pUKTQue->pLastUsedElem           = pUKTQue->pLastUsedElem->pNextElem;
      *ppCTask                         = pUKT->pCurrReq->pTaskCtrl;
      pCurrReq                         = pUKT->pCurrReq;

      if ( *ppCTask ) 
        { // since REQ_NEW_MOVE_TASK_MEAS_INTERVAL_EO00 and REQ_MOVE_TASK_EO00 no task might be specified
        IGNORE_SOME_REQUESTS_AT_SYSTEM_END( *ppCTask, return );
        (*ppCTask)->QueLocation = TASK_IS_IN_NON_QUEUE;

        if ( pUKT != (*ppCTask)->pUKT )
          {
          // The load balancing has moved the task to another UKT during
          // 'UKT' enqueue operation. Now we forward this request..
          sql74k_UKT_enqu_and_wake ( (*ppCTask)->pUKT, *ppCTask, pCurrReq );
          *ppCTask = NULL;
          continue;
          } 
        }

      switch ( pCurrReq->ulReqType )
        {
        case REQ_INITOK:
          // --- task is not a ukts task list
          if (( (*ppCTask)->pNextInTaskList      == NULL ) && 
              ( (*ppCTask)->pPrevInTaskList      == NULL ) &&
              ( pUKT->TaskList.pFirstInTaskList != (*ppCTask) ))
          { 
            // integrate task into UKTs task chain!
            sql73k_tlist_enque_task_nolock ( &pUKT->TaskList, *ppCTask ); 
          }

          // - don't release the freelist element here!
          break;

        case REQ_REMOVE_TASK_FROM_UKT:
          sql73k_tlist_dequ_task_nolock ( &pUKT->TaskList, (*ppCTask) );
          break;

        case REQ_CONNECT:             // - connect request ?

          if ( (*ppCTask)->TaskState != TSK_CONNECTWAIT )
          {
              // - the request will be evaluated by 'vconnect' later on.
              sql73k_DLQ_enqu_nolock (  &(*ppCTask)->DLQ_ConnReq, pCurrReq );

            // - don't leave the dispatcher if task is not waiting for a connection
            *ppCTask = NULL;
          }

          // - don't release the freelist element here!
          break;

        case REQ_CONNECT_RC:            // - RC connect request ?

          // - the request will be evaluated by 'vnreceive'.
          sql73k_DLQ_enqu_nolock (  &(*ppCTask)->DLQ_ConnReq, pCurrReq );

          //
          // - don't leave the dispatcher if task
          //   is not ready to receive a connection
          //
          if ( (*ppCTask)->TaskState != TSK_VNRECEIVE )
            *ppCTask = NULL;

          // - don't release the freelist element here!
          break;

             // --- (vnshutdown) reply request?
        case REQ_VNSHUTDOWN_REPLY:
          RELEASE_FREELIST_ELEM ( pCurrReq );
          break;

             // --- (shutdown) resume request for tracewriter?
        case REQ_SHUTDOWN_RESUME_TW:
        case REQ_RESUME_TW_EO00:
          RELEASE_FREELIST_ELEM ( pCurrReq );

          // --- tracewriter suspended and not already triggered? */
//          if ( kgs.pTW->TaskState == TSK_VSUSPEND && kgs.pTW->lResumeCount  = 0)//Trace_Flush (kgs.pTW->ulTaskIndex))
            if ( kgs.pTW->TaskState == TSK_VSUSPEND && Trace_Flush (kgs.pTW->ulTaskIndex))
            {
            // --- resume tracewriter by 'REQ_VRESUME' and 'SpecDLQElem1'
            pUKT->pCurrReq            = &kgs.pTW->SpecDLQElem1;
            pUKT->pCurrReq->ulReqType = REQ_VRESUME;
            kgs.pTW->lResumeCount  = 0;
            ++kgs.pTW->totalResumerCount;
            }
          else
            *ppCTask = NULL;

          break;

        case REQ_FINISH_SV:
          RELEASE_FREELIST_ELEM ( pCurrReq );

          sql51k_finish ();

          MSGD (( ERR_TASK_RETURNED ));   // --- we should never return here
          ABORT();
          break;

//        case REQ_VSTOP:    // --- called by vcontinue to wake an EventTask
//          break;

        case REQ_DEBUG_TASK:
#         if defined ( ALLOW_TASK_DEBUG_REQUESTS )
           if ( (*ppCTask)->fDebugTask == FALSE )
           {
             (*ppCTask)->fDebugTask = TRUE;
             ulBasePrio = (UINT)-1; // - maximum priority
           }
           else
           {
            RELEASE_FREELIST_ELEM ( pCurrReq );
            *ppCTask = NULL;     // - request already set, don't enqueue into RUNQueue
           }
#         else
           RELEASE_FREELIST_ELEM ( pCurrReq );
           *ppCTask = NULL;     // - request not allowed, don't leave the dispatcher
#         endif

          break;

        case REQ_INSERT_MOVING_TASK_E000:
          MSGD(( INFO_TASK_MOVE_REQUEST_REC, (*ppCTask)->ulTaskIndex ));

          // integrate task into UKTs task chain!
          sql73k_tlist_enque_task_nolock ( &pUKT->TaskList, *ppCTask );
          sql74k_alter_task_cnt( *ppCTask, ADD_ALL_COUNTER );

          if ( (*ppCTask)->PrioFlag ) pUKT->ulImmediateDispatch++;

          pCurrReq->ulReqType    = pCurrReq->ulOrgReqType;
          pCurrReq->ulOrgReqType = 0;
          break;

        case REQ_NEW_MOVE_TASK_MEAS_INTERVAL_EO00:
          // --- skip old requests
          if ( pCurrReq->ReqArgs.NewTaskMoveMeasRequest.TaskMoveIntervalStartTime ==
               kgs.TaskMoveIntervalStartTimes[kgs.CurrTimeVar] )
          {
            tos00k_DlqNewTaskMoveMeasReqArgs *pReqArg;
            ULONG                             uldx, ulRunQueueLen = pUKT->ulRUNQueueLen;
            SAPDB_UInt8                       timeNow = RTESys_MicroSecTimer();
            SAPDB_UInt8                       RunnableMicroSeconds;

            for ( uldx = 0; uldx < ulRunQueueLen; uldx++ )
            {
                PTASK_CTRL_REC  pTempTaskCtrl = pUKT->RUNQue[uldx].pTaskCtrl;

                // long term move lock set?
                if ( pTempTaskCtrl->MoveLock.Type.LongTerm == 0 ) 
                    continue;

                RunnableMicroSeconds = timeNow - pTempTaskCtrl->TaskStateStat.runqueueEnqueueTime;

                // accumulate the tasks time waititng in the run queue to be scheduled
                pTempTaskCtrl->RunnableMicroSeconds[pUKT->CurrTimeVar] += RunnableMicroSeconds;

                // Has the tasks a new runnable time maximum?
                if ( pTempTaskCtrl->MaxRunnableMicroSeconds[pUKT->CurrTimeVar] < RunnableMicroSeconds )
                    pTempTaskCtrl->MaxRunnableMicroSeconds[pUKT->CurrTimeVar] = RunnableMicroSeconds;

                // set the UKTs runnable time values
                pUKT->RunnableMicroSeconds[pUKT->CurrTimeVar] += RunnableMicroSeconds;

                if ( pUKT->MaxRunnableMicroSeconds[pUKT->CurrTimeVar] < RunnableMicroSeconds )
                    pUKT->MaxRunnableMicroSeconds[pUKT->CurrTimeVar] = RunnableMicroSeconds;
            }

            pReqArg = &pCurrReq->ReqArgs.NewTaskMoveMeasRequest;

            pUKT->CurrTimeVar                                 = pReqArg->TimeVar;
            pUKT->TaskMoveIntervalStartTime                   = pReqArg->TaskMoveIntervalStartTime;
            pUKT->UKTSleepTimeMicroSeconds[pUKT->CurrTimeVar] = 0;
            pUKT->RunnableMicroSeconds[pUKT->CurrTimeVar]     = 0;
            pUKT->MaxRunnableMicroSeconds[pUKT->CurrTimeVar]  = 0;
            pUKT->pMoveTaskToUKT                              = NULL; // drop old move task requests
          }

          RELEASE_FREELIST_ELEM ( pCurrReq );
          *ppCTask = NULL;     // - don't leave the dispatcher
          break;

        case REQ_MOVE_TASK_EO00:
          // --- skip old requests
          if ( pCurrReq->ReqArgs.MoveTaskRequest.TaskMoveIntervalStartTime ==
               kgs.TaskMoveIntervalStartTimes[kgs.CurrTimeVar] )
          {
            tos00k_DlqMoveTaskReqArgs *pReqArg = &pCurrReq->ReqArgs.MoveTaskRequest;

            pUKT->StopWaitForBestFitTaskAt   = pReqArg->StopWaitForBestFitTaskAt;
            pUKT->pMoveTaskToUKT             = pReqArg->pMoveTaskToUKT;
          }

          RELEASE_FREELIST_ELEM ( pCurrReq );
          *ppCTask = NULL;     // - don't leave the dispatcher
          break;


        default:
          break;
        }

      if ( *ppCTask != NULL )
        {
        __os74EnquRUNQueue( pUKT, (*ppCTask), NULL, pUKT->pCurrReq, ulBasePrio );

        DBG5 (( MF__, "[T:0x%03u] pCurrReq 0x%x, (type %u) <UKT>",
                (*ppCTask)->ulTaskIndex, pCurrReq, pCurrReq->ulReqType ));
        }
      }
    }


  DBGOUT;
  return;
  }

/*------------------------------*/

_INLINE VOID __os74SearchCOM ( PUKT_CTRL_REC    pUKT,
                               PPTASK_CTRL_REC  ppCTask,
                               tsp00_Longuint   *pulCurrTime,
                               tsp00_Longuint   *pulNewTimeOut )
  {
  #undef  MF__
  #define MF__ MOD__"__os74SearchCOM"
  PPTASK_CTRL_REC                 ppTmpTask;
  tsp00_Longuint                  ulMinTimeOut;

  DBGIN;

  *pulNewTimeOut = MAXTIMEVALUE;     // --- If no COM waiting,
  ulMinTimeOut   = MAXTIMEVALUE;     //     timeout is indefinite

  if ( pUKT->pFirstInCOMQue )
    {
    *ppCTask = NULL;

    switch ( *kgs.pDBState )
      {
      case SERVER_STARTING    :
      case SERVER_COLD        :
      case SERVER_STANDBY_EO00:
      case SERVER_WARM        :
              *pulCurrTime = kgs.ulCurrTime;
              break;
      case SERVER_SHUTDOWN    :
      default :
              *pulCurrTime = MAXTIMEVALUE;    // --- force timeout break;
              break;
      }

    DBG3 (( MF__, "*pulCurrTime = %d ", *pulCurrTime ));

    // ---  Find first element in COM queue which waits for
    //      for command or had a timeout
    ppTmpTask = &pUKT->pFirstInCOMQue;
    while ( *ppTmpTask )
      {
      DBG3 (( MF__, "Checking task [T:0x%03u]", (*ppTmpTask)->ulTaskIndex ));

      //
      // --- task flagged?
      //
      if ( kgs.pulCommFlags[(*ppTmpTask)->ulCommFlagNo] != 0 )
        {
        DBG3 (( MF__, "COM [T:0x%03u]", (*ppTmpTask)->ulTaskIndex ));

        // --- reset communication flag
        kgs.pulCommFlags[(*ppTmpTask)->ulCommFlagNo] = 0;

        // --- set new task
        (*ppCTask)                 = *ppTmpTask;

        // --- remove task from queue
        *ppTmpTask                 = (*ppCTask)->pNextInCOMQue;
        (*ppCTask)->pNextInCOMQue  = NULL;
        pUKT->ulActInComQueue--;

        IGNORE_SOME_REQUESTS_AT_SYSTEM_END( *ppCTask, return );

        // remove move lock, lock has been set by vreply
        sql74k_long_term_move_lock( (*ppCTask), WAITING_FOR_NEW_COMMAND, false );

        (*ppCTask)->SpecDLQElem2.pFromTaskCtrl = NULL;
        (*ppCTask)->SpecDLQElem2.ulReqType     = REQ_NEW_COMMAND;
        __os74EnquRUNQueue( pUKT, (*ppCTask), NULL, &(*ppCTask)->SpecDLQElem2, BASE_PRIO_COM) ;
        }
      else
      //
      // --- timeout found ?
      //
      if ((  (*ppTmpTask)->ulCOMTimeOut <= *pulCurrTime ) &&
          (  (*ppTmpTask)->TaskType     != TT_EV        ) &&
          (( (*ppTmpTask)->TaskType     != TT_UT ) ||
           ( *kgs.pDBState          != SERVER_COLD )))
        {
        DBG3 (( MF__, "Timeout [T:0x%03u] since %d", (*ppTmpTask)->ulTaskIndex,
                      (*ppTmpTask)->ulCOMTimeOut ))

        // --- set the timeout flag
        (*ppTmpTask)->fTimeOut  = TRUE;

        DBG3 (( MF__, "COM [T:0x%03u]", (*ppTmpTask)->ulTaskIndex ));

        // --- reset communication flag
        kgs.pulCommFlags[(*ppTmpTask)->ulCommFlagNo] = 0;

        // --- set new task
        (*ppCTask)                 = *ppTmpTask;

        // --- remove task from queue
        *ppTmpTask                 = (*ppCTask)->pNextInCOMQue;
        (*ppCTask)->pNextInCOMQue  = NULL;
        pUKT->ulActInComQueue--;

        IGNORE_SOME_REQUESTS_AT_SYSTEM_END( *ppCTask, return );

        // remove move lock, lock has been set by vreply
        sql74k_long_term_move_lock( (*ppCTask), WAITING_FOR_NEW_COMMAND, false );

        (*ppCTask)->SpecDLQElem2.pFromTaskCtrl = NULL;
        (*ppCTask)->SpecDLQElem2.ulReqType     = REQ_NEW_COMMAND;
        __os74EnquRUNQueue( pUKT, (*ppCTask), NULL, &(*ppCTask)->SpecDLQElem2, BASE_PRIO_COM) ;
        }
      else
      //
      // --- caclulate the minimum timout value
      //
        {
        if (( (*ppTmpTask)->ulCOMTimeOut < ulMinTimeOut ) &&
            (( (*ppTmpTask)->TaskType != TT_UT       ) ||
             ( *kgs.pDBState   != SERVER_COLD )))
          {
          ulMinTimeOut = (*ppTmpTask)->ulCOMTimeOut;
          DBG3 (( MF__, "Reducing timeout to %d", ulMinTimeOut ));
          }

        ppTmpTask = &(*ppTmpTask)->pNextInCOMQue;
        }
      }

    *pulNewTimeOut = ulMinTimeOut;

    DBG3 (( MF__, "New timeout %d", *pulNewTimeOut ));
    }

  DBGOUT
  return;
  }

/*------------------------------*/

static VOID os74kTerminationCleanup ( PUKT_CTRL_REC  pUKT )
  {
  #undef  MF__
  #define MF__ MOD__"os74kTerminationCleanup"

  DBGIN;
  
  /*
  *  Release all user tasks.
  */
  for ( pUKT->pCTask = pUKT->TaskList.pFirstInTaskList; 
        pUKT->pCTask;
        pUKT->pCTask = pUKT->pCTask->pNextInTaskList )
    {
    switch ( pUKT->pCTask->TaskType )
      {
      case TT_UT:
      case TT_EV:
      case TT_US:
        // --- cleanup communication
        sql53k_comm_termination_cleanup ( pUKT->pCTask );
        break;
      }
    }

  if ( XPARAM(showMaxStackUse) )
    {
    for ( pUKT->pCTask = pUKT->TaskList.pFirstInTaskList; 
          pUKT->pCTask;
          pUKT->pCTask = pUKT->pCTask->pNextInTaskList )
      {
      /* Only active tasks are dumped */
      if ( TSK_INACTIVE != pUKT->pCTask->TaskState )
        vsShowMaxStackUse( pUKT->pCTask->ulTaskIndex, eo92GetTaskTypeName(pUKT->pCTask->TaskType) );
      }
    }


  /*
   *  All threads not containing the tracewriter
   *  should exit as immediate as possible.
   */
  if ( kgs.pTW->pUKT != pUKT )
    {
    // --- set UKT state to 'UKT_TERMINATED' - this should be done before
    //     entering 'shutdown_free_regions'
    pUKT->ThrdCtrlHeader.ThrdState = UKT_TERMINATED;

    sql55k_free_regions ( pUKT );

    for ( pUKT->pCTask = pUKT->TaskList.pFirstInTaskList; pUKT->pCTask;
          pUKT->pCTask = pUKT->pCTask->pNextInTaskList )
      {
      pUKT->pCTask->TaskState = TSK_TERMINATED;
      }

    #if !defined(_WIN32)
     UNGUARD_EXCEPTION(pUKT->pExceptionRecord);
    #endif

    EXITTHREAD( 0, pUKT->ThrdCtrlHeader.hThrd );
    }
  else
    sql55k_free_regions ( pUKT );

  DBGOUT;
  return;
  }

/*------------------------------*/

_INLINE VOID __os74MoveTask ( PTASK_CTRL_REC   pCTask,
                              PDLQ_REC         pRequest )
  {
  #undef  MF__
  #define MF__ MOD__"__os74MoveTask"
  PUKT_CTRL_REC    pUKT       = pCTask->pUKT;
  SAPDB_UInt2      Entry;
  SAPDB_UInt2      TimeVar;

  // alter move task static entry
  //
  WAIT_UNTIL_ALONE(&kgs.LastTaskMoves.lExclusive);
  Entry                       = kgs.LastTaskMoves.CurrEntry;
  kgs.LastTaskMoves.CurrEntry = NEXT_ENTRY( Entry, NUM_OF_TASK_MOVE_STAT_RECS);
  CLEARLOCK(&kgs.LastTaskMoves.lExclusive);

  TimeVar = PREV_TIME_VAR(pUKT->CurrTimeVar);

  kgs.LastTaskMoves.Entries[Entry].MoveTime                    = kgs.ulCurrTime;
  kgs.LastTaskMoves.Entries[Entry].pTaskCtrl                   = pCTask;
  kgs.LastTaskMoves.Entries[Entry].TaskMaxRunnableMicroSeconds = pCTask->MaxRunnableMicroSeconds[TimeVar];
  kgs.LastTaskMoves.Entries[Entry].pSrcUKT                     = pUKT;
  kgs.LastTaskMoves.Entries[Entry].SrcMaxRunnableMicroSeconds  = pUKT->MaxRunnableMicroSeconds[TimeVar];
  kgs.LastTaskMoves.Entries[Entry].pDstUKT                     = pUKT->pMoveTaskToUKT;
  kgs.LastTaskMoves.Entries[Entry].DstMaxRunnableMicroSeconds  = pUKT->pMoveTaskToUKT->MaxRunnableMicroSeconds[TimeVar];

  // --- remove this task from task list
  sql73k_tlist_dequ_task_nolock ( &pUKT->TaskList, pCTask );

  kgs.TaskMoved = true;

  MSGD(( INFO_TASK_MOVE_REQUEST_TO, pCTask->ulTaskIndex, pCTask->pUKT->ulUKTIndex,
         pUKT->pMoveTaskToUKT->ulUKTIndex ));

  sql74k_alter_task_cnt( pCTask, SUB_ALL_COUNTER );

  pCTask->pUKT                    = pUKT->pMoveTaskToUKT;
  pUKT->pMoveTaskToUKT            = NULL;
  pUKT->StopWaitForBestFitTaskAt = 0;

  pRequest->ulOrgReqType = pRequest->ulReqType;
  pRequest->ulReqType    = REQ_INSERT_MOVING_TASK_E000;

  sql74k_UKT_enqu_and_wake ( pCTask->pUKT, pCTask, pRequest );
  }

/*------------------------------*/

void __os74DoEnterDispatcherTiming( PUKT_CTRL_REC   pUKT, 
                                    PTASK_CTRL_REC  pCurrTaskCtrl )
{
  SAPDB_UInt8 timeNow = RTESys_MicroSecTimer();

  if ( pCurrTaskCtrl->TimeCollectionEnabled )
  {
    if ( EO52_NO_RESET_PENDING != pCurrTaskCtrl->TaskStatRecResetPending )
    {
      memset( &(pCurrTaskCtrl->TaskStateStat), 0, sizeof(teo52_TaskStateStatisticRec) );

      if ( EO52_RESET_TASK_FULL_PENDING == pCurrTaskCtrl->TaskStatRecResetPending )
      {
        memset ( &pCurrTaskCtrl->QueStat, 0, sizeof ( teo52_TaskQueueStatistic ) );
        pCurrTaskCtrl->QueueStatRecResetPending = false;

        memset ( &pCurrTaskCtrl->PrioStat, 0, sizeof ( teo52_TaskPrioStatistic ) );

        pCurrTaskCtrl->ulDispatcherCalls = 0;
        pCurrTaskCtrl->ulBegExclCalls    = 0;
        pCurrTaskCtrl->ulSelfSuspCount   = 0;
      }
      pCurrTaskCtrl->TaskStatRecResetPending = EO52_NO_RESET_PENDING;
    }

    if ( pUKT->SleepStatRecResetPending )
    {
      memset(&pUKT->UKTRunningStat, 0, sizeof(teo52_AbsoluteTime));
      memset(&pUKT->UKTIOWaitStat, 0, sizeof(teo52_AbsoluteTime));
      pUKT->RunningStateEnterMicroSeconds    = 0;
      pUKT->IdleTimeMeasureBeginMicroseconds = timeNow;
      pUKT->SleepStatRecResetPending         = false;
    }
    else if ( 0 == pUKT->IdleTimeMeasureBeginMicroseconds )
    {
      pUKT->IdleTimeMeasureBeginMicroseconds = timeNow;
    }

    if ( pCurrTaskCtrl->QueueStatRecResetPending )
    {
      memset ( &pCurrTaskCtrl->QueStat, 0,
        sizeof ( teo52_TaskQueueStatistic ) );
      pCurrTaskCtrl->QueueStatRecResetPending = false;
    }
  }

  if ( TASK_IS_IN_RUN_QUEUE == pCurrTaskCtrl->QueLocation )
  {
    /* if self dispatching, reset runqueueEnqueueTime */
    /* to prevent negaitiv differenz to dispatcherEnterTime */
    pCurrTaskCtrl->TaskStateStat.runqueueEnqueueTime = timeNow;
  }
  pCurrTaskCtrl->TaskStateStat.dispatcherEnterTime = timeNow;
  pCurrTaskCtrl->TimeCollectionEnabled             = kgs.fTimeMeasure;

  if ( pCurrTaskCtrl->TaskStateStat.dispatcherLeaveTime )
    pUKT->UKTRunTimeMicroSeconds += timeNow - pCurrTaskCtrl->TaskStateStat.dispatcherLeaveTime;
}

/*------------------------------*/

void __os74DoLeaveDispatcherTiming( PTASK_CTRL_REC pCurrTaskCtrl )
{
  SAPDB_UInt8     timeNow = RTESys_MicroSecTimer();

  pCurrTaskCtrl->TaskStateStat.dispatcherLeaveTime = timeNow;

  if ( pCurrTaskCtrl->TaskStateStat.dispatcherEnterTime 
       > pCurrTaskCtrl->TaskStateStat.dispatcherLeaveTime )
  {
    MSGD (( ERR_INTERNAL_MICRO_TIMER_FAILED_I64,
            "Enter", pCurrTaskCtrl->TaskStateStat.dispatcherEnterTime, 
            "Leave", pCurrTaskCtrl->TaskStateStat.dispatcherLeaveTime ));
    // System clock might be changed, Correct this leap!!
    pCurrTaskCtrl->TaskStateStat.dispatcherEnterTime = 
        pCurrTaskCtrl->TaskStateStat.dispatcherLeaveTime;
  }

  if ( pCurrTaskCtrl->TaskStateStat.runqueueEnqueueTime )
  {
    SAPDB_UInt8     RunnableMicroSeconds;
    PUKT_CTRL_REC   pUKT           = pCurrTaskCtrl->pUKT;
    SAPDB_UInt2     CurrUKTTimeVar = pUKT->CurrTimeVar;

    if ( pCurrTaskCtrl->TaskStateStat.runqueueEnqueueTime
         > pCurrTaskCtrl->TaskStateStat.dispatcherLeaveTime )
    {
      MSGD (( ERR_INTERNAL_MICRO_TIMER_FAILED_I64,
              "Enqueue", pCurrTaskCtrl->TaskStateStat.runqueueEnqueueTime, 
              "Leave", pCurrTaskCtrl->TaskStateStat.dispatcherLeaveTime ));
      // System clock might be changed, Correct this leap!!
      pCurrTaskCtrl->TaskStateStat.runqueueEnqueueTime = 
          pCurrTaskCtrl->TaskStateStat.dispatcherLeaveTime;
    }

    /* PTS 1118094 problem with several requests pending... */
    if ( pCurrTaskCtrl->TaskStateStat.dispatcherEnterTime 
         > pCurrTaskCtrl->TaskStateStat.runqueueEnqueueTime )
    {
        pCurrTaskCtrl->TaskStateStat.runqueueEnqueueTime = pCurrTaskCtrl->TaskStateStat.dispatcherEnterTime;
    }

    RunnableMicroSeconds = timeNow - pCurrTaskCtrl->TaskStateStat.runqueueEnqueueTime;

    if ( pCurrTaskCtrl->LastTimeVar != CurrUKTTimeVar )
    { // since the last runninig state the counter variable has changed!

      // set the Tasks runnable time values
      pCurrTaskCtrl->RunnableMicroSeconds[CurrUKTTimeVar]    = RunnableMicroSeconds;
      pCurrTaskCtrl->MaxRunnableMicroSeconds[CurrUKTTimeVar] = RunnableMicroSeconds;
      pCurrTaskCtrl->LastTimeVar                             = CurrUKTTimeVar;
    }
    else
    {
      // accumulate the tasks time waititng in the run queue to be scheduled
      pCurrTaskCtrl->RunnableMicroSeconds[CurrUKTTimeVar] += RunnableMicroSeconds;

      // Has the tasks a new runnable time maximum?
      if ( pCurrTaskCtrl->MaxRunnableMicroSeconds[CurrUKTTimeVar] < RunnableMicroSeconds )
        pCurrTaskCtrl->MaxRunnableMicroSeconds[CurrUKTTimeVar] = RunnableMicroSeconds;
    }

    // set the UKTs runnable time values
    pUKT->RunnableMicroSeconds[CurrUKTTimeVar] += RunnableMicroSeconds;

    // long term move lock set?
    if ( pCurrTaskCtrl->MoveLock.Type.LongTerm == 0 ) 
    { //  - Is there a new UKTs maximum of the tasks time staying in the run queue?
      if ( pUKT->MaxRunnableMicroSeconds[CurrUKTTimeVar] < RunnableMicroSeconds )
        pUKT->MaxRunnableMicroSeconds[CurrUKTTimeVar] = RunnableMicroSeconds;
    }
  }
}

/*------------------------------*/

void __os74WaitForWakeup( PUKT_CTRL_REC pUKT, SAPDB_UInt4 ulTimeOut )
{
    APIRET                          rc;
    SAPDB_UInt8                     UKTSleepingStateEnterMicroSeconds;
    SAPDB_UInt8                     UKTSleepTimeMicroSeconds;
    SAPDB_UInt8                     UKTRunningStateEnterMicroSeconds;

    UKTSleepingStateEnterMicroSeconds = RTESys_MicroSecTimer();

    if ( pUKT->RunningStateEnterMicroSeconds )      /* if it is set, it marks the time after wakeup below... */
    {
        pUKT->UKTRunningStat.ulCount++;
        pUKT->UKTRunningStat.ulAbsMicroSeconds += (UKTSleepingStateEnterMicroSeconds - pUKT->RunningStateEnterMicroSeconds) ;
    }

    rc = sql41c_wait_event_sem (pUKT->ThrdCtrlHeader.hevSem, ulTimeOut, "UKT");
    
    UKTRunningStateEnterMicroSeconds = RTESys_MicroSecTimer();
    UKTSleepTimeMicroSeconds         = UKTRunningStateEnterMicroSeconds 
                                       - UKTSleepingStateEnterMicroSeconds;

    /* UKTIOWaitStat.ulAbsMicroSeconds only counts the micro seconds spended waiting for DeviIO */
    if ( pUKT->lWaitForDeviIO )
     {
       pUKT->UKTIOWaitStat.ulCount++;
       pUKT->UKTIOWaitStat.ulAbsMicroSeconds += UKTSleepTimeMicroSeconds;
    }

    if ((rc != NO_ERROR) && (rc != ERROR_TIMEOUT))
      ABORT();

    // --- set the UKT sleep time and the running state enter time in micro seconds.
    pUKT->UKTSleepTimeMicroSeconds[pUKT->CurrTimeVar] += UKTSleepTimeMicroSeconds;
    pUKT->RunningStateEnterMicroSeconds                = UKTRunningStateEnterMicroSeconds;
}

/*------------------------------*/

VOID __os74SendMoveMeassIntRequest()
  {
  #undef  MF__
  #define MF__ MOD__"__os74SendMoveMeassIntRequest"
  PUKT_CTRL_REC                    pTmpUKT;
  PDLQ_REC                         pRequest;
  tos00k_DlqNewTaskMoveMeasReqArgs *pReqArg;

  // - This check is needed, because of an non responding UKT leeds to an empty 
  //   'FREELIST' 
  for ( pTmpUKT =  kgs.pFirstUKTCtrl;
        pTmpUKT <= kgs.pLastUKTCtrl;
        pTmpUKT++ )
  {
      if ((pTmpUKT->DispatcherCallsDuringMesIntReq == pTmpUKT->DispatcherCalls) &&
          (pTmpUKT->ThrdCtrlHeader.ThrdState       != KT_SLEEPING ))
          return;
  }

  kgs.CurrTimeVar                                 = NEXT_TIME_VAR(kgs.CurrTimeVar);
  kgs.TaskMoveIntervalStartTimes[kgs.CurrTimeVar] = kgs.ulCurrTime;
  kgs.TaskMoveMeasIntervals++;

  for ( pTmpUKT =  kgs.pFirstUKTCtrl;
        pTmpUKT <= kgs.pLastUKTCtrl;
        pTmpUKT++ )
    {
        // --- send new measurement interval request to UKT
        pRequest                           = RESERVE_FREELIST_ELEM();
        pRequest->ulReqType                = REQ_NEW_MOVE_TASK_MEAS_INTERVAL_EO00;
        pReqArg                            = &pRequest->ReqArgs.NewTaskMoveMeasRequest;
        pReqArg->TimeVar                   = kgs.CurrTimeVar;
        pReqArg->TaskMoveIntervalStartTime = kgs.TaskMoveIntervalStartTimes[kgs.CurrTimeVar];

        // --- store to use during next interval request
        pTmpUKT->DispatcherCallsDuringMesIntReq = pTmpUKT->DispatcherCalls;

        sql73k_UKT_enqu_no_task ( pTmpUKT, pRequest );
        sql72k_wake_ukt ( pTmpUKT );
    }
  }

/*------------------------------*/

VOID __os74SendMoveRequest ( PUKT_CTRL_REC   pSrcUKT,
                             PUKT_CTRL_REC   pDstUKT,
                             SAPDB_UInt8     StopWaitForBestFitTaskAt )
  {
  #undef  MF__
  #define MF__ MOD__"__os74SendMoveRequest"
  PDLQ_REC                        pRequest;
  tos00k_DlqMoveTaskReqArgs      *pReqArg;

  // - This check is needed, because of an non responding UKT leeds to an empty 
  //   'FREELIST' 
  if ((pSrcUKT->DispatcherCallsDuringSendMoveReq == pSrcUKT->DispatcherCalls) &&
      (pSrcUKT->ThrdCtrlHeader.ThrdState         != KT_SLEEPING ))
      return;

  // --- send move task
  pRequest                           = RESERVE_FREELIST_ELEM();
  pRequest->ulReqType                = REQ_MOVE_TASK_EO00;
  pReqArg                            = &pRequest->ReqArgs.MoveTaskRequest;
  pReqArg->pMoveTaskToUKT            = pDstUKT;
  pReqArg->StopWaitForBestFitTaskAt  = StopWaitForBestFitTaskAt;
  pReqArg->TaskMoveIntervalStartTime = kgs.TaskMoveIntervalStartTimes[kgs.CurrTimeVar];

  // --- store to use during next interval request
  pSrcUKT->DispatcherCallsDuringSendMoveReq = pSrcUKT->DispatcherCalls;

  sql73k_UKT_enqu_no_task ( pSrcUKT, pRequest );
  sql72k_wake_ukt ( pSrcUKT );
  }

/*------------------------------*/

SAPDB_Bool __os74TaskMoveCheck( PUKT_CTRL_REC *ppSrcUKT, PUKT_CTRL_REC *ppDstUKT )
  {
  #undef  MF__
  #define MF__ MOD__"__os74TaskMoveCheck"
  PUKT_CTRL_REC                   pTmpUKT;
  SAPDB_UInt8                     MicroSecondsCompare;
  SAPDB_UInt2                     TimeVar, PrevTimeVar;

  TimeVar     = kgs.CurrTimeVar;
  PrevTimeVar = PREV_TIME_VAR(TimeVar);

  for ( *ppSrcUKT =  NULL, MicroSecondsCompare = 0,
        pTmpUKT =  kgs.pFirstUKTCtrl;
        pTmpUKT <= kgs.pLastUKTCtrl;
        pTmpUKT++ )
    {
    if ( pTmpUKT->MaxRunnableMicroSeconds[PrevTimeVar] == 0 ) // This task has no problem!
      continue;

    // --- the UKT has not changed its time counter variable for a long time,
    //     might be running in a tight loop
    if ((pTmpUKT->TaskMoveIntervalStartTime != kgs.TaskMoveIntervalStartTimes[PrevTimeVar]) &&
        (pTmpUKT->TaskMoveIntervalStartTime != kgs.TaskMoveIntervalStartTimes[TimeVar]))
	    {
      continue;
      }

    // - Is there at least one movable task and are threre two or more active tasks inside the UKT
    if (( pTmpUKT->ulActiveTasks > 1 ) && ( pTmpUKT->NumOfMovableTasks != 0 )) 
      {
      // --- The time between the following values is treated as equal if the
      //     difference is within a 'XPARAM(uLoadBalancingEquality)' percent range.
      switch ( TASK_MOVE_TIME_COMP( MicroSecondsCompare, 
                                    pTmpUKT->MaxRunnableMicroSeconds[PrevTimeVar], 
                                    XPARAM(uLoadBalancingEquality )))
        {
        case TASK_MOVE_TIME_COMP_GREATER:
          *ppSrcUKT           = pTmpUKT;
          MicroSecondsCompare = (*ppSrcUKT)->MaxRunnableMicroSeconds[PrevTimeVar];
          break;
        case TASK_MOVE_TIME_COMP_EQUAL:
          if (( *ppSrcUKT == NULL ) ||( pTmpUKT->RunnableMicroSeconds > (*ppSrcUKT)->RunnableMicroSeconds ))
            {
            *ppSrcUKT           = pTmpUKT;
            MicroSecondsCompare = (*ppSrcUKT)->MaxRunnableMicroSeconds[PrevTimeVar];
            }
        break;
        }
      }
    }

  if ( (*ppSrcUKT) == NULL )
    return false;

  for ( *ppDstUKT = NULL, MicroSecondsCompare = INFINIT_TIME_VAL,
        pTmpUKT =  kgs.pFirstUKTCtrl;
        pTmpUKT <= kgs.pLastUKTCtrl;
        pTmpUKT++ )
    {
    // --- the UKT has not changed its time counter variable for a long time,
    //     might be running in a tight loop
    if ((pTmpUKT->TaskMoveIntervalStartTime != kgs.TaskMoveIntervalStartTimes[PrevTimeVar]) &&
        (pTmpUKT->TaskMoveIntervalStartTime != kgs.TaskMoveIntervalStartTimes[TimeVar]))
      {
      continue;
		  } 
	  
	  if (( pTmpUKT != *ppSrcUKT ) && ( pTmpUKT->TasksAllowedToMoveTo == true ))
      {
      // --- The time between the following UKTs is treated as equal if the
      //     difference is within a 'XPARAM(uLoadBalancingDiff)' percent range.
      if ( TASK_MOVE_TIME_COMP( (*ppSrcUKT)->MaxRunnableMicroSeconds[PrevTimeVar], 
                                pTmpUKT->MaxRunnableMicroSeconds[PrevTimeVar], 
                                XPARAM(uLoadBalancingDiff)) == TASK_MOVE_TIME_COMP_LESS )
        {
        // --- The time between the following values is treated as equal if the
        //     difference is within a 'XPARAM(uLoadBalancingEquality)' percent range.
        switch ( TASK_MOVE_TIME_COMP( MicroSecondsCompare, 
                                      pTmpUKT->MaxRunnableMicroSeconds[PrevTimeVar], 
                                      XPARAM(uLoadBalancingEquality )))
          {
          case TASK_MOVE_TIME_COMP_LESS:
            *ppDstUKT           = pTmpUKT;
            MicroSecondsCompare = (*ppDstUKT)->MaxRunnableMicroSeconds[PrevTimeVar];
            break;
          case TASK_MOVE_TIME_COMP_EQUAL:
            if (( *ppDstUKT == NULL ) || ( pTmpUKT->UKTSleepTimeMicroSeconds[PrevTimeVar] > (*ppDstUKT)->UKTSleepTimeMicroSeconds[PrevTimeVar] ))
              {
              *ppDstUKT           = pTmpUKT;
              MicroSecondsCompare = (*ppDstUKT)->MaxRunnableMicroSeconds[PrevTimeVar];
              }
          break;
          }
        }
      }
    }

  if ( *ppDstUKT != NULL )
    return true; // we have found a UKT which should move a task to another UKT

  return false;
  }

/*------------------------------*/

static BOOL os74kIsDebuggerPresent ()
  { 
#  undef  MF__
#  define MF__ MOD__"os74kIsDebuggerPresent"

   BOOL                  DbgPresent = FALSE;
   tIsDbgPresent *       IsDbgPresent;
   HINSTANCE             Knl32;

   
   Knl32 = LoadLibrary("KERNEL32.DLL");
 
   if ( Knl32 != NULL )
   {
     IsDbgPresent  = (tIsDbgPresent *) GetProcAddress(Knl32, "IsDebuggerPresent");

     if ( IsDbgPresent != NULL )
       DbgPresent = (TRUE == IsDbgPresent());

     FreeLibrary( Knl32 );
   }
   
   return DbgPresent;
  };



/*
 * =============================== END ========================================
 */
