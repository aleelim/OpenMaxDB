
/* some common prolog for every module
 */

#ifndef VAK262_H
#define VAK262_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
#endif

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_1_H
#include "gsp03_1.h"
#endif

#ifndef VSP008_H
#include "vsp008.h"
#endif

#ifndef GGG01_H
#include "ggg01.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define cak262_all_base                true
#define cak262_is_column_map           true
#define cak262_old_flag                      1000
#define cak262_max_pos_info            (2 * MAX_COL_PER_TAB_GG00)
#define cak262is_create_trigger        true
#define cak262_rc_digits                        5
#define cak262_count_digits                    10
#define cak262_max_errormsg                    80
#define cak262_internalTriggerOffset           10
#define c_is_rollback                  true
#define c_IsTrigger                    true
#define c_IsDBFunc                     true
#define c_localVariables               true

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef tgg00_SelectFieldsParam   *tak262_SelectFieldsParamPtr;
typedef tak_dml_info              *tak262_dmli_ptr;
typedef tak_dfarr                 *tak262_dfarr_ptr;

typedef struct                     tak262CharMapDatatype
{
    union
    {
    /* true */
        struct tak262CharMapDatatype_true
        {
            tsp00_DataType      dt_F;
        } C_true;
    /* false */
        struct tak262CharMapDatatype_false
        {
            tsp00_C1            c_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_DataType     &dt                     ()  { return this->variant.C_true.dt_F; };
    tsp00_C1           &c                      ()  { return this->variant.C_false.c_F; };
    /* const accessor functions */
    const tsp00_DataType &dt                     () const  { return this->variant.C_true.dt_F; };
    const tsp00_C1     &c                      () const  { return this->variant.C_false.c_F; };
#endif    /* defined (__cplusplus) */
} tak262CharMapDatatype;

typedef struct                     tak262compile_glob
{
    tsp00_Int4          cp_stmt_no;
    tsp00_Int4          cp_first_var_pos;
    tsp00_Int4          cp_first_param_idx;
    tsp00_Int4          cp_rec_pos;
    tsp00_Int4          cp_cnt_tables;
    tsp00_Int4          cp_cursor_pos;
    tsp00_Int4          cp_returnPos;
    tsp00_Int4          cp_returnLen;
    tak00_scolinf       cp_returnColin;
    tak00_colinfo_ptr   cp_returnCol;
    tak_method_debuginfo *cp_pDebugInfo;
    tak_method_debuginfo *cp_pDebugColMap;
    tak_sysbufferaddress cp_trig_ptr;
    tsp00_C2            cp_trig_kind;
    pasbool             cp_ins_trigger;
    pasbool             cp_upd_trigger;
    pasbool             cp_del_trigger;
    pasbool             cp_isCursorDBProc;
    pasbool             cp_unknownOutLen;
    pasbool             cp_containsSQL;
    pasbool             cp_returnFound;
    tsp00_DbObjectType  cp_procType;
    tgg00_Surrogate     cp_trigTabid;
    tgg00_Surrogate     cp_varTabId;
    tgg00_Surrogate     cp_procId;
    tsp00_KnlIdentifier cp_tablen;
    tsp00_KnlIdentifier cp_colname;
    tak_ap_node         cp_node;
    tak_sysbufferaddress cp_base_table;
    tak_columnset       cp_out_params;
    SET_VAR_MSP00 (           cp_const_params, int, cak_max_param_index, 129);
    ARRAY_VAR_MSP00 (         cp_pos_info, tsp00_Int2, cak262_max_pos_info);
} tak262compile_glob;

typedef struct                     tak262LoopInfo
{
    tsp00_Int4          lp_ConditionStackEntry;
    tsp00_Int4          lp_BreakStackEntry;
    tsp00_Int4          lp_TryCatchLevel;
    pasbool             lp_InLoop;
} tak262LoopInfo;

typedef struct                     tak262DebugExecuteInfo
{
    integer             dei_type;
    tsp00_Int4          dei_position;
    tsp00_Int4          dei_breakPos;
    tsp00_KnlIdentifier dei_identifier1;
    tsp00_KnlIdentifier dei_identifier2;
} tak262DebugExecuteInfo;

typedef struct                     tak262trigger_lkey
{
    union
    {
    /* 1 */
        struct tak262trigger_lkey_1
        {
            tsp00_Int2          r_len_F;
            tsp00_Int2          k_len_F;
            tsp00_Int2          k_f1_F;
            tsp00_Int2          k_f2_F;
            tsp00_C4            tg_c4_F;
            tgg00_Surrogate     tg_tabid_F;
            tsp00_C2            tg_link_F;
        } C_1;
    /* 2 */
        struct tak262trigger_lkey_2
        {
            tsp00_Int2          r1_len_F;
            tsp00_Int2          k1_len_F;
            tsp00_Int2          k1_f1_F;
            tsp00_Int2          k1_f2_F;
            tsp00_C14           c14_F;
        } C_2;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Int2         &r_len                  ()  { return this->variant.C_1.r_len_F; };
    tsp00_Int2         &k_len                  ()  { return this->variant.C_1.k_len_F; };
    tsp00_Int2         &k_f1                   ()  { return this->variant.C_1.k_f1_F; };
    tsp00_Int2         &k_f2                   ()  { return this->variant.C_1.k_f2_F; };
    tsp00_C4           &tg_c4                  ()  { return this->variant.C_1.tg_c4_F; };
    tgg00_Surrogate    &tg_tabid               ()  { return this->variant.C_1.tg_tabid_F; };
    tsp00_C2           &tg_link                ()  { return this->variant.C_1.tg_link_F; };
    tsp00_Int2         &r1_len                 ()  { return this->variant.C_2.r1_len_F; };
    tsp00_Int2         &k1_len                 ()  { return this->variant.C_2.k1_len_F; };
    tsp00_Int2         &k1_f1                  ()  { return this->variant.C_2.k1_f1_F; };
    tsp00_Int2         &k1_f2                  ()  { return this->variant.C_2.k1_f2_F; };
    tsp00_C14          &c14                    ()  { return this->variant.C_2.c14_F; };
    /* const accessor functions */
    const tsp00_Int2   &r_len                  () const  { return this->variant.C_1.r_len_F; };
    const tsp00_Int2   &k_len                  () const  { return this->variant.C_1.k_len_F; };
    const tsp00_Int2   &k_f1                   () const  { return this->variant.C_1.k_f1_F; };
    const tsp00_Int2   &k_f2                   () const  { return this->variant.C_1.k_f2_F; };
    const tsp00_C4     &tg_c4                  () const  { return this->variant.C_1.tg_c4_F; };
    const tgg00_Surrogate &tg_tabid               () const  { return this->variant.C_1.tg_tabid_F; };
    const tsp00_C2     &tg_link                () const  { return this->variant.C_1.tg_link_F; };
    const tsp00_Int2   &r1_len                 () const  { return this->variant.C_2.r1_len_F; };
    const tsp00_Int2   &k1_len                 () const  { return this->variant.C_2.k1_len_F; };
    const tsp00_Int2   &k1_f1                  () const  { return this->variant.C_2.k1_f1_F; };
    const tsp00_Int2   &k1_f2                  () const  { return this->variant.C_2.k1_f2_F; };
    const tsp00_C14    &c14                    () const  { return this->variant.C_2.c14_F; };
#endif    /* defined (__cplusplus) */
} tak262trigger_lkey;
typedef ARRAY_TYPE_MSP00 (         tak262TriggerParamBuffer, tsp00_Buf, 3);


#endif
