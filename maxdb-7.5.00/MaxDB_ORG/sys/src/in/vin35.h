
/* some common prolog for every module
 */

#ifndef VIN35_H
#define VIN35_H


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

#define complement                            256
#define min_int1                       (- 128)
#define max_int1                              127
#define min_int2                       (- 32768)
#define max_int2                            32767

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     real_map_c4
{
    union
    {
    /* true */
        struct real_map_c4_true
        {
            tsp00_Shortreal     map_real_F;
        } C_true;
    /* false */
        struct real_map_c4_false
        {
            tsp00_C4            map_c4_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Shortreal    &map_real               ()  { return this->variant.C_true.map_real_F; };
    tsp00_C4           &map_c4                 ()  { return this->variant.C_false.map_c4_F; };
    /* const accessor functions */
    const tsp00_Shortreal &map_real               () const  { return this->variant.C_true.map_real_F; };
    const tsp00_C4     &map_c4                 () const  { return this->variant.C_false.map_c4_F; };
#endif    /* defined (__cplusplus) */
} real_map_c4;

typedef struct                     real_map_c8
{
    union
    {
    /* true */
        struct real_map_c8_true
        {
            tsp00_Longreal      map_real_F;
        } C_true;
    /* false */
        struct real_map_c8_false
        {
            tsp00_C8            map_c8_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Longreal     &map_real               ()  { return this->variant.C_true.map_real_F; };
    tsp00_C8           &map_c8                 ()  { return this->variant.C_false.map_c8_F; };
    /* const accessor functions */
    const tsp00_Longreal &map_real               () const  { return this->variant.C_true.map_real_F; };
    const tsp00_C8     &map_c8                 () const  { return this->variant.C_false.map_c8_F; };
#endif    /* defined (__cplusplus) */
} real_map_c8;


#endif
