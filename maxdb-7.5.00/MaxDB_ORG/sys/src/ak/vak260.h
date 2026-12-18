
/* some common prolog for every module
 */

#ifndef VAK260_H
#define VAK260_H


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

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_1_H
#include "gsp03_1.h"
#endif

#ifndef GGG01_H
#include "ggg01.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_in_union                     true
#define c_factory_found                         1
#define c_is_trigger                   true
#define c_scan_roles                   true
#define c_max_out_params                       64
#define c_monitoring                   true
#define c_release                      true
#define c_normal_release               true
#define c_lookForCurrentSchema         true
#define c_user_defined_hresult         (- 1)
#define c_terminated_hresult           (- 2)
#define c_is_rollback                  true
#define c_is_curr_user_id              true
#define sw_none                                 0
#define sw_i2                                   1
#define sw_i4                                   2
#define sw_i8                                   3
#define sw_r4                                   4
#define sw_r8                                   5

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tmblock_ptr
{
    union
    {
    /* true */
        struct tmblock_ptr_true
        {
            tgg00_MessBlockPtr  mbl_F;
        } C_true;
    /* false */
        struct tmblock_ptr_false
        {
            tsp00_MoveObjPtr    mobj_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tgg00_MessBlockPtr &mbl                    ()  { return this->variant.C_true.mbl_F; };
    tsp00_MoveObjPtr   &mobj                   ()  { return this->variant.C_false.mobj_F; };
    /* const accessor functions */
    const tgg00_MessBlockPtr &mbl                    () const  { return this->variant.C_true.mbl_F; };
    const tsp00_MoveObjPtr &mobj                   () const  { return this->variant.C_false.mobj_F; };
#endif    /* defined (__cplusplus) */
} tmblock_ptr;
typedef tsp00_MoveObjPtr          *t_MoveObjPtrPtr;

typedef struct                     tcreate_inst_params
{
    tsp00_C16           coclsid;
    tsp00_C16           iid;
    tgg00_Surrogate     surrogate;
    tgg00_Surrogate     packageId;
    tsp00_Int4          dispid;
    tak_debug_mode      debug;
    pasbool             wait_for_checkp;
    pasbool             with_commit;
    tsp00_Int2          filler1;
    tsp00_Int4          inout_offset;
    tsp00_Int4          out_length;
    tsp00_KnlIdentifier dbproc_name;
    tsp00_C132          debug_location;
} tcreate_inst_params;

typedef struct                     tcreate_param
{
    tsp00_C16           coclsid;
    tsp00_C16           iid;
    tak_debug_mode      debug;
    tsp00_C132          debug_location;
} tcreate_param;

typedef struct                     tout_param
{
    tak_dbproc_stack_param op_val;
    tsp00_Int4          op_offset;
    tsp00_Int2          op_vt;
    tsp00_C1            op_datatype;
    tsp00_Int2          op_io_len;
    tsp00_Int2          op_cpp_len;
    tsp00_Int2          op_translateIdx;
    integer             op_swapIdx;
} tout_param;
typedef ARRAY_TYPE_MSP00 (         tout_param_stack, tout_param, c_max_out_params);


#endif
