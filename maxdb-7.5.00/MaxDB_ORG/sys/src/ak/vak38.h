
/* some common prolog for every module
 */

#ifndef VAK38_H
#define VAK38_H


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

#ifndef GGG07_H
#include "ggg07.h"
#endif

#ifndef GAK40_H
#include "gak40.h"
#endif

/******************************************
 *           C O N S T A N T S            *
 ******************************************/

#define c_is_rollback                  true
#define shinfooffset                   (cgg_rec_key_offset + mxsp_c4)
#define ln_domain                       "DOMAIN            "
#define ln_file                         "FILE              "
#define ln_foreign_key                  "FOREIGN KEY       "
#define ln_multiindex                   "MULT IND          "
#define ln_procedure                    "PROCEDURE         "
#define ln_synonym                      "SYNONYM           "
#define ln_view                         "VIEW              "
    /*------------------------------*/

/******************************************
 *               T Y P E S                *
 ******************************************/



#endif
