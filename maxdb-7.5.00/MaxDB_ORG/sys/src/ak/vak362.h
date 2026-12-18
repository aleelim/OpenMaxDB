
/* some common prolog for every module
 */

#ifndef VAK362_H
#define VAK362_H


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

#ifndef GSP03_1_H
#include "gsp03_1.h"
#endif

#ifndef VSP0031_H
#include "vsp0031.h"
#endif

#ifndef VSP008_H
#include "vsp008.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

    /* time in seconds after which progress feedback should be */
    /* written to knldiag:                                     */
#define c_feedback_interval                   120
#define c_is_rollback                  true
#define c_call_from_rsend              true
#define c_release                      true
#define c_inclusive                    true
#define c_max_ascii_id_length                  32
#define c_max_unicode_id_length                64
#define c_comment_stmt_header_size     (186 + 128)
    /* c_comment_stmt_header_size needs to be adjusted if there */
    /* are changes in ak362InsertCommentStmtHeader              */
    /* PTS 1128229 M.Ki. */
#define c_unicodeText                  true
#define c_migrationId                   "CatalogToUnicode                                                "
#define c_migrationIdLength                    16

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak362_MigrationGlob
{
    tgg00_FileId        oldCat1Id;
    tgg00_FileId        newCat1Id;
    tgg00_FileId        oldCat2Id;
    tgg00_FileId        newCat2Id;
    tgg00_FileId        trigger_tree;
    tgg00_FileId        view_tree;
    tgg00_FileId        comment_tree;
    tgg00_FileId        priv_tree;
    tgg00_FileId        prot_tree;
    tsp00_Int4          cntTriggers;
    tsp00_Int4          cntViews;
    tsp00_Int4          cntComments;
    tsp00_Int4          maxCreateStmtLen;
} tak362_MigrationGlob;

