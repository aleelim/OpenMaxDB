# ------------------------------------------------------------------------------
#
# RunTime Environment / InputOutput Descriptions
#
# ------------------------------------------------------------------------------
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

# -------------------------------------------------------------------------------------
# Interfaces and basic types:
# -------------------------------------------------------------------------------------
#
* -ansi
*
#
# include dependencies (do not edit)
#
RTEIO_DevSpaceInfo.h inc=

### --- begin of obsolete....

RTEIO_DevSpaceInfo.cpp inc=\
:SAPDB/RunTime/InputOutput/RTEIO_DevSpaceInfo.hpp\
,:SAPDB/RunTime/RTE_MessageList.hpp\
,:SAPDB/SAPDBCommon/Tracing/SAPDBTrace_Topic.hpp\
,:SAPDB/SAPDBCommon/Tracing/SAPDBTrace_Usage.hpp\
,:SAPDB/RunTime/MemoryManagement/RTEMem_Allocator.hpp\
,:SAPDB/SAPDBCommon/MemoryManagement/SAPDBMem_NewDestroy.hpp,heo07.h\
,heo58.h,heo47.h,:SAPDB/RunTime/RTE_MessageList.hpp,:SAPDB/RunTime/RTE_Message.hpp\
&if $OSSPEC not in [ WIN32 ]
,hen40.h\
&endif

RTEIO_DevSpaceInfo.hpp inc=:SAPDB/RunTime/RTE_Types.h\
,:SAPDB/Container/Container_Vector.hpp\
,:SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_MessageList.hpp,vsp002

### --- end of obsolete....

RTEIO_VolumeInfo.cpp inc=\
:SAPDB/RunTime/InputOutput/RTEIO_VolumeInfo.hpp\
,:SAPDB/RunTime/RTE_MessageList.hpp\
,:SAPDB/SAPDBCommon/Tracing/SAPDBTrace_Topic.hpp\
,:SAPDB/SAPDBCommon/Tracing/SAPDBTrace_Usage.hpp\
,:SAPDB/RunTime/MemoryManagement/RTEMem_Allocator.hpp\
,:SAPDB/SAPDBCommon/MemoryManagement/SAPDBMem_NewDestroy.hpp,heo07.h\
,heo58.h,heo47.h,:SAPDB/RunTime/RTE_MessageList.hpp,:SAPDB/RunTime/RTE_Message.hpp,geo50_0.h\
&if $OSSPEC not in [ WIN32 ]
,hen40.h\
&endif

RTEIO_VolumeInfo.hpp inc=:SAPDB/RunTime/RTE_Types.h\
,:SAPDB/Container/Container_Vector.hpp\
,:SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_MessageList.hpp,vsp002
