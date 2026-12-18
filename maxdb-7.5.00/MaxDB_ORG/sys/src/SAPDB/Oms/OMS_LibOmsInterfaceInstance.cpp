/*!
 * \file    OMS_LibOmsInterface.cpp
 * \author  IvanS, MarkusSi, PeterG
 * \brief   OMS LibOmsInterface.
 */
/*

    ========== licence begin  GPL
    Copyright (c) 2002-2005 SAP AG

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



*/


#include "Oms/OMS_LibOmsInterfaceInstance.hpp"
#include "Oms/OMS_Globals.hpp"
#include "Oms/OMS_ContainerDictionary.hpp"
#include "Oms/OMS_ContainerInfo.hpp"
#include "Oms/OMS_SinkCriticalSection.hpp"
#include "Oms/OMS_ObjectContainer.hpp"
#include "Oms/OMS_VersionDictionary.hpp"
#include "Oms/OMS_ContainerDictionary.hpp"
#include "Oms/OMS_MonitorDirectory.hpp"
#include "Oms/OMS_LockEntryHash.hpp"
#include "Oms/OMS_Session.hpp"
#include "liveCache/LVC_LockRequest.hpp"
#include "hsp77.h"
#include "hsp78_0.h"
#include "RunTime/RTE_IInterface.hpp"

/*---------------------------------------------------------------------------*/
/*  external Globals                                                         */
/*---------------------------------------------------------------------------*/

externCpp bool omsInUnicodeMode = false;

const char* VAR_OBJ_CLASS_NAME_CO10 = "VarObjContainer";

/*---------------------------------------------------------------------------*/
/*                              Globals                                      */
/*---------------------------------------------------------------------------*/

static bool                    m_mallocMonitor  = false;  // PTS 1110287

RTE_IInterface *RTE_IInterface::it;
RTE_IInterface *RTE_IInterface::Initialize() { return it; }

/*----------------------------------------------------------------------*/

void OMS_LibOmsInterfaceInstance::AdviseKernelInterface(LVC_KernelInterface& knlInterface, bool isKernel)
{
    OMS_Globals::KernelInterfaceInstance = &knlInterface;

    RTE_IInterface::it = &knlInterface.GetKernelRunTimeInterface();

    if (!OMS_Globals::m_globalsInstance) 
      OMS_Globals::InitSingletons();
    OMS_Globals::m_globalsInstance->SetHost(isKernel);    
    omsInUnicodeMode = OMS_Globals::KernelInterfaceInstance->IsUnicodeInstance();

    for (int i=0; i<OMS_VDIR_SIZE; ++i){
      // Get single lock for every hash-array   // PTS 1124533
      LVC_LockRequest lock(LVC_LockRequest::RWLOCK_CREATE, i + OMS_Globals::m_globalsInstance->m_versionDictionary.GetVDirStartCnt());
      short err = knlInterface.LockRequest(lock);
    }

    // PTS 1124533
    OMS_Globals::m_globalsInstance->m_versionDictionary.m_useRWLocks = (knlInterface.UseReaderWriterLocks() ? true : false);

    // PTS 1129082
    OMS_Globals::m_globalsInstance->m_versionBuffer.Advise(&OMS_Globals::m_sharedMemAllocatorInstance, 10);   // PTS 1129082
}

/*----------------------------------------------------------------------*/

void OMS_LibOmsInterfaceInstance::InitLibOms(IliveCacheSink* lcSink) 
{
  if (!OMS_Globals::m_globalsInstance) 
    OMS_Globals::InitSingletons();
  struct VirtualObject {
    void* vtptr;
  }; 
  OMS_VarObjInfo info;
  OMS_Globals::m_globalsInstance->m_classDictionary.RegisterClass (lcSink, VAR_OBJ_CLASS_NAME_CO10, OMS_VAR_OBJ_GUID, NULL,
    0, 0, false, // key-description
    sizeof(info) + OmsObjectContainer::headerSize(), (REINTERPRET_CAST(VirtualObject*, &info))->vtptr);
  OMS_Globals::m_globalsInstance->SetOmsVersionThreshold(OMS_Globals::KernelInterfaceInstance->GetOmsVersionThreshold());
  OMS_LockEntryHash::m_instance.SetTimeout(OMS_Globals::KernelInterfaceInstance->GetLockRequestTimeout());
}

/*----------------------------------------------------------------------*/

void OMS_LibOmsInterfaceInstance::AdviseTracer(OMS_TraceInterface* pTraceObj)
{
  if (!OMS_Globals::m_globalsInstance) 
    OMS_Globals::InitSingletons();
  OMS_Globals::m_globalsInstance->SetTracer(pTraceObj);
}

