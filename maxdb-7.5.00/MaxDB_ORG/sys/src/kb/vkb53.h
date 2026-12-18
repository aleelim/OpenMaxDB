
/* some common prolog for every module
 */

#ifndef VKB53_H
#define VKB53_H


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

#ifndef GGG11_H
#include "ggg11.h"
#endif

#ifndef GKB05_H
#include "gkb05.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define COLLISION_TEST                 true
#define NOWAIT                         true
#define PERM                           true
#define c_internal_session             true

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         t_AllLocks, tkb05_WantedLock, MAX_QUALBUF_LOCKS_GG00);


#endif
