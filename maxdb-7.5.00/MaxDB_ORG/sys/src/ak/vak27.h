
/* some common prolog for every module
 */

#ifndef VAK27_H
#define VAK27_H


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

#define c_multindicator                       100
#define c_no_col_drop                  (MAX_COL_PER_TAB_GG00 + 1)
#define c_get_all                      true
#define c_release_internal_packet      true    /* a542internal_packet */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tak27_call_reason_Enum
{
    vtalter_table_drop,
    vtrename_column,
    vtrename_table,
    vtrename_user,
    vtrename_view,
    vtrename_view_column
} tak27_call_reason_Enum;
typedef tak27_call_reason_Enum tak27_call_reason_Param;
typedef ENUM_TYPE_MSP00 (          tak27_call_reason, tak27_call_reason_Enum, vtrename_view_column, unsigned char);
    /**/

typedef enum tak27_vdesc_sc_reason_Enum
{
    sc_inc_1,
    sc_get_pos,
    sc_new_pos,
    sc_test_columns
} tak27_vdesc_sc_reason_Enum;
typedef tak27_vdesc_sc_reason_Enum tak27_vdesc_sc_reason_Param;
typedef ENUM_TYPE_MSP00 (          tak27_vdesc_sc_reason, tak27_vdesc_sc_reason_Enum, sc_test_columns, unsigned char);

typedef struct                     tak27_vdesc_scan_record
{
    union
    {
    /* tak27_vdesc_sc_reason */
        struct tak27_vdesc_scan_record_tak27_vdesc_sc_reason
        {
            integer             sc_index_F;
        } C_tak27_vdesc_sc_reason;
    /* sc_get_pos */
        struct tak27_vdesc_scan_record_sc_get_pos
        {
            integer             sc_pos_F;
            integer             sc_extcolno_F;
            pasbool             sc_found_F;
        } C_sc_get_pos;
    /* sc_new_pos */
        struct tak27_vdesc_scan_record_sc_new_pos
        {
            integer             sc_drop_col_F;
            integer             sc_startpos_F;
            integer             sc_offset_F;
        } C_sc_new_pos;
    /* sc_test_columns */
        struct tak27_vdesc_scan_record_sc_test_columns
        {
            integer             sc_tabno_F;
            integer             sc_colcnt_F;
            tak_columnset       sc_from_col_set_F;
        } C_sc_test_columns;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    integer            &sc_index               ()  { return this->variant.C_tak27_vdesc_sc_reason.sc_index_F; };
    integer            &sc_pos                 ()  { return this->variant.C_sc_get_pos.sc_pos_F; };
    integer            &sc_extcolno            ()  { return this->variant.C_sc_get_pos.sc_extcolno_F; };
    pasbool            &sc_found               ()  { return this->variant.C_sc_get_pos.sc_found_F; };
    integer            &sc_drop_col            ()  { return this->variant.C_sc_new_pos.sc_drop_col_F; };
    integer            &sc_startpos            ()  { return this->variant.C_sc_new_pos.sc_startpos_F; };
    integer            &sc_offset              ()  { return this->variant.C_sc_new_pos.sc_offset_F; };
    integer            &sc_tabno               ()  { return this->variant.C_sc_test_columns.sc_tabno_F; };
    integer            &sc_colcnt              ()  { return this->variant.C_sc_test_columns.sc_colcnt_F; };
    tak_columnset      &sc_from_col_set        ()  { return this->variant.C_sc_test_columns.sc_from_col_set_F; };
    /* const accessor functions */
    const integer      &sc_index               () const  { return this->variant.C_tak27_vdesc_sc_reason.sc_index_F; };
    const integer      &sc_pos                 () const  { return this->variant.C_sc_get_pos.sc_pos_F; };
    const integer      &sc_extcolno            () const  { return this->variant.C_sc_get_pos.sc_extcolno_F; };
    const pasbool      &sc_found               () const  { return this->variant.C_sc_get_pos.sc_found_F; };
    const integer      &sc_drop_col            () const  { return this->variant.C_sc_new_pos.sc_drop_col_F; };
    const integer      &sc_startpos            () const  { return this->variant.C_sc_new_pos.sc_startpos_F; };
    const integer      &sc_offset              () const  { return this->variant.C_sc_new_pos.sc_offset_F; };
    const integer      &sc_tabno               () const  { return this->variant.C_sc_test_columns.sc_tabno_F; };
    const integer      &sc_colcnt              () const  { return this->variant.C_sc_test_columns.sc_colcnt_F; };
    const tak_columnset &sc_from_col_set        () const  { return this->variant.C_sc_test_columns.sc_from_col_set_F; };
#endif    /* defined (__cplusplus) */
} tak27_vdesc_scan_record;

typedef struct                     tak27_own_tab_col_info
{
    integer             otc_own_pos;
    integer             otc_tab_pos;
    integer             otc_col_pos;
} tak27_own_tab_col_info;

struct tak27_TemplateDummy {
    tak27_call_reason    dummy_tak27_call_reason;
    tak27_vdesc_sc_reason dummy_tak27_vdesc_sc_reason;
};


#endif
