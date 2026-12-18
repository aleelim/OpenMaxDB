
/* some common prolog for every module
 */

#ifndef VIN40_H
#define VIN40_H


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

#define maxdigitnumber                         38    /* 18; */
#define zero                           '0'
#define number_symbol                  '9'
#define fraction_symbol                '5'
#define comma_char                     ','
#define point_char                     '.'
#define expo_char1                     'E'
#define expo_char2                     'e'
#define double_quote                   '\"'
#define plus_sign                      '+'
#define minus_sign                     '-'
#define credit_char1                   'C'
#define credit_char2                   'R'
#define debit_char1                    'D'
#define debit_char2                    'B'
#define float_symbol                   '>'
#define protect_char                   '*'
#define lead_z_char                    zero
#define max_expo_len                            2
    /* second pass */
    /* type codes: field_type */
#define max_fieldtype                          20
#define sign_opt                                0
#define sign_obl                                1
#define e_char1                                 3
#define e_char2                                 4
#define one_edigit                              5
#define sign_credit                             6
#define sign_debit                              7
#define number_field                           10
    /* type codes: number_field - subtype */
#define lead_blanks_or_sign                     0
#define lead_blanks                             1
#define leading_zero                            2
#define sign_or_zero                            3
#define floating_text                           4
#define float_or_sign                           5
#define number_protected                        6
#define protect_or_sign                         7
    /*                        */
    /*    i40_write_...       */
    /*                        */
#define overflow_char                  '*'
#define maxdigitlength                         38    /* 18; */
#define l_maskheader                            3
#define first_number_pos                        1

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum fp_status_Enum
{
    fp_nothing,
    search_dpoint,
    frac_begin,
    dpos_found,
    dpoint_found,
    dcomma_found,
    number_finished
} fp_status_Enum;
typedef fp_status_Enum fp_status_Param;
typedef ENUM_TYPE_MSP00 (          fp_status, fp_status_Enum, number_finished, unsigned char);

typedef enum rds_datatype_Enum
{
    rds_fixed,
    rds_float,
    rds_char,
    rds_byte
} rds_datatype_Enum;
typedef rds_datatype_Enum rds_datatype_Param;
typedef ENUM_TYPE_MSP00 (          rds_datatype, rds_datatype_Enum, rds_byte, unsigned char);
typedef unsigned char              masklength;
typedef masklength                 mask_pos;

typedef struct                     mask_descriptor
{
    rds_datatype        dtype;
    char                datalen;
    char                datafrac;
    mask_pos            firstpos;
    mask_pos            lastpos;
    mask_pos            d_pos;
    mask_pos            e_pos;
    char                protect;
    pasbool             sign_implicit;
} mask_descriptor;

typedef struct                     internal_mask
{
    masklength          len;
    mask_pos            ppos;
    tin_c250            buf;
} internal_mask;
    /* second pass */
typedef char                       field_type;
    /* i40_write_... */

typedef struct                     number_string
{
    tsp00_C40           buf;
    char                ppos;
    char                len;
    char                d_pos;
    char                e_pos;
    char                sign;
} number_string;

typedef enum wrdig_status_Enum
{
    number_not_started,
    number_started,
    digits_started
} wrdig_status_Enum;
typedef wrdig_status_Enum wrdig_status_Param;
typedef ENUM_TYPE_MSP00 (          wrdig_status, wrdig_status_Enum, digits_started, unsigned char);

struct tin40_TemplateDummy {
    fp_status            dummy_fp_status;
    rds_datatype         dummy_rds_datatype;
    wrdig_status         dummy_wrdig_status;
};


#endif
