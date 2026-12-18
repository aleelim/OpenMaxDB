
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

* inc=vsp001,vsp004,vpc00,vps01c,vps10c,vps99c
vps01c inc=gip00.h,vps01c
vps11c inc=+heo01.h,+vpr100.h
vps30c inc=+heo01.h
vps31c-o inc=vps01c,vps11c -DPS_OCI7X
vps31c inc=vps01c,vps11c
vps31c-p inc=vps01c,vps11c -DPS_CPP
vps32c inc=vps01c,vps11c
vps90c inc=vps01c
vps99c inc=vps99c   -DDLL -D_MT
