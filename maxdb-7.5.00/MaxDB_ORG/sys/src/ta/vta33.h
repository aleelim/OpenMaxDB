
/* some common prolog for every module
 */

#ifndef VTA33_H
#define VTA33_H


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

#ifndef VSP001_H
#include "vsp001.h"
#endif

#ifndef VSP004_H
#include "vsp004.h"
#endif

#ifndef VSP008_H
#include "vsp008.h"
#endif

#ifndef GTA00_H
#include "gta00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define enter_cmd_msg                   "Enter command:                          "
#define nohelp_msg                      "no help information available           "
#define msg30_dbmcli                    "          DBMCLI              "
#define comment_symbol                 '*'
#define n_exit                          "EXIT        "
#define n_bye                           "BYE         "
#define n_release                       "RELEASE     "
#define n_quit                          "QUIT        "
#define command_delimiter              '!'
#define dbmapi_packet_size                  16384
    /* ! 16384 : have to corresponding to csp9_ctrl_packet_size ! */

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef OLDPASCALSTRING_TYPE_MSP00 (  t33_dbmapi_packet, dbmapi_packet_size);
typedef CSTRING_TYPE_MSP00      (  t33_dbmapi_packetc, dbmapi_packet_size);


#endif
