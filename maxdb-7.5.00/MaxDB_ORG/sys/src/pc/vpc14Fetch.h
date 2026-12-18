/*!================================================================
 module:    vpc14Fetch.h

 responsible: ThomasS
 
 special area:   
 
 description: Stueckweises Lesen von Long-Spalten
 
 see:  
 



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




 ===================================================================*/

#ifndef __VPC14_FETCH_H__
#define __VPC14_FETCH_H__

/*==================================================================*
 *  INCLUDES                                                        *
 *==================================================================*/

#include "vpc00.h"

/*==================================================================*
 *  DECLARATIONS                                                    *
 *==================================================================*/

/*==================================================================*
 *  PROTOTYPES                                                      *
 *==================================================================*/

void p14putval (void (*next_symbol) (tpc_globals*, tpc_partbuffer*,
				     int), 
				     tpc_globals*, int*, tsp00_Int4*);

void p14getval (void (*next_symbol) (tpc_globals*, tpc_partbuffer*,
				     int), 
				     tpc_globals*, int*, tsp00_Int4*);

#endif
