
/* some common prolog for every module
 */

#ifndef VAK544_H
#define VAK544_H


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

#ifndef GAK30_H
#include "gak30.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_sql_stmt_datalen                   7800    /* ak544cmd_analyze_rec_build */
#define c_only_key                     true
    /* */
#define c_fixed20_size                 (( ( 20 + 1 ) / 2 ) + 1)

/******************************************
 *               T Y P E S                *
 ******************************************/

    /* h.b. PTS 1105522 */

typedef enum tak544analyze_filter_type_Enum
{
    actSelect_eak544,
    actDelete_eak544,
    actInsert_eak544,
    actUpdate_eak544
} tak544analyze_filter_type_Enum;
typedef tak544analyze_filter_type_Enum tak544analyze_filter_type_Param;
typedef ENUM_TYPE_MSP00 (          tak544analyze_filter_type, tak544analyze_filter_type_Enum, actUpdate_eak544, unsigned char);

struct tak544_TemplateDummy {
    tak544analyze_filter_type dummy_tak544analyze_filter_type;
};


#endif
