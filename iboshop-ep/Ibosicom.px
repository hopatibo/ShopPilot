#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
# 
#! 
#! Copyright (c)  2000-2024 by IBO. All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany
#! Encryption Routines by Reto Hersiczky
#################################################################


# Warenkorb füllen und Bestellung durchführen
sub mypostorder {
	my $actiontemplate = $_[0]; ## ersetzt Bestelldatenvorlage
	my $nomails = $_[1]; ## keine Bestell-Mails senden
	my $atype  = $_[2]; ## Nachrichentype
	
	require "Ibocart.pm";
	require "Ibopay.pm";
	
	# Falls Zahlart und Lieferzone über das Formular kommen
	if (length($FORM{'zahlartwert'})) {
		cart_zahl($FORM{'zahlartwert'});
	}
	if (length($FORM{'zone'})) {
		cart_zone($FORM{'zone'});
	}

	fill_log();

	# Artikel in den Warenkorb per post, wie mit _xformcart_
	myplacecart(1); # keine Seite generieren
	# Händler für silentorder
	cart_haendler($main::h_id); ## Händerlid
	undef $cart_prod_count; ## Neu Einlesen des WK erzwingen
	## Bestellung ausführen
	## silent, xmlvorlage, keinen Benutzer anlegen, keine Bestellmails senden
	check_order(1,$actiontemplate,1,$nomails,$atype);

	if ($args[0] =~ /^postorder/) { # direkter Aufruf über Post und nicht über udc_
	    print "Content-type: text/html\n\n";
		print "ok $main::key $gOrderId\n";
	}
}

# gefüllten Warenkorb bestellen (für angemeldete Benutzer)
sub mypostcart {

	my $actiontemplate = $_[0]; ## ersetzt Bestelldatenvorlage
	my $nomails = $_[1]; ## keine Bestell-Mails senden
	my $atype  = $_[2]; ## Nachrichentype
	
	require "Ibocart.pm";
	require "Ibopay.pm";

	readCatalog("","",2);

	# Überprüfung ob Lieferzone bei vorhandenen Lieferzonen ausgewählt ist
	##main::plog("$#lzorder,$gzone_selected\n");
	if ($#lzorder >= 0) {
		my $found = 0;
		foreach my $k (keys(%LZ)){
			##main::plog("checking $k = $gzone_selected\n");
			if ($k eq $gzone_selected) {
			##main::plog("found\n");
				$found =1; last;
			} 
		}
		if (!$found) {
			no_zahlart();return; ## keine Lieferzone angegeben
			##main::plog("no_zahlart!\n");
		}
	}	

	##main::plog("$#zahlungstemplates,$gzahlungsart_selected,$unknown\n");
	## Vorlage für Zahlungsart bestimmen
	if ($#zahlungstemplates > 1) { ## 0 für leere Zahlungsart
		if (($gzahlungsart_selected != $unknown) && $gzahlungsart_selected) {
			##main::plog("using template: $zahlungstemplates[$gzahlungsart_index]\n");
			$file = $catalog_home .  "/" . $zahlungstemplates[$gzahlungsart_index];
		} else {
			no_zahlart();return; ## keine Zahlungsart angegeben
			##main::plog("no_zahlart!\n");
		} 
	}
	
	fill_log();

	## Bestellung ausführen
	## silent, xmlvorlage, keinen Benutzer anlegen, keine Bestellmails senden
	## Bestellung ok Meldung wird aufgerufen -> 0
	check_order(0,$actiontemplate,1,$nomails,$atype);
}

