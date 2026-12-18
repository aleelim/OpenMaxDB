
/* some common prolog for every module
 */

#ifndef VKB43_H
#define VKB43_H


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

#ifndef GKB05_H
#include "gkb05.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_collision_test               true
#define c_copy_target                  true
#define c_nowait                       true
#define c_use_shc_buf                  true
#define c_move_target                  true
    /**/
#define c_str_id_sign                         128
#define c_pos_str_id_sign                       3
    /* PTS 1120287 E.Z. */
#define c_write_core                   true
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
