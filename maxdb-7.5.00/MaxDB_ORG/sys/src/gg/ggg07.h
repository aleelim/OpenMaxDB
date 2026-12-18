
/* some common prolog for every module
 */

#ifndef GGG07_H
#define GGG07_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define STRINVINRANGE_START_MXGG07             32    /* header of tgg07_StrInvInRange without keys */
#define STRATEGY_START_MXGG07                  80    /* StrategyInf - str_catalog */
    /*! STRATEGY_START_MXGG07 MOD ALLIGNMENT_GG00 = 0 !*/
    /**/
#define INV_DISTINCT_OPTIM_GG07        (- 2)
#define AUTO_DISTINCT_OPTIM_GG07                1
#define NO_DISTINCT_OPTIM_GG07                  0
#define KEYSEQLEN_OFFSET_GG07          (MAX_KEYLEN_GG00 + 1)
    /**/
    /* biggest size of all strategy structures */
#define MAX_STRATETGY_LEN_GG07                240
    /**/
#define MAX_COLPOSARR_IDX_GG07         (MAX_STRATEGY_KEYS_GG04 - 1)
    /**/
#define NOT_SEQUENCED_GG07             (- 5)
#define IS_UNDEFINED_GG07              (- 9999)
#define VARKEY_GG07                    (chr ( 255 ))
    /**/
#define cgg07_stratpos_offs                     8
    /**/
#define cgg07_left_len_eq_right_len             0
#define cgg07_left_len_le_right_len             1
#define cgg07_left_len_gt_right_len             2
    /**/
#define cgg07_maxnewpos                (MAX_COL_PER_TAB_GG00 + MAX_JOINS_GG04)
#define cgg07_maxdistinctfiles                 16

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         tgg07_ColPosArr, tsp00_Int2, MAX_COLPOSARR_IDX_GG07 - 0 + 1);
    /**/

typedef enum tgg07_SubqKind_Enum
{
    no_subquery,
    query_in_subq,
    normal_subquery
} tgg07_SubqKind_Enum;
typedef tgg07_SubqKind_Enum tgg07_SubqKind_Param;
typedef ENUM_TYPE_MSP00 (          tgg07_SubqKind, tgg07_SubqKind_Enum, normal_subquery, unsigned char);
    /**/
typedef ARRAY_TYPE_MSP00 (         tgg07_StrRaw, tsp00_C1, MAX_STRATETGY_LEN_GG07);
    /**/
