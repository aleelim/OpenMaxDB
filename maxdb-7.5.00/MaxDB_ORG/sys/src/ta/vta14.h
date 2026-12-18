
/* some common prolog for every module
 */

#ifndef VTA14_H
#define VTA14_H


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

#ifndef GBD00_H
#include "gbd00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_edit_lines                            8
#define c_header_line_count                     1
#define c_int4_digits                          10
#define c_maxbuf_block                         10
#define c_maxbuf_lines                          5
#define c_maxint4_string                "2147483647"
#define c_minbuf_block                         10
#define c_minbuf_lines                          2
#define mx_int4_displ                          11
#define mx_maxbuf_byte                          3
#define mx_maxbuf_prefix                        4
#define mx_minbuf_byte                          2
#define mx_minbuf_prefix                        5
#define mx_pos_displ                            5
#define mx_yes_no                               2
#define of_col_type                             6
#define of_first_col                           25
#define of_key_pos                             10
#define of_second_col                          57
    /* */
#define c_ascii_prefix                  "asc:"
#define c_chr_prefix                    "chr:"
#define c_c2_prefix                     "c2 :"
#define c_c4_prefix                     "c4 :"
#define c_dec_prefix                    "dec:"
#define c_ebcdic_prefix                 "ebc:"
#define c_hex_prefix                    "hex:"
#define c_int2_prefix                   "int2"
#define c_int4_prefix                   "int4"
#define c_pos_prefix                    "pos:"
#define c_u2_prefix                     "u2 :"
    /* */
#define c_pfkey_help                    "help    "
#define c_pfkey_none                   bsp_c8
    /* */
#define c_bool_indicator               'B'
#define c_int_indicator                'I'
#define c_minbuf_indicator             '@'
#define c_mtype_indicator              'M'
#define c_mtype2_indicator             'N'
#define c_set_indicator                'S'
    /* */
#define msg_illegal_len                 "ILLEGAL LENGTH      "
#define msg_illegal_pos                 "ILLEGAL POSITION    "
    /* */
#define c_edit                         true
#define c_header_only                  true
#define c_immed_displ                  true
#define c_on                           true
#define c_upper                        true
#define c_warning                      true
#define c_with_zero                    true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     hexbuf_line
{
    union
    {
    /* 1 */
        struct hexbuf_line_1
        {
            tsp00_Line          ln_F;
        } C_1;
    /* 2 */
        struct hexbuf_line_2
        {
            tsp00_C4            prefix_F;
        } C_2;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Line         &ln                     ()  { return this->variant.C_1.ln_F; };
    tsp00_C4           &prefix                 ()  { return this->variant.C_2.prefix_F; };
    /* const accessor functions */
    const tsp00_Line   &ln                     () const  { return this->variant.C_1.ln_F; };
    const tsp00_C4     &prefix                 () const  { return this->variant.C_2.prefix_F; };
#endif    /* defined (__cplusplus) */
} hexbuf_line;

typedef struct                     int_map_c4
{
    union
    {
    /* TRUE */
        struct int_map_c4_TRUE
        {
            tsp00_Int4          map_i4_F;
        } C_TRUE;
    /* FALSE */
        struct int_map_c4_FALSE
        {
            tsp00_C4            map_c4_F;
        } C_FALSE;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Int4         &map_i4                 ()  { return this->variant.C_TRUE.map_i4_F; };
    tsp00_C4           &map_c4                 ()  { return this->variant.C_FALSE.map_c4_F; };
    /* const accessor functions */
    const tsp00_Int4   &map_i4                 () const  { return this->variant.C_TRUE.map_i4_F; };
    const tsp00_C4     &map_c4                 () const  { return this->variant.C_FALSE.map_c4_F; };
#endif    /* defined (__cplusplus) */
} int_map_c4;


#endif
