
/* some common prolog for every module
 */

#ifndef VAK660_H
#define VAK660_H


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

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK71_H
#include "gak71.h"
#endif

#ifndef GSP03_H
#include "gsp03.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_del_old_rec                  true    /* a10_copy_catalog_rec */
#define c_add_new_rec                  true    /* a10_copy_catalog_rec */
#define c_use_extcolno                 true    /* a16col_to_view_description */
#define c_in_union                     true    /* a54_dml_init */
#define c_new_keylen                   true    /* ak660phase_division */
#define c_having_part                  true    /* ak660two_phase */
#define c_store_infos                  true    /* ak660endpart */
    /*                           ak660two_phase */
#define c_repl_only                    true    /* ak660move_in_hbuf */
#define c_where_done                   true    /* ak660two_repl_complex_output */
#define c_functions_not_single_fields  true
    /*                           ak660qual_part_transfer */
    /*                           ak660two_repl_complex_output */
#define c_output                       true    /* ak660where_transfer */
#define c_needs_twuseold               true    /* a660_new_pparsp */
    /*                           a660_lowpars_pparsp */
#define c_from_sel_found               true    /* a660_query_execute */
#define c_check_teresult               true    /* a660_search_one_table */
#define c_make_new_res                 true    /* a663_get_result_info */
#define c_only_having_columns_get      true    /* a67_corr_search */
#define c_only_split                   true    /* a67_corr_search */
#define c_is_not_corr_search           true    /* a67_sel2_second_part */
#define c_last_pars_part               true    /* a67_sel2_second_part */
#define c_update_changepos             true    /* a67_update_atinoutpos */
#define c_no_predefined_pno                     0    /* a67_corr_search */
#define c_without_data                 true    /* a06cpy_mblock */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     where_rec
{
    tsp00_Int2          start;
    tsp00_Int2          length;
} where_rec;
typedef ARRAY_TYPE_MSP00 (         where_array, where_rec, 4096);
typedef where_array               *where_arr_ptr;
    /* PTS 1113318 E.Z. */

typedef struct                     t_store_for_endpart
{
    tgg00_SysInfoKey    ke;
    tgg00_SysInfoKey    param_parskey;
    integer             hinoutpos;
    integer             hkeylen;
    integer             hreclen;
    pasbool             const_par_expr;
    pasbool             first_res;
    pasbool             h_use_rowno;
    tgg04_Distinct      hd_distinct;
    pasbool             hd_single;
    integer             hd_colcount;
    integer             hd_rowno;
    pasbool             hdm_union;
    pasbool             messbuf_stored;
    tsp00_Uint1         lowpars;
    tgg00_MessType2     m2type;
    tsp00_Int2          old_subcntlevel;
    tgg00_FileId        last_res_tree;
    tgg00_MessBlockPtr  hmbp;
    tgg00_QualBufPtr    hqbp;
    tak_sysbufferaddress hbuf;
} t_store_for_endpart;


#endif
