
/* some common prolog for every module
 */

#ifndef VXT04_H
#define VXT04_H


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

#ifndef GKB00_H
#include "gkb00.h"
#endif

#ifndef GBD00_H
#include "gbd00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define ALIGNMENT                               4
#define KERNEL74_PAGE_TRAILER_SIZE              4
#define COMMIT_ENTRY_SIZE_WITH_TIMESTAMP         32

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     t_logpage_header
{
    tsp00_Int4          last_iosequence;
    tsp00_Uint1         pagetype;
    tsp00_Uint1         parityalg;
    tsp00_Int2          parityvalue;
    tsp00_Int4          date;
    tsp00_Int4          time;
    tsp00_Int4          queue_iosequence;
    tsp00_Int2          queueid;
    tsp00_Uint1         offsetcount;
    tsp00_Uint1         filler;
} t_logpage_header;

typedef struct                     t_afterimage_header
{
    tsp00_Uint1         actiontype;
    pasbool             isDone;
    tsp00_Int2          filler1;
    tsp00_Int4          entrySequence;
    tsp00_Int4          lastUndoEntrySequence;
    tgg91_TransNo       transno;
    tsp00_Int2          filler2;
} t_afterimage_header;

typedef struct                     t_action_object
{
    tgg00_OidSpace      oid;
    tgg00_ObjFileNo     fileno;
    tsp00_Uint2         bodySize;
    tsp00_Uint2         keySize;
    tgg91_PageRef       objversion;
    tsp00_Int2          filler2;
} t_action_object;


#endif
