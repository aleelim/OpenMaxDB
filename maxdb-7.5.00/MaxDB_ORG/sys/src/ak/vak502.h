
/* some common prolog for every module
 */

#ifndef VAK502_H
#define VAK502_H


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

#ifndef GAK71_H
#include "gak71.h"
#endif

#ifndef GAK68_H
#include "gak68.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_first                        true    /* ak502parsinfo_with_values */
#define c_full_part2                   true    /* a505fill_mess_buf */
#define c_inner_loop                   true    /* a505loop_most_execute */
#define c_not_last                     true    /* a505strategy_search */
#define c_make_new_res                 true    /* a663_get_result_info */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum found_type_Enum
{
    select_found,
    fetch_found,
    nothing_found
} found_type_Enum;
typedef found_type_Enum found_type_Param;
typedef ENUM_TYPE_MSP00 (          found_type, found_type_Enum, nothing_found, unsigned char);

struct tak502_TemplateDummy {
    found_type           dummy_found_type;
};


#endif
