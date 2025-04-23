#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
#! 
#! Copyright (c)  2000-2024 by IBO, All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany
############  Revision History ##############################################

## Auf welche Datenbank soll zugegriffen werden?
## Diese Variablen werden per 
##		ssp::useClientDB(...)
##		ssp::usePrivateDB() 
## gesetzt und in uexec_sql verwendet
%m_database = (
	target			=> 'private',  ## private | client | clientgw
	host			=> '',         ## client (bitwerk.net,localhost)
	port			=> '',         ## client (3306)
	uid				=> '',         ## client und clientgw (dbxuser)
	pwd				=> '',		   ## client und clientgw (gegeim)
	database		=> '',         ## client (mysql:db34)
	licensekey2		=> '',		   ## clientgw kurzer Lizenzschlüssel
	scripturl		=> '',		   ## clientgw Aufrufurl (https://abc.de/iboshop.cgi)
);

use DBI;
# Name der Tabellen
$t_iscat= "!PREFIX!ISCAT";
$t_item = "!PREFIX!ITEM";
$t_list = "!PREFIX!LIST";
$t_merch= "!PREFIX!MERCH";
$t_olist= "!PREFIX!OLIST";
$t_page = "!PREFIX!PAGE";
$t_pscat= "!PREFIX!PSCAT";
$t_sitm = "!PREFIX!SITM";
$t_usr	= "!PREFIX!USR";
$t_sitscat="!PREFIX!SITSCAT";
$t_merpay= "!PREFIX!MERPAY";
$t_payadd= "!PREFIX!PAYADD";
$t_udform= "!PREFIX!UDFORM";
$t_orders= "!PREFIX!ORDERS";
$t_usrdyn= "!PREFIX!USRDYN";
$t_oitems= "!PREFIX!OITEMS";
$t_adform= "!PREFIX!ADFORM";
$t_synonym= "!PREFIX!SYNONYME";
$t_shoplog= "!PREFIX!SHOPLOG";

our $gTableCreateAttribs = '!DB_TABLE_CREATE_ATTRIBS!';

our @userdefcallbackfields_item = (); # Extra-Spalten, die in Callback::searchdb_modify_sql_items 
                                      # an das Statement zur Artikelabfrage angehangen werden.
                                      # Diese Spalten werden dann auch pro Artikel gespeichert.

!OL2_TABLEDEFS!



$item_sqlstr = qq {SELECT $t_item.PGID,$t_item.ITEMID,$t_item.DESCR,$t_item.PRICE,IMG,ZTEXT,UST,ERG1,ERG2,LIST1,LIST2,
			TEMPL,DIMG,DETAIL,ERG3,ERG4,STAFM1,STAFP1,STAFM2,STAFP2,STAFM3,STAFP3,STAFM4,STAFP4
 		    !EXTITEMNAME_QRY!};

$itemex_sqlstr = qq {SELECT $t_item.PGID, $t_item.ITEMID, $t_item.DESCR, $t_item.PRICE, $t_item.IMG, $t_item.ZTEXT, $t_item.UST, $t_item.ERG1, $t_item.ERG2, $t_item.LIST1, $t_item.LIST2, $t_item.TEMPL, $t_item.DIMG, $t_item.DETAIL, $t_item.ERG3, $t_item.ERG4, $t_item.STAFM1, $t_item.STAFP1, $t_item.STAFM2, $t_item.STAFP2, $t_item.STAFM3, $t_item.STAFP3, $t_item.STAFM4, $t_item.STAFP4
			!EXTITEMNAME_QRY!
			,$t_iscat.SCID, $t_iscat.MODI, $t_iscat.BESTNR, $t_iscat.PRICE, $t_iscat.STAFM1, $t_iscat.STAFP1, $t_iscat.STAFM2, $t_iscat.STAFP2, $t_iscat.STAFM3, $t_iscat.STAFP3, $t_iscat.STAFM4, $t_iscat.STAFP4
			!EXTITEMEXNAME_QRY!};

$sitem_sqlstr = qq {SELECT $t_sitm.ITEMID,$t_sitm.MITEMID,$t_sitm.PRICE,$t_sitm.DESCR
 		    !EXTSITEMNAME_QRY!};

$sitem_sqlstr_cart = qq {SELECT $t_sitm.ITEMID,$t_sitm.MITEMID,$t_sitm.PRICE,$t_sitm.DESCR 	
 		    !EXTSITEMNAME_QRY!};

!OL2_QUERIES!

## Führt Datenbankoperationen per Gateway durch.<br>
## Die erste zurückgegebene Zeile beinhaltet den (Fehler)Status der Abfrage<br>
## Sollte die Abfrage Ergebnis-Datensätze zurückgeben, so werden diese 
## in eine Variable "$pResultset" serialisiert (ab der 2. Zeile).<br>
## Bei der Deserialisierung mittels eval() wird dann eine Variable $pResultset angelegt / überschrieben
sub gwsql {
#	plog "####### $FORM{'gw_uid'} - $FORM{'gw_db'} - $FORM{'gw_pass1'}\n"; 
	if ($rawkey != int("!LICENSEKEY2!")) {
		sleep(1); ## Wg. Brute Force Angriff
		&syserr("835 Operation not allowed.<br>Notification has been sent to webmaster.\n"); 
	}
	if (!$liveview) {
		if (($FORM{'gw_uid'} ne "!DB_UID!") || ($FORM{'gw_db'} ne "!DB_DB!")  || ($FORM{'gw_pass1'} ne '!DB_PWD!')) {
			sleep(1); ## Wg. Brute Force Angriff
		    &syserr("836 Operation not allowed.<br>Notification has been sent to webmaster.\n"); 
		}
	}
	my $sqlstr = $FORM{'gw_sql'};
	print "Content-type: text/result\n\n";
	
	## Abfrage durchführen
	my %res = uexec_sql($sqlstr);
	$res{con_err} =~ s/\n/ /g; ## Steht in erster Zeile und darf deshalb keine Zeilenumbrüche enthalten
	
	# (Fehler)Status zurückgeben
    print $res{con_err} . $FD . $res{con_state} . $FD . $res{con_errstr} . "\n";
    
	if ($res{status}) {
		require Data::Dumper;
		## Alle Daten aus $res{resultset} werden gespeichert
		## Beim Empfänger können die Daten dann per eval(contentstring) zurückgelesen werden.
		## Dabei werden die Daten wieder in eine Variable $pResultset geschrieben,
		## die dort entweder angelegt sein muss (use strict) oder als globale Variable angelegt wird.
		print Data::Dumper->Dump([$res{resultset}], [pResultset]);
	} else {
		plog "E,con_err:$res{con_err},con_state:$res{con_state},con_errstr:$res{con_errstr}\n";
	}
}

# Ersetzen von Umlauten sowie "=" 
# = ist Escapezeichen
# Ausgabe im Mailheader im ISO-8859-1 Format 
sub escapeMailSubject {
	my $subj = shift;
	
	my $found = 0;
	my $length = length($subj);
	my $str ="";
	
	#String muss encoded werden
	if ($subj =~ m/[^\x00-\x7F]/g){
		for (my $i=0; $i< $length;$i++){
			#String wird Zeichenweise durchlaufen
			my $value= substr($subj, $i, 1);
			my $doEncode = ord($value);

			if ($doEncode <=32 || $doEncode  > 127 || $doEncode == 61){
				# Wenn <127 dann Umlaut || ersetzen durch hexcode
				#Wenn 61 dann = || ersetzen durch hexcode    
				$str .= "=" .  sprintf("%X", $doEncode); 
				$found= 1;  
			} else {
				$str .= $value;
			}
		}
		if ($found) {
			$str = qq|=?ISO-8859-1?Q?| . $str . qq|?=|; 
		}
		$subj = $str;
	}
	
	return $subj;
}


#####################################################################################
# sendet mail
# to    Empfänger
# reply 
# text 	Text
sub mailto {
   my($to)    = $_[0];
   my($reply) = $_[1]; 
   my($text)  = $_[2];
   my($subj)  = $_[3];
   my($rpath) = $_[4];

	## Callback zum verändern des Mailinhalts
	## z.B. zum Anhängen von Attachments	
   if (defined &Callback::modify_mailtext)	 {
  	 &Callback::modify_mailtext($to,$subj, \$text);
     if (!length($text)) {return;} ## Mail verhindern
   }
   ## Callback zum verändern des Mailinhalts, sowie from, to und subject
   if (defined &Callback::modify_mailparams)	 {
  	 if (!&Callback::modify_mailparams(\$reply, \$to, \$subj, \$text, \$rpath)) {
        return; ## Mail verhindern
     }
   }
   if ('!MAENVELOPS!' ne 'no') { ## erzwingen, dass Händler immer envelop sender ist
		$rpath = $h_emailreply;   
   }
   if ('!MASENDER!' ne 'no') { ## Absender ist immer der Händer
	   $reply = $h_emailreply;
   } 
   $subj = rtb(standardids($subj)); ## Standardidentifier ersetzen
   $subj = escapeMailSubject($subj); ## Sonderzeichen escapen
 
   if ( (length($to) > 95) || (length($reply) > 95) || (length($rpath) > 95) ||
       ($to =~ /\n/) || ($reply =~ /\n/) || ($rpath =~ /\n/) ) {
       my $txt ="$to, $reply, $rpath, $subj"; $txt =~ s/\n/<cr>/g;
	   print "D,ILLEGAL MAIL probably spam $txt\n";
	   return; ## do nothing !
   }

   plog "D, $mailprog, to:$to, from:$reply, return-path:$rpath, subject: $subj\n";
   if ($to ne '') {
	   if ($liveview) { ## nur logfile anlegen
           my $fn = "maillog-$to.txt";
           if ($text =~ /^MIME-Version: 1.0\s+Content-Type: text\/html;/) {
                $fn .= ".html";
           }
  	       open (MAIL, ">$fn");
		   print MAIL "To: $to\n";
		   print MAIL "From: $reply\n";
		   print MAIL "Return-path: $rpath\n"; 
		   print MAIL "Reply-to: $reply\n";
		   print MAIL "Subject: $subj\n";
		   print MAIL "$text\n";
	   }
 	   elsif ($mailprog =~/socket,/i) {
			@INC=@main::INC;
	 		require IO::Socket;
			my @list = split(/,/,$mailprog);
			my $SMTPserver = $list[1];
			my $Port= $list[2] ? $list[2] : "25";
			if ($pipe = IO::Socket::INET->new( Proto => "tcp", PeerAddr => $SMTPserver, PeerPort => $Port) ) {
				$pipe->autoflush(1);
			 	print $pipe "HELO localhost\n";$pipe->recv($t,500);
				print $pipe "MAIL FROM:$reply\n";$pipe->recv($t,500);
				@rec = split(/,/,$to);
				foreach $r (@rec) {
					print $pipe "RCPT TO:$to\n";$pipe->recv($t,500);
				}	
				print $pipe "DATA\n"; $pipe->recv($t,500);
				print $pipe "To: $to\n";
				print $pipe "From: $reply\n";
				print $pipe "Subject: $subj\n";
				print $pipe "$text\n";
				print $pipe ".\n";    $pipe->recv($t,500);
				print $pipe "QUIT\n"; $pipe->recv($t,500);
				close $pipe;
			}
			else {
				 plog("E $mailprog sending mail to $to\n"); 
				 &ack_sys_err("124 $mailprog : can not ssend mail to $to $!\n"); 

			}
		}  elsif ($mailprog =~/wsendmail.exe/i) {
			$mymail=$temp_cart_dir . "/" . "$key.mail";
			open(MAIL, ">$mymail") 
			|| &ack_sys_err("121 can't create $mymail $!\n"); 
			print MAIL $text; close MAIL;
			$cmdln = "$mailprog -CGI -s\"$subj\" -f$reply $to $mymail";
	   	    if (!open (MAIL, "|$cmdln")) { 
			   plog("E $cmdln\n"); 
			   &ack_sys_err("124 $cmdln : can not wsend mail $!\n"); 
		    }
		}  elsif ($mailprog =~/smtpmailer.pl/i) {
	   	    if (!open (MAIL, "|perl $mailprog --from=$rpath --to=$to --data=-")) { 
			   plog("E $cmdln\n"); 
			   &ack_sys_err("129 $cmdln : can not send mail $!\n"); 
		    }
    		print MAIL "to: $to\n";
    		print MAIL "from: $reply\n";
    		print MAIL "subject: $subj\n"; 
			print MAIL $text;
   		    print MAIL "\n.\n\n";
			close MAIL;
       } elsif ($mailprog =~/^webmail/i) {
			$mymail=$temp_cart_dir . "/" . "$key.mail";
			open(MAIL, ">$mymail") 
			|| &ack_sys_err("121 can't create $mymail $!\n"); 
			print MAIL $text; close MAIL;
			## $mailprog=webmail|http://....
			my ($dummy,$server) = split('\|',$mailprog);
			my $url = "$server?to=$to&from=$reply&subject=$subj&file=$mymail&rpath=$rpath";
			require LWP::UserAgent;
			my $ua = LWP::UserAgent->new;
			my $response = $ua->get($url);
			if ($response->is_error()) {
			   plog("E webmail: $url\n"); 
			}
       } else {
	   	   if (!open (MAIL, "|$mailprog -t -f $rpath")) { 
			 plog("E $mailprog sending mail to $to\n"); 
			 &ack_sys_err("124 $mailprog -t -f $rpath :can not send mail to $to $!\n"); 
		   }
		   print MAIL "To: $to\n";
		   print MAIL "From: $reply\n";
		   print MAIL "Return-path: $rpath\n"; 
		   print MAIL "Reply-to: $reply\n";
		   print MAIL "Subject: $subj\n";
		   print MAIL "$text\n";
#		   print MAIL "\n.\n\n"; # Scheint nicht mehr notwendig zu sein
	  }
      close (MAIL);
   }
}


# html/http -> ansi mit BR
sub retrans { $_[0] =~s/<br>/\n/ig; return &rtb($_[0]);}

# html/http -> BR als Leerzeichen
sub rtbbr {	$_[0] =~s/<br>/ /ig;  return &rtb($_[0]);}

# html/urlencode -> ansi Text
sub rtb {
	my $x = $_[0];
    $x =~ s/%([a-fA-F0-9][a-fA-F0-9])/pack("C",hex($1))/eg;
    $x =~ s/&#([0-9][0-9][0-9]);/$1<256?pack("C",$1):"&#$1;"/eg;  ## z.B. &#228; -> ä, wenn kleiner 256
	$x=~s/&uuml;/ü/g;$x=~s/&Uuml;/Ü/g;$x=~s/&auml;/ä/g;
	$x=~s/&Auml;/Ä/g;$x=~s/&ouml;/ö/g;$x=~s/&Ouml;/Ö/g;
	$x=~s/&szlig;/ß/g;
	$x=~s/&nbsp;/ /g;
	$x =~ s/<[^>]*>//g; ##HTML entf.
	return $x;
}


sub get_zeitbereich_sql {
	# prüfen, ob im Zeitbereich
	my $itemid = $_[0]; # nur bei Gutschein relevant
	my ($zeitbereich);
	my ($foundstart,$foundstop);
	foreach $i (@extitemname) {
			if ($i eq "STARTPUB") { $foundstart = 1;}
			if ($i eq "STOPPUB")  { $foundstop = 1;}
	}
	if (($itemid =~ "^$KZGS") && ("!DBVEND!" eq "MySQL")) { # GUTSCHEIN nur bie Mysql
			$zeitbereich = qq{ AND ($t_item.STAFM3 < }.int($acttime).qq{)
			AND ( $t_item.STAFP3 = '0' OR (
			(($t_item.STAFM3 - $t_item.STAFP4) <= 0) AND ($t_item.STAFP4 > }.int($acttime).qq{ OR $t_item.STAFP4 = 0)
			OR ((($t_item.STAFM3 - $t_item.STAFP4) > 0) AND ($t_item.STAFP4 < }.int($acttime).qq{)) ) ) };
	} else {
		if ($foundstop && $foundstart) {
				$zeitbereich = qq{AND ($t_item.STARTPUB < }.int($acttime).qq{)
				AND ( 
				(($t_item.STARTPUB - $t_item.STOPPUB) <= 0) AND ($t_item.STOPPUB > }.int($acttime).qq{ OR $t_item.STOPPUB = 0)
				OR ((($t_item.STARTPUB - $t_item.STOPPUB) > 0) AND ($t_item.STOPPUB < }.int($acttime).qq{)) ) };
		}
	}
	# plog("+++++++++++++ $itemid $zeitbereich\n");
	return $zeitbereich;
}

