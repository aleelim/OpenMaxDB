
/* some common prolog for every module
 */

#ifndef VPC19_H
#define VPC19_H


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


typedef struct                     cpr00_MapDatatype
{
    union
    {
    /* TRUE */
        struct cpr00_MapDatatype_TRUE
        {
            tsp00_Int2          coltype_F;
        } C_TRUE;
    /* FALSE */
        struct cpr00_MapDatatype_FALSE
        {
            tsp00_DataType      datatype_F;
        } C_FALSE;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Int2         &coltype                ()  { return this->variant.C_TRUE.coltype_F; };
    tsp00_DataType     &datatype               ()  { return this->variant.C_FALSE.datatype_F; };
    /* const accessor functions */
    const tsp00_Int2   &coltype                () const  { return this->variant.C_TRUE.coltype_F; };
    const tsp00_DataType &datatype               () const  { return this->variant.C_FALSE.datatype_F; };
#endif    /* defined (__cplusplus) */
} cpr00_MapDatatype;


#endif
