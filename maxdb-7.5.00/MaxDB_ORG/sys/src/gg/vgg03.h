
/* some common prolog for every module
 */

#ifndef VGG03_H
#define VGG03_H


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

#ifndef VSP006_H
#include "vsp006.h"
#endif

#ifndef GGG04_H
#include "ggg04.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define mintimelength                           6
#define mintimestamplength                     14

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     one_glob_rec
{
    integer             zero;
    integer             nine;
    char                dt_blank;
    char                iso_date_limit;
    char                usa_date_limit;
    char                eur_date_limit;
    char                eur_time_limit;
    char                iso_time_limit;
    char                usa_time_limit;
    tsp00_C2            usa_t_am_upper_key;
    tsp00_C2            usa_t_am_lower_key;
    tsp00_C2            usa_t_pm_upper_key;
    tsp00_C2            usa_t_pm_lower_key;
} one_glob_rec;

typedef enum index_type_Enum
{
    with_ch_code,
    ascii_consts,
    ebcdic_consts
} index_type_Enum;
typedef index_type_Enum index_type_Param;
typedef ENUM_TYPE_MSP00 (          index_type, index_type_Enum, ebcdic_consts, unsigned char);

typedef struct                     one_language_short_monthnames
{
    tsp00_C3            language;
    ARRAY_VAR_MSP00 (         monthnames, tsp00_C3, 12);
    tsp00_C1            fill;
} one_language_short_monthnames;

struct tgg03_TemplateDummy {
    index_type           dummy_index_type;
};


#endif
