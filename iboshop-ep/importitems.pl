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


######### PARAMETER
@colnin = (bezeichnung,hersteller,herstellernr,profil,kbpreis,eknetto,warengruppe,warengruppenr,bestand,bildnummer);
#          0           1           2           3      4        5       6          7             8       9
@coln =   (PGID,ITEMID,DESCR,PRICE,IMG,ZTEXT,UST,ERG1,ERG2,LIST1,LIST2,TEMPL,DIMG,DETAIL,ERG3,ERG4,STAFM1,STAFP1,STAFM2,STAFP2,STAFM3,STAFP3,STAFM4,STAFP4);

$artikelprefix = "ipr-";
#Tabellenprefix zb. ASD_
$prefix = "";
#Subkatalog zur Anzeige
$subcat = 7;
$infile = "preisliste.csv";
$seitenoffset = 700000;
$seitenende   = 800000;
# erlaubte Warengruppen
@wgerlaubt =(11,21,2,16,29,28,3,9,12,14,15,24,37,19,10);

$detailtemplate = "shop/detail_reifen.html";
$verzeichnistemplate = "shop/reifenseite_verz.html";
$artikeltemplate =     "shop/reifenseite_prod.html";
####### Ende PARAMETER

# determine the actual time
($sec,$min,$hour,$mday,$mon,$year) = localtime(time); 
$mon = $mon + 1; $year += 1900;
$datestr = sprintf("%02d.%02d.%4d %02d:%02d.%02d",$mday,$mon,$year,$hour,$min,$sec);

###### open logfile #####################################################
# 
$importlog = 'import_log.txt';      ## logfile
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

