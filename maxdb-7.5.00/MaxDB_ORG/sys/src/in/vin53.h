
/* some common prolog for every module
 */

#ifndef VIN53_H
#define VIN53_H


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

typedef unsigned char              byte;
typedef char                       bit;

typedef struct                     int_to_attribute
{
    union
    {
    /* true */
        struct int_to_attribute_true
        {
            byte                b_F;
        } C_true;
    /* false */
        struct int_to_attribute_false
        {
            tsp00_VtAttrib      a_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    byte               &b                      ()  { return this->variant.C_true.b_F; };
    tsp00_VtAttrib     &a                      ()  { return this->variant.C_false.a_F; };
    /* const accessor functions */
    const byte         &b                      () const  { return this->variant.C_true.b_F; };
    const tsp00_VtAttrib &a                      () const  { return this->variant.C_false.a_F; };
#endif    /* defined (__cplusplus) */
} int_to_attribute;


#endif
