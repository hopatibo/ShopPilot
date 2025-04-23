#!/usr/bin/perl
#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ein Programm erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
#
#! 
#! Copyright (c)  1997,1998,1999 by Ingenieurbüro Ophüls, All rights reserved
#! http://www.bitwerk.net/ibo  ibo@bitwerk.net
#! Author: Hans Ophüls, Mönchengladbach, Germany
############  Revision History ##############################################

use DBI;
# Name der Tabellen
$t_iscat= "ISCAT";
$t_item = "ITEM";
$t_list = "LIST";
$t_merch= "MERCH";
$t_olist= "OLIST";
$t_page = "PAGE";
$t_pscat= "PSCAT";
$t_sitm = "SITM";
$t_usr	= "USR";
$t_sitscat="SITSCAT";
$t_merpay= "MERPAY";
$t_payadd= "PAYADD";
$t_udform= "UDFORM";
$t_orders= "ORDERS";
$t_usrdyn= "USRDYN";
$t_oitems= "OITEMS";
$t_adform= "ADFORM";

$item_sqlstr = qq {SELECT $t_item.PGID,$t_item.ITEMID,$t_item.DESCR,$t_item.PRICE,IMG,ZTEXT,UST,ERG1,ERG2,LIST1,LIST2,
			TEMPL,DIMG,DETAIL,ERG3,ERG4,STAFM1,STAFP1,STAFM2,STAFP2,STAFM3,STAFP3,STAFM4,STAFP4
 		    , ITEM.XSHIPPING, ITEM.ITEMTYPE};

$itemex_sqlstr = qq {SELECT $t_item.PGID, $t_item.ITEMID, $t_item.DESCR, $t_item.PRICE, $t_item.IMG, $t_item.ZTEXT, $t_item.UST, $t_item.ERG1, $t_item.ERG2, $t_item.LIST1, $t_item.LIST2, $t_item.TEMPL, $t_item.DIMG, $t_item.DETAIL, $t_item.ERG3, $t_item.ERG4, $t_item.STAFM1, $t_item.STAFP1, $t_item.STAFM2, $t_item.STAFP2, $t_item.STAFM3, $t_item.STAFP3, $t_item.STAFM4, $t_item.STAFP4
			, ITEM.XSHIPPING, ITEM.ITEMTYPE
			,$t_iscat.SCID, $t_iscat.MODI, $t_iscat.BESTNR, $t_iscat.PRICE, $t_iscat.STAFM1, $t_iscat.STAFP1, $t_iscat.STAFM2, $t_iscat.STAFP2, $t_iscat.STAFM3, $t_iscat.STAFP3, $t_iscat.STAFM4, $t_iscat.STAFP4
			, ISCAT.idescription, ISCAT.xdtemplate, ISCAT.xddescription};

$sitem_sqlstr = qq {SELECT $t_sitm.ITEMID,$t_sitm.MITEMID,$t_sitm.PRICE,$t_sitm.DESCR
 		    , SITM.ITEMTYPE};

$sitem_sqlstr_cart = qq {SELECT $t_sitm.ITEMID,$t_sitm.MITEMID,$t_sitm.PRICE,$t_sitm.DESCR,$t_item.DESCR
 		    , SITM.ITEMTYPE};


## nur für Schnellansicht
## readCatalogText ###########################################################
# Catalog format 
# <type>=[page|item|sitm|list]
# page;<pagenr>;<parent_pagenr>;<description>;<template>;<imagefile>;<title>;<icon>
# item;<pagenr>;<ittemid>;<descripton>;<price>;<imagefile>;<zusatz>;<steuersatz>;<ergaenzung1>;<ergaenzung2>;<detailtext>;<list1>;<list2>;
# list;<listid>;<description>   
sub readCatalogText	{
   @all = @catline;
   foreach $line (@all) {
	  $line  =~ s/[\x00-\x1f]//g; ## CR,LF TBAS entfernen 
      @token = split( /$FD/o, $line);
#	  printf LOG "1:%s 2:%s 3:%s 4:%s 5:%s 6:%s 7:%s 8:%s 9:%s 10:%s 11:%s 12:%s 13:%s\n",
#			$token[0],$token[1],$token[2],$token[3],$token[4],$token[5],
#			$token[6],$token[7],$token[8],$token[9],$token[10],$token[11],
#			$token[12];
	  if ($token[0] eq   "item") {
	     push(@ipagenr,int($token[1]));
	     push(@itemid,$token[2]);
	     push(@idescription,$token[3]);
		 push(@$ph_price,$token[4]);
		 ## Variable muß für push gefüllt werden
		 push(@iimage,$token[5]   || " ");
		 push(@ihdescription," "); ## dummy

		 push(@izusatz,$token[6]  || " ");
		 push(@ustsatz,$token[7]  || " ");
 		 push(@ergaenz1,$token[8] || " ");
		 push(@ergaenz2,$token[9] || " ");
		 if (length($token[10]) == 0) {push(@idtext,"-1");} ## Detailpos
		 else {push(@idtext,$token[10])}
		 push(@iliste1,$token[11] || " ");
		 push(@iliste2,$token[12] || " ");
# nur für Schnellansicht
	    if (!$called_by_cgi) {
			 $dtemplate = $token[13];
			 $dimage    = $token[14];
		}
		 push(@ergaenz3,$token[15] || " ");
		 push(@ergaenz4,$token[16] || " ");
		 push(@istafm1,$token[17] || " ");
		 push(@$ph_stafp1,$token[18] || " ");
		 push(@istafm2,$token[19] || " ");
		 push(@$ph_stafp2,$token[20] || " ");
		 push(@istafm3,$token[21] || " ");
		 push(@$ph_stafp3,$token[22] || " ");
		 push(@istafm4,$token[23] || " ");
		 push(@$ph_stafp4,$token[24] || " ");
	 } elsif ($token[0] eq "sitm") { ##Kennzeichen für sitem ist,dass z.B. iimage nicht existiert.
	     push(@itemid,$token[1]);
	     push(@ipagenr,$token[2]); ## Itemrefrenz
	     push(@$ph_price,$token[3]);
	     push(@idescription,$token[4]);
	 } elsif ($token[0] eq   "page") {
	     push(@ppagenr,int($token[1]));
	     push(@parent_pagenr,int($token[2]));
	     push(@pdescription,$token[3]);
	     push(@template,$token[4]);
		 push(@pimage,$token[5] || " ");
		 push(@ptitle,$token[6] || " ");
		 push(@picon,$token[7]  || " ");
	 } elsif ($token[0] eq   "list") {
		push(@llistid,$token[1]);
		push(@ldescription,$token[2]);
     }
   }
}


sub readUserText {
   my (@all,$ucnt);
   open(DATA, "< $usercat")
		   ||  &syserr("23-5 $usercat doesn't exist $!\n"); 
	   @all = <DATA>;
   close(DATA);

   foreach $line (@all) {
	  $line  =~ s/[\x00-\x1f]//g; ## CR,LF TBAS entfernen 
      @token = split( /$FD/o, $line);
      if ($token[0] eq   "user") {
		push(@u_anrede,$token[1] || " ");
		push(@u_vorname, $token[2] || " ");
		push(@u_name, $token[3] || " ");
		push(@u_firma, $token[4] || " ");
		push(@u_ort, $token[5] || " ");
		push(@u_PLZ, $token[6] || " ");
		push(@u_strasse, $token[7] || " ");
		push(@u_email, $token[8] || " ");
		push(@u_tel, $token[9] || " ");
		push(@u_fax, $token[10] || " ");
		push(@u_LKZ , $token[11] || " ");
		push(@u_login, $token[12] || " ");
		$LOGINS{$token[12]} = $ucnt;
		push(@u_passwd, $token[13] || " ");
		push(@u_rabatt, $token[14] || "1");
  		++$ucnt;
	  }
	}
}
## nur für Schnellansicht -- Ende



# testet, ob ein Artikel im Katalog vorhanden ist
# für Direkteingabe, liefert die gefundene ID zurück
# wird nichts gefunden ist der String leer
# ist bei MYSQL case insensitive
sub is_item_valid {
	my $itemid = $_[0];
	my $lbscol = $_[1]; ## Spalte Lagerbestand
	my $slbscol= $_[2]; ## Spalte Lagerbestand Var

	my $sqlstr;

## Leere Artikelnummer geht nicht
	if (length($itemid) == 0) {return "";}

	$itemid =~ s/:\d+//g;   ## Listbox Kennung entfernen

	my $subcatid  = get_subcat();
	my $ilbs ="";
	if (length($lbscol)) { $ilbs = ",$t_item.$lbscol "; }

	if ($subcatid >= 0) {
		$sqlstr = qq{SELECT $t_item.ITEMID $ilbs FROM $t_iscat, $t_item 
		WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_iscat.PGID = $t_item.PGID AND $t_iscat.SCID = $subcatid AND };
	} else {
		$sqlstr = qq{SELECT $t_item.ITEMID $ilbs FROM $t_item WHERE };
	}
	$sqlstr .= " ($t_item.ITEMID = \'$itemid\') ";
#	plog "$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$res  = $sth->execute();
	@token = $sth->fetchrow_array();
#	plog "-------------$res $token[0]\n";
	if (length($lbscol)) {
		if (($token[1] > 0) && (length($token[0]))) {return ($token[0]);}
	} else { 
		if (length($token[0])) {return ($token[0]);}
	}
#	if ($#token >= 0) {return 1;} ## gefunden

#	Varianten durchsuchen
	my $ilbs ="";
	if (length($slbscol)) { $ilbs = ",$t_sitm.$slbscol "; }

	if ($subcatid >= 0) {
		$sqlstr = qq{SELECT $t_sitm.ITEMID $ilbs FROM $t_sitscat, $t_sitm 
		WHERE $t_sitscat.ITEMID = $t_sitm.ITEMID  AND $t_sitscat.SCID = $subcatid AND };
	} else {
		$sqlstr = qq{SELECT $t_sitm.ITEMID $ilbs FROM $t_sitm WHERE };
	}
	$sqlstr .= " $t_sitm.ITEMID = \'$itemid\' ";
#	plog "$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$res  = $sth->execute();
	@token = $sth->fetchrow_array();
	if (length($slbscol)) {
		if (($token[1] > 0) && (length($token[0]))) {return ($token[0]);}
	} else { 
		if (length($token[0])) {return ($token[0]);}
	}
	return "";;
#	plog "$res $#token\n";
#    return ($#token + 1);
}

