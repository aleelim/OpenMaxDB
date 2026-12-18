# DBProc/DBProc.com
#
#    ========== licence begin  GPL
#    Copyright (c) 2003-2005 SAP AG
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

*-80 -DKERNEL80
Proc_SystemProcs-80.cpp
#
#
# include dependencies (do not edit)
#
Proc_FactoryDirectory.cpp inc=:SAPDB/DBProc/Proc_FactoryDirectory.hpp,\
    :SAPDB/DBProc/Proc_IFactory.hpp,:SAPDB/DBProc/Proc_SystemProcs.hpp,\
    :SAPDB/RunTime/ProcServer/ProcRTE_Runtime.hpp
Proc_FactoryDirectory.hpp inc=\
    :SAPDB/SQLManager/DBProc/DBProc_DBProcDescriptor.hpp
Proc_IFactory.hpp inc=
Proc_ISession.hpp inc=
Proc_Messages.hpp inc=\
    :SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_MessageList.hpp
Proc_ParameterCopy.cpp inc=:SAPDB/DBProc/Proc_ParameterCopy.hpp,\
    :SAPDB/SAPDBCommon/MemoryManagement/SAPDBMem_IRawAllocator.hpp,\
    :SAPDB/SAPDBCommon/Fields/SAPDBFields_FieldMap.hpp,\
    :SAPDB/SQLManager/KernelSQL/KSQL_PreparedStatement.hpp
Proc_ParameterCopy.hpp inc=\
    :SAPDB/SAPDBCommon/Fields/SAPDBFields_FieldList.hpp
Proc_ServerControl.cpp inc=:SAPDB/DBProc/Proc_ServerControl.hpp,\
    :SAPDB/SAPDBCommon/MemoryManagement/SAPDBMem_NewDestroy.hpp,\
    :SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_Contracts.hpp,\
    :SAPDB/RunTime/ProcServer/ProcRTE_Runtime.hpp,\
    :SAPDB/RunTime/ProcServer/ProcRTE_ServerControl.hpp,\
    :SAPDB/DBProc/Proc_ServerSession.hpp
Proc_ServerControl.hpp inc=
Proc_ServerSession.cpp inc=:SAPDB/DBProc/Proc_ServerSession.hpp,\
    :SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_Contracts.hpp,\
    :SAPDB/SAPDBCommon/Fields/SAPDBFields_IFieldSequences.hpp,\
    :SAPDB/DBProc/Proc_ServerControl.hpp,\
    :SAPDB/RunTime/ProcServer/ProcRTE_ServerSession.hpp,\
    :SAPDB/PacketInterface/PIn_Packet.h,\
    :SAPDB/PacketInterface/PIn_RequestWriter.h,\
    :SAPDB/PacketInterface/PIn_Segment.h,vsp001,\
    :SAPDB/SQLManager/DBProc/DBProc_DBProcDescriptor.hpp,\
    :SAPDB/SQLManager/SQLMan_Types.hpp,\
    :SAPDB/SQLManager/SQLMan_Context.hpp,heo03.h
Proc_ServerSession.hpp inc=:SAPDB/DBProc/Proc_ISession.hpp
Proc_ServerSessionFactory.cpp inc=\
    :SAPDB/DBProc/Proc_ServerSessionFactory.hpp,\
    :SAPDB/SAPDBCommon/MemoryManagement/SAPDBMem_NewDestroy.hpp,\
    :SAPDB/RunTime/ProcServer/ProcRTE_Runtime.hpp,\
    :SAPDB/DBProc/Proc_ServerControl.hpp
Proc_ServerSessionFactory.hpp inc=:SAPDB/DBProc/Proc_IFactory.hpp
Proc_Session.cpp inc=:SAPDB/DBProc/Proc_Session.hpp
Proc_Session.hpp inc=:SAPDB/DBProc/Proc_ISession.hpp
Proc_SystemProcs.cpp inc=:SAPDB/DBProc/Proc_SystemProcs.hpp,\
    :SAPDB/SAPDBCommon/Fields/SAPDBFields_Field.hpp,\
    :SAPDB/SAPDBCommon/Fields/SAPDBFields_FieldMap.hpp,\
    :SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_MessageList.hpp,\
    :SAPDB/DBProc/Proc_IFactory.hpp,:SAPDB/DBProc/Proc_ISession.hpp,\
    :SAPDB/SQLManager/SQLMan_Context.hpp,\
    :SAPDB/SQLManager/DBProc/DBProc_DBProcDescriptor.hpp,\
    :SAPDB/SQLManager/DBProc/DBProc_Handler.hpp,\
    :SAPDB/SQLManager/DBProc/DBProc_Messages.hpp,\
    :SAPDB/SQLManager/SQLMan_Tracing.hpp,\
    :SAPDB/SQLManager/KernelSQL/KSQL_Connection.hpp,\
    :SAPDB/SQLManager/KernelSQL/KSQL_PreparedStatement.hpp,\
    :SAPDB/SQLManager/SQLMan_SQLStatementContext.hpp,\
    :SAPDB/DBProc/Proc_ParameterCopy.hpp
Proc_SystemProcs-80.cpp inc=:SAPDB/DBProc/Proc_SystemProcs.hpp,\
    :SAPDB/SAPDBCommon/Fields/SAPDBFields_Field.hpp,\
    :SAPDB/SAPDBCommon/Fields/SAPDBFields_FieldMap.hpp,\
    :SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_MessageList.hpp,\
    :SAPDB/DBProc/Proc_IFactory.hpp,:SAPDB/DBProc/Proc_ISession.hpp,\
    :SAPDB/SQLManager/SQLMan_Context.hpp,\
    :SAPDB/SQLManager/DBProc/DBProc_DBProcDescriptor.hpp,\
    :SAPDB/SQLManager/DBProc/DBProc_Handler.hpp,\
    :SAPDB/SQLManager/DBProc/DBProc_Messages.hpp,\
    :SAPDB/SQLManager/SQLMan_Tracing.hpp,\
    :SAPDB/SQLManager/KernelSQL/KSQL_Connection.hpp,\
    :SAPDB/SQLManager/KernelSQL/KSQL_PreparedStatement.hpp,\
    :SAPDB/SQLManager/SQLMan_SQLStatementContext.hpp,\
    :SAPDB/DBProc/Proc_ParameterCopy.hpp
Proc_SystemProcs.hpp inc=

