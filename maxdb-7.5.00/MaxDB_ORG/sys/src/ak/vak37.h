
/* some common prolog for every module
 */

#ifndef VAK37_H
#define VAK37_H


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

#ifndef VSP0011_H
#include "vsp0011.h"
#endif

#ifndef VSP0031_H
#include "vsp0031.h"
#endif

#ifndef GSP03_H
#include "gsp03.h"
#endif

#ifndef GSP03_1_H
#include "gsp03_1.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK30_H
#include "gak30.h"
#endif

#ifndef GAK40_H
#include "gak40.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

    /* PTS 1103853 E.Z. */
#define sysparse1                       "CREATE TABLE SYSPARSEID  (\"PARSEID\" CHAR"
#define sysparse2                       "(12) BYTE,LINKAGE FIXED(1),SELECT_PARSEI"
#define sysparse3                       "D CHAR(12) BYTE,OWNER CHAR(64) ASCII  ,S"
#define sysparse4                       "QL_STATEMENT CHAR(7800) ASCII  , JOB CHA"
#define sysparse5                       "R(40) ASCII, LINE FIXED(10), CONSTRAINT "
#define sysparse6                       " SYSP_PK PRIMARY KEY(\"PARSEID\",LINKAGE))"
    /* */
#define sysuparse3                      "D CHAR(12) BYTE,OWNER CHAR(32) UNICODE,S"
#define sysuparse4                      "QL_STATEMENT CHAR(3900) UNICODE, JOB CHA"
#define sysuparse5                      "R(20) UNICODE, LINE FIXED(10),CONSTRAINT"
    /* */
#define sysmon1                         "CREATE TABLE SYSMONITOR (SYSK CHAR(8) BY"
#define sysmon2                         "TE,\"LINKAGE\" CHAR(1) BYTE, \"PARSEID\" CHA"
#define sysmon3                         "R(12) BYTE, ROWS_READ FIXED(20), ROWS_QU"
#define sysmon4                         "AL FIXED(20), VIRTUAL_READS FIXED(20),  "
#define sysmon5                         "SUBREQUESTS FIXED(20),STRATEGY CHAR(40) "
#define sysmon6                         "ASCII  ,RUNTIME FIXED(20,6),VWAITS FIXED"
#define sysmon7                         "(20),VSUSPENDS FIXED(20), PHYSICAL_IO FI"
#define sysmon8                         "XED(20),ROWS_FETCHED FIXED (20), FETCH_C"
#define sysmon9                         "ALLS FIXED (20), ROOT1 FIXED(10), ROOT2 "
#define sysmon10                        "FIXED(10),ROOT3 FIXED(10),ROOT4 FIXED(10"
#define sysmon11                        "),ROOT5 FIXED(10),ROOT6 FIXED(10),      "
#define sysmon12                        "RESULT_COPIED CHAR(3)                   "
#define sysmon13                        "ASCII  ,DATETIME TIMESTAMP, TERMID CHAR("
#define sysmon14                        "18) ASCII, USERNAME CHAR(64) ASCII  ,   "
#define sysmon15                        "APPL_PROCESS FIXED(10), APPL_NODE CHAR(6"
#define sysmon16                        "4) ASCII, CONSTRAINT SYSMONITOR_PK      "
#define sysmon17                        "PRIMARY KEY (SYSK, \"LINKAGE\"))          "
    /* */
#define sysumon14                       "18) ASCII, USERNAME CHAR(32) UNICODE,   "
    /* */
#define sysmondt1                       "CREATE TABLE SYSMONDATA (SYSK CHAR(8)   "
#define sysmondt2                       "BYTE, PARAMNO FIXED(5), CONSTRAINT      "
#define sysmondt3                       "SYSMONDATA_PK PRIMARY KEY (SYSK,PARAMNO)"
#define sysmondt4                       ", DATA_TYPE CHAR(12) ASCII,             "
#define sysumondt4                      ", DATA_TYPE CHAR(6)  UNICODE,           "
#define sysmondt5                       "DATA CHAR(4000) ASCII)                  "
#define sysumondt5                      "DATA CHAR(2000) UNICODE)                "
    /* */
