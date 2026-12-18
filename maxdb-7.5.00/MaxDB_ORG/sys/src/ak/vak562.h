
/* some common prolog for every module
 */

#ifndef VAK562_H
#define VAK562_H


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

#ifndef GAK71_H
#include "gak71.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

    /*  */
#define c_all                          true    /* a06_systable_get      */
    /*                          a06_table_exits       */
    /*                          a54_put_indices_in_mess_buf */
    /*                          a660_search_one_table */
    /*                          a663restable_get      */
#define c_output_during_execution      true    /* a501do_execute */
#define c_last_pars_part               true    /* a54_last_part */
    /*                          a54_sel_store_parsinfo */
#define c_in_union                     true    /* a54_dml_init */
#define c_first_parsinfo               true    /* a660_new_pparsp */
#define c_complicate                   true    /* a660_new_pparsp */
#define c_check_teresult               true    /* a660_search_one_table */
#define c_add                          true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum convert_type_Enum
{
    i_from_ascii,
    i_from_unicode,
    i_from_number,
    i_from_string,
    i_check_len,
    i_check_date_time,
    i_date_time_format
} convert_type_Enum;
typedef convert_type_Enum convert_type_Param;
typedef ENUM_TYPE_MSP00 (          convert_type, convert_type_Enum, i_date_time_format, unsigned char);

typedef struct                     one_ins_sel_info
{
    tsp00_Int2          i_stackcnt;
    tsp00_Int2          i_stackstartpos;
    tsp00_Int2          i_source_len;
    SMALLSET_VAR_MSP00 (      i_convert, convert_type_Enum, i_date_time_format);
    tsp00_DataType      i_sourcedatatyp;
} one_ins_sel_info;
typedef ARRAY_TYPE_MSP00 (         ins_sel_info_arr, one_ins_sel_info, MAX_COL_PER_TAB_GG00);

struct tak562_TemplateDummy {
    convert_type         dummy_convert_type;
};


#endif
