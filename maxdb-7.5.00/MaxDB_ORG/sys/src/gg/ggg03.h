
/* some common prolog for every module
 */

#ifndef GGG03_H
#define GGG03_H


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

    /* used in vak13 and vak17 during rewrite of altered record: */
    /* new extcolno -> colind in old baserecord (em_old_colind)  */
    /* old extcolno -> colind in new baserecord (em_new_colind)  */

typedef struct                     tgg03_extcol_mapping
{
    tsp00_Int2          em_old_colind;
    tsp00_Int2          em_new_colind;
} tgg03_extcol_mapping;
typedef ARRAY_TYPE_MSP00 (         tgg03_extcol_map, tgg03_extcol_mapping, MAX_COL_PER_TAB_GG00);
    /* */
    /* used in vak09, vak17 and vbd37; store information during  */
    /* rewrite of record (for Alter Table Modify/Save Table):    */

typedef enum tgg03_checkType_Enum
{
    check_none_egg03,
    check_date_egg03,
    check_time_egg03,
    check_timestamp_egg03,
    check_int_egg03,
    check_smallint_egg03
} tgg03_checkType_Enum;
typedef tgg03_checkType_Enum tgg03_checkType_Param;
typedef ENUM_TYPE_MSP00 (          tgg03_checkType, tgg03_checkType_Enum, check_smallint_egg03, unsigned char);
typedef ARRAY_TYPE_MSP00 (         tgg03_colinf, integer, MAX_COL_PER_TAB_GG00);
typedef ARRAY_TYPE_MSP00 (         tgg03_not_null, pasbool, MAX_COL_PER_TAB_GG00);
typedef ARRAY_TYPE_MSP00 (         tgg03_check_col, tgg03_checkType, MAX_COL_PER_TAB_GG00);

typedef struct                     tgg03_unloadInfo
{
    pasbool             ui_do_mapping;
    integer             ui_src_recind;
    integer             ui_fixedcollen;
    integer             ui_src_col_cnt;
    tsp00_PageNo        ui_src_pageno;
    tsp00_PageNo        ui_tar_pageno;
    tgg00_StackListPtr  ui_stack_ptr;
    tgg00_StackListPtr  ui_src_st_ptr;
    tgg00_StackListPtr  ui_tar_st_ptr;
    tgg00_StackDesc     ui_stack_desc;
    tgg03_colinf        ui_code_tab;
    tgg03_colinf        ui_trunc_col;
    tgg03_colinf        ui_frac_col;
    tgg03_not_null      ui_not_null;
    tgg03_check_col     ui_check_col;
} tgg03_unloadInfo;
typedef tgg03_unloadInfo          *tgg03_unloadInfoPtr;

struct tgg03_TemplateDummy {
    tgg03_checkType      dummy_tgg03_checkType;
};


#endif
