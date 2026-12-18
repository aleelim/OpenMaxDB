
/* some common prolog for every module
 */

#ifndef VIN59_H
#define VIN59_H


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

#define cin59_component_name            "VTTEST  "
#define mxin59_compname                         6
#define cin59_releaseno                 "6.1.1   "
#define vttest_linelength                      80
#define label_length                            6
#define nr_attribs                              2
#define ls_special                             13
#define testdb                          "Testdb            "
#define print_label                     "Print   "
#define left_label                      "Left    "
#define right_label                     "Right   "
#define nomark_label                    "nO_mark "
#define blockmark_label                 "Block_mk"
#define linemark_label                  "lIne_mk "
#define contmark_label                  "Cont_mk "
#define keys_label                      "keYs    "
#define mixed_label                     "Mixed   "
#define up_label                        "Up      "
#define down_label                      "Down    "
#define help_label                      "Help    "
#define main_label                      "maiN    "
#define error_label                     "eRror   "
#define nextrow_label                   "neXt row"
#define empty_label                     "        "
#define max_edit_lines                         40
#define ls_black                                6
#define hscroll_page                          999
#define command_inputcol                        6    /* cin_first_scol + 4 + 1 */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum vttest_status_Enum
{
    primary_menu,
    graphic_screen,
    running_screen,
    mixed_screen,
    edit_screen,
    key_test,
    help_menu,
    exit_vttest
} vttest_status_Enum;
typedef vttest_status_Enum vttest_status_Param;
typedef ENUM_TYPE_MSP00 (          vttest_status, vttest_status_Enum, exit_vttest, unsigned char);

typedef struct                     vtt_string
{
    tsp00_Line          text;
    tin_natural         length;
} vtt_string;
typedef ARRAY_TYPE_MSP00 (         labeltab, vtt_string, 15 - 0 + 1);

typedef struct                     edit_block
{
    integer             top;
    tsp00_Int2          left;
    tsp00_Int2          mark1_line;
    tsp00_Int2          mark1_col;
    tsp00_Int2          mark2_line;
    tsp00_Int2          mark2_col;
    pasbool             changed;
    ARRAY_VAR_MSP00 (         text, tsp00_Line, max_edit_lines);
} edit_block;

typedef struct                     vtt_global
{
    tin_ls_position     cursor;
    tin_natural         col;
    tin_natural         row;
    pasbool             sys;
    labeltab            labels;
    pasbool             firstcall;
    edit_block          lines;
    tsp00_VtMark        mark;
    pasbool             split;
    integer             actscreen;
} vtt_global;

struct tin59_TemplateDummy {
    vttest_status        dummy_vttest_status;
};


#endif
