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

DBMSrvMsg_Base.hpp inc=
DBMSrvMsg_Error.cpp inc=:SAPDB/DBM/Srv/Message/DBMSrvMsg_Error.hpp
DBMSrvMsg_Error.hpp inc=\
    :SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_MessageList.hpp,\
    :SAPDB/DBM/Srv/Message/DBMSrvMsg_Base.hpp
DBMSrvMsg_Info.cpp inc=:SAPDB/DBM/Srv/Message/DBMSrvMsg_Info.hpp
DBMSrvMsg_Info.hpp inc=\
    :SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_MessageList.hpp,\
    :SAPDB/DBM/Srv/Message/DBMSrvMsg_Base.hpp
DBMSrvMsg_Warning.cpp inc=:SAPDB/DBM/Srv/Message/DBMSrvMsg_Warning.hpp
DBMSrvMsg_Warning.hpp inc=\
    :SAPDB/SAPDBCommon/ErrorsAndMessages/SAPDBErr_MessageList.hpp,\
    :SAPDB/DBM/Srv/Message/DBMSrvMsg_Base.hpp

