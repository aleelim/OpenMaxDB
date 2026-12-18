
/* some common prolog for every module
 */

#ifndef VBD72_H
#define VBD72_H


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

#ifndef GGG11_H
#include "ggg11.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_count_duplicates             true
    /* */
    /* the following constants are machine dependend */
    /* from /usr/include/float.h */
#define c_dbl_epsilon                  (2.2204460492503131 e - 16)    /* bd72estimate_sample */
    /* */
#define MAX_LIST_OF_DUPLICATES_BD72          1024
    /* within one level 1 subtree only, >30% of one page = nonsense */
#define cbd72_max_rec_in_prim_page     (( MAX_BOTTOM_BD00 - BODY_BEG_BD00 ) / ( MIN_RECORD_LEN_BD00 + POINTERSIZE_BD00 ))

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     bd72ListOfDuplicates
{
    pasbool             ld_DoLeafScanOnly_bd72;
    pasbool             ld_Filler_bd72;
    tsp00_Int2          ld_FirstFree_bd72;
    ARRAY_VAR_MSP00 (         ld_ChainedLeaves_bd72, tsp00_PageNo, MAX_LIST_OF_DUPLICATES_BD72);
} bd72ListOfDuplicates;

typedef struct                     bd72col_of_node
{
    ARRAY_VAR_MSP00 (         pos, tsp00_Int2, cbd72_max_rec_in_prim_page);
    ARRAY_VAR_MSP00 (         len, tsp00_Int2, cbd72_max_rec_in_prim_page);
} bd72col_of_node;


#endif
