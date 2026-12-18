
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

*       inc=gsp00,vsp001,vsp004,gsp05,vpr00,gpc001,vpc00,vsp00c,vsp001cc,vpi00c,vpr00c,vpc00c,vpc0013c trace=m90print

&if $MACH=NMP
* -Kschar
&endif

vpc00 inc=gsp00,vsp001,vsp004,gsp05,vpr00 
vpc00c inc=gpc001
gpc001  inc=gsp00

vpc13.h	inc=gpr01.h,vpc00c,vpc0013c concom=yes
vpc13.c	inc=vpc13.h,vpc31.h concom=yes
vpc19c	inc=geo00.h,vsp001,vsp004,gpr00.h,vpc00c,gpr03.h,vpc11c,gmt90.h  concom=yes
vpc30c inc=vpc31.h,vpc10c,vpc11c,vpc11bc,vpc14c,vpc15c,vpc16c.h,vpc19c,vpc32c,gpr03.h,vpr01Env.h -Dsql_sqldb
vpc31.h	inc=vpc13.h -Dsql_sqldb concom=yes
vpc31.c	inc=vpc31.h,gmt90.h,vpc11c -Dsql_sqldb concom=yes
vpc32c	inc=vpc31.h,gpr03.h,vpc11c,vpc11bc,vpc10c,vpc19c,:precom/abaphndl.h,gpr04.h,vpr04Long.h,vpc32c -Dsql_sqldb concom=yes

vpc0013c inc= concom=yes
vpc10c  inc= concom=yes
vpc11c  inc= concom=yes
vpc11bc  inc= concom=yes
vpc14c  inc= concom=yes
vpc15c  inc= concom=yes
vpc16c.h  inc=
vpc16c.c  inc=gpr00.h,gpr05.h,vpr01SQL.h,vpr01Cursor.h

vpc11Version.c inc=vpr100.h,vsp004,vpc00,vpr07c -ansi
vpc14Fetch.h inc=vpc00 -ansi
vpc14Fetch.c inc=vpc14Fetch.h,gpc001 -ansi
vpc14Get.h inc=vpc00 -ansi
vpc14Get.c inc=vpc14Get.h,gpc001 -ansi