/*----------------------------------------------------------------------*/

void OMS_LibOmsInterfaceInstance::Dump(OMS_DumpInterface& dumpObj)
{
  OMS_Globals::m_globalsInstance->Dump(dumpObj);
}

/*----------------------------------------------------------------------*/

tsp00_Bool OMS_LibOmsInterfaceInstance::GetFirstVersion(IliveCacheSink*     lcSink,
                                                  tsp00_C24&          versionId,
                                                  tsp00_Date&         createDate,
                                                  tsp00_Time&         createTime,
                                                  tsp00_Date&         openDate,
                                                  tsp00_Time&         openTime,
                                                  tgg91_TransNo&      consistentView,
                                                  tsp00_Bool&         isMarked,
                                                  tsp00_Bool&         isOpen,
                                                  tsp00_Bool&         isUnloaded,
                                                  tsp00_8ByteCounter& heapUsage,
                                                  tsp00_Int4&         hashSize,
                                                  tgg00_FileId&       versionTree,
                                                  tgg00_FileId&       versionInvTree,
                                                  tsp00_C512&         versionDesc,
                                                  short&              error)  // PTS 1126697
{
  try {
    // Critical section is used to synchronize the access to the global iterator
    // structure. It is NOT used to synchronize access to the version dictionary.
    lcSink->EnterCriticalSection(RGN_VERSION_DIR);

    // Reset the global iterator
    OMS_Globals::m_globalsInstance->m_versionIter.Reset(OMS_LOCK_EXCLUSIVE);
  } 
  catch (DbpError &e){  // PTS 1126700

    DbpErrorCallbackInterface *pCBInterface = DbpError::dbpGetCallback();  // PTS 1127871
    if (pCBInterface){
      pCBInterface->dbpCaughtError(e);
    }

    OMS_Globals::m_globalsInstance->m_versionIter.Stop();
    lcSink->LeaveCriticalSection(RGN_VERSION_DIR);
    error = e.m_errorNo;
    return false;
  }

  return GetNextVersion(lcSink, versionId, createDate, createTime, 
    openDate, openTime, consistentView, isMarked, isOpen, isUnloaded,
    heapUsage, hashSize, versionTree, versionInvTree, versionDesc, error);
}

/*----------------------------------------------------------------------*/

tsp00_Bool OMS_LibOmsInterfaceInstance::GetMonitorInfo(
                                                 IliveCacheSink*       lcSink,
                                                 tsp00_Addr&           handle,
                                                 tsp00_C16&            iid,
                                                 tsp00_Int4&           dispid,
                                                 tgg01_COMMonitorInfo& monInfo)
{
  static OMS_MonitorDirectory::Iterator Iter;
  if (NULL == handle) {
    lcSink->EnterCriticalSection(RGN_MONITOR);
    Iter = OMS_Globals::m_globalsInstance->m_monitorDirectory.begin();
    handle = REINTERPRET_CAST(tsp00_Addr, &Iter);
  }
  if (Iter) {
    Iter.Get(*REINTERPRET_CAST(CLSID*, &iid), dispid, monInfo);
    ++Iter;
    return true;
  }
  else {
    lcSink->LeaveCriticalSection(RGN_MONITOR);
  }
  return false;
}

/*----------------------------------------------------------------------*/

