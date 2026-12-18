
/* some common prolog for every module
 */

#ifndef VAK80_H
#define VAK80_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
#endif

#ifndef GSP00_H
#include "gsp00.h"
#endif

#ifndef GGG00_H
#include "ggg00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/


/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum t_hint_Enum
{
    common_hint,
    join_hint,
    join_access_hint
} t_hint_Enum;
typedef t_hint_Enum t_hint_Param;
typedef ENUM_TYPE_MSP00 (          t_hint, t_hint_Enum, join_access_hint, unsigned char);

struct tak80_TemplateDummy {
    t_hint               dummy_t_hint;
};


#endif
