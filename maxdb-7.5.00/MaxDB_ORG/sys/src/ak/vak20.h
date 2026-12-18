
/* some common prolog for every module
 */

#ifndef VAK20_H
#define VAK20_H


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

#define x_no_from_user                         11
#define x_alter                                 1
#define c_datatype_required            true
#define c_in_dbproc                    true    /* PTS 1109713 */
#define c_isDBFunction                 true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tconstraint_type_Enum
{
    c_null,
    c_not_null,
    c_check,
    c_impl_key,
    c_key,
    c_ref,
    c_unique
} tconstraint_type_Enum;
typedef tconstraint_type_Enum tconstraint_type_Param;
typedef ENUM_TYPE_MSP00 (          tconstraint_type, tconstraint_type_Enum, c_unique, unsigned char);
typedef ARRAY_TYPE_MSP00 (         tkeywordset, pasbool, cak_maxkeyword - 0 + 1);
typedef ARRAY_TYPE_MSP00 (         tconstraint_nodes, tsp00_Int2, c_unique - 0 + 1);

struct tak20_TemplateDummy {
    tconstraint_type     dummy_tconstraint_type;
};


#endif