tsp00_Bool OMS_LibOmsInterfaceInstance::GetNextVersion(IliveCacheSink*     lcSink,
                                                 tsp00_C24&          versionId,
                                                 tsp00_Date&         createDate,
                                                 tsp00_Time&         createTime,
                                                 tsp00_Date&         openDate,
                                                 tsp00_Time&         openTime,
                                                 tgg91_TransNo&      consistentView,
                                                 tsp00_Bool&         isMarked,
                                                 tsp00_Bool&         isOpen,
                                                 tsp00_Bool&         isUnloaded,
                                                 tsp00_8ByteCounter& heapUsage,
                                                 tsp00_Int4&         hashSize,
                                                 tgg00_FileId&       versionTree,
                                                 tgg00_FileId&       versionInvTree,
                                                 tsp00_C512&         versionDesc, 
                                                 short&              error)  // PTS 1126697 
{
  try {
    const unsigned int MAX_BUFFER_SIZE = 100;
    int                cnt = 0;
    OMS_Context       *ppContext[MAX_BUFFER_SIZE];
    OMS_Context       *pContext = NULL;
    OMS_Session       *pSession = NULL;
    bool               checkForSession = true;

    error = e_ok;
  
    while (true){
      if (OMS_Globals::m_globalsInstance->m_versionBuffer.IsEmpty()){
        // Position the iterator on the next slot in the hash of the version directory.
        pContext = OMS_Globals::m_globalsInstance->m_versionIter.GetFirstInSlot();

        // Read all versions which belong to the next slot in the hash of the version 
        // directory and insert them into the buffer. After all versions have been read 
        // the corresponding lock is freed again.
        while (pContext){
          OMS_Context *pNext = OMS_Globals::m_globalsInstance->m_versionIter.GetNextInSlot();
          if (!pContext->IsDropped()){
            VersionEntry   versionEntry;
            memcpy(&versionEntry.versionId[0], &pContext->GetVersionId()[0], sizeof(OmsVersionId)); 
            versionEntry.createDate     = pContext->GetCreateDate();
            versionEntry.createTime     = pContext->GetCreateTime();
            versionEntry.openDate       = pContext->GetOpenDate();
            versionEntry.openTime       = pContext->GetOpenTime();
            versionEntry.consistentView = pContext->m_consistentView;
            versionEntry.isMarked       = pContext->IsMarked();
            versionEntry.isOpen         = pContext->IsVersionOpen();
            versionEntry.isUnloaded     = pContext->IsUnloaded();
            versionEntry.heapUsage      = pContext->HeapUsed();
            versionEntry.hashSize       = pContext->GetHashSize();
            versionEntry.versionTree    = pContext->VersionFile();
            versionEntry.versionInvTree = pContext->VersionInvFile();
            if (pContext->GetVersionDesc() != NULL){
              versionEntry.hasVersionDesc = true;
              memcpy(&versionEntry.versionDesc[0], pContext->GetVersionDesc(), sizeof(versionEntry.versionDesc));
            }
            else {
              versionEntry.hasVersionDesc = false;
            }

            OMS_Globals::m_globalsInstance->m_versionBuffer.Push(versionEntry);
          }
          else {
            if (checkForSession && pSession == NULL){
              // Get session if not already determined If no com-routine has been executed
              // before in this connection, then no session exists. In this case, the versions,
              // which are marked as deleted, will not be removed. 
              pasbool         *pToCancel;
              tsp00_TaskId     taskId;
              lcSink->GetDefaultContext(reinterpret_cast<void**>(&pSession), &pToCancel, taskId);
              checkForSession = false;
            }
 
            if (pSession != NULL){
              if (!pContext->IsBoundToTrans()) {
                pContext->AssignLcSink(lcSink);  
                OMS_Globals::m_globalsInstance->m_versionDictionary.MarkNotUnloadable(lcSink, pContext);
                OMS_Globals::m_globalsInstance->m_versionDictionary.DropVersion(pContext->GetVersionId()); 
                if (cnt < MAX_BUFFER_SIZE){
                  // Remember a pointer to the context for later destruction. As the version is
                  // not registered any more in the version directory, nobody else can change
                  // the pointer.
                  ppContext[cnt++] = pContext;
                }
                else {
                  // To prevent lock contention problems this should never occur. Normally the
                  // destruction of the version should be done outside the exclusive region.
                  // But if it occurs inside, then 'only' performance will degrade.
                  pSession->DropVersionEpilog(pContext);
                }
              }
            }
          }
          pContext = pNext;
        }
        OMS_Globals::m_globalsInstance->m_versionIter.ReleaseSlot();
      }
 
      if (pSession != NULL){
        // Destruct the versions, which are marked as deleted, outside the exclusive region
        for (int i=0; i<cnt; ++i){
          pSession->DropVersionEpilog(ppContext[i]);
        }
        cnt = 0;
      }
    
      if (OMS_Globals::m_globalsInstance->m_versionBuffer.IsEmpty()){
        // All versions have been considered
        lcSink->LeaveCriticalSection(RGN_VERSION_DIR);
        return false;
      }
      else {
        // Return last entry from the buffer
        const VersionEntry *pVersionEntry = OMS_Globals::m_globalsInstance->m_versionBuffer.Pop();
        memcpy(&versionId[0], &pVersionEntry->versionId[0], sizeof(OmsVersionId)); 
        createDate     = pVersionEntry->createDate;
        createTime     = pVersionEntry->createTime;
        openDate       = pVersionEntry->openDate;
        openTime       = pVersionEntry->openTime;
        consistentView = pVersionEntry->consistentView;
        isMarked       = pVersionEntry->isMarked;
        isOpen         = pVersionEntry->isOpen;
        isUnloaded     = pVersionEntry->isUnloaded;
        heapUsage      = pVersionEntry->heapUsage;
        hashSize       = pVersionEntry->hashSize;
        versionTree    = pVersionEntry->versionTree;
        versionInvTree = pVersionEntry->versionInvTree;

        // PTS 1117690
        // Initialize version-desciption
        if (omsInUnicodeMode){
          // initialize with blanks in kernel layout (big endian)
          for (int ix = 0; ix < sizeof(versionDesc); ix += 2)
          {
            versionDesc[ix  ] = 0;
            versionDesc[ix+1] = ' ';
          }
        }
        else {
          memset(&versionDesc[0], ' ', sizeof(versionDesc));
        }

        if (pVersionEntry->hasVersionDesc){
          int len = OMS_Globals::WideStrlen(pVersionEntry->versionDesc);
          
          if (omsInUnicodeMode){
            // Source and Target in UCS2 => No Convertion needed but output string could be
            // too long
            int len_byte = (len * sizeof(OmsTypeWyde) > sizeof(versionDesc)
                         ? sizeof(versionDesc)
                         : len * sizeof(OmsTypeWyde));

            memcpy(versionDesc, pVersionEntry->versionDesc, len_byte); 
            
            // check if endianness of maschine is the same as the endianness of the kernel
            if (sp77encodingUCS2Native != sp77encodingUCS2){
              // translate to kernel layout
              for (int ix = 0; ix < len_byte; ix += 2){
                // swap
                char aux = versionDesc[ix];
                versionDesc[ix  ] = versionDesc[ix+1];
                versionDesc[ix+1] = aux;
              }
            }
          }
          else {
            tsp00_Uint4 destBytesWritten;
            tsp00_Uint4 srcBytesParsed;
            tsp78ConversionResult error;

            // Convertion from UCS2 to ASCII
            error = sp78convertString(sp77encodingAscii,              // destEndcoding
                                      versionDesc,                    // destBuffer
                                      sizeof(versionDesc),            // destBufferLengthInBytes
                                      &destBytesWritten,              // destBytesWritten
                                      false,                          // addZeroTerminator
                                      sp77encodingUCS2Native,         // srcEncoding
                                      pVersionEntry->versionDesc,     // srcBuffer
                                      len * sizeof(OmsTypeWyde),      // srcBufferLengthInBytes
                                      &srcBytesParsed);               // srcBytesParsed
          }
        }

        return true;
      }
    }
  } 
  catch (DbpError &e){  // PTS 1126700
    OMS_Globals::m_globalsInstance->m_versionIter.Stop();
    lcSink->LeaveCriticalSection(RGN_VERSION_DIR);
    error = e.m_errorNo;
    return false;
  }
}

