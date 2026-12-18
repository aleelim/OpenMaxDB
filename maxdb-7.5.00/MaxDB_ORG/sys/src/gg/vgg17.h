
/* some common prolog for every module
 */

#ifndef VGG17_H
#define VGG17_H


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

#ifndef VSP001_H
#include "vsp001.h"
#endif

#ifndef VSP002_H
#include "vsp002.h"
#endif

#ifndef GGG01_H
#include "ggg01.h"
#endif

#ifndef GGG04_H
#include "ggg04.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GBD00_H
#include "gbd00.h"
#endif

#ifndef GBD02_H
#include "gbd02.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define ascii_a                                97
#define ascii_z                               122
#define ascii_a_upper                          65
#define ascii_z_upper                          90
#define ebcdic_a                              129
#define ebcdic_z                              169
#define ebcdic_a_upper                        193
#define ebcdic_z_upper                        233
#define ebcdic_j_offset                        16
#define ebcdic_s_offset                        33
#define j_offset                                9
#define s_offset                               18
#define ascii_colon                            58
#define ascii_comma                            44
#define ascii_dollar                           36
#define ascii_equal                            61
#define ascii_greater                          62
#define ascii_less                             60
#define ascii_plus                             43
#define ascii_point                            46
#define ascii_semicolon                        59
#define ebcdic_colon                          122
#define ebcdic_comma                          107
#define ebcdic_dollar                          91
#define ebcdic_equal                          126
#define ebcdic_greater                        110
#define ebcdic_less                            76
#define ebcdic_plus                            78
#define ebcdic_point                           75
#define ebcdic_semicolon                       94
    /* */
#define mx_packet_indent                        9
#define mx_protline                            72
    /* */
#define c_with_delimiter               true
#define c_with_zero                    true
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
