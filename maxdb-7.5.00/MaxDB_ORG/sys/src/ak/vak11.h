
/* some common prolog for every module
 */

#ifndef VAK11_H
#define VAK11_H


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

#define cak11db2_min_float                      8
#define cak11db2_max_float                     16
#define cak11integer                           10
#define cak11default_fixed                      5
#define cak11sample_rows                    20000
#define cak11undef_sample              (- 1000)
#define cak11default_float                     16
#define cak11max_ext_precision                 64
#define cak11max_intern_precision              38
#define cak11smallint                           5
#define cak11release_packet            true
#define cak11fixed_length              true
#define c_is_rollback                  true
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
