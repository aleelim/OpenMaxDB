
/* some common prolog for every module
 */

#ifndef VIN13_H
#define VIN13_H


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


/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum t_wrap_opt_Enum
{
    w_on,
    w_off,
    w_info
} t_wrap_opt_Enum;
typedef t_wrap_opt_Enum t_wrap_opt_Param;
typedef ENUM_TYPE_MSP00 (          t_wrap_opt, t_wrap_opt_Enum, w_info, unsigned char);

struct tin13_TemplateDummy {
    t_wrap_opt           dummy_t_wrap_opt;
};


#endif
