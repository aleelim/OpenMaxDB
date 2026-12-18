
/* some common prolog for every module
 */

#ifndef VIN19_H
#define VIN19_H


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

#define cin19_db_ok                             0
#define cin19_db_sys_error                      1
#define cin19_timeout                           2
#define maxlongbuf                     BUF8K_MXSP00
#define cin19_header                        14901
#define cin19_keys                          14902
#define cin19_more_text                     14903
#define cin19_bottom_text                   14904
#define cin19_top_text                      14905
#define cin19_file_text                     14906
#define cin19_file_ok                       14907
#define cin19_file_error                    14908

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     t_fkeyline
{
    union
    {
    /* true */
        struct t_fkeyline_true
        {
            tsp00_C80           line_F;
        } C_true;
    /* false */
        struct t_fkeyline_false
        {
            tin_ls_sk_label     endend_F;
            tin_ls_sk_label     help_F;
            tin_ls_sk_label     up_F;
            tin_ls_sk_label     down_F;
            tin_ls_sk_label     mode_F;
            tin_ls_sk_label     quit_F;
            tin_ls_sk_label     outfile_F;
            tin_ls_sk_label     top_F;
            tin_ls_sk_label     bottom_F;
            tin_ls_sk_label     infile_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_C80          &line                   ()  { return this->variant.C_true.line_F; };
    tin_ls_sk_label    &endend                 ()  { return this->variant.C_false.endend_F; };
    tin_ls_sk_label    &help                   ()  { return this->variant.C_false.help_F; };
    tin_ls_sk_label    &up                     ()  { return this->variant.C_false.up_F; };
    tin_ls_sk_label    &down                   ()  { return this->variant.C_false.down_F; };
    tin_ls_sk_label    &mode                   ()  { return this->variant.C_false.mode_F; };
    tin_ls_sk_label    &quit                   ()  { return this->variant.C_false.quit_F; };
    tin_ls_sk_label    &outfile                ()  { return this->variant.C_false.outfile_F; };
    tin_ls_sk_label    &top                    ()  { return this->variant.C_false.top_F; };
    tin_ls_sk_label    &bottom                 ()  { return this->variant.C_false.bottom_F; };
    tin_ls_sk_label    &infile                 ()  { return this->variant.C_false.infile_F; };
    /* const accessor functions */
    const tsp00_C80    &line                   () const  { return this->variant.C_true.line_F; };
    const tin_ls_sk_label &endend                 () const  { return this->variant.C_false.endend_F; };
    const tin_ls_sk_label &help                   () const  { return this->variant.C_false.help_F; };
    const tin_ls_sk_label &up                     () const  { return this->variant.C_false.up_F; };
    const tin_ls_sk_label &down                   () const  { return this->variant.C_false.down_F; };
    const tin_ls_sk_label &mode                   () const  { return this->variant.C_false.mode_F; };
    const tin_ls_sk_label &quit                   () const  { return this->variant.C_false.quit_F; };
    const tin_ls_sk_label &outfile                () const  { return this->variant.C_false.outfile_F; };
    const tin_ls_sk_label &top                    () const  { return this->variant.C_false.top_F; };
    const tin_ls_sk_label &bottom                 () const  { return this->variant.C_false.bottom_F; };
    const tin_ls_sk_label &infile                 () const  { return this->variant.C_false.infile_F; };
#endif    /* defined (__cplusplus) */
} t_fkeyline;

typedef enum t_disp_mode_Enum
{
    unicode_dump_mode,
    codeset_dump_mode,
    text_mode
} t_disp_mode_Enum;
typedef t_disp_mode_Enum t_disp_mode_Param;
typedef ENUM_TYPE_MSP00 (          t_disp_mode, t_disp_mode_Enum, text_mode, unsigned char);

typedef struct                     lc_global
{
    tsp00_C8            component;
    tsp00_C8            release_id;
    tin_natural         cols_on_screen;
    tin_natural         lines_on_screen;
    tsp00_C12           mode;
    tsp00_Int4          lcpos;
    tsp00_Int4          realpos;
    tsp00_Int4          lcmaxlen;
    tsp00_Buf8K         lcbuf;
    t_disp_mode         disp_mode;
    pasbool             exit_key;
    tin_natural         offset;
    SET_VAR_MSP00 (           digiset, Char_Enum, 255, 33);
    SET_VAR_MSP00 (           uletters, Char_Enum, 255, 33);
    SET_VAR_MSP00 (           lletters, Char_Enum, 255, 33);
    SET_VAR_MSP00 (           specsigns, Char_Enum, 255, 33);
    tin_long_desc_type  desc;
    pasbool             lcgok;
    pasbool             lcisunicode;
    tsp00_C2            lcgfiller;
} lc_global;

struct tin19_TemplateDummy {
    t_disp_mode          dummy_t_disp_mode;
};


#endif
