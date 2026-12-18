
/* some common prolog for every module
 */

#ifndef VGG01_H
#define VGG01_H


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

#ifndef VSP002_H
#include "vsp002.h"
#endif

#ifndef VSP0011_H
#include "vsp0011.h"
#endif

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef VSP0031_H
#include "vsp0031.h"
#endif

#ifndef VSP0058_H
#include "vsp0058.h"
#endif

#ifndef GGG04_H
#include "ggg04.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GGG11_H
#include "ggg11.h"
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

#define cgg01_param_ascii               "ASCII             "
#define cgg01_param_europe_date         "EUR               "
#define cgg01_param_internal            "INTERNAL          "
#define cgg01_param_iso_date            "ISO               "
#define cgg01_param_jis_date            "JIS               "
#define cgg01_param_unicode             "UNICODE           "
#define cgg01_param_usa_date            "USA               "
    /**/
#define cgg01_with_zero                true
#define cgg01_write_core               true
#define cgg01_refresh_call             true    /* gg01get_conf_param*/
    /**/
#define cgg01_default_obj_req_timeout         100    /* msec */

#if defined (bit64)


#if defined (LINUX)

    /**/
    /* PTS 1124998 E.Z. */
#define cgg01_userstack_reserve             20000

#else

#define cgg01_userstack_reserve              6000

#endif


#else


#if defined (NMP)

#define cgg01_userstack_reserve             10000

#else

#define cgg01_userstack_reserve              5000

#endif


#endif


/******************************************
 *               T Y P E S                *
 ******************************************/

typedef tgg00_PageHeader          *PageHeaderPtr_t;
typedef tsp11_ConfParamName       *tgg01_ConfParamNameAddr;


#endif
