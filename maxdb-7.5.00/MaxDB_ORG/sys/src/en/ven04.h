
/* some common prolog for every module
 */

#ifndef VEN04_H
#define VEN04_H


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

#define vtkey_number                          100
#define vtattrib_number                        20
#define vtcolor_number                         20
#define vtoption_number                        20

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         i2_2, tsp00_Int2, 2);
typedef OLDPASCALSTRING_TYPE_MSP00 (  vt_key_string, vtkey_number);
typedef CSTRING_TYPE_MSP00      (  vt_key_stringc, vtkey_number);
typedef OLDPASCALSTRING_TYPE_MSP00 (  attrib_string, vtattrib_number);
typedef CSTRING_TYPE_MSP00      (  attrib_stringc, vtattrib_number);
typedef OLDPASCALSTRING_TYPE_MSP00 (  color_string, vtcolor_number);
typedef CSTRING_TYPE_MSP00      (  color_stringc, vtcolor_number);
typedef OLDPASCALSTRING_TYPE_MSP00 (  option_string, vtoption_number);
typedef CSTRING_TYPE_MSP00      (  option_stringc, vtoption_number);
typedef OLDPASCALSTRING_TYPE_MSP00 (  c200, 200);
typedef CSTRING_TYPE_MSP00      (  c200c, 200);


#endif
