
/* some common prolog for every module
 */

#ifndef VOS04U_H
#define VOS04U_H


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

#define vt_key_number                         100
#define vt_option_number                        6

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef OLDPASCALSTRING_TYPE_MSP00 (  c200, 200);
typedef CSTRING_TYPE_MSP00      (  c200c, 200);
typedef OLDPASCALSTRING_TYPE_MSP00 (  c100, 100);
typedef CSTRING_TYPE_MSP00      (  c100c, 100);
typedef ARRAY_TYPE_MSP00 (         i2_2, tsp00_Int2, 2);
typedef OLDPASCALSTRING_TYPE_MSP00 (  insert_string, VTLABEL_MXSP00);
typedef CSTRING_TYPE_MSP00      (  insert_stringc, VTLABEL_MXSP00);
typedef OLDPASCALSTRING_TYPE_MSP00 (  option_string, vt_option_number);
typedef CSTRING_TYPE_MSP00      (  option_stringc, vt_option_number);
typedef OLDPASCALSTRING_TYPE_MSP00 (  vt_key_string, vt_key_number);
typedef CSTRING_TYPE_MSP00      (  vt_key_stringc, vt_key_number);
typedef c100                       screenline;
typedef c100c                      screenlinec;

typedef struct                     vt_keystroke
{
    char                vt_key;
    char                ch;
    tsp00_Int4          mouse_x;
    tsp00_Int4          mouse_y;
} vt_keystroke;


#endif
