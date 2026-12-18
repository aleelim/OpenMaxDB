/*!**************************************************************************

  module      : vpc31.h

  -------------------------------------------------------------------------

  responsible : MarcoP

  special area:
  description : 
  
  last changed: 2000-01-20
  see also    :

  -------------------------------------------------------------------------



    ========== licence begin  GPL
    Copyright (c) 2000-2005 SAP AG

    This program is free software; you can redistribute it and/or
    modify it under the terms of the GNU General Public License
    as published by the Free Software Foundation; either version 2
    of the License, or (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
    ========== licence end




*****************************************************************************/


#ifndef VPC31_H
#define VPC31_H



/*===========================================================================*
 *  INCLUDES                                                                 *
 *===========================================================================*/
#include "vpc13.h"


/*===========================================================================*
 *  DEFINES                                                                  *
 *===========================================================================*/


/*===========================================================================*
 *  MACROS                                                                   *
 *===========================================================================*/


/*===========================================================================*
 *  CLASSES, STRUCTURES, TYPES, UNIONS ...                                   *
 *===========================================================================*/

extern tpcCode p31code;
void p31initcode (tpc_globals *pc);
void p31outstmt (tpc_globals*);
void p31outcnt (tpc_globals *pc);
void p31quocnt (tpc_globals *pc);
void p31vnref (tpc_globals *pc, tsp00_Int4 varix, tsp00_Int4 typix, tsp00_Int4 va1ix,
	int offs, int plen, char *pnam);
void p31vndef (tpc_globals *pc, tsp00_Int4 typix);
void p31dclgen (tpc_globals *pc, tsp00_Int4 typix);
void p31comment (tpc_globals *pc);
void p31excomment (tpc_globals*);



#endif  /* VPC31_H */
