
/* some common prolog for every module
 */

#ifndef VXT02_H
#define VXT02_H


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

#ifndef VSP001_H
#include "vsp001.h"
#endif

#ifndef VSP002_H
#include "vsp002.h"
#endif

#ifndef GSP05_H
#include "gsp05.h"
#endif

#ifndef GGG04_H
#include "ggg04.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GGG11_H
#include "ggg11.h"
#endif

#ifndef GGG12_H
#include "ggg12.h"
#endif

#ifndef GAK00_H
#include "gak00.h"
#endif

#ifndef VAK001_H
#include "vak001.h"
#endif

#ifndef GKB07_H
#include "gkb07.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define DISPLAY_INTERVAL                        5    /* seconds */
#define LINE_FUNCT_INDENT                       1
#define MAX_LINES_PER_TASK                     50
#define MAX_PACKETS                             5
#define MIN_LABEL_LEN                           8
#define MIN_OBJ_LABEL_LEN                      12
#define OFFSET_FIRST_ENTRY                      5
#define OUT_MAXBUFLENFGTH                   65535
#define PACKET_INDENT                           9
#define PROT_LINESIZE                          72
#define FLUSH_INTERVAL                        100
    /* */
#define BLOCK_IO_SIGN                  '*'
#define CALL_FUNCTION_SIGN             '>'
#define LEAVE_FUNCTION_SIGN            '-'
#define NO_FUNCTION_SIGN               ' '
    /* */
#define c_adjust                       true
#define c_edit_file                    true
#define c_immediate_displ              true
#define c_init                         true
#define c_int2                         true
#define c_on                           true
#define c_only_from                    true
#define c_rewind_option                true    /* PTS 1103859 JA 1999-09-02 */
#define c_warning                      true
#define c_with_delimiter               true
#define c_with_zero                    true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum arrow_type_Enum
{
    without_arrow,
    left_arrow,
    right_arrow
} arrow_type_Enum;
typedef arrow_type_Enum arrow_type_Param;
typedef ENUM_TYPE_MSP00 (          arrow_type, arrow_type_Enum, right_arrow, unsigned char);

typedef enum net_event_Enum
{
    n_open,
    n_request,
    n_receive,
    n_restart,
    n_shutdown,
    n_discard,
    n_response_timeout,
    n_close,
    n_resume_server_vtrace
} net_event_Enum;
typedef net_event_Enum net_event_Param;
typedef ENUM_TYPE_MSP00 (          net_event, net_event_Enum, n_resume_server_vtrace, unsigned char);

typedef struct                     net_trace
{
    net_event           net_op;
    tsp1_comm_error     net_code;
    tgg00_ServerdbNo    site;
    tgg00_BasisError    b_error;
    tgg00_MessType      mess_type;
    tgg00_MessType2     mess2_type;
    tsp00_Int4          id;
    tgg91_TransNo       transid;
} net_trace;

