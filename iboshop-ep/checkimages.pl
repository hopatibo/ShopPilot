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

# determine the actual time
($sec,$min,$hour,$mday,$mon,$year) = localtime(time); 
$mon = $mon + 1; $year += 1900;
$datestr = sprintf("%02d.%02d.%4d %02d:%02d.%02d",$mday,$mon,$year,$hour,$min,$sec);

###### open logfile #####################################################
# 
$importlog = 'checkimages_log.txt';      ## logfile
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

print LOG "D,$datestr,$QUERY,$host,$browser\n";

connectdb();

$okcount =0;

@files = readfilenames("","");
foreach $f (@files) {
	my $path = $catalog_home  . "/". $file; 
	if (stat($path)) {
		++$okcount;
	} else {
		print "$path fehlt\n";
	}
}
printf("Artikel insgesamt: %d Fehlende Artikelbilder: $d\n",$#files,$#files - $okcount); 
exit(0);

sub readfilenames {
	my $table = $_[0];
	my $col = $_[1];
	my @files;   

	$sqlstr = qq {SELECT $t_col FROM $t_item};
 	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	if (!$sth->execute()) {print "sql_361: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	while ((@token) = $sth->fetchrow_array()) 
	{
		push(@files,$token[0]);
	}
	return @files;
}	
	
sub trim {
	my $s = $_[0];
	$s =~ s/\s+$//;
        $s =~ s/^"//;
	$s =~ s/"$//;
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
		$dbh = DBI->connect( 'dbi:mysql:db118769612:db416.1und1.de','dbo118769612','KRka2Z.4');
#		$dbh = DBI->connect( 'dbi:mysql:reifenshop','ahe','aheahe');
		if ( !defined $dbh ) {
				syserr ("Cannot do \$dbh->connect: $DBI::errstr\n");
		}
	}
}