#----------------------------------------------------------------------
# testet, ob ein Artikel im Katalog vorhanden ist
# für Direkteingabe, liefert die gefundene ID zurück
# wird nichts gefunden ist der String leer
# ist bei MYSQL case insensitive
# Auch Zeitbereich überprüfen
# Gibt ausserdem den Lagerbestand (falls vorhanden) über Referenz
sub is_item_valid {
	my $itemid = $_[0];
	my $lbscol = $_[1]; ## Spalte Lagerbestand
	my $slbscol= $_[2]; ## Spalte Lagerbestand Var
	my $ritemcnt= $_[3]; ## Referenz auf Itemcnt

	my $sqlstr;

#	plog "+++++$itemid|$lbscol|$slbscol|$$ritemcnt\n";
	

## Leere Artikelnummer geht nicht
	if (length($itemid) == 0) {return "";}

	$itemid =~ s/:\d+//g;   ## Listbox Kennung entfernen

   my $zeitbereich = get_zeitbereich_sql($itemid);

	my $subcatid  = get_subcat();
	my $ilbs ="";
	if (length($lbscol)) { $ilbs = ",$t_item.$lbscol "; }

	if ($subcatid >= 0) {
		$sqlstr = qq{SELECT $t_item.ITEMID $ilbs FROM $t_iscat, $t_item 
		WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_iscat.PGID = $t_item.PGID AND $t_iscat.SCID = }.int($subcatid).qq{ AND };
	} else {
		$sqlstr = qq{SELECT $t_item.ITEMID $ilbs FROM $t_item WHERE };
	}
	$sqlstr .= " ($t_item.ITEMID = \'".qdb($itemid)."\') ";
	if (length($zeitbereich)) {$sqlstr .= " $zeitbereich ";} 
#	plog "$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_231: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	my @token = $sth->fetchrow_array();
#	plog "-------------$res $token[0] $token[1]\n";
	my $hartikel = $token[0];
	my $lagerbestand = $token[1];
	$$ritemcnt = $lagerbestand; # leerer Lagerbestand wird nicht ausgewertet
	
# ist es ein Hauptartikelnummer ?	
	if ($subcatid >= 0) {
		$sqlstr = qq{SELECT $t_sitm.MITEMID FROM $t_sitscat, $t_sitm 
		WHERE $t_sitscat.ITEMID = $t_sitm.ITEMID  AND $t_sitscat.SCID = }.int($subcatid).qq{ AND };
	} else {
		$sqlstr = qq{SELECT $t_sitm.MITEMID FROM $t_sitm WHERE };
	}
	$sqlstr .= " $t_sitm.MITEMID = \'".qdb($itemid)."\' ";
#	plog "$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);

	if (!$sth->execute()) {plog "E,exec_sql_249: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	my @token = $sth->fetchrow_array();

#	plog "XXXXX2,$lagerbestand  $$ritemcnt $hartikel\n";
	if ($#token < 0) { ## ok, hat keine Varianten
	    ## Gross/Klein von Artikelnummer überprüfen
		if (length($hartikel) && ($hartikel eq $itemid)) {return $hartikel;}
	}

#	Varianten durchsuchen
	my $ilbs ="";
	if (length($slbscol)) { $ilbs = ",$t_sitm.$slbscol "; }

	if ($subcatid >= 0) {
		$sqlstr = qq{SELECT $t_sitm.ITEMID $ilbs FROM $t_sitscat, $t_sitm 
		WHERE $t_sitscat.ITEMID = $t_sitm.ITEMID  AND $t_sitscat.SCID = }.int($subcatid).qq{ AND };
	} else {
		$sqlstr = qq{SELECT $t_sitm.ITEMID $ilbs FROM $t_sitm WHERE };
	}
	$sqlstr .= " $t_sitm.ITEMID =  \'" . qdb($itemid) . "\' ";
#	plog "$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_279: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	my @token = $sth->fetchrow_array();
#	plog "@token\n";

	$$ritemcnt = $token[1] ; ## leerer Lagerbestand wird nicht ausgewertet
	## Gross/Klein von Artikelnummer überprüfen
    if (length($token[0]) && ($token[0] eq $itemid)) {return $token[0];}

#OL Tabellen
	!OL2_IS_ITEM_VALID!

#	$itemid = qdb($itemid); 
#	$ilbs ="";
#	if (length($lbscol)) { $ilbs = ",$t_itemol.$lbscol "; }


#	my $sqlstr = qq{SELECT $t_itemol.ITEMID $ilbs FROM $t_itemol WHERE $t_itemol.ITEMID = '$itemid'
#					 AND ($t_itemol.MERCHID =  $h_id) };
#	$sth=$dbh->prepare($sqlstr);
#	if (!$sth->execute()) {plog "E,exec_sql_390: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
#	my @token = $sth->fetchrow_array();
#	$$ritemcnt = $token[1] ; ## leerer Lagerbestand wird nicht ausgewertet
#   if (length($token[0]) && ($token[0] eq $itemid)) {return $token[0];}


#	my $ilbs ="";
#	if (length($slbscol)) { $ilbs = ",$t_sitmol.$slbscol "; }

#	$sqlstr = qq{SELECT $t_sitmol.ITEMID $ilbs FROM $t_sitmol WHERE ITEMID = '$itemid'};
#	$sth=$dbh->prepare($sqlstr);
#	if (!$sth->execute()) {plog "E,exec_sql_400: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
#	my @token = $sth->fetchrow_array();

#	$$ritemcnt = $token[1] ; ## leerer Lagerbestand wird nicht ausgewertet
#   if (length($token[0]) && ($token[0] eq $itemid)) {return $token[0];}

	return "";
}

sub get_db_user_value {
	my $col = $_[0];
	my $kdnr = $_[1];
	my $sqlstr = qq{SELECT $t_usr.$col FROM $t_usr WHERE  $t_usr.KUNDENNR = '$kdnr'}; 
	$sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_433: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	my @token = $sth->fetchrow_array();
	return $token[0];
}

# Falls es eine Variante ist, wird die Hauptarikelnummer zurückgegeben
sub get_vitem_item {
	my $vitemid = $_[0];
	my $subcatid  = get_subcat();

	if ($subcatid >= 0) {
		$sqlstr = qq{SELECT $t_sitm.MITEMID FROM $t_sitscat, $t_sitm 
		WHERE $t_sitscat.ITEMID = $t_sitm.ITEMID  AND $t_sitscat.SCID = }.int($subcatid).qq{ AND };
	} else {
		$sqlstr = qq{SELECT $t_sitm.MITEMID FROM $t_sitm WHERE };
	}
	$sqlstr .= " $t_sitm.ITEMID = \'".qdb($vitemid)."\' ";
#	plog "$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_279: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	my @token = $sth->fetchrow_array();
#	plog "@token\n";
	if (length($token[0])) {return ($token[0]);}
	return "";
}


#sortiert Artikelnummern nach Reihenfolge auf der Seite für Konfigurator
sub sort_new_cart_items {
	my $pgid = shift(@_);
	my @pcid = @_; 
	my %PCSID =();
	my $sqlstr;
	
	if ($#pcid <=0) {return @pcid;} # braucht nicht sortiert werden

	$pgid = int($pgid);
    
    for (my $i = 0; $i < scalar(@pcid); $i++) { $pcid[$i] = qdb($pcid[$i]); }
	
	my $pcidstr = join("','",@pcid); ## für SQL IN
	$pcidstr = "('$pcidstr')"; 
		
#  SID für Artikel ermitteln
	my $subcatid  = get_subcat();
	if ($subcatid >= 0) {
		$sqlstr = qq{SELECT $t_item.ITEMID, $t_item.SID FROM $t_iscat, $t_item 
		WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_iscat.PGID = $t_item.PGID AND $t_iscat.SCID = }.int($subcatid).qq{ AND };
	} else {
		$sqlstr = qq{SELECT $t_item.ITEMID, $t_item.SID FROM $t_item WHERE };
	}
	$sqlstr .= " ($t_item.ITEMID IN $pcidstr) AND ($t_item.PGID = ".int($pgid).") ORDER BY $t_item.SID";
#	plog "$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_231: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	while ((@token) = $sth->fetchrow_array()) {$PCSID{$token[0]} = int($token[1]);}
	if (scalar(keys(%PCSID)) == 0) { # keine Artikel gefunden
		# Varianten versuchen	
		if ($subcatid >= 0) { ## bei Subcatalog
			$sqlstr = qq {SELECT $t_sitm.ITEMID, $t_sitm.SID
			FROM $t_sitscat, $t_sitm WHERE (
			$t_sitm.ITEMID IN $pcidstr 
			AND $t_sitscat.ITEMID  =  $t_sitm.ITEMID) ORDER BY $t_sitm.SID
			};
		}
		else {
			$sqlstr = qq {SELECT $t_sitm.ITEMID, $t_sitm.SID
			FROM $t_sitm WHERE (
			$t_sitm.ITEMID IN $pcidstr) ORDER BY $t_sitm.SID
			};
		}
#		plog "D, $sqlstr \n";
		$sth=$dbh->prepare($sqlstr);
		if (!$sth->execute()) {plog "E,exec_sql_353: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	#	plog "D, $res \n";
		while (@token = $sth->fetchrow_array()) {$PCSID{$token[0]} = int($token[1]);}
	}
#	foreach $k (keys(%PCSID)) {
#		plog "$k $PCSID{$k}\n";
#	}
	@pcid = sort {$PCSID{$a} <=> $PCSID{$b}} @pcid; #sortieren
#	plog "@pcid\n";

	return @pcid;
}

sub read_voucher {
	my $sqlstr;
	my $subcatid  = get_subcat();
	if ($subcatid >= 0) {
		$sqlstr = qq{SELECT $t_item.ITEMID, $t_item.STAFM3, $t_item.STAFP4, $t_item.STAFP2  FROM $t_iscat, $t_item 
		WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_iscat.PGID = $t_item.PGID AND $t_iscat.SCID = $subcatid AND
		};
	} else {
		$sqlstr = qq{SELECT $t_item.ITEMID, $t_item.STAFM3, $t_item.STAFP4, $t_item.STAFP2 FROM $t_item WHERE };
	}
	$sqlstr .= qq{ $t_item.ITEMID like '}.qdb($KZGS).qq{%' AND ($t_item.STAFM4 = '1') };
#	plog "$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_326: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
    
    my @out = ();
	while (my $pRS = $sth->fetchrow_arrayref()) {
        my ($hartikel, $validFrom, $validUntil, $anzahl) = @$pRS;
#		 plog "--read_voucher-----------$hartikel, $validFrom, $validUntil |$anzahl|\n";
		# hat der Gutschein eine Anzahlbegrenzung
        if (length($anzahl)) { 
			next if ($anzahl <= 0);
		} 
        # Ist der Artikel schon gültig?
        if ($validFrom) {
            next if (time < $validFrom);
        }
        # Ist der Artikel noch gültig
        if ($validUntil) {
            next if (time > $validUntil);
        }
#		plog "-------------$hartikel, $validFrom, $validUntil\n";
        
        push(@out, $hartikel);
    }
    return @out;
}


# selectpattern:
# Reihenfolge enspricht ab Feld 9 den benutzerdefinierten Feldern
# Bei Varianten Feld 1 ArtikelNr. Feld2 Beschreibung Feld3-8 keine Bedeutung
# 0 keine Suche
# 1 Hauptartikel (LIKE)
# 2 Hauptartikel (exact)
# 4 Variante (LIKE)
# 5 Hauptartikel und Variante (LIKE)
sub searchdb {
    my @s;
    my $gog_search = 0;  ## Für google-Suchvorschläge 
    my $suggest_text = ""; ## Für google-Suchvorschläge
    my $syn_search = 0;
	my $umlaut_search = 0;
	my $selectpattern = $_[0];
	my $pvon= $_[1]; ## von Preisbereich
	my $pbis= $_[2]; ## bis
	$s[0] =to_entity($_[3]); ## erstes Suchwort
	$s[1] =to_entity($_[4]); ## zweites 
	$s[2] =to_entity($_[5]); ## drittes
	$s[3] =to_entity($_[6]); ## viertes
	$s[4] =to_entity($_[7]); ## 5.
	$s[5] =to_entity($_[8]); ## 6.
	$s[6] =to_entity($_[9]); ## 7.
	$s[7] =to_entity($_[10]); ## 8.
	my $templ = $_[11]; ## optional template, nur für SSP !!!!
	my $bufname = $_[12]; ## optional Buffername
	my $crossmode = $_[13]; ## Suche mit "oder"
	my $excl = $_[14]; ## Artikel ausschließen
	my $sortcol   = $_[15]; ## 0 keine 1 Preis , dann analog Reihenfolge in @names 
	my $sortorder = $_[16]; ## 0 aufsteigend, 1 absteigend
	my $suchort = int($_[17]);
    $gog_search = $_[18]; ## [0|1] Wenn 1 keine Wortvorschläge mehr suchen;
    $suggest_text = $_[19]; ## Wenn Wortvorschlag, zur Anzeige des Textes
    $syn_search = $_[20]; ##Synonymsuche!
    $umlaut_search = $_[21];
    my %params = (
        selectpattern => $selectpattern,
        price_start => $pvon,
        price_end   => $pbis,
        pArrSearchterms => [ @s ],
        template => $templ,
        buffername => $bufname,
        crossmode => $crossmode,
        exclude => $excl,
        sortcol => $sortcol,
        sortorder => $sortorder,
        suchort => $suchort,
        google_search => $gog_search,
        suggest => $suggest_text,
        synonymsearch => $syn_search
    );
    
	my $sqlstr;
	my $subcatid  = get_subcat();
	read_pages($subcatid); ## Seiten für __catalog__ lesen
    
	my @names =("$t_item.ITEMID","$t_item.DESCR","$t_item.ERG1","$t_item.ERG2","$t_item.ZTEXT","$t_item.DETAIL","$t_item.ERG3","$t_item.ERG4");
    my $suchortcond;
    
    my $preisbereich_varianten;
	
	my @flag;
    
    # Anzahl der maximal auszugebenden Suchergebnisse beschränken.
    # Verhindert u.U. extrem lange DB-Abfragen wenn zb nach "5 mm" gesucht wird.
    my $maxresults = 500;
    if (defined &Callback::searchdb_limit_results) {
        $maxresults = int(&Callback::searchdb_limit_results($maxresults, \@s));
    }
	
	if ($key != 4711471147) { ## nicht bei SB	
		plog "D,search:$selectpattern|$pvon|$pbis|$s[0]|$s[1]|$s[2]|$s[3]|sortorder:$sortorder,suchort:$suchort\n"; 
	}
	
	my $i=0; my $foundi=0; my $x;	my $k = 0;
    
	for($i=0; ($i < length($selectpattern)) && ($i < ($#extitemname + 8)) ;++$i) {
		$flag[$i] = substr($selectpattern,$i,1);
	}
	
	## Benutzerdef. Felder bei Artikel
	foreach my $i (@extitemname) { 
		push(@names,"$t_item.$i");
	}
	while (	$#flag < ($#extitemname + 8)) { ## 8 Standardfelder
		push(@flag,0); ## für benutzerdefinierte und nicht angegebene Felder auffüllen
	} 
	
	if ($subcatid >= 0) { ## bei Subcatalog
		# falls im Subkatalog Ersetzungen definiert sind
		# Subkatalogwerte in Suche aufnehmen
		foreach my $i (@extitemexname) { 
			if (($i eq "idescription") && ($flag[1])) {
				push(@names,"$t_iscat.$i"); 
				push(@flag,1);
			}	
			if (($i eq "xddescription") && ($flag[5])){
				push(@names,"$t_iscat.$i"); 
				push(@flag,1);
			}	
		}
	}
#	plog "search:@flag|@names|$selectpattern|$pvon|$pbis|$s[0]|$s[1]|$s[2]|\n"; 


	## Alle Seiten lesen, um nur Artikel auf vorhandenen Seiten anzuzeigen

	if ($subcatid >= 0) { ## bei Subcatalog
  	!STD_OR_OL2_SEARCH1!    
	} else {
	    $sqlstr="SELECT PGID, PPGID FROM $t_page";
	}
	$sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_352: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	while ((@token) = $sth->fetchrow_array()) {$PARENTPAGE{int($token[0])} = int($token[1]);}

#	UNION funktioniert erst ab MySql 4.0  --> deshalb zwei Abfragen
	$sqlstr = qq {
    SELECT PGID, PPGID
    FROM $t_page
    WHERE $t_page.PGID >= 14000000};
	$sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_361: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	while ((@token) = $sth->fetchrow_array()) {$PARENTPAGE{int($token[0])} = int($token[1]);}

	if ((length($s[0]) > 1) || (length($s[1]) > 1) || ($suchort > 0)) { ## 1 oder kein Zeichen nicht zulässig oder Suchort
		if ($subcatid >= 0) {
			$sqlstr = $itemex_sqlstr . qq { FROM $t_iscat, $t_item 
			WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_iscat.PGID = $t_item.PGID AND $t_iscat.SCID = $subcatid AND };
		} else {
			$sqlstr = $item_sqlstr . qq{ FROM $t_item WHERE };
		}
		my $cond;
		my $condempty = 0;
		my $condfound  = 0;

        # Verknüpfungen nicht ausgeben
        $cond .= " AND XISLINK=0 ";
        
        # Evtl. Zeitbereich überprüfen
        $cond .= get_zeitbereich_sql();

		# eigene Artikelnummer auf Detailseite ausschließen
		if (length($excl)) { $cond .= " AND NOT ($t_item.ITEMID = '$excl')";} 

		my $e = 0; my $k = 0;	
		my $args;
		if ($crossmode) {
			$cond = " (";
			my @w = split(/,/,$s[0]);
			foreach my $f (@flag) {
				if ($f) {
					for (my $l=0; $l <= $#w; ++$l) {
						if ($e) { $cond .= " OR $names[$k] = '$w[$l]' "; }
						else    { $cond .= " $names[$k] = '$w[$l]' "; }
			  			$args .= ",'$w[$l]'";
						++$e;
					}
				}
				++$k;
			}
			$cond .= ") ";
		} else {			
			$cond = " (";
			for (my $l=0; $l < 8; ++$l) {
				if (length($s[$l]) > 0) {
   					if (($l > 0) && ($l < 8)) {$cond .= ") AND (";}
					my $e = 0; my $k = 0;	
					foreach my $f (@flag) {
#							plog "D, $f $s[$l]\n";
							if (($f <= 3) && ($f > 0)) { ## 1. beiden bits für Hauptartikel
#								plog "D, $f $s[$l]\n";
								$condfound = 1;
								my $op = "LIKE";
								my $percent_b = "%";
								my $percent_e = "%";
								# Exacte Suche $f == 2, nur Anfang exakt $f==3
								if (($f & 3) == 2) {$op = "LIKE";$percent_b ="";$percent_e ="";}
								if (($f & 3) == 3) {$percent_b ="";$percent_e ="%";}
								if ($e) { $cond .= " OR $names[$k] $op '$percent_b$s[$l]$percent_e' "; }
								else    { $cond .= " $names[$k] $op '$percent_b$s[$l]$percent_e' "; }
								++$e;
						}
						++$k;
					}
				}
			}		
			$cond .= ") ";
			if (!$condfound) { ## falls leer
				$cond = "(1=1)";     ## true
				 ++$condempty;
			}
			
			if (length($pvon) || length($pbis)) { 
				$pvon = int($pvon || 0);
				$pbis = int($pbis || 999999999);
				$cond .= "!PRICERANGE!";
                $preisbereich_varianten = "!PRICERANGEVARIANTS!";
			} else {
				++$condempty;
			}
		}
		
		# Suche auf Kategorie(n) beschränken
		#$suchortcond;
#		main::plog("Suche mit suchort=$suchort\n");
		my $excludesuchort;
        my $mysuchort = $suchort;
		if ($mysuchort < 0) {
			$mysuchort =- $mysuchort;
			$excludesuchort = " NOT "; 
		}
		if ($mysuchort > 0) {
			my %seitenhash;
			$seitenhash{$mysuchort} = $mysuchort;
			getChildCategoriesRecursive($mysuchort, \%seitenhash);
			$suchortcond = " AND ( $t_item.PGID $excludesuchort IN (" . join(" , ", keys(%seitenhash)) . "))";
            $cond .= $suchortcond;
		} else {
			++$condempty;
		}
        
                
        my $sortstr;
		if ($sortcol > 0) {
            if ("!DBVEND!" eq "MySQL") { # geht nur bei MySQL
                unshift(@names,("$t_item.PRICE + 0.0")); 
            } else {
                unshift(@names,("$t_item.PRICE")); 
            }
            
            $sortstr = " ORDER BY $names[$sortcol -1]";	
			if ($sortorder > 0) {
				$sortstr .= " DESC"; 
			} else {				
				$sortstr .= " ASC";
			}	 
		}
        
        $sortstr = $sortstr || "!SEARCHORDER!";

		if ("!DBVEND!" eq "MySQL") { # geht nur bei MySQL
			if (length($args) && $crossmode) { # Sortierung wie Artikel id's bei Crossmode 
				$sortstr = " ORDER BY FIELD ($t_item.ITEMID $args) ASC "; ## ITEMID
			}
		}

		!STD_OR_OL2_SEARCH2!    
		
		## STD
		## $sqlstr .= $cond . get_user_cond(1) . " $sortstr";
		
		## OL2
		##STD_OR_OL2_SEARCH2 =" $sortstr =~ s/$t_item\\.//gs; \
		##my $user_cond = get_user_cond(1);\
		##$sqlstr .= $cond . $user_cond;\
		##$cond =~ s/$t_item\\./$t_itemol./gs;\
		##$user_cond =~ s/$t_item\\./$t_itemol./gs;\
		##$cond =~ s/$t_iscat\\.\\w+/''/gs;\
		##$sqlstrol = $itemol_sqlstr . \" FROM $t_itemol WHERE ($t_itemol.MERCHID = $h_id) AND \" . $cond . $user_cond;\
		##$sqlstr = \"( $sqlstr ) UNION ( $sqlstrol ) $sortstr\";\n";

## alt	## $sortstr =~ s/$t_item\.//gs;
		## $sqlstr .= $cond . get_user_cond(1);
		## $cond =~ s/$t_item\./$t_itemol./gs;
		## $cond =~ s/$t_iscat\./$t_iscatol./gs;
		## $sqlstrol = $itemol_sqlstr . " FROM $t_itemol WHERE " . $cond . get_user_cond(1); 
		## $sqlstr = "( $sqlstr ) UNION ( $sqlstrol ) $sortstr";

		if ($condempty < 3) { ## nur falls es auch eingrenzende Suchbedingungen gibt
            if (defined &Callback::searchdb_modify_sql_items) {
                my $resSql = &Callback::searchdb_modify_sql_items($sqlstr, \%params, \@userdefcallbackfields_item);
                if ($resSql) {
                    $sqlstr = $resSql;
                }
            }
			if (('!DBVEND!' eq 'MySQL') && "!DBMAXSEARCHITEMS!") {
				$sqlstr .= " LIMIT 0,!DBMAXSEARCHITEMS! ";
			}
#			plog "811zzz $sqlstr\n";

			$sth=$dbh->prepare($sqlstr);
			$sth->{'LongReadLen'} = 65530; 
			if (!$sth->execute()) {plog "E,exec_sql_430: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
#			plog "D, $res\n";
			%MITEMID = (); ## sorgt für eindeutige Artikel
			while ((@token = $sth->fetchrow_array()) && (scalar(keys(%MITEMID)) < $maxresults)) {
				my $found;  ## nur Artikel die auf vorhandenen Seiten stehen
				my $nr = $token[0];
#				plog "++++++++++++ $nr $token[1]\n";
				while (1) {
					if (defined $PARENTPAGE{$nr}) {$nr = $PARENTPAGE{$nr};}
					else {$found=0;last;}
					if (($nr==0) || ($nr==-1)) {$found=1; last;}
				}
				if ($found) {push_item(); ++$foundi;}
			}
            $sth->finish();
            
            # Wieder löschen, da das zunächst nur bei dieser einen Abfrage verwendet wird.
            @userdefcallbackfields_item = ();
		}
		
		
	}
# alle Listen lesen
	readList();

####### Suche in Varianten nur Artikelnummer und benutzerdef. Felder 
	my $condfound = 0;

	$cond = " (";
	my @snames =("$t_sitm.ITEMID","$t_sitm.DESCR","$t_item.ERG1","","","","","");
	## Benutzerdef. Felder bei Varianten (muss identisch mit Artikel sein!)
	foreach my $i (@extsitemname) { 
		push(@snames,"$t_sitm.$i"); 
	}
	
	for (my $l=0; $l < 8; ++$l) {
		if (length($s[$l]) > 0) {
   			if (($l > 0) && ($l < 8)) {$cond .= ") AND (";}
			my $e = 0; my $k = 0;	
			foreach my $f (@flag) {
#				plog "+++++ $snames[$k] $f \n";
				# f=4 Variantensuche in benutzerdefinierten Felder
				# für k=0 Artikelnummer gilt auch $f = 1 (kompatibilität)
				if ( (($k < 3) && ($f==1)) || (($f&12) == 4)) {
					$condfound = 1;
					my $op = "LIKE";
					my $percent = "%";
					if ($e) { $cond .= " OR $snames[$k] $op '$percent$s[$l]$percent' "; }
					else    { $cond .= " $snames[$k] $op '$percent$s[$l]$percent' "; }
					++$e;
				}
				++$k;
			}
		}
	}		
	$cond .= ") ";
	
	if (!$condfound) { ## falls leer
		$cond = "(1=1)";     ## true
	}
    $cond .= $suchortcond;
    
    # Evtl. Zeitbereich überprüfen
    $cond .= get_zeitbereich_sql();

#	plog "D,cond: $cond $condempty $s[0]\n";
# Varianten	
	if ((length($s[0]) > 1) && ($condfound)) { 
		# 1 oder kein Zeichen nicht zulässig
		if ($subcatid >= 0) { ## bei Subcatalog
			$sqlstr = qq {$itemex_sqlstr
			FROM $t_item, $t_iscat, $t_sitm WHERE (
								  $t_iscat.ITEMID  =  $t_item.ITEMID
								  AND $t_sitm.MITEMID = $t_iscat.ITEMID
                                  AND $t_iscat.SCID = $subcatid
								  AND $cond $preisbereich_varianten)
			};
		}
		else {
			$sqlstr = qq {$item_sqlstr
						FROM $t_item, $t_sitm WHERE (
						$t_sitm.MITEMID = $t_item.ITEMID
						AND $cond $preisbereich_varianten)
			};
		}
		$sqlstr .= get_user_cond(2);  ## SQL anhängen 

		if (('!DBVEND!' eq 'MySQL') && "!DBMAXSEARCHITEMS!") {
			$sqlstr .= " LIMIT 0,!DBMAXSEARCHITEMS! ";
		}

#		plog "912zzz $sqlstr\n";

		$sth=$dbh->prepare($sqlstr);
		$sth->{'LongReadLen'} = 65530; 
		if (!$sth->execute()) {plog "E,exec_sql_469: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
#		plog "D, $res \n";
		while ((@token = $sth->fetchrow_array()) && (scalar(keys(%MITEMID)) < $maxresults)) {
			my $found;  ## nur Artikel die auf vorhandenen Seiten stehen
			my $nr = $token[0];
#			plog "D, ++++++++++++++++++++++++ $nr \n";
			while (1) {
				if (defined $PARENTPAGE{$nr}) {$nr = $PARENTPAGE{$nr};}
				else {$found=0; last;}
				if (($nr==0) || ($nr==-1)) {$found=1; last;}
			}
			if ($found) {push_item(); ++$foundi;}
		}
        $sth->finish();
	}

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
		$sth->{'LongReadLen'} = 65530; 
		if (!$sth->execute()) {plog "E,exec_sql_513: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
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
	$sth->{'LongReadLen'} = 65530; 
	if (!$sth->execute()) {plog "E,exec_sql_530: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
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
                if (!length($bufname)) {
                    ## Zwangslogin nur bei normaler Suche und nicht für embedded search
                    show(3);
                }
				return;  
			}
		}
	} 

	#Suchaufruf für Rückkehr eintragen  nur bei normaler Suche
	if (!length($bufname)) {
		my $temp = qrawf($RAWF{'suchbegriff'});
		$pgid = "search" . $temp . ":" . $FORM{'suchkategorie'};
		# für shopcontrol
		$g_sstring = "$s[0] $s[1] $s[2] $s[4]";
		$g_foundi = $foundi;
	}
    
    #&Callback::before_read_template() if (defined &Callback::before_read_template);
    if (defined &Callback::modify_search_templates) {
        my @templates = &Callback::modify_search_templates(
            $pimage[$PGIDS_PAGEINDEX{7}], ## Nicht gefunden
            $template[$PGIDS_PAGEINDEX{7}], ## Normales Template
            $picon[$PGIDS_PAGEINDEX{7}] ## ASN Template
        );
        
        # Korrekte Rückgabe? Falls nicht, wird nichts geändert
        if (scalar(@templates) == 3) {
            ## Vorlagen Eintragen, sofern etwas angegeben wurde.
            $pimage[$PGIDS_PAGEINDEX{7}] = $templates[0] if (length($templates[0]) > 3);
            $template[$PGIDS_PAGEINDEX{7}] = $templates[1] if (length($templates[1]) > 3);
            $picon[$PGIDS_PAGEINDEX{7}] = $templates[2] if (length($templates[2]) > 3);
        }
    }
    
	if ($foundi==0) { ## Wenn keine Ergebnisse gefunden wurden.
######################################################### Umlautsuche
# Kleinbuchstaben werden in Grossbuchstaben gewandelt und damit erneut gesucht
        if ((($s[0] =~/^&_252;/) || ($s[0] =~/^&_246;/) || ($s[0] =~/^&_228;/)) && !$umlaut_search ){
			$umlaut_search = 1;
			$s[0] =~s/^&_252;/&_220;/;
			$s[0] =~s/^&_246;/&_214;/;
			$s[0] =~s/^&_228;/&_196;/;
            @words = @s;
            searchdb($selectpattern,$pvon,$pbis,
                 $words[0],$words[1],$words[2],$words[3],$words[4],$words[5],$words[6],$words[7],'',
                 "","","",$sortcol,$sortorder,$suchort, $gog_search, $new_shtm, $syn_search); ## Neue Suche mit Vorschlägen von google anstoßen

            return; ## durch rekursiven Aufruf 2 Suchen aktiv. Abbruch der ergebnislosen 1. Suche.
        }

	
######################################################### TOLERANTE SUCHE!
        if (!SYN_SEARCH! && !length($templ) && $syn_search == 0){
            require Ibouser;
            $syn_search = 1;
            my $str = join(" ",@s);
            $str =~ s/&_([0-9][0-9][0-9]);/pack("C",$1)/eg;
            my $new_s = lookup_synonyms($str); ## Rückgabe: Wenn vorhanden Synonyme zu Suchworten
            $new_shtm = trans3($new_s);
            $new_shtm = qq |<span>$new_shtm</span>|;
            my @words = split(" ", trans2($new_s));
            if (length($new_s) < 2)
            {
                @words = @s;
            }
            $new_s = qform($new_s);
            $RAWF{'suchbegriff'} = $new_s;
            
            searchdb($selectpattern,$pvon,$pbis,
                 $words[0],$words[1],$words[2],$words[3],$words[4],$words[5],$words[6],$words[7],'',
                 "","","",$sortcol,$sortorder,$suchort, $gog_search, $new_shtm, $syn_search); ## Neue Suche mit Vorschlägen von google anstoßen
                 
            return; ## durch rekursiven Aufruf 2 Suchen aktiv. Abbruch der ergebnislosen 1. Suche.
           
        }
        if (!GOG_SEARCH! && !length($templ) && ($gog_search == 0) && length("!FUZZYSERVER!") ){    
            require Ibouser;
            $gog_search = 1; ## Abbruchbedingung für Rekursion setzen
            my $str = join(" ",@s); ## Alle Suchworte holen, durch Leerzeichen trennen
            $str =~ s/&_([0-9][0-9][0-9]);/pack("C",$1)/eg; ## z.B.  &_252; ersetzen nach Umlaute
            
            my ($new_s, @new_shtm) = suggest_words($str); ## Aufruf suggest -> Vorschläge von Google werde zurückgegeben     
            if($new_s ne ""){	## Keine Vorschläge, keine neue Suche anstoßen!	          
				if ($#new_shtm > 0) { #mehr als ein Ergebnis
					push(@ssp::FUZZYSEARCH,@new_shtm);
				} else { # genau ein Ergebnis  
					#$new_shtm = trans3($new_shtm);  ## transformieren nach z.B. -> &#256; für Darstellung in Html-Vorlage
					my @words = split(" ", trans2($new_s)); ##Ergebnisse in eine Liste schreiben für den Datenbankzugriff
					$new_s =~ s/\s+/ /g; ## Wenn mehrere Leerzeichen aufeinander folgen, auf EINS reduzieren
					$new_s = qform($new_s);
					$RAWF{'suchbegriff'} = $new_s; ##Umsetzen des Formularfeldes
					require "Ibossp.pm";
					push(@ssp::FUZZYSEARCH,$new_s);
		           
					#$new_shtm = qq|<span>$new_shtm</span>|; ## Für eventuelle Formatierungen
					searchdb($selectpattern,$pvon,$pbis,
						$words[0],$words[1],$words[2],$words[3],$words[4],$words[5],$words[6],$words[7],'',
						"","","",$sortcol,$sortorder,$suchort, $gog_search, $new_s, 1); ## Neue Suche mit Vorschlägen von google anstoßen
		                 
					return; ## durch rekursiven Aufruf 2 Suchen aktiv. Abbruch der ergebnislosen 1. Suche.
				}
            }
        }
        
#########################################################
        if (!length($bufname)) {	
            &createShopPage($catalog_home .  "/" . $pimage[$PGIDS_PAGEINDEX{7}],$bufname,'','', $suggest_text); 
        } ## Buffer bleib leer
	} else { 
        my $nCurASNLevel = int($FORM{asnlevel});
        my $bDone = 0;
        
        if (!length($bufname) && (length($picon[$PGIDS_PAGEINDEX{7}]) > 1) && !ASN!) {
            if ($foundi >= !ASNSTART!) {
                ## zuviele Ergebnisse, ASN aktivieren
                my $uniquePages = &buildASNData($nCurASNLevel);
                
                if ((scalar(keys(%asn_result)) > 1) || ($uniquePages > 1)) { # Mehr als eine Kategorie? Ansonsten ASN beenden und Artikel direkt ausgeben
                    ## Falls keine Artikel auf Seite vorhanden sind oder die Gruppierung der Kategorien aktiv ist:
                    ## Index-Seite anzeigen mit (gruppierten) Kategorien
                    ## Andernfalls werden Suchergebnisse ausgegeben (per Suchergebnisseite weiter unten)
                    if (($ASN_ITEMSINCAT{$FORM{'suchort'}} == 0) || (!ASNSUB!)) { # 
                        $templ = $picon[$PGIDS_PAGEINDEX{7}];
                        &createIndexPage($catalog_home .  "/" . $templ,1,$bufname,'', $suggest_text); ## Kennzeichen für Suchen
                        $bDone = 1;
                    }
                }
            }
        }
        
        if (!$bDone) {
            # Normale Suchergebnisseite
            %asn_result = ();
            if (!length($templ)) {
				$templ = $template[$PGIDS_PAGEINDEX{7}];
			}
			&createShopPage($catalog_home .  "/" . $templ,1,$bufname,'', $suggest_text); ## Kennzeichen für Suchen
        }	
	}
	if (!length($bufname)) { ## nur bei normaler Suche loggen
		$g_sstring =~ tr/,/./; ## Feldtrenner raus
		my $txt= sprintf "S,%s,%s,%d,%s,%d,%s,%d,%s,%s\n",$args[0],$g_sstring,$foundi,$host,$acttime,$browser,$h_id,$my_kundennr,$main::key;
	    plog($txt);	
  	    plog_db("S",$args[0],$main::key,$g_sstring,$foundi,$host,$acttime,$browser,$h_id,$my_kundennr,$g_wkprodsum,$g_adsource);
	}
}

# Gibt Array zurück mit allen Vaterseiten zur angegeben Kategorie bis zum angegebenen Level
# (exklusive Startseite, inklusive der angegebenen Kategorie)
# maxlevel=0: alles, maxlevel=1: Nur Hauptkategorie ausgeben, etc.
sub getParentCategories {
    my $pgid = shift;
    my $maxlevel = shift;
    
    my @pages = ($pgid);
    my $curpgid = $pgid;
    my $ppgid = $parent_pagenr[$PGIDS_PAGEINDEX{$curpgid}];
    while (($ppgid != 0) && ($curpgid != $ppgid)) {
        unshift(@pages, $ppgid);
        $curpgid = $ppgid;
        $ppgid = $parent_pagenr[$PGIDS_PAGEINDEX{$curpgid}];
    }
    
    if ($maxlevel && (scalar(@pages) > $maxlevel)) {
        # Vaterseiten auf $maxlevel beschränken
        splice(@pages, $maxlevel);
    }
    
    return @pages;
}

sub buildASNData {
    my $nJoinOnLevel = shift;
    my $bHaveToGroupResults = 0;
    my $k=0;
    my $delim = lang::get("TEXT210");
   
    ## Enthält nur Seiten, die auch wirklich Artikel enthalten
    my %visiblepgids;
   
    ## Enthält Arrays der schon festgestellten Vaterseiten für den jeweiligen Key (Seite)
    ## Grund: ansonsten müssten bei 1000 gefundenen Artikel auf einer Seite, 1000x die Vaterseiten neu bestimmt werden,
    ## damit die Anzahl der Suchergebnisse in den Vaterseiten inkrementiert werden kann.
    ## Hiermit reicht es, das entsprechende Array zu durchlaufen
    my %tracedpages;
    
    ## Seitennummern, die Suchergebnisse enthalten
    my %chk;
   
    ## Globale Variable, enthält die Anzahl der Artikel einer Seite
    our %ASN_ITEMSINCAT = ();
   
#   my @debug;

    ## Bestimmen, ob die Kategorien zusammengefasst werden müssen
    ## Dazu wird geprüft, ob Artikel von mehr als ASNSUBSTART Seiten auftauchen
    if (!ASNSUB!) {
        
        for (my $i = 0; $i < scalar(@itemid); $i++) {
            my $pgid = $ipagenr[$i];
            if (($pgid > 0) && ($xdimage[$i] ne "-1")) { ## keine Startseite und keine Varianten
                $chk{$pgid} = 1;
            }
            if (scalar(keys(%chk)) >= !ASNSUBSTART!) {
                $bHaveToGroupResults = 1;
                last;
            }
        }
        
        if ($bHaveToGroupResults) {
            #ssp::trace("have to group results... more than !ASNSUBSTART! categories.\n");
        } else {
            $nJoinOnLevel = -1; # Alles ausgeben
            #ssp::trace("do not have to group results... less than !ASNSUBSTART! categories.\n");
        }
    } else {
        $nJoinOnLevel = -1; # Alles ausgeben
    }

    foreach my $itid (@itemid) {
#       push(@debug, "item=$itid; pgid=$ipagenr[$k]");
        my $pgid = $ipagenr[$k];
		if (($pgid > 0) && ($xdimage[$k] ne "-1")) { ## keine Startseite und keine Varianten
            if (!defined $ASN_ITEMSINCAT{$pgid}) {
                $ASN_ITEMSINCAT{$pgid} = 1;
            } else {
                $ASN_ITEMSINCAT{$pgid}++;
            }
            
            my @ppages = getParentCategories($pgid, $nJoinOnLevel + 1);
            ## Alle Seiten im Kategoriepfad anapssen
            foreach my $ppage (@ppages) {
                $CATCOUNT{$ppage}++;
            }
            
            if (!defined $tracedpages{$pgid}) { # Hatten wir schon einen Artikel von dieser Seite?
                # Nein, Pfad neu bestimmen und speichern
                my $lastValidPgid = $ppages[scalar(@ppages)-1]; # Die letzte gültige Seite, relevant wenn zusammengefasst wurde.
                $visiblepgids{$lastValidPgid} = $lastValidPgid;
                @{$tracedpages{$lastValidPgid}} = @ppages;
            }
		}
        ++$k;
    }
   
    buildPageArray();

    # Aufbereiten der gefundenen Kategorien zur Ausgabe
    my @sortable;
    LOOP: foreach my $pgid (keys(%visiblepgids)) {
        my $index_ref = $PGIDS_PAGEINDEX{$pgid};
        
        ## Befinden wir uns schon in einer Unterkategorie der ASN-Suche?
        if (defined $FORM{"asnlevel"}) {
            if ($pgid == $FORM{"suchort"}) {
                ## Aktuell angezeigte Kategorie nicht nochmal aufführen
                next LOOP;
            }
        }

        ## Gespeicherter Kategoriepfad für Seite $pgid
        my @path = @{$tracedpages{$pgid}}; 
        for (my $i = 0; $i < scalar(@path); $i++) {
            ## Seitenid überschreiben mit Seitentitel
            $path[$i] = $ptitle[$PGIDS_PAGEINDEX{$path[$i]}];
        }
        
        ## Speichern des auszugebenden Textes für die aktuelle Kategorie
        $asn_result{$index_ref} = 
			"<span class=\"asn_path\">" . 
			join("<span class=\"asn_delim\">$delim</span>", @path) . 
			"</span>&nbsp;<span class=\"asn_score\">($CATCOUNT{$pgid})</span>";
        
        ## Diese Struktur dient zum Sortieren, $index_ref muss dazu an der gewünschten Stelle im 
        ## Array @ref_pages eingetragen werden, damit auch andere Identifier wie zb __seite__ oder __image__ funktionieren
        push(@sortable, 
            {
                index_ref => $index_ref, 
                pval => \$asn_result{$index_ref},
                pcount => $CATCOUNT{$pgid}
            }
        );
    }
   
    if (!ASNSORTBYCOUNT!) {
        # Nach Anzahl gefundener Artikel sortieren (absteigend)
        @sortable = sort { $b->{pcount} <=> $a->{pcount} } @sortable;     
    } else {
        # Nach Namen (ganze Pfadbezeichnung) sortieren
        @sortable = sort { lc(${$a->{pval}}) cmp lc(${$b->{pval}}) } @sortable;     ## Bez. aufst.
    }
    

    # Refs in globalem Array @ref_pages speichern
    foreach my $p (@sortable) {
        push(@ref_pages, $p->{index_ref});
    }
    
    return scalar(keys(%chk));
}

sub getChildCategoriesRecursive {
	my $catid = int(shift);
	my $pOutHash = shift;
	if ($catid == 0) {return;} ## Suche über alle Seiten nicht erlaubt
	 
	$pOutHash->{$catid} = $catid;
	
	for (my $i = 0; $i < scalar(@main::ppagenr); $i++) {
		my $nextpgid = $main::ppagenr[$i];
		my $nextppgid = $main::parent_pagenr[$i];
		#main::plog("$main::ppagenr[$i] -- $main::parent_pagenr[$i]\n");
		if (($nextppgid == $catid) && (!defined $pOutHash->{$nextpgid})) {
			getChildCategoriesRecursive($nextpgid, $pOutHash);
		}
	}
	
}

# Aufruf über UserID per Cookie
sub isuserallowed {
	my $userid = $_[0];
	my $md5pw = $_[1]; ## optional für Cookie
    my $check_cookie =$_[2];
	my $found = readUser($userid);
#	require Ibolib;
#	my $t = Ibolib::make_md5($u_passwd[0]);
	if ($check_cookie) {
        if ($main::gMD5PWD) {
            # Passwort muss nicht nochmals verschlüsselt werden, 
            # da es schon verschlüsselt in der DB eingetragen wurde.
            if ($md5pw ne $u_passwd[0]) {
                return 0; ##md5 stimmt nicht überein
            }
        } else {
            require Ibolib;
            my $pw = Ibolib::make_md5($u_passwd[0]);
            if ($md5pw ne Ibolib::make_md5($u_passwd[0])) {
                return 0; ##md5 stimmt nicht überein
            }	
        }
	}
	if ($NOCOOKIE[0]) {return 0;}
	else {return $found;}
}


sub readUser {

    my $userid = $_[0];  #UserID
	my $mail   = $_[1];  #EMail
	my $kdnr   = $_[2];  #Kundennr
	my $passw  = $_[3];  #Passwort für Vertreter
 	my $sqlstr;
	my $ucnt = 0;

	@u_anrede = ();@u_vorname = (); @u_name = ();@u_firma = ();@u_ort = ();@u_PLZ = ();
	@u_strasse = ();@u_email = ();@u_tel = ();@u_fax = ();@u_LKZ  = ();@u_login = ();
	@u_passwd = ();@u_rabatt = ();@u_haendlerid = ();@u_subcatid = ();@u_kundennr = ();
	@u_pfaktor = (); @u_ctype = ();
	foreach $i (@extusername) {@$i = ();}

	plog "D,readUser:$userid,$mail,$kdnr\n"; 

	## User finden
	if ($userid || $mail || $kdnr || $passw) {
		my $whereclause;
		if ($userid) {$whereclause = "LOGIN = '" . qdb($userid) . "'";}
		if ($mail) {$whereclause = "EMAIL = '" . qdb($mail). "'";}
		if ($kdnr) {$whereclause = "KUNDENNR = '" . qdb($kdnr) . "'";}
		if ($passw) {$whereclause = "PASSWORD = '" . qdb($passw) . "' AND CTYPE = 3";}
		$sqlstr = qq { SELECT
			  ANREDE,VORNAME,NAME,FIRMA,ORT,PLZ,STRASSE,EMAIL,
			  TEL,FAX,LKZ,LOGIN,PASSWORD,RABATT,HAENDLERID,SUBC,KUNDENNR,PFAKTOR,CTYPE
			  !EXTUSERNAME_QRY!
			  FROM $t_usr WHERE $whereclause };
!OL2_USERQUERY!
#		plog "readuser: $sqlstr\n";
		$sth=$dbh->prepare($sqlstr);
		$sth->{'LongReadLen'} = 65530;
   	    if (!$sth->execute()) {plog "E,exec_sql_607: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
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
			push(@u_ctype,$token[18]);
			my $c = 19;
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
	my $sqlstr = "SELECT SESSIONID FROM $t_usrdyn WHERE KUNDENNR = '" . qdb($userid) . "'";
#	plog "$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_653: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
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
		$sqlstr = "UPDATE $t_usrdyn SET SESSIONID = '" . qdb($key) . "'  WHERE KUNDENNR = '" . qdb($userid) . "'";
	} else {
		$sqlstr = "INSERT INTO $t_usrdyn (KUNDENNR,SESSIONID) VALUES ('" . qdb($userid) . "','" . qdb($key) . "')";
	}
#	plog "$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_678: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
}



sub readHaendler {
    my $haendlerid = int($_[0]); ##HaendlerID numerisch
 	my $sqlstr;
	my $haendlerfound = 0;
	## Haendler finden
	my $select = qq {SELECT  EMAIL, EMAILREPLY, MERCH_ACK,
				ID, CUST_ACK, LOGO, NAME , URL, ZUSTATZ,CSUBJ,MSUBJ,STANDARD,SUBC,
				IMPRESSUM, IMPDATEI,
				RIANZ ,  RSATZ, RTEXT , RAB ,
				VKIANZ , VKBET ,VKTEXT ,VKBIS ,
				MKIANZ , MKBET , MKTEXT , MKBIS ,
				ZKIANZ , BDVORL , USTINAZ , NETTO,
				EMAIL2, MERCH_ACK2, FORMEMAIL, DEFUSER
                !EXTMERCHNAME_QRY!
				FROM $t_merch };

    !MD_CODE_READHAENDLER!
                
	if (length($haendlerid) && !$haendlerfound) {				
		$sqlstr = $select . "WHERE ID = '$haendlerid'";
		$sth=$dbh->prepare($sqlstr);
#		plog "$sqlstr\n";
		$sth->{'LongReadLen'} = 65530;
		if (!$sth->execute()) {plog "E,exec_sql_701: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
		while ((@token) = $sth->fetchrow_array()) {
			set_haendler();
			$haendlerfound = 1;
		}
	}
	if ((!$haendlerfound) || (!length($haendlerid)) )  { ## defaulthaendler nehmen
		$sqlstr = $select . "WHERE STANDARD = '1'";
		$sth=$dbh->prepare($sqlstr);
		$sth->{'LongReadLen'} = 65530;
		if (!$sth->execute()) {plog "E,exec_sql_711: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
		while ((@token) = $sth->fetchrow_array()) {
			set_haendler();
#		 plog " readhaendler 0: $h_subcatid \n";
		}
	}
}

sub readHaendler_UserdefFieldsOnly {
    my $haendlerid = int($_[0]); ##HaendlerID numerisch
    
    if (!scalar(@main::extmerchname) || !length($haendlerid)) {
        return 0;
    }
    
 	my $sqlstr;
	my $haendlerfound;
	## Haendler finden
	
	if (length($haendlerid)) {				
    	my $sqlstr = "SELECT " . join(",", @main::extmerchname) . " FROM $t_merch WHERE ID = '$haendlerid'";
		$sth=$dbh->prepare($sqlstr);
#		plog "$sqlstr\n";
        $sth->{'LongReadLen'} = 65530;
		if (!$sth->execute()) {plog "E,exec_sql_701: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
		while ((@token) = $sth->fetchrow_array()) {
			my $c = 0;
            foreach my $i (@extmerchname) {
                #push(@$i,$token[$c]);
                my $varname = "h_$i";
                $$varname = $token[$c];
    			#plog "readmerch($i):$token[$c]~$$i\n";
                ++$c;
  				## Steuersätze für diesen Händler überschreiben
       			if (($i eq 'XMODIFYTAX') && length($h_XMODIFYTAX))  {
					@g_val_add_tax = split(/,/,$h_XMODIFYTAX); ## Kommagetrennte Liste
       			}
  				## Währung für diesen Händler überschreiben
       			if (($i eq 'XMODIFYCUR') && length($h_XMODIFYCUR))  {
					$g_currencyid = int($h_XMODIFYCUR);
					cart_write_var("curc",$g_currencyid);
       			}
            }
		}
	}
    
    return 1;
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

        my $c = 35;
        foreach my $i (@extmerchname) {
            #push(@$i,$token[$c]);
            my $varname = "h_$i";
            $$varname = $token[$c];
			#plog "readmerch($i):$token[$c]~$$i\n";
            ++$c;
        }
        
#		 plog "0: $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|\n";
#		 plog "0: $token[8]|$token[9]|$token[10]|$token[11]|$token[12]|$token[13]|$token[14]|$token[15]|\n";
}

# Seiten in globale Felder einlesen
sub read_pages {
    my $subcatid =$_[0];
    my $pagnr = $_[1]; # nur eine bestimmte Seite lesen
	# schon mal eingelesen ?
	if ($#ppagenr >=0) {return;}
	my ($sqlstr,$insert,$insertol);

	if ($subcatid >= 0) { # bei Subcatalog
		if (length($pagnr)) {
				$insert =  " AND $t_page.PGID = " . int($pagnr);
				$insertol =  " AND $t_pageol.PGID = " . int($pagnr); 
		}
		$insertol .= " AND $t_pageol.MERCHID = $h_id";

		$sqlstr= qq {SELECT $t_page.PGID, PPGID, $t_page.DESCR, $t_page.TEMPL, IMG, $t_page.TITLE, ICON,
		$t_pscat.TEMPL, $t_pscat.TITLE, $t_pscat.DESCR  !EXTPAGENAME_QRY!  !EXTPAGEEXNAME_QRY!
		FROM $t_page, $t_pscat
		WHERE $t_page.PGID = $t_pscat.PGID AND  $t_pscat.SCID = $subcatid $insert ORDER BY SID,$t_page.PGID};
!OL2_PAGEUNIONa!
	} else {
		if (length($pagnr)) {
			  $insert =  " WHERE $t_page.PGID = " . int($pagnr);
		}
	    $sqlstr="SELECT PGID, PPGID, DESCR, TEMPL, IMG, TITLE, ICON ,'','','' !EXTPAGENAME_QRY! FROM $t_page $insert ORDER BY SID,PGID";
	}
	$sth=$dbh->prepare($sqlstr);
	$sth->{'LongReadLen'} = 32300; 
	if (!$sth->execute()) {plog "E,exec_sql_755: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
#	plog "D,SQL: $sqlstr\n";
	while ((@token) = $sth->fetchrow_array()) {
  		 if (defined &Callback::can_display_page) { # Soll die Seite dargestellt werden ?
  			if (!Callback::can_display_page(\@token)) { ## Alle tocken als referenz
  				next; ## Nichts ausgeben
  			}
  		 }
		 !OL2_PAGEUNIONb!
		 push(@ppagenr,int($token[0]));
		 push(@parent_pagenr,int($token[1]));
		 push(@pdescription,$token[2]);
		 push(@template,$token[3]);
		 push(@pimage,$token[4]);
		 push(@ptitle,$token[5]);
		 push(@picon,$token[6]);
# Vorlage aus Subkatalog
	     if ($token[7]) {pop(@template);push(@template,$token[7]);}
	     if ($token[8]) {pop(@ptitle);push(@ptitle,$token[8]);}
	     if (($token[0]< 10) && ($token[0] != 0))  { # für WK, Meldungen etc.
            # 3. Vorlage (zb ASN-Suchergebnisse) geht nach @pcion
            if ($token[8]) {pop(@picon);push(@picon,$token[8]);}
			if ($token[9]) {pop(@pimage);push(@pimage,$token[9]);}
		} else {			
			if ($token[9]) {pop(@pdescription);push(@pdescription,$token[9]);}
		}
		 $c = 10 + !OL2_INDEXOFFSET!;
		 foreach $i (@extpagename) {
			my $n = "pg_$i";
			push(@$n,$token[$c]); ##benutzerdef. Variablen für Seiten  pg_NAME
			++$c;
		 }
		 foreach $i (@extpagename) { ## Evtl. durch Subkatalog ueberschreiben
			my $n = "pg_$i";
			if (length($token[$c])) {
				pop(@$n);
				push(@$n,$token[$c]); ##benutzerdef. Variablen für Subkatalog Seiten
			} 
			++$c;
		 }

#plog "D,0: $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|$token[8]|$token[9]|$token[10]|$token[11]|\n";
	}
}



## myreadCatalog ###########################################################
sub myreadCatalog	{

    my $pgid = $_[0]; ##Seite
    my $itid = $_[1]; ##Artikel Aufzählung 
	my $mode = $_[2]; ##0 = Seite lesen, 1 = Detail-Seite lesen 2 = Warenkorblesen
	my $sqlstr;
	my @tocken;

	# Subcatalog bestimmen
	my $subcatid = get_subcat();

#	plog "D, my_read_catalog: h_subcatid $h_subcatid ,my_subcatid $my_subcatid, subcatid $subcatid \n";
	## Alle Seiten lesen
	read_pages($subcatid);

	# Seite über Namen (Titel) aufrufen
	if ($pgid =~ /^byname/) {
	  $pgid =~ s/^byname//;
	  my $i = 0;
	  foreach my $p (@ptitle) {
		if (($p eq $pgid) && ($ppagenr[$i] < 1400000000)) {$pg=$i; last;} ++$i;}
	  $pgid = $ppagenr[$i];
	  $ssp::pgid = $pgid; ## auch für SSP aktualisieren
	} 
#	plog "INPUT: $itid \n";
	$pgid = int($pgid); ## nur int Werte erlaubt
	 
	if (($mode >= 0) && ($#llistid < 0)){
# alle Listen lesen
		readList();
	}

	# Für Warenkorb
	if ($mode==2) {
		if (length($itid)) {
			#Varianten einlesen
			if ($subcatid >= 0) { # für Subkatalog
				# falls im Subkatalog Erstezungen für Huaptartikelbeschreibung
				# definiert sind
				my $addidescription;
				foreach my $i (@extitemexname) { 
					if ($i eq "idescription") {
						$addidescription = ", $t_iscat.$i"; 
					}
				}	
				$sqlstr = $sitem_sqlstr_cart .
						  qq { ,$t_iscat.MODI, $t_sitscat.PRICE, $t_sitscat.DESCR $addidescription
						  FROM $t_sitm, $t_iscat, $t_sitscat, $t_item WHERE $t_sitm.ITEMID IN ($itid)
						  AND $t_sitm.ITEMID  =  $t_sitscat.ITEMID
						  AND $t_sitm.MITEMID = $t_iscat.ITEMID 
						  AND $t_sitscat.SCID = $subcatid AND $t_iscat.SCID = $subcatid
						  AND $t_item.ITEMID = $t_sitm.MITEMID
						  ORDER BY $t_sitm.SID};
!OL2_SITEMUNION2!			
			} else {
				$sqlstr = $sitem_sqlstr_cart .	
						  qq{ FROM $t_sitm, $t_item 
						  WHERE $t_sitm.ITEMID IN ($itid) 
						  AND $t_item.ITEMID = $t_sitm.MITEMID
						  ORDER BY $t_sitm.SID};
			}
			$sth=$dbh->prepare($sqlstr);
			$sth->{'LongReadLen'} = 65530; 
#			plog "----$sqlstr \n";
			if (!$sth->execute()) {plog "E,exec_sql_866: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
			%VITEMID=(); ## test der Eindeutigkeit
			while (@token = $sth->fetchrow_array()) {
				push_vitem();
			}
		}
		
		readZahlungssysteme();
	}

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

    
    my $skipItems = 0;
    
    ## Mithilfe dieses Callbacks kann das Einlesen der Artikel einer Seite unterbunden werden.
    ## Hilfreich zb bei Filterseiten bei denen alle Artikel auf einer Seite liegen, aber die komplette Ausgabe von eigenen Scripten realisiert wird.
    ## In diesem Fall ist das Einlesen hier unnötig und kostet teilweise sehr viel Zeit bei mehreren 1000 Artikeln auf der Seite.
    if (defined &Callback::myreadCatalog_skipItems) {
        $skipItems = Callback::myreadCatalog_skipItems($pgid, $itid);
    }

    if (!$skipItems) {
        ## Artikel lesen
        if (length($pgid)) { # für eine Seite

            my $stdorder;
            my $user_cond = get_user_cond(4);  ## SQL anhängen 
            if (!($user_cond =~ /ORDER\s+BY/i)) { ## wenn kein ORDER BY enthalten, nach SID sortieren
                $stdorder = "ORDER BY $t_item.SID";
            } 
            
            if ($subcatid >= 0) { # für Subkatalog
                $sqlstr=$itemex_sqlstr . qq { FROM $t_iscat, $t_item
                WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_iscat.PGID = $pgid
                AND $t_item.PGID=$pgid AND SCID = $subcatid  $zeitbereich $user_cond $stdorder};
    !OL2_ITEMUNION1!			
            } else { # für Standardkatalog
                $sqlstr=$item_sqlstr . qq { FROM $t_item WHERE 
                (PGID = $pgid) $zeitbereich $user_cond $stdorder};
            }
        }
        if (length($itid)) {  ## für einen oder mehrere Artikel (Warenkorb) , oder Detail
            $y_sql ="";
            if ($mode == 2) { ## auch Hauptartikel zu Varianten
                    for $p (@ipagenr) { ## Itemreferenz = @ipagenr
                    $y_sql.="\'$p\',";} ## für SQL Abfrage
                    $y_sql=substr($y_sql,0,length($y_sql) - 1);
            } 
            if (length($y_sql)) {$y_sql=$itid .','.$y_sql;}
            else {$y_sql=$itid;}

            my $user_cond = get_user_cond(3);  ## SQL anhängen 
    #		plog "######## $user_cond\n";
            
            if ($subcatid >= 0) { ## für Subkatalog
                $sqlstr= "( " . $itemex_sqlstr . qq { FROM $t_iscat, $t_item
                WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_item.ITEMID IN ($y_sql) AND SCID = $subcatid  AND XISLINK=0 $user_cond) };
    !OL2_ITEMUNION2a!			
            } else {
                $sqlstr=$item_sqlstr . qq { FROM $t_item WHERE ITEMID IN ($y_sql)  AND XISLINK=0 $user_cond ORDER BY SID};
    !OL2_ITEMUNION2b!
            }
                
        }
        if (length($pgid) || length($itid)) { ## Artikelabfrage

            if (('!DBVEND!' eq 'MySQL') && "!DBMAXPAGEITEMS!") {
                $sqlstr .= " LIMIT 0,!DBMAXPAGEITEMS! ";
            }

    #		plog "-----$sqlstr \n";
    #		plog "1757zzz $sqlstr\n";

            $sth=$dbh->prepare($sqlstr);
            $sth->{'LongReadLen'} = 65530; 
            if (!$sth->execute()) {plog "E,exec_sql_959: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
    #		plog "D, $res \n";
            %MITEMID = (); ## sorgt für eindeutige Artikel
            while (@token = $sth->fetchrow_array()) {
                push_item(0,($mode==2) || ($mode==1)); ##Sonderbehandlung Gutscheine
            }
        }
        # Subartikel finden zu Artikeln 
        if ((($mode >= 0) && ($mode < 2))){
            $y_sql ="";
            if (($mode == 0) && ($#itemid >= 0)) { # Seitenabfrage mit Artiklen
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
                              qq { ,$t_iscat.MODI,$t_sitscat.PRICE,$t_sitscat.DESCR
                              FROM $t_sitm, $t_iscat, $t_sitscat WHERE $t_sitm.MITEMID IN ($y_sql)
                              AND $t_sitm.ITEMID  =  $t_sitscat.ITEMID
                              AND $t_sitm.MITEMID = $t_iscat.ITEMID 
                              AND $t_sitscat.SCID = $subcatid AND $t_iscat.SCID = $subcatid
                              ORDER BY $t_sitm.SID};
    !OL2_SITEMUNION1!			
                } else {
                    $sqlstr = $sitem_sqlstr	.	
                              qq{ FROM $t_sitm, $t_item WHERE $t_sitm.MITEMID IN ($y_sql)
                              AND $t_sitm.MITEMID = $t_item.ITEMID
                              ORDER BY $t_sitm.SID}; 
                }
    #			plog "----$sqlstr | $y_sql\n";
                $sth=$dbh->prepare($sqlstr);
                $sth->{'LongReadLen'} = 65530; 
                if (!$sth->execute()) {plog "E,exec_sql_996: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}

                %VITEMID=(); ## test der Eindeutigkeit
                while (@token = $sth->fetchrow_array()) {
                    push_vitem();
                }
            }
        }
    }
#    my $pgid = $_[0]; ##Seite
#    my $itid = $_[1]; ##Artikel Aufzählung 
# 	my $mode = $_[2]; ##0 = Seite lesen, 1 = Detail-Seite lesen 2 = Warenkorblesen

#	plog "myreadcatalog:$pgid $itid $mode \n";
 
    buildProduktArray($mode);
    return $pgid; ## evtl modifizierte Seitennummer zurückgeben
}

# Einlesen der Zahlungssysteme aus myreadCatalog ausgelagert
# Grund: Zugriff auf Zahlungscodes muss evtl. vor dem Aufruf von myreadCatalog erfolgen.
# Zum Beispiel in CheckZahlungsdaten bei Verwendung von EasyKonto.
sub readZahlungssysteme {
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

        if ($gsubcat_selected) { #bei logoff ist der Wert undefiniert
			$lng = $SCATLANG[$gsubcat_selected - 1] || "0";  ## globale Sprachvariable
		}
#       plog "x+++@SCATLANG+++sprache $lng subcat:$gsubcat_selected\n";

        # Zahlungssysteme lesen
        my $sqlstr =   qq{ SELECT ZSCODE,NAME,FORM,CUSTACK,PRICE,PRICELIMIT,PRICEAD,PAYID,LANG
                        FROM $t_payadd,$t_merpay WHERE PID=PAYID AND MID = '$h_id' ORDER BY SID};
        my $sth=$dbh->prepare($sqlstr);
#		plog "----$sqlstr \n";
        if (!$sth->execute()) {plog "E,exec_sql_890: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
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
#                plog "zahlart++++++$token[0],$token[1],$token[2],$token[3],$token[4],$token[5],$token[6],$token[7],$token[8]\n";
            }				
        }	
    }
}

## deleteOrder #################################################################
# löscht Favorit aus der Orderlist
sub deleteOrder {
	my $o_usernr = $_[0]; ## Kundennr
	# ist es ein angemeldeter Benutzer ?
	if (length($o_usernr) == 0) {return;}
	my $o_item   = $_[1];
	my $sqlstr = "DELETE FROM $t_olist WHERE ITEMID = '".qdb($o_item)."' AND KUNDENNR = '".qdb($o_usernr)."'";
	$sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_1025: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
}

## truncateShoplog #################################################################
# Shoplog Tabelle verkürzen
sub truncateShoplog {
	
	if ('!DBVEND!' ne 'MySQL') { return; } # nur für MySQL
	
	my $remain = $_[0];  # Anzahl verbleibender Einträge
	my $sqlstr = "SELECT COUNT(*) FROM $t_shoplog";
	my $sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_1831: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	my @token = $sth->fetchrow_array();
	my $count = $token[0];
	if ($count > $remain) { # Jetzt älteste löschen
		$count = $count - $remain; 
		my $sqlstr = "DELETE FROM $t_shoplog ORDER BY ID ASC LIMIT $count";
#		plog "D,$sqlstr\n";
		my $sth=$dbh->prepare($sqlstr);
		if (!$sth->execute()) {plog "E,exec_sql_1837: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	}
}

## logOrder #################################################################
# schreibt  Order nach ORDERS
sub logOrder {
	my $o_usernr = $_[0]; ## Kundennr
	my $o_merch  = $_[1];
	my $o_scat   = $_[2]; ## subkatalog
	my $session	 = $_[3];
	my $formname = $_[4]; ## Formular für benutzedfef Auftragswerte
	my $atype	 = $_[5]; ## Actiontype
	my $savecart = $_[6]; ## Warenkorb

    my $t = $acttime;

	my $sqlstr = "";
	# LOCK TABLE; nur bei MySQL
	if ("!DBVEND!" eq "MySQL") {
		$sqlstr = qq[LOCK TABLES $t_orders WRITE];
		$sth=$dbh->prepare($sqlstr);
		if (!$sth->execute()) {plog "E,exec_sql_1043: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	}
	
	# Höchste Ordernr auslesen und inc
	$sqlstr = qq[SELECT MAX(ORDERNR) FROM $t_orders];
	$sth=$dbh->prepare($sqlstr);
	if (!$sth->execute()) {plog "E,exec_sql_1049: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	@token = $sth->fetchrow_array();
	my $max = $token[0] + 1;

	if ($max < "!STARTBSTNR!") { $max = "!STARTBSTNR!";}

    ## Dieses Callback ermöglicht die Anpassung der Bestellnummern
    if (defined &Callback::modify_ordernr) {
        my $newVal = Callback::modify_ordernr($max);
        if ($newVal > $max) {
            $max = $newVal;
        }
    }

	# benutzerdef. Felder Order
	my @extordervalue;
	foreach my $n (@extordername) {
		if (defined $$formname{$n}) {
			push(@extordervalue,$$formname{$n}); ## Formularwerte
		} else {
		   push(@extordervalue,"");
		} 
	} 
	my $extorderstr;
	foreach my $v (@extordervalue) {
		$extorderstr .= ", \'".qdb($v)."\' ";
	}


	## benutzerdef. Felder Kunde
	my $extuser_qry  = "!EXTUSERNAME_QRY!"; 
	$extuser_qry =~ s/!PREFIX!USR\.//gi;

	@extusrvalue;
	@extusrqry = split(', ',$extuser_qry);
	
	foreach my $n (@extusrqry[1..$#extusrqry]) { ## erstes ELemnt ist dummy
		if (defined $$formname{$n}) {
			push(@extusrvalue,$$formname{$n}); ## Formularwerte
		} elsif (defined $my_ivalue{$n}) {
		    push(@extusrvalue,$my_ivalue{$n}); ## Benutzerwerte
		} else {
			push(@extusrvalue,"");
		} 
	}
	foreach my $v (@extusrvalue) {
		$extusrstr .= ", \'".qdb($v)."\' ";
	}
#	plog ("+++++++++++++++++++ostr: $extorderstr ustr $extusrstr qry: $extuser_qry\n");
	
	# Neuen Datensatz eintragen
	$sqlstr = qq {INSERT INTO $t_orders (KUNDENNR, MERCHID, SCID, OTIME, SESSIONID, STATUS, ATYPE, ORDERNR, 
	ANREDE,VORNAME,NAME,FIRMA,STRASSE,ORT,PLZ,EMAIL,TEL,FAX,LKZ, PAYMENT, SAVECART $extuser_qry !EXTORDERNAME_QRY!)
	VALUES ('}
	.qdb($o_usernr)."','".qdb($o_merch)."',".int($o_scat).",".int($t).",'".qdb($session)."',0,".int($atype).",".int($max).
	",'" .  qdb($$formname{$pf_Anrede}) .
	"','" . qdb($$formname{$pf_Vorname}) .
	"','" . qdb($$formname{$pf_Name}) .
	"','" . qdb($$formname{$pf_Firma}) .
	"','" . qdb($$formname{$pf_Strasse}) .
	"','" . qdb($$formname{$pf_Ort}) .
	"','" . qdb($$formname{$pf_PLZ}) .
	"','" . qdb($$formname{$pf_eMail}) .
	"','" . qdb($$formname{$pf_Telefon}) .
	"','" . qdb($$formname{$pf_Fax}) .
	"','" . qdb($$formname{$pf_LKZ}) .
	"'," . int($gzahlungsart_selected) . ## TODO
	",'" .  qdb($savecart) . "' $extusrstr $extorderstr)";
	$sth=$dbh->prepare($sqlstr);	
#	plog "***********:1 $sqlstr \n";
	if (!$sth->execute()) {plog "E,exec_sql_1074: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
		
	# UNLOCK Table; nur bei MySQL
	if ("!DBVEND!" eq "MySQL") {
		$sqlstr = qq[UNLOCK TABLES];
		$sth=$dbh->prepare($sqlstr);
		if (!$sth->execute()) {plog "E,exec_sql_1080: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	}

	# Neue Ordernr zurückgeben für Eintragung in OITEMS
	return $max;
}

## UpdateOrder #############################################################
# benutzerdef Felder (nur Order) mit Rechnungsinformationen eintragen
sub updateOrder {
	my $orderid = $_[0];
	if ($#extordername >= 0) { ## benutzedef. Felder vorhanden ?
		my $sqlstr = "UPDATE $t_orders SET ";
		foreach $i (@extordername) { ## benutzerdefinierte Felder Auftrag
			$sqlstr .= " $i = '" . qdb($FORM{$i}) . "',";
		}
		chop($sqlstr); ## letztes Komma raus
		$sqlstr .=" WHERE ORDERNR = $orderid; ";
		$sth=$dbh->prepare($sqlstr);	
#		plog "$sqlstr\n";
		if (!$sth->execute()) {plog "E,exec_sql_1788: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	}
}

sub myint {
    $_[0] =~ m/^(-?\d+)/;
    return $1;
}

## logOrderItem #################################################################
# schreibt  Order nach ORDERITEM
sub logOrderItem {
	my $o_item   = $_[0];
	my $session	 = $_[1];
	my $count    = $_[2];
	my $price    = $_[3] * 100; ## wg INT
	my $orderIndex = $_[4];
	my $posindex = $_[5]; ## Positionsvariable
	my $descr = $_[6];		## Artikelbeschreibung (Hauptartikelbeschreibung)
	my $vdescr = $_[7];		## Variantenbeschreibung
	my $taxrate = $_[8];
    my $t = $acttime;

	# Listboxen mit Eigenschaften
	my ($item,$il1,$il2) = split(":",$o_item);
	if (length($il1) == 0) {$il1 = -1;}
	if (length($il2) == 0) {$il2 = -1;}

	my $taxflag = 0;
	my @extorderposvalue;
	foreach my $n (@extorderposname) {
		my $x = @{"ccartident_$n"}[$posindex];
		if ($n eq "XTAXITEM") { $x = $taxrate; } ## Feld für Steuersatz vorhanden
		foreach $i (@extitemname) { ## Feld mit gleichem Namen bei Artikel
			if ($i eq $n) {
				my $v = "PIDE_$n";
				if (length($$v{$item})) {
					$x = $$v{$item};
				} 
				last;
			}
		}
		foreach $i (@extsitemname) { ## Feld mit gleichem Namen bei der Variante
			if ($i eq $n) {
				my $v = "PIDE_$n";
				if (length($$v{$item})) {
					$x = $$v{$item};
				} 
				last;
			}
		}
		push(@extorderposvalue,$x);
#		plog "$n : $x\n";
	} 
	my $extorderposstr;
	foreach my $v (@extorderposvalue) {
		$extorderposstr .= ", \'".qdb($v)."\' ";
	}
	
	my $sqlstr = qq {INSERT INTO $t_oitems (ITEMID,ITEMLIST1,ITEMLIST2,ITEMMEMO1,ITEMMEMO2,POSITION,
	COUNT, PRICE, OTIME, SESSIONID, STATUS, ORDERNR !EXTORDERPOSNAME_QRY!)
	VALUES ('}.qdb($item)."',".int($il1).",".int($il2).",'".qdb($descr)."','".qdb($vdescr)."',".int($posindex).",".int($count).",". myint($price).",".int($t).",'".qdb($session)."',1,".int($orderIndex)." $extorderposstr)";
	$sth=$dbh->prepare($sqlstr);
#	plog "***** $sqlstr \n";
	if (!$sth->execute()) {plog "E,exec_sql_1108: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
}

## writeFavorite #################################################################
# schreibt Favorit in die Olist
sub writeFavorite {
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
	VALUES ('}.qdb($o_usernr)."','".qdb($o_item)."','".qdb($o_merch)."',".int($o_scat).",".int($t).")";
	$sth=$dbh->prepare($sqlstr);
#	plog "1 sqlstr \n";
	$sth->{'PrintError'} =0; ## evtl. Fehler nicht ausgeben
	$rv = $sth->execute();
	if (!$rv) { # schon vorhanden Zeit aktualisieren
		my $sqlstr = qq {UPDATE $t_olist SET OTIME = }.int($t).", SCID=".int($o_scat).", MERCHID = '".qdb($o_merch).qq{'
		WHERE ITEMID = '}.qdb($o_item)."' AND KUNDENNR = '".qdb($o_usernr)."'";
		$sth=$dbh->prepare($sqlstr);
#		plog "2 sqlstr \n";
		if (!$sth->execute()) {plog "E,exec_sql_1130: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	}
}


## readOrder #################################################################
# liest Bestellung für einen Kunden
sub readOrder {
	# nur für Subkataloge
	my $o_usernr = $_[0]; ## Kundennr

	# nur für eingeloggte Benutzer
	if (length($o_usernr) == 0) {return 0;}

	# Subcatalog bestimmen
	my $subcatid = get_subcat();
	read_pages($subcatid);
	
#	plog "subcatid $subcatid $o_usernr\n";



	if ($subcatid >= 0) { ## für Subkatalog
		$sqlstr = qq { $itemex_sqlstr
		FROM $t_olist, $t_item, $t_iscat 
		WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_olist.ITEMID = $t_item.ITEMID AND
		KUNDENNR = '} . qdb($o_usernr) . qq{' AND $t_olist.SCID = $t_iscat.SCID ORDER BY OTIME,$t_item.DESCR};
	} else { ## für Standardkatalog
		$sqlstr = qq { $item_sqlstr
		FROM $t_olist, $t_item   
		WHERE $t_olist.ITEMID = $t_item.ITEMID AND KUNDENNR = '} . qdb($o_usernr) . qq{' ORDER BY OTIME,$t_item.DESCR};
	}
	#plog "2108zzz $sqlstr\n";

	$sth=$dbh->prepare($sqlstr);
	$sth->{'LongReadLen'} = 65530; 
	if (!$sth->execute()) {plog "E,exec_sql_1175: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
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
			$y_sql .="\'" . qdb($i) . "\',"; ## für SQL Abfrage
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
					  AND $t_sitscat.SCID = } . int($subcatid) . qq{ AND $t_iscat.SCID = } . int($subcatid) . qq{
					  ORDER BY $t_sitm.SID};
		} else {
			$sqlstr = $sitem_sqlstr	.	
					  qq{ FROM $t_sitm, $t_item WHERE $t_sitm.MITEMID IN ($y_sql)
					  AND $t_sitm.MITEMID = $t_item.ITEMID 
					  ORDER BY $t_sitm.SID};
		}
#			plog "----$sqlstr | $y_sql\n";
		$sth=$dbh->prepare($sqlstr);
		$sth->{'LongReadLen'} = 65530; 
		if (!$sth->execute()) {plog "E,exec_sql_1211: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
		%VITEMID=(); ## test der Eindeutigkeit
		while (@token = $sth->fetchrow_array()) {
			push_vitem();
		}
	}
	
	buildProduktArray();

	return $cnt;
}



## buildProduktArray ###########################################################
# build associative Array from Produkts and Lists
sub buildProduktArray {
   my $mode = $_[0]; ## Abfrage WK = 2
   my $k=0;
   my $itid;
   foreach $itid (@itemid) {
	 $PIDS_PRICE{$itid} =	@$ph_price[$k];
	 $PIDS_PGID{$itid} =	$ipagenr[$k];
	 $PIDS_TEMPL{$itid} = $idtext[$k];
	 $PIDS_DESC{$itid} =	$idescription[$k];
	 $PIDS_LIST1{$itid} = $iliste1[$k]; 
	 $PIDS_LIST2{$itid} = $iliste2[$k]; 
	 $PIDS_USTSATZ{$itid} = $ustsatz[$k];
	 $PIDS_IIMAGE{$itid} = $iimage[$k]; ##  Bild Hauptartikel bei Varianten
	 if (($xdimage[$k] == -1)) {  
		 $PIDS_SUBITEM{$itid} = $ipagenr[$k];
		## Artikelliste subitems nicht für WK, wegen embedded wk-Template
		if ($mode == 2) {goto doppelt;}
 		## Liste aller Subartikel für einen Artikel
		## auf Doppelte prüfen wg. Verknüpfungen
		foreach my $i (@{$PID_ITEMSUBS{$ipagenr[$k]}}) {
			if ($itemid[$i] eq $itid) {goto doppelt;}
		}
		push(@{$PID_ITEMSUBS{$ipagenr[$k]}},$k); 
doppelt:
	 }
	 ## Staffelpreise
#	 plog "D,stafm1: $istafm1[$k] @$ph_stafp1[$k]\n";
	 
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
	 $PIDS_KDBESTNR{$itid}   = $kdbestnr[$k];
	 foreach $i (@extitemname) {
		my $n="PIDE_$i";
		$$n{$itid} = $$i[$k];
#        		plog " $k  $itid $i $$i[$k]<BR>\n";
	 }
	 foreach $i (@extitemexname) {
        my $n="PIDE_$i";
        $$n{$itid} = $$i[$k];
        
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
	$sth->{'LongReadLen'} = 65530; 
	if (!$sth->execute()) {plog "E,exec_sql_1291: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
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
   return if (%PGIDS_PAGEINDEX);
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
	if ($gsubcat_selected) {
#		plog "gsubcat_selected $gsubcat_selected\n"; 
	    if (!$wunschsubcat){$scid = $gsubcat_selected;
						   	goto get_subcat_end;
		}
	}
	my @s = split(":",$my_subcatid);

	if (($s[0] > 0) && 
	    (($my_haendlerid == $h_id) || ($my_haendlerid == -1)) ) {  ## hat Kunde einen Subcat 
																   ## und ist es der richtige Händler
			my $found = 0;
			foreach my $sub (@s) {
				if ($sub == $wunschsubcat) {
					$scid = $sub;
					$found = 1;
				}
			}
			if (!$found) {
				$scid = $s[0];
			}
#			plog "my_subcatid: $my_subcatid, $scid\n"; 
			goto get_subcat_end;
	}

	## hat Händler einen Subcat
	my $found = 0;
	foreach my $sub (split(":",$h_subcatid)) {
		if ($sub == $wunschsubcat) {
			$scid = $sub;
			$found = 1;
		}
	}

	my $accept_lang;
	if (!$found) { ## noch keiner gefunden
		# Sprache automatisch ermitteln
        
        # Möglichkeit die automatische Subkatalogauswahl per Browser HTTP_ACCEPT_LANGUAGE zu deaktivieren
        my $bDeactivateLanguageAutoselect = 0;
        if (grep { $_ => /^NOAUTOLANG$/ } @extmerchname) {
            if ($h_NOAUTOLANG eq '1') {
                $bDeactivateLanguageAutoselect = 1;
            }
        }
        
        my (@scats) = split(":",$h_subcatid);
        if (!$bDeactivateLanguageAutoselect) {
            if ($ENV{HTTP_ACCEPT_LANGUAGE}) {
                $accept_lang = substr($ENV{HTTP_ACCEPT_LANGUAGE},0,2);
                foreach my $s (@scats) {
                    my $lname = $SCATLANGNAME[$s -1];
					my ($fullname,$isoname) = split(',',lname);
#					plog("D,Subcat $s Language: $isoname Accept_lang: $accept_lang\n");
                    if ($isoname eq $accept_lang) {
                      $scid = $s;
                      last;
                    }
                }
            }
        }
        
		if (!$scid) { ## ersten Subkatalog des Händlers nehmen
			$scid = $scats[0];
		}
	}

	#plog "h_subcatid: $h_subcatid subkatalog: $scid lang:$accept_lang\n"; 


	get_subcat_end:
	$scid = int($scid); ## numerisch
	if ($scid <=0 ){$scid = -1;} ## kein Subkatalog gültig
#	plog "return $scid\n"; 
	return $scid;
}


##### push_item #############################################################
# eine Ergebnizeile in Arrays pushen
# 
sub push_item {
  	 my $s1 =$_[0]; ## Vorgabe für Seitennummer (orderlist) > 0
  	 my $s2 =$_[1]; ## für Warenkorb/Detail > 0 (Gutscheine berücksichtigen)
	 my $modified = 0;
	 my %IDName =();
	 my $rbwg_token;
	 

## doppelte IDs raus
	 if (defined $MITEMID{$token[1]}) {return;}
	 $MITEMID{$token[1]} = 1;

## Leerzeichen am Ende entfernen
	foreach(my $i=0; $i <= $#token; ++$i) {
		$token[$i] =~ s/\s+$//g;
	}

## Gutschein nur im WK berücksichtigen
	 if ($token[1] =~ /^$KZGS/) {
		 my ($dummy,$productvisiable) = split(":",$token[18]); ## stafm2 enthält flags z.B."0:1:0"
		 if ((!$productvisiable) && (!$s2)) {return;}
	 }
  	 if (defined &Callback::can_display_user_item) {
  		if (!Callback::can_display_user_item($token[1],\@token)) { ## Artikelnummer
  			return; ## Nichts ausgeben
  		}
  	 }
	 if ($s1 > 0) {push(@ipagenr,int($s1));} else {push(@ipagenr,int($token[0])); }
	 push(@itemid,($token[1]));
	 push(@idescription,$token[2]);
#    jetzt weiter unten wg. rbwg als benutzerdef. Feld
#	 push(@$ph_price,pfaktor($token[3],$token[8])); ## RabattGruppe 
	 ## Variable muß für push gefüllt werden (nicht mehr ab perl 5.6)
	 push(@iimage,$token[4]);
	 push(@izusatz,$token[5]);
	 push(@ustsatz,int($token[6]));
 	 push(@ergaenz1,$token[7]);
	 push(@ergaenz2,$token[8]);
	 push(@iliste1,$token[9]);
	 push(@iliste2,$token[10]);
	 if (length($token[11]) == 0) {push(@idtext,"-1");} ## Detailpos
	 else {push(@idtext,$token[11])}
	 push(@xdtemplate,$token[11]);
	 push(@xdimage,$token[12]);
	 push(@xddescription,$token[13]);
	 push(@ergaenz3,$token[14]);
	 push(@ergaenz4,$token[15]);
	 push(@istafm1,$token[16]);

	 my $c = 24;
	 foreach $i (@extitemname) {
		$IDName{$i} = 1;
		push(@$i,$token[$c]);
		if ($i eq 'XRBWG') {
			$rbwg_token = $token[$c];
		}
		++$c;
	 }
     
     $IDName{idescription} = 1;
	 $IDName{xdtemplate} = 1;
	 $IDName{xddescription} = 1;
	 
	 #  Preise abhängig von Warengruppe
	 push(@$ph_price,pfaktor($token[3],$rbwg_token,$token[1])); ## RabattGruppe, ArtNr 
	 push(@$ph_stafp1,pfaktor($token[17],$rbwg_token,$token[1]));
	 push(@istafm2,$token[18]);
	 push(@$ph_stafp2,pfaktor($token[19],$rbwg_token,$token[1]));
	 push(@istafm3,$token[20]);
	 push(@$ph_stafp3,pfaktor($token[21],$rbwg_token,$token[1]));
	 push(@istafm4,$token[22]);
	 push(@$ph_stafp4,pfaktor($token[23],$rbwg_token,$token[1]));

	 
	 push(@escid,$token[$c]);
	 push(@emodi,$token[++$c]);
	 push(@kdbestnr,$token[++$c]);
	 $modified = $token[$c-1]; 
	 if ($modified) { ## modifiziert
		 pop(@$ph_price);  push(@$ph_price,pfaktor($token[++$c],$rbwg_token,$token[1]));
		 pop(@istafm1); push(@istafm1,$token[++$c]);
		 pop(@$ph_stafp1); push(@$ph_stafp1,pfaktor($token[++$c],$rbwg_token,$token[1]));
		 pop(@istafm2); push(@istafm2,$token[++$c]);
		 pop(@$ph_stafp2); push(@$ph_stafp2,pfaktor($token[++$c],$rbwg_token,$token[1]));
		 pop(@istafm3); push(@istafm3,$token[++$c]);
		 pop(@$ph_stafp3); push(@$ph_stafp3,pfaktor($token[++$c],$rbwg_token,$token[1]));
		 pop(@istafm4); push(@istafm4,$token[++$c]);
		 pop(@$ph_stafp4); push(@$ph_stafp4,pfaktor($token[++$c],$rbwg_token,$token[1]));
	 } else { $c += 9;}
	 
	if (defined &Callback::modify_db_price_quantity_scale) {
		my $p  = pop(@$ph_price);
		my $p1 = pop(@$ph_stafp1);
		my $m1 = pop(@istafm1);
		my $p2 = pop(@$ph_stafp2);
		my $m2 = pop(@istafm2);
		my $p3 = pop(@$ph_stafp3);
		my $m3 = pop(@istafm3);
		my $p4 = pop(@$ph_stafp4);
		my $m4 = pop(@istafm4);
		($p,$m1,$m2,$m3,$m4,$p1,$p2,$p3,$p4) 
			= Callback::modify_db_price_quantity_scale($p,$m1,$m2,$m3,$m4,$p1,$p2,$p3,$p4,@itemid[$#itemid]);
		push(@$ph_price,$p);
		push(@$ph_stafp1,$p1);
		push(@istafm1,$m1);
		push(@$ph_stafp2,$p2);
		push(@istafm2,$m2);
		push(@$ph_stafp3,$p3);
		push(@istafm3,$m3);
		push(@$ph_stafp4,$p4);
		push(@istafm4,$m4);
	 }	
	 ##  immer ersetzen
	 foreach $i (@extitemexname) {
		if ($IDName{$i}) {
		  if (length($token[$c+1])) { ## Name schon vorhanden
			pop(@$i);  ## entfernen
 		    push(@$i,$token[++$c]);
		  } else { ## leerer String
		    ++$c;
		  }
		} else {   
			push(@$i,$token[++$c]);
		}
	 }
     
     
     # Hinzufügen von Daten, die per Callback::searchdb_modify_sql_items an die Standardartikelabfrage angefügt werden.
     # Damit diese Daten später mit get_var_article ausgelesen werden können müssen diese hier gespeichert werden.
     # Per default werden die Felder immer nach allen anderen angefügt.
     # Deshalb hier von hinten aus gesehen auselesen.
     # Das sollte dann auch nicht zu Problemen führen, wenn die Statements an anderer Stelle generiert werden.
     if (scalar(@userdefcallbackfields_item)) {
        my $idx = scalar(@token) - scalar(@userdefcallbackfields_item);
        foreach my $f (@userdefcallbackfields_item) {
            if ($idx < scalar(@token)) {
                push(@$f,$token[$idx]);
            }
            $idx++;
        }
     }

#	 plog "0 : $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|\n";
#	 plog "8 : $token[8]|$token[9]|$token[10]|$token[11]|$token[12]|$token[13]|\n";
#	 plog "14: $token[14]|$token[15]|$token[16]|$token[17]|$token[18]|$token[19]|$token[20]|$token[21]|\n";
#	 plog "22: $token[22]|$token[23]|$token[24]|$token[25]|$token[26]|$token[27]|$token[28]|$token[29]|$token[30]|$token[31]|\n";
#	 plog "32: $token[32]|$token[33]|$token[34]|$token[35]|$token[36]|$token[37]|$token[38]|$token[39]|$token[40]|$token[41]|\n";
#	 plog "42: $token[42]|$token[43]|$token[44]|$token[45]|$token[46]|$token[47]|$token[48]|$token[49]|$token[50]|$token[51]|\n";
     
}


##### push_vitem #############################################################
# eine Ergebnizeile für Variante in Arrays pushen
# 
sub push_vitem {
	 my $rbwg_token;

	 ## Leerzeichen am Ende entfernen
	 foreach(my $i=0; $i <= $#token; ++$i) {
		$token[$i] =~ s/\s+$//g;
	 }
#	 plog "push vitem $hauptartikel $token[0]\n";
	 ## keine doppelten Einträge zulassen
	 if (defined $VITEMID{$token[0]}) {return;}
	 $VITEMID{$token[0]} = 1;
	 push(@itemid,$token[0]);
	 push(@ipagenr,$token[1]); ## Itemreferenz MITEM
#	 push(@$ph_price,pfaktor($token[2])); jetzt weiter unten
	 push(@idescription,$token[3]);
	 ## Merker für Subitem
	 push(@xdimage,"-1"); ## jetzt xdimage

	 my $c = 4;

	 %IDName = ();
	 foreach $i (@extsitemname) {
	    if    ($i eq 'VSTAFP1') { push(@$i,pfaktor($token[$c]));}
	    elsif ($i eq 'VSTAFP2') { push(@$i,pfaktor($token[$c]));}
	    elsif ($i eq 'VSTAFP3') { push(@$i,pfaktor($token[$c]));}
	    elsif ($i eq 'VSTAFP4') { push(@$i,pfaktor($token[$c]));}
		else { push(@$i,$token[$c]); }
		$IDName{$i} = 1; ## Name merken
		if ($i eq 'XRBWG') {
			$rbwg_token = $token[$c];
		}
		++$c;
	 }
	 push(@$ph_price,pfaktor($token[2],$rbwg_token,$token[0]));

	 if ($token[$c] > 0) { ## Modi
		pop(@$ph_price); push(@$ph_price,pfaktor($token[$c+1],$rbwg_token,$token[0]));
        # Beschreibung überschreiben?
        if (length($token[$c+2])) {
            pop(@idescription);
            push(@idescription,$token[$c+2]);
        }
     }
	
## ab hier dummies 
	 push(@iimage,"");
	 push(@izusatz,"");
	 push(@ustsatz,"");
	 push(@ergaenz1,"");
	 push(@ergaenz2,"");
	 push(@iliste1,"");
	 push(@iliste2,"");
	 push(@idtext,"");
	 push(@xdtemplate,"");
#	 push(@xdimage,"");  wird als Merker verwendet
	 push(@xddescription,"");
	 push(@ergaenz3,"");
	 push(@ergaenz4,"");
	 
	 push(@istafm1,@VSTAFM1[$#VSTAFP1]);
	 push(@$ph_stafp1,@VSTAFP1[$#VSTAFP1]);
	 push(@istafm2,@VSTAFM2[$#VSTAFP1]);
	 push(@$ph_stafp2,@VSTAFP2[$#VSTAFP1]);
	 push(@istafm3,@VSTAFM3[$#VSTAFP1]);
	 push(@$ph_stafp3,@VSTAFP3[$#VSTAFP1]);
	 push(@istafm4,@VSTAFM4[$#VSTAFP1]);
	 push(@$ph_stafp4,@VSTAFP4[$#VSTAFP1]);
	 my $c = 24;
	 ## Nur pushen falls Name nicht bei Variante benutzt wird
	 foreach $i (@extitemname) {
		if (!$IDName{$i}) {
			push(@$i,"");
		}
	 }
	 push(@escid,"");
	 push(@emodi,"");
	 push(@kdbestnr,"");

#	 plog "v0: $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|\n";
#	 plog "8 : $token[8]|$token[9]|$token[10]|$token[11]|$token[12]|$token[13]|\n";
#	 plog "14: $token[14]|$token[15]|$token[16]|$token[17]|$token[18]|$token[19]|$token[20]|$token[21]|\n";
#	 plog "22: $token[22]|$token[23]|$token[24]|$token[25]|$token[26]|$token[27]|$token[28]|$token[29]|$token[30]|$token[31]|\n";
#	 plog "32: $token[32]|$token[33]|$token[34]|$token[35]|$token[36]|$token[37]|$token[38]|$token[39]|$token[40]|$token[41]|\n";
}

# berechnet Preis mit Preisfaktor,leerer Preis ist möglich
sub pfaktor {
     my $p = $_[0];
     my $wgrb = $_[1];
     my $artnr = $_[2];
	 if (length($p)) {
		 if ($my_pfaktor eq "N") {return 0} else { ## N = zu Null setzen
	 		$p=~s/,/\./;                     ## Komma durch Punkt ersetzen
			$p=~ s/([^0-9-]*)(-?)([\d\.]*)(.*)/$2$3/; ## Text entfernen
			$p = ($1 . $p * ($my_pfaktor || 1) . $4); ## falls nicht vorhanden 1

			# Der Preis wird für alle Preisangaben und WK modifiziert
		    if (defined($my_ivalue{'XWGRBLISTE'}) && $wgrb) {
				# Rabattliste einmalig als globaler Hash
				if (!%G_WGRBHASH) {
					@pairs = split(";",$my_ivalue{'XWGRBLISTE'});
					foreach my $pair (@pairs) {
						if (length($pair)) { 
							my ($w,$f) = split(":",$pair);
							$G_WGRBHASH{int($w)} = $f; ## Auch float erlauben 
						}
					}
				}
				$p = $p * (100 - $G_WGRBHASH{int($wgrb)})/100;
			}
		}
	 }
     # Umsatzsteuer berücksichtigen
	 if (length($p)) {
         set_ust();
#         plog("pfaktor $h_ust_netto_preise\n");
         if ($h_ust_netto_preise > 0) {
             
         } else {
            $p = ($p*100/( 100 + @g_val_add_tax_base[$ustsatz])) *  (@g_val_add_tax[$ustsatz] + 100)/100;
         }
     }

     if (defined &Callback::modify_db_price) {
	      $p = Callback::modify_db_price($p,$artnr);
	 }
	 return $p;
}

sub update_item {
	my $col = $_[0];
	my $val = $_[1];
	## Listenwerte abhängen
	my ($id,$dummy)  = split(":",$_[2]); ## itemid
	my $tbl = $_[3];
	my $rel = $_[4]; ## relativ
	my $log = $_[5]; ## ins Logfile für Workcenter

	my $sqlstr;
	if ($rel) { ##relative
		$sqlstr = "UPDATE $tbl SET $col = $col + $val WHERE $tbl.ITEMID = '$id'"; 
	} else {     ## absolute
		$sqlstr = "UPDATE $tbl SET $col = $val WHERE $tbl.ITEMID = '$id'"; 
	}
	#plog "D, $sqlstr\n";
	
	if ($log) {
		exec_sql_log($sqlstr);
	} else {
		my $sth=$dbh->prepare($sqlstr);
		if (!$sth->execute()) {plog "E,exec_sql_1554: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	}
}

sub readSQLData {
	my $sqlstr = $_[0];
	shift(@_);
	my @names = @_;
	$sqlstr=~s/\n/ /g;   ## Zeilenumbrueche raus
	
	##plog "D,readSQLData:$sqlstr\n";

	## Abfrage durchführen
	my %res = uexec_sql($sqlstr);

	my $n = 0;
	if ($res{status}) {
		my $pResultset = $res{resultset};
		## Liest das Array ein und speichert die Datensätze wie gewohnt in main::rd_SPALTENNAME[]
		for (my $i = 0; $i <= $#$pResultset; $i++) {
			my $k = 0;
			foreach my $n (@names) {
				my $a  = "rd_$n";
				push(@$a,$pResultset->[$i][$k]);
				++$k;
			} 
		}
		return $#$pResultset + 1; ## Anzahl der eingelesenen Datensätze
	}

	return -1;
}

# SQL zur Replikation im Logfile speichern
# Rückgabe 0 = ok
# Rückgabe != 0  --> Fehler
sub exec_sql_log {
	my $sqlstr = $_[0];
	my $nolog  = $_[1];  ## doch kein Log
    my $pnAffectedRows = $_[2]; # Ref auf int
	
	my %res = uexec_sql($sqlstr, $pnAffectedRows);
	
	if ($res{status}) {
		if ($nolog == 0) {						
			$sqlstr = quotl($sqlstr);
			plog "Q,$acttime,$sqlstr\n";
		}
		return 0;	## Alles OK
	}
	return -1;	## Fehler
}	

# Prüft, ob das übergebene SQL-Statement ein Ergebnis zurückliefert
# Rückgabe: 1=ja || 0=nein
sub sql_has_result {
	my $sqlstr = shift;

	if ($sqlstr =~ /^\s*SELECT/i) { return 1; }
	elsif ($sqlstr =~ /^\s*SHOW/i) { return 1; }
	
	return 0;
}

# führt SQL Statements mit unterschiedlichen Zugriffsmethoden aus.
#  
# Rückgabe:
# 	$hash{status} 		1: OK | 0: Fehler
#	$hash{resultset}	Referenz auf 2-Dim Array; Enthält evtl. Datensätze der SQL-Abfrage
#	$hash{con_err} 		Connection Error
#	$hash{con_errstr}	Connection Error String
#	$hash{con_state}	Connection Error State
sub uexec_sql {
	my $sqlstr = shift;
    my $pnAffectedRows = shift;

	my $sth = 0;
	my @resultset = ();	## array of arrays
						## Wird als Ref zurückgegeben
						
	my $err;
	my $errstr;
	my $state;
	my @token;

	## Fehler beim DB-Zugriff per Gateway werden hier gespeichert
	$m_dberrstr = '';
	
	##plog("* uexec_sql: $m_database{target}\nSQL: $sqlstr\n");

	## Auf welche DB soll Abfrage angewandt werden?
	###########################################################################
	## eigne DB, Standard (wie bisher)
	if ($m_database{target} eq 'private') {
		$sth = $dbh->prepare($sqlstr);
		$err = $dbh->err;
		$state = $dbh->state;
		$errstr = $dbh->errstr;
		if (defined $sth) {
			$sth->{'LongReadLen'}	= 65530;
			## Abfrage ausführen
			my $res = $sth->execute();	
			$err = $sth->err;
			$state = $sth->state;
			$errstr = $sth->errstr;
			
			if (!$res) {
				plog "D,uexec_sql_log: SQLERR: $sqlstr -- " . $sth->errstr . "\n";
				return (status => 0, resultset => \@resultset, con_err => $err, con_errstr => $errstr, con_state => $state);
			} else {
                ## Abfrage erfolgreich ausgeführt
                if ($pnAffectedRows) { $$pnAffectedRows = $sth->rows; } 
				## Teste jetzt auf zurückgegebene Datensätze
				## Falls vorhanden, speichere diese in @resultset
				if (sql_has_result($sqlstr)) {
					## Nur bei SELECT Ergebnis abfragen!
					## Ansonsten treten Probleme beim fetchrow_array auf!
					my $i = 0;
					while (@token = $sth->fetchrow_array()) {
						$i++;
						push (@resultset, [@token] );
					}
				}
				return (status => 1, resultset => \@resultset, con_err => $err, con_errstr => $errstr, con_state => $state);
			}
		} else {
			plog "D,uexec_sql_log: SQLERR Synatx: $sqlstr\n";
			return (status => 0,resultset => \@resultset,con_err => $err,con_errstr => $errstr, con_state => $state);
		} 

	###########################################################################
	## Direktzugriff auf Client-DB
	} elsif ($m_database{target} eq 'client') {			
		my $constr = "dbi:$m_database{database}:$m_database{host}";
		if ($m_database{port}) { $constr .= ":$m_database{port}"; }
		
		# $dbh_u1 globales Handle für uexec_sql
		if (!defined $dbh_u1) { 
			$dbh_u1 = DBI->connect($constr,$m_database{uid},$m_database{pwd});
			if ( !defined $dbh_u1 ) { 
				plog "D,uexec_sql_log: Cannot do \$dbh_u1->connect: " . DBI->errstr . "\n";
				return (status => 0, resultset => \@resultset, con_err => '', con_errstr => DBI->errstr, con_state => '');
				#syserr("Cannot do \$dbh_u1->connect: " . DBI->errstr . "\n"); 
			}		
		}
        ## Abfrage ausführen
		$sth = $dbh_u1->prepare($sqlstr);
		$err = $dbh_u1->err;
		$state = $dbh_u1->state;
		$errstr = $dbh_u1->errstr;
		if (defined $sth) {
			$sth->{'LongReadLen'}	= 65530;
			
			my $res = $sth->execute();	
			$err = $sth->err;
			$state = $sth->state;
			$errstr = $sth->errstr;
			
			if (!$res) {
				plog "D,uexec_sql_log: dbh_u1 SQLERR: $sqlstr -- " . $sth->errstr . "\n";
				return (status => 0, resultset => \@resultset, con_err => $err, con_errstr => $errstr, con_state => $state);
			} else {
				## Abfrage erfolgreich ausgeführt
                if ($pnAffectedRows) { $$pnAffectedRows = $sth->rows; }
				## Teste jetzt auf zurückgegebene Datensätze
				## Falls vorhanden, speichere diese in @resultset
				if (sql_has_result($sqlstr)) {
					## Nur bei SELECT Ergebnis abfragen!
					## Ansonsten treten Probleme beim fetchrow_array auf!
					while (@token = $sth->fetchrow_array()) {
						push (@resultset, [@token] );
					}
				}
				return (status => 1, resultset => \@resultset, con_err => $err, con_errstr => $errstr, con_state => $state);
			}
		} else {
			plog "D,uexec_sql_log: SQLERR Synatx: $sqlstr\n";
			return (status => 0, resultset => \@resultset, con_err => $err, con_errstr => $errstr, con_state => $state);
		} 
	###########################################################################
	## Zugriff auf RemoteDB per Gateway
	} elsif ($m_database{target} eq 'clientgw') {		
		
		require LWP;
		my $ua = LWP::UserAgent->new;
		$ua->env_proxy;
		$ua->agent("Mozilla/2.0 (compatible; Teoma) ");
		my $url = qq|$m_database{scripturl}?gwsql,$m_database{licensekey2}|;
		
		my $db = $m_database{database};

		my $resp = $ua->post($url,
			[
				'gw_sql' 				=> $sqlstr,
				'gw_uid' 				=> $m_database{uid},
				'gw_pass1' 				=> $m_database{pwd},
				'gw_db' 				=> $db,
			]
		);

		if ($resp->is_success) {
			## Evtl. zurückgegebene Daten auslesen
			my @lines = split('\n', $resp->content());
			my $statusline = shift(@lines);
			my $content = join('', @lines);
			if (!($statusline =~ /$FD$FD/)) { 
				$m_dberrstr = $resp->message . "\n" . $resp->content();
				return (status => 0, 
					resultset => \@resultset,
					con_err => $resp->code,
					con_errstr => $resp->message . "\n" . $resp->content(),
					con_status => '');  # Fehler
			}

			my $pResultset; ## Hierein wird das Ergebnisfeld gelesen
			eval($content);
			return (status => 1, resultset => $pResultset, con_err => '', con_errstr => '', con_state => '');
		}
		#plog ("Error in requesting $url<br>\nErrcode: $resp->code:$resp->message\ncontent:" . $resp->content . "\n");
		$m_dberrstr = $resp->message . "\n" . $resp->content();
		return (status => 0, resultset => \@resultset, con_err => $resp->code, con_errstr => $resp->message . "\n" . $resp->content(), con_status => '');

	}
	return (status => 0, resultset => \@resultset, con_err => '', con_errstr => '', con_status => '');
}


if ( !defined $dbh ) {
	$dbh = DBI->connect( 'dbi:!DB_DB!','!DB_UID!','!DB_PWD!');
	if ( !defined $dbh ) {
		syserr ("Cannot do \$dbh->connect: $DBI::errstr\n");
	}
	$dbh->{'ChopBlanks'} =1;
}

sub get_user_cond {
	my $number = $_[0];
	my $pattern = $_[1];
	if (defined &Callback::AddSQLCondition){
	    my $txt =  Callback::AddSQLCondition($number,$pattern);
#		plog "++$number+++ $txt\n";
		return $txt ;
    }
}

sub restore_cart {
	my $orderid = $_[0];
	
	my $sqlstr = qq {SELECT SAVECART, SESSIONID FROM $t_orders WHERE ORDERNR = $orderid};
	$sth=$dbh->prepare($sqlstr);
	$sth->{'LongReadLen'} = 65530; 

	if (!$sth->execute()) {plog "E,exec_sql_2722: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	my ($carttext, $osessionid)= $sth->fetchrow_array(); ## ($carttext, $osessionid)

	plog("D,restore_cart:$orderid $osessionid key:$key\n");

	if ($osessionid ne $key) {
		## Falsche SessionID
		plog("E,restore_cart ungültige SessionID:$orderid $osessionid key:$key\n");
		exit;
	}
	
	my $newkey = GetNewKey();   ## neuer Warenkorb
    
    ## Ermöglicht die Modifizierung des eingelesenen Warenkorbes oder auch die Ausführung von weiteren eigenen SSP Funktionen zu diesem fest definierten Zeitpunkt
    if (defined &Callback::modify_restore_cart) {
        $carttext = &Callback::modify_restore_cart($orderid, $carttext, $osessionid, $newkey);
    }

	my $cart="$temp_cart_dir/$newkey";


	## create cart
	openCart(">", $cart) 
		||  &ack_sys_err("2322 $cart doesn't exist and I can`t create it $!\n"); 
    print CART "$carttext";
	print CART "orderid!_!$orderid\n"; ## Zeigt, dass es sich um eine widerhergestellte Bestellung handelt
	closeCart();
	
	$key = $newkey;

	# Lagerbestand wieder zurückbuchen
	my $lbsautoflag_item;
	my $lbsautoflag_sitm;
    ## ist LBSAUTO überhaupt definiert
    foreach $i (@extitemname) { #Hauptartikel
			if ($i eq "LBSAUTO") {$lbsautoflag_item = 1;}
    }
    foreach $i (@extsitemname) { # Variante
		   if ($i eq "LBSAUTO") {$lbsautoflag_sitm = 1;}
    }
	if ($lbsautoflag_item || $lbsautoflag_sitm) {
		#abgebuchte Artikel wider zurücksetzen
		foreach $ln (split(/\n/,$carttext)) {
#			plog("D,$ln\n");
			if ($ln =~ /^ord0/) {
				my ($dummy,$itemid,$count) = split(/$FD/,$ln);
				my @rawitemid = split(/\:/,$itemid);
				plog("D, restore LBSAUTO itemid: $rawitemid[0] count: $count\n");
				if ($lbsautoflag_item) {
					my $sqlstr = qq{SELECT LBSAUTO FROM $t_item WHERE $t_item.ITEMID = '$rawitemid[0]'};
					my %res = uexec_sql($sqlstr);
					my $lbsauto = $res{resultset}[0][0];
					if (length($lbsauto)) {
						update_item('LBSAUTO',$count + $lbsauto,$rawitemid[0],$t_item,0,1); # Hauptartikel, 0,1 = absolut, ins Logfile
					}
				} 
				if ($lbsautoflag_sitm) {
					my $sqlstr = qq{SELECT LBSAUTO FROM $t_sitm WHERE $t_sitm.ITEMID = '$rawitemid[0]'};
					my %res = uexec_sql($sqlstr);
					my $lbsauto = $res{resultset}[0][0];
					if (length($lbsauto)) {
						update_item('LBSAUTO',$count + $lbsauto,$rawitemid[0],$t_sitm,0,1); # Variante, 0,1 = absolut, ins Logfile
					}
				}								
			}
		}
	}
	get_cart();
}

sub  plog_db {
	
	my $type =     $_[0];
	my $cmd =      $_[1]; 
	my $session =  $_[2];
	my $arg1 =     $_[3];
	my $foundi =   int($_[4]);
	my $host =     $_[5];
	my $ltime =    int($_[6]);
	my $browser =  $_[7];
	my $hid =      int($_[8]);
	my $kdnr =     $_[9];
	my $wkprods =  $_[10];
	my $adsource = $_[11];
	
	# für Artikel mit Listboxen
	my $itemid;
	my $prodcnt = undef;
	my $list1v =  undef;
	my $list2v =  undef;

	if ($cmd =~/^placecart/) {
		($itemid,$prodcnt,$list1v,$list2v) = split(/:/,$arg1);
		$arg1 = $itemid;
		if (!length($list1v)) {  $list1v  = undef; }
		if (!length($list2v)) {  $list2v  = undef; }
		if (!length($prodcnt)){  $prodcnt = undef; }
	}
		
	if ($cmd =~/^order/) {
		$arg1 = "";
	}

	$sqlstr = qq|INSERT INTO $t_shoplog (TYPE,CMD,SESSION,PARAMETER,PROTOCOL,PRODCNT,LIST1V,LIST2V,FOUNDITEMS,HOST,LTIME,BROWSER,HID,KDNR,WKPRODSUM,ADSOURCE)
	             VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)|;
#	plog "SQL:$sqlstr\n";
	my $sth=$dbh->prepare($sqlstr);
	if (!$sth->execute($type,$cmd,$session,$arg1,0,$prodcnt,$list1v,$list2v,$foundi,$host,$ltime,$browser,$hid,$kdnr,$wkprods,$adsource)) {plog "E,exec_sql_678: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	# ab und zu mal löschen, falls keine Bestellungen erfolgen
	if (time() % 1000 == 999) { 
		truncateShoplog(int('!DB_SHOPLOG_MAXLEN!') || 250000);
	}	
}


my %H;

$H{chr(128)}="&euro;";
$H{chr(130)}="&sbquo;";
$H{chr(131)}="&fnof;";
$H{chr(132)}="&bdquo;";
$H{chr(133)}="&hellip;";
$H{chr(134)}="&dagger;";
$H{chr(135)}="&Dagger;";
$H{chr(136)}="&circ;";
$H{chr(137)}="&permil;";
$H{chr(138)}="&Scaron;";
$H{chr(139)}="&lsaquo;";
$H{chr(140)}="&OElig;";
$H{chr(145)}="&lsquo;";
$H{chr(146)}="&rsquo;";
$H{chr(147)}="&ldquo;";
$H{chr(148)}="&rdquo;";
$H{chr(149)}="&bull;";
$H{chr(150)}="&ndash;";
$H{chr(151)}="&mdash;";
$H{chr(152)}="&tilde;";
$H{chr(153)}="&trade;";
$H{chr(154)}="&scaron;";
$H{chr(155)}="&rsaquo;";
$H{chr(156)}="&oelig;";
$H{chr(159)}="&Yuml;";
$H{chr(160)}="&nbsp;";
$H{chr(161)}="&iexcl;";
$H{chr(162)}="&cent;";
$H{chr(163)}="&pound;";
$H{chr(164)}="&curren;";
$H{chr(165)}="&yen;";
$H{chr(166)}="&brvbar;";
$H{chr(167)}="&sect;";
$H{chr(168)}="&uml;";
$H{chr(169)}="&copy;";
$H{chr(170)}="&ordf;";
$H{chr(171)}="&laquo;";
$H{chr(172)}="&not;";
$H{chr(173)}="&shy;";
$H{chr(174)}="&reg;";
$H{chr(175)}="&macr;";
$H{chr(176)}="&deg;";
$H{chr(177)}="&plusmn;";
$H{chr(178)}="&sup2;";
$H{chr(179)}="&sup3;";
$H{chr(180)}="&acute;";
$H{chr(181)}="&micro;";
$H{chr(182)}="&para;";
$H{chr(183)}="&middot;";
$H{chr(184)}="&cedil;";
$H{chr(185)}="&sup1;";
$H{chr(186)}="&ordm;";
$H{chr(187)}="&raquo;";
$H{chr(188)}="&frac14;";
$H{chr(189)}="&frac12;";
$H{chr(190)}="&frac34;";
$H{chr(191)}="&iquest;";
$H{chr(192)}="&Agrave;";
$H{chr(193)}="&Aacute;";
$H{chr(194)}="&Acirc;";
$H{chr(195)}="&Atilde;";
$H{chr(196)}="&#196;";
$H{chr(197)}="&Aring;";
$H{chr(198)}="&AElig;";
$H{chr(199)}="&Ccedil;";
$H{chr(200)}="&Egrave;";
$H{chr(201)}="&Eacute;";
$H{chr(202)}="&Ecirc;";
$H{chr(203)}="&Euml;";
$H{chr(204)}="&Igrave;";
$H{chr(205)}="&Iacute;";
$H{chr(206)}="&Icirc;";
$H{chr(207)}="&Iuml;";
$H{chr(208)}="&ETH;";
$H{chr(209)}="&Ntilde;";
$H{chr(210)}="&Ograve;";
$H{chr(211)}="&Oacute;";
$H{chr(212)}="&Ocirc;";
$H{chr(213)}="&Otilde;";
$H{chr(214)}="&#214;";
$H{chr(215)}="&times;";
$H{chr(216)}="&Oslash;";
$H{chr(217)}="&Ugrave;";
$H{chr(218)}="&Uacute;";
$H{chr(219)}="&Ucirc;";
$H{chr(220)}="&#220;";
$H{chr(221)}="&Yacute;";
$H{chr(222)}="&THORN;";
$H{chr(223)}="&#223;";
$H{chr(224)}="&agrave;";
$H{chr(225)}="&aacute;";
$H{chr(226)}="&acirc;";
$H{chr(227)}="&atilde;";
$H{chr(228)}="&#228;";
$H{chr(229)}="&aring;";
$H{chr(230)}="&aelig;";
$H{chr(231)}="&ccedil;";
$H{chr(232)}="&egrave;";
$H{chr(233)}="&eacute;";
$H{chr(234)}="&ecirc;";
$H{chr(235)}="&euml;";
$H{chr(236)}="&igrave;";
$H{chr(237)}="&iacute;";
$H{chr(238)}="&icirc;";
$H{chr(239)}="&iuml;";
$H{chr(240)}="&eth;";
$H{chr(241)}="&ntilde;";
$H{chr(242)}="&ograve;";
$H{chr(243)}="&oacute;";
$H{chr(244)}="&ocirc;";
$H{chr(245)}="&otilde;";
$H{chr(246)}="&#246;";
$H{chr(247)}="&divide;";
$H{chr(248)}="&oslash;";
$H{chr(249)}="&ugrave;";
$H{chr(250)}="&uacute;";
$H{chr(251)}="&ucirc;";
$H{chr(252)}="&#252;";
$H{chr(253)}="&yacute;";
$H{chr(254)}="&thorn;";
$H{chr(255)}="&yuml;";

sub to_entity {
	my @char_array = split(//, $_[0]) ;
	my $out;
	for(my $i=0; $i <= $#char_array; ++$i) {
	  if (exists($H{$char_array[$i]})) {
		$out .= $H{$char_array[$i]};
	  } else {
		$out .= @char_array[$i];
	  }

	}
	return $out;
}


my $set_ust_once = 0;

sub set_ust {
	if ($set_ust_once) {return;}
	$set_ust_once = 1;
	my $i = 0;
#	plog("set_ust: $gzone_selected\n");
	if ($gzone_selected >= 0) {
		use Time::Local;
#        plog("set_ust2: $gzone_selected\n");
        
        if ($#llistid < 0){
            # alle Listen lesen
            readList();
        }
		foreach $id (@llistid) {
#            plog("set_ust: $id\n");
			if ($id eq "EUMWST") {
                my @ustlaender = split(/,/,$ldescription[$i]);
#                plog("set_ust: $ldescription[$i]\n");
                foreach	$ustland (@ustlaender) {
                    # LKZ-ust1-ust2-ust3-ust4-ust5-ust6-datum	
#					plog("set_ust: $ustland\n");
                    my @ustvalues = split(/-/,$ustland);
                    if (@{$LZ{$gzone_selected}}[6] eq $ustvalues[0]){
#						plog("set_ust: $ustvalues[0]\n");
                        my ($day,$month,$year) = split(/\./,$ustvalues[7]);
                        $neuesustdate = timelocal(0,0,0,$day,$month-1,$year);
                        if ($neuesustdate < time()) {
                                @g_val_add_tax = ($ustvalues[4],$ustvalues[5],$ustvalues[6]);
                        } else {
                                @g_val_add_tax = ($ustvalues[1],$ustvalues[2],$ustvalues[3]);
                        }
#                        plog "set_ust $g_val_add_tax[0] $g_val_add_tax[1] $g_val_add_tax[2]\n";
                    }
                }
            }
            ++$i;
		}
	}
}


!MODULE_AJAX_METHODS!

return 1;
