sub checkcallback { 

# eine Bestellung ohne Zahlungssystem ist ein POST mit $pgid=""
# eine Bestellung mit Zahlungssystem:
# 1. Schritt  POST mit  $pgid="" aber gesetzter Zahlungsart
# 2. Schritt Rückmeldung vom Zahlungssystem
# a) GET
#    ICLEAR:    $pgid=ok4389   
#	 MAPY24:    $pgid=ok5382
#	 SAFERPAY:	$pgid=ok9228
#    worldpay:  $pgid=ok2202
#    PAYSAFE:   $pgid=sonstiges

	$timekey = (time()%9000) + 1000; ## 4 Stellen

#--Antwort URL-----------------------------------------------------------------------------
	if ($ENV{'REQUEST_METHOD'} eq 'GET') {
	  if  ($pgid eq 'ok4389') { ## ICLEAR
# Daten kommen nicht aus cart, sondern sind in der GET QUERY
		plog "D, iclear: $QUERY\n";
		$QUERY =~ s/orderok4389,//;	
		my @pairs =  split( /&/, $QUERY);
		foreach $p (@pairs) {
			($name,$val) =  split(/=/,$p);
		    $val =~ tr/+/ /; ## '+' nach ' ' 
			$val = &retrans($val); ##nach ANSI für Mailausgabe
			$val =~ tr/,/ /;         ## ',' nach ' ',wg. logfile 
			$val =~ tr/\"/\'/;       ## '"' nach ' '',wg. logfile 
			$ICFORM{$name} = $val; 
#			plog "D, n=$name ,v=$val\n";
		}
		if ($ICFORM{'Status'} eq 'failed') {
			message($RES{"$lng-TEXT150"},$RES{"$lng-TEXT151"},$pimage[$PGIDS_PAGEINDEX{8}],1);
			exit;
		 }
		 $key = $ICFORM{'?BasketID'};
		 my @t = split(/p/,$key);
		 $key = $t[0];
	     my $cart=$temp_cart_dir . "/" . $key;
		 plog "D, iclear: $cart\n";
 	     refresh_form($cart); ## zusätzliche Daten holen
		 # Zeitanhang mit Warenkorb vergleichen
		 if ($t[1] != $FORM{'_timekey_'}) {
			message($RES{"$lng-TEXT150"},$RES{"$lng-TEXT151"},$pimage[$PGIDS_PAGEINDEX{8}],1);
			exit;
		 }
		($FORM{$pf_Name},$FORM{$pf_Vorname},$FORM{$pf_Firma},$lfirma2,$FORM{$pf_Strasse},$FORM{$pf_PLZ},$FORM{$pf_Ort},
			$FORM{$pf_LKZ},$FORM{$pf_Telefon},$FORM{$pf_eMail})=split(/::/,$ICFORM{'Lieferadresse'});
		($FORM{'icName'},$FORM{'icVorname'},$FORM{'icFirma'},
		 $kfirma2,$FORM{'icStrasse'},$FORM{'icPLZ'},
		 $FORM{'icOrt'},$FORM{'icLKZ'},$FORM{'icTelefon'})=split(/::/,$ICFORM{'Kundenadresse'});
	  }
	  elsif  ($pgid eq 'ok5382') { ## mpay24
		 my @t = split(/p/,$key);
		 $key = $t[0];
	     my $cart=$temp_cart_dir . "/" . $key;
		 plog "D, mpay24: $cart $prod\n";
 	     refresh_form($cart); ## zusätzliche Daten holen
		 $FORM{$pf_zahlung} = "KKarte-mpay24";
		 $FORM{$pf_KGesellschaft} = $prod;
		 # Zeitanhang mit Warenkorb vergleichen
#		 if ($t[1] != $FORM{'_timekey_'}) {
#			message($RES{"$lng-TEXT150"},$RES{"$lng-TEXT151"},$pimage[$PGIDS_PAGEINDEX{8}],1);
#			exit;
#		 }
		 ## ok Bestellung abschicken
	  }
	  elsif  ($pgid eq 'ok9228') { ## saferpay
	     my $cart=$temp_cart_dir . "/" . $key;
		 plog "D, saferpay: $cart $prod\n";
 	     refresh_form($cart); ## zusätzliche Daten holen
		 $FORM{$pf_zahlung} = "KKarte-saferpay";
	  }
	  else { ## GET paysafe
			plog "D,33 refresh_form: $QUERY\n"; 
			refresh_form($cart);
	  }	
	}	

 	else {
		$cart=$temp_cart_dir . "/" . $key;
		if ($ENV{'REQUEST_METHOD'} eq 'POST')  {
			if ($pgid =~/^ok2202=/) { ## worldpay ntwortet auch mit POST
				plog "D, worldpay: $FORM{'cartId'}, $FORM{'transStatus'}, $FORM{'_timekey_'}, $FORM{'MC_timekey'}\n";
				if ($FORM{'transStatus'} eq 'Y') {
	  				my $cart = $temp_cart_dir . "/" . $FORM{'cartId'};
					$key = $FORM{'cartId'}; ## Globale Variable für WK-Id
					$rawkey = $key; ## für Transactionid
	 				refresh_form($cart); ## zusätzliche Daten holen
					undef $cart_prod_count; ## damit WK in jedem Fall  neu gelesen wird
					plog "D, worldpay2: $FORM{'cartId'}, $FORM{'transStatus'}, $FORM{'_timekey_'}, $FORM{'MC_timekey'}\n";
					if ($FORM{'_timekey_'} != $FORM{'MC_timekey'}) {
						message($RES{"$lng-TEXT150"},$RES{"$lng-TEXT151"},$pimage[$PGIDS_PAGEINDEX{8}],1);
						exit;
					}	
					$FORM{$pf_zahlung} = "KKarte-worldpay";
				} else {
					message($RES{"$lng-TEXT150"},$RES{"$lng-TEXT151"},$pimage[$PGIDS_PAGEINDEX{8}],1);
					exit;
				}
			} else {  ## POST Bestellformular abgeschickt
				# Zeitschlüssel mitspeichern
				$input .= "&_timekey_=$timekey";
				plog "D,22 cart_form\n";
				cart_form(); ## Variablen aus dem Bestellformular zwischenspeichern
			}
		}
    }	 
}

