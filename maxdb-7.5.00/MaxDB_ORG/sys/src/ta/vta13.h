
/* some common prolog for every module
 */

#ifndef VTA13_H
#define VTA13_H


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

#ifndef GSP05_H
#include "gsp05.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define commentsign                    '*'
#define param_sign                     '&'
#define env_var_sign                   '$'
#define prompting_sign                 '>'
#define string_delimiter               '\''
#define mx_screen_line                         79
#define stmt_begin                      "BEGIN       "
#define stmt_display                    "&DISPLAY    "
#define stmt_else                       "ELSE        "
#define stmt_end                        "END         "
#define stmt_goto                       "&GOTO       "
#define stmt_init                       "INIT        "
#define stmt_if                         "IF          "
#define stmt_noscript                   "NOSCRIPT    "
#define stmt_label                      "&LABEL      "
#define stmt_nodisplay                  "&NODISPLAY  "
#define stmt_os                         "&OS         "
#define stmt_retcode                    "RETURNCODE  "
#define stmt_return                     "RETURN      "
#define stmt_script                     "SCRIPT      "
#define stmt_stop                       "STOP        "
#define stmt_then                       "THEN        "
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
