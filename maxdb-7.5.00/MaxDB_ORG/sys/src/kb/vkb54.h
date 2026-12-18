
/* some common prolog for every module
 */

#ifndef VKB54_H
#define VKB54_H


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

#define mx_logkey                               4
#define mx_temp_logheader                      40
#define c_aux_file_exists              true
#define c_inclusive                    true
#define c_perm                         true

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     t_logrec
{
    union
    {
    /* 1 */
        struct t_logrec_1
        {
            tgg00_Rec           rec_F;
        } C_1;
    /* 2 */
        struct t_logrec_2
        {
            tsp00_C4            lgr_len_space_F;
            tsp00_Int2          lgr_varcol_offset_F;
            tsp00_Int2          lgr_varcol_cnt_F;
            tsp00_C4            lgr_key_F;
            tgg00_MessType      lgr_logtype_F;
            tgg00_MessType2     lgr_logtype2_F;
            tsp00_Int2          lgr_fill0_F;
            tgg00_SubtransNo    lgr_subtrans_F;
            tgg00_Filename      lgr_fn_F;
            tgg00_FiletypeSet   lgr_filetype_F;
            pasbool             lgr_fill1_F;
            tsp00_Int2          lgr_fill2_F;
            tsp00_Int2          lgr_rec_len_F;
            tsp00_Int2          lgr_rec_keylen_F;
        } C_2;
    /* 3 */
        struct t_logrec_3
        {
            tsp00_C20           lgr_space1_F;
            tgg00_Filename      lgr_space2_F;
            tgg00_Filename      lgr_aux_fn_F;
            tgg00_FiletypeSet   lgr_aux_filetype_F;
        } C_3;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tgg00_Rec          &rec                    ()  { return this->variant.C_1.rec_F; };
    tsp00_C4           &lgr_len_space          ()  { return this->variant.C_2.lgr_len_space_F; };
    tsp00_Int2         &lgr_varcol_offset      ()  { return this->variant.C_2.lgr_varcol_offset_F; };
    tsp00_Int2         &lgr_varcol_cnt         ()  { return this->variant.C_2.lgr_varcol_cnt_F; };
    tsp00_C4           &lgr_key                ()  { return this->variant.C_2.lgr_key_F; };
    tgg00_MessType     &lgr_logtype            ()  { return this->variant.C_2.lgr_logtype_F; };
    tgg00_MessType2    &lgr_logtype2           ()  { return this->variant.C_2.lgr_logtype2_F; };
    tsp00_Int2         &lgr_fill0              ()  { return this->variant.C_2.lgr_fill0_F; };
    tgg00_SubtransNo   &lgr_subtrans           ()  { return this->variant.C_2.lgr_subtrans_F; };
    tgg00_Filename     &lgr_fn                 ()  { return this->variant.C_2.lgr_fn_F; };
    tgg00_FiletypeSet  &lgr_filetype           ()  { return this->variant.C_2.lgr_filetype_F; };
    pasbool            &lgr_fill1              ()  { return this->variant.C_2.lgr_fill1_F; };
    tsp00_Int2         &lgr_fill2              ()  { return this->variant.C_2.lgr_fill2_F; };
    tsp00_Int2         &lgr_rec_len            ()  { return this->variant.C_2.lgr_rec_len_F; };
    tsp00_Int2         &lgr_rec_keylen         ()  { return this->variant.C_2.lgr_rec_keylen_F; };
    tsp00_C20          &lgr_space1             ()  { return this->variant.C_3.lgr_space1_F; };
    tgg00_Filename     &lgr_space2             ()  { return this->variant.C_3.lgr_space2_F; };
    tgg00_Filename     &lgr_aux_fn             ()  { return this->variant.C_3.lgr_aux_fn_F; };
    tgg00_FiletypeSet  &lgr_aux_filetype       ()  { return this->variant.C_3.lgr_aux_filetype_F; };
    /* const accessor functions */
    const tgg00_Rec    &rec                    () const  { return this->variant.C_1.rec_F; };
    const tsp00_C4     &lgr_len_space          () const  { return this->variant.C_2.lgr_len_space_F; };
    const tsp00_Int2   &lgr_varcol_offset      () const  { return this->variant.C_2.lgr_varcol_offset_F; };
    const tsp00_Int2   &lgr_varcol_cnt         () const  { return this->variant.C_2.lgr_varcol_cnt_F; };
    const tsp00_C4     &lgr_key                () const  { return this->variant.C_2.lgr_key_F; };
    const tgg00_MessType &lgr_logtype            () const  { return this->variant.C_2.lgr_logtype_F; };
    const tgg00_MessType2 &lgr_logtype2           () const  { return this->variant.C_2.lgr_logtype2_F; };
    const tsp00_Int2   &lgr_fill0              () const  { return this->variant.C_2.lgr_fill0_F; };
    const tgg00_SubtransNo &lgr_subtrans           () const  { return this->variant.C_2.lgr_subtrans_F; };
    const tgg00_Filename &lgr_fn                 () const  { return this->variant.C_2.lgr_fn_F; };
    const tgg00_FiletypeSet &lgr_filetype           () const  { return this->variant.C_2.lgr_filetype_F; };
    const pasbool      &lgr_fill1              () const  { return this->variant.C_2.lgr_fill1_F; };
    const tsp00_Int2   &lgr_fill2              () const  { return this->variant.C_2.lgr_fill2_F; };
    const tsp00_Int2   &lgr_rec_len            () const  { return this->variant.C_2.lgr_rec_len_F; };
    const tsp00_Int2   &lgr_rec_keylen         () const  { return this->variant.C_2.lgr_rec_keylen_F; };
    const tsp00_C20    &lgr_space1             () const  { return this->variant.C_3.lgr_space1_F; };
    const tgg00_Filename &lgr_space2             () const  { return this->variant.C_3.lgr_space2_F; };
    const tgg00_Filename &lgr_aux_fn             () const  { return this->variant.C_3.lgr_aux_fn_F; };
    const tgg00_FiletypeSet &lgr_aux_filetype       () const  { return this->variant.C_3.lgr_aux_filetype_F; };
#endif    /* defined (__cplusplus) */
} t_logrec;


#endif
