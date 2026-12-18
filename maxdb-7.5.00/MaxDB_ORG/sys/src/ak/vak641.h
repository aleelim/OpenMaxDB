
/* some common prolog for every module
 */

#ifndef VAK641_H
#define VAK641_H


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

#define c_get_all                      true    /* 106_table_exist */
#define c_convert                      true    /* a65_datatypes_ok  */
#define c_is_subquery                  true    /* a65_datatypes_ok  */
#define c_trans_to_uni                 true    /* a07_hex_uni_error */
#define c_string_allowed               true    /* a641s_literal_value */
#define c_unicode_wid                           2    /* a07_hex_uni_error */
#define c_undef_mcode                  csp_maxint1
#define c_maxcntstackno                       256

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         ak641stackentries, tsp00_Int2, c_maxcntstackno - 0 + 1);


#endif
