
/* some common prolog for every module
 */

#ifndef VAK545_H
#define VAK545_H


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

#define c_call_from_rsend              true    /* a06lsend_mess_buf   */
#define cak545param_info_offset        (cgg_rec_key_offset + 20)

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tak545numeric_columns_Enum
{
    n_rows_read,
    n_rows_qual,
    n_virtual_reads,
    n_subrequests,
    n_runtime,
    n_vwaits,
    n_vsuspends,
    n_physical_io,
    n_rows_fetched,
    n_fetch_calls,
    n_root1,
    n_root2,
    n_root3,
    n_root4,
    n_root5,
    n_root6
} tak545numeric_columns_Enum;
typedef tak545numeric_columns_Enum tak545numeric_columns_Param;
typedef ENUM_TYPE_MSP00 (          tak545numeric_columns, tak545numeric_columns_Enum, n_root6, unsigned char);
typedef ARRAY_TYPE_MSP00 (         tak545num_col_arr, tsp00_Int4, n_root6 - 0 + 1);

struct tak545_TemplateDummy {
    tak545numeric_columns dummy_tak545numeric_columns;
};


#endif