#define syscmd1                         "CREATE TABLE SYSCMD_ANALYZE (JOB  CHAR ("
#define syscmd2                         "40) ASCII  ,LINE FIXED(10),CMDID CHAR(8)"
#define syscmd3                         " BYTE,LINKAGE FIXED(1),SQL_STATEMENT    "
#define syscmd4                         "CHAR(7800) ASCII  , CMDHASH FIXED(10),  "
#define syscmd5                         "HASHLISTPOS FIXED(5),  CONSTRAINT       "
#define syscmd6                         "SYSCMD_ANALYZE_PK PRIMARY KEY           "
#define syscmd7                         "(JOB,LINE,CMDHASH,LINKAGE,HASHLISTPOS)) "
    /* */
#define sysucmd2                        "20) UNICODE,LINE FIXED(10),CMDID CHAR(8)"
#define sysucmd4                        "CHAR(3900) UNICODE,CMDHASH FIXED(10),   "
    /* */
#define sysdata1                        "CREATE TABLE SYSDATA_ANALYZE (CMDID CHAR"
#define sysdata2                        "(8) BYTE,SESSION CHAR (4) BYTE,         "
#define sysdata3                        "CALL_COUNT FIXED(20),                   "
#define sysdata4                        "ROWS_READ FIXED(20),ROWS_QUAL FIXED(20),"
#define sysdata5                        "VIRTUAL_READS FIXED(20),   RUNTIME FIXED"
#define sysdata6                        "(20,6),MIN_RUNTIME FIXED(20,6),MAX_RUNTI"
#define sysdata7                        "ME FIXED (20,6),VWAITS FIXED (20),VSUSPE"
#define sysdata8                        "NDS FIXED(20),PHYSICAL_IO FIXED(20),ROWS"
#define sysdata9                        "_FETCHED FIXED(20), CONSTRAINT          "
#define sysdata10                       "SYSDATA_ANALYZEPK PRIMARY KEY           "
#define sysdata11                       "(CMDID, SESSION))                       "
    /* */
#define cak_may_be_longer              true    /* a05_constant_get */
#define cak_call_from_rsend            true    /* a06lsend_mess_buf */
#define c_trans_to_uni                 true    /* a07_hex_uni_error  */
#define c_unicode_wid                           2    /* a07_hex_uni_error  */
#define c_is_rollback                  true
#define c_in_migration                 true
    /* PTS 1112983 E.Z. */
#define cak_logsave_numlen                     11

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef enum tak37verify_errors_Enum
{
    ve_index,
    ve_file_missing,
    ve_multi_missing,
    ve_ref,
    ve_single_missing,
    ve_tableref,
    ve_version,
    ve_single_invalid,
    ve_priv_table_ref,
    ve_priv_user_ref,
    ve_usertab_user_ref,
    ve_usertab_table_ref,
    ve_usertab_dbproc_ref,
    ve_method_ref,
    ve_priv_method_ref,
    ve_priv_method_user_ref,
    ve_longvar_cnt,
    ve_longvar_old_colno,
    ve_longvar_new_colno
} tak37verify_errors_Enum;
typedef tak37verify_errors_Enum tak37verify_errors_Param;
typedef ENUM_TYPE_MSP00 (          tak37verify_errors, tak37verify_errors_Enum, ve_longvar_new_colno, unsigned char);

typedef struct                     tak37verify_msg
{
    union
    {
    /* 1 */
        struct tak37verify_msg_1
        {
            tsp00_KnlIdentifier name_F;
        } C_1;
    /* 2 */
        struct tak37verify_msg_2
        {
            tgg00_Surrogate     surrogate_F;
        } C_2;
    /* 3 */
        struct tak37verify_msg_3
        {
            tsp00_Int4          number_F;
        } C_3;
    } variant;
#if defined (__cplusplus)
    /* accessor functions */
    tsp00_KnlIdentifier &name                   ()  { return this->variant.C_1.name_F; };
    tgg00_Surrogate    &surrogate              ()  { return this->variant.C_2.surrogate_F; };
    tsp00_Int4         &number                 ()  { return this->variant.C_3.number_F; };
    /* const accessor functions */
    const tsp00_KnlIdentifier &name                   () const  { return this->variant.C_1.name_F; };
    const tgg00_Surrogate &surrogate              () const  { return this->variant.C_2.surrogate_F; };
    const tsp00_Int4   &number                 () const  { return this->variant.C_3.number_F; };
#endif    /* defined (__cplusplus) */
} tak37verify_msg;

struct tak37_TemplateDummy {
    tak37verify_errors   dummy_tak37verify_errors;
};


#endif
