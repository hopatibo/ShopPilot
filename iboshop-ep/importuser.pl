#!/usr/bin/perl
# Updatescript für Tabellen 
# 
# Copyright (c)  2000-2005 by IBO. All rights reserved
# http://www.shoppilot.de  info@shoppilot.de
# Author: Hans Ophüls, Mönchengladbach, Germany
############  Revision History ##############################################

## wird bei release entfernt
use CGI::Carp qw(fatalsToBrowser); ##use strict;
#use strict;
use DBI;
#Field Delimiter in Database 
$FD  ="!_!";    
#Value/Name	Delimiter
$VND ="=";
#Command Line Field Delimiter
$CLD =",";
# PARAMETER
@coln = (KUNDENNR,HAENDLERID,LOGIN,PASSWORD,FIRMA,ORT,EMAIL,CTYPE_INT,ADMNR);
$infile = "./kdstamm/kunden.csv";
#$infile = "kunden.csv";

# determine the actual time
($sec,$min,$hour,$mday,$mon,$year) = localtime(time); 
$mon = $mon + 1; $year += 1900;
$datestr = sprintf("%02d.%02d.%4d %02d:%02d.%02d",$mday,$mon,$year,$hour,$min,$sec);

###### open logfile #####################################################
# 
$importlog = 'importuser_log.txt';      ## logfile
if (!(open(LOG, "<$importlog"))) {
	if (open(LOG, ">$importlog")) {
		chmod 0x1b6, $importlog;
	} else {  &syserr("3 $importlog doesn't exist and I can`t create it $!\n"); } } 
close LOG; open(LOG, ">>$importlog");

####### check request method ############################################################
# test request method
if ($ENV{'REQUEST_METHOD'}) { ##online
  if (($ENV{'REQUEST_METHOD'} ne 'POST') && ($ENV{'REQUEST_METHOD'} ne 'GET')) {
     exit (101);
  }
  $host = $ENV{'REMOTE_HOST'} || $ENV{'REMOTE_ADDR'}; $host =~ tr/,/ /;  ## ',' nach ' ',wg. logfile
  $browser = $ENV{'HTTP_USER_AGENT'}; $browser =~ tr/,/ /;  ## ',' nach ' ',wg. logfile
}  else   {	    ## for debug purpose only
  $host = "localhost";
  $browser = "unknown";
}

$QUERY = $ENV{'QUERY_STRING'} || $ARGV[0]; ## gloable Variable

connectdb();

if ($QUERY eq "update") {
#if (1) {
	# datei lesen
    open(INFILE, "< $infile")
       ||  &syserr("23-6 $infile doesn't exist $!\n"); 
	while (<INFILE>) {
		my $values = ();
		(@values)=split(";",$_);
		my $i = 0;
		foreach $c (@coln) {
			 push(@{$c},$values[$i]);
			 ++$i;
		}
	}
	close INFILE;

	# DB löschen
	exec_sql("DELETE FROM USR WHERE ANMERK = 'KZAS400'");
	# DB insert
	my $columns;
	foreach $c (@coln) {
		$mc = $c; $mc =~ s/_INT$//;
		$columns .=  "$mc,";
	}
	for($i = 0; $i <= $#{$coln[0]}; ++$i) {
		my $valstr = "";
		for ($k = 0; $k <= $#coln; ++$k) {
			if ($coln[$k] =~ /_INT$/) {
				$valstr .= "". ${$coln[$k]}[$i] . ",";
			} else {
				$valstr .= "'". trim(${$coln[$k]}[$i]) . "',";
			}		
		}
		my $sqlstr = qq{INSERT INTO USR ($columns ANMERK,SUBC) VALUES (
		$valstr\'KZAS400',-1)};
		if (exec_sql($sqlstr))  {
			++$errcnt;
		} else {
		   ++$okcnt;
		}		
	}
	$s = sprintf("Operation executed ok %d err %d",$okcnt,$errcnt);
    syserr($s);  
} else {
	if ($host eq "localhost") {
	   syserr ("Aufruf: importuser.pl update"); 
	} 
	## else: führt zu einem Fehler 500
}

print LOG "D,$datestr,$QUERY,$host,$browser\n";

sub trim {
	my $s = $_[0];
	$s =~ s/\s+$//;
	$s =~ s/'/''/g;
	return $s;
}

#################################################################################
# SQL ausführen
# Rückgabe 0 = ok
# Rückgabe != 0  --> Fehler
sub exec_sql {
	my $sqlstr = $_[0];
#	print LOG "$sqlstr\n";
#	return;
	my $sth = $dbh->prepare($sqlstr);
	if (defined $sth) {
		$sth->{'ChopBlanks'} =1;
		if (!$sth->execute()) {
			print LOG "D,exec_sql_log: SQLERR: $sqlstr -- " . $sth->errstr . "\n";
			return -1;
		} else {
			return 0; ## fehlerfrei
		}
	} else {
		print LOG "D,exec_sql_log: SQLERR Synatx: $sqlstr\n";
		return -1;
	} 
}	

#################################################################################
# Write Header
sub head {
	my $title = $_[0];
	print "Content-type: text/html\n\n";
	print "<HTML> \n <HEAD> \n <TITLE> $title </TITLE> \n </HEAD>\n"; 
	print "<BODY TEXT=\"#000080\" BGCOLOR=\"#FFFFEB\" VLINK=\"#800080\" ALINK=\"#0000FF\">\n";
}

###############################################################################
# Write System Error
sub syserr {
	$text= $_[0];
	if ($host ne "localhost") {
		&head("System Message",1);
		print "<H2>Message: <BR>$text <BR><BR></H2>\n";
		print "<HR></BODY></HTML>\n";
	} else {
		print "$text\n";	
	}
	print LOG "M,$datestr,$text,$host,$browser\n";
    exit(1);
}
##############################################################################
# Datenbank connecten
sub connectdb {
	if ( !defined $dbh ) {
		$dbh = DBI->connect( 'dbi:mysql:leovet','leovet-service','superbox');
		if ( !defined $dbh ) {
				syserr ("Cannot do \$dbh->connect: $DBI::errstr\n");
		}
	}
}