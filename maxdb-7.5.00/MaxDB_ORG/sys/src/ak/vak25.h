
/* some common prolog for every module
 */

#ifndef VAK25_H
#define VAK25_H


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

#define c_primary_table                         1
#define c_secondary_table                       2
#define c_drop_one_link                true
#define c_call_from_rsend              true    /* a06lsend_mess_buf */
#define c_get_all                      true
#define c_scan_views                   true
#define c_is_rollback                  true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     cycle_parameter
{
    tak_sysbufferaddress clinkbuf;
    tgg00_SysInfoKey    clinkkey;
    integer             crule_ind;
    pasbool             ccycletest;
    pasbool             cnot_cascade;
    pasbool             cself_ref;
} cycle_parameter;

typedef struct                     tak25_get_col_info
{
    pasbool             gci_prim_key;
    pasbool             gci_mult_index;
    pasbool             gci_is_pk_key;
    pasbool             gci_fk_is_key;
    pasbool             gci_is_unique;
    integer             gci_col_count;
    integer             gci_first_colno;
    integer             gci_outpos;
    integer             gci_fk_colindex;
    integer             gci_pk_colindex;
    tak_privilege       gci_p_priv;
} tak25_get_col_info;


#endif
