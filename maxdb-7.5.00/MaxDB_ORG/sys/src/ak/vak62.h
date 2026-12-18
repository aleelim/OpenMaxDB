
/* some common prolog for every module
 */

#ifndef VAK62_H
#define VAK62_H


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
#define c_in_union                     true    /* a54_dml_init */
#define c_last_pars_part               true    /* a54_select_last_part */
#define c_subquery_select              true    /* ak62_d_select */
    /*                              ak62_o_select */
#define c_first_parsinfo               true    /* a660_new_pparsp */
#define c_complicate                   true    /* a660_new_pparsp */
#define c_all                          true    /* a660_search_one_table */
#define c_check_teresult               true    /* a660_search_one_table */
#define c_do_cdel                      true    /* a663_del_result */
#define c_del_resname_rec              true    /* a663_del_result */
#define c_subquery                     true    /* a73_ex_describe */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
