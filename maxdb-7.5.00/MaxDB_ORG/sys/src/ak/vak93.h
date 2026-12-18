
/* some common prolog for every module
 */

#ifndef VAK93_H
#define VAK93_H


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

#ifndef GSP03_1_H
#include "gsp03_1.h"
#endif

#ifndef VSP008_H
#include "vsp008.h"
#endif

#ifndef GGG11_H
#include "ggg11.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_intern_call                  true    /* a507_putval */
#define c_n_rel                        true    /* a52_ex_commit_rollback */
#define c_normal_release               true    /* a52_ex_commit_rollback */
#define c_utilityprocess               true    /* a92_reject */
#define c_corr_select                  true    /* a92_mode_analyzer */
#define c_kernel_is_dest               true    /* a93swap_packet_header */
#define c_user_cmd                     true    /* ak93one_command */
    /* ------------------------------------------------------------ */
    /* Constants used for a packet returned to a pre6.2 application */
    /* ------------------------------------------------------------ */
    /* A special defined_byte was used for resultcounts. */
#define c_is_rollback                  true
    /* PTS 1105744 E.Z. */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
