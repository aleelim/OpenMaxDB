/****************************************************************************/
/*!

  @file        SysView_TaskGroupStatistics.cpp

  -------------------------------------------------------------------------

  @author      ElkeZ

  @ingroup     SystemViews
  @brief       This module implements the "TaskGroupStatistics" view class.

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
#include "SystemViews/SysView_TaskGroupStatistics.hpp"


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

void SysView_TaskGroupStatistics::Create()
{
    SAPDBTRACE_METHOD_DEBUG ("SysView_TaskGroupStatistics::Create", SysView_Trace, 5);

	m_Table->AppendCol (ITOCT_FIXED ,SV_TASKGROUPID, 10);
	m_Table->AppendCol (ITOCT_CHAR ,SV_TASKCLUSTER, 8);
	m_Table->AppendCol (ITOCT_FIXED ,SV_TASKCOUNT, 10);
	m_Table->AppendCol (ITOCT_FIXED ,SV_USEDRUNQUEUELENGTH, 10);
	m_Table->AppendCol (ITOCT_FIXED ,SV_MAXUSEDRUNQUEUELENGTH, 10);
	m_Table->AppendCol (ITOCT_FIXED ,SV_IDLECOUNT, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_IDLETIME, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_IOWAITCOUNT, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_IOWAITTIME, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_USEDSYSTEMTIME, 20);
	m_Table->AppendCol (ITOCT_FIXED ,SV_USEDUSERTIME, 20);

}

/*---------------------------------------------------------------------------*/

SAPDB_Int SysView_TaskGroupStatistics::GetColCount()
{
    SAPDBTRACE_METHOD_DEBUG ("SysView_TaskGroupStatistics::GetColCount", SysView_Trace, 5);

    return SV_CC_TASKGROUPSTATISTICS;
}

/*---------------------------------------------------------------------------*/

SAPDB_Int SysView_TaskGroupStatistics::EstimateRows()
{
    SAPDBTRACE_METHOD_DEBUG ("SysView_TaskGroupStatistics::EstimateRows", SysView_Trace, 5);

    return SV_ER_TASKGROUPSTATISTICS;
}

/*---------------------------------------------------------------------------*/

void SysView_TaskGroupStatistics::Execute()
{
    SAPDBTRACE_METHOD_DEBUG ("SysView_TaskGroupStatistics::Execute", SysView_Trace, 5);

    m_Context.ThrowError (e_not_implemented, 1);
}

/*===========================================================================*
 *  END OF CODE                                                              *
 *===========================================================================*/
