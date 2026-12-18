
/* some common prolog for every module
 */

#ifndef VAK15_H
#define VAK15_H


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

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK40_H
#include "gak40.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define cak15_level_cmd_no_len                 10
#define cak15_fixed4_size                       4
#define cak15_fixed6_size                       5
#define save_scheme_keylen                     15
#define pos_cmd_cnt                    (cgg_rec_key_offset + 7)
#define pos_context                    (cgg_rec_key_offset + 16)
#define pos_errorcode                  (cgg_rec_key_offset + 18)
#define pos_sqlcmd                     (cgg_rec_key_offset + 22)    /* PTS 1107988 */
#define pos_type                       (cgg_rec_key_offset + 24)    /* PTS 1110528 */
#define pos_tabletype                  (cgg_rec_key_offset + 33)    /* PTS 1110528 */
#define pos_owner                      (cgg_rec_key_offset + 42)    /* PTS 1110528 */
#define c_release_packet               true
#define c_unknown_sequence             true
#define c_is_rollback                  true
#define into_table1                     " (LEVEL FIXED(6), CMD_NO FIXED(6), SEQ_NO FIXED(6)"
#define into_table2                     ", CONSTRAINT SCHEM_SAV_PK PRIMARY KEY (LEVEL,     "
#define into_table3                     "CMD_NO, SEQ_NO), DT_FORMAT CHAR BYTE, OWNER       "
#define into_table4                     " CHAR (64) ASCII  , TABLENAME CHAR(64) ASCII  ,   "
#define into_table5                     " ERROR_CODE FIXED (4), SQLCMD CHAR(1) ASCII,      "    /* PTS 1107988 */
#define into_table6                     " TYPE CHAR(8) ASCII, TABLETYPE CHAR(8) ASCII,     "    /* PTS 1110528 */
#define into_table7                     " CMD  CHAR(254) ASCII   )                         "
#define into_utable1                    "     (LEVEL FIXED(6), CMD_NO FIXED(6), SEQ_NO     "
#define into_utable2                    "FIXED(6), CONSTRAINT SCHEM_SAV_PK PRIMARY KEY     "
#define into_utable3                    "(LEVEL,CMD_NO,SEQ_NO), DT_FORMAT CHAR BYTE, OWNER "
#define into_utable4                    " CHAR (32) UNICODE, TABLENAME CHAR(32) UNICODE,   "
#define into_utable5                    " ERROR_CODE FIXED (4), SQLCMD CHAR(1) ASCII,      "    /* PTS 1107988 */
#define into_utable6                    " TYPE CHAR(8) ASCII, TABLETYPE CHAR(8) ASCII,     "    /* PTS 1110528 */
#define into_utable7                    " CMD  CHAR(127) UNICODE )                         "

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tak15_priv_gen_mode_Enum
{
    all_priv,
    all_grant_priv,
    col_sel_priv,
    col_sel_grant_priv,
    col_upd_priv,
    col_upd_grant_priv,
    next_priv
} tak15_priv_gen_mode_Enum;
typedef tak15_priv_gen_mode_Enum tak15_priv_gen_mode_Param;
typedef ENUM_TYPE_MSP00 (          tak15_priv_gen_mode, tak15_priv_gen_mode_Enum, next_priv, unsigned char);

