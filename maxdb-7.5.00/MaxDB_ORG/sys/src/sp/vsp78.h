
/* some common prolog for every module
 */

#ifndef VSP78_H
#define VSP78_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define monday                                  1
    /*   tuesday         = 2;   */
    /*   wednesday       = 3;   */
    /*   thursday        = 4;   */
#define friday                                  5
#define saturday                                6
#define sunday                                  7
#define c_ordinal                      true    /* g03dict_...  */
#define c_julian_base_year                    763
#define c_julian_base_day                     261    /* 18.09.       */
#define c_julian_base_offset              2000000    /* 18.09.0763   */
#define c_julian_min_day                  1721424    /* 01.01.0001   */
#define c_format_magic                         16
#define c_to_date_format               true    /* s78df_analyze */
#define csp78_19_min_msgno                  17610
#define csp78_19_max_msgno                  17613
#define csp78_90_min_msgno                  17620
#define csp78_90_max_msgno                  17621
#define csp78_19th_min_msgno                17630
#define csp78_19th_max_msgno                17633
#define csp78_90th_min_msgno                17640
#define csp78_90th_max_msgno                17641
#define csp78_etc_min_msgno                 17650
#define csp78_etc_max_msgno                 17651
#define csp78_mon_min_msgno                 17660
#define csp78_mon_max_msgno                 17662
#define csp78_day_min_msgno                 17670
#define csp78_day_max_msgno                 17671
#define csp78_rom_min_msgno                 17680
#define csp78_rom_max_msgno                 17682
#define csp78_mer_min_msgno                 17690
#define csp78_mer_max_msgno                 17691

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     format_cast
{
    union
    {
    /* true */
        struct format_cast_true
        {
            tsp00_Uint1         format_int_F;
        } C_true;
    /* false */
        struct format_cast_false
        {
            tsp6_date_fmt_elem  fmt_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Uint1        &format_int             ()  { return this->variant.C_true.format_int_F; };
    tsp6_date_fmt_elem &fmt                    ()  { return this->variant.C_false.fmt_F; };
    /* const accessor functions */
    const tsp00_Uint1  &format_int             () const  { return this->variant.C_true.format_int_F; };
    const tsp6_date_fmt_elem &fmt                    () const  { return this->variant.C_false.fmt_F; };
#endif    /* defined (__cplusplus) */
} format_cast;

typedef enum mod_set__Enum
{
    mod_upper,
    mod_lower,
    mod_fill,
    mod_exact,
    mod_spelled,
    mod_ordinal,
    mod_iso,
    mod_signed_years
} mod_set__Enum;
typedef mod_set__Enum mod_set__Param;
typedef SMALLSET_TYPE_MSP00 (      mod_set, mod_set__Enum, mod_signed_years);

typedef struct                     modifier_cast
{
    union
    {
    /* true */
        struct modifier_cast_true
        {
            tsp00_Uint1         mod_int_F;
        } C_true;
    /* false */
        struct modifier_cast_false
        {
            mod_set             mods_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Uint1        &mod_int                ()  { return this->variant.C_true.mod_int_F; };
    mod_set            &mods                   ()  { return this->variant.C_false.mods_F; };
    /* const accessor functions */
    const tsp00_Uint1  &mod_int                () const  { return this->variant.C_true.mod_int_F; };
    const mod_set      &mods                   () const  { return this->variant.C_false.mods_F; };
#endif    /* defined (__cplusplus) */
} modifier_cast;

struct tsp78_TemplateDummy {
    mod_set              dummy_mod_set;
};


#endif
