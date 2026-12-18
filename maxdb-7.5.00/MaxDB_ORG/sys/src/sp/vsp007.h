
/* some common prolog for every module
 */

#ifndef VSP007_H
#define VSP007_H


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

#define csp7_mult_index_cnt                   320
#define mxsp7_colname_buf                   20655    /* sizeof (tsp7_table_fields  +       */
    /*                              (255 * (len1 + identifier64)       */
#define mxsp7_indexname_buf                 35640    /* sizeof (tsp7_desc_single_index  +  */
    /*                              sizeof (tsp7_desc_mult_index    +  */
    /*                              320 * (len1 + identifier64)        */
#define mxsp7_auditname_buf                 35640    /* 255 * sizeof (tsp7_c_aud_col_desc  */
    /*                              +                                  */
    /*                              255 * (len1 + identifier64)        */

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef tsp00_C48                  tsp7_bdinfo;

typedef enum tsp7_default_Enum
{
    sp7_no_default,
    sp7_default_user,
    sp7_default_usergroup,
    sp7_default_date,
    sp7_default_time,
    sp7_default_stamp,
    sp7_default_timestamp,
    sp7_default_uid,
    sp7_default_true,
    sp7_default_false,
    sp7_other_default,
    sp7_default_serial,
    sp7_default_utcdate,
    sp7_default_utcdiff,
    sp7_default_timezone,
    sp7_default_sysdba
} tsp7_default_Enum;
typedef tsp7_default_Enum tsp7_default_Param;
typedef ENUM_TYPE_MSP00 (          tsp7_default, tsp7_default_Enum, sp7_default_sysdba, unsigned char);

typedef enum tsp7_len_type_Enum
{
    sp7_fix_len,
    sp7_var_len,
    sp7_var_len_long
} tsp7_len_type_Enum;
typedef tsp7_len_type_Enum tsp7_len_type_Param;
typedef ENUM_TYPE_MSP00 (          tsp7_len_type, tsp7_len_type_Enum, sp7_var_len_long, unsigned char);

typedef struct                     tsp7_ffield_info
{
    tsp00_Int2          sp7fi_stmt_col_no;
    tsp00_DataType      sp7fi_data_type;
    tsp00_Uint1         sp7fi_frac;
    tsp00_Int2          sp7fi_len;
    tsp00_Int2          sp7fi_in_out_l;
    tsp00_Int2          sp7fi_def_col_no;
    tsp00_ColMode       sp7fi_col_mode;
    tsp7_len_type       sp7fi_len_type;
    tsp7_default        sp7fi_default;
    tsp00_C3            sp7fi_filler;
} tsp7_ffield_info;
typedef ARRAY_TYPE_MSP00 (         tsp7_table_fields, tsp7_ffield_info, csp_max_fields);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tsp7_colname_buf, mxsp7_colname_buf);
typedef CSTRING_TYPE_MSP00      (  tsp7_colname_bufc, mxsp7_colname_buf);
typedef tsp00_C8                   tsp7_head_buf;

