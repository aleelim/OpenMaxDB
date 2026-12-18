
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

#ifndef GGG00_H
#include "ggg00.h"
#endif

#ifndef GSP00_H
#include "gsp00.h"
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

