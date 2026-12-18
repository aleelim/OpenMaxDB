
/* some common prolog for every module
 */

#ifndef VAK34_H
#define VAK34_H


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

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_1_H
#include "gsp03_1.h"
#endif

#ifndef VSP008_H
#include "vsp008.h"
#endif

#ifndef GGG01_H
#include "ggg01.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_release                      true
#define c_is_error                     true
#define NoWait_c                       true
#define CollisionTest_c                true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak34RecBuf
{
    union
    {
    /* true */
        struct tak34RecBuf_true
        {
            OLDPASCALSTRING_VAR_MSP00 (  reckeyoffset_F, cgg_rec_key_offset);
            tgg00_OidSpace      oid_F;
            pasbool             isDeleted_F;
        } C_true;
    /* false */
        struct tak34RecBuf_false
        {
            tgg00_Rec           rec_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_OldPascalString<cgg_rec_key_offset> &reckeyoffset           ()  { return this->variant.C_true.reckeyoffset_F; };
    tgg00_OidSpace     &oid                    ()  { return this->variant.C_true.oid_F; };
    pasbool            &isDeleted              ()  { return this->variant.C_true.isDeleted_F; };
    tgg00_Rec          &rec                    ()  { return this->variant.C_false.rec_F; };
    /* const accessor functions */
    const tsp00_OldPascalString<cgg_rec_key_offset> &reckeyoffset           () const  { return this->variant.C_true.reckeyoffset_F; };
    const tgg00_OidSpace &oid                    () const  { return this->variant.C_true.oid_F; };
    const pasbool      &isDeleted              () const  { return this->variant.C_true.isDeleted_F; };
    const tgg00_Rec    &rec                    () const  { return this->variant.C_false.rec_F; };
#endif    /* defined (__cplusplus) */
} tak34RecBuf;


#endif
