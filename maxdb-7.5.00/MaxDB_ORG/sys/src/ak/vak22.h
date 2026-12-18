
/* some common prolog for every module
 */

#ifndef VAK22_H
#define VAK22_H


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

#define c_is_rollback                  true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     a22_grant_glob
{
    tak_sysbufferaddress g2tablearr1;
    tak_syspointerarr   g2p_arr;
    tsp00_KnlIdentifier g2authname;
    tgg00_Surrogate     g2auth_id;
    tgg00_Surrogate     g2role_id;
    tsp00_KnlIdentifier g2tablen;
    tsp00_KnlIdentifier g2coln;
    tsp00_KnlIdentifier g2username;
    tgg00_Surrogate     g2user_id;
    integer             g2ci;
    tak_sysbufferaddress g2privbuf;
    tgg00_SysInfoKey    g2privkey;
    tak_sysbufferaddress g2userbuf;
    tgg00_SysInfoKey    g2userkey;
    tak_privilege       g2privileges;
    tak_privilege       g2grantor_priv;
    tak_privilege       g2old_user_priv;
    tak_columnset       g2selreccolno;
    tak_columnset       g2updreccolno;
    tak_columnset       g2all_col_privset;
    integer             g2user_count;
    tsp00_Int4          g2ti;
    integer             g2tiuser;
    integer             g2tispec;
    integer             g2tiupd;
    integer             g2tisel;
    integer             g2tisup;
    integer             g2tiref;
    pasbool             g2sequence;
    tgg91_FileVersion   g2versno;
    pasbool             g2allprivileges;
    pasbool             g2grant_option;
} a22_grant_glob;


#endif
