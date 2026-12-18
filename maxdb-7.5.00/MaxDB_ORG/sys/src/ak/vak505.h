
/* some common prolog for every module
 */

#ifndef VAK505_H
#define VAK505_H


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

#ifndef GAK68_H
#include "gak68.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_in_join                      true    /* a503build_union_buffer */
#define c_complicate                   true    /* a52_rest_lock_statement */
#define c_in_union                     true    /* a54_dml_init */
#define c_act_rescnt                   true    /* a58exec_link_caused_dml */
#define c_make_new_res                 true    /* a663_get_result_info */
#define c_use_old_rescnt               true    /* a682_execute_join */
#define c_del_parsinfos                true    /* a682_execute_join */
#define c_result_wanted                true    /* a05qualification_test */
#define c_check_new_rec                true    /* a05qualification_test */
#define c_intern_call                  true    /* a507_putval */
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
