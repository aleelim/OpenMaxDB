
/* some common prolog for every module
 */

#ifndef VAK49_H
#define VAK49_H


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

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK40_H
#include "gak40.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_null                         true
#define c_to_undef                     true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tak49col_header_Enum
{
    no_header,
    new_header,
    old_header
} tak49col_header_Enum;
typedef tak49col_header_Enum tak49col_header_Param;
typedef ENUM_TYPE_MSP00 (          tak49col_header, tak49col_header_Enum, old_header, unsigned char);

struct tak49_TemplateDummy {
    tak49col_header      dummy_tak49col_header;
};


#endif
