
/* some common prolog for every module
 */

#ifndef VAK724_H
#define VAK724_H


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

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK70_H
#include "gak70.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_level_max                             3
#define c_skip                         true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum t_access_kind_set__Enum
{
    ak_key,
    ak_inv,
    ak_const_TRUE,
    ak_const_FALSE
} t_access_kind_set__Enum;
typedef t_access_kind_set__Enum t_access_kind_set__Param;
typedef SMALLSET_TYPE_MSP00 (      t_access_kind_set, t_access_kind_set__Enum, ak_const_FALSE);

typedef struct                     t_pred_scanner
{
    tsp00_Int2          ps_startpos;
    tsp00_Int2          ps_stoppos;
    t_access_kind_set   ps_access_kind;
    tsp00_C3            ps_filler;
} t_pred_scanner;

typedef struct                     t_leveltype
{
    t_pred_scanner      lv_predicate;
    tsp00_Int2          lv_levelfound;
    tsp00_Int2          lv_levelstart;
    ARRAY_VAR_MSP00 (         lv_levelend, pasbool, c_level_max);
} t_leveltype;

typedef struct                     t_qual_scanner
{
    tsp00_Int2          qs_start;
    tsp00_Int2          qs_stop;
    tsp00_Int2          qs_actpos;
} t_qual_scanner;

struct tak724_TemplateDummy {
    t_access_kind_set    dummy_t_access_kind_set;
};


#endif
