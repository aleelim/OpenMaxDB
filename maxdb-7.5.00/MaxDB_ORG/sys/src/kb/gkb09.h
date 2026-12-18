
/* some common prolog for every module
 */

#ifndef GKB09_H
#define GKB09_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/


/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tkb09_CommunicationState_Enum
{
    csFree_ekb09,
    csReqLocalChild_ekb09,
    csLocalExecution_ekb09,
    csReplyLocalChild_ekb09
} tkb09_CommunicationState_Enum;
typedef tkb09_CommunicationState_Enum tkb09_CommunicationState_Param;
typedef ENUM_TYPE_MSP00 (          tkb09_CommunicationState, tkb09_CommunicationState_Enum, csReplyLocalChild_ekb09, unsigned char);

typedef struct                     tkb09_MessHead
{
    tgg00_TransChild    mhTrans_kb09;
    tgg00_MessBufHeader mhMblock_kb09;
} tkb09_MessHead;
typedef OLDPASCALSTRING_TYPE_MSP00 (  tkb09_ShortMessBuf, 128);
typedef CSTRING_TYPE_MSP00      (  tkb09_ShortMessBufc, 128);
    /* */
typedef struct tkb09_MessBodyDesc tkb09_MessBodyDesc;
typedef tkb09_MessBodyDesc        *tkb09_PtrMessBodyDesc;

 struct                     tkb09_MessBodyDesc
{
    tsp00_MoveObjPtr    mbyBuf_kb09;
    tkb09_PtrMessBodyDesc mbyNext_kb09;
    tsp00_Int4          mbyBufLen_kb09;
    tsp00_Int4          mbyBufSize_kb09;
} ;
typedef struct tkb09_MessDesc tkb09_MessDesc;
typedef tkb09_MessDesc            *tkb09_MessDescPtr;

 struct                     tkb09_MessDesc
{
    tkb09_PtrMessBodyDesc mdMessBody_kb09;
    tkb09_MessDescPtr   mdNext_kb09;
    tsp00_Int4          mdTransferLen_kb09;
    tsp00_TaskId        mdParentTaskId_kb09;
    tkb09_CommunicationState mdCommState_kb09;
    pasbool             mdFiller1_kb09;
    tsp00_Int2          mdFiller2_kb09;
    tsp00_Int4          mdFiller3_kb09;
    tkb09_MessHead      mdMessHead_kb09;
    tkb09_ShortMessBuf  mdShortMessBuf_kb09;
} ;
typedef struct tkb09_ParentDesc tkb09_ParentDesc;
typedef tkb09_ParentDesc          *tkb09_ParentDescPtr;

 struct                     tkb09_ParentDesc
{
    tkb09_MessDescPtr   prMdescFirst_kb09;
    tkb09_ParentDescPtr prNext_kb09;
    tsp00_TaskId        prTaskId_kb09;
    pasbool             prRcvWaiting_kb09;
    tsp00_Uint1         prRcvTimeout_kb09;
    tsp00_Int2          prHashIndex_kb09;
} ;

typedef struct                     tkb09_ServerDesc
{
    tkb09_MessDescPtr   svMdesc_kb09;

#if defined (BIT64)


#else

    tsp00_Addr          svFiller1_kb09;

#endif

    tsp00_TaskId        svTaskId_kb09;
    tsp00_Int2          svNextIdle_kb09;
    pasbool             svRemovable_kb09;
    pasbool             svFiller2_kb09;
    tsp00_Int4          svTimeout_kb09;
    tsp00_Int4          svFiller3_kb09;
} tkb09_ServerDesc;
typedef ARRAY_TYPE_MSP00 (         tkb09_ArrayMessDesc, tkb09_MessDesc, MAX_SERVER_MDESC_GG04);
typedef ARRAY_TYPE_MSP00 (         tk0b9_ArrayMessBodyDesc, tkb09_MessBodyDesc, MAX_SERVER_MDESC_GG04);
typedef ARRAY_TYPE_MSP00 (         tkb09_ArrayParentDesc, tkb09_ParentDesc, MAX_USER_TASKS_GG04);
typedef ARRAY_TYPE_MSP00 (         tkb09_ArrayParentHash, tkb09_ParentDescPtr, MAX_USER_TASKS_GG04);
typedef ARRAY_TYPE_MSP00 (         tkb09_ArrayServerDesc, tkb09_ServerDesc, MAX_SERVER_TASKS_GG04);
    /* */
