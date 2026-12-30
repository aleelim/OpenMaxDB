/*!***************************************************************************

  module      : Data_Page.cpp
  responsible : UweH
  special area: DataAccess
  created     : 2002-09-06
  copyright   : (c) 2000-2004 SAP AG
  description : defines class Data_Page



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

/*===========================================================================*
 *  INCLUDES                                                                 *
 *===========================================================================*/

#include "DataAccess/Data_Page.hpp"
#include "DataAccess/Data_Types.hpp"
#include "DataAccess/Data_Messages.hpp"
#include "DataAccess/Data_Exceptions.hpp"
#include "KernelCommon/Kernel_VTrace.hpp"
#include "SAPDBCommon/SAPDB_ToString.hpp"
#include "SAPDBCommon/ErrorsAndMessages/SAPDBErr_Assertions.hpp"
#include "SAPDBCommon/SAPDB_Types.hpp"
#include "hbd06.h" // b06dump_bad_page
#include "heo51.h" // vgetpid

/*===========================================================================*
 *  DEFINES                                                                  *
 *===========================================================================*/
/*===========================================================================*
 *  MACROS                                                                   *
 *===========================================================================*/
/*===========================================================================*
 *  EXTERNAL VARIABLES                                                       *
 *===========================================================================*/
/*===========================================================================*
 *  CLASSES, STRUCTURES, TYPES, UNIONS ...                                   *
 *===========================================================================*/

//--------------------------------------------------------------------------------
void Data_Page::WriteToTrace (const SAPDB_Char *title) const
{
    Kernel_VTrace trace;
    
    if ( title != NULL )
        trace << title;
    else
        trace << "Data_Page: ";

    trace << "PageNo: " << PageNo()
          << ", Root: "   << RootPageNo()
          << ", Next: "   << Successor()
          << ", Bottom: " << NodePtr()->nd_bottom()
          << NewLine;
    
    trace << "PageNo: " << PageNo()
          << ", AdressMode: " << Data_AddressingModeStrings  [RecoveryMode().GetAddressingMode()]
          << ", RecoverMode: " << Data_RecoverabilityStrings [RecoveryMode().GetRecoverability()]
          << ", AccessMode: "  << Data_AccessModeStrings     [m_AccessMode]
          << ", ReleaseMode: " << Data_ReleaseModeStrings    [m_ReleaseMode]
          << ", LRUInfo: "     << Data_LRUChainInfoStrings   [m_LruChainInfo]
          << NewLine;
}

//--------------------------------------------------------------------------------
void Data_Page::Message (const SAPDB_Char *title) const
{
    RTE_Message( Data_Exception( __CONTEXT__, DATA_PAGE_INFO,
                        title==NULL?"Data_Page":title,
                        SAPDB_ToString(PageNo()),
                        Data_AddressingModeStrings [RecoveryMode().GetAddressingMode()],
                        Data_RecoverabilityStrings [RecoveryMode().GetRecoverability()],
                        Data_AccessModeStrings     [m_AccessMode],
                        Data_ReleaseModeStrings    [m_ReleaseMode],
                        "0" ) );
}

//--------------------------------------------------------------------------------
void Data_Page::Dump() const
{
    if ( m_pAccessManager != 0 )
        m_pAccessManager->WriteBadFileInfo();

    tsp00_TaskId taskid;

    vgetpid(taskid);

{ tsp00_C4 _p14_ext; _p14_ext.rawAssign(FILE_EXT_COR_BD00);
{ tsp00_C4 _p14_ext; _p14_ext.rawAssign(FILE_EXT_COR_BD00);
      tbd_univ_ptr _p14_univ; _p14_univ.nodeaddr() = const_cast<tbd_nodeptr>(NodePtr());
    b06dump_bad_page (taskid, 'p', _p14_ext, GetPageID(), _p14_univ, 1); } }
}