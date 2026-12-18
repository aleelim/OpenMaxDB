
/* some common prolog for every module
 */

#ifndef VTA340_H
#define VTA340_H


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

#ifndef GGG04_H
#include "ggg04.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_showresult                   true
#define getdel                         ':'    /*delimiter after fieldname*/
#define hyphen                         '-'    /* underline  FOR header */
#define table_cross                    '+'    /*column/space delimiter*/
#define coldel                         '|'    /* column delimiter      */
#define mx_delimiter_ln                        80
#define seplength                               3    /*space between resultcolumns*/
#define result_set_exhausted                  100
#define resultcount_msg                 "resultcount :                           "

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     outinforec
{
    integer             pos;
    integer             length;
} outinforec;
typedef ARRAY_TYPE_MSP00 (         outinfotyp, outinforec, MAX_COL_PER_TAB_GG00);


#endif