typedef struct                     trace_record
{
    union
    {
    /* 1 */
        struct trace_record_1
        {
            tsp00_Buf           vtrace_entry_F;
        } C_1;
    /* 2 */
        struct trace_record_2
        {
            tgg11_VtraceHeader  trceHead_F;
            tsp00_Buf           buf_F;
        } C_2;
    /* 3 */
        struct trace_record_3
        {
            tgg11_VtraceHeader  space3_F;
            tgg00_MessBlock     mblock_F;
            tgg00_MessBufTrailer mbl_xt_mtrail_F;
            tgg00_TransContext  mbl_trans_F;
            tsp00_Int4          mbl_qual_pos_F;
            tsp00_Int4          mbl_data_pos_F;
            tsp00_Int4          mbl_stack_pos_F;
            tsp00_Int4          mbl_trans_pos_F;
            tsp00_Int4          mbl_strat_pos_F;
        } C_3;
    /* 5 */
        struct trace_record_5
        {
            tgg11_VtraceHeader  space5_F;
            net_trace           net_F;
        } C_5;
    /* 6 */
        struct trace_record_6
        {
            tgg11_VtraceHeader  space6_F;
            ARRAY_VAR_MSP00 (         i4_F, tsp00_Int4, 4);
        } C_6;
    /* 8 */
        struct trace_record_8
        {
            tgg11_VtraceHeader  space8_F;
            tsp00_C1            order_layer_F;
            tsp00_C1            order_counter_F;
            tsp1_packet_header  order_packet_head_F;
        } C_8;
    /* 9 */
        struct trace_record_9
        {
            tgg11_VtraceHeader  space9_F;
            tsp1_packet_header  packet_head_F;
            tsp1_segment_header packet_segm_head_F;
            tsp1_part_header    part_head_F;
        } C_9;
    /* 10 */
        struct trace_record_10
        {
            tgg11_VtraceHeader  space10_F;
            tsp1_segment_header segm_head_F;
        } C_10;
    /* 11 */
        struct trace_record_11
        {
            tgg11_VtraceHeader  space11_F;
            tsp1_part_header    packet_part_head_F;
            tsp00_Line          packet_part_buf_F;
        } C_11;
    /* 12 */
        struct trace_record_12
        {
            tgg11_VtraceHeader  space12_F;
            tsp1_packet_ptr     packet_ptr_F;
        } C_12;
    /* 13 */
        struct trace_record_13
        {
            tgg11_VtraceHeader  space13_F;
            tsp00_Uint1         io_dev_type_F;
            tgg00_PageType      io_pagetype_F;
            tgg00_PageType2     io_pagetype2_F;
            tsp00_Uint1         io_buf_no_F;
            tsp00_PageNo        io_pno_F;
            tsp00_Int4          io_dev_offset_F;
            tsp00_Int2          io_dev_no_F;
        } C_13;
    /* 15 */
        struct trace_record_15
        {
            tgg11_VtraceHeader  space15_F;
            tsp00_Int2          longinfo_cnt_F;
            tgg00_Debug         longinfo_layer_F;
        } C_15;
    /* 16 */
        struct trace_record_16
        {
            tgg11_VtraceHeader  space16_F;
            tgg91_SessionNo     log_session_F;
            tgg91_TransNo       log_trans_F;
            tgg00_MessType      log_type_F;
            tgg00_MessType2     log_type2_F;
            tsp00_Int4          log_len_F;
        } C_16;
    /* 20 */
        struct trace_record_20
        {
            tgg11_VtraceHeader  space20_F;
            tgg11_BdIntTrace    trceBdInt_F;
        } C_20;
    /* 23 */
        struct trace_record_23
        {
            tgg11_VtraceHeader  space23_F;
            tgg11_BdAppendRootTrace trceBdAppendRoot_F;
        } C_23;
    /* 24 */
        struct trace_record_24
        {
            tgg11_VtraceHeader  space24_F;
            tgg11_BdAppendTransTrace trceBdAppendTrans_F;
        } C_24;
    /* 25 */
        struct trace_record_25
        {
            tgg11_VtraceHeader  space25_F;
            tgg11_BdEvalPagesTrace trceBdEvalPages_F;
        } C_25;
    /* 26 */
        struct trace_record_26
        {
            tgg11_VtraceHeader  space26_F;
            tgg11_BdFilenameTrace trceBdFilename_F;
        } C_26;
    /* 27 */
        struct trace_record_27
        {
            tgg11_VtraceHeader  space27_F;
            tgg11_BdKeyTrace    trceBdKey_F;
        } C_27;
    /* 28 */
        struct trace_record_28
        {
            tgg11_VtraceHeader  space28_F;
            tgg11_BdMergeTrace  trceBdMerge_F;
        } C_28;
    /* 29 */
        struct trace_record_29
        {
            tgg11_VtraceHeader  space29_F;
            tgg11_BdRenameTrace trceBdRename_F;
        } C_29;
    /* 30 */
        struct trace_record_30
        {
            tgg11_VtraceHeader  space30_F;
            tgg11_BdRootTrace   trceBdRoot_F;
        } C_30;
    /* 31 */
        struct trace_record_31
        {
            tgg11_VtraceHeader  space31_F;
            tgg11_BdTwoKeysTrace trceBdTwoKeys_F;
        } C_31;
    /* 32 */
        struct trace_record_32
        {
            tgg11_VtraceHeader  space32_F;
            tgg11_BdVerifyTrace trceBdVerify_F;
        } C_32;
    /* 33 */
        struct trace_record_33
        {
            tgg11_VtraceHeader  space33_F;
            tgg11_BdWriteStrTrace trceBdWriteStr_F;
        } C_33;
    /* 40 */
        struct trace_record_40
        {
            tgg11_VtraceHeader  space40_F;
            tgg11_KbTrace       trceKb_F;
        } C_40;
    /* 41 */
        struct trace_record_41
        {
            tgg11_VtraceHeader  space41_F;
            tgg11_KbConsistViewTrace trceKbConsistView_F;
        } C_41;
    /* 42 */
        struct trace_record_42
        {
            tgg11_VtraceHeader  space42_F;
            tgg11_KbDateTimeTrace trceKbDateTime_F;
        } C_42;
    /* 43 */
        struct trace_record_43
        {
            tgg11_VtraceHeader  space43_F;
            tgg11_KbLockTrace   trceKbLock_F;
        } C_43;
    /* 44 */
        struct trace_record_44
        {
            tgg11_VtraceHeader  space44_F;
            tgg11_KbRedoTrace   trceKbRedo_F;
        } C_44;
    /* 45 */
        struct trace_record_45
        {
            tgg11_VtraceHeader  space45_F;
            tgg11_KbTabIdTrace  trceKbTabId_F;
        } C_45;
    /* 46 */
        struct trace_record_46
        {
            tgg11_VtraceHeader  space46_F;
            tgg11_KbTabKeyTrace trceKbTabKey_F;
        } C_46;
    /* 47 */
        struct trace_record_47
        {
            tgg11_VtraceHeader  space47_F;
            tgg11_KbTimeTrace   trceKbTime_F;
        } C_47;
    /* 48 */
        struct trace_record_48
        {
            tgg11_VtraceHeader  space48_F;
            tgg11_KbTimeoutTrace trceKbTimeout_F;
        } C_48;
    /* 50 */
        struct trace_record_50
        {
            tgg11_VtraceHeader  space50_F;
            tgg00_MessType      OmsMessType_F;
            tgg00_MessType2     OmsMessType2_F;
            tgg12_OmsTraceType  OmsTraceType_F;
            tgg12_OmsTraceType2 OmsTraceType2_F;
        } C_50;
    /* 51 */
        struct trace_record_51
        {
            tgg11_VtraceHeader  space51_F;
            tgg12_OmsErrorTrace OmsError_F;
        } C_51;
    /* 52 */
        struct trace_record_52
        {
            tgg11_VtraceHeader  space52_F;
            tgg12_OmsGarbCollTrace OmsGarbColl_F;
        } C_52;
    /* 53 */
        struct trace_record_53
        {
            tgg11_VtraceHeader  space53_F;
            tgg12_OmsFileInfoTrace OmsFileInfo_F;
        } C_53;
    /* 54 */
        struct trace_record_54
        {
            tgg11_VtraceHeader  space54_F;
            tgg12_OmsKeyTrace   OmsKey_F;
        } C_54;
    /* 55 */
        struct trace_record_55
        {
            tgg11_VtraceHeader  space55_F;
            tgg12_OmsOidTrace   OmsOid_F;
        } C_55;
    /* 56 */
        struct trace_record_56
        {
            tgg11_VtraceHeader  space56_F;
            tgg12_OmsPageChainStatTrace OmsPageChainStat_F;
        } C_56;
    /* 57 */
        struct trace_record_57
        {
            tgg11_VtraceHeader  space57_F;
            tgg12_OmsPageStatTrace OmsPageStat_F;
        } C_57;
    /* 58 */
        struct trace_record_58
        {
            tgg11_VtraceHeader  space58_F;
            tgg12_OmsFilenameTrace OmsFilename_F;
        } C_58;
    /* 59 */
        struct trace_record_59
        {
            tgg11_VtraceHeader  space59_F;
            tgg12_OmsPageContainerStatTrace OmsPageConStat_F;
        } C_59;
    /* 60 */
        struct trace_record_60
        {
            tgg11_VtraceHeader  space60_F;
            tgg12_OmsVersionErrorTrace OmsVersionError_F;
        } C_60;
    /* 61 */
        struct trace_record_61
        {
            tgg11_VtraceHeader  space61_F;
            tgg12_OmsRelOidTrace OmsRelOid_F;
        } C_61;
    /* 62 */
        struct trace_record_62
        {
            tgg11_VtraceHeader  space62_F;
            tgg12_OmsTwoKeyTrace OmsTwoKeys_F;
        } C_62;
    /* 63 */
        struct trace_record_63
        {
            tgg11_VtraceHeader  space63_F;
            tgg11_JoinTabIdTrace trceJoin_F;
        } C_63;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Buf          &vtrace_entry           ()  { return this->variant.C_1.vtrace_entry_F; };
    tgg11_VtraceHeader &trceHead               ()  { return this->variant.C_2.trceHead_F; };
    tsp00_Buf          &buf                    ()  { return this->variant.C_2.buf_F; };
    tgg11_VtraceHeader &space3                 ()  { return this->variant.C_3.space3_F; };
    tgg00_MessBlock    &mblock                 ()  { return this->variant.C_3.mblock_F; };
    tgg00_MessBufTrailer &mbl_xt_mtrail          ()  { return this->variant.C_3.mbl_xt_mtrail_F; };
    tgg00_TransContext &mbl_trans              ()  { return this->variant.C_3.mbl_trans_F; };
    tsp00_Int4         &mbl_qual_pos           ()  { return this->variant.C_3.mbl_qual_pos_F; };
    tsp00_Int4         &mbl_data_pos           ()  { return this->variant.C_3.mbl_data_pos_F; };
    tsp00_Int4         &mbl_stack_pos          ()  { return this->variant.C_3.mbl_stack_pos_F; };
    tsp00_Int4         &mbl_trans_pos          ()  { return this->variant.C_3.mbl_trans_pos_F; };
    tsp00_Int4         &mbl_strat_pos          ()  { return this->variant.C_3.mbl_strat_pos_F; };
    tgg11_VtraceHeader &space5                 ()  { return this->variant.C_5.space5_F; };
    net_trace          &net                    ()  { return this->variant.C_5.net_F; };
    tgg11_VtraceHeader &space6                 ()  { return this->variant.C_6.space6_F; };
    ARRAY_TYPESTRING_MSP00(tsp00_Int4, 4) &i4                     ()  { return this->variant.C_6.i4_F; };
    tgg11_VtraceHeader &space8                 ()  { return this->variant.C_8.space8_F; };
    tsp00_C1           &order_layer            ()  { return this->variant.C_8.order_layer_F; };
    tsp00_C1           &order_counter          ()  { return this->variant.C_8.order_counter_F; };
    tsp1_packet_header &order_packet_head      ()  { return this->variant.C_8.order_packet_head_F; };
    tgg11_VtraceHeader &space9                 ()  { return this->variant.C_9.space9_F; };
    tsp1_packet_header &packet_head            ()  { return this->variant.C_9.packet_head_F; };
    tsp1_segment_header &packet_segm_head       ()  { return this->variant.C_9.packet_segm_head_F; };
    tsp1_part_header   &part_head              ()  { return this->variant.C_9.part_head_F; };
    tgg11_VtraceHeader &space10                ()  { return this->variant.C_10.space10_F; };
    tsp1_segment_header &segm_head              ()  { return this->variant.C_10.segm_head_F; };
    tgg11_VtraceHeader &space11                ()  { return this->variant.C_11.space11_F; };
    tsp1_part_header   &packet_part_head       ()  { return this->variant.C_11.packet_part_head_F; };
    tsp00_Line         &packet_part_buf        ()  { return this->variant.C_11.packet_part_buf_F; };
    tgg11_VtraceHeader &space12                ()  { return this->variant.C_12.space12_F; };
    tsp1_packet_ptr    &packet_ptr             ()  { return this->variant.C_12.packet_ptr_F; };
    tgg11_VtraceHeader &space13                ()  { return this->variant.C_13.space13_F; };
    tsp00_Uint1        &io_dev_type            ()  { return this->variant.C_13.io_dev_type_F; };
    tgg00_PageType     &io_pagetype            ()  { return this->variant.C_13.io_pagetype_F; };
    tgg00_PageType2    &io_pagetype2           ()  { return this->variant.C_13.io_pagetype2_F; };
    tsp00_Uint1        &io_buf_no              ()  { return this->variant.C_13.io_buf_no_F; };
    tsp00_PageNo       &io_pno                 ()  { return this->variant.C_13.io_pno_F; };
    tsp00_Int4         &io_dev_offset          ()  { return this->variant.C_13.io_dev_offset_F; };
    tsp00_Int2         &io_dev_no              ()  { return this->variant.C_13.io_dev_no_F; };
    tgg11_VtraceHeader &space15                ()  { return this->variant.C_15.space15_F; };
    tsp00_Int2         &longinfo_cnt           ()  { return this->variant.C_15.longinfo_cnt_F; };
    tgg00_Debug        &longinfo_layer         ()  { return this->variant.C_15.longinfo_layer_F; };
    tgg11_VtraceHeader &space16                ()  { return this->variant.C_16.space16_F; };
    tgg91_SessionNo    &log_session            ()  { return this->variant.C_16.log_session_F; };
    tgg91_TransNo      &log_trans              ()  { return this->variant.C_16.log_trans_F; };
    tgg00_MessType     &log_type               ()  { return this->variant.C_16.log_type_F; };
    tgg00_MessType2    &log_type2              ()  { return this->variant.C_16.log_type2_F; };
    tsp00_Int4         &log_len                ()  { return this->variant.C_16.log_len_F; };
    tgg11_VtraceHeader &space20                ()  { return this->variant.C_20.space20_F; };
    tgg11_BdIntTrace   &trceBdInt              ()  { return this->variant.C_20.trceBdInt_F; };
    tgg11_VtraceHeader &space23                ()  { return this->variant.C_23.space23_F; };
    tgg11_BdAppendRootTrace &trceBdAppendRoot       ()  { return this->variant.C_23.trceBdAppendRoot_F; };
    tgg11_VtraceHeader &space24                ()  { return this->variant.C_24.space24_F; };
    tgg11_BdAppendTransTrace &trceBdAppendTrans      ()  { return this->variant.C_24.trceBdAppendTrans_F; };
    tgg11_VtraceHeader &space25                ()  { return this->variant.C_25.space25_F; };
    tgg11_BdEvalPagesTrace &trceBdEvalPages        ()  { return this->variant.C_25.trceBdEvalPages_F; };
    tgg11_VtraceHeader &space26                ()  { return this->variant.C_26.space26_F; };
    tgg11_BdFilenameTrace &trceBdFilename         ()  { return this->variant.C_26.trceBdFilename_F; };
    tgg11_VtraceHeader &space27                ()  { return this->variant.C_27.space27_F; };
    tgg11_BdKeyTrace   &trceBdKey              ()  { return this->variant.C_27.trceBdKey_F; };
    tgg11_VtraceHeader &space28                ()  { return this->variant.C_28.space28_F; };
    tgg11_BdMergeTrace &trceBdMerge            ()  { return this->variant.C_28.trceBdMerge_F; };
    tgg11_VtraceHeader &space29                ()  { return this->variant.C_29.space29_F; };
    tgg11_BdRenameTrace &trceBdRename           ()  { return this->variant.C_29.trceBdRename_F; };
    tgg11_VtraceHeader &space30                ()  { return this->variant.C_30.space30_F; };
    tgg11_BdRootTrace  &trceBdRoot             ()  { return this->variant.C_30.trceBdRoot_F; };
    tgg11_VtraceHeader &space31                ()  { return this->variant.C_31.space31_F; };
    tgg11_BdTwoKeysTrace &trceBdTwoKeys          ()  { return this->variant.C_31.trceBdTwoKeys_F; };
    tgg11_VtraceHeader &space32                ()  { return this->variant.C_32.space32_F; };
    tgg11_BdVerifyTrace &trceBdVerify           ()  { return this->variant.C_32.trceBdVerify_F; };
    tgg11_VtraceHeader &space33                ()  { return this->variant.C_33.space33_F; };
    tgg11_BdWriteStrTrace &trceBdWriteStr         ()  { return this->variant.C_33.trceBdWriteStr_F; };
    tgg11_VtraceHeader &space40                ()  { return this->variant.C_40.space40_F; };
    tgg11_KbTrace      &trceKb                 ()  { return this->variant.C_40.trceKb_F; };
    tgg11_VtraceHeader &space41                ()  { return this->variant.C_41.space41_F; };
    tgg11_KbConsistViewTrace &trceKbConsistView      ()  { return this->variant.C_41.trceKbConsistView_F; };
    tgg11_VtraceHeader &space42                ()  { return this->variant.C_42.space42_F; };
    tgg11_KbDateTimeTrace &trceKbDateTime         ()  { return this->variant.C_42.trceKbDateTime_F; };
    tgg11_VtraceHeader &space43                ()  { return this->variant.C_43.space43_F; };
    tgg11_KbLockTrace  &trceKbLock             ()  { return this->variant.C_43.trceKbLock_F; };
    tgg11_VtraceHeader &space44                ()  { return this->variant.C_44.space44_F; };
    tgg11_KbRedoTrace  &trceKbRedo             ()  { return this->variant.C_44.trceKbRedo_F; };
    tgg11_VtraceHeader &space45                ()  { return this->variant.C_45.space45_F; };
    tgg11_KbTabIdTrace &trceKbTabId            ()  { return this->variant.C_45.trceKbTabId_F; };
    tgg11_VtraceHeader &space46                ()  { return this->variant.C_46.space46_F; };
    tgg11_KbTabKeyTrace &trceKbTabKey           ()  { return this->variant.C_46.trceKbTabKey_F; };
    tgg11_VtraceHeader &space47                ()  { return this->variant.C_47.space47_F; };
    tgg11_KbTimeTrace  &trceKbTime             ()  { return this->variant.C_47.trceKbTime_F; };
    tgg11_VtraceHeader &space48                ()  { return this->variant.C_48.space48_F; };
    tgg11_KbTimeoutTrace &trceKbTimeout          ()  { return this->variant.C_48.trceKbTimeout_F; };
    tgg11_VtraceHeader &space50                ()  { return this->variant.C_50.space50_F; };
    tgg00_MessType     &OmsMessType            ()  { return this->variant.C_50.OmsMessType_F; };
    tgg00_MessType2    &OmsMessType2           ()  { return this->variant.C_50.OmsMessType2_F; };
    tgg12_OmsTraceType &OmsTraceType           ()  { return this->variant.C_50.OmsTraceType_F; };
    tgg12_OmsTraceType2 &OmsTraceType2          ()  { return this->variant.C_50.OmsTraceType2_F; };
    tgg11_VtraceHeader &space51                ()  { return this->variant.C_51.space51_F; };
    tgg12_OmsErrorTrace &OmsError               ()  { return this->variant.C_51.OmsError_F; };
    tgg11_VtraceHeader &space52                ()  { return this->variant.C_52.space52_F; };
    tgg12_OmsGarbCollTrace &OmsGarbColl            ()  { return this->variant.C_52.OmsGarbColl_F; };
    tgg11_VtraceHeader &space53                ()  { return this->variant.C_53.space53_F; };
    tgg12_OmsFileInfoTrace &OmsFileInfo            ()  { return this->variant.C_53.OmsFileInfo_F; };
    tgg11_VtraceHeader &space54                ()  { return this->variant.C_54.space54_F; };
    tgg12_OmsKeyTrace  &OmsKey                 ()  { return this->variant.C_54.OmsKey_F; };
    tgg11_VtraceHeader &space55                ()  { return this->variant.C_55.space55_F; };
    tgg12_OmsOidTrace  &OmsOid                 ()  { return this->variant.C_55.OmsOid_F; };
    tgg11_VtraceHeader &space56                ()  { return this->variant.C_56.space56_F; };
    tgg12_OmsPageChainStatTrace &OmsPageChainStat       ()  { return this->variant.C_56.OmsPageChainStat_F; };
    tgg11_VtraceHeader &space57                ()  { return this->variant.C_57.space57_F; };
    tgg12_OmsPageStatTrace &OmsPageStat            ()  { return this->variant.C_57.OmsPageStat_F; };
    tgg11_VtraceHeader &space58                ()  { return this->variant.C_58.space58_F; };
    tgg12_OmsFilenameTrace &OmsFilename            ()  { return this->variant.C_58.OmsFilename_F; };
    tgg11_VtraceHeader &space59                ()  { return this->variant.C_59.space59_F; };
    tgg12_OmsPageContainerStatTrace &OmsPageConStat         ()  { return this->variant.C_59.OmsPageConStat_F; };
    tgg11_VtraceHeader &space60                ()  { return this->variant.C_60.space60_F; };
    tgg12_OmsVersionErrorTrace &OmsVersionError        ()  { return this->variant.C_60.OmsVersionError_F; };
    tgg11_VtraceHeader &space61                ()  { return this->variant.C_61.space61_F; };
    tgg12_OmsRelOidTrace &OmsRelOid              ()  { return this->variant.C_61.OmsRelOid_F; };
    tgg11_VtraceHeader &space62                ()  { return this->variant.C_62.space62_F; };
    tgg12_OmsTwoKeyTrace &OmsTwoKeys             ()  { return this->variant.C_62.OmsTwoKeys_F; };
    tgg11_VtraceHeader &space63                ()  { return this->variant.C_63.space63_F; };
    tgg11_JoinTabIdTrace &trceJoin               ()  { return this->variant.C_63.trceJoin_F; };
    /* const accessor functions */
    const tsp00_Buf    &vtrace_entry           () const  { return this->variant.C_1.vtrace_entry_F; };
    const tgg11_VtraceHeader &trceHead               () const  { return this->variant.C_2.trceHead_F; };
    const tsp00_Buf    &buf                    () const  { return this->variant.C_2.buf_F; };
    const tgg11_VtraceHeader &space3                 () const  { return this->variant.C_3.space3_F; };
    const tgg00_MessBlock &mblock                 () const  { return this->variant.C_3.mblock_F; };
    const tgg00_MessBufTrailer &mbl_xt_mtrail          () const  { return this->variant.C_3.mbl_xt_mtrail_F; };
    const tgg00_TransContext &mbl_trans              () const  { return this->variant.C_3.mbl_trans_F; };
    const tsp00_Int4   &mbl_qual_pos           () const  { return this->variant.C_3.mbl_qual_pos_F; };
    const tsp00_Int4   &mbl_data_pos           () const  { return this->variant.C_3.mbl_data_pos_F; };
    const tsp00_Int4   &mbl_stack_pos          () const  { return this->variant.C_3.mbl_stack_pos_F; };
    const tsp00_Int4   &mbl_trans_pos          () const  { return this->variant.C_3.mbl_trans_pos_F; };
    const tsp00_Int4   &mbl_strat_pos          () const  { return this->variant.C_3.mbl_strat_pos_F; };
    const tgg11_VtraceHeader &space5                 () const  { return this->variant.C_5.space5_F; };
    const net_trace    &net                    () const  { return this->variant.C_5.net_F; };
    const tgg11_VtraceHeader &space6                 () const  { return this->variant.C_6.space6_F; };
    const ARRAY_TYPESTRING_MSP00(tsp00_Int4, 4) &i4                     () const  { return this->variant.C_6.i4_F; };
    const tgg11_VtraceHeader &space8                 () const  { return this->variant.C_8.space8_F; };
    const tsp00_C1     &order_layer            () const  { return this->variant.C_8.order_layer_F; };
    const tsp00_C1     &order_counter          () const  { return this->variant.C_8.order_counter_F; };
    const tsp1_packet_header &order_packet_head      () const  { return this->variant.C_8.order_packet_head_F; };
    const tgg11_VtraceHeader &space9                 () const  { return this->variant.C_9.space9_F; };
    const tsp1_packet_header &packet_head            () const  { return this->variant.C_9.packet_head_F; };
    const tsp1_segment_header &packet_segm_head       () const  { return this->variant.C_9.packet_segm_head_F; };
    const tsp1_part_header &part_head              () const  { return this->variant.C_9.part_head_F; };
    const tgg11_VtraceHeader &space10                () const  { return this->variant.C_10.space10_F; };
    const tsp1_segment_header &segm_head              () const  { return this->variant.C_10.segm_head_F; };
    const tgg11_VtraceHeader &space11                () const  { return this->variant.C_11.space11_F; };
    const tsp1_part_header &packet_part_head       () const  { return this->variant.C_11.packet_part_head_F; };
    const tsp00_Line   &packet_part_buf        () const  { return this->variant.C_11.packet_part_buf_F; };
    const tgg11_VtraceHeader &space12                () const  { return this->variant.C_12.space12_F; };
    const tsp1_packet_ptr &packet_ptr             () const  { return this->variant.C_12.packet_ptr_F; };
    const tgg11_VtraceHeader &space13                () const  { return this->variant.C_13.space13_F; };
    const tsp00_Uint1  &io_dev_type            () const  { return this->variant.C_13.io_dev_type_F; };
    const tgg00_PageType &io_pagetype            () const  { return this->variant.C_13.io_pagetype_F; };
    const tgg00_PageType2 &io_pagetype2           () const  { return this->variant.C_13.io_pagetype2_F; };
    const tsp00_Uint1  &io_buf_no              () const  { return this->variant.C_13.io_buf_no_F; };
    const tsp00_PageNo &io_pno                 () const  { return this->variant.C_13.io_pno_F; };
    const tsp00_Int4   &io_dev_offset          () const  { return this->variant.C_13.io_dev_offset_F; };
    const tsp00_Int2   &io_dev_no              () const  { return this->variant.C_13.io_dev_no_F; };
    const tgg11_VtraceHeader &space15                () const  { return this->variant.C_15.space15_F; };
    const tsp00_Int2   &longinfo_cnt           () const  { return this->variant.C_15.longinfo_cnt_F; };
    const tgg00_Debug  &longinfo_layer         () const  { return this->variant.C_15.longinfo_layer_F; };
    const tgg11_VtraceHeader &space16                () const  { return this->variant.C_16.space16_F; };
    const tgg91_SessionNo &log_session            () const  { return this->variant.C_16.log_session_F; };
    const tgg91_TransNo &log_trans              () const  { return this->variant.C_16.log_trans_F; };
    const tgg00_MessType &log_type               () const  { return this->variant.C_16.log_type_F; };
    const tgg00_MessType2 &log_type2              () const  { return this->variant.C_16.log_type2_F; };
    const tsp00_Int4   &log_len                () const  { return this->variant.C_16.log_len_F; };
    const tgg11_VtraceHeader &space20                () const  { return this->variant.C_20.space20_F; };
    const tgg11_BdIntTrace &trceBdInt              () const  { return this->variant.C_20.trceBdInt_F; };
    const tgg11_VtraceHeader &space23                () const  { return this->variant.C_23.space23_F; };
    const tgg11_BdAppendRootTrace &trceBdAppendRoot       () const  { return this->variant.C_23.trceBdAppendRoot_F; };
    const tgg11_VtraceHeader &space24                () const  { return this->variant.C_24.space24_F; };
    const tgg11_BdAppendTransTrace &trceBdAppendTrans      () const  { return this->variant.C_24.trceBdAppendTrans_F; };
    const tgg11_VtraceHeader &space25                () const  { return this->variant.C_25.space25_F; };
    const tgg11_BdEvalPagesTrace &trceBdEvalPages        () const  { return this->variant.C_25.trceBdEvalPages_F; };
    const tgg11_VtraceHeader &space26                () const  { return this->variant.C_26.space26_F; };
    const tgg11_BdFilenameTrace &trceBdFilename         () const  { return this->variant.C_26.trceBdFilename_F; };
    const tgg11_VtraceHeader &space27                () const  { return this->variant.C_27.space27_F; };
    const tgg11_BdKeyTrace &trceBdKey              () const  { return this->variant.C_27.trceBdKey_F; };
    const tgg11_VtraceHeader &space28                () const  { return this->variant.C_28.space28_F; };
    const tgg11_BdMergeTrace &trceBdMerge            () const  { return this->variant.C_28.trceBdMerge_F; };
    const tgg11_VtraceHeader &space29                () const  { return this->variant.C_29.space29_F; };
    const tgg11_BdRenameTrace &trceBdRename           () const  { return this->variant.C_29.trceBdRename_F; };
    const tgg11_VtraceHeader &space30                () const  { return this->variant.C_30.space30_F; };
    const tgg11_BdRootTrace &trceBdRoot             () const  { return this->variant.C_30.trceBdRoot_F; };
    const tgg11_VtraceHeader &space31                () const  { return this->variant.C_31.space31_F; };
    const tgg11_BdTwoKeysTrace &trceBdTwoKeys          () const  { return this->variant.C_31.trceBdTwoKeys_F; };
    const tgg11_VtraceHeader &space32                () const  { return this->variant.C_32.space32_F; };
    const tgg11_BdVerifyTrace &trceBdVerify           () const  { return this->variant.C_32.trceBdVerify_F; };
    const tgg11_VtraceHeader &space33                () const  { return this->variant.C_33.space33_F; };
    const tgg11_BdWriteStrTrace &trceBdWriteStr         () const  { return this->variant.C_33.trceBdWriteStr_F; };
    const tgg11_VtraceHeader &space40                () const  { return this->variant.C_40.space40_F; };
    const tgg11_KbTrace &trceKb                 () const  { return this->variant.C_40.trceKb_F; };
    const tgg11_VtraceHeader &space41                () const  { return this->variant.C_41.space41_F; };
    const tgg11_KbConsistViewTrace &trceKbConsistView      () const  { return this->variant.C_41.trceKbConsistView_F; };
    const tgg11_VtraceHeader &space42                () const  { return this->variant.C_42.space42_F; };
    const tgg11_KbDateTimeTrace &trceKbDateTime         () const  { return this->variant.C_42.trceKbDateTime_F; };
    const tgg11_VtraceHeader &space43                () const  { return this->variant.C_43.space43_F; };
    const tgg11_KbLockTrace &trceKbLock             () const  { return this->variant.C_43.trceKbLock_F; };
    const tgg11_VtraceHeader &space44                () const  { return this->variant.C_44.space44_F; };
    const tgg11_KbRedoTrace &trceKbRedo             () const  { return this->variant.C_44.trceKbRedo_F; };
    const tgg11_VtraceHeader &space45                () const  { return this->variant.C_45.space45_F; };
    const tgg11_KbTabIdTrace &trceKbTabId            () const  { return this->variant.C_45.trceKbTabId_F; };
    const tgg11_VtraceHeader &space46                () const  { return this->variant.C_46.space46_F; };
    const tgg11_KbTabKeyTrace &trceKbTabKey           () const  { return this->variant.C_46.trceKbTabKey_F; };
    const tgg11_VtraceHeader &space47                () const  { return this->variant.C_47.space47_F; };
    const tgg11_KbTimeTrace &trceKbTime             () const  { return this->variant.C_47.trceKbTime_F; };
    const tgg11_VtraceHeader &space48                () const  { return this->variant.C_48.space48_F; };
    const tgg11_KbTimeoutTrace &trceKbTimeout          () const  { return this->variant.C_48.trceKbTimeout_F; };
    const tgg11_VtraceHeader &space50                () const  { return this->variant.C_50.space50_F; };
    const tgg00_MessType &OmsMessType            () const  { return this->variant.C_50.OmsMessType_F; };
    const tgg00_MessType2 &OmsMessType2           () const  { return this->variant.C_50.OmsMessType2_F; };
    const tgg12_OmsTraceType &OmsTraceType           () const  { return this->variant.C_50.OmsTraceType_F; };
    const tgg12_OmsTraceType2 &OmsTraceType2          () const  { return this->variant.C_50.OmsTraceType2_F; };
    const tgg11_VtraceHeader &space51                () const  { return this->variant.C_51.space51_F; };
    const tgg12_OmsErrorTrace &OmsError               () const  { return this->variant.C_51.OmsError_F; };
    const tgg11_VtraceHeader &space52                () const  { return this->variant.C_52.space52_F; };
    const tgg12_OmsGarbCollTrace &OmsGarbColl            () const  { return this->variant.C_52.OmsGarbColl_F; };
    const tgg11_VtraceHeader &space53                () const  { return this->variant.C_53.space53_F; };
    const tgg12_OmsFileInfoTrace &OmsFileInfo            () const  { return this->variant.C_53.OmsFileInfo_F; };
    const tgg11_VtraceHeader &space54                () const  { return this->variant.C_54.space54_F; };
    const tgg12_OmsKeyTrace &OmsKey                 () const  { return this->variant.C_54.OmsKey_F; };
    const tgg11_VtraceHeader &space55                () const  { return this->variant.C_55.space55_F; };
    const tgg12_OmsOidTrace &OmsOid                 () const  { return this->variant.C_55.OmsOid_F; };
    const tgg11_VtraceHeader &space56                () const  { return this->variant.C_56.space56_F; };
    const tgg12_OmsPageChainStatTrace &OmsPageChainStat       () const  { return this->variant.C_56.OmsPageChainStat_F; };
    const tgg11_VtraceHeader &space57                () const  { return this->variant.C_57.space57_F; };
    const tgg12_OmsPageStatTrace &OmsPageStat            () const  { return this->variant.C_57.OmsPageStat_F; };
    const tgg11_VtraceHeader &space58                () const  { return this->variant.C_58.space58_F; };
    const tgg12_OmsFilenameTrace &OmsFilename            () const  { return this->variant.C_58.OmsFilename_F; };
    const tgg11_VtraceHeader &space59                () const  { return this->variant.C_59.space59_F; };
    const tgg12_OmsPageContainerStatTrace &OmsPageConStat         () const  { return this->variant.C_59.OmsPageConStat_F; };
    const tgg11_VtraceHeader &space60                () const  { return this->variant.C_60.space60_F; };
    const tgg12_OmsVersionErrorTrace &OmsVersionError        () const  { return this->variant.C_60.OmsVersionError_F; };
    const tgg11_VtraceHeader &space61                () const  { return this->variant.C_61.space61_F; };
    const tgg12_OmsRelOidTrace &OmsRelOid              () const  { return this->variant.C_61.OmsRelOid_F; };
    const tgg11_VtraceHeader &space62                () const  { return this->variant.C_62.space62_F; };
    const tgg12_OmsTwoKeyTrace &OmsTwoKeys             () const  { return this->variant.C_62.OmsTwoKeys_F; };
    const tgg11_VtraceHeader &space63                () const  { return this->variant.C_63.space63_F; };
    const tgg11_JoinTabIdTrace &trceJoin               () const  { return this->variant.C_63.trceJoin_F; };
#endif    /* defined (__cplusplus) */
} trace_record;

typedef struct                     t_aux_ptr
{
    union
    {
    /* false */
        struct t_aux_ptr_false
        {
            tsp00_MoveObjPtr    x_moveobj_ptr_F;
        } C_false;
    /* true */
        struct t_aux_ptr_true
        {
            tgg00_DataPartPtr   x_data_ptr_F;
        } C_true;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_MoveObjPtr   &x_moveobj_ptr          ()  { return this->variant.C_false.x_moveobj_ptr_F; };
    tgg00_DataPartPtr  &x_data_ptr             ()  { return this->variant.C_true.x_data_ptr_F; };
    /* const accessor functions */
    const tsp00_MoveObjPtr &x_moveobj_ptr          () const  { return this->variant.C_false.x_moveobj_ptr_F; };
    const tgg00_DataPartPtr &x_data_ptr             () const  { return this->variant.C_true.x_data_ptr_F; };
#endif    /* defined (__cplusplus) */
} t_aux_ptr;
typedef struct tut_terminal tut_terminal;
typedef tut_terminal              *t_TermAddr;
typedef struct tut_vf_fileref tut_vf_fileref;
typedef tut_vf_fileref            *t_ProtAddr;

typedef struct                     t_DisplState
{
    t_TermAddr          dsTerm;
    t_ProtAddr          dsProt;
    tsp00_Int4          dsMaxBuflength;
    tut_pfkey           dsPfkey;
    pasbool             dsTdbufWanted;
    pasbool             dsIsMinbuf;
    tsp00_C1            dsLeaveFunctSign;
} t_DisplState;

struct txt02_TemplateDummy {
    arrow_type           dummy_arrow_type;
    net_event            dummy_net_event;
};


#endif
