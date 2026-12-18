
/* some common prolog for every module
 */

#ifndef GKB07_H
#define GKB07_H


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

#ifndef GKB00_H
#include "gkb00.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/


/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tkb07_outer_join_type_Enum
{
    no_outer_join,
    left_outer_join,
    right_outer_join
} tkb07_outer_join_type_Enum;
typedef tkb07_outer_join_type_Enum tkb07_outer_join_type_Param;
typedef ENUM_TYPE_MSP00 (          tkb07_outer_join_type, tkb07_outer_join_type_Enum, right_outer_join, unsigned char);

typedef enum tkb07_ora_number_fmt_elem_Enum
{
    onf_no_correct_format,
    onf_nine,
    onf_zero,
    onf_sign_at_this_position,
    onf_sign_at_end,
    onf_sign_brackets,
    onf_currency_dollar,
    onf_currency_iso,
    onf_currency_local,
    onf_blank,
    onf_decimal_implicit,
    onf_decimal_point,
    onf_decimal_dot,
    onf_seperator,
    onf_seperator_comma,
    onf_exponent,
    onf_roman_numeral_lower,
    onf_roman_numeral_upper
} tkb07_ora_number_fmt_elem_Enum;
typedef tkb07_ora_number_fmt_elem_Enum tkb07_ora_number_fmt_elem_Param;
typedef ENUM_TYPE_MSP00 (          tkb07_ora_number_fmt_elem, tkb07_ora_number_fmt_elem_Enum, onf_roman_numeral_upper, unsigned char);

typedef struct                     tkb07_conv_type
{
    tsp00_Int2          ct_epos;
    tsp00_Int2          ct_elenvar;
    tsp00_Uint1         ct_codeno;
    pasbool             ct_is_desc;
} tkb07_conv_type;
typedef ARRAY_TYPE_MSP00 (         tkb07_conv_arr, tkb07_conv_type, MAX_JOINS_GG04);

typedef struct                     tkb07_buffer_description
{
    tsp00_MoveObjPtr    buffer_addr;
    tsp00_Int4          buffer_size;
    tsp00_Int4          buffer_len;
} tkb07_buffer_description;

struct tkb07_TemplateDummy {
    tkb07_outer_join_type dummy_tkb07_outer_join_type;
    tkb07_ora_number_fmt_elem dummy_tkb07_ora_number_fmt_elem;
};


#endif
