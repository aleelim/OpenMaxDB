# @(#)   desc/gg.com   7.2.0   07/16/98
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

* inc=gsp00,ggg00 trace=none [s trace=cccprint shrglob s]
 
# ------  PASCAL / C / C++ ------ 
 
ggg00	 inc=gsp00 dep=ggg90.h,ggg91.h
ggg00_trace.h inc=+SAPDB_OStream.hpp
ggg07    inc=+ggg04
ggg12	 dep=ggg92.h

# ------  PASCAL / C  ------ 
vgg01	 inc=+vsp001,vsp002,vsp0011,gsp03,vsp0031,vsp0058,ggg04,ggg07,ggg11,gak00,vak001   shrglob
#vgg01gw  inc=gsp00,ggg00		                     shrglob
vgg02	 inc=+ggg04				                     shrglob
vgg03    inc=+vsp006,ggg04                           shrglob
hgg03.h  inc=+vsp006,ggg04
vgg04    inc=+gsp03,vsp008,ggg04,ggg07               shrglob trace_step_out
vgg041   inc=+gsp03,vsp008,ggg04,ggg07               trace=none
vgg08    inc=+gsp03                                  shrglob
&fast
vgg10c-diagnose inc=gsp00,vsp003c,heo00.h diagnose=true
&endfast
vgg10c-diagnose inc=gsp00,vsp003c,heo00.h
vgg10c   inc=gsp00,vsp003c,heo00.h
vgg17       inc=+vsp001,vsp002,ggg01,ggg04,ggg07,gbd00,gbd02
hgg02.h     inc=+ggg04
hgg17.h		inc=gsp00,ggg00
hgg17_1.h	inc=gbd00
hgg17_2.h	inc=vsp001
hgg17_3.h	inc=ggg07
hgg17_4.h	inc=gbd02
hgg17_5.h   
vgg17-k  inc=+vsp001,vsp002,ggg01,ggg04,ggg07,gbd00,gbd02  shrglob
hgg171.h    inc=ggg00
vgg20    inc=+gsp03,vsp008                           shrglob 
hgg20.h  inc=+vsp008,-ggg00
vgg51    inc=gsp00 [s trace=none s]                  shrglob
vgg53    inc=gsp00 [s trace=none noshrglob s]
vgg54    inc=gsp00 [s trace=none noshrglob s]
vgg55    inc=gsp00 [s trace=none noshrglob s]

# ------  C++  ------ 
hgg01.h     inc=+ggg04
hgg01_1.h	inc=gsp00,gsp03
hgg01_2.h   inc=ggg00,vsp0031
hgg01_3.h   inc=gsp00,ggg00,ggg04,ggg07

hgg04_1.h   inc=+ggg07
hgg05.h     inc=ggg00,hgg10.h,heo670.h
hgg06.h		inc=gsp00,ggg00
vgg06-slowci.cpp	inc=hgg06.h,ggg92.h,hta99.h,hta01.h,\
                        SAPDB_RangeCode.hpp,\
                        SAPDB_Types.h,\
                        SAPDBAlgo_FNVHash.hpp,\
                        Log_Types.hpp,\
                        SAPDB_ToString.hpp \
                        noshrglob -DINSLOWCI=1
vgg06.cpp	        inc=hgg06.h,ggg92.h,hta99.h,hta01.h,\
                        SAPDB_RangeCode.hpp,\
                        SAPDB_Types.h,\
                        SAPDBAlgo_FNVHash.hpp,\
                        Log_Types.hpp,\
                        SAPDB_ToString.hpp \
                        noshrglob
hgg08.h		inc=gsp00
hgg10.h		inc=gsp00,ggg00
hgg11.h		inc=gsp00
vgg11.cpp   inc=gsp00,gsp100.h,hsp100.h,hgg11.h
vgg11-t.cpp -DOMSTST inc=gsp00,gsp100.h,hsp100.h,hgg11.h
ggg90.h		inc=gsp00,gsp00_1.h,geo47.h
vgg90.cpp	inc=ggg90.h noshrglob
ggg91.h		inc=ggg90.h
vgg91.cpp	inc=ggg91.h,ggg00,hgg17.h noshrglob
ggg92.h		inc=geo00.h,ggg00
vgg92.cpp	inc=ggg92.h,hgg17.h noshrglob
ggg200.h	inc=gsp00
ggg250.h    inc=ggg00,OMS_IterDirection.hpp
ggg251.h    inc=
vgg200.cpp  inc=ggg200.h
hgg941.h    inc=ggg00,gsp00
vgg941.cpp  inc=SAPDB_Types.hpp,\
                SAPDBMem_RawAllocator.hpp,\
                RTEMem_BlockAllocator.hpp,\
                RTE_Crash.hpp,\
                RTEConf_ParameterAccessKernelInterface.hpp,\
                SAPDBTrace_Usage.hpp,\
                SAPDBTrace_Topic.hpp,\
                hgg941.h,hak91.h,heo51.h,hgg01_1.h,gsp03_1,hsp77.h -except
hgg942.h    inc=gsp00,ggg00
vgg942.cpp	inc=gsp00,ggg00,hgg942.h,hbd03.h,hgg999.h,\
                hkb50.h,hkb52.h,hkb53.h,hkb51.h,hkb560.h,hbd01.h,\
                ggg92.h,ggg91.h,ggg90.h,hgg06.h,hgg01.h,\
                Data_Test.hpp,\
                Kernel_Test.hpp,\
                Log_Types.hpp,\
                Log_Test.hpp,\
                Log_Transaction.hpp,\
                Log_Queue.hpp,\
                Log_Volume.hpp,\
                Log_AfterImageSpace.hpp,\
                Table_Test.hpp,\
                SAPDBFields_FieldList.hpp,\
                SAPDBAlgo_Test.hpp,\
                SQLMan_Test.hpp,\
                SQLMan_Context.hpp,\
                SAPDBErr_Assertions.hpp,\
                Kernel_VTrace.hpp,\
                Kernel_Trace.hpp,\
                Kernel_OpMsg.hpp,\
                Kernel_Version.hpp,\
                RTE_Test.hpp,\
                RTE_MySQLProxy.hpp,\
                Rst_RedoFile.hpp,\
                RTESys_MicroTime.h \
                [s dep=hta99.h s]
hgg999.h    inc=gsp00,ggg00
vgg999.cpp  inc=hgg999.h,\
                hgg02.h,hgg10.h,\
                hsp41.h,hbd91.h,\
                Kernel_Administration.hpp,\
                Kernel_IAdminRestartShutdown.hpp,\
                Kernel_IAdminHotStandby.hpp,\
                Kernel_IAdminBackupRecovery.hpp,\
                Kernel_IAdminInfo.hpp,\
                Kernel_IAdminConfig.hpp,\
                Kernel_Version.hpp,\
                IOMan_BlockAddress.hpp,\
                RTEMem_Allocator.hpp,\
                Log_Types.hpp,\
                Trace_Writer.hpp,\
                SQLMan_Context.hpp,\
                SAPDB_RangeCode.hpp,\
                SAPDB_sprintf.h,\
                SAPDB_string.h

vgg12.cpp  inc=+SAPDB_Types.hpp,gsp00_2.h,hgg941.h,hgg12.h,SAPDBTrace_Usage.hpp,\
            SAPDBTrace_Topic.hpp,SAPDBTrace_Streaming.hpp\

&if $OSSPEC == LINUX && $MACH == I386
vgg17           -CFLAGS=-ffloat-store
vgg17-k         -CFLAGS=-ffloat-store
&endif

