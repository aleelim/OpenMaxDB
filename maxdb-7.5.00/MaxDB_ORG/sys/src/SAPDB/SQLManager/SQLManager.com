# --------------------------------------------------------------------------
# description: SQL Manager
#
# author:	thomasA
# --------------------------------------------------------------------------
#
#
#    ========== licence begin  GPL
#    Copyright (c) 2000-2005 SAP AG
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
SQLMan_ActiveStatementDirectory.cpp inc=\
    :SAPDB/SQLManager/SQLMan_ActiveStatementDirectory.hpp,\
    :SAPDB/SQLManager/SQLMan_Tracing.hpp
SQLMan_ActiveStatementDirectory.hpp inc=\
    :SAPDB/Container/Container_AVLTree.hpp
SQLMan_Context.cpp inc=hak06.h,hak07.h,hak10.h,hak101.h,hak262.h,hak91.h,\
    heo58.h,:SAPDB/SQLManager/SQLMan_Context.hpp,\
    :SAPDB/SAPDBCommon/MemoryManagement/SAPDBMem_NewDestroy.hpp,\
    :SAPDB/SQLManager/SQLMan_ContextSessionMembers.hpp,\
    :SAPDB/SQLManager/SQLMan_MessBlock.hpp,\
    :SAPDB/SQLManager/SQLMan_Tracing.hpp
SQLMan_Context.hpp inc=vak001,:SAPDB/SQLManager/SQLMan_Types.hpp,\
    :SAPDB/SAPDBCommon/MemoryManagement/SAPDBMem_RawAllocator.hpp
SQLMan_ContextSessionMembers.cpp inc=\
    :SAPDB/SQLManager/SQLMan_ContextSessionMembers.hpp,\
    :SAPDB/SQLManager/SQLMan_Context.hpp,\
    :SAPDB/SQLManager/SQLMan_Tracing.hpp,\
    :SAPDB/SQLManager/DBProc/DBProc_Debugger.hpp,\
    :SAPDB/SQLManager/Catalog/Catalog_Interface.hpp
SQLMan_ContextSessionMembers.hpp inc=\
    :SAPDB/SQLManager/Catalog/Catalog_SessionCache.hpp,\
    :SAPDB/SQLManager/SharedSQL/SharedSQL_SQLCache.hpp,\
    :SAPDB/SQLManager/SQLMan_ActiveStatementDirectory.hpp,\
    :SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_MessageList.hpp,\
    :SAPDB/SQLManager/SQLMan_SessionInfo.hpp,\
    :SAPDB/SystemViews/SysView_PseudoLongHandler.hpp
SQLMan_ErrPascalWrapper.cpp inc=hgg171.h,\
    :SAPDB/SQLManager/ErrorHandling/SQLManErr_Instance.hpp
SQLMan_MessBlock.cpp inc=:SAPDB/SQLManager/SQLMan_MessBlock.hpp,\
    :SAPDB/SQLManager/SQLMan_Tracing.hpp,\
    :SAPDB/SAPDBCommon/MemoryManagement/SAPDBMem_IRawAllocator.hpp
SQLMan_MessBlock.hpp inc=:SAPDB/SQLManager/SQLMan_Types.hpp
SQLMan_Messages.hpp inc=\
    :SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_MessageList.hpp
SQLMan_PascalWrapper.cpp inc=hak01.h,hak06.h,hak07.h,hak071.h,hak10.h,\
    hak101.h,hsp77.h,geo200.h,\
    :SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_MessageEventConverter.hpp,\
    :SAPDB/SAPDBCommon/MemoryManagement/SAPDBMem_NewDestroy.hpp,\
    :SAPDB/SAPDBCommon/Tracing/SAPDBTrace_Hex.hpp,\
    :SAPDB/SQLManager/SQLMan_Context.hpp,\
    :SAPDB/SQLManager/SQLMan_SessionInfo.hpp,\
    :SAPDB/SQLManager/SQLMan_SessionList.hpp,\
    :SAPDB/SQLManager/SQLMan_Tracing.hpp,\
    :SAPDB/SQLManager/SQLMan_Messages.hpp,\
    :SAPDB/SQLManager/SQLMan_MessBlock.hpp,\
    :SAPDB/SQLManager/SharedSQL/SharedSQL_SQLCache.hpp,\
    :SAPDB/SQLManager/Catalog/Catalog_SessionCache.hpp,\
    :SAPDB/SQLManager/Catalog/Catalog_TableObject.hpp,\
    :SAPDB/SQLManager/Catalog/Catalog_SharedSqlObject.hpp,\
    :SAPDB/SQLManager/Catalog/Catalog_Interface.hpp,\
    :SAPDB/SQLManager/DBProc/DBProc_Debugger.hpp,\
    :SAPDB/SQLManager/ErrorHandling/SQLManErr_Instance.hpp,\
    :SAPDB/RunTime/RTE_Message.hpp,:SAPDB/KernelCommon/Kernel_OpMsg.hpp,\
    :SAPDB/RunTime/RTE_MySQLProxy.h,\
    :SAPDB/Join/Join_HashAccessAllocator.hpp,\
    :SAPDB/IOManager/IOMan_IDataInfo.hpp
