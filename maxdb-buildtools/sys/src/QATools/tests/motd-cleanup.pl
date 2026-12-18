#!/usr/bin/perl
######################################################
# motd-cleanup 
# remove waring messages from /etc/motd
# HISTORY:
# 2003-04-23 Version 0.1 by Flessner, Falko (d038447)
#
my $motd_path = "/etc/motd";
my $iobuf;

open (MOFH, $motd_path) or die "Could not open $motd_path for reading\n";

while (<MOFH>) {
	if (not /^TP2: /) {
		if (not /^WISCON/) {
			$iobuf .= $_;
		}
	}
}

close MOFH;
open (MOFH, ">$motd_path") or die "Could not open $motd_path for writing\n";

print MOFH $iobuf;
close MOFH;

