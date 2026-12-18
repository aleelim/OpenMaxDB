#!/devtool/local/bin/perl


$| = 1; # Nur zur Sicherheit, damit das (unnötige) Buffering ausgeschaltet wird.

if ($^O =~ /MSWin32/i) {
    require File::DosGlob ;
    import  File::DosGlob 'glob';
    require WinLink;
    import  WinLink;
    require Win32::TieRegistry;
    import  Win32::TieRegistry;
    require Win32::Process;
    import  Win32::Process;
    system("NET USE L: \\\\pwdfm017\\LC_POOL");
}

use Sys::Hostname;
use testdb;
my $hostname    = hostname();

if ($#ARGV != 0) {
    print "Syntax $PROGRAM_NAME VersionStatus\n";
    print "e.g. $PROGRAM_NAME 7403DEV\n";
    exit(1);
}

my $version = $ARGV[0];
my $tdb;

if ($version =~ /^\d{4}(DEV|COR|RAMP)$/i) {
        $tdb = testdb->new({'version' => substr($version, 0, 4), 'status' => substr($version, 4, 10), 'profile' => 'workday'});
        if ($tdb->{error_code}) {
            testdb::throw_err ($tdb->{error_text});
        }
}


$tdb->preClean();
$tdb->installLC();
$tdb->installTF();

$ENV{'MAX_CPU'} = '4';
$ENV{'MAXCPU'} = '4';

$tdb->run_single_test("mut_long");
