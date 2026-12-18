
/* some common prolog for every module
 */

#ifndef VIN04_H
#define VIN04_H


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

#define sysmessage_table                "LOCALSYSDBA.MESSAGES                    "
#define mselect_resname                 "I04MESS_R                                                       "
#define sysmsg_len                             80
#define sysmsg_uc_len                         160
#define undef_msgno                    csp_minint2
#define nil_ptr                        csp_maxint2

#if defined (TEST)

#define max_messages                           20
#define msgpool_size                         1024

#else

#define max_messages                   mxin_msgkeys
#define msgpool_size                   mxin_msgpoolbuf

#endif

#define range_symbol                   csp_minint2
#define empty_char                            255

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef tsp00_Int2                 msgkey_pointer;


#endif
