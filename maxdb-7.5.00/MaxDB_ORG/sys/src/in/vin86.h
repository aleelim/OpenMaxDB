
/* some common prolog for every module
 */

#ifndef VIN86_H
#define VIN86_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
#endif

#ifndef GSP00_H
#include "gsp00.h"
#endif

#ifndef GGG00_H
#include "ggg00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define logon_box                             201
#define switch_logon                        18501

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tin86_logon_parms
{
    tsp00_KnlIdentifier username;
    tsp00_CryptPw       password;
    pasbool             get_ok;
    pasbool             connect_ok;
    pasbool             stop;
    integer             trial;
} tin86_logon_parms;
typedef tin86_logon_parms         *tin86_logon_pp;


#endif