# benutzer registrieren und anmelden
sub mypostregister { # nach Konvention Firma socoto
	my $kdnr    = qdb($FORM{'stammnummer'});
	my $name    = qdb($FORM{'name'});
	my $vorname = qdb($FORM{'vorname'});
	my $firma   = qdb($FORM{'firma'});
	my $plz     = qdb($FORM{'plz'});
	my $strasse = qdb($FORM{'strasse'});
	my $ort     = qdb($FORM{'ort'});
	my $email   = qdb($FORM{'email'});
	my $timestamp= $FORM{'timestamp'};
	my $inputhash =$FORM{'hash'};
	my $ra_firma = $FORM{'ra_firma'};
	my $ra_name    = qdb($FORM{'ra_name'});
	my $ra_vorname = qdb($FORM{'ra_vorname'});
	my $ra_ort = $FORM{'ra_ort'};
	my $ra_plz = $FORM{'ra_plz'};
	my $ra_strasse = $FORM{'ra_strasse'};
	my $ra_email = $FORM{'ra_email'};
	
	my $salt = "socoto2external"; # secret
	
	
	$string = "$kdnr$name$vorname$firma$strasse$plz$ort$email$ra_name$ra_vorname$ra_firma$ra_strasse$ra_plz$ra_ort$ra_email$timestamp$salt";
    require "Ibolib.pm";
    my $calchash = Ibolib::make_md5($string);
    plog("D,$string\n");
    plog("D,calchash:$calchash\nD,inputhash:$inputhash\n");
	
	if ($calchash eq $inputhash) { # benutzer ist verifiziert

		# Subkatalog und Händler
		my $subc = int($FORM{'subc'}) || -1;
		my $hid  = int($FORM{'haendlerid'}) || -1;

		my $t = $acttime;
		my $extusername_qry;

		my $rabatt =  0;
		my $pfaktor =  1; 
		my $newctype = 1;

		use Encode qw( encode decode );		
		# nach ansi wandeln

		my $kdnr		= qdb($FORM{'stammnummer'});
		my $name		= encode('iso-8859-1',decode('utf8',qdb($FORM{'name'})));
		my $vorname		= encode('iso-8859-1',decode('utf8',qdb($FORM{'vorname'})));
		my $firma		= encode('iso-8859-1',decode('utf8',qdb($FORM{'firma'})));
		my $plz			= qdb($FORM{'plz'});
		my $strasse		= encode('iso-8859-1',decode('utf8',qdb($FORM{'strasse'})));
		my $ort			= encode('iso-8859-1',decode('utf8',qdb($FORM{'ort'})));
		my $email		= qdb($FORM{'email'});
		my $timestamp	= $FORM{'timestamp'};
		my $inputhash	= $FORM{'hash'};
		my $login       = qdb($FORM{'stammnummer'}) . qdb($FORM{'email'});
		$login = substr($login,0,24);

		$FORM{'RFIRMA'}		= encode('iso-8859-1',decode('utf8',$FORM{'ra_firma'}));
		$FORM{'RNAME'}		= encode('iso-8859-1',decode('utf8',qdb($FORM{'ra_name'})));
		$FORM{'RVORNAME'}	= encode('iso-8859-1',decode('utf8',qdb($FORM{'ra_vorname'})));
		$FORM{'RORT'}		= encode('iso-8859-1',decode('utf8',$FORM{'ra_ort'}));
		$FORM{'RPLZ'}		= $FORM{'ra_plz'};
		$FORM{'RSTRASSE'}	= encode('iso-8859-1',decode('utf8',$FORM{'ra_strasse'}));
		$FORM{'REMAIL'}		= $FORM{'ra_email'};

		my $usqlstr;
		foreach $i (@extusername) {
			if (defined $FORM{$i}) {
				$usqlstr .= ",'" . qdb($FORM{$i}) . "'";
				$extusername_qry .= ",$i";
			} else { ## Werte vom Defaultuser
			   my $text ="''";
			   if (($i eq 'CREATED') || ($i eq 'LASTLOGIN')) {
					$text ="0";
			   }
   
			   $usqlstr .= ",$text";
			   $extusername_qry .= ",$i";		 
			}
		}
			
		# benutzer in USR screiben
		$sqlstr = qq[REPLACE INTO $t_usr (ANREDE,VORNAME,NAME,FIRMA,STRASSE,PLZ,ORT,EMAIL,
					TEL,FAX,LKZ,PFAKTOR,RABATT,LOGIN,PASSWORD,HAENDLERID,SUBC,KUNDENNR,MODITIME,CTYPE
					$extusername_qry)
		VALUES ('] . $anrede ."\',\'". $vorname . "\',\'".$name . "\',\'". $firma 
			."\',\'". $strasse ."\',\'" . $plz . "\',\'". $ort ."\',\'" . $email 
			."\',\'".qdb($FORM{$pf_Telefon})."\',\'".qdb($FORM{$pf_Fax})."\',\'".qdb($FORM{$pf_LKZ})."\',\'".qdb($pfaktor)."\',\'".qdb($rabatt)
			."\',\'". $login ."\',\'". $inputhash ."\',\'". $hid. "\'," . $subc . ",\'" . $kdnr . "\'," . int($t) . "," . int($newctype) . " $usqlstr)";

	    plog("D,$sqlstr\n");
		$sth=$dbh->prepare($sqlstr);
		
		$sth->{'ChopBlanks'} =1;
		if (!$sth->execute()) {plog "E,exec_sql_u159: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
 
		
		# Benutzer anmelden	
		$FORM{$pf_pass} = $inputhash;
		$FORM{$pf_user} = $login;
		
		dologin();
		show(0);

   } else {
   	    message("Error: invalid credentials","Can't proceed",0,1);
   }
}


sub fill_log {
	$FORM{$pf_Anrede} = $FORM{$pf_Anrede} || $my_anrede;
	$FORM{$pf_Vorname} = $FORM{$pf_Vorname} || $my_vorname;
	$FORM{$pf_Name} = $FORM{$pf_Name} || $my_name;
	$FORM{$pf_Firma} = $FORM{$pf_Firma} || $my_firma;
	$FORM{$pf_Ort} = $FORM{$pf_Ort} || $my_ort;
	$FORM{$pf_PLZ} = $FORM{$pf_PLZ} || $my_PLZ;
	$FORM{$pf_Strasse} = $FORM{$pf_Strasse} || $my_strasse;
	$FORM{$pf_eMail} = $FORM{$pf_eMail} || $my_email;
	$FORM{$pf_Telefon} = $FORM{$pf_Telefon} || $my_tel;
	$FORM{$pf_Fax} = $FORM{$pf_Fax} || $my_fax;
	$FORM{$pf_LKZ} = $FORM{$pf_LKZ} || $my_LKZ;

	foreach $i (@extusername) {
		$FORM{$i} = $FORM{$i} || $my_ivalue{$i};
	}
	
	# für Log Ausgabe
	$log1 = "$args[1]," .  quotl($host) . "," . $acttime . "," . quotl($browser) . "," . quotl($FORM{$pf_Anrede}) . ","
	. quotl($FORM{$pf_Vorname}) . ","  . quotl($FORM{$pf_Name}). "," . quotl($FORM{$pf_Firma}) . ","
	. quotl($FORM{$pf_Strasse}) . ","  . quotl($FORM{$pf_PLZ}) . "," . quotl($FORM{$pf_Ort})  . "," . quotl($FORM{$pf_eMail}) . ","
	. quotl($FORM{$pf_Telefon}) . ","  . quotl($FORM{$pf_Fax}) . "," . quotl($FORM{$pf_zahlung}) . "," . quotl($FORM{$pf_LKZ}). ",";
	if ( $FORM{$pf_zahlung} eq "Bankeinzug") {
		$log1 .= quotl($FORM{$pf_Konto}) . "," . quotl($FORM{$pf_BLZ});
	} elsif ($FORM{$pf_zahlung} eq "KKarte") {
		$log1 .= quotl($FORM{$pf_KNr}) . "," . quotl("$FORM{$pf_KGesellschaft} $FORM{$pf_GMonat}/$FORM{$pf_GJahr}");
	} elsif ($FORM{$pf_zahlung} eq "KKarte-mpay24") {
		$log1 .= "--," . quotl($FORM{$pf_KGesellschaft});
	} else {
		$log1 .= "--,--";
	}
	foreach $i (@extusername) { ## benutzerdefinierte Felder
		$log1 .= "," . quotl($FORM{$i});
	}
#   wird jetzt in do_order gesetzt	
#	foreach $i (@extordername) { ## benutzerdefinierte Felder Auftrag
#		$log1 .= "," . quotl($FORM{$i});
#	}
}

sub encrypt {
	my $text = shift;
	$priv = 'if ($i++){shift;}';
	
	# Make sure to encrypt similar or equal text to different strings
	my $scramble_left  = sprintf("%04d", substr(1048576 * rand(), 0, 4));
	my $scramble_right = sprintf("%04d", substr(1048576 * rand(), 0, 4));

	my $text_scrambled = "$scramble_left\t$text\t$priv\t$scramble_right";

	my $bin_text = &atob($text_scrambled);
	my $bin_priv = &atob($priv);

	my $encryp = &bin_add($bin_text, $bin_priv);
	my $encryp_pack = "";

	for (my $i = 0; $i < length($encryp); $i += 8) {
		my $elem = substr($encryp, $i, 8);
		$encryp_pack .= pack('B8', $elem);
	}
	my $encrypted = '';
	$encrypted = iso2hex($encryp_pack);
	return $encrypted;
}

sub decrypt {
	my $encryp_base64 = shift;
	$priv = 'if ($i++){shift;}';
	my $bin_priv = &atob($priv);
	
	my $base64toplain = '';

	$base64toplain = hex2iso($encryp_base64);

	my $encryp_pack = "";
	for (my $i = 0; $i < length($base64toplain); $i++) {
		my $elem = substr($base64toplain, $i, 1);
		my $bin  = unpack('B8', $elem);

		$encryp_pack .= $bin;
	}

	my $bin_new = &bin_add($encryp_pack, $bin_priv);

	$encryp_pack = "";
	for (my $i = 0; $i < length($bin_new); $i += 8) {
        	my $elem = substr($bin_new, $i, 8);
        	$encryp_pack .= pack('B8', $elem);
	}

	my ($rand1, $result, $priv_wrapped, $rand2) = split /\t/, $encryp_pack;
	return '' if $rand1 =~ /\D/;
	return '' if $rand2 =~ /\D/;
	return '' unless $priv eq $priv_wrapped;
	return $result; # return middle element of array only
}

sub atob ($) {
	my $str = shift;
	my $bin = "";
	for (my $i = 0; $i < length($str); $i++) { $bin .= unpack('B8', substr($str, $i, 1)); }
	$bin;
}

sub bin_add ($$) {
	my $a = shift;
	my $b = shift;

	my $i = my $j = 0;
	for ($j = 0; $j < length($a); $j++) {
		substr($a, $j, 1) += substr($b, $i, 1);
		substr($a, $j, 1) = 0 if substr($a, $j, 1) == 2;
		$i = 0 if ++$i > length($priv);
	}
	$a;
}

sub iso2hex ($) {
	my $string = $_[0];
	my $hex_string = '';

	for (my $i = 0; $i < length($string); $i++) {
		$hex_string .= unpack('H8',  substr($string, $i, 1));
	}
	$hex_string;
}

sub hex2iso ($) {
	my $hex_string = $_[0];
	my $iso_string = '';

	for (my $i = 0; $i < length($hex_string); $i += 2) {
		my $char = substr(pack('H8',  substr($hex_string, $i, 2)), 0, 1); # 1 char
		$iso_string .= $char;
	}
	$iso_string;
}

return 1;