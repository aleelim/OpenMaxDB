
/* some common prolog for every module
 */

#ifndef VXT05_H
#define VXT05_H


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

#ifndef GSP05_H
#include "gsp05.h"
#endif

#ifndef GGG04_H
#include "ggg04.h"
#endif

#ifndef GAK00_H
#include "gak00.h"
#endif

#ifndef VAK001_H
#include "vak001.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_component                     "DIAGNOSE "
    /* */
#define c_io_open                       "OPEN  "
#define c_io_read                       "READ  "
#define c_io_seek                       "SEEK  "
#define c_io_write                      "WRITE "
    /* */
#define c_pfkey_explorer                "explorer"
#define c_call_explorer                 "EXEC explorer .   "
    /* */
#define c_entry_pos_msg                 "invalid entry pos                       "
#define c_pos_msg                       "illegal seek position specified         "
#define c_alloc_msg                     "allocation of io-block failed           "
#define c_pages_msg                     "invalid pages per block                 "
#define c_undo_fn                       "editbuf.tmp "
    /* */
#define c_immediate_displ              true
#define c_return_pfkey                 true
#define c_upper_case                   true
#define c_warning                      true
#define c_with_zero                    true
    /* */
#define c_msg                                   1
#define c_in                                    2
#define c_display_interval                      5
#define c_max_pages_per_block                  32
#define c_pt2_pos                               6
#define c_pt_pos                                5
#define maxhexlength                            8
#define maxint4length                          10
#define retcode_io_error               (- 903)
#define maxint4string                   "2147483647"
    /* */
#define mx_min_vtrace_head                     16
#define mx_min_logentry_head                   12
    /* */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
