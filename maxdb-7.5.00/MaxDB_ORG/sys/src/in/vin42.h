
/* some common prolog for every module
 */

#ifndef VIN42_H
#define VIN42_H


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

#define monday                                  1
#define friday                                  5
#define saturday                                6
#define sunday                                  7

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef char                       weekday;

typedef enum time_unit_Enum
{
    seconds,
    minutes,
    hours
} time_unit_Enum;
typedef time_unit_Enum time_unit_Param;
typedef ENUM_TYPE_MSP00 (          time_unit, time_unit_Enum, hours, unsigned char);

typedef struct                     date_rec
{
    union
    {
    /* true */
        struct date_rec_true
        {
            integer             year_F;
            integer             month_F;
            integer             day_F;
        } C_true;
    /* false */
        struct date_rec_false
        {
            integer             hour_F;
            integer             minute_F;
            integer             second_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    integer            &year                   ()  { return this->variant.C_true.year_F; };
    integer            &month                  ()  { return this->variant.C_true.month_F; };
    integer            &day                    ()  { return this->variant.C_true.day_F; };
    integer            &hour                   ()  { return this->variant.C_false.hour_F; };
    integer            &minute                 ()  { return this->variant.C_false.minute_F; };
    integer            &second                 ()  { return this->variant.C_false.second_F; };
    /* const accessor functions */
    const integer      &year                   () const  { return this->variant.C_true.year_F; };
    const integer      &month                  () const  { return this->variant.C_true.month_F; };
    const integer      &day                    () const  { return this->variant.C_true.day_F; };
    const integer      &hour                   () const  { return this->variant.C_false.hour_F; };
    const integer      &minute                 () const  { return this->variant.C_false.minute_F; };
    const integer      &second                 () const  { return this->variant.C_false.second_F; };
#endif    /* defined (__cplusplus) */
} date_rec;

struct tin42_TemplateDummy {
    time_unit            dummy_time_unit;
};


#endif