typedef struct                     tsp7_table_description
{
    tsp00_KnlIdentifier sp7t_authid;
    tsp00_KnlIdentifier sp7t_tablename;
    union
    {
    /* true */
        struct tsp7_table_description_true
        {
            tsp00_Int2          sp7t_field_cnt_F;
            tsp00_SwapKind      sp7t_kernel_swap_F;
            tsp00_Uint1         sp7t_table_kind_F;
            tsp00_Int2          sp7t_kernel_loc_F;
            tsp00_Int2          sp7t_constraint_cnt_F;
            tsp7_table_fields   sp7t_fields_F;
        } C_true;
    /* false */
        struct tsp7_table_description_false
        {
            tsp7_head_buf       sp7t_table_head_F;
            tsp7_colname_buf    sp7t_colnames_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Int2         &sp7t_field_cnt         ()  { return this->variant.C_true.sp7t_field_cnt_F; };
    tsp00_SwapKind     &sp7t_kernel_swap       ()  { return this->variant.C_true.sp7t_kernel_swap_F; };
    tsp00_Uint1        &sp7t_table_kind        ()  { return this->variant.C_true.sp7t_table_kind_F; };
    tsp00_Int2         &sp7t_kernel_loc        ()  { return this->variant.C_true.sp7t_kernel_loc_F; };
    tsp00_Int2         &sp7t_constraint_cnt    ()  { return this->variant.C_true.sp7t_constraint_cnt_F; };
    tsp7_table_fields  &sp7t_fields            ()  { return this->variant.C_true.sp7t_fields_F; };
    tsp7_head_buf      &sp7t_table_head        ()  { return this->variant.C_false.sp7t_table_head_F; };
    tsp7_colname_buf   &sp7t_colnames          ()  { return this->variant.C_false.sp7t_colnames_F; };
    /* const accessor functions */
    const tsp00_Int2   &sp7t_field_cnt         () const  { return this->variant.C_true.sp7t_field_cnt_F; };
    const tsp00_SwapKind &sp7t_kernel_swap       () const  { return this->variant.C_true.sp7t_kernel_swap_F; };
    const tsp00_Uint1  &sp7t_table_kind        () const  { return this->variant.C_true.sp7t_table_kind_F; };
    const tsp00_Int2   &sp7t_kernel_loc        () const  { return this->variant.C_true.sp7t_kernel_loc_F; };
    const tsp00_Int2   &sp7t_constraint_cnt    () const  { return this->variant.C_true.sp7t_constraint_cnt_F; };
    const tsp7_table_fields &sp7t_fields            () const  { return this->variant.C_true.sp7t_fields_F; };
    const tsp7_head_buf &sp7t_table_head        () const  { return this->variant.C_false.sp7t_table_head_F; };
    const tsp7_colname_buf &sp7t_colnames          () const  { return this->variant.C_false.sp7t_colnames_F; };
#endif    /* defined (__cplusplus) */
} tsp7_table_description;

typedef struct                     tsp7_info_single_index
{
    tsp00_Int2          sp7si_def_col_no;
    pasbool             sp7si_descending;
    pasbool             sp7si_unique;
    pasbool             sp7si_found;
    tsp00_C3            sp7si_filler;
} tsp7_info_single_index;
typedef ARRAY_TYPE_MSP00 (         tsp7_desc_single_index, tsp7_info_single_index, csp_max_fields);

typedef struct                     tsp7_info_mult_index
{
    tsp00_Int2          sp7mi_index_id;
    tsp00_Uint1         sp7mi_col_cnt;
    pasbool             sp7mi_unique;
    pasbool             sp7mi_found;
    tsp00_C3            sp7mi_filler;
    ARRAY_VAR_MSP00 (         sp7mi_def_col_no, tsp00_Int2, csp_max_indices);
    ARRAY_VAR_MSP00 (         sp7mi_descending, pasbool, csp_max_indices);
} tsp7_info_mult_index;
typedef ARRAY_TYPE_MSP00 (         tsp7_desc_mult_index, tsp7_info_mult_index, csp7_mult_index_cnt);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tsp7_index_name_buf, mxsp7_indexname_buf);
typedef CSTRING_TYPE_MSP00      (  tsp7_index_name_bufc, mxsp7_indexname_buf);

typedef struct                     tsp7_index_description
{
    char                sp7i_single_index_cnt;
    tsp00_C3            sp7i_filler;
    tsp00_Int2          sp7i_first_mult_index;
    tsp00_Int2          sp7i_mult_index_cnt;
    union
    {
    /* 1 */
        struct tsp7_index_description_1
        {
            tsp7_desc_single_index sp7i_single_index_F;
        } C_1;
    /* 2 */
        struct tsp7_index_description_2
        {
            tsp7_desc_mult_index sp7i_mult_index_F;
        } C_2;
    /* 3 */
        struct tsp7_index_description_3
        {
            tsp7_index_name_buf sp7i_index_names_F;
        } C_3;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp7_desc_single_index &sp7i_single_index      ()  { return this->variant.C_1.sp7i_single_index_F; };
    tsp7_desc_mult_index &sp7i_mult_index        ()  { return this->variant.C_2.sp7i_mult_index_F; };
    tsp7_index_name_buf &sp7i_index_names       ()  { return this->variant.C_3.sp7i_index_names_F; };
    /* const accessor functions */
    const tsp7_desc_single_index &sp7i_single_index      () const  { return this->variant.C_1.sp7i_single_index_F; };
    const tsp7_desc_mult_index &sp7i_mult_index        () const  { return this->variant.C_2.sp7i_mult_index_F; };
    const tsp7_index_name_buf &sp7i_index_names       () const  { return this->variant.C_3.sp7i_index_names_F; };
#endif    /* defined (__cplusplus) */
} tsp7_index_description;

typedef struct                     tsp7_info_aud_col
{
    tsp00_DataType      sp7ac_aud_datatype;
    tsp00_C1            sp7ac_aud_etype;
    tsp00_Int2          sp7ac_aud_epos;
    tsp00_Int2          sp7ac_aud_datalen;
    tsp00_Int2          sp7ac_aud_elen;
    tsp00_Int2          sp7ac_aud_extcolno;
    tsp00_Uint1         sp7ac_aud_frac;
    tsp00_C5            sp7ac_filler;
} tsp7_info_aud_col;
typedef ARRAY_TYPE_MSP00 (         tsp7_desc_aud_col, tsp7_info_aud_col, csp_max_fields);
typedef OLDPASCALSTRING_TYPE_MSP00 (  tsp7_audit_name_buf, mxsp7_auditname_buf);
typedef CSTRING_TYPE_MSP00      (  tsp7_audit_name_bufc, mxsp7_auditname_buf);

typedef struct                     tsp7_t_aud_tab_desc
{
    tsp00_KnlIdentifier sp7at_aud_authid;
    tsp00_KnlIdentifier sp7at_aud_tablename;
    tsp00_Int2          sp7at_aud_col_cnt;
    tsp00_Int2          sp7at_aud_filler;
    tsp00_C8            sp7at_aud_tabid;
    union
    {
    /* true */
        struct tsp7_t_aud_tab_desc_true
        {
            tsp7_desc_aud_col   sp7at_aud_columns_F;
        } C_true;
    /* false */
        struct tsp7_t_aud_tab_desc_false
        {
            tsp7_audit_name_buf sp7at_aud_colnames_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp7_desc_aud_col  &sp7at_aud_columns      ()  { return this->variant.C_true.sp7at_aud_columns_F; };
    tsp7_audit_name_buf &sp7at_aud_colnames     ()  { return this->variant.C_false.sp7at_aud_colnames_F; };
    /* const accessor functions */
    const tsp7_desc_aud_col &sp7at_aud_columns      () const  { return this->variant.C_true.sp7at_aud_columns_F; };
    const tsp7_audit_name_buf &sp7at_aud_colnames     () const  { return this->variant.C_false.sp7at_aud_colnames_F; };
#endif    /* defined (__cplusplus) */
} tsp7_t_aud_tab_desc;

struct tsp007_TemplateDummy {
    tsp7_default         dummy_tsp7_default;
    tsp7_len_type        dummy_tsp7_len_type;
};


#endif
