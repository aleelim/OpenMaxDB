
/* some common prolog for every module
 */

#ifndef VBD20_H
#define VBD20_H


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

#ifndef GSP03_3_H
#include "gsp03_3.h"
#endif

#ifndef VSP0031_H
#include "vsp0031.h"
#endif

#ifndef GGG01_H
#include "ggg01.h"
#endif

#ifndef GBD02_H
#include "gbd02.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_hl_lower_lim                       9973
#define c_hl_upper_lim                    1999993
#define c_max_aux_cbs                     2000000
#define c_max_copies                            2
#define c_max_headlist                    2000000
#define c_max_pids                          66000
#define c_nil_hash                     (- 1)
#define c_p50_percent                           2
#define c_rechain_frac                         10
#define c_dc_task_prio                          2
    /* */
#define NIL_AWE_HANDLE_BD20            NIL_PAGE_NO_GG00
#define FIRST_SEGMENT_BD20                      0
#define LAST_SEGMENT_BD20                      63
#define MAX_AUX_IO_FRAMES_BD20         (MAX_DATA_WRITER_BD00 * MAX_VF_BUFFERS_BD00)
#define MAX_AUX_IO_FRAMES_BD20_1       (MAX_AUX_IO_FRAMES_BD20 - 1)
    /* */
#define ASSERT_ID_1_BD20                        1
#define ASSERT_ID_2_BD20                        2
#define ASSERT_ID_3_BD20                        3
#define ASSERT_ID_4_BD20                        4
#define ASSERT_ID_5_BD20                        5
#define ASSERT_ID_6_BD20                        6
#define ASSERT_ID_7_BD20                        7
#define ASSERT_ID_8_BD20                        8
#define ASSERT_ID_9_BD20                        9
#define ASSERT_ID_10_BD20                      10
#define ASSERT_ID_11_BD20                      11
#define ASSERT_ID_12_BD20                      12
#define ASSERT_ID_13_BD20                      13
#define ASSERT_ID_14_BD20                      14
#define ASSERT_ID_15_BD20                      15
#define ASSERT_ID_16_BD20                      16
#define ASSERT_ID_17_BD20                      17
#define ASSERT_ID_18_BD20                      18
    /* */
#define ADD_TMP_TO_IO_CHAIN_BD20       true
#define IS_VIRTUAL_IO_BD20             true
#define IS_READ_IO_BD20                true
#define RESUME_ALL_BD20                true
#define SET_PRIO_BD20                  true
#define WRITE_CORE_BD20                true
#define IGNORE_DIRTY_PAGES_BD20        true
    /* */
#define MSG_MID_EXIST                   "MID ALREADY EXIST       "
#define MSG_IOMID_EXIST                 "IO MID ALREADY EXIST    "
#define MSG_LOCK_FREE                   "B20RESUME L FREE (copy) "
#define MSG_FLUSH                       "B20RESUME FLUSH         "
#define MSG_FREE                        "B20RESUME FREE          "
#define MSG_RESET_IO_STATE              "B20RESUME RESET IO STATE"
#define MSG_WRELEASE                    "B20RESUME W_RELEASE     "
#define MSG_SHUTDOWN                    "B20RESUME SHUTDOWN      "
#define MSG_USE_PAGE                    "B20RESUME USE PAGE      "
#define MSG_REPLACE                     "B20RESUME OLD_OCCUP     "
#define MSG_NO_MORE_MEMORY              "NO MORE MEMORY          "
#define MSG_NO_AUX_FRAMES               "NO AUX FRAMES AVAILABLE "
#define MSG_CBLOCK_NOT_FOUND            "CBLOCK NOT FOUND        "
#define MSG_LOOP_OVERFLOW               "MORE LOOPS THAN CBLOCKS "

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     t_head_list_elem
{
    tbd02_pDataCBlock   he_cb;
    tsp00_Int4          he_old_occ_cnt;

#if defined (BIT64)

    tsp00_Int4          he_fill;

#endif

} t_head_list_elem;
typedef ARRAY_TYPE_MSP00 (         t_head_list, t_head_list_elem, c_max_headlist - 0 + 1);
    /* */
typedef t_head_list               *t_head_list_ptr;
    /* */
typedef ARRAY_TYPE_MSP00 (         t_aux_controlblocks, tbd02_DataCBlock, c_max_aux_cbs - 0 + 1);
    /* */
typedef ARRAY_TYPE_MSP00 (         t_aux_pid_queue_list, tbd02_TaskQueueItem, c_max_pids);
    /* */
typedef t_aux_controlblocks       *t_aux_cb_ptr;
    /* */
typedef t_aux_pid_queue_list      *t_aux_pid_queue_ptr;
    /* */

typedef struct                     t_AWE_FramePoolEntry
{
    tbd_nodeptr         fpe_pFrame_bd20;
} t_AWE_FramePoolEntry;
typedef ARRAY_TYPE_MSP00 (         t_AWE_FramePool, t_AWE_FramePoolEntry, MAX_AUX_IO_FRAMES_BD20_1 - 0 + 1);
    /* */
typedef t_AWE_FramePool           *t_pAWE_FramePool;

