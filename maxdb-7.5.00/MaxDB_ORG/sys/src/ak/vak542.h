
/* some common prolog for every module
 */

#ifndef VAK542_H
#define VAK542_H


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

#define intern_keylen                           4
#define c_add_new_rec                  true    /* a10copy_catalog_rec */
#define c_del_old_rec                  true    /* a10copy_catalog_rec */
#define c_user_pos                     (cgg_rec_key_offset + intern_keylen + 1)
#define c_sum_pos                      (c_user_pos + SURROGATE_MXGG00)
#define c_sqlmode_pos                  (c_sum_pos + 1)
#define c_prepare_pos                  (c_sqlmode_pos + 1)
#define c_datetime_pos                 (c_prepare_pos + 1)
#define c_trunc_pos                    (c_datetime_pos + 1)
#define c_cmd_or_segm_pos              (c_trunc_pos + 1)
#define c_length_pos                   (c_cmd_or_segm_pos + 1)
#define c_cmd                                   0
#define c_segm                                  1
#define c_trans_from_uni               false    /* a07_hex_uni_err */
#define c_unicode_wid                           2    /* a07_hex_uni_err */
#define mxak542maxpartcnt                       8

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak542packet_context
{
    tsp1_packet_ptr     ct_in_packet;
    tsp1_segment_ptr    ct_cmd_segm;
    tsp1_part_ptr       ct_data_part;
    tsp1_part_ptr       ct_cmd_part;
    tsp00_MoveObjPtr    ct_data_ptr;
    tsp00_Int4          ct_cmd_length;
    tsp00_Int4          ct_data_len;
    tsp1_segment_header ct_segment_header;
    tsp1_packet_header  ct_packet_header;
    tsp1_packet         ct_packet;
} tak542packet_context;
typedef tak542packet_context      *tak542packet_ct_ptr;

typedef struct                     tak542one_part
{
    tsp00_MoveObjPtr    p_ptr;
    tsp00_Int4          p_len;
} tak542one_part;
typedef ARRAY_TYPE_MSP00 (         tak542all_parts, tak542one_part, mxak542maxpartcnt);


#endif
