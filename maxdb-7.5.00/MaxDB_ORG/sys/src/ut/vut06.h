
/* some common prolog for every module
 */

#ifndef VUT06_H
#define VUT06_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define display_msg                             1
#define display_pagecount                      10
#define display_interval                        5    /* seconds */
#define mx_yes_no                               2
#define retcode_io_error               (- 903)
#define suppress_next_msg                       3
#define msg_hostfn                      "HOST FILE NAME      "
#define errtext_cancelled               "CANCELLED                               "
    /*
      C O M M A N D */
#define cmd_clear_save                  "END SAVE CLEAR      "
    /* */
#define c_immediate_displ              true
#define c_prot_wanted                  true
#define c_req_only                     true
#define c_upper_case                   true
#define c_warning                      true
#define c_write_prot                   true
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
