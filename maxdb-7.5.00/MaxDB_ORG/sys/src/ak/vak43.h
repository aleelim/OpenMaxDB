
/* some common prolog for every module
 */

#ifndef VAK43_H
#define VAK43_H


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

#ifndef GAK40_H
#include "gak40.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_scan_temp                    true
#define c_scan_private                 true
#define c_scan_nonprivate              true
#define c_scan_public                  true
#define c_use_synonyms                 true
#define c_all_base                     true
#define c_null                         true
#define c_to_undef                     true
#define c_use_tables                   true
#define c_use_dbprocs                  true
#define c_use_sequences                true
#define c_is_synonym                   true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum t43_user_check_Enum
{
    user_specified,
    all_user,
    only_dbas
} t43_user_check_Enum;
typedef t43_user_check_Enum t43_user_check_Param;
typedef ENUM_TYPE_MSP00 (          t43_user_check, t43_user_check_Enum, only_dbas, unsigned char);

struct tak43_TemplateDummy {
    t43_user_check       dummy_t43_user_check;
};


#endif
