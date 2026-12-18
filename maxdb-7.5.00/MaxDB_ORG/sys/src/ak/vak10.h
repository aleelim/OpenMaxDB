
/* some common prolog for every module
 */

#ifndef VAK10_H
#define VAK10_H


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

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK40_H
#include "gak40.h"
#endif

#ifndef GAK68_H
#include "gak68.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_del_in_directory             true
#define c_del_dependecies              true
#define c_in_cache                     true
#define c_is_null                      true
#define c_zero_to_undef                true
#define cak10init_cache                true
#define cak10required_hit_rate                900
#define cak10min_temp_reads                   100
#define cak10supplement                         4
#define cak10dump_id_cache                   1801
#define cak10dump_id_freecache               1802
#define cak10sync                      true
#define cak10displaceTypesCnt                   4
#define cak10withoutData               true
#define msg_no_temp_sysk                "NO TEMP SYSKEY          "
#define msg_wrong_less                  "WRONG LESS PTR          "
#define msg_wrong_greater               "WRONG GREATER PTR       "
#define msg_wrong_lru                   "NOT IN LRU              "
#define msg_gap_found                   "GAP IN CACHE FOUND      "
#define c_call_from_rsend              true
#define c_is_rollback                  true
#define c_flush_temp                   true
#define c_via_kb                       true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tak10_find_kind_Enum
{
    nil_get,
    get,
    get_next
} tak10_find_kind_Enum;
typedef tak10_find_kind_Enum tak10_find_kind_Param;
typedef ENUM_TYPE_MSP00 (          tak10_find_kind, tak10_find_kind_Enum, get_next, unsigned char);

typedef struct                     tak10_find_info
{
    tak_cache_dir_pointer fi_ptr;
    tsp00_LcompResult   fi_res;
    tak10_find_kind     fi_kind;
} tak10_find_info;
    /* whenever changed change structure in vak102.cpp too !! */

typedef struct                     tak10cache_header
{
    tsp00_C4            ch_label;
    tsp00_Int4          ch_size;
    tsp00_BufAddr       ch_next_cache;

#if !defined (BIT64)

    tsp00_Int4          ch_filler;

#endif

} tak10cache_header;
typedef ARRAY_TYPE_MSP00 (         tak10_mblock_info, tsp00_MoveObjPtr, 5);


#endif
