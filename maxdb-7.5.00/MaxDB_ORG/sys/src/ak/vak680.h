
/* some common prolog for every module
 */

#ifndef VAK680_H
#define VAK680_H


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

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_1_H
#include "gsp03_1.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK68_H
#include "gak68.h"
#endif

#ifndef GAK71_H
#include "gak71.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_debug_output                 true
#define c_update_jtrans                true    /* a681lowest_multiple_strat */
#define c_final_call                   true
#define c_change_to_unicode            true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum t_stop_reason_Enum
{
    dont_stop,
    stop_bof_param,
    stop_bof_joinexec
} t_stop_reason_Enum;
typedef t_stop_reason_Enum t_stop_reason_Param;
typedef ENUM_TYPE_MSP00 (          t_stop_reason, t_stop_reason_Enum, stop_bof_joinexec, unsigned char);

typedef struct                     t_qual_scanner
{
    tsp00_Int2          qs_src_pos;
    tsp00_Int2          qs_dest_pos;
    tsp00_Int2          qs_src_maxpos;
    tsp00_Int2          qs_filler;
} t_qual_scanner;

struct tak680_TemplateDummy {
    t_stop_reason        dummy_t_stop_reason;
};


#endif
