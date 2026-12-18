
/* some common prolog for every module
 */

#ifndef VAK682_H
#define VAK682_H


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

#ifndef GGG11_H
#include "ggg11.h"
#endif

#ifndef GAK68_H
#include "gak68.h"
#endif

#ifndef GAK71_H
#include "gak71.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_append_data                  true
#define c_del_parsinfos                true
#define c_max_linkage                   "\xFF\xFF"

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak682_join1infos
{
    tgg00_FileId        j_old_tree;
    tsp00_Int4          j_rescnt;
    tsp00_Int2          j_act_join;
    tsp00_Int2          j_filler;
} tak682_join1infos;


#endif
