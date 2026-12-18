
/* some common prolog for every module
 */

#ifndef VAK508_H
#define VAK508_H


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

#ifndef VSP008_H
#include "vsp008.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_intern_getval                true    /* ak508get_one_long_column  */
#define c_lock_excl                    true    /* a508_unlock_lock_lcolumnid */
#define c_invalid_longcolcnt           (- 1)    /* PTS 1122546 D.T. */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
