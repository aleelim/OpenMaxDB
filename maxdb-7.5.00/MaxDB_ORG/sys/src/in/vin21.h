
/* some common prolog for every module
 */

#ifndef VIN21_H
#define VIN21_H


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

#ifndef VSP001_H
#include "vsp001.h"
#endif

#ifndef VSP004_H
#include "vsp004.h"
#endif

#ifndef VSP007_H
#include "vsp007.h"
#endif

#ifndef VSP008_H
#include "vsp008.h"
#endif

#ifndef VIN00_H
#include "vin00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define database_okay                           0
#define database_not_accessible        (- 8000)
#define user_not_connected             (- 8001)
#define packet_stat_error              (- 8888)
#define no_memory_for_restab           (- 904)
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