sub searchdb {
	my @s;
	my $selectpattern = $_[0];
	my $pvon= $_[1]; ## von Preisbereich
	my $pbis= $_[2]; ## bis
	$s[0] =$_[3]; ## erstes Suchwort
	$s[1] =$_[4]; ## zweites
	$s[2] =$_[5]; ## drittes
	$s[3] =$_[6]; ## viertes
	$s[4] =$_[7]; ## viertes
	$s[5] =$_[8]; ## viertes
	$s[6] =$_[9]; ## viertes
	$s[7] =$_[10]; ## viertes
	my $templ = $_[11]; ## optional template
	my $bufname = $_[12]; ## optional Buffername
	my $crossmode = $_[13]; ## Suche mit "oder"
		 
#	plog "@_\n";

	my $subcatid  = get_subcat();
	read_pages($subcatid); ## Seiten für __catalog__ lesen

	my @names = qw{ITEMID DESCR ERG1 ERG2 ZTEXT DETAIL ERG3 ERG4};
	my @flag;
#	plog "search:$selectpattern|$pvon|$pbis|$s[0]|$s[1]|$s[2]|\n"; 
	
	my $i=0; my $foundi=0; my $x;	my $k = 0;
	for($i=0; $i < length($selectpattern) && ($k <= 7) ;++$i) {
		$flag[$i] = substr($selectpattern,$i,1);
		if ($flag[$i]) {++$k;} 
	}

	## Alle Seiten lesen, um nur Artikel auf vorhandenen Seiten anzuzeigen
	if ($subcatid >= 0) { ## bei Subcatalog
	$sqlstr= qq {SELECT $t_page.PGID, PPGID
	FROM $t_page, $t_pscat
	WHERE $t_page.PGID = $t_pscat.PGID AND  $t_pscat.SCID = $subcatid};
	} else {
	    $sqlstr="SELECT PGID, PPGID FROM $t_page";
	}
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$sth->execute();
	while ((@token) = $sth->fetchrow_array()) {$PARENTPAGE{int($token[0])} = int($token[1]);}

	if (length($s[0]) > 1) { ## 1 oder kein Zeichen nicht zulässig
		if ($subcatid >= 0) {
			$sqlstr = $itemex_sqlstr . qq { FROM $t_iscat, $t_item 
			WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_iscat.PGID = $t_item.PGID AND $t_iscat.SCID = $subcatid AND };
		} else {
			$sqlstr = $item_sqlstr . qq{ FROM $t_item WHERE };
		}
		my $cond;
		if ($crossmode) {
			$cond = " (";
			my @w = split(/,/,$s[0]);
			my $e = 0; my $k = 0;	
			foreach my $f (@flag) {
				if ($f) {
					for (my $l=0; $l <= $#w; ++$l) {
						if ($e) { $cond .= " OR $t_item.$names[$k] = '$w[$l]' "; }
						else    { $cond .= " $t_item.$names[$k] = '$w[$l]' "; }
						++$e;
					}
				}
				++$k;
			}
			$cond .= ") ";
		} else {			
			$cond = " (";
			for (my $l=0; $l < 8; ++$l) {
				if (length($s[$l]) > 1) {
   					if (($l > 0) && ($l < 8)) {$cond .= ") AND (";}
					my $e = 0; my $k = 0;	
					foreach my $f (@flag) {
						if ($f) {
							if ($e) { $cond .= " OR $t_item.$names[$k] LIKE '%$s[$l]%' "; }
							else    { $cond .= " $t_item.$names[$k] LIKE '%$s[$l]%' "; }
							++$e;
						}
						++$k;
					}
				}
			}		
			$cond .= ") ";
			if (length($pvon) || length($pbis)) { 
				$cond .= " AND (INT($t_item.PRICE) BETWEEN $pvon AND $pbis)";
				$pvon = $pvon || 0;
				$pbis = $pbis || 999999999;
			}
		}
		$sqlstr .= $cond;
#		plog "zzz $sqlstr\n";
		$sth=$dbh->prepare($sqlstr);
		$sth->{'ChopBlanks'} =1;
		$sth->{'LongReadLen'} = 4096; 
		my $res = $sth->execute();
#		plog "D, $res \n";
		%MITEMID = (); ## sorgt für eindeutige Artikel
		while (@token = $sth->fetchrow_array()) {
			my $found;  ## nur Artikel die auf vorhandenen Seiten stehen
			my $nr = $token[0];
			while (1) {
				if (defined $PARENTPAGE{$nr}) {$nr = $PARENTPAGE{$nr};}
				else {$found=0;last;}
				if (($nr==0) || ($nr==-1)) {$found=1; last;}
			}
			if ($found) {push_item(); ++$foundi;}
		}
	}
# alle Listen lesen
	readList();

####### Artikelnummersuche in Varianten
	if ((length($s[0]) > 1) && ($flag[0] > 0)) { 
	# 1 oder kein Zeichen nicht zulässig und Artiklenrsuche
		if ($subcatid >= 0) { ## bei Subcatalog
			$sqlstr = qq {$itemex_sqlstr
			FROM $t_item, $t_iscat, $t_sitm WHERE (
								  $t_sitm.ITEMID LIKE '%$s[0]%'
								  AND $t_iscat.ITEMID  =  $t_item.ITEMID
								  AND $t_sitm.MITEMID = $t_iscat.ITEMID )
			};
		}
		else {
			$sqlstr = qq {$item_sqlstr
						FROM $t_item, $t_sitm WHERE (
						$t_sitm.ITEMID LIKE '%$s[0]%'
						AND $t_sitm.MITEMID = $t_item.ITEMID )
			};
		}
#		plog "D, $sqlstr \n";
		$sth=$dbh->prepare($sqlstr);
		$sth->{'ChopBlanks'} =1;
		$sth->{'LongReadLen'} = 4096; 
		my $res = $sth->execute();
#		plog "D, $res \n";
		while (@token = $sth->fetchrow_array()) {
			my $found;  ## nur Artikel die auf vorhandenen Seiten stehen
			my $nr = $token[0];
#			plog "D, $nr \n";
			while (1) {
				if (defined $PARENTPAGE{$nr}) {$nr = $PARENTPAGE{$nr};}
				else {$found=0; last;}
				if (($nr==0) || ($nr==-1)) {$found=1; last;}
			}
			if ($found) {push_item(); ++$foundi;}
		}
	}
#

	$pindex = 0;
	foreach $p (@ipagenr) {push(@page_items,$pindex); ++$pindex;}

#######	Varianten ermitteln
	$y_sql ="";
	foreach $i (@itemid) {
				$y_sql .="\'$i\',"; ## für SQL Abfrage
	}
	$y_sql=substr($y_sql,0,length($y_sql) - 1); ## Komma weg
	if (length($y_sql)) {
		if ($subcatid >= 0) { # für Subkatalog
			$sqlstr = $sitem_sqlstr .
						  qq { ,$t_iscat.MODI,$t_sitscat.PRICE
						  FROM $t_sitm, $t_iscat, $t_sitscat WHERE $t_sitm.MITEMID IN ($y_sql)
						  AND $t_sitm.ITEMID  =  $t_sitscat.ITEMID
						  AND $t_sitm.MITEMID = $t_iscat.ITEMID 
						  AND $t_sitscat.SCID = $subcatid AND $t_iscat.SCID = $subcatid
						  ORDER BY $t_sitm.SID};
		} else {
				$sqlstr = $sitem_sqlstr	.	
						  qq{ FROM $t_sitm, $t_item WHERE $t_sitm.MITEMID IN ($y_sql)
						  AND $t_sitm.MITEMID = $t_item.ITEMID 
						  ORDER BY $t_sitm.SID};
		}
#		plog "----$sqlstr | $y_sql\n";
		$sth=$dbh->prepare($sqlstr);
		$sth->{'ChopBlanks'} =1;
		$sth->execute();
		%VITEMID=(); ## test der Eindeutigkeit
		while (@token = $sth->fetchrow_array()) {
			push_vitem();
		}
	}
    buildProduktArray();

	get_cart();
	if ($subcatid >= 0) { # für Subkatalog
	  $sqlstr = qq {SELECT PGID FROM $t_pscat WHERE PGID=3 AND SCID=$subcatid};
	} else {
	  $sqlstr = qq {SELECT PGID FROM $t_page WHERE PGID=3};
	}
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$sth->{'LongReadLen'} = 4096; 
	$sth->execute();
	# ist Seite 3 vorhanden
	while (@token = $sth->fetchrow_array()) { 
		$login_eingang =1;
	}
	#   Login-Eingangsseite vorhanden ?
#	plog "xxxx",$login_eingang,">>",$userid,"\n";
	if ($login_eingang > 0) {
		if (length($userid) < 1) { ## Cookie
			get_cart();
			if (length($userid) < 1) { 	# userid im wk ?
				##Login-Eingang erzeugen
				show(3);
				return;  
			}
		}
	} 

	#Suchaufruf für Rückkehr eintragen  nur bei normaler Suche
	if (!length($bufname)) {
		$pgid = "search" . $RAWF{'suchbegriff'} . ":" . $FORM{'suchkategorie'};
	}
	if ($foundi==0) {
	   if (!length($bufname)) {
		  &createShopPage($catalog_home .  "/" . $pimage[$PGIDS_PAGEINDEX{7}],$bufname);
	   } ## Buffer bleib leer
	} else {
		if (!length($templ)) {$templ = $template[$PGIDS_PAGEINDEX{7}];}
		&createShopPage($catalog_home .  "/" . $templ,1,$bufname); ## Kennzeichen für Suchen
	}
	if (!length($bufname)) { ## nur bei normaler Suche
		$sstring = "$s[0] $s[1] $s[2] $s[4]";
		$sstring =~ tr/,/./; ## Feldtrenner raus
		printf LOG "S,%s,%s,%d,%s,%d,%s,%d,%s\n",$args[0],$sstring,$foundi,$host,$acttime,$browser,$h_id,$my_kundennr;
	}
}