if ($QUERY ne "update") {
	# datei lesen
    open(INFILE, "< $infile")
       ||  &syserr("23-6 $infile doesn't exist $!\n"); 
	while (<INFILE>) {
		my $values = ();
		(@values)=split("~",$_);
		my $i = 0;
		foreach $c (@colnin) {
			 push(@{$c},$values[$i]);
			 ++$i;
		}
	}
	close INFILE;

# 1. Zeile raus
	foreach $c (@colnin) {
			 shift(@{$c});
	}
	
	$impcount = 0;
	$count = 0;

	# Alte Artikel aus DB löschen
	exec_sql("DELETE FROM $prefix\ITEM WHERE ITEMID like '$artikelprefix%'");
	exec_sql("DELETE FROM $prefix\ISCAT WHERE ITEMID like '$artikelprefix%'");
	

	exec_sql("DELETE FROM $prefix\PAGE WHERE PGID >= $seitenoffset AND  PGID < $seitenende");
	exec_sql("DELETE FROM $prefix\PSCAT WHERE PGID >= $seitenoffset AND  PGID < $seitenende");


	%WarenGruppen = ();

	for($i = 0; $i <= $#{$colnin[0]}; ++$i) {
		my $valin = ();
		for ($k = 0; $k <= $#colnin; ++$k) {
			$valin[$k] = trim(${$colnin[$k]}[$i]);
		}
		++$count;
		++$WarenGruppen{$valin[7]};
		$WarenGruppenBez{$valin[7]} = $valin[6];

		my $found = 0;
		# ist warengruppe erlaubt ?
		foreach my $wg (@wgerlaubt) {
			if ($wg == int($valin[7])) {
				$found = 1;
			}
		}
		if ($found) {
			$found = 0;
			$breite  = "";	$hoehe  = ""; $type   = ""; $felge  = "";  $zusatz = ""; $tempo  = "";					
			$reifen = $valin[0];
			$reifen =~ /^(\d\d\d)\/(\d\d)(\w\w?)(\d\d\w?\w?)\s*(\d\d\d?)(\w)/;
			if (length($1)) {
				$breite  = $1;
				$hoehe  = $2;
				$type   = $3;
				$felge  = $4;
				$zusatz = $5;
				$tempo  = $6;					
				$found = 1;
			} else {
				$reifen =~ /^(\d\d\d)(\w\w?)(\d\d\w?\w?)\s*(\d\d\d?)(\w)/;
				if (length($1)) {
					$breite  = $1;
					$hoehe  = "";
					$type   = $2;
					$felge  = $3;
					$zusatz = $4;
					$tempo  = $5;					
					$found = 1;
				}
			}
			if ($found) {
#				print "$reifen: $breite $hoehe $type $felge $zusatz $tempo\n";
#				$valin[3] =~ s/[^\w|^\d]/_/g;
		
				$valin[3] =~ s/\s/_/g;
				++$WarenGruppenImp{$valin[7]};
        
				my $seite = $valin[7]*100 + $valin[2] + $seitenoffset;
				my $artikelnr = $artikelprefix . $valin[2] . "-" . $breite . "_" . $hoehe . 
				                                             "_" . $type . "_" . $felge . "_" . $zusatz .
				                                             "_" . $tempo . "-" . $valin[3] . "-" . $valin[7];
				                                             
				my $artikelbez = $valin[0] . " " . split(" ",$valin[1]);
				my $preis = $valin[4];
				my $image = "pimages/autoreifenshop/$valin[2]/$valin[9].jpg"; # Profilbild
				my $ergz1_hersteller = split(" ",$valin[1]);
				my $ergz2_wg = $valin[6]; # Warengruppe
				my $ergz3_suche = "aa_$breite bb_$hoehe cc_$type dd_$felge ee_$zusatz ff_$tempo";
				my $LBS = $valin[8];
				
				insert_item($impcount,$seite,$artikelnr,$artikebez,$preis,$image,$ergz1_hersteller,$ergz2_wg,$ergz3_suche,$LBS);
		
				$HerstellerSeite{$ergz1_hersteller} = $valin[2]; # Herstellercode
				$WarengruppenSeite{$ergz2_wg} = $valin[7]; # Warengruppencode
	
				++$impcount;
			}
		}
	}

	# Seiten anlegen
	#Vaterseite
	insert_page($i,$seitenoffset,0,"Reifen Shop","Reifen Shop",$verzeichnistemplate);

	# zuerst Warengruppen Seiten
	$i = 0;
	foreach my $w (keys(%WarengruppenSeite)) {
		my $seite = $seitenoffset + $WarengruppenSeite{$w} * 100;
		insert_page($i,$seite,$seitenoffset,$h,$h,$verzeichnistemplate);
		++$i;
	}
	# Herstellerseitren je Warengruppe
	foreach my $w (keys(%WarengruppenSeite)) {
		foreach my $h (keys(%HerstellerSeite)) {
			my $ppgid = $seitenoffset + $WarengruppenSeite{$w} * 100;
			my $seite = $seitenoffset + 100 * $WarengruppenSeite{$w} + $HerstellerSeite{$h}; 	
			insert_page ($i,$seite,$seitenoffset,$w,$w,$artikeltemplate);
			++$i;
		}
	}
	foreach $k (keys(%WarenGruppen)) {
		printf  "%5d %5d %5d %s\n", $k, $WarenGruppen{$k},$WarenGruppenImp{$k},$WarenGruppenBez{$k};
	} 
	printf "\n---\nGesamt: %05d Import: %05d \n",$count,$impcount;
} 

sub insert_item {
    my ($sid,$seite,$artikelnr,$artikebez,$preis,$image,$ergz1,$ergz2,$ergz3,$LBS) = @_;
	my $query = qq {
	INSERT INTO $prefix\ITEM (SID,PGID,ITEMID,DESCR,PRICE,IMG,ERG1,ERG2,TEMPL,ERG3,LBS) VALUES 
	($sid,$seite,'$artikelnr','$artikebez','$preis','$image','$ergz1','$ergz2','$detailtemplate','$ergz3','$LBS')
	};
	exec_sql($query);
	
	$query = qq {
	INSERT INTO $prefix\ISCAT (SCID,PGID,ITEMID,MODI) VALUES 
	($subcat,$seite,'$artikelnr',0)
	};
	exec_sql($query);
}


sub insert_page {
    my ($sid,$seite,$vaterseite,$beschreibung,$titel,$template) = @_;

	my $query = qq {
	INSERT INTO $prefix\PAGE (SID,PGID,PPGID,DESCR,TITLE,TEMPL) VALUES 
	($sid,$seite,$vaterseite,'$beschreibung','$titel','$template')
	};
	exec_sql($query);

	my $query = qq {
	INSERT INTO $prefix\PSCAT (SCID,PGID) VALUES ($subcat,$seite)
	};
	exec_sql($query);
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
