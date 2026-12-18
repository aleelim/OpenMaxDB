
/* some common prolog for every module
 */

#ifndef VBD30_H
#define VBD30_H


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

#ifndef GGG11_H
#include "ggg11.h"
#endif

#ifndef GGG04_H
#include "ggg04.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define MSG_WRONG_LEVEL                 "Tree level is not 1     "
#define MSG_1_WRONG_LEVEL               "Tree level is <= 1      "
#define MSG_1_DROP                      "Error during drop file  "
#define MSG_CREATE_SYSKEY               "Syskey generation failed"
#define MSG_RELEASE_MISSING             "Release page missing    "
#define MSG_2_DROP                      "CHECK DATA WITH UPDATE may be needed    "
    /* */
#define c_include_strcols              true
    /* */
#define c_max_retries                          10
    /* */
#define MSG_START_CHECK_TABLE1          "Start check tables and indexes          "
#define MSG_START_CHECK_TABLE2          "Start check tables only                 "
#define MSG_START_CHECK_BLOB            "Start check blobs                       "
#define MSG_FDIR_CORRUPTED              "File Directory corrupted                "
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     int4_map_c4
{
    union
    {
    /* true */
        struct int4_map_c4_true
        {
            tsp00_C4            map_c4_F;
        } C_true;
    /* false */
        struct int4_map_c4_false
        {
            tsp00_Int4          map_i4_F;
        } C_false;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_C4           &map_c4                 ()  { return this->variant.C_true.map_c4_F; };
    tsp00_Int4         &map_i4                 ()  { return this->variant.C_false.map_i4_F; };
    /* const accessor functions */
    const tsp00_C4     &map_c4                 () const  { return this->variant.C_true.map_c4_F; };
    const tsp00_Int4   &map_i4                 () const  { return this->variant.C_false.map_i4_F; };
#endif    /* defined (__cplusplus) */
} int4_map_c4;

typedef struct                     tbd30_SendQualPart
{
    tgg00_FileId        sqp_FileId_bd30;
    pasbool             sqp_WithUpdate_bd30;
    pasbool             sqp_Extended_bd30;
    tsp00_Int2          sqp_Filler1_bd30;
} tbd30_SendQualPart;


#endif
