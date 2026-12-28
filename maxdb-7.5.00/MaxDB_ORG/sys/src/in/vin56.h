
/* some common prolog for every module
 */

#ifndef VIN56_H
#define VIN56_H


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

#define msg_sysname                             2

#if defined (WINDOWS)

#define mx_sysline                            128    /* LINE_MXSP00 - 4 */
#define maxboxlist                             10
#define cin_dlg_infobox                     18500

#else

#define mx_sysline                     LINE_MXSP00

#endif


/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     text20
{
    tin_natural         len;
    tsp00_C20           txt;
} text20;

typedef struct                     stext
{
    tin_natural         len;
    tin_screenline      txt;
} stext;

typedef enum side_of_screen_Enum
{
    left_side,
    right_side
} side_of_screen_Enum;
typedef side_of_screen_Enum side_of_screen_Param;
typedef ENUM_TYPE_MSP00 (          side_of_screen, side_of_screen_Enum, right_side, unsigned char);

typedef enum tin56_scroll_direction_Enum
{
    left_only,
    right_only,
    left_and_right,
    no_shift
} tin56_scroll_direction_Enum;
typedef tin56_scroll_direction_Enum tin56_scroll_direction_Param;
typedef ENUM_TYPE_MSP00 (          tin56_scroll_direction, tin56_scroll_direction_Enum, no_shift, unsigned char);

#if defined (WINDOWS)


typedef enum tin56_infobox_state_Enum
{
    boxstate_off,
    boxstate_open,
    boxstate_written
} tin56_infobox_state_Enum;
typedef tin56_infobox_state_Enum tin56_infobox_state_Param;
typedef ENUM_TYPE_MSP00 (          tin56_infobox_state, tin56_infobox_state_Enum, boxstate_written, unsigned char);

typedef struct                     tin56_boxentry
{
    tsp00_Int2          boxid;
    tin_ls_part         screenpart;
} tin56_boxentry;
typedef ARRAY_TYPE_MSP00 (         tin56_boxlist, tin56_boxentry, maxboxlist);

typedef struct                     tin56_stack
{
    pasbool             input_from_box;
    tin56_boxlist       boxlist;
    tsp00_Int2          actual;
} tin56_stack;

typedef struct                     tin56_stackp
{
    union
    {
    /* true */
        struct tin56_stackp_true
        {
            tin56_stack        *p_F;
        } C_true;
    /* false */
        struct tin56_stackp_false
        {
            tsp00_Int4          i_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tin56_stack *      &p                      ()  { return this->variant.C_true.p_F; };
    tsp00_Int4         &i                      ()  { return this->variant.C_false.i_F; };
    /* const accessor functions */
    tin56_stack * const  &p                      () const  { return this->variant.C_true.p_F; };
    const tsp00_Int4   &i                      () const  { return this->variant.C_false.i_F; };
#endif    /* defined (__cplusplus) */
} tin56_stackp;

#endif


#if defined (WINDOWS)


struct tin56_TemplateDummy {
    side_of_screen       dummy_side_of_screen;
    tin56_scroll_direction dummy_tin56_scroll_direction;
    tin56_infobox_state  dummy_tin56_infobox_state;
};


#endif
#endif /* OpenMaxDB P8: SAP guard 缺失 */