/*----------------------------------------------------------------------*/

bool OMS_LibOmsInterfaceInstance::GetFirstClassInfo(OMS_LibOmsInterfaceClassInfo &info)
{
  OMS_Globals::m_globalsInstance->ContainerIter.reset(&OMS_Globals::m_globalsInstance->m_classDictionary);
  return GetNextClassInfo(info);
}

/*----------------------------------------------------------------------*/

bool OMS_LibOmsInterfaceInstance::GetNextClassInfo(OMS_LibOmsInterfaceClassInfo &info)
{
  if (OMS_Globals::m_globalsInstance->ContainerIter) {
    OMS_ContainerInfo *i = OMS_Globals::m_globalsInstance->ContainerIter();
    info.handle = i->GetContainerHandle();
    info.schema = i->GetSchema();
    info.container = i->m_ContainerNo;
	GUID_TEMP(lguid, i->GetGuid());
    info.guid = lguid;
    info.keyLen = i->GetKeyDesc().GetLen();  
    info.persSize = i->GetObjectSize();
    const OMS_ClassInfo *ci = i->GetClassInfoPtr();
    info.name = ci->GetClassName();
    info.isVarObject = ci->IsVarObject();
    info.isBaseClass = ci->IsBaseClass();
    info.isDerivedClass = ci->IsDerivedClass();
    info.isDropped = i->IsDropped();
    ++(OMS_Globals::m_globalsInstance->ContainerIter);
    return true;
  } else {
    return false;
  }
}

/*----------------------------------------------------------------------*/

bool OMS_LibOmsInterfaceInstance::IsMonitorOn() const 
{
  return m_mallocMonitor;
}

/*----------------------------------------------------------------------*/

void OMS_LibOmsInterfaceInstance::InspectTimeout() // PTS 1110287
{
  OMS_LockEntryHash::m_instance.InspectTimeout();
}

/*----------------------------------------------------------------------*/

void OMS_LibOmsInterfaceInstance::ResetMonitor(IliveCacheSink* lcSink)
{
  OMS_SinkCriticalSection cs(lcSink, RGN_MONITOR);
  cs.Enter();
  OMS_Globals::m_globalsInstance->m_monitorDirectory.Reset();
}