typedef struct                     tak15_top_sort_info
{
    union
    {
    /* 1 */
        struct tak15_top_sort_info_1
        {
            tgg00_Rec           rec_buf_F;
        } C_1;
    /* 2 */
        struct tak15_top_sort_info_2
        {
            tsp00_Int2          rec1_len_F;
            tsp00_Int2          key1_len_F;
            tsp00_Int2          varcol_offset1_F;
            tsp00_Int2          varcol_cnt1_F;
            tgg00_Surrogate     pk_tabid_F;
            tgg00_Surrogate     fk_tabid_F;
        } C_2;
    /* 3 */
        struct tak15_top_sort_info_3
        {
            tsp00_Int2          rec2_len_F;
            tsp00_Int2          key2_len_F;
            tsp00_Int2          varcol_offset2_F;
            tsp00_Int2          varcol_cnt2_F;
            tsp00_C4            mask_F;
            tgg00_Surrogate     tabid_F;
            tsp00_Int4          pred_cnt_F;
            tgg00_ServerdbNo    tabsite_F;
        } C_3;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tgg00_Rec          &rec_buf                ()  { return this->variant.C_1.rec_buf_F; };
    tsp00_Int2         &rec1_len               ()  { return this->variant.C_2.rec1_len_F; };
    tsp00_Int2         &key1_len               ()  { return this->variant.C_2.key1_len_F; };
    tsp00_Int2         &varcol_offset1         ()  { return this->variant.C_2.varcol_offset1_F; };
    tsp00_Int2         &varcol_cnt1            ()  { return this->variant.C_2.varcol_cnt1_F; };
    tgg00_Surrogate    &pk_tabid               ()  { return this->variant.C_2.pk_tabid_F; };
    tgg00_Surrogate    &fk_tabid               ()  { return this->variant.C_2.fk_tabid_F; };
    tsp00_Int2         &rec2_len               ()  { return this->variant.C_3.rec2_len_F; };
    tsp00_Int2         &key2_len               ()  { return this->variant.C_3.key2_len_F; };
    tsp00_Int2         &varcol_offset2         ()  { return this->variant.C_3.varcol_offset2_F; };
    tsp00_Int2         &varcol_cnt2            ()  { return this->variant.C_3.varcol_cnt2_F; };
    tsp00_C4           &mask                   ()  { return this->variant.C_3.mask_F; };
    tgg00_Surrogate    &tabid                  ()  { return this->variant.C_3.tabid_F; };
    tsp00_Int4         &pred_cnt               ()  { return this->variant.C_3.pred_cnt_F; };
    tgg00_ServerdbNo   &tabsite                ()  { return this->variant.C_3.tabsite_F; };
    /* const accessor functions */
    const tgg00_Rec    &rec_buf                () const  { return this->variant.C_1.rec_buf_F; };
    const tsp00_Int2   &rec1_len               () const  { return this->variant.C_2.rec1_len_F; };
    const tsp00_Int2   &key1_len               () const  { return this->variant.C_2.key1_len_F; };
    const tsp00_Int2   &varcol_offset1         () const  { return this->variant.C_2.varcol_offset1_F; };
    const tsp00_Int2   &varcol_cnt1            () const  { return this->variant.C_2.varcol_cnt1_F; };
    const tgg00_Surrogate &pk_tabid               () const  { return this->variant.C_2.pk_tabid_F; };
    const tgg00_Surrogate &fk_tabid               () const  { return this->variant.C_2.fk_tabid_F; };
    const tsp00_Int2   &rec2_len               () const  { return this->variant.C_3.rec2_len_F; };
    const tsp00_Int2   &key2_len               () const  { return this->variant.C_3.key2_len_F; };
    const tsp00_Int2   &varcol_offset2         () const  { return this->variant.C_3.varcol_offset2_F; };
    const tsp00_Int2   &varcol_cnt2            () const  { return this->variant.C_3.varcol_cnt2_F; };
    const tsp00_C4     &mask                   () const  { return this->variant.C_3.mask_F; };
    const tgg00_Surrogate &tabid                  () const  { return this->variant.C_3.tabid_F; };
    const tsp00_Int4   &pred_cnt               () const  { return this->variant.C_3.pred_cnt_F; };
    const tgg00_ServerdbNo &tabsite                () const  { return this->variant.C_3.tabsite_F; };
#endif    /* defined (__cplusplus) */
} tak15_top_sort_info;

typedef struct                     tak15_top_sort_record
{
    tgg00_FileId        tps_queue_tree;
    tsp00_Int4          tps_queue_cnt;
    integer             tps_pos;
    tgg00_BdSetResultRecord tps_set_result;
    tgg00_FilePos       tps_tree_pos;
    tak15_top_sort_info tps_rec;
} tak15_top_sort_record;

struct tak15_TemplateDummy {
    tak15_priv_gen_mode  dummy_tak15_priv_gen_mode;
};


#endif
