
/* some common prolog for every module
 */

#ifndef VAK01_H
#define VAK01_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_release_internal_packet      true
#define c_mx_extra_len                         24
#define c_nls_numeric_characters        "NLS_NUMERIC_CHARACTERS  "

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     control_entry
{
    integer             first_pos;
    integer             last_pos;
} control_entry;
