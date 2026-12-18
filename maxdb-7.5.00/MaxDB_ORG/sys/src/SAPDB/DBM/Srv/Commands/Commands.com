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

DBMSrvCmd_BackupHistory.cpp inc=\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_BackupHistory.hpp
DBMSrvCmd_BackupHistory.hpp inc=
DBMSrvCmd_DbmExecuteServerprocess.cpp inc=hni33.h,\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_DbmExecuteServerprocess.hpp,\
    :SAPDB/ToolsCommon/Tools_PipeCall.hpp
DBMSrvCmd_DbmExecuteServerprocess.hpp inc=\
    :SAPDB/DBM/Srv/DBMSrv_Command.hpp,\
    :SAPDB/DBM/Srv/Process/DBMSrvProc_ServerProcessCommandLineConverter.hpp
DBMSrvCmd_DbmVersion.cpp inc=hsp100.h,\
    :SAPDB/ToolsCommon/Tools_System.hpp,\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_DbmVersion.hpp
DBMSrvCmd_DbmVersion.hpp inc=:SAPDB/DBM/Srv/DBMSrv_Command.hpp
DBMSrvCmd_DbmVersionCommercial.cpp inc=\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_DbmVersion.hpp
DBMSrvCmd_DbmVersionFree.cpp inc=\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_DbmVersion.hpp
DBMSrvCmd_Explain.cpp inc=:SAPDB/DBM/Srv/DBMSrv_Reply.hpp,\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_Explain.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_CommandPart.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_ParameterPart.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_PreconditionsPart.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_ReplyPart.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_ReplyValuePart.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_SyntaxPart.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_ValuePart.hpp,hcn10.h,\
    hcn36.h,hcn90.h
DBMSrvCmd_Explain.hpp inc=gcn00.h
DBMSrvCmd_Help.cpp inc=:SAPDB/DBM/Srv/DBMSrv_Reply.hpp,\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_Help.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_SyntaxPart.hpp,hcn10.h,\
    hcn36.h,hcn90.h
DBMSrvCmd_Help.hpp inc=gcn00.h,:SAPDB/DBM/Srv/DBMSrv_Command.hpp
DBMSrvCmd_HssCopyFile.cpp inc=hcn42.h,\
    :SAPDB/DBM/Srv/HSS/DBMSrvHSS_Nodes.hpp,\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_HssCopyFile.hpp
DBMSrvCmd_HssCopyFile.hpp inc=:SAPDB/DBM/Srv/DBMSrv_Command.hpp
DBMSrvCmd_InstInfo.cpp inc=:cn/buildinfo/buildinfo.h,\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_InstInfo.hpp
DBMSrvCmd_InstInfo.hpp inc=:SAPDB/DBM/Srv/DBMSrv_Command.hpp