/*----------------------------------------------------------------------*/

void OMS_LibOmsInterfaceInstance::SetDumpError(tsp00_Int4 errorNo, OMS_DiagnoseAction action)
{
  OMS_Globals::m_globalsInstance->SetDumpError(errorNo, action);
}

/*----------------------------------------------------------------------*/
// PTS 1110287
bool OMS_LibOmsInterfaceInstance::NextOmsLockObjInfo(void** pVoidLockInfo, tgg01_OmsLockInfo& lockInfo)
{
  return OMS_LockEntryHash::m_instance.NextLockInfo(pVoidLockInfo, lockInfo);
}

/*----------------------------------------------------------------------*/

bool OMS_LibOmsInterfaceInstance::SetTraceLevel(tsp00_KnlIdentifier& lvl, bool enable)
{
  return TraceLevel_co102.Set(lvl, enable);
}

/*----------------------------------------------------------------------*/

void OMS_LibOmsInterfaceInstance::StartStopMonitor(bool doStart) {
  m_mallocMonitor = doStart;
}

/*----------------------------------------------------------------------*/

void OMS_LibOmsInterfaceInstance::UnAdviseKernelInterface()
{
    OMS_Globals::KernelInterfaceInstance = NULL;
}

/*----------------------------------------------------------------------*/

bool OMS_LibOmsInterfaceInstance::VersionUnloaded()
{
  return OMS_Globals::m_globalsInstance->m_versionDictionary.UnloadOldestVersion(OMS_Globals::GetCurrentLcSink());;
}

/*-------------------------------------------------------------------------*/

void OMS_LibOmsInterfaceInstance::CancelVersion(
  tgg91_TransNo &ConsistViewNo) 
{
  OMS_VersionDictionary::Iter VersionIter(OMS_LOCK_EXCLUSIVE); 
  while (true)
  {
    OMS_Context* pContext = VersionIter.GetFirstInSlot();
    if (NULL == pContext)
      break;

    while (pContext)
    {
      OMS_Context *pNext = VersionIter.GetNextInSlot();

      if (pContext->m_consistentView == ConsistViewNo)
      {
        IliveCacheSink* pSink = OMS_Globals::m_globalsInstance->GetCurrentLcSink();
        pContext->AssignLcSink(pSink);
        DbpBase b(pSink);
        char versionId[sizeof(OmsVersionId)+1];
        SAPDB_MemCopyNoCheck(&versionId[0], &pContext->GetVersionId()[0], sizeof(OmsVersionId));
        versionId[sizeof(OmsVersionId)] = 0;
        b.dbpOpMsg("Cancel OMS version: %s", &versionId[0]);
        OMS_Globals::m_globalsInstance->m_versionDictionary.MarkNotUnloadable(pSink, pContext);
        if (!pContext->IsBoundToTrans())
        {
          OMS_Globals::m_globalsInstance->m_versionDictionary.DropVersion(pContext->GetVersionId());

          //pContext->DeleteSelf();

          tgg01_OmsVersionContext  m_versionContext;
          m_versionContext.ovc_tree          = pContext->VersionFile();
          m_versionContext.ovc_index_tree    = pContext->VersionInvFile();
          m_versionContext.ovc_key           = pContext->CurrentVersionKey();
          m_versionContext.ovc_trans_version = ConsistViewNo;
          tgg00_BasisError DBError;
          OMS_HResult hr = pSink->DropVersion((unsigned char*) &m_versionContext, &DBError);
          if (0 != DBError)
          {
            // just write a message into knldiag and ignore error
            DbpBase opMsg(pSink);
            opMsg.dbpOpError("cancel version, error %d ignored", DBError);
          }
          pContext->OMS_Context::~OMS_Context();
          OMS_Globals::m_sharedMemAllocatorInstance.deallocate(pContext);
        }
        else
        {
          pContext->MarkDropped();
        }
      }

      pContext = pNext; 
    }
  }
}

/*-------------------------------------------------------------------------*/
/* *new* PTS 1134184 ff */
void OMS_LibOmsInterfaceInstance::MarkContainerDropped(
  GUID &guid, 
  int schema, 
  int container)
{
  /*  Note: the function is called as callback of 
  OMS_ContainerDictionary::DropContainer or OMS_ContainerDictionary::DropSchema
  within RGN_CLASS_DIR region                     */ 
  CLASSID_TEMP(classid, guid);
  OMS_Globals::m_globalsInstance->m_classDictionary.MarkDropped(classid, schema, container);
};

/*-------------------------------------------------------------------------*/
