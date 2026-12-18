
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

KSQL_Messages.genmsg    ascii

KSQL_Messages.hpp       inc=SAPDBErr_MessageList.hpp

KSQL_Connection.hpp inc=KSQL_Statement.hpp,\
                        KSQL_PreparedStatement.hpp,\
						:SAPDB/Interfaces/SQLDBC/SQLDBC.h

KSQL_Connection.cpp inc=KSQL_Connection.hpp,\
                        SAPDBMem_NewDestroy.hpp,\
                        SQLMan_Context.hpp,\
						:SAPDB/Interfaces/SQLDBC/SQLDBC.h
						

KSQL_Runtime.cpp inc=heo02.h,heo03.h,heo06.h,heo58.h,gsp00,hak93.h,\
                     RTEMem_BlockAllocator.hpp,\
                     SAPDBMem_SynchronizedRawAllocator.hpp

KSQL_Statement.hpp inc=KSQL_ResultSet.hpp

KSQL_Statement.cpp inc=KSQL_Statement.hpp,\
                       SAPDBMem_IRawAllocator.hpp,\
                       SAPDBMem_NewDestroy.hpp,\
                       KSQL_Messages.hpp,\
                       SQLMan_Context.hpp,\
					   :SAPDB/Interfaces/SQLDBC/SQLDBC.h

KSQL_PreparedStatement.hpp inc=KSQL_Statement.hpp,SQLMan_Context.hpp,\
                       IFR_Types.h

KSQL_PreparedStatement.cpp inc=KSQL_PreparedStatement.hpp,\
                               :SAPDB/Interfaces/SQLDBC/SQLDBC.h 

KSQL_ResultSet.hpp inc=SQLMan_Types.hpp,SAPDB_Types.hpp
KSQL_ResultSet.cpp inc=KSQL_ResultSet.hpp,:SAPDB/Interfaces/SQLDBC/SQLDBC.h
