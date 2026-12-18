
/* some common prolog for every module
 */

#ifndef VIN05_H
#define VIN05_H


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

#define c_with_info                    true
#define db_ok                                   0
#define db_sys_error                            1
#define db_not_found                          100
#define db_wait_for_lock_release              500
#define maxselectors                           75
#define not_found                           17971
#define pseudo_blank                   '^'
#define more___                             17972
#define mark_placed                         17974
#define example_picked                      17975

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tin05_mode__Enum
{
    additional,
    instead
} tin05_mode__Enum;
typedef tin05_mode__Enum tin05_mode__Param;

typedef struct                     selector
{
    tsp00_Uint1         line;
    tsp00_Uint1         column;
    tsp00_Uint1         fend;
    tin_help_text_id    id;
    ENUM_VAR_MSP00 (          mode, tin05_mode__Enum, instead, unsigned char);
} selector;
typedef ARRAY_TYPE_MSP00 (         selector_list, selector, maxselectors);

typedef struct                     param_desc
{
    ARRAY_VAR_MSP00 (         param_pos, integer, 3);
    ARRAY_VAR_MSP00 (         param_iolen, integer, 3);
    integer             param_totlen;
} param_desc;

typedef struct                     help_global
{
    integer             selno;
    selector_list       sel;
    integer             ll;
    tin_screenline      line;
    char                line_mode;
    tin_natural         cols_on_screen;
    tin_natural         lines_on_screen;
    tin_natural         lines_offset;
    pasbool             exit;
    tsp00_C8            component;
    tsp00_C8            release_id;
    tsp00_C12           mode;
    tin_screenline      msg;
    pasbool             msg_set;
    integer             level;
    tin_help_text_id    start_hid;
    pasbool             call_again;
    pasbool             example;
    pasbool             example_set;
    tin_help_text_id    example_hid;
    tin_natural         example_first;
    tin_natural         example_last;
    param_desc          pdesc;
} help_global;

struct tin05_TemplateDummy {
};


#endif
