
/* some common prolog for every module
 */

#ifndef VAK61_H
#define VAK61_H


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

#ifndef VSP008_H
#include "vsp008.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_all                          true    /* a06_systable_get   */
    /*                          a661_get_from_select_table */
#define c_use_extcolno                 true    /* a16col_to_view_description */
#define c_subquery_get                 true    /* ak61sel_val_expr   */
#define c_join                         true    /* ak61_comp_part_tree */
#define c_is_expression                true    /* a61_is_group_field */
#define c_single_column                true    /* a61_is_orderfield  */
#define c_is_corr_column               true    /* a61_var_col_stackentry */
#define c_convert                      true    /* a65_datatypes_ok   */
#define c_is_subquery                  true    /* a65_datatypes_ok   */
    /*                                             */
#define c_trans_to_uni                 true    /* a07_hex_uni_error  */
#define c_unicode_wid                           2    /* a07_hex_uni_error  */

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         ak61_group, pasbool, cak00_maxordercolumns - 0 + 1);


#endif
