
/* some common prolog for every module
 */

#ifndef VTA31_H
#define VTA31_H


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

#ifndef VSP008_H
#include "vsp008.h"
#endif

#ifndef GTA00_H
#include "gta00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define rc_req_failed                       10000
#define rc_sqlnotok                    (- 8888)
#define rc_sqltasklimit                (- 8026)
#define rc_sqltimeout                         700

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
