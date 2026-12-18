#!/devtool/local/bin/perl
# unser tolles script für unsere kleine Server-Farm!

if ($^O =~ /aix/i)
{
	$ENV{'LIBPATH'} = "/SAP_DB/programs/lib/lib64:/SAP_DB/programs/web/lib/lib64";
}
else
{
	$ENV{'LD_LIBRARY_PATH'} = "/SAP_DB/programs/lib/lib64:/SAP_DB/programs/web/lib/lib64";
}

chdir "/SAP_DB/programs/web/pgm";

my $rc = system ("./wahttp");

exit ($rc);
