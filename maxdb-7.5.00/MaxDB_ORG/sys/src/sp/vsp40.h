
/* some common prolog for every module
 */

#ifndef VSP40_H
#define VSP40_H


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

#define maxlongrealdigits                      16

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum zoned_type_Enum
{
    z_trailing_sign,
    z_leading_sign,
    z_sep_trailing_sign,
    z_sep_leading_sign
} zoned_type_Enum;
typedef zoned_type_Enum zoned_type_Param;
typedef ENUM_TYPE_MSP00 (          zoned_type, zoned_type_Enum, z_sep_leading_sign, unsigned char);

struct tsp40_TemplateDummy {
    zoned_type           dummy_zoned_type;
};


#endif
