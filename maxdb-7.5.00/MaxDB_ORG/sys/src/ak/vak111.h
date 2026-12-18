
/* some common prolog for every module
 */

#ifndef VAK111_H
#define VAK111_H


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

#ifndef GGG07_H
#include "ggg07.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define cak111primary_table                     1
#define cak111secondary_table                   2

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     drop_table_record
{
    pasbool             dt_succ_filevers;
    pasbool             dt_temp_table;
    pasbool             dt_cascade;
    pasbool             dt_no_references;
    tak_sysbufferaddress dt_usabuf;
    tgg00_SysInfoKey    dt_usakey;
} drop_table_record;


#endif
