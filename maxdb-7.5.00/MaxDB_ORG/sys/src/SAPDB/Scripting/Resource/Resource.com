# @(#)Scripting/Resource.com
#
#
#    ========== licence begin  GPL
#    Copyright (c) 2002-2005 SAP AG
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

?defaultlayer : :SAPDB/Scripting/Resource
sapdb__init__.py ascii ->$INSTMISC/sapdb/__init__.py
sdb__init__2.py ascii ->$INSTROOT/lib/python2.3/sdb/__init__.py
sapdb_python__init__*.py ascii ->$INSTMISC/sapdb/python%-/__init__.py

sql.py ascii ->$INSTMISC/sapdb/
dbm.py ascii ->$INSTMISC/sapdb/
loader.py ascii ->$INSTMISC/sapdb/

dbmtop.py ascii ->$INSTMISC/dbm.py
repmantop.py ascii ->$INSTMISC/repman.py
sapdbapitop.py ascii ->$INSTMISC/sapdbapi.py
loadertop.py ascii ->$INSTMISC/loader.py

README_python.txt ascii ->$INSTMISC/
README_perl.txt ascii ->$INSTMISC/

