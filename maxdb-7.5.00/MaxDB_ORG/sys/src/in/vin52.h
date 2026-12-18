
/* some common prolog for every module
 */

#ifndef VIN52_H
#define VIN52_H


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

#define mx_shortbuffer                       1024
#define maxpflines                              2
#define nr_pfkeys                              12
#define blank12                         "            "
    /* ls_msgno */
#define msg_menu_label                          0
#define msg_undef                               1
#define msg_sysname                             2
#define msg_commands_msg                        3
#define msg_commands_label                      4
#define msg_commandline                         6
#define msg_exitdialog                          7
    /* */

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef char                       pfcount;

typedef struct                     text12
{
    tin_natural         len;
    tsp00_C12           txt;
} text12;

typedef struct                     text8
{
    tin_natural         len;
    tsp00_C8            txt;
} text8;
typedef OLDPASCALSTRING_TYPE_MSP00 (  shortbuffer, mx_shortbuffer);
typedef CSTRING_TYPE_MSP00      (  shortbufferc, mx_shortbuffer);

typedef struct                     comments_rec
{
    tsp00_Int2          len;
    shortbuffer         buf;
} comments_rec;

typedef struct                     internal_pftab_comp
{
    pfcount             pf_nr;
    pasbool             highlight;
    union
    {
    /* true */
        struct internal_pftab_comp_true
        {
            text12              menu_item_12_F;
        } C_true;
    /* false */
        struct internal_pftab_comp_false
        {
            text8               menu_item_8_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    text12             &menu_item_12           ()  { return this->variant.C_true.menu_item_12_F; };
    text8              &menu_item_8            ()  { return this->variant.C_false.menu_item_8_F; };
    /* const accessor functions */
    const text12       &menu_item_12           () const  { return this->variant.C_true.menu_item_12_F; };
    const text8        &menu_item_8            () const  { return this->variant.C_false.menu_item_8_F; };
#endif    /* defined (__cplusplus) */
} internal_pftab_comp;

typedef struct                     internal_pftab
{
    ARRAY_VAR_MSP00 (         tab, internal_pftab_comp, 12);
    char                tablen;
    char                last_on_first_line;
} internal_pftab;
typedef ARRAY_TYPE_MSP00 (         layout_order, cin_ls_sysline, 3);
typedef ARRAY_TYPE_MSP00 (         save_lines, tin_screenline, 4);

#if defined (PCMODE)



#endif
