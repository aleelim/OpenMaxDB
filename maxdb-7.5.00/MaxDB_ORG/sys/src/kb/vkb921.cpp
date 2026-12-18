/*!**************************************************************************
    module      : vkb921.cpp
    -------------------------------------------------------------------------
    author      : JuergenA
    responsible : UweH
    special area: Logging
    description : KB_LogReader_and_RedoTask
    last changed: 2001-03-21
    -------------------------------------------------------------------------

    copyright:    (c) 2001-2004 SAP AG


    ========== licence begin  GPL
    Copyright (c) 2001-2005 SAP AG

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
#include "Restart/Rst_IRedoTrafficControl.hpp"
#include "KernelCommon/Kernel_IAdminRestartShutdown.hpp"
#include "hkb921.h"
//---------------------------------------------------------------------------
externPascal void kb921RedoLogExecuteTask (tgg00_TransContext &TransContext)
{
    Rst_IRedoTrafficControl::Instance().ExecuteJobs (TransContext);
}
//---------------------------------------------------------------------------
externPascal void kb921RedoLogReadTask (tgg00_TransContext &TransContext)
{
    Kernel_IAdminRestartShutdown::Instance().ReadLogAndCreateRedoFiles(TransContext);
}
