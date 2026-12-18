
/* some common prolog for every module
 */

#ifndef VPC11_H
#define VPC11_H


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


#if defined (R72)

#define releaseno                       "7.2               "
#define rellen                                  4
#define relno                           "@(#) Precompiler Version: 7.2                    \x00"

#endif

#define maxlnum                                 6
#define p11_c_kernel                    "KERNEL            "    /* 'KERNEL' used in vpc11*/
#define p11_c_sqlstate                  " SQLSTATE         "    /* 'SQLSTATE used for ansi mode */
#define p11_vms_rvxlog                  "ESDULG:                                                         "
#define p11_vms_sqlerror                "ESDULG_PC_LIST                                                  "
#define p11_vms_pc_output               "ESDULG_PC_OUTPUT                                                "
#define p11_vms_rvxlen                          7
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
