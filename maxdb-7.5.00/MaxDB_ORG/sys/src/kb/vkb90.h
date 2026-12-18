
/* some common prolog for every module
 */

#ifndef VKB90_H
#define VKB90_H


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

#ifndef VSP002_H
#include "vsp002.h"
#endif

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_2_H
#include "gsp03_2.h"
#endif

#ifndef GKB09_H
#include "gkb09.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

    /* PTS 1000437 UH */
#define PROC_FILL_GRADE                0.7    /* for proc desc hash list */
#define TIMEOUT_SERVER                        180    /* seconds */
#define TIMEOUT_RECEIVE                       600    /* seconds */
    /* */
#define IN_SERVER_REGION               true    /* PTS 1105291 JA 2000-01-07 */
#define INCLUSIVE                      true    /* PTS 1105291 JA 2000-01-07 */

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