typedef tkb09_ArrayMessDesc       *tkb09_ListMessDesc;
typedef tk0b9_ArrayMessBodyDesc   *tkb09_ListMessBodyDesc;
typedef tkb09_ArrayParentDesc     *tkb09_ListParentDesc;
typedef tkb09_ArrayParentHash     *tkb09_ListParentHash;
typedef tkb09_ArrayServerDesc     *tkb09_ListServerDesc;

typedef struct                     tkb09_MessCache
{
    tkb09_ListMessDesc  mcMdescList_kb09;
    tkb09_MessDescPtr   mcMdescFirstFree_kb09;
    tkb09_ListMessBodyDesc mcMbodyList_kb09;
    tkb09_PtrMessBodyDesc mcMbodyFirstFree_kb09;
    tsp00_Int4          mcMdescMaxItems_kb09;
    tsp00_Int4          mcMdescCnt_kb09;
    tsp00_Int4          mcMbodyCnt_kb09;
    tsp00_Int4          mcFiller1_kb09;
} tkb09_MessCache;

typedef struct                     tkb09_Glob
{
    tkb09_ListParentDesc glParentList_kb09;
    tkb09_ListServerDesc glServerList_kb09;
    tkb09_MessDescPtr   glFirstServerJob_kb09;
    tkb09_MessDescPtr   glLastServerJob_kb09;
    tkb09_ParentDescPtr glParentFirstFree_kb09;
    tkb09_ListParentHash glParentHash_kb09;
    tsp00_Int4          glParentMaxItems_kb09;
    tsp00_Int4          glTimeLastClear_kb09;
    tsp00_Int2          glServerBusyCnt_kb09;
    tsp00_Int2          glServerReserved_kb09;
    tsp00_Int2          glServerFirstIdle_kb09;
    tsp00_Int2          glServerStaticCnt_kb09;
    tsp00_8ByteCounter  glServerCallCnt_kb09;
    tsp00_TaskId        glDropFileTask_kb09;
    tsp00_Int4          glDropFileReqCnt_kb09;
} tkb09_Glob;

typedef struct                     tkb09_UnivPtr
{
    union
    {
    /* 1 */
        struct tkb09_UnivPtr_1
        {
            tgg00_DataPartPtr   uvDataPart_kb09_F;
        } C_1;
    /* 2 */
        struct tkb09_UnivPtr_2
        {
            tsp00_MoveObjPtr    uvMoveObj_kb09_F;
        } C_2;
    /* 3 */
        struct tkb09_UnivPtr_3
        {
            tgg00_QualBufPtr    uvQualBuf_kb09_F;
        } C_3;
    /* 4 */
        struct tkb09_UnivPtr_4
        {
            tgg00_StackListPtr  uvStackList_kb09_F;
        } C_4;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tgg00_DataPartPtr  &uvDataPart_kb09        ()  { return this->variant.C_1.uvDataPart_kb09_F; };
    tsp00_MoveObjPtr   &uvMoveObj_kb09         ()  { return this->variant.C_2.uvMoveObj_kb09_F; };
    tgg00_QualBufPtr   &uvQualBuf_kb09         ()  { return this->variant.C_3.uvQualBuf_kb09_F; };
    tgg00_StackListPtr &uvStackList_kb09       ()  { return this->variant.C_4.uvStackList_kb09_F; };
    /* const accessor functions */
    const tgg00_DataPartPtr &uvDataPart_kb09        () const  { return this->variant.C_1.uvDataPart_kb09_F; };
    const tsp00_MoveObjPtr &uvMoveObj_kb09         () const  { return this->variant.C_2.uvMoveObj_kb09_F; };
    const tgg00_QualBufPtr &uvQualBuf_kb09         () const  { return this->variant.C_3.uvQualBuf_kb09_F; };
    const tgg00_StackListPtr &uvStackList_kb09       () const  { return this->variant.C_4.uvStackList_kb09_F; };
#endif    /* defined (__cplusplus) */
} tkb09_UnivPtr;

typedef struct                     tkb09_TransIdRec
{
    tgg00_HeaderRec     tirHeader_kb09;
    tgg91_TransNo       tirTransNo_kb09;
    tsp00_Byte          tirLastKeyByte_kb09;
} tkb09_TransIdRec;
typedef tkb09_TransIdRec          *tkb09_TransIdRecPtr;

struct tkb09_TemplateDummy {
    tkb09_CommunicationState dummy_tkb09_CommunicationState;
};


#endif
