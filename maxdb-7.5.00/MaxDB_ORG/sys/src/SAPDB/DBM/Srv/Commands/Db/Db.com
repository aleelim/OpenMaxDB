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

DBMSrvCmdDb_DbReg.cpp setbuildinfo

#
# include dependencies (do not edit)
#
DBMSrvCmdDb_DbReg.cpp inc=hsp100.h,:SAPDB/SAPDBCommon/SAPDB_string.h,\
    :SAPDB/RunTime/RTE_DBRegister.hpp,\
    :SAPDB/RunTime/RTE_ActiveDatabase.hpp,geo28.h,\
    :SAPDB/ToolsCommon/Tools_Arguments.hpp,\
    :SAPDB/ToolsCommon/Parsers/Utilities/ToolsParsersUtil_IdentifierCheck.hpp,\
    :SAPDB/RunTime/Configuration/RTEConf_ParameterAccess.hpp,hcn50.h,\
    hcn90.h,:SAPDB/DBM/Srv/HSS/DBMSrvHSS_Nodes.hpp,\
    :SAPDB/DBM/Srv/User/DBMSrvUsr_Password.hpp,\
    :SAPDB/DBM/Srv/Commands/Db/DBMSrvCmdDb_DbReg.hpp
DBMSrvCmdDb_DbReg.hpp inc=:SAPDB/DBM/Srv/DBMSrv_Command.hpp
DBMSrvCmdDb_DbUnreg.cpp inc=:SAPDB/RunTime/RTE_DBRegister.hpp,\
    :SAPDB/RunTime/RTE_ActiveDatabase.hpp,hcn90.h,\
    :SAPDB/DBM/Srv/Commands/Db/DBMSrvCmdDb_DbUnreg.hpp
DBMSrvCmdDb_DbUnreg.hpp inc=:SAPDB/DBM/Srv/DBMSrv_Command.hpp

