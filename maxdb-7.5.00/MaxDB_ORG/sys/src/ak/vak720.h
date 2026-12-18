
/* some common prolog for every module
 */

#ifndef VAK720_H
#define VAK720_H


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

#ifndef GAK71_H
#include "gak71.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

    /* maximum number of values to evaluate in SUBQ conditions */
#define c_max_subq_eval_cnt                    50
#define c_sample                       true
#define c_count_recs                   true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     t_key_eval_rec
{
    tak70_eval_rec      ker_strat_range;
    tak70_eval_rec      ker_strat_IN_SUBQ;
    pasbool             ker_subq_strat;
} t_key_eval_rec;


#endif
