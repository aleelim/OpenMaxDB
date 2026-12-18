
/* some common prolog for every module
 */

#ifndef VAK361_H
#define VAK361_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_call_from_rsend              true
#define c_is_rollback                  true
#define c_release                      true
#define c_inclusive                    true
#define cak361_csmindex                '\x04'
#define cak361_ctermset                'O'
#define cak361_etermset                 "\x00\x4F"
#define c_protTable                     "POSTUPGRADECHECKLIST                                            "
#define c_uniProtTable                  "POSTUPGRADECHECKLISTUNICODE                                     "

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     tak361_MigrationGlob
{
    tgg00_FileId        prot_tree;
    tgg00_FileId        refConstraint_tree;
    tgg00_FileId        view_tree;
    tgg00_FileId        synonym_tree;
    tgg00_FileId        surrogateMap_tree;
    tsp00_Int4          cntRefConstraints;
    tsp00_Int4          cntViews;
    tsp00_Int4          cntSynonyms;
} tak361_MigrationGlob;

typedef struct                     tak361_SurrogateInfoRecord
{
    union
    {
    /* true */
        struct tak361_SurrogateInfoRecord_true
        {
            tgg00_Rec           r_F;
        } C_true;
    /* false */
        struct tak361_SurrogateInfoRecord_false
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
} tak361_SurrogateInfoRecord;

typedef enum tak361_migratphase_Enum
{
    create_users,
    sysfile1,
    sysfile2,
    finished
} tak361_migratphase_Enum;
typedef tak361_migratphase_Enum tak361_migratphase_Param;
typedef ENUM_TYPE_MSP00 (          tak361_migratphase, tak361_migratphase_Enum, finished, unsigned char);

typedef struct                     tak361_Rec
{
    union
    {
    /* 1 */
        struct tak361_Rec_1
        {
            tsp00_Addr          align_F;
        } C_1;
    /* 2 */
        struct tak361_Rec_2
        {
            tgg00_SysInfoKey    syskey_F;
        } C_2;
    /* 3 */
        struct tak361_Rec_3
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
} tak361_Rec;

struct tak361_TemplateDummy {
    tak361_migratphase   dummy_tak361_migratphase;
};


#endif
