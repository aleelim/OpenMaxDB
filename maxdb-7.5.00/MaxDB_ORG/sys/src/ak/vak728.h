
/* some common prolog for every module
 */

#ifndef VAK728_H
#define VAK728_H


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

#ifndef GAK68_H
#include "gak68.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_all                          true    /* a06_systable_get */
    /* --------------------------------------------------- */
#define c_str_empty                             0
#define c_str_no_result                         1
#define c_str_table_scan                        2
#define c_str_inv_scan                          3
    /**/
#define c_str_key_rang                          4
#define c_str_key_eq                            5
#define c_str_key_in                            6
#define c_str_key_subq                          7
    /**/
#define c_str_inv_rang                          8
#define c_str_inv_eq                            9
#define c_str_inv_in                           10
#define c_str_inv_subq                         11
    /**/
#define c_str_different                        12
#define c_str_catscan                          13
#define c_str_catscan_user                     14
#define c_str_catkey                           15
#define c_str_not_now                          16
#define c_str_j_all_invs                       17
#define c_str_j_start_invs                     18
#define c_str_j_inv                            19
#define c_str_j_start_keys                     20
#define c_str_j_keynext                        21
#define c_str_j_all_keys_eq                    22
#define c_str_j_keyeq                          23
    /* This shouldn't happen, so it appears in no section at all. */
#define c_str_unknown                          24
    /* part of strategies */
#define c_strat_index                          25
#define c_strat_key                            26
#define c_strat_sortcol                        27
#define c_max                                  27

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         tak728_strat_texts, tsp00_C40, c_max - 0 + 1);


#endif
