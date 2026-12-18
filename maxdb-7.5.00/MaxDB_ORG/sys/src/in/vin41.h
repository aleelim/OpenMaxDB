
/* some common prolog for every module
 */

#ifndef VIN41_H
#define VIN41_H


/******************************************
 *            I N C L U D E S             *
 ******************************************/


#ifndef GSP00_2_H
#include "gsp00_2.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define dmask_iso                       "YYYY-MM-DD                                        "
#define l_dmask_iso                            10
#define tmask_iso                       "HH:MM:SS                                          "
#define l_tmask_iso                             8
#define tsmask_iso                      "YYYY-MM-DD HH:MM:SS.NNNNNN                        "
#define l_tsmask_iso                           26
    /* */
#define dmask_usa                       "MM/DD/YYYY                                        "
#define l_dmask_usa                            10
#define tmask_usa                       "HH:MM AM                                          "
#define l_tmask_usa                             8
#define tsmask_usa                      "YYYY-MM-DD-HH.MM.SS.NNNNNN                        "
#define l_tsmask_usa                           26
    /* */
#define dmask_eur                       "DD.MM.YYYY                                        "
#define l_dmask_eur                            10
#define tmask_eur                       "HH.MM.SS                                          "
#define l_tmask_eur                             8
#define tsmask_eur                     tsmask_usa
#define l_tsmask_eur                   l_tsmask_usa
    /* */
#define dmask_jis                       "YYYY-MM-DD                                        "
#define l_dmask_jis                            10
#define tmask_jis                      tmask_iso
#define l_tmask_jis                    l_tmask_iso
#define tsmask_jis                     tsmask_usa
#define l_tsmask_jis                   l_tsmask_usa
    /* */
#define dmask_int                       "YYYYMMDD                                          "
#define l_dmask_int                             8
#define tmask_int                       "HHHHMMSS                                          "
#define l_tmask_int                             8
#define tsmask_int                      "YYYYMMDDHHMMSSNNNNNN                              "
#define l_tsmask_int                           20
    /* */
#define abbrev_month_msgno                  17401
#define january_june_msgno                  17402
#define july_december_msgno                 17403
#define month_names_in_msg                      6
    /* */
#define sysset_tab_offset                   17401
#define sysset_invalid_time                    12
#define sysset_invalid_date                    13
    /*                   */
#define year_char_1                    'J'
#define year_char_2                    'Y'
#define month_char                     'M'
#define day_char_1                     'T'
#define day_char_2                     'D'
#define max_datefields                          3
    /*                   */
#define hour_char                      'H'
#define minute_char                    'M'
#define second_char                    'S'
#define am_pm_char1                    'A'
#define am_pm_char11                   'P'
#define am_pm_char2                    'M'
#define max_timefields                          4
#define micro_char                     'N'
#define micro_char_lower               'n'
#define max_microdigits                         6
    /*                   */
    /*  for year.form    */
    /*                   */
#define two_digits                              2
#define four_digits                             4
    /*                   */
    /*  for month.form  */
    /*                   */
#define by_digits                               0
#define max_monthchars                         12
    /*                  */
#define orig_century_pos                        1
#define orig_year_pos                           3
#define orig_month_pos                          5
#define orig_day_pos                            7
#define orig_hour_pos                           3
#define orig_minute_pos                         5
#define orig_partlen                            2
    /* */
#define date_mask_infobytes                    12
    /* */
    /* for timestamp: hour presentation in internal time format
      has 2 digits more
      than in internal timestamp format */
#define excess_hours                            2
    /* Fehlercodes          */
#define mk_d_ok                                 0
#define mask_mismatch                           2
#define wrong_fieldlength                       3
#define invalid_symbol                          4
#define no_delimiter_allowed                    5
#define wrong_timefield_order                   6
#define dtmask_too_long                         7
#define inputmask_incomplete                    9
#define input_too_long                         10
#define input_too_short                        11
    /* for internal use:    12 */
    /* for internal use:    13 */
#define wrong_monthname                        14
#define invalid_date_or_time                   15
#define delimiter_after_end                    16
#define second_delimiter                       17
#define wrong_dtmask                           18
#define timestamp_incomplete                   19
#define no_date_mask                           20
#define last_mk_d_error                        20
    /* lokale Typen */

/******************************************
 *               T Y P E S                *
 ******************************************/


typedef struct                     year_record
{
    field_position      pos;
    char                form;
} year_record;

typedef struct                     month_record
{
    field_position      pos;
    char                form;
} month_record;

typedef struct                     day_record
{
    field_position      pos;
} day_record;

typedef struct                     date_descriptor
{
    field_position      global_pos;
    integer             mask_length;
    year_record         year;
    month_record        month;
    day_record          day;
} date_descriptor;

typedef enum am_pm_type_Enum
{
    no_am,
    am_upper,
    am_lower
} am_pm_type_Enum;
typedef am_pm_type_Enum am_pm_type_Param;
typedef ENUM_TYPE_MSP00 (          am_pm_type, am_pm_type_Enum, am_lower, unsigned char);

typedef struct                     time_descriptor
{
    field_position      global_pos;
    integer             mask_length;
    char                hform;
    char                tunits;
    am_pm_type          am_pm;
} time_descriptor;

typedef enum mask_type_Enum
{
    mt_date,
    mt_time,
    mt_timestamp
} mask_type_Enum;
typedef mask_type_Enum mask_type_Param;
typedef ENUM_TYPE_MSP00 (          mask_type, mask_type_Enum, mt_timestamp, unsigned char);
typedef ARRAY_TYPE_MSP00 (         timestamp_order, mt_time, 2);

typedef struct                     timestamp_descriptor
{
    timestamp_order     order;
    date_descriptor     ddesc;
    integer             date_start;
    time_descriptor     tdesc;
    integer             time_start;
    integer             tsmask_length;
    integer             micro_start;
    integer             nr_microdigits;
} timestamp_descriptor;

typedef struct                     runtime_timestamp_record
{
    tin_date_mask       dmask;
    integer             date_start;
    integer             d_inlen;
    tin_date_mask       tmask;
    integer             time_start;
    integer             t_inlen;
    integer             micro_start;
    integer             nr_microdigits;
    tsp00_Date          default_today;
} runtime_timestamp_record;

typedef struct                     internal_mask
{
    tin_natural         pos;
    char                len;
    tin_date_mask_string buf;
} internal_mask;

typedef struct                     int_buffer
{
    tin_natural         pos;
    tin_natural         len;
    tin_screenline      buf;
} int_buffer;
typedef char                       symbolcount;
typedef SET_TYPE_MSP00 (           countset, symbolcount, mxin_date_mask_string, 8);
typedef SET_TYPE_MSP00 (           charset, unsigned char, 255, 33);
typedef char                       mk_d_error;
typedef char                       month_nr;

struct tin41_TemplateDummy {
    am_pm_type           dummy_am_pm_type;
    mask_type            dummy_mask_type;
    countset             dummy_countset;
    charset              dummy_charset;
};


#endif
