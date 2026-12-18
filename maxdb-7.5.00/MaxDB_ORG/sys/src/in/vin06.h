
/* some common prolog for every module
 */

#ifndef VIN06_H
#define VIN06_H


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

    /* Konstanten fuer die Printer Parameter */
#define pset_result_table               "I06PRINTR                                                       "
#define pset_read_table                 "SYSDBA.PRINT_R                          "
#define pset_write_table                "SYSDBA.PRINT_W                          "
#define cin06_pset_header                   17350
#define cin06_pset_printer                  17353
#define cin06_pset_pagewidth                17354
#define cin06_pset_pagelength               17355
#define cin06_pset_topmargin                17356
#define cin06_pset_bottommargin             17357
#define cin06_pset_leftmargin               17358
#define cin06_pset_rightmargin              17359
#define cin06_pset_newpage                  17360
#define cin06_yes                       "YES                                     "
#define cin06_no                        "NO                                      "
#define cin06_m_duplicate                   17805
#define cin06_m_maxreached                  17806
#define cin06_m_del_last                    17807
#define cin06_m_more                        17809
#define cin06_m_new_pset                    17810
    /* Konstanten fuer die Attribute */
#define attr_result_table               "I06PRES_R                                                       "
#define attr_read_table                 "SYSDBA.PRESENT_R                        "
#define attr_write_table                "SYSDBA.PRESENT_W                        "
#define cin06_attrib_offset                 17930
#define cin06_color_offset                  17949
#define cin06_m_popup_header                17960
#define cin06_attrname_base                 17500
#define cin06_m_new_attr                    17811
#define cin06_m_mark                        17221
#define cin06_m_wrong_char                  17222
#define cin06_default                   "DEFAULT           "
#define firstcol                                1
#define secondcol                              34
#define thirdcol                               45

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tin06_check_record
{
    ARRAY_VAR_MSP00 (         checked, pasbool, 16);
    integer             max_attr;
} tin06_check_record;


#endif
