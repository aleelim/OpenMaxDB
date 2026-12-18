
/* some common prolog for every module
 */

#ifndef VAK51_H
#define VAK51_H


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

#ifndef VSP006_H
#include "vsp006.h"
#endif

#ifndef VSP008_H
#include "vsp008.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define ascii_e                                69
#define ascii_n                                78
#define ascii_g                                71
#define c_null_allowed                 true    /* a03_avalue_spec */
#define c_stamp_allowed                true    /* a03_avalue_spec */
#define c_default_allowed              true    /* a03_avalue_spec */
#define c_sysuser_allowed              true    /* a03_avalue_spec */
#define c_call_from_rsend              true    /* a06lsend_mess_buf */
#define c_trans_to_uni                 true    /* a07_hex_uni_error */
#define c_with_defined                 true    /* ak51copy_code_tables */
#define c_unicode                      true    /* a51get_date_format */
#define c_normal_release               true    /* a52release_session */
#define c_release_packet               true    /* a542internal_packet */
#define c_corr_select                  true    /* a92_mode_analyzer */
#define c_for_init                     true    /* g03language */
#define c_to_date_format               true    /* s78df_analyze */
#define c_unicode_wid                           2    /* a07_hex_uni_err */

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         tak51head, tak_size_ptr, csp_maxint2 - 0 + 1);
typedef tak51head                 *tak51head_addr;


#endif
