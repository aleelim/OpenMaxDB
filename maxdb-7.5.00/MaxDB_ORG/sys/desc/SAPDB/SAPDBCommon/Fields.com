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

# Compile all modules with exception handling enabled
regex(.*\.cpp$)    -except
#
#-------------------------------------------------------------------------------
# Fields and field sequences
#
SAPDBFields_Field.hpp                   inc=SAPDB_Types.hpp,\
                                            SAPDBErr_Assertions.hpp
SAPDBFields_IFieldSequences.hpp         inc=SAPDB_Types.hpp,\
                                            SAPDBErr_Assertions.hpp,\
                                            SAPDBFields_Field.hpp,\
                                            SAPDB_OStream.hpp
SAPDBFields_FieldList.hpp               inc=SAPDBFields_IFieldSequences.hpp
SAPDBFields_FieldList.cpp               inc=SAPDBFields_FieldList.hpp
SAPDBFields_FieldMap.hpp                inc=SAPDBFields_IFieldSequences.hpp,\
                                            Container_Vector.hpp
SAPDBFields_FieldMap.cpp                inc=SAPDBFields_FieldMap.hpp
#-------------------------------------------------------------------------------
SAPDBFields_BasicRAMBuffer.hpp          inc=SAPDBFields_Field.hpp
#-------------------------------------------------------------------------------
