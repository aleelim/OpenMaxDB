
/* some common prolog for every module
 */

#ifndef VSP0031_H
#define VSP0031_H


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

#define csp31_min_text_field                    0
#define csp31_max_text_field                  255
#define csp31_max_events                      200
    /* */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tsp31_event_ident_Enum
{
    sp31ei_nil,
    sp31ei_alive,
    sp31ei_autosave,
    sp31ei_backup_pages,
    sp31ei_convertercache_hitrate,
    sp31ei_datacache_hitrate,
    sp31ei_datacache_log_hitrate,
    sp31ei_datacache_omslog_hitrate,
    sp31ei_datacache_oms_hitrate,
    sp31ei_db_filling_above_limit,
    sp31ei_db_filling_below_limit,
    sp31ei_db_filling_changed,
    sp31ei_dw_compr,
    sp31ei_dw_displ,
    sp31ei_event,
    sp31ei_log_above_limit,
    sp31ei_log_filling_changed,
    sp31ei_migration_progress,
    sp31ei_restart_shutdown,
    sp31ei_savepoint,
    sp31ei_sessions,
    sp31ei_upd_stat_wanted,
    sp31ei_warning,
    sp31ei_error
} tsp31_event_ident_Enum;
typedef tsp31_event_ident_Enum tsp31_event_ident_Param;
typedef ENUM_TYPE_MSP00 (          tsp31_event_ident, tsp31_event_ident_Enum, sp31ei_error, unsigned char);
    /* */

typedef enum tsp31_event_prio_Enum
{
    sp31ep_nil,
    sp31ep_low,
    sp31ep_medium,
    sp31ep_high
} tsp31_event_prio_Enum;
typedef tsp31_event_prio_Enum tsp31_event_prio_Param;
typedef ENUM_TYPE_MSP00 (          tsp31_event_prio, tsp31_event_prio_Enum, sp31ep_high, unsigned char);
    /* */
typedef OLDPASCALSTRING_TYPE_MSP00 (  tsp31_event_text, csp31_max_text_field - csp31_min_text_field + 1);
typedef CSTRING_TYPE_MSP00      (  tsp31_event_textc, csp31_max_text_field - csp31_min_text_field + 1);
    /* */
typedef tsp31_event_text          *tsp31_event_text_ptr;
    /* */

typedef struct                     tsp31_event_description
{
    tsp00_Date          sp31ed_date;
    tsp00_Time          sp31ed_time;
    tsp00_Int4          sp31ed_value_1;
    tsp00_Int4          sp31ed_value_2;
    tsp00_Int4          sp31ed_eventcnt;
    tsp31_event_ident   sp31ed_ident;
    tsp31_event_prio    sp31ed_priority;
    tsp00_Int2          sp31ed_text_len;
    tsp31_event_text    sp31ed_text_value;
} tsp31_event_description;

typedef struct                     tsp31_one_event_info
{
    tsp00_Int4          sp31oei_value_1;
    tsp00_Int4          sp31oei_value_2;
    tsp31_event_prio    sp31oei_priority;
    pasbool             sp31oei_filler1;
    tsp00_Int2          sp31oei_filler2;
} tsp31_one_event_info;

typedef struct                     tsp31_short_event_desc
{
    tsp31_event_ident   sp31sed_ident;
    pasbool             sp31sed_filler;
    tsp00_Int2          sp31sed_eventcnt;
    ARRAY_VAR_MSP00 (         sp31sed_eventarr, tsp31_one_event_info, csp31_max_events);
} tsp31_short_event_desc;

struct tsp0031_TemplateDummy {
    tsp31_event_ident    dummy_tsp31_event_ident;
    tsp31_event_prio     dummy_tsp31_event_prio;
};


#endif