typedef struct                     tak362_SurrogateInfoRecord
{
    union
    {
    /* true */
        struct tak362_SurrogateInfoRecord_true
        {
            tgg00_Rec           r_F;
        } C_true;
    /* false */
        struct tak362_SurrogateInfoRecord_false
        {
            OLDPASCALSTRING_VAR_MSP00 (  recOffset_F, cgg_rec_key_offset);
            tgg00_Surrogate     oldSurrogate_F;
            tgg00_Surrogate     newSurrogate_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tgg00_Rec          &r                      ()  { return this->variant.C_true.r_F; };
    tsp00_OldPascalString<cgg_rec_key_offset> &recOffset              ()  { return this->variant.C_false.recOffset_F; };
    tgg00_Surrogate    &oldSurrogate           ()  { return this->variant.C_false.oldSurrogate_F; };
    tgg00_Surrogate    &newSurrogate           ()  { return this->variant.C_false.newSurrogate_F; };
    /* const accessor functions */
    const tgg00_Rec    &r                      () const  { return this->variant.C_true.r_F; };
    const tsp00_OldPascalString<cgg_rec_key_offset> &recOffset              () const  { return this->variant.C_false.recOffset_F; };
    const tgg00_Surrogate &oldSurrogate           () const  { return this->variant.C_false.oldSurrogate_F; };
    const tgg00_Surrogate &newSurrogate           () const  { return this->variant.C_false.newSurrogate_F; };
#endif    /* defined (__cplusplus) */
} tak362_SurrogateInfoRecord;

typedef struct                     tak362_Rec
{
    union
    {
    /* 1 */
        struct tak362_Rec_1
        {
            tsp00_Addr          align_F;
        } C_1;
    /* 2 */
        struct tak362_Rec_2
        {
            tgg00_SysInfoKey    syskey_F;
        } C_2;
    /* 3 */
        struct tak362_Rec_3
        {
            tgg00_Rec           rec_F;
        } C_3;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_Addr         &align                  ()  { return this->variant.C_1.align_F; };
    tgg00_SysInfoKey   &syskey                 ()  { return this->variant.C_2.syskey_F; };
    tgg00_Rec          &rec                    ()  { return this->variant.C_3.rec_F; };
    /* const accessor functions */
    const tsp00_Addr   &align                  () const  { return this->variant.C_1.align_F; };
    const tgg00_SysInfoKey &syskey                 () const  { return this->variant.C_2.syskey_F; };
    const tgg00_Rec    &rec                    () const  { return this->variant.C_3.rec_F; };
#endif    /* defined (__cplusplus) */
} tak362_Rec;

typedef struct                     tak362_commentInfo
{
    union
    {
    /* 1 */
        struct tak362_commentInfo_1
        {
            tgg00_Rec           rec_F;
        } C_1;
    /* 2 */
        struct tak362_commentInfo_2
        {
            tgg00_Lkey          ci_header_F;
            tgg00_Surrogate     ci_ownerId_F;
            tsp00_KnlIdentifier ci_tableName_F;
            tsp00_KnlIdentifier ci_commentOn_F;
        } C_2;
    /* 3 */
        struct tak362_commentInfo_3
        {
            tak_comment_record  ci_comment_rec_F;
        } C_3;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tgg00_Rec          &rec                    ()  { return this->variant.C_1.rec_F; };
    tgg00_Lkey         &ci_header              ()  { return this->variant.C_2.ci_header_F; };
    tgg00_Surrogate    &ci_ownerId             ()  { return this->variant.C_2.ci_ownerId_F; };
    tsp00_KnlIdentifier &ci_tableName           ()  { return this->variant.C_2.ci_tableName_F; };
    tsp00_KnlIdentifier &ci_commentOn           ()  { return this->variant.C_2.ci_commentOn_F; };
    tak_comment_record &ci_comment_rec         ()  { return this->variant.C_3.ci_comment_rec_F; };
    /* const accessor functions */
    const tgg00_Rec    &rec                    () const  { return this->variant.C_1.rec_F; };
    const tgg00_Lkey   &ci_header              () const  { return this->variant.C_2.ci_header_F; };
    const tgg00_Surrogate &ci_ownerId             () const  { return this->variant.C_2.ci_ownerId_F; };
    const tsp00_KnlIdentifier &ci_tableName           () const  { return this->variant.C_2.ci_tableName_F; };
    const tsp00_KnlIdentifier &ci_commentOn           () const  { return this->variant.C_2.ci_commentOn_F; };
    const tak_comment_record &ci_comment_rec         () const  { return this->variant.C_3.ci_comment_rec_F; };
#endif    /* defined (__cplusplus) */
} tak362_commentInfo;

typedef struct                     tak362_ProcPrivInfoRec
{
    union
    {
    /* 1 */
        struct tak362_ProcPrivInfoRec_1
        {
            tgg00_Rec           rec_F;
        } C_1;
    /* 2 */
        struct tak362_ProcPrivInfoRec_2
        {
            tgg00_SysInfoKey    pi_syskey_F;
        } C_2;
    /* 3 */
        struct tak362_ProcPrivInfoRec_3
        {
            tak_proc_seq_privilege pi_procPriv_F;
            tgg00_Surrogate     pi_ownerId_F;
            tsp00_KnlIdentifier pi_methodName_F;
        } C_3;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tgg00_Rec          &rec                    ()  { return this->variant.C_1.rec_F; };
    tgg00_SysInfoKey   &pi_syskey              ()  { return this->variant.C_2.pi_syskey_F; };
    tak_proc_seq_privilege &pi_procPriv            ()  { return this->variant.C_3.pi_procPriv_F; };
    tgg00_Surrogate    &pi_ownerId             ()  { return this->variant.C_3.pi_ownerId_F; };
    tsp00_KnlIdentifier &pi_methodName          ()  { return this->variant.C_3.pi_methodName_F; };
    /* const accessor functions */
    const tgg00_Rec    &rec                    () const  { return this->variant.C_1.rec_F; };
    const tgg00_SysInfoKey &pi_syskey              () const  { return this->variant.C_2.pi_syskey_F; };
    const tak_proc_seq_privilege &pi_procPriv            () const  { return this->variant.C_3.pi_procPriv_F; };
    const tgg00_Surrogate &pi_ownerId             () const  { return this->variant.C_3.pi_ownerId_F; };
    const tsp00_KnlIdentifier &pi_methodName          () const  { return this->variant.C_3.pi_methodName_F; };
#endif    /* defined (__cplusplus) */
} tak362_ProcPrivInfoRec;


#endif