SQLMan_SQLStatementContext.cpp inc=hak93.h,\
    :SAPDB/SQLManager/SQLMan_SQLStatementContext.hpp,\
    :SAPDB/SQLManager/SQLMan_Context.hpp,\
    :SAPDB/SAPDBCommon/MemoryManagement/SAPDBMem_NewDestroy.hpp,\
    :SAPDB/SQLManager/SQLMan_Tracing.hpp
SQLMan_SQLStatementContext.hpp inc=
SQLMan_SessionInfo.cpp inc=:SAPDB/SQLManager/SQLMan_SessionInfo.hpp,\
    :SAPDB/SQLManager/SQLMan_Context.hpp,\
    :SAPDB/SQLManager/SQLMan_Tracing.hpp,\
    :SAPDB/SQLManager/SQLMan_Types.hpp,hkb51_2.h,ggg00\
&if $OSSPEC == WIN32 
,gos003.h\
&else                
,hen53.h\
&endif               

SQLMan_SessionInfo.hpp inc=:SAPDB/SQLManager/SQLMan_Types.hpp,\
    :SAPDB/RunTime/RTE_Types.hpp,:SAPDB/SAPDBCommon/SAPDB_Types.hpp,\
    vak001,ggg91.h
SQLMan_SessionIterator.cpp inc=\
    :SAPDB/SQLManager/SQLMan_SessionIterator.hpp,\
    :SAPDB/SQLManager/SQLMan_SessionInfo.hpp,\
    :SAPDB/SQLManager/SQLMan_SessionList.hpp,\
    :SAPDB/SQLManager/SQLMan_ContextSessionMembers.hpp,\
    :SAPDB/SQLManager/SQLMan_Context.hpp,\
    :SAPDB/SQLManager/SQLMan_Types.hpp,hak10.h
SQLMan_SessionIterator.hpp inc=:SAPDB/SQLManager/SQLMan_SessionList.hpp,\
    :SAPDB/SQLManager/SQLMan_Types.hpp,:SAPDB/RunTime/RTE_Types.hpp,\
    :SAPDB/SAPDBCommon/SAPDB_Types.hpp,gsp00
SQLMan_SessionList.cpp inc=:SAPDB/SQLManager/SQLMan_SessionList.hpp,\
    :SAPDB/SQLManager/SQLMan_Tracing.hpp,\
    :SAPDB/Container/Container_List.hpp,\
    :SAPDB/RunTime/Synchronisation/RTESync_RWRegion.hpp,\
    :SAPDB/RunTime/MemoryManagement/RTEMem_Allocator.hpp,\
    :SAPDB/RunTime/RTE_Crash.hpp
SQLMan_SessionList.hpp inc=:SAPDB/SAPDBCommon/SAPDB_Singleton.hpp,\
    :SAPDB/Container/Container_List.hpp,\
    :SAPDB/RunTime/Synchronisation/RTESync_RWRegion.hpp
SQLMan_Strategy.hpp inc=ggg07
SQLMan_Test.cpp inc=:SAPDB/SAPDBCommon/SAPDB_Types.hpp,\
    :SAPDB/SQLManager/SQLMan_Test.hpp,\
    :SAPDB/SAPDBCommon/MemoryManagement/SAPDBMem_IRawAllocator.hpp,\
    :SAPDB/RunTime/RTE_Message.hpp,ggg00,gsp00,heo52.h
SQLMan_Test.hpp inc=gsp00,ggg00
SQLMan_Tracing.hpp inc=:SAPDB/SAPDBCommon/Tracing/SAPDBTrace_Usage.hpp,\
    :SAPDB/SAPDBCommon/Tracing/SAPDBTrace_Topic.hpp,\
    :SAPDB/KernelCommon/Kernel_Trace.hpp,\
    :SAPDB/KernelCommon/Kernel_VTrace.hpp,hta01.h,hta01_1.h
SQLMan_Types.hpp inc=vak001,:SAPDB/SAPDBCommon/SAPDB_MemCopyMove.hpp

