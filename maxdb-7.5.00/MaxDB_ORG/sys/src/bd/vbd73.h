
/* some common prolog for every module
 */

#ifndef VBD73_H
#define VBD73_H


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

#ifndef VSP0031_H
#include "vsp0031.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/


/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tbd73_monitor_op_Enum
{
    m_virt_schema_read,
    m_virt_schema_write,
    m_phys_schema_read,
    m_phys_schema_write,
    m_virt_perm_read,
    m_virt_perm_write,
    m_phys_perm_read,
    m_phys_perm_write,
    m_virt_temp_read,
    m_virt_temp_write,
    m_phys_temp_read,
    m_phys_temp_write,
    m_virt_bstr_read,
    m_virt_bstr_write,
    m_phys_bstr_read,
    m_phys_bstr_write,
    m_virt_level0_read,
    m_virt_level0_write,
    m_phys_level0_read,
    m_phys_level0_write,
    m_virt_level1_read,
    m_virt_level1_write,
    m_phys_level1_read,
    m_phys_level1_write,
    m_virt_level2_read,
    m_virt_level2_write,
    m_phys_level2_read,
    m_phys_level2_write,
    m_virt_level3_read,
    m_virt_level3_write,
    m_phys_level3_read,
    m_phys_level3_write,
    m_virt_level4_read,
    m_virt_level4_write,
    m_phys_level4_read,
    m_phys_level4_write,
    m_virt_level5_read,
    m_virt_level5_write,
    m_phys_level5_read,
    m_phys_level5_write
} tbd73_monitor_op_Enum;
typedef tbd73_monitor_op_Enum tbd73_monitor_op_Param;
typedef ENUM_TYPE_MSP00 (          tbd73_monitor_op, tbd73_monitor_op_Enum, m_phys_level5_write, unsigned char);

struct tbd73_TemplateDummy {
    tbd73_monitor_op     dummy_tbd73_monitor_op;
};


#endif
