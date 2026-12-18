
/* some common prolog for every module
 */

#ifndef VAK09_H
#define VAK09_H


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

#ifndef VSP007_H
#include "vsp007.h"
#endif

#ifndef GBD00_H
#include "gbd00.h"
#endif

#ifndef GGG03_H
#include "ggg03.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_result_wanted                true    /* a05qualification_test */
#define c_check_new_rec                true    /* a05qualification_test */
#define c_no_error_pos                          0    /* a05qualification_test */
#define c_is_rollback                  true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     t_bd_info
{
    union
    {
    /* true */
        struct t_bd_info_true
        {
            tgg00_FileId        tree_F;
            tsp00_PageNo        pno_F;
            tsp00_PageNo        pno_x_F;
        } C_true;
    /* false */
        struct t_bd_info_false
        {
            tgg00_FileId        tree1_F;
            tgg03_unloadInfoPtr uinf_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tgg00_FileId       &tree                   ()  { return this->variant.C_true.tree_F; };
    tsp00_PageNo       &pno                    ()  { return this->variant.C_true.pno_F; };
    tsp00_PageNo       &pno_x                  ()  { return this->variant.C_true.pno_x_F; };
    tgg00_FileId       &tree1                  ()  { return this->variant.C_false.tree1_F; };
    tgg03_unloadInfoPtr &uinf                   ()  { return this->variant.C_false.uinf_F; };
    /* const accessor functions */
    const tgg00_FileId &tree                   () const  { return this->variant.C_true.tree_F; };
    const tsp00_PageNo &pno                    () const  { return this->variant.C_true.pno_F; };
    const tsp00_PageNo &pno_x                  () const  { return this->variant.C_true.pno_x_F; };
    const tgg00_FileId &tree1                  () const  { return this->variant.C_false.tree1_F; };
    const tgg03_unloadInfoPtr &uinf                   () const  { return this->variant.C_false.uinf_F; };
#endif    /* defined (__cplusplus) */
} t_bd_info;


#endif
