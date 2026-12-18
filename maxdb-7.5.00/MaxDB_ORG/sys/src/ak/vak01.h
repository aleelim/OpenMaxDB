
/* some common prolog for every module
 */

#ifndef VAK01_H
#define VAK01_H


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

#ifndef VSP008_H
#include "vsp008.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_release_internal_packet      true
#define c_mx_extra_len                         24
#define c_nls_numeric_characters        "NLS_NUMERIC_CHARACTERS  "

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     control_entry
{
    integer             first_pos;
    integer             last_pos;
} control_entry;
typedef SMALLSET_TYPE_MSP00 (      tak01_set_sqlmode, tsp00_SqlMode_Enum, sqlm_internal);

typedef struct                     tak01myline
{
    union
    {
    /* true */
        struct tak01myline_true
        {
            tsp00_Line          line_F;
        } C_true;
    /* false */
        struct tak01myline_false
        {
            tsp00_C5            filler5_F;
            tak_keyword         key1_F;
            tsp00_C1            fillerk1_F;
            tak_keyword         key2_F;
            tsp00_C1            fillerk2_F;
            tak_keyword         key3_F;
            tsp00_C1            fillerk3_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Line         &line                   ()  { return this->variant.C_true.line_F; };
    tsp00_C5           &filler5                ()  { return this->variant.C_false.filler5_F; };
    tak_keyword        &key1                   ()  { return this->variant.C_false.key1_F; };
    tsp00_C1           &fillerk1               ()  { return this->variant.C_false.fillerk1_F; };
    tak_keyword        &key2                   ()  { return this->variant.C_false.key2_F; };
    tsp00_C1           &fillerk2               ()  { return this->variant.C_false.fillerk2_F; };
    tak_keyword        &key3                   ()  { return this->variant.C_false.key3_F; };
    tsp00_C1           &fillerk3               ()  { return this->variant.C_false.fillerk3_F; };
    /* const accessor functions */
    const tsp00_Line   &line                   () const  { return this->variant.C_true.line_F; };
    const tsp00_C5     &filler5                () const  { return this->variant.C_false.filler5_F; };
    const tak_keyword  &key1                   () const  { return this->variant.C_false.key1_F; };
    const tsp00_C1     &fillerk1               () const  { return this->variant.C_false.fillerk1_F; };
    const tak_keyword  &key2                   () const  { return this->variant.C_false.key2_F; };
    const tsp00_C1     &fillerk2               () const  { return this->variant.C_false.fillerk2_F; };
    const tak_keyword  &key3                   () const  { return this->variant.C_false.key3_F; };
    const tsp00_C1     &fillerk3               () const  { return this->variant.C_false.fillerk3_F; };
#endif    /* defined (__cplusplus) */
} tak01myline;

struct tak01_TemplateDummy {
    tak01_set_sqlmode    dummy_tak01_set_sqlmode;
};


#endif
