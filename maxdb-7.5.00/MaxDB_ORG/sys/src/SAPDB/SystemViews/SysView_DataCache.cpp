/****************************************************************************/
/*!

  @file        SysView_DataCache.cpp

  -------------------------------------------------------------------------

  @author      ElkeZ

  @ingroup     SystemViews
  @brief       This module implements the "DataCache" view class.

  @see        

*/
/*-------------------------------------------------------------------------

  copyright:    (c) 2002-2004 SAP AG


    ========== licence begin  GPL
    Copyright (c) 2002-2005 SAP AG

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



/*===========================================================================*
 *  INCLUDES                                                                 *
 *===========================================================================*/

#include "ggg00.h"
#include "SystemViews/SysView_Defines.hpp"
#include "SystemViews/SysView_ITableObj.hpp"
#include "SystemViews/SysView_DataCache.hpp"


/*===========================================================================*
 *  DEFINES                                                                  *
 *===========================================================================*/



/*===========================================================================*
 *  MACROS                                                                   *
 *===========================================================================*/



/*===========================================================================*
 *  LOCAL CLASSES, STRUCTURES, TYPES, UNIONS ...                             *
 *===========================================================================*/



/*===========================================================================*
 *  STATIC/INLINE FUNCTIONS  (PROTOTYPES)                                     *
 *===========================================================================*/



/*===========================================================================*
 *  METHODS                                                                  *
 *===========================================================================*/

void SysView_DataCache::Create()
{
    SAPDBTRACE_METHOD_DEBUG ("SysView_DataCache::Create", SysView_Trace, 5);

	m_Table->AppendCol (ITOCT_FIXED ,SV_USABLESIZE, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_USEDSIZE, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_MAXUSEDSIZE, 20);
	m_Table->AppendCol (ITOCT_CHAR ,SV_ENHANCEDMEMORYISUSED, 3);
	m_Table->AppendCol (ITOCT_CHAR ,SV_ENHANCEDMEMORYTYPE, 12);
	m_Table->AppendCol (ITOCT_FIXED ,SV_ENHANCEDMEMORYMAPSIZE, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_ENHANCEDMEMORYUNMAPSIZE, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_OMSDATASIZE, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_OMSKEYDATASIZE, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_OMSUNLOADEDVERSIONSIZE, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_HISTORYDATASIZE, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_SQLDATASIZE, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_CHANGEDDATASIZE, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_PENDINGOPERATIONCOUNT, 10);

}

/*---------------------------------------------------------------------------*/

SAPDB_Int SysView_DataCache::GetColCount()
{
    SAPDBTRACE_METHOD_DEBUG ("SysView_DataCache::GetColCount", SysView_Trace, 5);

    return SV_CC_DATACACHE;
}

/*---------------------------------------------------------------------------*/

SAPDB_Int SysView_DataCache::EstimateRows()
{
    SAPDBTRACE_METHOD_DEBUG ("SysView_DataCache::EstimateRows", SysView_Trace, 5);

    return SV_ER_DATACACHE;
}

/*---------------------------------------------------------------------------*/

void SysView_DataCache::Execute()
{
    SAPDBTRACE_METHOD_DEBUG ("SysView_DataCache::Execute", SysView_Trace, 5);

    m_Context.ThrowError (e_not_implemented, 1);
}

/*===========================================================================*
 *  END OF CODE                                                              *
 *===========================================================================*/
