
/* some common prolog for every module
 */

#ifndef VIN10_H
#define VIN10_H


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


typedef struct                     ed_cntr_type
{
    pasbool             screen_upd;
    pasbool             label_upd;
    tin_editor_type     curr_edit_type;
    pasbool             curr_wrap_mode;
} ed_cntr_type;


#endif
