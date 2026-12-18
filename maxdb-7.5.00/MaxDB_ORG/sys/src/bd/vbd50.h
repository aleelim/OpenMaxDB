
/* some common prolog for every module
 */

#ifndef VBD50_H
#define VBD50_H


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

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_3_H
#include "gsp03_3.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define MSG_1_WRONG_LOCK                "Excl Tree Lock needed   "
#define MSG_1_WRONG_LEVEL               "Tree level is <= 1      "
#define MSG_1_IDX_LOCK_EXIST            "Index Lock already exist"
    /* */
#define c_count_duplicates             true
#define c_upb_pages_to_count_recs               3
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
