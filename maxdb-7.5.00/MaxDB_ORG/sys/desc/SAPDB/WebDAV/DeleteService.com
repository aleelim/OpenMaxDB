#
# :SAPDB/WebDAV/Handler.com
#
# WebDAV Handler
#
# Responsible: DanielK
#
#
#
#    ========== licence begin  GPL
#    Copyright (c) 2002-2004 SAP AG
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

#


WDVDelete_CommonInclude.h	inc=gsp100.h,hsp100.h,gwd00.h,heo102.h,hsp77.h,hwd03waapi.h,WDVDelete_Types.h,WDVCAPI_Definition.h,WDVDelete_Memory.h

WDVDelete_Types.h	inc=WDVCAPI_Definition.h

WDVDelete_Memory.h	inc=
WDVDelete_Memory.c	inc=WDVDelete_Memory.h

WDVDelete_Connection.h	inc=WDVDelete_CommonInclude.h
WDVDelete_Connection.c	inc=WDVDelete_Connection.h,WDVDelete_CommonUtils.h

WDVDelete_CommonUtils.h	inc=WDVDelete_CommonInclude.h,WDVDelete_Connection.h
WDVDelete_CommonUtils.c	inc=WDVDelete_CommonUtils.h,hwd21req.h,SAPDB_string.h

WDVDelete_Interface.h   inc=WDVDelete_CommonUtils.h
WDVDelete_Interface.c   inc=WDVDelete_Interface.h
