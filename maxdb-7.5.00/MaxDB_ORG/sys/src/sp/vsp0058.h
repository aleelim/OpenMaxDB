
/* some common prolog for every module
 */

#ifndef VSP0058_H
#define VSP0058_H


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


typedef struct                     tsp0058_RTEInfo
{
    tsp00_Int4          NumOfUKTs;
    tsp00_Int4          NumOfUserUKTs;
    tsp00_DbName        ServerDB;
    tsp00_NodeId        ServerNode;
} tsp0058_RTEInfo;


#endif
