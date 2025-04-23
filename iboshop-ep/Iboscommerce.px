#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
# 
#! 
#! Copyright (c)  2000-2006 by IBO. All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany
#################################################################

# Warenkorb füllen und Bestellung durchführen
sub mypostorder {

	my $actiontemplate = $_[0]; ## ersetzt Bestelldatenvorlage
	my $nomails = $_[1]; ## keine Bestell-Mails senden
	my $atype  = $_[2]; ## Nachrichentype
	
	require "Ibocart.pm";
	require "Ibopay.pm";
	
	fill_log();

	# Artikel in den Warenkorb
	myplacecart(1); # keine Seite generieren
	# Händler für silentorder
	cart_haendler(-1); ## Händerlid
	undef $cart_prod_count; ## Neu Einlesen des WK erzwingen
	## Bestellung ausführen
	## silent, xmlvorlage, keinen Benutzer anlegen, keine Bestellmails senden
	do_order(1,$actiontemplate,1,$nomails,$atype);
}

# gefüllten Warenkorb bestellen (für angemeldete Benutzer)
sub mypostcart {

	my $actiontemplate = $_[0]; ## ersetzt Bestelldatenvorlage
	my $nomails = $_[1]; ## keine Bestell-Mails senden
	my $atype  = $_[2]; ## Nachrichentype
	
	require "Ibocart.pm";
	require "Ibopay.pm";
	
	fill_log();

	## Bestellung ausführen
	## silent, xmlvorlage, keinen Benutzer anlegen, keine Bestellmails senden
	## Bestellung ok Meldung wird aufgerufen -> 0
	do_order(0,$actiontemplate,1,$nomails,$atype);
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
}

return 1;