
/* some common prolog for every module
 */

#ifndef VAK726_H
#define VAK726_H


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


/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum t_strat_compare_Enum
{
    no_including,
    equal_strats,
    oldstrat_includes_newstrat,
    newstrat_includes_oldstrat
} t_strat_compare_Enum;
typedef t_strat_compare_Enum t_strat_compare_Param;
typedef ENUM_TYPE_MSP00 (          t_strat_compare, t_strat_compare_Enum, newstrat_includes_oldstrat, unsigned char);

struct tak726_TemplateDummy {
    t_strat_compare      dummy_t_strat_compare;
};


#endif
