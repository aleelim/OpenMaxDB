
/* some common prolog for every module
 */

#ifndef VAK65_H
#define VAK65_H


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

#ifndef GAK68_H
#include "gak68.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define date_duration_len                       8
#define date_duration_iolen                     6
#define time_duration_len                       6
#define time_duration_iolen                     5
#define timestamp_duration_len                 20
#define timestamp_duration_iolen               12
#define c_is_expression                true    /* a61_is_group_field */
#define c_ignore_sa_level              true
#define c_mtabs_allowed                true    /* ak65boolean_term */
    /*                            ak65predicate */
    /*                            ak65se_condition */
#define c_like_expression              true    /* ak65set_like_operator */
#define c_escape                       true    /* ak65set_like_operator */
#define c_all                          true    /* ak65sub_op_set */
#define c_any                          true    /* ak65sub_op_set */
#define c_look_for_dtype               true    /* ak65is_datetime_arith */
#define c_convert                      true    /* a65_datatypes_ok */
#define c_is_subquery                  true    /* a65_datatypes_ok */
#define c_ch_code                      true    /* g03fdcheck_date */
#define c_string_allowed               true    /* a641s_literal_value */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum expected_datetime_value_Enum
{
    date_duration,
    date_or_date_duration,
    time_duration,
    time_or_time_duration,
    timestamp_duration
} expected_datetime_value_Enum;
typedef expected_datetime_value_Enum expected_datetime_value_Param;
typedef ENUM_TYPE_MSP00 (          expected_datetime_value, expected_datetime_value_Enum, timestamp_duration, unsigned char);

typedef struct                     list_elem_info_entry
{
    pasbool             is_field;
    tsp00_DataType      datatype;
    tsp00_Int2          datalen;
    tsp00_Uint1         datafrac;
    pasbool             filler;
    tsp00_Int2          inout_len;
    tsp00_Int4          pos;
} list_elem_info_entry;

typedef struct                     list_elem_info
{
    integer             count;
    ARRAY_VAR_MSP00 (         elem, list_elem_info_entry, MAX_COL_PER_TAB_GG00);
} list_elem_info;

struct tak65_TemplateDummy {
    expected_datetime_value dummy_expected_datetime_value;
};


#endif
