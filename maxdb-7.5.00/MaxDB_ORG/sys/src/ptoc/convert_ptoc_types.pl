#!/devtool/local/bin/perl
# convert old types in ptoc.h to new types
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

use strict;


my $PTOC_H = shift;
my $TEMP_FILE = "$PTOC_H".".convtmp";

print "Convert types in ptoc.h \n";

open(FILE_IN, "<$PTOC_H") || die "Can't open $PTOC_H (input): $!";
open(FILE_OUT, ">$TEMP_FILE") || die "Can't open $TEMP_FILE (output): $!";

while(<FILE_IN>) 
{
	s/tsp_bufaddr/tsp00_BufAddr/;
	s/tsp_moveobj_ptr/tsp00_MoveObjPtr/;
	s/tgg_st_entry_addr/tgg00_StEntryAddr/;
	s/tgg_stack_entry/tgg00_StackEntry/;
	print FILE_OUT $_;
}

close(FILE_OUT); 
close(FILE_IN);

unlink ("$PTOC_H");
rename ("$TEMP_FILE", "$PTOC_H");
0;
	

 
