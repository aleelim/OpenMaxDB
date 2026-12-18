
/* some common prolog for every module
 */

#ifndef VTA320_H
#define VTA320_H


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

#ifndef VSP004_H
#include "vsp004.h"
#endif

#ifndef VSP008_H
#include "vsp008.h"
#endif

#ifndef GTA00_H
#include "gta00.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define buffer_overflow                       210
#define c_with_zero                    true
#define comment_symbol                 '*'
#define comment1_symbol                '/'
#define parameter_symbol               ':'
#define enter_cmd_msg                   "Enter command:                          "
#define enter_data_msg                  "Enter data:         "
#define enter_pw_msg                    "Enter password:     "
#define error_prefix                    "***ERROR    "
#define sqlstate_prefix                 "*SQLSTATE   "
#define in_idno_pars_msg                "Parsing idnr :                          "
#define out_idno_pars_msg               "parsing idnr :                          "
#define resname_msg                     "Result name  :                          "
#define tablename_msg                   "tablename    :                          "
#define msg_execute                     "           execute            "
#define msg_not_connected               "USER: not connected "
#define msg_wrong_format                "wrong data format,nothing sent to SQL-DB"
#define msg_wrong_cnt                   "wrong number for array command          "
#define msg30_enter_cmd                 "         enter command        "
#define msg30_leave1                    "If you want to leave CI, restr"
#define msg30_leave2                    "ike the EXIT or END key       "
#define n_adbs                          "ADBS        "
#define n_alter                         "ALTER       "
#define n_analyze                       "ANALYZE     "
#define n_ascii                         "ASCII       "
#define n_bigcmd                        "BIGCMD      "
#define n_break                         "BREAK       "
#define n_catalog                       "CATALOG     "
#define n_check                         "CHECK       "
#define n_cms                           "CMS         "
#define n_column                        "COLUMN      "
#define n_commit                        "COMMIT      "
#define n_count                         "COUNT       "
#define n_create                        "CREATE      "
#define n_dbmcli                        "DBMCLI      "
#define n_dbprocedure                   "DBPROCEDURE "
#define n_debug                         "DEBUG       "
#define n_delete                        "DELETE      "
#define n_drop                          "DROP        "
#define n_ebcdic                        "EBCDIC      "
#define n_errormsg                      "ERRORMSG    "
#define n_fileinfo                      "FILEINFO    "
#define n_exit                          "VDNEXIT     "
#define n_fetch                         "FETCH       "
#define n_fetch1                        "FETCH1      "
#define n_fetchall                      "FETCHALL    "    /* = FETCH, wenn alles mit */
    /*                                 MFETCH getestet werden soll */
#define n_force                         "FORCE       "
#define n_fread                         "FREAD       "
#define n_fwrite                        "FWRITE      "
#define n_identi                        "IDENTIFIED  "
#define n_index                         "INDEX       "
#define n_insert                        "INSERT      "
#define n_installation                  "INSTALLATION"
#define n_internal                      "INTERNAL    "
#define n_lineinfo                      "LINEINFO    "
#define n_long                          "LONG        "
#define n_longdemand                    "LONGDEMAND  "
#define n_kernel                        "KERNEL      "
#define n_mdeclare                      "MDECLARE    "
#define n_mdelete                       "MDELETE     "
#define n_mfetch                        "MFETCH      "
#define n_minsert                       "MINSERT     "
#define n_mlock                         "MLOCK       "
#define n_modulinfo                     "MODULINFO   "
#define n_mselect                       "MSELECT     "
#define n_mupdate                       "MUPDATE     "
#define n_none                          "NONE        "
#define n_off                           "OFF         "
#define n_on                            "ON          "
#define n_open                          "OPEN        "
#define n_parse                         "PARSE       "
#define n_parsing_again                 "PARSE_AGAIN "
#define n_password                      "PASSWORD    "
#define n_pdescribe                     "PDESCRIBE   "
#define n_producer                      "PRODUCER    "
#define n_prot                          "PROT        "
#define n_references                    "REFERENCES  "
#define n_release                       "RELEASE     "
#define n_rename                        "RENAME      "
#define n_resname                       "RESNAME     "
#define n_rest                          "REST        "
#define n_restore                       "RESTORE     "
#define n_rfetch                        "RFETCH      "
#define n_rollback                      "ROLLBACK    "
#define n_save                          "SAVE        "
#define n_selfetch                      "SELFETCH    "
#define n_senderid                      "SENDERID    "
#define n_set                           "SET         "
#define n_sleep                         "SLEEP       "
#define n_store                         "STORE       "
#define n_synonym                       "SYNONYM     "
#define n_table                         "TABLE       "
#define n_term                          "TERMINAL    "
#define n_unicode                       "UNICODE     "
#define n_unique                        "UNIQUE      "
#define n_unix                          "UNIX        "
#define n_update                        "UPDATE      "
#define n_usage                         "USAGE       "
#define n_use                           "USE         "
#define n_user                          "USER        "
#define n_useutil                       "USEUTIL     "
#define n_view                          "VIEW        "
#define n_vtrace                        "VTRACE      "
#define n_work                          "WORK        "
#define nohelp_msg                      "no help information available           "
#define overflow_cmd_msg                "input rejected,maxcommandlength exceeded"
#define pars_arr_over                   "parsing array overflow                  "
#define parsidlength                           12
#define c_p_info_pos                           11
#define session_end_msg                 "SESSION END                             "
#define string_delimiter               '\''
#define double_quote                   '\"'
#define command_delimiter              '!'
#define c_dblang                        "DBLANG            "
#define c_max_session                           8

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     ta320_session_entry
{
    tsp00_Int4          reference;
    pasbool             is_connected;
    tsp1_packet_ptr     snd_packet;
    tsp1_packet_ptr     rcv_packet;
} ta320_session_entry;
typedef ARRAY_TYPE_MSP00 (         ta320_session_arr, ta320_session_entry, c_max_session);

typedef struct                     ta320_session_stack
{
    integer             top;
    ta320_session_arr   arr;
} ta320_session_stack;


#endif
