
/* some common prolog for every module
 */

#ifndef VAK47_H
#define VAK47_H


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

#define c_all                          true
#define c_null                         true
#define c_to_undef                     true
#define c_is_date                      true
#define c_is_time                      false
#define c_full_spec                    true
#define c_gateway                       "GATEWAY "
#define c_result                        "RESULT  "
#define c_synonym                       "SYNONYM "
#define c_system                        "SYSTEM  "
#define c_table                         "TABLE   "
#define c_view                          "VIEW    "

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum show_phase_Enum
{
    show_results,
    show_temp,
    show_perm
} show_phase_Enum;
typedef show_phase_Enum show_phase_Param;
typedef ENUM_TYPE_MSP00 (          show_phase, show_phase_Enum, show_perm, unsigned char);

struct tak47_TemplateDummy {
    show_phase           dummy_show_phase;
};


#endif
