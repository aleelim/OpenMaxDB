
/* some common prolog for every module
 */

#ifndef VAK63_H
#define VAK63_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_table_required               true    /* a02_acolumnspec */
#define c_null_allowed                 true    /* a03_avalue_spec */
    /*                          a03_l_avalue_list */
#define c_stamp_allowed                true    /* a03_avalue_spec */
    /*                          a03_l_avalue_list */
#define c_default_allowed              true    /* a03_avalue_spec */
    /*                          a03_l_avalue_list */
#define c_sysuser_allowed              true    /* a03_avalue_spec */
    /*                          a03_l_avalue_list */
#define c_one_valsubquery              true    /* a60_asub_query */
#define c_duration_allowed             true    /* ak63aterm */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum allow_type_Enum
{
    a_value,
    a_predicate
} allow_type_Enum;
typedef allow_type_Enum allow_type_Param;
typedef ENUM_TYPE_MSP00 (          allow_type, allow_type_Enum, a_predicate, unsigned char);

typedef enum list_type_Enum
{
    lt_unknown,
    lt_subquery,
    lt_value_expression,
    lt_one_list,
    lt_list_of_lists
} list_type_Enum;
typedef list_type_Enum list_type_Param;
typedef ENUM_TYPE_MSP00 (          list_type, list_type_Enum, lt_list_of_lists, unsigned char);

struct tak63_TemplateDummy {
    allow_type           dummy_allow_type;
    list_type            dummy_list_type;
};


#endif
