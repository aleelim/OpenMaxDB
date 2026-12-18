
/* some common prolog for every module
 */

#ifndef VAK52_H
#define VAK52_H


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

#ifndef VSP008_H
#include "vsp008.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_return_result                true    /* a52_rest_lock_statement */
#define c_complicate                   true    /* a52_rest_lock_statement */
    /*                          a660_new_pparsp */
#define c_normal_release               true    /* a52_ex_commit_rollback  */
    /*                          a52release_session */
#define c_all                          true    /* ak52get_table */
#define c_check_one_to_one             true    /* ak52joinview_tablelock */
#define c_release                      true    /* ak52return_parsid */
    /*                          a663commit_rollback */
#define c_call_from_rsend              true    /* a06lsend_mess_buf */
#define c_add_sysinfo                  true    /* a10_add_repl_sysinfo */
#define c_in_union                     true    /* a54_dml_init */
#define c_check_teresult               true    /* a660_search_one_table */
#define c_first_parsinfo               true    /* a660_new_pparsp */
#define c_is_rollback                  true

/******************************************
 *               T Y P E S                *
 ******************************************/

    /* pop_stack_type = (pop, delete_top, read_top); */

typedef struct                     tak52trans_end_info
{
    tgg00_MessType      tei_m_type;
    tgg00_MessType2     tei_m2_type;
    pasbool             tei_release;
    pasbool             tei_normal_release;
    pasbool             tei_drda_access;
    pasbool             tei_two_phase;
    pasbool             tei_rolled_back;
    tgg00_BasisError    tei_b_err;
} tak52trans_end_info;


#endif
