
/* some common prolog for every module
 */

#ifndef VAK35_H
#define VAK35_H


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

#ifndef VSP0031_H
#include "vsp0031.h"
#endif

#ifndef GAK30_H
#include "gak30.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define ignore_no_errors               false
#define c_is_rollback                  true
#define c_reset_sum                    true    /* b21m_reset_monitor */
#define c_is_select                    true    /* b21mp_is_select */
#define c_with_zero                    true    /*g17int4to_line*/
#define c_trans_to_uni                 true    /* a07_hex_uni_error  */
#define c_unicode_wid                           2    /* a07_hex_uni_error  */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum t_utilheader_kind_Enum
{
    uhk_request,
    uhk_receive,
    uhk_save
} t_utilheader_kind_Enum;
typedef t_utilheader_kind_Enum t_utilheader_kind_Param;
typedef ENUM_TYPE_MSP00 (          t_utilheader_kind, t_utilheader_kind_Enum, uhk_save, unsigned char);

struct tak35_TemplateDummy {
    t_utilheader_kind    dummy_t_utilheader_kind;
};


#endif
