
/* some common prolog for every module
 */

#ifndef VBD21_H
#define VBD21_H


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

#ifndef GSP03_3_H
#include "gsp03_3.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define b_c3                            "   "

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     b21ptr
{
    union
    {
    /* 1 */
        struct b21ptr_1
        {
            tbd_nodeptr         nodeaddr_F;
        } C_1;
    /* 2 */
        struct b21ptr_2
        {
            tgg00_TempDataCachePtr cache_ctrl_addr_F;
        } C_2;
    /* 3 */
        struct b21ptr_3
        {
            tsp00_ObjAddr       obj_addr_F;
        } C_3;
    /* 4 */
        struct b21ptr_4
        {
            tsp00_BufAddr       buf_addr_F;
        } C_4;
    /* 5 */
        struct b21ptr_5
        {
            tgg00_UserMonitorInfoPtr monitor_addr_F;
        } C_5;
    /* 6 */
        struct b21ptr_6
        {
            tgg00_AuxBuffersPtr AuxBufferAddr_F;
        } C_6;
    /* 7 */
        struct b21ptr_7
        {
            tsp00_MoveObjPtr    moveobjptr_F;
        } C_7;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tbd_nodeptr        &nodeaddr               ()  { return this->variant.C_1.nodeaddr_F; };
    tgg00_TempDataCachePtr &cache_ctrl_addr        ()  { return this->variant.C_2.cache_ctrl_addr_F; };
    tsp00_ObjAddr      &obj_addr               ()  { return this->variant.C_3.obj_addr_F; };
    tsp00_BufAddr      &buf_addr               ()  { return this->variant.C_4.buf_addr_F; };
    tgg00_UserMonitorInfoPtr &monitor_addr           ()  { return this->variant.C_5.monitor_addr_F; };
    tgg00_AuxBuffersPtr &AuxBufferAddr          ()  { return this->variant.C_6.AuxBufferAddr_F; };
    tsp00_MoveObjPtr   &moveobjptr             ()  { return this->variant.C_7.moveobjptr_F; };
    /* const accessor functions */
    const tbd_nodeptr  &nodeaddr               () const  { return this->variant.C_1.nodeaddr_F; };
    const tgg00_TempDataCachePtr &cache_ctrl_addr        () const  { return this->variant.C_2.cache_ctrl_addr_F; };
    const tsp00_ObjAddr &obj_addr               () const  { return this->variant.C_3.obj_addr_F; };
    const tsp00_BufAddr &buf_addr               () const  { return this->variant.C_4.buf_addr_F; };
    const tgg00_UserMonitorInfoPtr &monitor_addr           () const  { return this->variant.C_5.monitor_addr_F; };
    const tgg00_AuxBuffersPtr &AuxBufferAddr          () const  { return this->variant.C_6.AuxBufferAddr_F; };
    const tsp00_MoveObjPtr &moveobjptr             () const  { return this->variant.C_7.moveobjptr_F; };
#endif    /* defined (__cplusplus) */
} b21ptr;


#endif