# return 0 script beenden =  Übergabe der Daten  an Zahlungssystem initiert
# return 1 Bestellung positiv abgeschlossen, Mails verschicken etc. 
sub initpayment {

	my ($rc, $code, $msg, $r_amount, $r_currency);
	my $mid		 = '0';
	my $config	 = '/etc/merchant.properties';
	my $currency = 'DEM';

	# Überprüfen ob eine Zahlungsart eingestellt ist
	if (($pgid ne "ok7845") && (($zahlungssystem[$gzahlungsart_index] == 7845)
	                            || ($zahlungssystem[$gzahlungsart_index] == 7844))) {
		#--paysafercard : create_disposition -------------------------------------------------------------------
		#  Übermittelung der Daten an Paysafe
		require Paysafe;
		
		# Zeit anhängen
		my $psckey = $key ."p" . $timekey;
		my $okurl  = "$script_home/iboshop.cgi?orderok7845,$psckey";
		my $nokurl = "$script_home/iboshop.cgi?ordernok7845,$psckey";


		($rc, $code, $msg) = Paysafe::create_disposition($mid, $psckey, $sumto2dec,
					$currency, $okurl, $nokurl, $config);
		if ($rc == 2) {
		 	&ack_sys_err("not ok 1\n  (Error " . $code . ": " . $msg .")\n $mid, $psckey, $sumto2dec, $currency, $okurl, $nokurl, $config "); 
		} 
		if ($zahlungssystem[$gzahlungsart_index] == 7845) {
			$pstr ="https://customer.cc.at.paysafecard.com/psccustomer/GetCustomerPanelServlet?" .
			"mid=$mid&mtid=$psckey&amount=$sumto2dec&currency=$currency";
		} else { ## Testbetrieb
			$pstr ="https://194.196.196.243/psccustomer/GetCustomerPanelServlet?" .
			"mid=$mid&mtid=$psckey&amount=$sumto2dec&currency=$currency";
		} 

		# Durch Prozess überprüfen, ob Zahlung erfolgt ist
		system("/usr/bin/perl paycheck.pl $psckey > /dev/null 2>&1 &");

		plog "D, paysafe: wait for check disposition state\n";


		print "Content-type: text/html\n";
		print "Location:  $pstr\n\n";

		return 0;
	}

	if (($pgid ne "ok5382") && ($zahlungssystem[$gzahlungsart_index] == 5382)) {
		#-- mPAY24 -----------------------------------------------------------------------
		#   Schritt 1 Übermittelung der Daten an mpay
		## my $mpaykey = $key . "p" . $timekey;
		my $mpaykey = $key;
		## zunächst gleiche Shop-Id wie bei Iclear verwenden
		my $parameter = "OPERATION=SELECTPAYMENT&SPID=000000&TID=$mpaykey";
		my $pstr ="https://www.mpay24.com/bin/at/etpv1?$parameter";

		#MDXI - Datei erzeugen, Template ist identisch mit Bestelldatenvorlage
		if (length($h_bestelldaten_vorl)) {
			$xmlstring = join('',@m_xmlalines);
			$xmlstring = subst_form_ident($xmlstring,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,1,$h_url,$h_impressum);
			$xmlstring =~s/,/\\,/g; ## Komma durch Quote Komma ersetzen
			$xmlstring =~s/\n//g;   ## Zeilenumbrueche raus
		}
		my $xd=$temp_cart_dir . "/" . "mxd$mpaykey.xml";
		open(MXD, ">$xd") || &ack_sys_err("5382 $xd can't create xml file in $script_home/$temp_cart_dir $!\n"); 
		print MXD $xmlstring;
		close MXD;

		plog "D, mpay24: $pstr\n";
		# mpay Seite aufrufen
		print "Content-type: text/html\n";
		print "Location:  $pstr\n\n";

		return 0;
	}
	if (($pgid ne "ok4389") && ($zahlungssystem[$gzahlungsart_index] == 4389)) {
		#-- ICLEAR -----------------------------------------------------------------------
		#   Übermittelung der Daten an Iclear
		my $iclearkey = $key . "p" . $timekey;
		my $b = "-842150451";

		my $cp;
		my $artikel;
		for ($i=0; $i <= $#product_id;++$i) {
			## falls Preise über SSP verändert werden 
			if (defined &Callback::modify_iclear_price) {
				$cp = &Callback::modify_iclear_price($i,$#product_cnt);
			} else {
				$cp = $compute_price[$i];
			}
			if ($b)  {
				$netto = $cp;
				$brutto = $cp * (1 + $custsatz[$i]/100);
			} else {
				if ($cp) {$netto = $cp / (1 + $custsatz[$i]/100);}
				else {$netto = 0;}
				$brutto = $cp;
			}
			plog "D,ICLEAR: $compute_price[$i] $brutto $netto \n";
			my $tmp = $cdesc[$i];
			$tmp=~tr/\n\r/ /;
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",$tmp,$raw_product_id[$i],$product_cnt[$i],$netto,$brutto,$custsatz[$i]);
		}
		if (($rbrutto < -0.001) || ($h_rabatt_immer_anz > 0)) { ++$i;
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",$RES{"$lng-TEXT012"},"_r1",1,$rnetto,$rbrutto,16.000000);
		}
		if (($minderbetrag > 0.001) || ($h_minderk_immer_anz > 0)) { ++$i;
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",$RES{"$lng-TEXT216"},"_m1",1,$mnetto,$mbrutto,16.000000);
		}
		if (($versandbetrag > 0.001) || ($h_versandk_immer_anz > 0)) { ++$i;
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",$RES{"$lng-TEXT011"},"_v1",1,$vnetto,$vbrutto,16.000000);
		}
		if (($zahlkosten != 0) || ($h_zahlungsk_immer_anz > 0)) { ++$i;
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",$RES{"$lng-TEXT217"},"_z1",1,$znetto,$zbrutto,16.000000);
		}

		$artikel = urlcode($artikel);
		my $parameter = "ShopID=000000&BasketID=$iclearkey&Currency=$currency&ProductIndex=$i&Products=$artikel";
		my $pstr ="https://www.iclear.de/servlets/BuyToolUniversal2e?$parameter";

		plog "D, iclear: $pstr\n";
		# Iclear Seite aufrufen
		print "Content-type: text/html\n";
		print "Location:  $pstr\n\n";

		return 0;
	}

	if (($pgid ne "ok9228") && ($zahlungssystem[$gzahlungsart_index] == 9228)) {
		#-- SAVERPAY -----------------------------------------------------------------------
		#   Übermittelung der Daten an Saverpay
		require soplex::saferpay::MessageFactory;

		my $MF = soplex::saferpay::MessageFactory->new();

		my ($spacountid,$saferpayPath) = split(":",'000000');
		if (!length($saferpayPath)) {
			$saferpayPath = "/usr/local/saferpay/";
		}
		$MF->Open($saferpayPath);


		my ($scriptlink,$backlink,$successlink);
		if (!$secure) {
			$scriptlink =  "$script_home/iboshop.cgi";
			$backlink = "$scriptlink?showidfr,$key";
			$successlink = "$scriptlink?orderok9228,$key";
		}		
		else {
		    $scriptlink =  "$sec_script_home/iboshop.cgi";
			$backlink = "$scriptlink?sshowidfr,$key";
			$successlink = "$scriptlink?orderok9228,$key,$secflag,";
		}
 	    my $MO = $MF->CreatePayInit(DELIVERY => "no",
			 AMOUNT => $sumto2dec*100,
			 CURRENCY => 'DEM',
			 DESCRIPTION => 'Ihr Einkauf in unserem Online Shop',
			 SUCCESSLINK => $successlink,
			 BACKLINK => $backlink,
			 FAILLINK => $backlink,
			 ACCOUNTID => $spacountid,
			 ALLOWCOLLECT => "no",
			 CCCVC => "yes",
			 ORDERID => $key);
 
 		my $pstr = $MO->GetURL();
		
		
		print "Content-type: text/html\n";
		print "Location:  $pstr\n\n";

		return 0;

	}
	# paysafecart Fehler
	if (($pgid eq "nok7845") && (($zahlungssystem[$gzahlungsart_index] == 7845)
								|| ($zahlungssystem[$gzahlungsart_index] == 7844))) {
			message($RES{"$lng-TEXT150"},$RES{"$lng-TEXT151"},$pimage[$PGIDS_PAGEINDEX{8}],1);
			exit;
	}
	if (($pgid eq "ok7845") && (($zahlungssystem[$gzahlungsart_index] == 7845)
	                            || ($zahlungssystem[$gzahlungsart_index] == 7844))) {
		#--paysafercard execute_debit---------------------------------------------------------------------
		# Antwort von Paysafe oder Überwachung durch paycheck.pl
		require Paysafe;
	    ($rc, $code, $msg, $sumto2dec, $currency, $state) = Paysafe::get_disposition_state ($mid, $rawkey, $config);
		plog "D,$paycheck paysafe: get_disposition_state: $rc, $code, $msg, $sumto2dec, $currency, $state \n";
		if (!$rc) {
			if ($state eq 'X') { ## Betrag wurde abgebucht  
			      return; ## beenden 
			}
			if ($state eq 'C') { ## Keine Karten eingegeben  
			      return; ## beenden 
			}
			if ($state eq 'D') { ## Betrag ist autorisiert aber ok URL fehlte  
# Wegen Verbindungsabbruch etc.
				($rc, $code, $msg) = Paysafe::execute_debit($mid, $rawkey, $sumto2dec,$currency,1, $config);
				plog "D,$paycheck paysafe: execute_debit: $rc, $code, $msg\n";
				if (($rc == 2) && !$paycheck) {
					&ack_sys_err("not ok 2\n  (Error " . $code . ": " . $msg .")\n  $mid, $key, $sumto2dec, $currency, 1, $config"); 
				}
				$zahlungsdaten .= " (transaction-id: $rawkey)"; ##
				return 1; ## weiter
			}
		}
		return 0; ## beenden
	}
	if ((!($pgid =~/^ok2202=/)) && ($zahlungssystem[$gzahlungsart_index] == 2202)) {
		#-- WorldPay -----------------------------------------------------------------------
		#   Schritt 1 Übermittelung der Daten per AutoPost an WorldPay
		plog "D, worldpay\n";
		print "Content-type: text/html\n\n";
		my $wpdesc = $FORM{'worldpaydesc'} || "Ihr Einkauf in unserem Online Shop";
		my $wpcurrency = $FORM{'worldpaycurrency'} || "EUR"; 
		my $pt = qq|
<HTML>
<HEAD>
<META HTTP-EQUIV="Content-Type" CONTENT="text/html; charset=iso-8859-1">
<TITLE>Transfer to WorldPay</TITLE>
<script>
function DoSubmit() {
  document.formwp.submit();
}
</script>
</HEAD>
<BODY OnLoad=DoSubmit()>
<p>Sie werden bald weitergeleitet ... nach WorldPay<p>
<p>You are forwarded soon ... to WorldPay</p>
<form Name="formwp" action="https://select.worldpay.com/wcc/purchase" method=post>
<input type=hidden name="instId" value="85217">
<input type=hidden name="cartId" value="$key">
<input type=hidden name="MC_timekey" value="$timekey">
<input type=hidden name="amount" value="$sumto2dec">
<input type=hidden name="currency" value="$wpcurrency">
<input type=hidden name="desc" value="$wpdesc">
<input type=hidden name="testMode" value="100">
<input type=hidden name="email" value="$FORM{$pf_eMail}">
<input type=hidden name="name" value="$FORM{$pf_Vorname} $FORM{$pf_Name}">
<input type=hidden name="address" value="$FORM{$pf_Strasse}\n$FORM{$pf_PLZ} $FORM{$pf_Ort}">
<input type=hidden name="country" value="$FORM{$pf_LKZ}">
<input type=hidden name="lang" value="$FORM{'worldpaylang'}">
<noscript><input type=submit value="Go"></noscript> 
</form></P>
</BODY>
</HTML>|;


		print $pt;

		return 0;
	}


	return 1;
}

return 1;

#
#<BODY OnLoad=DoSubmit()>

#<noscript><input type=submit value="Go"></noscript> 
#<input type=submit value="Go"> 

#
#
