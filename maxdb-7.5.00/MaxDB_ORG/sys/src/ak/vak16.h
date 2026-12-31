
/* some common prolog for every module
 */

#ifndef VAK16_H
#define VAK16_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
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

#define c_derived_ind                       10000
#define c_first_attempt                true    /* ak16_v_create_view */
#define c_basetable                    true    /* a11get_check_table */
#define c_unload_allowed               true    /* a11get_check_table */
#define c_any_priv                     true    /* a11get_check_table */
#define c_all_base_rec                 true    /* a11get_check_table */
#define c_add_rec                      true    /* a10_add_repl_sysinfo*/
#define c_is_rollback                  true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tak16_set__Enum
{
    is_pred,
    is_1_to_1
} tak16_set__Enum;
typedef tak16_set__Enum tak16_set__Param;
typedef SMALLSET_TYPE_MSP00 (      tak16_set, tak16_set__Enum, is_1_to_1);
typedef struct { tsp00_Int2 tabno; tsp00_Int2 colno; tsp00_Int2 extno; tsp00_Int2 exttabno; } tak16_colinfo[(MAX_COL_PER_TAB_GG00) + 1];   /* OpenMaxDB P36: ptoc00 丢 RECORD 形态 (vak16 a16 视图族) */


#endif
