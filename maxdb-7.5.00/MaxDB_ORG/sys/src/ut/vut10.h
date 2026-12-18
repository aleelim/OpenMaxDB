
/* some common prolog for every module
 */

#ifndef VUT10_H
#define VUT10_H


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

#ifndef GGG04_H
#include "ggg04.h"
#endif

#ifndef GAK00_H
#include "gak00.h"
#endif

#ifndef VAK001_H
#include "vak001.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define x_get                                   1
#define x_ins                                   2
#define x_upd                                   3
#define x_del                                   4
#define x_exit                                  5
#define c_display_msg                           1
#define label_help                              1
#define k_field_len                            49
#define info_field_len                       8081
#define msg20_main_menu                 "     MAIN MENU      "
#define msg20_key_input                 "     KEY INPUT      "
#define str_diag_catalog                "CATALOG "
#define help1                           "0001 = BASERECORD         0003 = NAMED INDEX      "
#define help2                           "0004 = SINGLE INDEX       0006 = PRIVILEGE        "
#define help3                           "0007 = PRIVILEGE USER     0008 = VIEW TEXT        "
#define help4                           "                          000A = VIEW DESCRIPTION "
#define help5                           "000B = MESSAGE BUFFER     000F = LINK DEFAULT     "
#define help6                           "0010 = PRIVILEGE PROC     0011 = DEFAULT          "
#define help7                           "0012 = CONSTRAINT         0013 = FOREIGN KEY      "
#define help8                           "0014 = PRIMARY KEY        0015 = TRIGGER          "
#define help9                           "0016 = CONSTRAINTNAME     0017 = ALTERDATE        "
#define help10                          "0020 = BASIS VIEWQUAL     0021 = JOIN VIEWQUAL    "
#define help11                          "0022 = STACK VIEWQUAL     0023 = EXPCOL VIEWQUAL  "
#define help12                          "0041 = TABLE REF          0042 = USER             "
#define help13                          "0043 = SERVERDB           0044 = SITESET          "
#define help14                          "0045 = SERVERDB NAME      0046 = DOMAIN           "
#define help15                          "0047 = USERTAB            0048 = USAGE            "
#define help16                          "0049 = SYSUSER            004A = PROC REF         "
#define help17                          "004B = PROC PRIV          004C = REF PROC         "
#define help18                          "004D = USER REF           004E = DOMAIN REF       "
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
