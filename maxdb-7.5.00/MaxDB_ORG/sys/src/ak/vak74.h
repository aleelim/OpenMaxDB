
/* some common prolog for every module
 */

#ifndef VAK74_H
#define VAK74_H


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

#ifndef GAK68_H
#include "gak68.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_stop                         true    /* ak74build_fetch_mess_buf */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum t_fetch_switch_Enum
{
    _fs_first_loop,
    _fs_single_fetch,
    _fs_use_recs,
    _fs_rowno_set,
    _fs_last_rowno
} t_fetch_switch_Enum;
typedef t_fetch_switch_Enum t_fetch_switch_Param;
typedef ENUM_TYPE_MSP00 (          t_fetch_switch, t_fetch_switch_Enum, _fs_last_rowno, unsigned char);

typedef struct                     mfetch_rec
{
    tsp00_Int4          fr_act_cnt;
    tak_sysbufferaddress fr_resnamerec;
    tsp00_Int2          fr_act_leng;
    tak_sresstate       fr_resstate;
    tgg00_MessType2     fr_stepkind;
    tgg00_MessType2     fr_poskind;
    SMALLSET_VAR_MSP00 (      fr_switches, t_fetch_switch_Enum, _fs_last_rowno);
} mfetch_rec;

struct tak74_TemplateDummy {
    t_fetch_switch       dummy_t_fetch_switch;
};


#endif
