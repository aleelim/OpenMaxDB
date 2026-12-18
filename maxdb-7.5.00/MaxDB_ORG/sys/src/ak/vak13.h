
/* some common prolog for every module
 */

#ifndef VAK13_H
#define VAK13_H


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

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GGG03_H
#include "ggg03.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_found                        csp_maxint2
#define c_add_rec                      true
#define c_release_packet               true
#define c_modify_index                 true
#define c_new_file_version             true
#define c_drop_all_index               true
#define c_scan_views                   true
#define c_release_space                true
#define c_do_a38_input                 true
#define c_max_ext_map                  MAX_COL_PER_TAB_GG00
#define verify1                         "SELECT COUNT(*) INTO :A FROM  "
#define c_is_not_true                   " IS NOT TRUE"
#define cak13_err_return                    20000
#define c_is_rollback                  true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tverify_operation__Enum
{
    no_verify,
    verify_range,
    verify_not_null,
    verify_add_column,
    verify_length
} tverify_operation__Enum;
typedef tverify_operation__Enum tverify_operation__Param;
typedef SMALLSET_TYPE_MSP00 (      tverify_operation, tverify_operation__Enum, verify_length);
typedef ARRAY_TYPE_MSP00 (         tak13ext_mapping, tak00_colinfo_ptr, c_max_ext_map);


#endif
