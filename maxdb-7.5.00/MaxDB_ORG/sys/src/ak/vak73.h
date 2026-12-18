
/* some common prolog for every module
 */

#ifndef VAK73_H
#define VAK73_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_in_union                     true    /* a54_dml_init */
#define c_make_new_res                 true    /* a663_get_result_info */
#define c_all                          true    /* a660_search_one_table */
#define c_check_teresult               true    /* a660_search_one_table */
#define c_needs_twuseold               true    /* a660_new_pparsp */
#define c_complicate                   true    /* a660_new_pparsp */
#define c_do_cdel                      true    /* a663_del_result */
#define c_del_resname_rec              true    /* a663_del_result */
#define c_subquery                     true    /* a73_ex_describe */
#define c_rescount_len61                       11    /* mxsp_resnum for pre 6.2 */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     mfetchrec
{
    integer             mfr_count1;
    integer             mfr_count2;
    integer             mfr_cnt;
    tsp00_Int2          mfr_reclength;
    tgg00_BasisError    mfr_b_err;
} mfetchrec;


#endif