typedef struct                     b20ptr
{
    union
    {
    /* 1 */
        struct b20ptr_1
        {
            tbd_nodeptr         nodeaddr_F;
        } C_1;
    /* 2 */
        struct b20ptr_2
        {
            tbd02_pDataCBlock   cblockaddr_F;
        } C_2;
    /* 3 */
        struct b20ptr_3
        {
            t_aux_cb_ptr        aux_cb_addr_F;
        } C_3;
    /* 4 */
        struct b20ptr_4
        {
            tbd02_pTaskQueueItem pid_queue_addr_F;
        } C_4;
    /* 5 */
        struct b20ptr_5
        {
            t_head_list_ptr     aux_hl_addr_F;
        } C_5;
    /* 6 */
        struct b20ptr_6
        {
            t_aux_pid_queue_ptr aux_chain_addr_F;
        } C_6;
    /* 7 */
        struct b20ptr_7
        {
            t_pAWE_FramePool    pAuxFramePool_F;
        } C_7;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tbd_nodeptr        &nodeaddr               ()  { return this->variant.C_1.nodeaddr_F; };
    tbd02_pDataCBlock  &cblockaddr             ()  { return this->variant.C_2.cblockaddr_F; };
    t_aux_cb_ptr       &aux_cb_addr            ()  { return this->variant.C_3.aux_cb_addr_F; };
    tbd02_pTaskQueueItem &pid_queue_addr         ()  { return this->variant.C_4.pid_queue_addr_F; };
    t_head_list_ptr    &aux_hl_addr            ()  { return this->variant.C_5.aux_hl_addr_F; };
    t_aux_pid_queue_ptr &aux_chain_addr         ()  { return this->variant.C_6.aux_chain_addr_F; };
    t_pAWE_FramePool   &pAuxFramePool          ()  { return this->variant.C_7.pAuxFramePool_F; };
    /* const accessor functions */
    const tbd_nodeptr  &nodeaddr               () const  { return this->variant.C_1.nodeaddr_F; };
    const tbd02_pDataCBlock &cblockaddr             () const  { return this->variant.C_2.cblockaddr_F; };
    const t_aux_cb_ptr &aux_cb_addr            () const  { return this->variant.C_3.aux_cb_addr_F; };
    const tbd02_pTaskQueueItem &pid_queue_addr         () const  { return this->variant.C_4.pid_queue_addr_F; };
    const t_head_list_ptr &aux_hl_addr            () const  { return this->variant.C_5.aux_hl_addr_F; };
    const t_aux_pid_queue_ptr &aux_chain_addr         () const  { return this->variant.C_6.aux_chain_addr_F; };
    const t_pAWE_FramePool &pAuxFramePool          () const  { return this->variant.C_7.pAuxFramePool_F; };
#endif    /* defined (__cplusplus) */
} b20ptr;

typedef struct                     t_datacache
{
    t_head_list_ptr     dc_pHeadList;
    tbd_nodeptr         dc_pAWEAuxBuffer;
    tbd02_pDataCBlock   dc_pIOQueueHead1;
    tbd02_pDataCBlock   dc_pIOQueueHead2;
    tbd02_pDataCBlock   dc_pIOQueueTail1;
    tbd02_pDataCBlock   dc_pIOQueueTail2;
    tbd02_pDataCBlock   dc_pFirstCBlock;
    tbd02_pDataCBlock   dc_pLastCBlock;
    tbd02_pDataCBlock   dc_pFirstLRU;
    tbd02_pDataCBlock   dc_pLastLRU;
    tbd02_pDataCBlock   dc_pMid;
    tbd02_pDataCBlock   dc_pIOMid;
    tbd02_pDataCBlock   dc_pFreeList;
    tbd02_pDataCBlock   dc_pFrameLessCBlocks;
    tbd02_pDataCBlock   dc_pUnMapFreeList;
    tbd02_pDataCBlock   dc_pLastMappedCBlock;
    tbd02_pTaskQueueItem dc_pTaskQueueHead;
    tbd02_pTaskQueueItem dc_pTaskQueueFree;
    tbd02_pTaskQueueItem dc_pOverflowTaskQueue;
    tbd02_pTaskQueueItem dc_pSvpEndTaskQueue;
    tsp00_Int4          dc_SegmentId;
    tsp00_Int4          dc_IOAreaSize;
    tsp00_Int4          dc_SVPElems;
    tsp00_Int4          dc_IOElems;
    tsp00_Int4          dc_HeadListSize;
    tsp00_Int4          dc_FreeCount;
    tsp00_Int4          dc_OldOccupants;
    tsp00_Int4          dc_SegmentSize;
    tsp00_Int4          dc_RecAreaSize;
    tsp00_Int4          dc_NumSplitLocks;
    tsp00_Int4          dc_IOAreaFlushCnt;
    tsp00_Int4          dc_LruTailFlushCnt;
    tsp00_Int4          dc_FrameLessCBlockCnt;
    tsp00_Int4          dc_UndoFilePageCnt;
    tsp00_Int4          dc_OmsDataPageCnt;
    tsp00_Int4          dc_OmsTempPageCnt;
    tsp00_Int4          dc_SqlDataPageCnt;
    tsp00_Int4          dc_UnMapFreeCount;
    tsp00_Int4          dc_UnMapAreaSize;
    tsp00_8ByteCounter  dc_UndoFileHit;
    tsp00_8ByteCounter  dc_UndoFileMiss;
    tsp00_8ByteCounter  dc_OmsDataHit;
    tsp00_8ByteCounter  dc_OmsDataMiss;
    tsp00_8ByteCounter  dc_SqlDataHit;
    tsp00_8ByteCounter  dc_SqlDataMiss;
    pasbool             dc_SVPActive;
    pasbool             dc_SegmentActive;
    pasbool             dc_PreventSplit;
    pasbool             dc_IOSwitch;
    pasbool             dc_MemoryProtection;
} t_datacache;


#endif
