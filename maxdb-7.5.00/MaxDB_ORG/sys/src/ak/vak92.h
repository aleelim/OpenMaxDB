
/* some common prolog for every module
 */

#ifndef VAK92_H
#define VAK92_H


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

#ifndef VSP008_H
#include "vsp008.h"
#endif

#ifndef GGG11_H
#include "ggg11.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_change_to_upper              true    /* ak92unicode_map */
#define c_uni_map                      true    /* a92_map_into_upper */
#define c_release_packet               true    /* a542internal_packet */
#define c_to_unicode                   true    /* a07_hex_uni_err */
#define c_uni_swap                     true    /* ak92subst_len */
#define c_is_rollback                  true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak92optimize_info
{
    pasbool             oi_try;
    pasbool             oi_cost_check;
    pasbool             oi_filler1;
    pasbool             oi_filler2;
    integer             oi_max_select;
    integer             oi_select_cnt;
    tgg00_FileId        oi_tree;
} tak92optimize_info;

typedef struct                     tak92LongDemDataPtr
{
    union
    {
    /* 1 */
        struct tak92LongDemDataPtr_1
        {
            tak_longdemand_ptr  LdPtr_F;
        } C_1;
    /* 2 */
        struct tak92LongDemDataPtr_2
        {
            tgg00_VoidPtr       VoidPtr_F;
        } C_2;
    /* 3 */
        struct tak92LongDemDataPtr_3
        {
            tsp00_Int4         *Int4Ptr_F;
        } C_3;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tak_longdemand_ptr &LdPtr                  ()  { return this->variant.C_1.LdPtr_F; };
    tgg00_VoidPtr      &VoidPtr                ()  { return this->variant.C_2.VoidPtr_F; };
    tsp00_Int4 *       &Int4Ptr                ()  { return this->variant.C_3.Int4Ptr_F; };
    /* const accessor functions */
    const tak_longdemand_ptr &LdPtr                  () const  { return this->variant.C_1.LdPtr_F; };
    const tgg00_VoidPtr &VoidPtr                () const  { return this->variant.C_2.VoidPtr_F; };
    tsp00_Int4 * const  &Int4Ptr                () const  { return this->variant.C_3.Int4Ptr_F; };
#endif    /* defined (__cplusplus) */
} tak92LongDemDataPtr;


#endif
