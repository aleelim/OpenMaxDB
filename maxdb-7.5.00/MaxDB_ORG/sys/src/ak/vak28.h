
/* some common prolog for every module
 */

#ifndef VAK28_H
#define VAK28_H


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

#ifndef VSP0031_H
#include "vsp0031.h"
#endif

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK40_H
#include "gak40.h"
#endif

#ifndef GAK68_H
#include "gak68.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_100_pct                             100
#define c_undefined                    (- 1)
#define c_not_used                              0    /* h.b. PTS 1105036 */
#define c_get_all                      true
#define c_num_io_len                            7    /* FIXED(10) */
#define c_lock_exclusive               true
#define c_load_stats                   true

/******************************************
 *               T Y P E S                *
 ******************************************/

typedef ARRAY_TYPE_MSP00 (         tak28_col_info, tak00_colinfo_ptr, MAX_COL_PER_TAB_GG00);

typedef struct                     tak28_statlog_row
{
    tsp00_KnlIdentifier slr_owner;
    tsp00_KnlIdentifier slr_tablename;
    tgg00_Surrogate     slr_tableid;
    tsp00_KnlIdentifier slr_columnname;
    tsp00_KnlIdentifier slr_indexname;
    tsp00_Timestamp     slr_executed_at;
    tsp00_Int4          slr_sample_pct;
    tsp00_Int4          slr_sample_row;
    tsp00_Timestamp     slr_execution_start;
    tsp00_Timestamp     slr_execution_end;
    tgg91_SessionNo     slr_session;
    tsp00_TermId        slr_termid;
    tsp00_Int4          slr_pages_known;
    tsp00_Int4          slr_pages_found;
    tsp00_Int4          slr_seqno;
} tak28_statlog_row;


#endif
