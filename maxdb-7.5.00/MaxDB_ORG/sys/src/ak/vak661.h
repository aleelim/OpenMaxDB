
/* some common prolog for every module
 */

#ifndef VAK661_H
#define VAK661_H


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

#ifndef GAK71_H
#include "gak71.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_output_during_execution      true    /* a501do_execute */
#define c_first_parsinfo               true    /* a660_new_pparsp */
#define c_complicate                   true    /* a660_new_pparsp */
#define c_new_parsinfo                 true    /* a660_query_execute */
#define c_from_sel_found               true    /* a660_query_execute */
    /*                           ak661a_corr_subquery */
#define c_last_corr_query              true    /* a661_corr_sub */
#define c_do_cdel                      true    /* a663_del_result */
#define c_del_resname_rec              true    /* a663_del_result */
#define c_subquery                     true    /* a73_ex_describe */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
