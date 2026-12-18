#    ========== licence begin  GPL
#    Copyright (c) 2005 SAP AG
#
#    This program is free software; you can redistribute it and/or
#    modify it under the terms of the GNU General Public License
#    as published by the Free Software Foundation; either version 2
#    of the License, or (at your option) any later version.
#
#    This program is distributed in the hope that it will be useful,
#    but WITHOUT ANY WARRANTY; without even the implied warranty of
#    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#    GNU General Public License for more details.
#
#    You should have received a copy of the GNU General Public License
#    along with this program; if not, write to the Free Software
#    Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
#    ========== licence end

#
# include dependencies (do not edit)
#

DBMSrvProc_ArgumentList.hpp inc=hni33.h
DBMSrvProc_ServerProcess.cpp inc=gcn00.h,hcn50.h,\
    :SAPDB/DBM/Cli/DBMCli_Database.hpp,:SAPDB/DBM/Cli/DBMCli_Stuff.hpp,\
    :SAPDB/DBM/Srv/Process/DBMSrvProc_ServerProcess.hpp,\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_DbmExecuteServerprocess.hpp
DBMSrvProc_ServerProcess.hpp inc=\
    :SAPDB/DBM/Srv/Process/DBMSrvProc_ArgumentList.hpp,\
    :SAPDB/DBM/Srv/Process/DBMSrvProc_ServerProcessCommandLineConverter.hpp
DBMSrvProc_ServerProcessCommandLineConverter.cpp inc=heo01.h,\
    :SAPDB/DBM/Srv/Process/DBMSrvProc_ServerProcessCommandLineConverter.hpp
DBMSrvProc_ServerProcessCommandLineConverter.hpp inc=

