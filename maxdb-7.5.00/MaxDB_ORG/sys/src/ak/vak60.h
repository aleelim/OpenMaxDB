
/* some common prolog for every module
 */

#ifndef VAK60_H
#define VAK60_H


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

#ifndef VSP006_H
#include "vsp006.h"
#endif

#ifndef VSP008_H
#include "vsp008.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_table_required               true    /* a02_acolumnspec  */
    /*                              a02_ls_acolumnspec_list */
#define c_is_single_select             true    /* ak60atab_expr    */
#define c_stamp_allowed                true    /* a60_aquery_spec  */
    /*                              ak60select_list  */
#define c_may_for_update               true    /* ak60aupdate_of   */
#define c_outer_level                  true    /* ak60union_select */
#define c_trans_to_uni                 true    /* a07_hex_uni_err  */
#define c_unicode_wid                           2    /* a07_hex_uni_err  */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum ak60parts_allowed_Enum
{
    ak60is_not_allowed,
    ak60is_allowed,
    ak60is_needed,
    ak60was_found
} ak60parts_allowed_Enum;
typedef ak60parts_allowed_Enum ak60parts_allowed_Param;
typedef ENUM_TYPE_MSP00 (          ak60parts_allowed, ak60parts_allowed_Enum, ak60was_found, unsigned char);

typedef struct                     ak60syntax_helptype
{
    tsp00_Int2          sh_subcount;
    ak60parts_allowed   sh_resultname_allowed;
    ak60parts_allowed   sh_into_allowed;
    pasbool             sh_for_update_allowed;
    pasbool             sh_stamp_allowed;
    pasbool             sh_is_query_spec;
} ak60syntax_helptype;

struct tak60_TemplateDummy {
    ak60parts_allowed    dummy_ak60parts_allowed;
};


#endif
