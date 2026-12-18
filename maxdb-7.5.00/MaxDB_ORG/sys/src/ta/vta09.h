
/* some common prolog for every module
 */

#ifndef VTA09_H
#define VTA09_H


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

    /*
      CHARACTER  */
#define c_endsign                      '!'
#define double_quote                   '\"'
#define default_param                   "==                "
#define prompting_sign                 '>'
#define string_delimiter               '\''
    /*
      PFKEY MESSAGE  */
#define m01                             "     F2:exit F3:end F5:nohold F7:up F8:down F9:prev F12:dupl"
#define m02                             "                  F2:exit  F3:end  F5:nohold  F7:up  F8:down"
#define m03                             "                                F3:end  F5:nohold  F11:right"
#define m04                             "                                 F3:end  F5:nohold  F10:left"
#define m05                             "                      F3:end  F5:nohold  F10:left  F11:right"
#define m06                             "                                           F3:end  F5:nohold"
#define m07                             "                                                      F3:end"
    /*
      MESSAGE  */
#define holding_msg                     "HOLDING             "
#define holding_left_right_msg          "HOLDING   <<< / >>> "
#define holding_left_msg                "HOLDING   <<<       "
#define holding_right_msg               "HOLDING   >>>       "
#define illegal_input_msg               "ILLEGAL INPUT       "
#define running_msg                     "RUNNING ...         "
    /*
      LABEL  */
#define str_cancel_label                "CANCEL  "
#define str_dupl_label                  "DUPL    "
#define str_end_label                   "END     "
#define str_is_pfkey                    "PFKEY   "
#define str_left_label                  "LEFT    "
#define str_nohold_label                "NOHOLD  "
#define str_right_label                 "RIGHT   "
#define str_prev_label                  "PREV CMD"
    /*
      BOOL  */
#define c_get_input                    true
#define c_hold_cursor                  true
#define c_immediate_displ              true
#define c_multi_task                   true
#define c_one_window_only              true
#define c_refresh                      true
#define c_return_pfkey                 true
#define c_set_left_right               true
#define c_upper_case                   true
#define c_use_default                  true
#define c_warning                      true
    /*
      INTEGER  */
#define c_default_cols                         80
#define c_default_lines                        24
#define c_default_prot_linesize                72
#define c_out                                   1
#define c_in                                    2
#define get1name_in_pos                        22
#define get1name_msg_pos                        1
#define get2name_in_pos                        62
#define get2name_msg_pos                       41
#define label_cancel                            7
#define label_dupl                              3
#define label_end                               9
#define label_help                              1
#define label_left                              4
#define label_nohold                            1
#define label_prev                              2
#define label_right                             5
#define c_msg_size                     mxsp_c20
#define rc_batch_file_not_found                 1
#define screen_header_offset                    1
#define screen_header_msg_offset               23
#define mx_screen_header_msg                   30
    /*
      COLOR ATTR                   int    hex   mode         color_tab*/
#define c_protected_color                       3    /* 03   0=read           3    */
#define c_bright_protected_color                4    /* 04   0=read           4    */
#define c_unprotected_color                   131    /* 83   1=read/write     3    */
#define c_bright_unprotected_color            132    /* 84   1=read/write     4    */
#define c_invisible_color                     133    /* 85   1=read/write     5    */
#define c_internal_msg_color                    6    /* 06   0=read           6    */
#define c_warning_color                         7    /* 07   0=read           7    */
    /*
      COLOR TABLE */
#define c_colortab_normal                       3
#define c_colortab_bright                       4
#define c_colortab_invisible                    5
#define c_colortab_internal_msg                 6
#define c_colortab_warning                      7

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     int_addr
{
    union
    {
    /* true */
        struct int_addr_true
        {
            integer             out_F;
        } C_true;
    /* false */
        struct int_addr_false
        {
            tsp00_ScreenBufAddr adr_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    integer            &out                    ()  { return this->variant.C_true.out_F; };
    tsp00_ScreenBufAddr &adr                    ()  { return this->variant.C_false.adr_F; };
    /* const accessor functions */
    const integer      &out                    () const  { return this->variant.C_true.out_F; };
    const tsp00_ScreenBufAddr &adr                    () const  { return this->variant.C_false.adr_F; };
#endif    /* defined (__cplusplus) */
} int_addr;


#endif
