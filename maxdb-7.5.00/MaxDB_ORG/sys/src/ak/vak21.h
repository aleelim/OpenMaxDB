
/* some common prolog for every module
 */

#ifndef VAK21_H
#define VAK21_H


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

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK40_H
#include "gak40.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define cak21min_timeout                       30
#define drop                           true
#define connected                      false
#define c_is_rollback                  true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak21_id_map_name
{
    union
    {
    /* 1 */
        struct tak21_id_map_name_1
        {
            tsp00_Name          n_F;
        } C_1;
    /* 2 */
        struct tak21_id_map_name_2
        {
            tsp00_Pw            pw_F;
        } C_2;
    /* 3 */
        struct tak21_id_map_name_3
        {
            tsp00_KnlIdentifier id_F;
        } C_3;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Name         &n                      ()  { return this->variant.C_1.n_F; };
    tsp00_Pw           &pw                     ()  { return this->variant.C_2.pw_F; };
    tsp00_KnlIdentifier &id                     ()  { return this->variant.C_3.id_F; };
    /* const accessor functions */
    const tsp00_Name   &n                      () const  { return this->variant.C_1.n_F; };
    const tsp00_Pw     &pw                     () const  { return this->variant.C_2.pw_F; };
    const tsp00_KnlIdentifier &id                     () const  { return this->variant.C_3.id_F; };
#endif    /* defined (__cplusplus) */
} tak21_id_map_name;


#endif
