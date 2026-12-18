
/* some common prolog for every module
 */

#ifndef VXT08_H
#define VXT08_H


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

#ifndef GGG04_H
#include "ggg04.h"
#endif

#ifndef GKB00_H
#include "gkb00.h"
#endif

#ifndef GKB05_H
#include "gkb05.h"
#endif

#ifndef GBD00_H
#include "gbd00.h"
#endif

#ifndef GBD02_H
#include "gbd02.h"
#endif

#ifndef GAK00_H
#include "gak00.h"
#endif

#ifndef VAK001_H
#include "vak001.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define d_b12svpct                            140
#define d_b12tdesc                            142
#define d_b20regio                            203
#define d_b20bufco                            205
#define d_b20vars                             207
#define d_b20hdlis                            209
#define d_b20hdlfo                            211
#define d_b20cbloc                            213
#define d_b20cblfo                            215
#define d_b20quele                            217
#define d_b20qufol                            219
#define d_b20all                              237
#define d_b22undef                            240
#define d_b22vars                             241
#define d_b22hash_desc                        242
#define d_b22hash_elem                        243
#define d_b90obj_file_dir                     250
#define d_b90obj_file_info                    251
#define d_b91vars                             252
#define d_b91gc_state                         253
#define d_b93cont_obj_file_dir                254
#define d_b930HistDir                         256
#define d_g01vars                            1001
#define d_g01glob                            1002
#define d_g01pid                             1006
#define d_g01tabid                           1007
#define d_g01vtrce                           1008
#define d_g02tabs                            1051
#define d_g02cset                            1052
#define d_k38undef                           1149
#define d_k38glob                            1150
#define d_k38task                            1151
#define d_k38tape                            1152
#define d_k38devsp                           1153
#define d_k38queue                           1154
#define d_autoundef                          1159
#define d_autoglob                           1160
#define d_autotask                           1161
#define d_autotape                           1162
#define d_autodevsp                          1163
#define d_autoqueue                          1164
#define d_k51undef                           1200
#define d_k51glob                            1201
#define d_k51lock                            1202
#define d_k51trans                           1203
#define d_k51entry                           1204
#define d_k51tabtr                           1205
#define d_k51rowtr                           1206
#define d_k51tab                             1207
#define d_k51row                             1208
#define d_k51rowid                           1209
#define d_k51req                             1210
#define d_k51hash                            1211
#define d_k51hstab                           1212
#define d_k51hsrow                           1213
#define d_k51cnsis                           1214
#define d_k51opent                           1215
#define d_k51hopnt                           1216
#define d_k51ocoll                           1217
#define d_k51reqtr                           1218
#define d_k57undef                           1500
#define d_k57vars                            1501
#define d_k90undef                           1600
#define d_k90glob                            1601
#define d_k90cache                           1602
#define d_k90mdesc                           1603
#define d_k90mbody                           1605
#define d_k90parent                          1606
#define d_k90serv                            1608
#define d_a10cache                           1801
#define d_a10error                           1802
#define d_allocator                          1900
    /* */
#define d_ConvManager                        2001
#define d_ConvMapSection                     2003
#define d_ConvMapEntry                       2004
#define d_ConvIndex                          2005
#define d_FBMManager                         2010
#define d_FBMDataDevice                      2011
#define d_PagerController                    2020
    /* */
#define mx_pos_displ                            5
#define of_col_type                             6
#define of_first_col                           11
#define of_second_col                          43
#define dump_page_header                "DUMP PAGE   "
#define a10cache_label                  "A10CACHE          "
#define a10error_label                  "A10ERROR          "
#define allocator_label                 "ALLOCATOR         "
    /* */
#define c_bool_indicator               'b'
#define c_int_indicator                'i'
#define c_mtype_indicator              'm'
#define c_mtype2_indicator             'n'
#define c_set_indicator                's'
    /* */
#define c_immediate_displ              true
#define c_pad_with_zero                true
#define c_trim                         true
#define c_warning                      true
#define c_with_zero                    true
    /* */
#define COMMIT_ENTRY_SIZE_WITH_TIMESTAMP         32
#define c_trunc_key_length                     20

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef struct tut_terminal tut_terminal;
typedef tut_terminal              *t_term_addr;
typedef struct tut_vf_fileref tut_vf_fileref;
typedef tut_vf_fileref            *t_prot_addr;

typedef enum t_any_set_Enum
{
    set_bd_fdesc,
    set_bd_fstate,
    set_bd_use,
    set_filetype,
    set_handling,
    set_lock_state,
    set_pagemode,
    set_trans_state
} t_any_set_Enum;
typedef t_any_set_Enum t_any_set_Param;
typedef ENUM_TYPE_MSP00 (          t_any_set, t_any_set_Enum, set_trans_state, unsigned char);

typedef struct                     display_state_type
{
    t_term_addr         term;
    t_prot_addr         prot;
    tsp00_MoveObjPtr    buf;
    tut_pfkey           pfkey;
    char                vt_attr;
    tut_diag_scan       scan;
    tsp00_Int4          bufsize;
    tsp00_Int4          bufoffset;
    tsp00_Int4          bufpos;
    integer             cur_column;
    integer             line_len;
    integer             line_size;
    tut_file_pos        file_pos;
    tsp00_Line          disp_line;
} display_state_type;

struct txt08_TemplateDummy {
    t_any_set            dummy_t_any_set;
};


#endif
