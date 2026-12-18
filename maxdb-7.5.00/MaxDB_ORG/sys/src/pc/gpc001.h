
/* some common prolog for every module
 */

#ifndef GPC001_H
#define GPC001_H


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

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define cpc_i_abort                           153
#define cpc_i_adabas                            1
#define cpc_i_alter                             2
#define cpc_i_any                               3
#define cpc_i_array                             4
#define cpc_i_as                                5
#define cpc_i_async                             6
#define cpc_i_at                                7
#define cpc_i_begin                             8
#define cpc_i_bind                              9
#define cpc_i_bnddsc                           10
#define cpc_i_call                             11
#define cpc_i_cancel                           89
#define cpc_i_char                             12
#define cpc_i_character                        13
#define cpc_i_charz                            14
#define cpc_i_cics                             15
#define cpc_i_close                            16
#define cpc_i_column                           17
#define cpc_i_command                          18
#define cpc_i_connect                          19
#define cpc_i_const                            20
#define cpc_i_continue                         21
#define cpc_i_conversation                     22
#define cpc_i_create                           23
#define cpc_i_current                         124
#define cpc_i_cursor                           24
#define cpc_i_database                         25
#define cpc_i_datafile                         26
#define cpc_i_date                             27
#define cpc_i_dbname                           28
#define cpc_i_dbproc                           29
#define cpc_i_decimal                          30
#define cpc_i_declare                          31
#define cpc_i_describe                         32
#define cpc_i_descriptor                       33
#define cpc_i_display                          34
#define cpc_i_do                               35
#define cpc_i_double                           36
#define cpc_i_end                              37
#define cpc_i_exec                             38
#define cpc_i_execute                          39
#define cpc_i_false                            40
#define cpc_i_fetch                            41
#define cpc_i_first                            42
#define cpc_i_float                            43
#define cpc_i_for                              44
#define cpc_i_found                            46
#define cpc_i_from                             47
#define cpc_i_get                             152
#define cpc_i_getval                          147
#define cpc_i_go                               48
#define cpc_i_goto                             49
#define cpc_i_hold                             84
#define cpc_i_immediate                        50
#define cpc_i_include                          51
#define cpc_i_ind                              52
#define cpc_i_index                            53
#define cpc_i_indicator                        54
#define cpc_i_integer                          55
#define cpc_i_internal                        142
#define cpc_i_into                             56
#define cpc_i_is                               57
#define cpc_i_keep                            149
#define cpc_i_keeputm                          58
#define cpc_i_labels                           59
#define cpc_i_last                            145
#define cpc_i_line                             60
#define cpc_i_link                             61
#define cpc_i_list                             62
#define cpc_i_long                             63
#define cpc_i_longint                          64
#define cpc_i_macro                            65
#define cpc_i_mlslabel                         66
#define cpc_i_names                            67
#define cpc_i_newsync                          68
#define cpc_i_next                            143
#define cpc_i_nolog                            69
#define cpc_i_not                              70
#define cpc_i_notfound                         71
#define cpc_i_number                           72
#define cpc_i_of                               73
#define cpc_i_off                              74
#define cpc_i_on                               75
#define cpc_i_open                             76
#define cpc_i_option                          146
#define cpc_i_oraca                            77
#define cpc_i_oracle                           78
#define cpc_i_packed                           79
#define cpc_i_perform                          80
#define cpc_i_pos                              81
#define cpc_i_prepare                          82
#define cpc_i_prev                            144
#define cpc_i_printer                          83
#define cpc_i_putval                          148
#define cpc_i_raw                              85
#define cpc_i_real                             86
#define cpc_i_reconnect                        87
#define cpc_i_record                           88
#define cpc_i_result                           90
#define cpc_i_return                           91
#define cpc_i_rowid                            92
#define cpc_i_same                            154
#define cpc_i_section                          93
#define cpc_i_seldsc                           94
#define cpc_i_select                           95
#define cpc_i_serverdb                         96
#define cpc_i_session                          97
#define cpc_i_set                              98
#define cpc_i_shortint                         99
#define cpc_i_shortreal                       100
#define cpc_i_sql                             101
#define cpc_i_sqlbegin                        102
#define cpc_i_sqlca                           103
#define cpc_i_sqlconst                        104
#define cpc_i_sqlda                           105
#define cpc_i_sqldb                           106
#define cpc_i_sqldec                          107
#define cpc_i_sqlerror                        108
#define cpc_i_sqlend                          109
#define cpc_i_sqlexception                    110
#define cpc_i_sqlproc                         112
#define cpc_i_sqltype                         113
#define cpc_i_sqlucs2                         150
#define cpc_i_sqlutf16                        151
#define cpc_i_sqlwarning                      114
#define cpc_i_sql_trace                       115
#define cpc_i_start                           116
#define cpc_i_statement                       117
#define cpc_i_stop                            118
#define cpc_i_string                          119
#define cpc_i_struct                          120
#define cpc_i_sync                            121
#define cpc_i_table                           122
#define cpc_i_to                              123
#define cpc_i_tptst                           125
#define cpc_i_trace                           126
#define cpc_i_transid                         127
#define cpc_i_true                            128
#define cpc_i_type                            129
#define cpc_i_unique                          130
#define cpc_i_unsigned                        131
#define cpc_i_using                           132
#define cpc_i_var                             133
#define cpc_i_varchar                         134
#define cpc_i_varchar2                        135
#define cpc_i_variables                       136
#define cpc_i_varnum                          137
#define cpc_i_varraw                          138
#define cpc_i_version                         111
#define cpc_i_when                            139
#define cpc_i_whenever                        140
#define cpc_i_with                             45
#define cpc_i_xctl                            141
#define mxpc_keyword                          154

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         tpc_keywords, tsp00_Sname, mxpc_keyword);
typedef ARRAY_TYPE_MSP00 (         tpc_keywordindex, tsp00_Int2, mxpc_keyword - 0 + 1);

typedef enum tpc_ptoc_template_dummy_Enum
{
    dummy
} tpc_ptoc_template_dummy_Enum;
typedef tpc_ptoc_template_dummy_Enum tpc_ptoc_template_dummy_Param;
typedef ENUM_TYPE_MSP00 (          tpc_ptoc_template_dummy, tpc_ptoc_template_dummy_Enum, dummy, unsigned char);

struct tpc001_TemplateDummy {
    tpc_ptoc_template_dummy dummy_tpc_ptoc_template_dummy;
};


#endif
