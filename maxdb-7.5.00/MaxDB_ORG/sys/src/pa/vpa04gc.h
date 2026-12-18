
/* some common prolog for every module
 */

#ifndef VPA04GC_H
#define VPA04GC_H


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

#define tsp77encoding                  (pa04gGetEncodingType ( SWORD format ))
#define static                         (pa04gcIsVarChar ( SWORD format ))
#define static                         (* pa04SearchTerminator ( void * ptr , int len ))
#define static                         (pa04DetermineLength ( UDWORD * c_len_ptr , UCHAR * c_ptr , SQLULEN real_c_len , SWORD real_c_type ))


#endif
