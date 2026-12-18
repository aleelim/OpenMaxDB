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

DBMSrv_Command.cpp inc=hcn10.h,hcn20.h,hcn36.h,hcn90.h,\
    :SAPDB/DBM/Srv/DBMSrv_Command.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_CommandPart.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_ParameterPart.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_PreconditionsPart.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_ReplyPart.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_ReplyValuePart.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_SyntaxPart.hpp,\
    :SAPDB/DBM/Srv/ExplainHelp/DBMSrvExpHlp_ValuePart.hpp,\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_DbmVersion.hpp,\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_Help.hpp,\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_HssCopyFile.hpp,\
    :SAPDB/DBM/Srv/Commands/DBMSrvCmd_InstInfo.hpp,\
    :SAPDB/DBM/Srv/Commands/SQL/DBMSrvCmdSQL_SqlUpdatestatPerSystemtable.hpp
DBMSrv_Command.hpp inc=gcn00.h,gcn002.h,:SAPDB/DBM/Srv/DBMSrv_Reply.hpp
DBMSrv_Common.hpp inc=\
    :SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_MessageList.hpp,\
    gcn00_1.h
DBMSrv_Configuration.cpp inc=hsp100.h,\
    :SAPDB/ToolsCommon/Tools_System.hpp,\
    :SAPDB/SAPDBCommon/SAPDB_ToString.hpp,\
    :SAPDB/DBM/Srv/DBMSrv_Configuration.hpp
DBMSrv_Configuration.hpp inc=geo002.h,:SAPDB/DBM/Srv/DBMSrv_Database.hpp,\
    :SAPDB/RunTime/Configuration/RTEConf_ParameterAccess.hpp,\
    :SAPDB/ToolsCommon/Tools_DynamicUTF8String.hpp,\
    :SAPDB/ToolsCommon/Tools_ConfigFile.hpp,\
    :SAPDB/ToolsCommon/Tools_Vector.hpp
DBMSrv_Database.cpp inc=heo01.h,gsp09.h,\
    :SAPDB/DBM/Srv/DBMSrv_Database.hpp
DBMSrv_Database.hpp inc=:SAPDB/DBM/Srv/DBMSrv_Common.hpp,\
    :SAPDB/ToolsCommon/Tools_DynamicUTF8String.hpp,\
    :SAPDB/ToolsCommon/Tools_Object.hpp
DBMSrv_Reply.cpp inc=:SAPDB/DBM/Srv/DBMSrv_Reply.hpp,hcn36.h
DBMSrv_Reply.hpp inc=gcn00.h