# Aufruf über UserID per Cookie
sub isuserallowed {
	my $found = readUser($_[0]);
	if ($NOCOOKIE[0]) {return 0;}
	else {return $found;}
}

sub readUser {

    my $userid = $_[0];  #UserID
	my $mail   = $_[1];  #EMail
	my $kdnr   = $_[2];  #Kundennr
 	my $sqlstr;
	my $ucnt = 0;

	@u_anrede = ();@u_vorname = (); @u_name = ();@u_firma = ();@u_ort = ();@u_PLZ = ();
	@u_strasse = ();@u_email = ();@u_tel = ();@u_fax = ();@u_LKZ  = ();@u_login = ();
	@u_passwd = ();@u_rabatt = ();@u_haendlerid = ();@u_subcatid = ();@u_kundennr = ();
	@u_pfaktor = ();
	foreach $i (@extusername) {@$i = ();}


	## User finden
	if ($userid || $mail || $kdnr) {
		my $whereclause;
		if ($userid) {$whereclause = "LOGIN = '$userid'";}
		if ($mail) {$whereclause = "EMAIL = '$mail'";}
		if ($kdnr) {$whereclause = "KUNDENNR = '$kdnr'";}
		$sqlstr = qq { SELECT
			  ANREDE,VORNAME,NAME,FIRMA,ORT,PLZ,STRASSE,EMAIL,
			  TEL,FAX,LKZ,LOGIN,PASSWORD,RABATT,HAENDLERID,SUBC,KUNDENNR,PFAKTOR
			  , USR.ZAHLUNGSART, USR.LIEFERZONE, USR.LVORNAME, USR.LNAME, USR.LSTRASSE, USR.LORT, USR.LPLZ, USR.LLKZ, USR.NOCOOKIE, USR.NOFAVORDER, USR.XCSTORE, USR.XCCLEAR
			  FROM $t_usr WHERE $whereclause };
#		plog "readuser: $sqlstr\n";
		$sth=$dbh->prepare($sqlstr);
		$sth->{'ChopBlanks'} =1;
		$sth->execute();
		while ((@token) = $sth->fetchrow_array()) {
			push(@u_anrede,$token[0]);
			push(@u_vorname, $token[1]);
			push(@u_name, $token[2]);
			push(@u_firma, $token[3]);
			push(@u_ort, $token[4]);
			push(@u_PLZ, $token[5]);
			push(@u_strasse, $token[6]);
			push(@u_email, $token[7]);
			push(@u_tel, $token[8]);
			push(@u_fax, $token[9]);
			push(@u_LKZ , $token[10]);
			push(@u_login, $token[11]);
			$LOGINS{$token[11]} = $ucnt;
			push(@u_passwd, $token[12]);
			push(@u_rabatt, $token[13]);
			push(@u_haendlerid,$token[14]);
			push(@u_subcatid,$token[15]);
			push(@u_kundennr,$token[16]);
			push(@u_pfaktor,$token[17]);
			my $c = 18;
			foreach $i (@extusername) {
				push(@$i,$token[$c]);
#				plog "readuser($i):$token[$c]\n";
				++$c;
			}
  			++$ucnt;
#	  plog "0: $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|";
#	  plog "8 $token[8]$token[9]|$token[10]|$token[11]|$token[12]|$token[13]|$token[14]|$token[15]|$token[16]|";
#	  plog "17: $token[17]|$token[18]|$token[19]|$token[20]\n";
		}
	}
	return $ucnt;	
}

# gibt die letzte für einen User abgespeicherte SessionID zurück
# Falls nicht vorhanden, wird ein Leerstring zuürckgegeben
sub readUsrDyn {
	my $userid = $_[0];
	## Achtung Kundennr ist hier die userid, Also der login-Name.
	my $sqlstr = qq {SELECT SESSIONID FROM $t_usrdyn WHERE KUNDENNR = '$userid'};
#	plog "$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$res  = $sth->execute();
	@token = $sth->fetchrow_array();
#	plog "-------------$res $token[0]\n";
	return ($token[0]);
}


# Trägt neue SessionID ein
sub setUsrDyn {
	my $userid = $_[0];
	my $key    = $_[1];
	my $update = $_[2]; # Neuanlegen oder Update
	## Achtung Kundennr ist hier die userid, Also der login-Name.


	my $sqlstr;
	if ($update) {
		$sqlstr = qq{UPDATE $t_usrdyn SET SESSIONID = '$key'  WHERE KUNDENNR = '$userid'};
	} else {
		$sqlstr = qq{INSERT INTO $t_usrdyn (KUNDENNR,SESSIONID) 
		              VALUES ('$userid','$key')};
	}
#	plog "$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$res  = $sth->execute();
}



sub readHaendler {
    my $haendlerid = $_[0]; #HaendlerID
 	my $sqlstr;
	my $haendlerfound;
	## Haendler finden
	my $select = qq {SELECT  EMAIL, EMAILREPLY, MERCH_ACK,
				ID, CUST_ACK, LOGO, NAME , URL, ZUSTATZ,CSUBJ,MSUBJ,STANDARD,SUBC,
				IMPRESSUM, IMPDATEI,
				RIANZ ,  RSATZ, RTEXT , RAB ,
				VKIANZ , VKBET ,VKTEXT ,VKBIS ,
				MKIANZ , MKBET , MKTEXT , MKBIS ,
				ZKIANZ , BDVORL , USTINAZ , NETTO,
				EMAIL2, MERCH_ACK2, FORMEMAIL, DEFUSER
				FROM $t_merch };

	if (length($haendlerid)) {				
		$sqlstr = $select . "WHERE ID = '$haendlerid'";
		$sth=$dbh->prepare($sqlstr);
		$sth->{'ChopBlanks'} =1;
		$sth->execute();
		while ((@token) = $sth->fetchrow_array()) {
			set_haendler();
			$haendlerfound = 1;
		}
	}
	if ((!$haendlerfound) || (!length($haendlerid)) )  { ## defaulthaendler nehmen
		$sqlstr = $select . "WHERE STANDARD = '1'";
		$sth=$dbh->prepare($sqlstr);
		$sth->{'ChopBlanks'} =1;
		$sth->execute();
		while ((@token) = $sth->fetchrow_array()) {
			set_haendler();
#		 plog " readhaendler 0: $h_subcatid \n";
		}
	}
}

sub set_haendler {
		$h_email =$token[0];
		$h_emailreply =$token[1];
		$h_merch_ack = $token[2];
		$h_id = $token[3];
		$h_cust_ack = $token[4];
		$h_logo = $token[5];
		$h_name = $token[6];
		$h_url = $token[7];
		$h_zusatz =$token[8];
		$h_csubj =$token[9];
		$h_msubj =$token[10];
		$h_standard = $token[11];
		$h_subcatid = $token[12];
		$h_impressum = $token[13];
		$h_impdatei  = $token[14];
		$h_rabatt_immer_anz = $token[15];
		$h_RabattSatz = $token[16];
		$h_RabattText = $token[17];
		$h_RabattAb   = $token[18];
		$h_versandk_immer_anz = $token[19];
		$h_VersandKBetrag = $token[20];
		$h_VersandKText   = $token[21];
		$h_VersandKBis    = $token[22];
		$h_minderk_immer_anz = $token[23];
		$h_MinderKBetrag     = $token[24];
		$h_MinderKText = $token[25];
		$h_MinderKBis  = $token[26];
		$h_zahlungsk_immer_anz = $token[27];
		$h_bestelldaten_vorl   = $token[28];
		$h_ust_immer_anz    = $token[29];
		$h_ust_netto_preise =  $token[30];
		$h_email2 = $token[31];
		$h_merch_ack2 = $token[32];
		$h_formemail = $token[33];
		$h_defaultuser = $token[34];

#		 plog "0: $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|\n";
#		 plog "0: $token[8]|$token[9]|$token[10]|$token[11]|$token[12]|$token[13]|$token[14]|$token[15]|\n";
}


