#
#	RunTime Configuration
#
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

* -except 
#                                        inc=SAPDB_Types.hpp,RTE_Types.hpp
#
# No exception handling code variant
#
*-noex -DSAPDB_COMPILE_WITHOUT_EXCEPTION_HANDLING 
#					inc=SAPDB_Types.hpp,RTE_Types.hpp
#

RTEConf_ParameterAccess.cpp inc=:SAPDB/SAPDBCommon/SAPDB_Types.hpp,\
    :SAPDB/RunTime/RTE_Types.hpp,\
    :SAPDB/RunTime/Configuration/RTEConf_ParameterAccessKernelInterface.h,\
    :SAPDB/RunTime/MemoryManagement/RTEMem_RteAllocator.hpp,\
    :SAPDB/SAPDBCommon/SAPDB_ToString.hpp,hsp77.h,gsp01.h,RTEConf_BuildParamFileName.h,\
    :SAPDB/RunTime/Configuration/RTEConf_ParameterAccess.hpp,\
    :SAPDB/RunTime/System/RTESys_Time.h

RTEConf_ParameterAccess.h inc=vsp0011

RTEConf_ParameterAccess.hpp inc=:SAPDB/SAPDBCommon/SAPDB_Types.hpp,\
    :SAPDB/RunTime/RTE_Types.hpp,:SAPDB/RunTime/RTE_ISystem.hpp,\
    :SAPDB/RunTime/RTE_MessageList.hpp,:SAPDB/RunTime/RTE_Message.hpp,\
    :SAPDB/RunTime/RTE_Messages.hpp,RTESys_IO.h,\
    :SAPDB/Container/Container_List.hpp

RTEConf_ParameterAccessKernelInterface.cpp  -DKERNEL_LZU inc=\
    :SAPDB/SAPDBCommon/SAPDB_Types.hpp,:SAPDB/RunTime/RTE_Types.hpp,\
    :SAPDB/RunTime/Configuration/RTEConf_ParameterAccessKernelInterface.h,\
    :SAPDB/RunTime/RTE_Message.hpp,\
    :SAPDB/SAPDBCommon/SAPDB_ToString.hpp,:SAPDB/SAPDBCommon/SAPDB_sprintf.h,\
    geo50_0.h,\
    :SAPDB/RunTime/Configuration/RTEConf_ParameterAccessKernelInterface.hpp,\
    :SAPDB/RunTime/MemoryManagement/RTEMem_SystemPageCache.hpp,\
    :SAPDB/SAPDBCommon/Tracing/SAPDBTrace_Topic.hpp,\
    :SAPDB/SAPDBCommon/Tracing/SAPDBTrace_Usage.hpp,\
    :SAPDB/RunTime/Configuration/RTEConf_BuildParamFileName.h,\
    KernelParam_IOManager.hpp,KernelParam_Converter.hpp,KernelParam_RunTime.h,\
	:SAPDB/SAPDBCommon/SAPDB_string.h,\
    gsp11.h,heo11.h\
& if $OSSPEC = WIN32
,gos00k.h
& else
,gen81.h
& endif

RTEConf_ParameterAccessKernelInterface.h inc=vsp0011,geo002.h

RTEConf_ParameterAccessKernelInterface.hpp inc=\
    :SAPDB/SAPDBCommon/SAPDB_Types.hpp,:SAPDB/RunTime/RTE_Types.hpp,\
    :SAPDB/RunTime/RTE_ISystem.hpp,:SAPDB/RunTime/RTE_MessageList.hpp,\
    :SAPDB/RunTime/RTE_Message.hpp,:SAPDB/RunTime/RTE_Messages.hpp,\
    :SAPB/SAPDBCommmon/Container/Container_List.hpp,\
    :SAPDB/RunTime/MemoryManagement/RTEMem_RteAllocator.hpp,\
    :SAPDB/RunTime/Configuration/RTEConf_ParameterAccess.hpp,\
    geo002.h

RTEConf_BuildParamFileName.c inc=gsp01.h,gsp11.h,heo01.h,heo47.h,geo60.h,RTEConf_BuildParamFileName.h

RTEConf_ParameterAccessSimple.h   inc=gsp00

RTEConf_ParameterAccessSimple.cpp inc=\
    :SAPDB/RunTime/Configuration/RTEConf_ParameterAccessSimple.h,\
    :SAPDB/RunTime/Configuration/RTEConf_ParameterAccess.hpp,\
    :SAPDB/SAPDBCommon/SAPDB_ToString.hpp

