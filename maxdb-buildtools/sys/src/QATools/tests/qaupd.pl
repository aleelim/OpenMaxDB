#!/usr/bin/perl

#!/usr/bin/perl

# 2002-11-04: Added LastTest-Handling
# 2002-10-24: Version 1.0 by d038447
# 2002-10-21: Version 0.1 by d038447
# (c) SAP AG

#####################################################################
# use-Area
#####################################################################
BEGIN {
	use Sys::Hostname;
	%conf = ();
	push(@INC, "/devtool/local/bin");
	push(@INC, "/devtool/TOOL/tool/bin");

	$hostname = hostname();
	
	if ($hostname eq "us0062") {
		push(@INC, "/SAP_DB/TESTDB/lib");
		$ENV{'PATH'}      = $ENV{'PATH'} . ":/usr/j2se/jre/bin:/sapdb/programs/bin:/sapdb/programs/pgm:/opt/WS6U2/SUNWspro/bin:/opt/WS6U2/SUNWspro";
		$conf{'platform'} = "sun_64";
	}
	elsif ($hostname eq "ds0116") {
		push(@INC, "/SAP_DB/TESTDB/lib");
		$ENV{'PATH'}      = $ENV{'PATH'} . ":/usr/opt/java131/bin:/SAP_DB/TESTDB/prog_indep/bin:/SAP_DB/TESTDB/prog_indep/pgm";
		$conf{'platform'} = "alphaosf";
	}
	elsif ($hostname eq "is0025") {
		$ENV{'PATH'}      = $ENV{'PATH'} . ":/usr/java130/jre/sh:/sapdb/programs/bin:/sapdb/programs/pgm";
		$conf{'platform'} = "rs6000_51_64";
	} 
	elsif ($hostname eq "is0026") {
		$ENV{'PATH'}      = $ENV{'PATH'} . ":/usr/java131/jre/sh:/SAP_DB/programs/bin:/SAP_DB/programs/pgm";
		$conf{'platform'} = "rs6000_64";
	}
	
	elsif ($hostname eq "hs0102") {
		$ENV{'PATH'}      = $ENV{'PATH'} . ":/opt/java1.3/jre/bin:/sapdb/programs/bin:/sapdb/programs/pgm";
		$conf{'platform'} = "hp_64";
		$ENV{'UNIX95'}    = "1";
		$ENV{'TZ'}        = "MET-1METDST";
	}
	else {
		print "The host $conf{'hostname'} ist not known in the configuration\n(See sub getdep!)\n";
		exit(1);
	}
	
}


use DBI;
$dbh = DBI->connect("DBI:ODBC:10.31.165.32:QADB", 'TESTER', 'TESTER');

$dbh->begin_work;
$dbh->do(
$dbh->commit;