# Seiten in globale Felder einlesen
sub read_pages {
    my $subcatid =$_[0];
	# schon mal eingelesen ?
	if ($#ppagenr >=0) {return;}
	if ($subcatid >= 0) { # bei Subcatalog
	$sqlstr= qq {SELECT $t_page.PGID, PPGID, $t_page.DESCR, $t_page.TEMPL, IMG, $t_page.TITLE, ICON,
	$t_pscat.TEMPL, $t_pscat.TITLE, $t_pscat.DESCR 
	FROM $t_page, $t_pscat
	WHERE $t_page.PGID = $t_pscat.PGID AND  $t_pscat.SCID = $subcatid ORDER BY SID,$t_page.PGID};
	} else {
	    $sqlstr="SELECT PGID, PPGID, DESCR, TEMPL, IMG, TITLE, ICON FROM $t_page ORDER BY SID,PGID";
	}
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$sth->execute();
#	plog "D,SQL: $sqlstr\n";
	while ((@token) = $sth->fetchrow_array()) {
		 push(@ppagenr,int($token[0]));
		 push(@parent_pagenr,int($token[1]));
		 push(@pdescription,$token[2]);
		 push(@template,$token[3]);
		 push(@pimage,$token[4] || " ");
		 push(@ptitle,$token[5] || " ");
		 push(@picon,$token[6]  || " ");
# Vorlage aus Subkatalog
	     if ($token[7]) {pop(@template);push(@template,$token[7]);}
	     if ($token[8]) {pop(@ptitle);push(@ptitle,$token[8]);}
	     if ($token[0]< 10) { # für WK, Meldungen etc.
			if ($token[9]) {pop(@pimage);push(@pimage,$token[9]);}
		} else {			
			if ($token[9]) {pop(@pdescription);push(@pdescription,$token[9]);}
		}
# plog "D,0: $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|$token[8]|$token[9]|\n";
	}
}



## myreadCatalog ###########################################################
sub myreadCatalog	{

    my $pgid = $_[0]; ##Seite
    my $itid = $_[1]; ##Artikel Aufzählung 
	my $mode = $_[2]; ##0 = Seite lesen, 1 = Detail-Seite lesen 2 = Warenkorblesen
	my $sqlstr;
	my @tocken;

	# für Schnellansicht
    if (!$called_by_cgi) {readCatalogText(); buildProduktArray(); return;}

	# Subcatalog bestimmen
	my $subcatid = get_subcat();

	my $tpgid = $pgid;
#	plog "D, my_read_catalog: h_subcatid $h_subcatid ,my_subcatid $my_subcatid, subcatid $subcatid \n";
	## Alle Seiten lesen
	read_pages($subcatid);

#	plog "INPUT: $itid \n";

	if (($mode >= 0) && ($#llistid < 0)){
# alle Listen lesen
		readList();
	}

	# Für Warenkorb
	if ($mode==2) {
		if (length($itid)) {
			#Varianten einlesen
			if ($subcatid >= 0) { # für Subkatalog
				$sqlstr = $sitem_sqlstr_cart .
						  qq { ,$t_iscat.MODI,$t_sitscat.PRICE
						  FROM $t_sitm, $t_iscat, $t_sitscat, $t_item WHERE $t_sitm.ITEMID IN ($itid)
						  AND $t_sitm.ITEMID  =  $t_sitscat.ITEMID
						  AND $t_sitm.MITEMID = $t_iscat.ITEMID 
						  AND $t_sitscat.SCID = $subcatid AND $t_iscat.SCID = $subcatid
						  AND $t_item.ITEMID = $t_sitm.MITEMID
						  ORDER BY $t_sitm.SID};
			} else {
				$sqlstr = $sitem_sqlstr_cart .	
						  qq{ FROM $t_sitm, $t_item 
						  WHERE $t_sitm.ITEMID IN ($itid) 
						  AND $t_item.ITEMID = $t_sitm.MITEMID
						  ORDER BY $t_sitm.SID};
			}
			$sth=$dbh->prepare($sqlstr);
			$sth->{'ChopBlanks'} =1;
#			plog "----$sqlstr \n";
			$sth->execute();
			%VITEMID=(); ## test der Eindeutigkeit
			while (@token = $sth->fetchrow_array()) {
				push_vitem(1);
			}
		}
		
		if ($#zahlungstext < 0) { #falls noch nicht eingelesen
			# Zahlungssystem 0 noch nicht gewählt
			push(@zahlungssystem,"0");
			push(@zahlungstext,"");
			push(@zahlungstemplates,"");
			push(@mailtemplates,"");
			push(@zahlungskosten,"");
			push(@zahlungskostenbis,0);
			push(@zahlungsprozent,0);
			push(@zahlungssystemid,-1);

			# Zahlungssysteme lesen
			$sqlstr =   qq{ SELECT ZSCODE,NAME,FORM,CUSTACK,PRICE,PRICELIMIT,PRICEAD,PAYID,LANG
							FROM $t_payadd,$t_merpay WHERE PID=PAYID AND MID = '$h_id' ORDER BY SID};
			$sth=$dbh->prepare($sqlstr);
			$sth->{'ChopBlanks'} =1;
	#		plog "----$sqlstr \n";
			$sth->execute();
			my $i;
			while (@token = $sth->fetchrow_array()) {
# nur Zahlungsarten der Sprache des Sukatalogs berücksichtigen oder Zahlungsarten mit
# Sprache universell (-1)				
				if (($token[8] == $lng) || ($token[8] == -1)) {
					++$i;
					push(@zahlungssystem,$token[0]);
					push(@zahlungstext,$token[1]);
					push(@zahlungstemplates,$token[2]);
					push(@mailtemplates,$token[3]);
					push(@zahlungskosten,$token[4]);
					push(@zahlungskostenbis,$token[5]);
					push(@zahlungsprozent,$token[6]);
					push(@zahlungssystemid,$token[7]);
					## Vorher muss der Warenkorb eingelesen sein
					if ($token[7] == $gzahlungsart_selected) {
						$gzahlungsart_index = $i; 
					}
				}				
			}	
		}
	}
	## Artikel lesen
	if (length($pgid)) { # für eine Seite
		# prüfen, ob im Zeitbereich
		my $zeitbereich;
		my ($foundstart,$foundstop);
		foreach $i (@extitemname) {
			if ($i eq "STARTPUB") { $foundstart = 1;}
			if ($i eq "STOPPUB")  { $foundstop = 1;}
		}
		if ($foundstop && $foundstart) {
			$zeitbereich .= qq{AND (STARTPUB < $acttime)
			AND ( 
			((STARTPUB - STOPPUB) <= 0) AND (STOPPUB > $acttime OR STOPPUB = 0)
			OR (((STARTPUB - STOPPUB) > 0) AND (STOPPUB < $acttime)) ) };
		}
		if ($subcatid >= 0) { # für Subkatalog
			$sqlstr=$itemex_sqlstr . qq { FROM $t_iscat, $t_item
			WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_iscat.PGID = $t_item.PGID
			AND $t_item.PGID=$pgid AND SCID = $subcatid  $zeitbereich ORDER BY $t_item.SID};
		} else { # für Standardkatalog
			$sqlstr=$item_sqlstr . qq { FROM $t_item WHERE 
			(PGID = $pgid) $zeitbereich ORDER BY SID};
		}
	}
	if (length($itid)) {  # für einen oder mehrere Artikel (Warenkorb) , oder Detail
		$y_sql ="";
		if ($mode == 2) { # auch Hauptartikel zu Varianten
				for $p (@ipagenr) { ## Itemreferenz = @ipagenr
				$y_sql.="\'$p\',";} ## für SQL Abfrage
				$y_sql=substr($y_sql,0,length($y_sql) - 1);
		} 
		if (length($y_sql)) {$y_sql=$itid .','.$y_sql;}
		else {$y_sql=$itid;}

		if ($subcatid >= 0) { # für Subkatalog
			$sqlstr=$itemex_sqlstr . qq { FROM $t_iscat, $t_item
			WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_item.ITEMID IN ($y_sql) AND SCID = $subcatid ORDER BY $t_item.SID};
		} else {
			$sqlstr=$item_sqlstr . qq { FROM $t_item WHERE ITEMID IN ($y_sql) ORDER BY SID};
		}
	}
    if (length($pgid) || length($itid)) { ## Artikelabfrage
#		plog "-----$sqlstr \n";
		$sth=$dbh->prepare($sqlstr);
		$sth->{'ChopBlanks'} =1;
		$sth->{'LongReadLen'} = 8192; 
		my $res = $sth->execute();
#		plog "D, $res \n";
		%MITEMID = (); ## sorgt für eindeutige Artikel
		while (@token = $sth->fetchrow_array()) {
			push_item(0,($mode==2) || ($mode==1)); ##Sonderbehandlung Gutscheine
		}
	}
	# Subartikel finden zu Artikeln 
	if ((($mode >= 0) && ($mode < 2))){
		if (($mode == 0) && ($#itemid >= 0)) { # Seitenabfrage mit Artiklen
			$y_sql ="";
			foreach $i (@itemid) {
				$y_sql .="\'$i\',"; ## für SQL Abfrage
			}
			$y_sql=substr($y_sql,0,length($y_sql) - 1); } ## Komma weg
		elsif ($mode==1) {  # Detailabfrage
			$y_sql = $itid;
		}
		if (length($y_sql)) {
			if ($subcatid >= 0) { # für Subkatalog
				$sqlstr = $sitem_sqlstr .
						  qq { ,$t_iscat.MODI,$t_sitscat.PRICE
						  FROM $t_sitm, $t_iscat, $t_sitscat WHERE $t_sitm.MITEMID IN ($y_sql)
						  AND $t_sitm.ITEMID  =  $t_sitscat.ITEMID
						  AND $t_sitm.MITEMID = $t_iscat.ITEMID 
						  AND $t_sitscat.SCID = $subcatid AND $t_iscat.SCID = $subcatid
						  ORDER BY $t_sitm.SID};
			} else {
				$sqlstr = $sitem_sqlstr	.	
						  qq{ FROM $t_sitm, $t_item WHERE $t_sitm.MITEMID IN ($y_sql)
						  AND $t_sitm.MITEMID = $t_item.ITEMID
						  ORDER BY $t_sitm.SID}; 
			}
#			plog "----$sqlstr | $y_sql\n";
			$sth=$dbh->prepare($sqlstr);
			$sth->{'ChopBlanks'} =1;
			$sth->execute();
			%VITEMID=(); ## test der Eindeutigkeit
			while (@token = $sth->fetchrow_array()) {
				push_vitem();
			}
		}
	}
    buildProduktArray();
}

## deleteOrder #################################################################
# löscht Favorit aus der Orderlist
sub deleteOrder {
	my $o_usernr = $_[0]; ## Kundennr
	# ist es ein angemeldeter Benutzer ?
	if (length($o_usernr) == 0) {return;}
	my $o_item   = $_[1];
	my $sqlstr = qq {DELETE FROM $t_olist WHERE ITEMID = '$o_item' AND KUNDENNR = '$o_usernr'};
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$rv = $sth->execute();
}

## logOrder #################################################################
# schreibt  Order nach ORDERS
sub logOrder {
	my $o_usernr = $_[0]; ## Kundennr
	my $o_merch  = $_[1];
	my $o_scat   = $_[2]; ## subkatalog
	my $session	 = $_[3];
    my $t = $acttime;

	my $sqlstr = "";
	# LOCK TABLE; nur bei MySQL
	if ("ACCESS" eq "MySQL") {
		$sqlstr = qq[LOCK TABLES $t_orders WRITE];
		$sth=$dbh->prepare($sqlstr);
		$rv = $sth->execute();
	}
	
	# Höchste Ordernr auslesen und inc
	$sqlstr = qq[SELECT MAX(ORDERNR) FROM $t_orders];
	$sth=$dbh->prepare($sqlstr);
	$rv = $sth->execute();
	@token = $sth->fetchrow_array();
	my $max = $token[0] + 1;

	if ($max < "10000.000000") { $max = "10000.000000";}
	
	# Neuen Datensatz eintragen
	$sqlstr = qq {INSERT INTO $t_orders (KUNDENNR, MERCHID, SCID, OTIME, SESSIONID, STATUS, ORDERNR)
	VALUES ('$o_usernr','$o_merch',$o_scat,$t,'$session',1,$max)};
	$sth=$dbh->prepare($sqlstr);
#plog "***********:1 $sqlstr \n";
	$sth->{'ChopBlanks'} =1;
	$rv = $sth->execute();	
		
	# UNLOCK Table; nur bei MySQL
	if ("ACCESS" eq "MySQL") {
		$sqlstr = qq[UNLOCK TABLES];
		$sth=$dbh->prepare($sqlstr);
		$rv = $sth->execute();
	}

	# Neue Ordernr zurückgeben für Eintragung in OITEMS
	return $max;
}

## logOrderItem #################################################################
# schreibt  Order nach ORDERITEM
sub logOrderItem {
	my $o_item   = $_[0];
	my $session	 = $_[1];
	my $count    = $_[2];
	my $price    = $_[3] * 100; ## wg INT
	my $orderIndex = $_[4];
    my $t = $acttime;

	# Listboxen mit Eigenschaften
	my ($item,$il1,$il2) = split(":",$o_item);
	if (length($il1) == 0) {$il1 = -1;}
	if (length($il2) == 0) {$il2 = -1;}
	
	my $sqlstr = qq {INSERT INTO $t_oitems (ITEMID,ITEMLIST1,ITEMLIST2,
	COUNT, PRICE, OTIME, SESSIONID, STATUS, ORDERNR)
	VALUES ('$item',$il1,$il2,$count,$price,$t,'$session',1,$orderIndex)};
	$sth=$dbh->prepare($sqlstr);
	plog "2 $sqlstr \n";
	$sth->{'ChopBlanks'} =1;
	$rv = $sth->execute();
}

## writeOrder #################################################################
# schreibt Favorit in die Olist
sub writeOrder {
	my $o_usernr = $_[0]; ## Kundennr
	# ist es ein angemeldeter Benutzer ?
	if (length($o_usernr) == 0) {return;}
	my $o_item   = $_[1];
	my $o_merch  = $_[2];
	my $o_scat   = $_[3]; # # subkatalog
	my $session	 = $_[4];
    my $t = $acttime;

## zuerst in OLIST fethalten
	my $sqlstr = qq {INSERT INTO $t_olist (KUNDENNR, ITEMID, MERCHID, SCID, OTIME)
	VALUES ('$o_usernr','$o_item','$o_merch',$o_scat,$t)};
	$sth=$dbh->prepare($sqlstr);
#	plog "1 sqlstr \n";
	$sth->{'ChopBlanks'} =1;
	$rv = $sth->execute();
	if (!$rv) { # schon vorhanden Zeit aktualisieren
		my $sqlstr = qq {UPDATE $t_olist SET OTIME = $t, SCID= $o_scat, MERCHID = '$o_merch'
		WHERE ITEMID = '$o_item' AND KUNDENNR = '$o_usernr'};
		$sth=$dbh->prepare($sqlstr);
#		plog "2 sqlstr \n";
		$sth->{'ChopBlanks'} =1;
		$rv = $sth->execute();
	}
}


## readOrder #################################################################
# liest Bestellung für einen Kunden
sub readOrder {
	# nur für Subkataloge
	my $o_usernr = $_[0]; ## Kundennr

	# Subcatalog bestimmen
	my $subcatid = get_subcat();

#	plog "subcatid $subcatid $o_usernr\n";


	## Immer alle Seiten lesen (Weil Beschreibung von Seite 5 gebraucht wird)
	if ($subcatid >= 0) { # bei Subcatalog
		$sqlstr= qq {SELECT $t_page.PGID, PPGID, DESCR, $t_page.TEMPL, IMG, TITLE, ICON, $t_pscat.TEMPL
		FROM $t_page, $t_pscat
		WHERE $t_page.PGID = $t_pscat.PGID AND  $t_pscat.SCID = $subcatid ORDER BY SID,$t_page.PGID};
	} else {
	    $sqlstr="SELECT PGID, PPGID, DESCR, TEMPL, IMG, TITLE, ICON FROM $t_page ORDER BY SID,PGID";
	}
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$sth->execute();
	while ((@token) = $sth->fetchrow_array()) {
	     push(@ppagenr,int($token[0]));
	     push(@parent_pagenr,int($token[1]));
	     push(@pdescription,$token[2]);
	     push(@template,$token[3]);
		 push(@pimage,$token[4] || " ");
		 push(@ptitle,$token[5] || " ");
		 push(@picon,$token[6]  || " ");
	     if ($token[7]) {pop(@template);push(@template,$token[7]);}
#		 plog "0: $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|";
	}

	# nur für eingeloggte Benutzer
	if (length($o_usernr) == 0) {return 0;}


	if ($subcatid >= 0) { ## für Subkatalog
		$sqlstr = qq { $itemex_sqlstr
		FROM $t_olist, $t_item, $t_iscat 
		WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_olist.ITEMID = $t_item.ITEMID AND
		KUNDENNR = '$o_usernr' AND $t_olist.SCID = $t_iscat.SCID ORDER BY OTIME,$t_item.DESCR};
	} else { ## für Standardkatalog
		$sqlstr = qq { $item_sqlstr
		FROM $t_olist, $t_item   
		WHERE $t_olist.ITEMID = $t_item.ITEMID AND KUNDENNR = '$o_usernr' ORDER BY OTIME,$t_item.DESCR};
	}
#	plog "xxxx: $sqlstr\n";

	$sth=$dbh->prepare($sqlstr);

	$sth->{'ChopBlanks'} =1;
	$sth->{'LongReadLen'} = 4096; 
	$sth->execute();
	my $cnt = 0;
	%MITEMID = (); ## sorgt für eindeutige Artikel
    while (@token = $sth->fetchrow_array()) {
			 push_item(5);
			 ++$cnt;
	}
# alle Listen lesen
	readList();
	# Subartikel lesen
	if ($#itemid >= 0) { 
		$y_sql ="";
		foreach $i (@itemid) {
			$y_sql .="\'$i\',"; ## für SQL Abfrage
		}
		$y_sql=substr($y_sql,0,length($y_sql) - 1); ## Komma weg
	} 
	if (length($y_sql)) {
		if ($subcatid >= 0) { # für Subkatalog
			$sqlstr = $sitem_sqlstr .
					  qq { ,$t_iscat.MODI,$t_sitscat.PRICE
					  FROM $t_sitm, $t_iscat, $t_sitscat WHERE $t_sitm.MITEMID IN ($y_sql)
					  AND $t_sitm.ITEMID  =  $t_sitscat.ITEMID
					  AND $t_sitm.MITEMID = $t_iscat.ITEMID 
					  AND $t_sitscat.SCID = $subcatid AND $t_iscat.SCID = $subcatid
					  ORDER BY $t_sitm.SID};
		} else {
			$sqlstr = $sitem_sqlstr	.	
					  qq{ FROM $t_sitm, $t_item WHERE $t_sitm.MITEMID IN ($y_sql)
					  AND $t_sitm.MITEMID = $t_item.ITEMID 
					  ORDER BY $t_sitm.SID};
		}
#			plog "----$sqlstr | $y_sql\n";
		$sth=$dbh->prepare($sqlstr);
		$sth->{'ChopBlanks'} =1;
		$sth->execute();
		%VITEMID=(); ## test der Eindeutigkeit
		while (@token = $sth->fetchrow_array()) {
			push_vitem();
		}
	}
	return $cnt;
}



## buildProduktArray ###########################################################
# build associative Array from Produkts and Lists
sub buildProduktArray {
   my $k=0;
   my $itid;
   foreach $itid (@itemid) {
#	 plog "ITEMID $itid\n"; 
	 $PIDS_PRICE{$itid} =	@$ph_price[$k];
	 $PIDS_DESC{$itid} =	$idescription[$k];

	 $PIDS_HDESC{$itid} =	$ihdescription[$k]; ##  Beschreibung Hauptartikel bei Varianten

	 $PIDS_LIST1{$itid} = $iliste1[$k]; 
	 $PIDS_LIST2{$itid} = $iliste2[$k]; 
	 $PIDS_USTSATZ{$itid} = $ustsatz[$k];
	 if ($iimage[$k] == -1) { ##nur subitems
		 $PIDS_SUBITEM{$itid} = $ipagenr[$k];
 		## Liste aller Subartikel für einen Artikel
		## auf Doppelte prüfen wg. Verknüpfungen
		foreach my $i (@{$PID_ITEMSUBS{$ipagenr[$k]}}) {
			if ($itemid[$i] eq $itid) {goto doppelt;}
		}
		push(@{$PID_ITEMSUBS{$ipagenr[$k]}},$k); 
doppelt:
	 }
	 ## Staffelpreise
	 $PIDS_STAFM1{$itid} = $istafm1[$k];
	 $PIDS_STAFP1{$itid} = @$ph_stafp1[$k];
	 $PIDS_STAFM2{$itid} = $istafm2[$k];
	 $PIDS_STAFP2{$itid} = @$ph_stafp2[$k];
	 $PIDS_STAFM3{$itid} = $istafm3[$k];
	 $PIDS_STAFP3{$itid} = @$ph_stafp3[$k];
	 $PIDS_STAFM4{$itid} = $istafm4[$k];
	 $PIDS_STAFP4{$itid} = @$ph_stafp4[$k];
	 ## Ergaenzung und Zusatztext
	 $PIDS_ERGAENZ1{$itid}   = $ergaenz1[$k]; 
	 $PIDS_ERGAENZ2{$itid}   = $ergaenz2[$k]; 
	 $PIDS_ERGAENZ3{$itid}   = $ergaenz3[$k]; 
	 $PIDS_ERGAENZ4{$itid}   = $ergaenz4[$k]; 
	 $PIDS_ZUSATZTEXT{$itid} = $izusatz[$k];
	 foreach $i (@extitemname) {
				my $n="PIDE_$i";
				if (length($$i[$k])) {$$n{$itid} = $$i[$k];} else {
				}
#				plog " $k  $itid $i $$i[$k]<BR>\n";
	 }
	 foreach $i (@extitemexname) {
				my $n="PIDE_$i";
				if (length($$i[$k])) {$$n{$itid} = $$i[$k];} else {
				}
#				plog "x $k  $itid $i $$i[$k]<BR>\n";
	 }
	 ++$k;
   }
   buildListArray();
   buildPageArray();
}


## readList ################################################################
# Listen einlesen
sub readList {
	$sqlstr = qq {SELECT LIID,DESCR
			  FROM $t_list};
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$sth->{'LongReadLen'} = 4096; 
	$sth->execute();
	while (@token = $sth->fetchrow_array()) {
		push(@llistid,$token[0]);
		push(@ldescription,$token[1]);
#			print "0: $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|";
	}
}

## buildListArray ###########################################################
# build associative Array Lists
sub buildListArray {
   my ($i,$k);
   foreach $i (@llistid) {
	 $LIDS_DESC{$i} =	$ldescription[$k];
	 ++$k;
   }
}


## buildPageArray ###########################################################
# build associative Array Pages
sub buildPageArray {
   my ($i,$k);
   foreach $i (@ppagenr) {
	 $PGIDS_PAGEINDEX{$i} = $k;
	 ++$k;
   }
}

##### get_subcat #############################################################
# gültigen subkatalog bestimmen
sub get_subcat {
	my $wunschsubcat = $_[0]; 
	my $scid;
	if (!$called_by_cgi) { return -1; }
	get_cart();
#	plog "mysubcatid: $my_subcatid, scs:$gsubcat_selected ws: $wunschsubcat myhaendlerid: $h_id, h_subcatid: $h_subcatid\n";

	if (($gsubcat_selected) && (!$wunschsubcat)) {$scid = $gsubcat_selected;
	goto get_subcat_end;}
 
	if (($my_subcatid >= 0) && 
	    (($my_haendlerid == $h_id) || ($my_haendlerid == -1)) ) {  ## hat Kunde einen Subcat 
			$scid = $my_subcatid;                    ## und ist es der richtige Händler
			goto get_subcat_end;
	}
	## hat Händler einen Subcat
	my $found = 0;
	foreach my $s (split(":",$h_subcatid)) {
		if ($s == $wunschsubcat) {
			$scid = $s;
			$found = 1;
		}
	}
	if (!$found) { ## ersten Subkatalog des Händlers nehmen
		my ($s0) = split(":",$h_subcatid);
		$scid = $s0;
	}

	get_subcat_end:
	if ($scid <=0 ){$scid = -1;} ## kein Subkatalog gültig
#	plog "return $scid\n"; 
	return $scid;
}


##### push_item #############################################################
# eine Ergebnizeile in Arrays pushen
# 
sub push_item {
  	 my $s1 =$_[0]; ## Vorgabe für Seitennummer (orderlist) > 0
  	 my $s2 =$_[1]; ## für Warenkorb > 0 (Gutscheine berücksichtigen)
	 my $modified = 0;
	 my %IDName =();
## doppelte IDs raus
	 if (defined $MITEMID{$token[1]}) {return;}
	 $MITEMID{$token[1]} = 1;
## Gutschein nur im WK berücksichtigen
	 if ((!$s2) && ($token[1] =~ /^$KZGS/)) {return;}
	 if ($s1 > 0) {push(@ipagenr,int($s1));} else {push(@ipagenr,int($token[0])); }
	 push(@itemid,$token[1]);
	 push(@idescription,$token[2]);
	 #  Preisfaktor
	 push(@$ph_price,pfaktor($token[3]));
	 ## Variable muß für push gefüllt werden
	 push(@iimage,$token[4]   || " ");

	 push(@ihdescription," "); ## dummy: Hauptartikelbeschreibung bei Varianten

	 push(@izusatz,$token[5]  || " ");
	 push(@ustsatz,int($token[6])  || " ");
 	 push(@ergaenz1,$token[7] || " ");
	 push(@ergaenz2,$token[8] || " ");
	 push(@iliste1,$token[9] || " ");
	 push(@iliste2,$token[10] || " ");
	 if (length($token[11]) == 0) {push(@idtext,"-1");} ## Detailpos
	 else {push(@idtext,$token[11])}
	 push(@xdtemplate,$token[11] || " ");
	 push(@xdimage,$token[12] || " ");
	 push(@xddescription,$token[13] || " ");
	 push(@ergaenz3,$token[14] || " ");
	 push(@ergaenz4,$token[15] || " ");
	 push(@istafm1,$token[16] || " ");
	 push(@$ph_stafp1,pfaktor($token[17]) || " ");
	 push(@istafm2,$token[18] || " ");
	 push(@$ph_stafp2,pfaktor($token[19]) || " ");
	 push(@istafm3,$token[20] || " ");
	 push(@$ph_stafp3,pfaktor($token[21]) || " ");
	 push(@istafm4,$token[22] || " ");
	 push(@$ph_stafp4,pfaktor($token[23]) || " ");
	 my $c = 24;
	 foreach $i (@extitemname) {
		$IDName{$i} = 1;
		push(@$i,$token[$c] || " ");
		++$c;
	 }
	 $IDName{idescription} = 1;
	 $IDName{xdtemplate} = 1;
	 $IDName{xddescription} = 1;
	 
	 push(@escid,$token[$c] || " ");
	 push(@emodi,$token[++$c] || " ");
	 push(@ebestnr,$token[++$c] || " ");
	 $modified = $token[$c-1]; 
	 if ($modified) { ## modifiziert
		 pop(@$ph_price);  push(@$ph_price,pfaktor($token[++$c]));
		 pop(@istafm1); push(@istafm1,$token[++$c] || " ");
		 pop(@$ph_stafp1); push(@$ph_stafp1,pfaktor($token[++$c]) || " ");
		 pop(@istafm2); push(@istafm2,$token[++$c] || " ");
		 pop(@$ph_stafp2); push(@$ph_stafp2,pfaktor($token[++$c]) || " ");
		 pop(@istafm3); push(@istafm3,$token[++$c] || " ");
		 pop(@$ph_stafp3); push(@$ph_stafp3,pfaktor($token[++$c]) || " ");
		 pop(@istafm4); push(@istafm4,$token[++$c] || " ");
		 pop(@$ph_stafp4); push(@$ph_stafp4,pfaktor($token[++$c]) || " ");
	 } else { $c += 9;}
	 if ($modified) { ## nur bei modifizierten Einträgen
		 foreach $i (@extitemexname) {
			if ($IDName{$i}) { ## Name schon vorhanden
				pop(@$i); } ## entfernen
			push(@$i,$token[++$c] || " ");
		 }
	 }
#	 plog "0 : $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|\n";
#	 plog "8 : $token[8]|$token[9]|$token[10]|$token[11]|$token[12]|$token[13]|\n";
#	 plog "14: $token[14]|$token[15]|$token[16]|$token[17]|$token[18]|$token[19]|$token[20]|$token[21]|\n";
#	 plog "22: $token[22]|$token[23]|$token[24]|$token[25]|$token[26]|$token[27]|$token[28]|$token[29]|$token[30]|$token[31]|\n";
#	 plog "32: $token[32]|$token[33]|$token[34]|$token[35]|$token[36]|$token[37]|$token[38]|$token[39]|$token[40]|$token[41]|\n";
}


##### push_vitem #############################################################
# eine Ergebnizeile für Variante in Arrays pushen
# 
sub push_vitem {
	 my $hauptartikel = $_[0];
	 ## keine doppelten Einträge zulassen
	 if (defined $VITEMID{$token[0]}) {return;}
	 $VITEMID{$token[0]} = 1;
	 push(@itemid,$token[0]);
	 push(@ipagenr,$token[1]); ## Itemreferenz
	 push(@$ph_price,pfaktor($token[2]));
	 push(@idescription,$token[3]);
	 push(@iimage,"-1"); ## Merker für Subitem

	 my $c = 4;
	 if ($hauptartikel) { ## nur für das Einlesen des Warenkorbs
 		push(@ihdescription,$token[4]); ## ACHTUNG: Beschreibung Hauptartikel
		++$c;
	 }

	 %IDName = ();
	 foreach $i (@extsitemname) {
		push(@$i,$token[$c] || " ");
		$IDName{$i} = 1; ## Name merken
		++$c;
	 }
	 if ($token[$c] > 0) { ## Modi
		pop(@$ph_price); push(@$ph_price,pfaktor($token[++$c])); }

## ab hier dummies 
	 push(@izusatz," ");
	 push(@ustsatz," ");
	 push(@ergaenz1," ");
	 push(@ergaenz2," ");
	 push(@iliste1," ");
	 push(@iliste2," ");
	 push(@idtext," ");
	 push(@xdtemplate," ");
	 push(@xdimage," ");
	 push(@xddescription," ");
	 push(@ergaenz3," ");
	 push(@ergaenz4," ");
	 push(@istafm1," ");
	 push(@$ph_stafp1," ");
	 push(@istafm2," ");
	 push(@$ph_stafp2," ");
	 push(@istafm3," ");
	 push(@$ph_stafp3," ");
	 push(@istafm4," ");
	 push(@$ph_stafp4," ");
	 my $c = 24;
	 ## Nur pushen falls Name nicht bei Variante benutzt wird
	 foreach $i (@extitemname) {
		if (!$IDName{$i}) {
			push(@$i," ");
		}
	 }
	 push(@escid," ");
	 push(@emodi," ");
	 push(@ebestnr," ");

#	 plog "v0: $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|\n";
#	 plog "8 : $token[8]|$token[9]|$token[10]|$token[11]|$token[12]|$token[13]|\n";
#	 plog "14: $token[14]|$token[15]|$token[16]|$token[17]|$token[18]|$token[19]|$token[20]|$token[21]|\n";
#	 plog "22: $token[22]|$token[23]|$token[24]|$token[25]|$token[26]|$token[27]|$token[28]|$token[29]|$token[30]|$token[31]|\n";
#	 plog "32: $token[32]|$token[33]|$token[34]|$token[35]|$token[36]|$token[37]|$token[38]|$token[39]|$token[40]|$token[41]|\n";
}



# berechnet Preis mit Preisfaktor,leerer Preis ist möglich
sub pfaktor {
	 if (length($_[0])) {
		 if ($my_pfaktor eq "N") {return 0} else { ## N = zu Null setzen
	 		$_[0]=~s/,/\./;                     ## Komma durch Punkt ersetzen
#			$_[0]=~ s/\D*(\d*\.\d*).*/$1/;      ## Text entfernen
			$_[0]=~ s/[^0-9-]*(-?)(\d*\.\d*).*/$1$2/; ## Text entfernen
			return ($_[0]* ($my_pfaktor || 1)); ## falls nicht vorhanden 1
		}
	 }
	 return $_[0];
}

sub update_item {
	my $col = $_[0];
	my $val = $_[1];
	## Listenwerte abhängen
	my ($id,$dummy)  = split(":",$_[2]); ## itemid
	my $tbl = $_[3];
	my $rel = $_[4]; ## relativ

	my $sqlstr;
	if ($rel) { ##relative
		$sqlstr = "UPDATE $tbl SET $col = $col + $val WHERE $tbl.ITEMID = '$id'"; 
	} else {     ## absolute
		$sqlstr = "UPDATE $tbl SET $col = $val WHERE $tbl.ITEMID = '$id'"; 
	}
	my $sth=$dbh->prepare($sqlstr);
	$sth->execute();
}


sub readSQLData {
	my $sqlstr = $_[0];
	shift(@_);
	my @names = @_;
	$sqlstr=~s/\n/ /g;   ## Zeilenumbrueche raus
	plog "D,$sqlstr ", @names, "\n";
	
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$sth->{'LongReadLen'} = 4096; 
	$sth->execute();
    my $n = 0;
	while (@token = $sth->fetchrow_array()) {
	  my $k = 0;
	  foreach my $n (@names) {
		my $a  = "rd_$n";
		push(@$a,$token[$k]);
		++$k;
	  } 
   	  ++$n;
	}
	return $n;
}

sub exec_sql {
	my $sqlstr = $_[0];
	my $nolog  = $_[1];
	$sqlstr=~s/\n/ /g;   ## Zeilenumbrueche raus
	my $sth = $dbh->prepare($sqlstr);
	if (defined $sth) {
		$sth->{'ChopBlanks'} =1;
		$sth->execute();
		if ($nolog == 0) {
			plog "Q,$sqlstr\n";
		}
	} else {
		plog "D,SQLERR: $sqlstr\n";
	}; 
}	

if ($main::called_by_cgi) {
	if ( !defined $dbh ) {
		$dbh = DBI->connect( 'dbi:ODBC:test','','');
		if ( !defined $dbh ) {
			syserr ("Cannot do \$dbh->connect: $DBI::errstr\n");
		}
	}
}

$RES{'0-TEXT001'}="unvollständige Angaben";
$RES{'0-TEXT002'}="<BR>Bitte ergänzen Sie die Angaben.<BR>";
$RES{'0-TEXT003'}="Daten sind registriert";
$RES{'0-TEXT004'}="<BR><H2>Vielen Dank für Ihre verbindliche Bestellung.</H2> In wenigen Minuten werden Sie eine Antwort erhalten.";
$RES{'0-TEXT006'}="Artikel";
$RES{'0-TEXT007'}="Beschreibung";
$RES{'0-TEXT008'}="Anz";
$RES{'0-TEXT009'}="Preis";
$RES{'0-TEXT010'}="Gesamt";
$RES{'0-TEXT011'}="Versandkosten";
$RES{'0-TEXT012'}="Rabatt";
$RES{'0-TEXT013'}="enthaltene MwSt.";
$RES{'0-TEXT214'}="Gesamtzahl:";
$RES{'0-TEXT215'}="Summe:";
$RES{'0-TEXT216'}="Mindermenge";
$RES{'0-TEXT217'}="Zahlungskosten";
$RES{'0-TEXT218'}="Zwischensumme";
$RES{'0-TEXT219'}="Nettobetrag";
$RES{'0-TEXT220'}="Kunden Rabatt";
$RES{'0-TEXT014'}="Fehlerhafte Angaben";
$RES{'0-TEXT015'}="<BR><H2>Die gewählte Zahlungsart ist nicht möglich<H2><BR>Bitte wählen Sie eine andere Zahlungart<BR>";
$RES{'0-TEXT017'}="<BR><H2>Die Zahlungsdaten sind nicht plausibel ($zerr)</H2><BR>Bitte überprüfen Sie die Zahlungsdaten<BR>";
$RES{'0-TEXT019'}="<BR><H2>Die Kreditkartendaten sind nicht plausibel</H2><BR>Bitte überprüfen Sie die ausgewählten Kartentyp und die Nummer<BR>";
$RES{'0-TEXT021'}="<BR><H2>Die email-Adresse ist nicht korrekt</H2><BR> Bitte überprüfen Sie den Eintrag $email für die eMail-Adresse<BR>";
$RES{'0-TEXT022'}="ändern";
$RES{'0-TEXT023'}="ok";
$RES{'0-TEXT024'}="Artikel $prod: kein Artikel vorhanden";
$RES{'0-TEXT026'}="Seite $pgid: diese Seite ist im Aufbau";
$RES{'0-TEXT028'}="Seite $pgid: keine Podukte oder Verzeichniseintrag vorhanden";
$RES{'0-TEXT029'}="Seite ist noch nicht verfügbar";
$RES{'0-TEXT030'}="<B>Mit dem Ausbau des Shops wird diese Seite bald zu Verfügung stehen<B>";
$RES{'0-TEXT031'}="<P>Es befindet sich kein Artikel im Warenkorb.<BR>Wählen Sie zunächst den Artikel aus (in den Warenkorb legen) und führen Sie dann die Bestellfunktion aus.";
$RES{'0-TEXT032'}="kein Artikel ausgewählt";
$RES{'0-TEXT033'}="<P>Es ist keine Bezahlungart (Nachnahme, Kredikarte o.a.) ausgewählt.<BR>Im Warenkorb finden Sie verschiedene Möglichkeiten.<BR>Wählen Sie bitte die von Ihnen gewünschte Bezahlungsart aus.";
$RES{'0-TEXT034'}="keine Bezahlungart ausgewählt";
$RES{'0-TEXT040'}="< zurück";
$RES{'0-TEXT041'}="schließen";
$RES{'0-TEXT050'}=",";
$RES{'0-TEXT100'}="Detail";
$RES{'0-TEXT101'}="Inhalt";
$RES{'0-TEXT102'}="zurück";
$RES{'0-TEXT103'}="in den Warenkorb";
$RES{'0-TEXT104'}="bestellen";
$RES{'0-TEXT105'}="verschlüsselte Bestellung";
$RES{'0-TEXT106'}="Warenkorb";
$RES{'0-TEXT107'}="Warenkorb anzeigen";
$RES{'0-TEXT109'}="Warenkorb löschen";
$RES{'0-TEXT111'}="suchen";
$RES{'0-TEXT112'}="merken";
$RES{'0-TEXT113'}="loeschen";
$RES{'0-TEXT120'}="Wählen Sie bitte einen Artikel aus.";
$RES{'0-TEXT121'}="--Bitte ausw&auml;hlen!--";
$RES{'0-TEXT122'}="Wählen Sie bitte einen Artikel aus.";
$RES{'0-TEXT124'}="Wählen Sie bitte eine Eigenschaft aus.";
$RES{'0-TEXT150'}="Ihre Bestellung kann mit dieser Zahlungsart nicht ausgef&uuml;hrt werden.<br>Wählen Sie bitte im Warenkorb eine andere Zahlungsart aus. ";
$RES{'0-TEXT151'}="Bestellung abgebrochen !";
$RES{'0-TEXT200'}="Die Anzahl entspricht nicht der Packungsgroesse. Bitte geben Sie die Anzahl erneut ein.";
$RES{'0-TEXT202'}="Für diesen Artikel gibt es eine Mindestmenge. Bitte geben Sie die Anzahl erneut ein.";
$RES{'0-TEXT401'}="Fehler bei Passworteingabe";
$RES{'0-TEXT402'}="Passwort ist zu kurz<br>mindestens 4 Zeichen sind notwendig";
$RES{'0-TEXT403'}="Passwörter sind nicht identisch";
$RES{'0-TEXT410'}="Benutzername ungültig ";
$RES{'0-TEXT411'}="Benutzer ist schon vorhanden, wählen Sie einen anderen Namen";
$RES{'0-TEXT412'}="Enthält Leerzeichen, wählen Sie einen Namen der nur aus Buchstaben und Zahlen besteht";
$RES{'0-TEXT501'}="Datei konnte nicht gefunden werden<br>oder keine Berechtigung zum Zugriff";
$RES{'1-TEXT001'}="incomplete entry";
$RES{'1-TEXT002'}="<BR>please complete your entry/ies<BR>";
$RES{'1-TEXT003'}="your data is registered";
$RES{'1-TEXT004'}="<BR><H2>Thanks for your order.</H2> In a few minutes you will get a confirmation via email.";
$RES{'1-TEXT006'}="item";
$RES{'1-TEXT007'}="description";
$RES{'1-TEXT008'}="cnt";
$RES{'1-TEXT009'}="price";
$RES{'1-TEXT010'}="total";
$RES{'1-TEXT011'}="shipping cost";
$RES{'1-TEXT012'}="discount";
$RES{'1-TEXT013'}="included tax";
$RES{'1-TEXT214'}="total count:";
$RES{'1-TEXT215'}="total:";
$RES{'1-TEXT216'}="less-add";
$RES{'1-TEXT217'}="paying/shipping";
$RES{'1-TEXT218'}="sub-total";
$RES{'1-TEXT219'}="net sum";
$RES{'1-TEXT220'}="cust discount";
$RES{'1-TEXT014'}="error in form data";
$RES{'1-TEXT015'}="<BR><H2>the selected payment is not possible<H2><BR>please select an other payment method<BR>";
$RES{'1-TEXT017'}="<BR><H2>your entered payment data is not correct ($zerr)</H2><BR>please review your entry<BR>";
$RES{'1-TEXT019'}="<BR><H2>the credit card data you entered is not correct</H2><BR>please review your entry<BR>";
$RES{'1-TEXT021'}="<BR><H2>your enterd email address is not correct</H2><BR> please review your entry: $email<BR>";
$RES{'1-TEXT022'}="change";
$RES{'1-TEXT023'}="ok";
$RES{'1-TEXT024'}="item $prod: no item available";
$RES{'1-TEXT026'}="page $pgid: under construction";
$RES{'1-TEXT028'}="page $pgid: no items or subpages available";
$RES{'1-TEXT029'}="page is not available";
$RES{'1-TEXT030'}="<B>it will be soon available<B>";
$RES{'1-TEXT031'}="Sorry, there is no product in the cart";
$RES{'1-TEXT031'}="no item selected";
$RES{'1-TEXT033'}="<P>There is no payment method selected.<BR>In the shopping cart you can select your appropriate payment method.";
$RES{'1-TEXT034'}="Sorry, there is no payment method (type of payment) selected.";
$RES{'1-TEXT040'}="< back";
$RES{'1-TEXT041'}="close";
$RES{'1-TEXT050'}="\.";
$RES{'1-TEXT100'}="detail";
$RES{'1-TEXT101'}="index";
$RES{'1-TEXT102'}="back";
$RES{'1-TEXT103'}="place into cart";
$RES{'1-TEXT104'}="order";
$RES{'1-TEXT105'}="secure order";
$RES{'1-TEXT106'}="cart";
$RES{'1-TEXT107'}="show cart";
$RES{'1-TEXT109'}="delete cart";
$RES{'1-TEXT111'}="search";
$RES{'1-TEXT120'}="please select a item";
$RES{'1-TEXT121'}="--please select--";
$RES{'1-TEXT122'}="Please select a item.";
$RES{'1-TEXT124'}="Please select a property.";
$RES{'1-TEXT150'}="Sorry, your order can't be processed with payment method, choose an other payment method please. ";
$RES{'1-TEXT151'}="order is rejected !";
$RES{'1-TEXT200'}="The count does not match the package lot. Please choose a correct count.";
$RES{'1-TEXT202'}="For this item there is a minimum count. Please choose a correct count.";
$RES{'1-TEXT401'}="Error in password";
$RES{'1-TEXT402'}="the length of the password has to be<br>at least 4 characters";
$RES{'1-TEXT403'}="passwords are not identical";
$RES{'1-TEXT410'}="username is invalid ";
$RES{'1-TEXT411'}="usename is already regeistered, please choose another name.";
$RES{'1-TEXT412'}="Please enter username with letters and numbers only.";
$RES{'1-TEXT501'}="File not found<br>or access not permitted";



return 1;
