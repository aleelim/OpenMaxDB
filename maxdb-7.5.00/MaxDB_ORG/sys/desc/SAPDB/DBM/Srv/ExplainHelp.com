#
#    ========== licence begin  GPL
#    Copyright (c) 2004-2005 SAP AG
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

DBMSrvExpHlp_Part.hpp inc=
DBMSrvExpHlp_Part.cpp inc=DBMSrvExpHlp_Part.hpp,hcn36.h

DBMSrvExpHlp_CommandPart.hpp       inc=DBMSrvExpHlp_Part.hpp
DBMSrvExpHlp_ParameterPart.hpp     inc=DBMSrvExpHlp_Part.hpp
DBMSrvExpHlp_PreconditionsPart.hpp inc=DBMSrvExpHlp_Part.hpp
DBMSrvExpHlp_ReplyPart.hpp         inc=DBMSrvExpHlp_Part.hpp
DBMSrvExpHlp_ReplyValuePart.hpp    inc=DBMSrvExpHlp_Part.hpp
DBMSrvExpHlp_SyntaxPart.hpp        inc=DBMSrvExpHlp_Part.hpp
DBMSrvExpHlp_ValuePart.hpp         inc=DBMSrvExpHlp_Part.hpp
