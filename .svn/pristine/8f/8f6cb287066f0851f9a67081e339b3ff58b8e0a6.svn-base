#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
# 
#! 
#! Copyright (c)  2000-2005 by IBO. All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany

$sandbox="!PPSANDBOX!";

sub format_textmail {

	my $atype = $_[0];
	
	#__kundenname__
	$customername = $FORM{$pf_Anrede}." ".$FORM{$pf_Vorname}." ".$FORM{$pf_Name};

	#__kundendaten__
	$customer  = $FORM{$pf_Firma}."\n".$customername . "\n"; 
	$customer .= $FORM{$pf_Strasse} ."\n";
	$customer .= $FORM{$pf_LKZ}." ".$FORM{$pf_PLZ}." ".$FORM{$pf_Ort}."\n";
	$customer .= "eMail: ". $FORM{$pf_eMail}."\n";
    if ($FORM{$pf_Telefon}) {
		$customer .= "Tel.: ". $FORM{$pf_Telefon}."\n";
	}
    if ($FORM{$pf_Fax}) {
		$customer .= "Fax: ". $FORM{$pf_Fax}."\n";
	}
	my @article_list;
	my @raw_article_list;

	$log2 = ",$atype"; ## Notify-Type
	
	$sum=0; $count=0;
	# Text-Mail formatieren
	my $order = sprintf("%-12.12s %-30.30s %4.4s %12.12s %12.12s\n",$RES{"$lng-TEXT006"},$RES{"$lng-TEXT007"},$RES{"$lng-TEXT008"},$RES{"$lng-TEXT009"},$RES{"$lng-TEXT010"});
	for ($i=0; $i <= $#product_id;++$i) {
		my $z, $ch;
		# Listboxen	
		if (length($czusatz1[$i]) > 1) {$z =  " " . &rtb($czusatz1[$i]);}
		if (length($czusatz2[$i]) > 1) {$z .= " " . &rtb($czusatz2[$i]);}
		$ch =""; if (length($chdesc[$i]) > 1) {$ch = &rtbbr($chdesc[$i]) . " ";}
		$z = "" if ("!HIDEPROPERTYTEXT!" > 0);
		my @myi =  &createcolumns($product_id[$i] . $czusatz1id[$i] . $czusatz2id[$i] . $z,12);

		# Falls gewünscht und vorhanden
		$zi=""; ## null setzen
		if ( "!ZUSATZINMAIL!"  && (length($czusatztext[$i]) > 2)) {
			$zi = " -- " . &rtb($czusatztext[$i]);}
		my @myb =  &createcolumns($ch . &rtbbr($cdesc[$i]) . $zi,30);
#		my @myb =  &createcolumns(&retrans($cdesc[$i]) . $zi,30);
		my @mya =  &createcolumns($product_cnt[$i],4);
		my @mye =  &numbercolumns(&fpm($compute_price[$i]),12);
		my @myg =  &numbercolumns(&fpm($compute_price[$i]*$product_cnt[$i]),12);

		## falls Preise über SSP verändert werden 
		my $cp;
		if (defined &Callback::modify_history_price) {
			$cp = &Callback::modify_history_price($i,$#product_cnt);
		} else {
			$cp = $compute_price[$i];
		}

		## Wird auch so wie hier erstellt in do_order() verwendet!
		## (Globale Variable)
		$log2 .= ",$raw_product_id[$i],$product_cnt[$i],$cp,$cart_custp[$i]";
		foreach my $n (@extorderposname) {
			my $m = "ccartident_$n";
#			plog "$i: $m : $$m[$i]\n";
	        $log2 .= "," . quotl($$m[$i]);
		}
		
		#Bestellung in Order Liste abspeichern 

		my $artikel=$PIDS_SUBITEM{$product_id[$i]}; ## ist es ein Subartikel
	    if (length($artikel) == 0) {$artikel = $product_id[$i];} ## keiner

		$article_list[$i] = $artikel; 	
		$raw_article_list[$i] = $raw_product_id[$i];

#		plog "artikel: $artikel produkt_id: $product_id[$i]\n";


		$count += $product_cnt[$i];
		$followup  = 1; $lc = 0;
		while ($followup) {
			$followup  = 0;
			if ($#myi >= $lc) {
				$order .= sprintf "%-12.12s ",$myi[$lc]; $followup  = 1;
			} else {$order .=	sprintf "%12.12s ","";}
			if ($#myb >= $lc) {
				$order .= sprintf "%-30.30s ",$myb[$lc]; $followup  = 1;
			} else {$order .=	sprintf "%30.30s ","";}
			if ($#mya >= $lc) {
				$order .= sprintf "%4.4s ",$mya[$lc]; $followup  = 1;
			} else {$order .=	sprintf "%4.4s ","";}
			if ($#mye >= $lc) {
				$order .= sprintf "%12.12s ",$mye[$lc]; $followup  = 1;
			} else {$order .=	sprintf "%12.12s ","";}
			if ($#myg >= $lc) {
				$order .= sprintf "%12.12s",$myg[$lc]; $followup  = 1;
			} else {$order .=	sprintf "%12.12s","";}
			$order .=	sprintf("\n");
			++$lc;
		}
	}
	$order .= sprintf("%50s------------------------\n","");
	if (($zwischensumme > 0.001)) { 
		my @rb = &numbercolumns(&fpm($zwischensumme),12);
		$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT218"},$rb[0]);
		if ($rb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$rb[1]);}
		$order .= sprintf("%50s------------------------\n","");
	}
 	if (defined &Callback::invoice_addpos_mail) {
		my @extra = &Callback::invoice_addpos_mail();
		my @ek = &numbercolumns(&fpm($extra[0]),12);
		$order .= sprintf("%61.61s %-12.12s\n",$extra[1],$ek[0]);
		if ($ek[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$ek[1]);}
	}
	if (($rabattbetrag < -0.001) || ($h_rabatt_immer_anz > 0)) { 
		my @rb = &numbercolumns(&fpm($rabattbetrag),12);
		$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT012"},$rb[0]);
		if ($rb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$rb[1]);}
	}
	if (($myrabattbetrag < -0.001) || ($h_rabatt_immer_anz > 0)) { 
		my @rb = &numbercolumns(&fpm($myrabattbetrag),12);
		$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT220"},$rb[0]);
		if ($rb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$rb[1]);}
	}
	if (($minderbetrag > 0.001) || ($h_minderk_immer_anz > 0)) {
		my @vb = &numbercolumns(&fpm($minderbetrag),12);
		$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT216"},$vb[0]);
		if ($vb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$vb[1]);}
	}
	if (($versandbetrag > 0.001) || ($h_versandk_immer_anz > 0)) {
		my @vb = &numbercolumns(&fpm($versandbetrag),12);
		$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT011"},$vb[0]);
		if ($vb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$vb[1]);}
	}
	if (($zahlkosten != 0) || ($h_zahlungsk_immer_anz > 0)) { 
		my @zk = &numbercolumns(&fpm($zahlkosten),12);
		$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT217"},$zk[0]);
		if ($zk[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$zk[1]);}
	}
 	if (defined &Callback::invoice_addpos_mail) {
		my @extra = &Callback::invoice_addpos_mail();
		my @ek = &numbercolumns(&fpm($extra[0]),12);
		$order .= sprintf("%61.61s %-12.12s\n",$extra[1],$ek[0]);
		if ($ek[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$ek[1]);}
	}
 	$order .= sprintf("%50s------------------------\n","");
	my @rb = &numbercolumns(&fpm($cp_sumto_netto),12);
	$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT219"},$rb[0]);
	if ($rb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$rb[1]);}

    # Umsatzsteuerbetraege ausgeben
	if (($cp_taxtotals[0] > 0.001) || ($h_ust_immer_anz > 0)) { 
		my @ub = &numbercolumns(&fpm($cp_taxtotals[0]),12);
		if (!UST!) {
			$order .= sprintf("%53.53s (%4.1f%%) %-12.12s\n",$RES{"$lng-TEXT013"},'!UST!',$ub[0]);
		}
		if ($ub[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$ub[1]);}
	}
	if (($cp_taxtotals[1] > 0.001) || ($h_ust_immer_anz > 0)) { 
		my @ub = &numbercolumns(&fpm($cp_taxtotals[1]),12);
		if (!UST2!) {
			$order .= sprintf("%53.53s (%4.1f%%) %-12.12s\n",$RES{"$lng-TEXT013"},'!UST2!',$ub[0]);
		}
		if ($ub[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$ub[1]);}
	}
	if (($cp_taxtotals[2] > 0.001) || ($h_ust_immer_anz > 0)) { 
		my @ub = &numbercolumns(&fpm($cp_taxtotals[2]),12);
		if (!UST3!) {
			$order .= sprintf("%53.53s (%4.1f%%) %-12.12s\n",$RES{"$lng-TEXT013"},'!UST3!',$ub[0]);
		}
		if ($ub[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$ub[1]);}
	}

	$order .= sprintf("%50s------------------------\n","");
	my @su = &numbercolumns(&fpm($cp_sumto),12);
	$order .= sprintf("%12.12s %-32.32s %3d %11s %-12.12s\n","",
				$RES{"$lng-TEXT214"},$count,$RES{"$lng-TEXT215"},$su[0]);
	if ($su[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$su[1]);}
	return $order;
} 


#-----------------------------------------------------------------------------
sub do_order {
	my $do_order_silent = $_[0]; ## keine interaktive Bestellung
	my $actiontemplate = $_[1];  ## xml-template für Aktion
	my $create_no_user = $_[2];  ## keinen Benutzer anlegen 
	my $no_mails = $_[3]; ## keine Mails senden, bedeutete auch keine Bestellung !
	my $atype = $_[4] || "0";    ## type der Aktionsnachricht (0 == Standardbestellung)
	my $olstep2 = $_[5];		 ## 2. Schritt (Freigabe) im Bestellablauf
	
    my $xmltemplate;
    plog "D,do_order: silent: $do_order_silent ol2: $olstep2 $actiontemplate\n";

	if ($do_order_silent && length($actiontemplate)) {
		$xmltemplate = "$catalog_home/$actiontemplate";
	} elsif (length($h_bestelldaten_vorl)) {
			$xmltemplate = "$catalog_home/$h_bestelldaten_vorl";
	}

	
	#Warenkorbdaten auslesen. bei SilentCommerce auch Notify ohne Artikel
	if (!get_cart() && !$do_order_silent) { ## keine Artikel, gleiche Fehlermeldung wie falsche Mail
		plog "E,",$log1,$log2,"\n";
		message($RES{"$lng-TEXT001"}. " (727)",$RES{"$lng-TEXT002"},0);
	}
	
	#Bestelldaten
	
	plog "prodlist:$prodlist_sql\n";
	readCatalog("",$prodlist_sql,2);

	my $file = "$catalog_home/$h_cust_ack";
	my $zahlart;

	# Falls nur eine Zahlungsart vorhanden ist
	if ($gzahlungsart_selected == $unknown) {$zahlart = 1;}
	else {$zahlart = $gzahlungsart_index;}

	plog "D,$pgid,do_order $zahlungssystem[$zahlart] $mailtemplates[$zahlart]\n";

	calculateInvoice(); ## falls bisher noch nicht berechnet
	my $order = format_textmail($atype); # Textmail und Identifier für Textmail u.a. wg. $log2 immer erzeugen
	$sumto2dec = sprintf("%.2f",$cp_sumto); ## 2 Dezimalstellen

	if (!$olstep2) {
		if (!initpayment()) {return;};
	}
	
	plog "D, ol2step: $olstep2  Order-Zahlungsart: $pgid $zahlungssystem[$gzahlungsart_index]\n";

	my $oldorderid; ## Orderid der alten Bestelllung
	
	if (!$olstep2) {

		## Kunde eintragen, wenn nicht angemeldet und Flags entsprechend
		if (!length($my_kundennr) && ("!KUNDEAUTO!") && !$create_no_user) {
			require "Ibouser.pm";
			$my_kundennr = writeUser(); # Werte aus Formular eintragen
		}

		plog "D,before_process: ol2step: $olstep2 \n";

	    #Callback::before_process_order_template()
	    if(defined(&Callback::before_process_order_template)) {
			## Kann FORM-Variablen für zusätzliche Ausgaben (z.B. Bonitätscheck definieren)
			&Callback::before_process_order_template();
		}
		## Warenkorbdatei lesen
		my $cart="$temp_cart_dir/$key";
		open(CART, "<$cart"); 
		my @clines = <CART>; close CART;
		my $carttext = join("\n",@clines);

	#	## Bestellung in DB eintragen inkl. Warenkorb
		$gOrderId = logOrder($my_kundennr,$h_id,get_subcat(),$key,"FORM",$atype,$carttext);
		## Falls es sich um eine modifizierte Bestellung handelt
		$oldorderid = cart_read_var("orderid");
		if ($oldorderid > 0) {
			cancelOrder($oldorderid,$gOrderId);
		}
	}
	
	if (!$gOrderId && $olstep2) { ## Bestellung freischalten
		$gOrderId = cart_read_var("orderid",1); ## Bestellnummer aus WK holen (reverse lesen)
	}
	
	if (length($mailtemplates[$zahlart]) > 3) {
		$file = $catalog_home .  "/" . $mailtemplates[$zahlart];
	}


	plog "D,mails: ol2step: $olstep2 oldorderid:$oldorderid\n";

	# Mail an Kunde geht raus
	if (!$olstep2) {
		@c_alines =();
		if ($file =~ /\.htm?/i)  { ##html-mail
			$gm_clines_html = 1;
			push(@c_alines,"MIME-Version: 1.0\nContent-Type: text/html;\n\n");
		} else {
			$gm_clines_html = 0;
			push(@c_alines,"\n"); ## Nach Subject eine Leerzeile
		}
		myshowcart($file,'','',"c_alines",'','',!$gm_clines_html);
	}
    if (1) { # Mail an Händler
		$file = "$catalog_home/$h_merch_ack";
		@m_alines =(); 
		if ( $file =~ /\.htm?/i)  { ##html-mail
			$gm_alines_html = 1;
			push(@m_alines,"MIME-Version: 1.0\nContent-Type: text/html;\n\n");
		} else {
			$gm_alines_html = 0;
			push(@m_alines,"\n"); ## Nach Subject eine Leerzeile
		}
		myshowcart($file,'','',"m_alines",'','',!$gm_alines_html);
	}
    if ($olstep2) { # Erst im 2. Step an l-shop
		# Bestellmail für Händler
		if (length($h_merch_ack2) > 1) {
			$file = "$catalog_home/$h_merch_ack2";
			@m_a2lines =();
			if ( $file =~ /\.htm?/i)  { ##html-mail
				$gm_2alines_html = 1;
				push(@m_a2lines,"MIME-Version: 1.0\nContent-Type: text/html;\n\n");
			} else {
 				$gm_2alines_html = 0;
				push(@m_a2lines,"\n"); ## Nach Subject eine Leerzeile
			}
			myshowcart($file,'','',"m_a2lines",'','',!$gm_a2lines_html);
		}
		# xmldatei generieren 

		if ( length($xmltemplate) ) {
			my $xmlflag = 0;
				## ist es wirklich eine XML-Vorlage ?
				if ($xmltemplate =~ /.xml$/) {$xmlflag = 1;}
		#	     plog "D,3: |$xmltemplate|\n";
	 			myshowcart($xmltemplate,'','',"m_xmlalines",$xmlflag);
		}


		if(defined(&Callback::after_process_order_template)) {
			my $i;
			for ($i=0; $i <= $#m_xmlalines; ++$i) {
				## kein HTML sondern nur Text ausgeben (Jaeger)
				$m_xmlalines[$i] = subst_form_ident($m_xmlalines[$i],$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,0,$h_url,$h_impressum);
	#			plog "D, $m_xmlalines[$i]\n"
			}
			&Callback::after_process_order_template("main::m_xmlalines",$temp_cart_dir);
		}

	}
#------------------------------------------------------------------------------------------------
	if (!$olstep2) {
		## Bestätigungsfenster
		if ($do_order_silent != 1) {
			message($RES{"$lng-TEXT004"},$RES{"$lng-TEXT003"},1,1);
		}

    }
    

	## füer Benutzer ohne Anmeldung
	$my_subcatid  = $my_subcatid || "-1";
	$log1 .= ",$h_id,$my_kundennr,$my_subcatid"; ## Ergänzungsfelder

	# für Identifier __transactionid__
	$FORM{'transactionid'} = $rawkey;
	$FORM{$pf_OrderId} = $gOrderId;
	$FORM{$pf_adsource} = $g_adsource;

	if (!$no_mails) {
		my $c_mailtext;
	    if (!$olstep2) { # nur im ersten Schritt
			foreach $ln (@c_alines) {
				$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,$gm_clines_html,$h_url,$h_impressum);
				$c_mailtext .= $ln;
			}
			if (!$oldorderid) { ## nur wenn es sich nicht um eine bearbeitete Bestellellung handelt
				mailto($FORM{$pf_eMail},$h_emailreply,$c_mailtext,$h_csubj,$h_emailreply);
			}
		}

		# immer 
		my $m_mailtext;	
		foreach $ln (@m_alines) {
			$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,$gm_alines_html,$h_url,$h_impressum);
			$m_mailtext .= $ln;
		}
		if ($olstep2) {
			mailto($h_email,$FORM{$pf_eMail},$m_mailtext,"BESTELLT:" . $h_msubj,$FORM{$pf_eMail});
		} else {
			mailto($h_email,$FORM{$pf_eMail},$m_mailtext,$h_msubj,$FORM{$pf_eMail});
		}		
			
		$m_mailtext = "";
		if ($olstep2) { ## Bestellmail für Lshop
			if (length($h_merch_ack2) > 1) {
				foreach $ln (@m_a2lines) {
					$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,$gm_a2lines_html,$h_url,$h_impressum);
					$m_mailtext .= $ln;
				}
				mailto($h_email2,$FORM{$pf_eMail},$m_mailtext,$h_msubj,$FORM{$pf_eMail});
			}
		}
	}

# xmldatei generieren
	my $xmlstring;
	if (length($xmltemplate)) {
		$xmlstring = join("",@m_xmlalines);
#		plog "---$xmlstring";
		$xmlstring = subst_form_ident($xmlstring,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,1,$h_url,$h_impressum);
		$xmlstring = quotl($xmlstring);
	}
	$xmlstring = ",$xmlstring";   ## Komma als Trennzeichen

    ## Benutzer mit Vornmane test/Test
	my $testmode = 0;
	if ($FORM{$pf_Vorname} =~ /^test/i) {
		$testmode  = 1;
	}
	
	my $zusatz;  ## Zusätzliche Felder bei ermitteln
	my %KNOWNFORMFIELDS = {}; 	## um weitere Felder für logdatei zu finden 
	$KNOWNFORMFIELDS{$pf_Anrede} = 1;	$KNOWNFORMFIELDS{$pf_Vorname} = 1;	$KNOWNFORMFIELDS{$pf_Name} = 1;
	$KNOWNFORMFIELDS{$pf_Firma} = 1;	$KNOWNFORMFIELDS{$pf_Strasse} = 1;	$KNOWNFORMFIELDS{$pf_PLZ} = 1;
	$KNOWNFORMFIELDS{$pf_Ort} = 1;     $KNOWNFORMFIELDS{$pf_eMail} = 1;	$KNOWNFORMFIELDS{$pf_Telefon} = 1;
	$KNOWNFORMFIELDS{$pf_Fax} = 1; 	$KNOWNFORMFIELDS{$pf_zahlung} = 1;	$KNOWNFORMFIELDS{$pf_LKZ} = 1;
	$KNOWNFORMFIELDS{$pf_Konto} = 1;   $KNOWNFORMFIELDS{$pf_BLZ} = 1; 	$KNOWNFORMFIELDS{$pf_KNr} = 1;
	$KNOWNFORMFIELDS{$pf_KGesellschaft} = 1; $KNOWNFORMFIELDS{$pf_GMonat} = 1; $KNOWNFORMFIELDS{$pf_GJahr} = 1;
	$KNOWNFORMFIELDS{'send'} = 1;
	foreach $i (@extusername) { ## benutzerdefinierte Felder
		$KNOWNFORMFIELDS{$i} = 1;
	}
	my $k = 0;
	foreach $k (keys(%FORM)) { ## nur unbekannte Felder
		if (!defined $KNOWNFORMFIELDS{$k}) {
			if ((length($FORM{$k})>0) && ($k !~ /_required/i)) {
				$zusatz .= "|$k = " . rtb($FORM{$k}) . "|";
			}
		}
	}
	#	plog "xxxxx: $zusatz\n";
	$log1 .= ",";
	if (length($zusatz) > 0) { $log1 .= quotl($zusatz); }
	#	plog "xxxxx: $log1\n";

	## NOFAVORDER =  Bestellung nicht als Favoriten merken
	my $favorder = 1;
	if ($my_ivalue{'NOFAVORDER'} > 0) {$favorder = 0;} 

	#vollständigen LOG ausgeben, $log1 ist global
	if ("!LICENSEKEY!" != 0) {plog "X,",&xcode($log1 . "," . $gOrderId . $xmlstring . $log2),"\n";}
	else {plog "I,",$log1 . "," . $gOrderId . $xmlstring . $log2,"\n";}

	
	plog "$no_mails | $olstep2\n";
	
	if (!$no_mails && !$olstep2) {
		#budget verwalten
		#Wenn Var. definiert und nicht leer
		if ((defined $my_ivalue{'XCBUDGET'}) && length($my_ivalue{'XCBUDGET'}) ) {
			my $new = $my_ivalue{'XCBUDGET'} - $cp_sumto_netto; ## Nettoendsumme 
			exec_sql_log("UPDATE $t_usr SET XCBUDGET = '$new' WHERE KUNDENNR  = '$my_kundennr'");  	
		}
		
		$input =""; ## Globale Variable
		
		for ($i=0; $i <= $#product_id;++$i) {
			$input .= "$raw_product_id[$i]=1&"; ## für ESD merken    
			## falls Preise über SSP verändert werden 
			my $cp;
			if (defined &Callback::modify_history_price) {
				$cp = &Callback::modify_history_price($i,$#product_cnt);
			} else {
				$cp = $compute_price[$i];
			}
			## Artikel der Bestellung speichern
			## $i wird als Positionsvariable verwendet
			
			# Beschreibungen auslesen
			my ($descr,$vdescr);
			if (length($chdesc[$i])) {
				# Variantenbeschreibung
				$vdescr = $cdesc[$i];
				# Hauptartikelbeschreibung
				$descr = $chdesc[$i];
			} else {
				$descr = $cdesc[$i];
			}
			
			plog "logOrderItem\n";
			logOrderItem($raw_product_id[$i],$key,$product_cnt[$i],$cp,$gOrderId, $i, $descr, $vdescr);

			my $lbsauto = "cexLBSAUTO";
			if ((!$testmode) && (@$lbsauto[$i]=~ /[-|\d]+/)) { ## Vorname enthält nicht test
				## und Lagerbestand muss Zahl sein
				foreach my $ex (@extitemname) {
					if ($ex eq "LBSAUTO") { ## Lagerstand updaten
						update_item($ex,-$product_cnt[$i],$raw_product_id[$i],$t_item,1); 
					}
				}
				foreach my $ex (@extsitemname) { ## Varianten
					if ($ex eq "LBSAUTO") { ## Lagerstand updaten
						update_item($ex,-$product_cnt[$i],$raw_product_id[$i],$t_sitm,1); 
					}
				}
			}
			# Anzahl verfügbarer Gutscheine updaten
			if ($product_id[$i] =~ /^$KZGS/) {
					my ($islimited) = split(":",$PIDS_STAFM2{$product_id[$i]});
					if ($islimited > 0) {
						update_item(STAFP2,-1,$raw_product_id[$i],$t_item,1); 
					}			
			}
		}
		# Merken welche Artikel gekauft wurden
		foreach my $ex (@extitemname) {
			if ($ex eq "ESDFILE") { ## ESD gewünscht 
				cart_put_formvars("pay");
			}
		}
		my $i = $my_ivalue{'XCCLEAR'};
	#	plog "++++++|$i|\n";
		if ( ($my_ivalue{'XCCLEAR'} ) || (!DELWK! > 0) ) {
			mydelwk(1);  ## Warenkorb löschen ohne Anzeige
		}
	} ## ende !$no_mail
	killOldCarts();
}

# text,width
sub createcolumns {
	my @collines;
	@words = split(/ /,$_[0]);
	my $fl = ""; ## formated line
	my $l = 0;
	foreach $w (@words) {
		$l = $l  + length($w) + 1;
		if ($l > ($_[1] + 1)) {
			push (@collines,$fl);
			$fl=""; $l = length($w) + 1;
		}
		$fl.= "$w ";
	}
	$fl =~ s/ $//; ## letztes blank raus
	push (@collines,$fl); return @collines;
}

# Text,Feldbreite, Vorkommastellen (max. 5)
sub numbercolumns {
	my @nclines;
	my ($s,$w,$nw);
	## zusätzliche Länge
	my $fs = ($_[1] - 12). "s"; ## formatstring
#    plog "$_[0]\n";
	my @rw = split(/ /,$_[0]);
	my @words;
    foreach $w (@rw) { if ($w =~/[\w\$€,\.\d]/) {push(@words,$w);}}
    foreach $w (@words) {
#		  plog "$fs nc:$w\n";
		  $_= $w;
		  if (/[,\.\d]{3}/) { ## ist es eine Kommazahl
			  $s .= sprintf("%8s",$w);
	      } else { if (($nw%2)==0) {
						$s .= sprintf("%-4s%" . $fs,$w,""); ## Waehrung zuerst
					} else {
						$s .= sprintf("%4s%" . $fs,$w,""); ## Waehrung hinter Zahl
					}
		  } ++$nw; if  (($nw%2)==0) { push (@nclines,$s); $s ="";} 
    } 
	## "%4s" nur mit 12 als max
	if  ($nw==1) {$s2 = sprintf("%4s","") . $s; push (@nclines,$s2)}; ## nur ein wort
	return @nclines;
}

##See ANSI/ISO/IEC 7812-1-1993 Identification of Issuers - Part 1: Numbering System.
#check credit card length, prefix and checkdigit
sub TesteKarte {
	my $card_num  = $_[0];	my $card_type = $_[1];
	if ($card_num eq "") {return 0;} $card_num =~ tr/0-9 -/0-9/d;  ##Remove spaces and dashes.
	if ($card_num =~ /\D{1,}?/) { return 0;} ##Check for any other non-digits
	my $card_len = length($card_num);
	unless (($card_type eq 'MasterCard' &&  $card_len == 16)  
		||  ($card_type eq 'Visa' && ($card_len == 13 || $card_len == 16))
		||  ($card_type eq 'American Express'   &&  ($card_len == 15))
		||  ($card_type eq 'Diners' && ($card_len == 14))
		||  ($card_type eq 'JCB' && ($card_len == 15 || $card_len == 16 ))
		)
	{return 0;}
	$prefix_type{'51'} = 'MasterCard'; $prefix_type{'52'} 	= 'MasterCard'; $prefix_type{'53'} 	= 'MasterCard';
	$prefix_type{'54'} = 'MasterCard'; $prefix_type{'55'}	= 'MasterCard'; $prefix_type{'4'} 	= 'Visa';
	$prefix_type{'34'} = 'American Express';  $prefix_type{'37'} = 'American Express';
	$prefix_type{'30'} = 'Diners';	$prefix_type{'36'} = 'Diners'; $prefix_type{'38'} = 'Diners';
	$prefix_type{'3'} =  'JCB';	$prefix_type{'2131'} =  'JCB';	$prefix_type{'1800'} =  'JCB';

	if 	($card_type eq 'MasterCard'){$card_prefix = substr($card_num, 0, 2);}      
	elsif($card_type eq 'Visa'){$card_prefix = substr($card_num, 0, 1);}
	elsif($card_type eq 'American Express') {$card_prefix = substr($card_num, 0, 2);}            	
	elsif($card_type eq 'Diners') {$card_prefix = substr($card_num, 0, 2);}
    elsif($card_type eq 'JCB')  {
		$card_prefix = substr($card_num, 0,1); ## Prefix only one digit
		if ( $prefix_type{$card_prefix} eq $card_type) {goto ok;} 
		$card_prefix = substr($card_num, 0,4);
	}
	if ($prefix_type{$card_prefix} ne $card_type) { return 0; }
ok:

# Now do a LUHN MOD 10 check digit check on the card number.
	$weight = 2;$sum = 0;
	for ($i = $card_len - 2; $i >= 0; $i--) 
	{	$curr_digit = substr($card_num, $i, 1);  
		$product = $weight * $curr_digit; $ones= chop($product);$sum += $ones + $product;			
		$weight = $weight % 2 + 1;}   ## 2->1,  1->2 }
	if (substr($card_num, $card_len - 1, 1) == (10 - ($sum % 10)) % 10) {return 1;}
	return 0;
}


sub checkcallback { 

# eine Bestellung ohne Zahlungssystem ist ein POST mit $pgid=""
# eine Bestellung mit Zahlungssystem:
# 1. Schritt  POST mit  $pgid="" aber gesetzter Zahlungsart
# 2. Schritt Rückmeldung vom Zahlungssystem
# a) GET
#    ICLEAR:    $pgid=ok4389   
#	 MAPY24:    $pgid=ok5382
#	 SAFERPAY:	$pgid=ok9228
#	 SAFERPAY-windows:$pgid=ok9229
#    worldpay:  $pgid=ok2202
#    PAYSAFE:   $pgid=sonstiges

	$timekey = (time()%9000) + 1000; ## 4 Stellen
	plog "D, $pgid\n";
	
#--Antwort URL-----------------------------------------------------------------------------
	if ($ENV{'REQUEST_METHOD'} eq 'GET') {
	  if  ($pgid eq 'ok4389') { ## ICLEAR
		my $key = int($rawkey); ## Falls neuer Key erzeugt wurde, alten wieder herstellen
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
			message($RES{"$lng-TEXT150"},$RES{"$lng-TEXT151"},0,1);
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
			message($RES{"$lng-TEXT150"},$RES{"$lng-TEXT151"},0,1);
			exit;
		 }
		($FORM{$pf_Name},$FORM{$pf_Vorname},$FORM{$pf_Firma},$lfirma2,$FORM{$pf_Strasse},$FORM{$pf_PLZ},$FORM{$pf_Ort},
			$FORM{$pf_LKZ},$FORM{$pf_Telefon},$FORM{$pf_eMail})=split(/::/,$ICFORM{'Lieferadresse'});
		($FORM{'icName'},$FORM{'icVorname'},$FORM{'icFirma'},
		 $kfirma2,$FORM{'icStrasse'},$FORM{'icPLZ'},
		 $FORM{'icOrt'},$FORM{'icLKZ'},$FORM{'icTelefon'})=split(/::/,$ICFORM{'Kundenadresse'});
	  }
	  elsif  ($pgid eq 'ok5382') { ## mpay24
		 my $key = int($rawkey); ## Falls neuer Key erzeugt wurde, alten wieder herstellen
		 my @t = split(/p/,$key);
		 $key = $t[0];
	     my $cart=$temp_cart_dir . "/" . $key;
		 plog "D, mpay24: $cart $prod $poffs\n";
		 ## Fehlerfall
		 if ($poffs eq 'ERROR') {exit;}
		  
 	     refresh_form($cart); ## zusätzliche Daten holen

		 $FORM{$pf_zahlung} = "KKarte-mpay24";
		 $FORM{$pf_KGesellschaft} = "$prod Status:$poffs"; ## brand + status
		 
		 # Zeitanhang mit Warenkorb vergleichen
#		 if ($t[1] != $FORM{'_timekey_'}) {
#			message($RES{"$lng-TEXT150"},$RES{"$lng-TEXT151"},0,1);
#			exit;
#		 }
		 ## ok Bestellung abschicken
	  }
	  elsif  ($pgid eq 'ok9228') { ## saferpay
		 my $key = int($rawkey); ## Falls neuer Key erzeugt wurde, alten wieder herstellen
	     my $cart=$temp_cart_dir . "/" . $key;
		 plog "D, saferpay: $cart $prod\n";
 	     refresh_form($cart); ## zusätzliche Daten holen
		 $FORM{$pf_zahlung} = "KKarte-saferpay";
	  }
	  else { ## GET paysafe
		    my $key = int($rawkey); ## Falls neuer Key erzeugt wurde, alten wieder herstellen
	        my $cart=$temp_cart_dir . "/" . $key;
			plog "D,33 refresh_form: $QUERY\n"; 
			refresh_form($cart);
	  }	
	}	
    # POST 
    # worldpay ok2202=
    # paypal ok3791
 	else {
		if ($ENV{'REQUEST_METHOD'} eq 'POST')  {
			if ($pgid =~/^ok2202=/) { ## worldpay Antwortet auch mit POST
				plog "D, worldpay: $FORM{'cartId'}, $FORM{'transStatus'}, $FORM{'_timekey_'}, $FORM{'MC_timekey'}\n";
				if ($FORM{'transStatus'} eq 'Y') { ## SECURITY Risk $FORM{'cartId'}
	  				my $cart = $temp_cart_dir . "/" . int($FORM{'cartId'});
					$key = int($FORM{'cartId'}); ## Globale Variable für WK-Id
					$rawkey = $FORM{'cartId'}; ## für Transactionid
					
	 				refresh_form($cart); ## zusätzliche Daten holen
					undef $cart_prod_count; ## damit WK in jedem Fall  neu gelesen wird
					undef $gsubcat_selected; ## Falls nicht Standard Subcat, muss dieser neu ermittelte werden
					plog "D, worldpay2: $FORM{'cartId'}, $FORM{'transStatus'}, $FORM{'_timekey_'}, $FORM{'MC_timekey'}\n";
					if ($FORM{'_timekey_'} != $FORM{'MC_timekey'}) {
						message($RES{"$lng-TEXT150"},$RES{"$lng-TEXT151"},0,1);
						exit;
					}	
					$FORM{$pf_zahlung} = "KKarte-worldpay";
				} else {
					message($RES{"$lng-TEXT150"},$RES{"$lng-TEXT151"},0,1);
					exit;
				}
			} 
			elsif ($pgid =~/^ok3791/) { ## paypal antwortet mit POST
				my $key = int($rawkey); ## Falls neuer Key erzeugt wurde, alten wieder herstellen
				my $cart=$temp_cart_dir . "/" . $key;
				plog "D, paypal: $FORM{'payment_status'}, $FORM{'payer_email'}, $FORM{'payer_id'}, $FORM{'payment_date'}\n";
				$input .= '&cmd=_notify-validate';

				# post back to PayPal system to validate
				require LWP::UserAgent;
				my $ua = new LWP::UserAgent;
				my $req = new HTTP::Request 'POST',"http://www.$sandbox\paypal.com/cgi-bin/webscr";
				$req->content_type('application/x-www-form-urlencoded');
				$req->content($input);
				my $res = $ua->request($req);

				if ($res->is_error) {
					# HTTP error
					message("PayPal Message", "HTTP-Error",0,1);
					exit;
				}
				elsif ($res->content eq 'VERIFIED') {
					if ($FORM{'payment_status'} ne 'Completed') {
						message("PayPal Message","Payment not completed: " . $FORM{'payment_status'} ,0,1);
						exit;
					}			
	 				refresh_form($cart); ## zusätzliche Daten holen
					undef $cart_prod_count; ## damit WK in jedem Fall  neu gelesen wird
					$FORM{$pf_zahlung} = "PayPal";
				}
				else {
				# error
					message("PayPal Message", "Transaction not verified",0,1);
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
	my $mid		 = '!PSCMERCHID!';
	my $config	 = '!PSCCONFDIR!';
	my $currency = '!PSCCURENCY!';

	# Überprüfen ob eine Zahlungsart eingestellt ist
	if (($pgid ne "ok7845") && (($zahlungssystem[$gzahlungsart_index] == 7845)
	                            || ($zahlungssystem[$gzahlungsart_index] == 7844))) {
		#--paysafercard : create_disposition -------------------------------------------------------------------
		#  Übermittelung der Daten an Paysafe
		require Paysafe;
		
		# Zeit anhängen
		my $psckey = $key ."p" . $timekey;
		my $okurl  = "$script_home/!IBOSHOP!?orderok7845,$psckey";
		my $nokurl = "$script_home/!IBOSHOP!?ordernok7845,$psckey";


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
		system("!PERL! paycheck.pl $psckey > /dev/null 2>&1 &");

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
		my $parameter = "OPERATION=SELECTPAYMENT&SPID=!ICSHOPID!&TID=$mpaykey";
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

		my $net = $h_ust_netto_preise;

		my $cp;
		my $artikel;
		for ($i=0; $i <= $#product_id;++$i) {
			## falls Preise über SSP verändert werden 
			if (defined &Callback::modify_iclear_price) {
				$cp = &Callback::modify_iclear_price($i,$#product_cnt);
			} else {
				$cp = $compute_price[$i];
			}
			if ($net)  {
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
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",$RES{"$lng-TEXT012"},"_r1",1,$rnetto,$rbrutto,!UST!);
		}
		if (($minderbetrag > 0.001) || ($h_minderk_immer_anz > 0)) { ++$i;
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",$RES{"$lng-TEXT216"},"_m1",1,$mnetto,$mbrutto,!UST!);
		}
		if (($versandbetrag > 0.001) || ($h_versandk_immer_anz > 0)) { ++$i;
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",$RES{"$lng-TEXT011"},"_v1",1,$vnetto,$vbrutto,!UST!);
		}
		if (($zahlkosten != 0) || ($h_zahlungsk_immer_anz > 0)) { ++$i;
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",$RES{"$lng-TEXT217"},"_z1",1,$znetto,$zbrutto,!UST!);
		}

		$artikel = urlencode($artikel);
		my $parameter = "ShopID=!ICSHOPID!&BasketID=$iclearkey&Currency=$currency&ProductIndex=$i&Products=$artikel";
		my $pstr ="https://www.iclear.de/servlets/BuyToolUniversal2e?$parameter";

		plog "D, iclear: $pstr\n";
		# Iclear Seite aufrufen
		print "Content-type: text/html\n";
		print "Location:  $pstr\n\n";

		return 0;
	}
	########## Saferpay  ############################################
    my $zsid = $zahlungssystem[$gzahlungsart_index];
	if ( ($pgid ne "ok9228")&& (($zsid == 9228) || ($zsid == 9229)) ) {

		my ($spacountid,$saferpayPath) = split(":",'!SPACCOUNTID!');
		if (!length($saferpayPath)) {
			$saferpayPath = "/usr/local/saferpay/";
		}
		my ($scriptlink,$backlink,$successlink);
		if (!$secure) {
			$scriptlink =  "$script_home/!IBOSHOP!";
			$backlink = "$scriptlink?showidfr,$key,";
			$successlink = "$scriptlink?orderok9228,$key,";
		}		
		else {
		    $scriptlink =  "$sec_script_home/!IBOSHOP!";
			$backlink = "$scriptlink?sshowidfr,$key,";
			$successlink = "$scriptlink?orderok9228,$key,$secflag,";
		}
		my $pstr;

 	    if ($zsid == 9228) {
			#-- SAFERPAY -----------------------------------------------------------------------
			#   Übermittelung der Daten an Saverpay
			require soplex::saferpay::MessageFactory;

			my $MF = soplex::saferpay::MessageFactory->new();

			$MF->Open($saferpayPath);
			
			my %sphash = (DELIVERY => "no",
					AMOUNT => $sumto2dec*100,
					CURRENCY => '!PSCCURENCY!',
					DESCRIPTION => '!SPDESCRIPTION!',
					SUCCESSLINK => $successlink,
					BACKLINK => $backlink,
					FAILLINK => $backlink,
					ACCOUNTID => $spacountid,
					ALLOWCOLLECT => "no",
					CCCVC => "yes",
					ORDERID => $key);
					

			if (length("!SPAUTOCLOSE!") > 0) {		
					$sphash{'AUTOCLOSE'} = '!SPAUTOCLOSE!';
			}
			
			if (length("!SPSTYLING!") > 0) {
					my @pairs = split('&',"!SPSTYLING!");
					foreach my $p (@pairs){
						my ($name,$value) = split('=',$p);
						$sphash{$name} = $value;						
					}
			}
			
			
 			my $MO = $MF->CreatePayInit(%sphash);

	 		$pstr = $MO->GetURL();
		}
		# Saferpay Windows
 	    if ($zsid == 9229) {
			require Win32::OLE;
			my $MF = Win32::OLE->new("Saferpay.MessageFactory");			
			$MF->Open($saferpayPath);
			$PayInit = $MF->CreatePayInit();
			$PayInit->SetAttribute("DELIVERY", "no");
			$PayInit->SetAttribute("AMOUNT", $sumto2dec*100);
			$PayInit->SetAttribute("CURRENCY", '!PSCCURENCY!');
			$PayInit->SetAttribute("ACCOUNTID", $spacountid);
			$PayInit->SetAttribute("DESCRIPTION",'!SPDESCRIPTION!');
			$PayInit->SetAttribute("SUCCESSLINK", $successlink);
			$PayInit->SetAttribute("BACKLINK", $backlink);
			$PayInit->SetAttribute("FAILLINK", $backlink);
			$PayInit->SetAttribute("ALLOWCOLLECT", "no");
			$PayInit->SetAttribute("CCCVC","yes");
			$PayInit->SetAttribute("ORDERID", $key);

			if (length("!SPAUTOCLOSE!") > 0) {		
				$PayInit->SetAttribute("AUTOCLOSE",'!SPAUTOCLOSE!');
			}
			$pstr = $PayInit->GetURL(); 			
		}		
		print "Content-type: text/html\n";
		print "Location:  $pstr\n\n";

		return 0;

	}
	# paysafecart Fehler
	if (($pgid eq "nok7845") && (($zahlungssystem[$gzahlungsart_index] == 7845)
								|| ($zahlungssystem[$gzahlungsart_index] == 7844))) {
			message($RES{"$lng-TEXT150"},$RES{"$lng-TEXT151"},0,1);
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
		my $wpdesc = $FORM{'worldpaydesc'} || "!WPDESC!";
		my $wpcurrency = $FORM{'worldpaycurrency'} || "EUR"; 
		my $pt = qq|
<html>
<head>
<meta HTTP-EQUIV="Content-Type" CONTENT="text/html; charset=iso-8859-1">
<title>Transfer to WorldPay</title>
<script type="text/javascript" language="JavaScript">
function DoSubmit() {
  document.formwp.submit();
}
</script>
</head>
<body OnLoad=DoSubmit()>
<p>Sie werden bald weitergeleitet ... nach WorldPay<p>
<p>You are forwarded soon ... to WorldPay</p>
<form Name="formwp" action="https://select.worldpay.com/wcc/purchase" method=post>
<input type=hidden name="instId" value="!WPINSTID!">
<input type=hidden name="cartId" value="$key">
<input type=hidden name="MC_timekey" value="$timekey">
<input type=hidden name="amount" value="$sumto2dec">
<input type=hidden name="currency" value="$wpcurrency">
<input type=hidden name="desc" value="$wpdesc">
<input type=hidden name="testMode" value="!WPMODE!">
<input type=hidden name="email" value="$FORM{$pf_eMail}">
<input type=hidden name="name" value="$FORM{$pf_Vorname} $FORM{$pf_Name}">
<input type=hidden name="address" value="$FORM{$pf_Strasse}\n$FORM{$pf_PLZ} $FORM{$pf_Ort}">
<input type=hidden name="country" value="$FORM{$pf_LKZ}">
<input type=hidden name="lang" value="$FORM{'worldpaylang'}">
<noscript><input type=submit value="Go"></noscript> 
</form></p>
</body>
</html>|;

		print $pt;
		return 0;
	}

	if (($pgid ne "ok3791") && (($zahlungssystem[$gzahlungsart_index] == 3791) ||
	  ($zahlungssystem[$gzahlungsart_index] == 233791)) ) {
	#-- PayPal -----------------------------------------------------------------------
		#   Schritt 1 Übermittelung der Daten per AutoPost an PayPal
		plog "D, paypal\n";
		my $ppbusiness = "!PPBUSINESS!";
		my $ppdescr = "!PPDESCR!";
		my $ppreturn = "!PPRETURN!";
		my $ppcancel_return = "!PPCANCEL_RETURN!";
		my $ppcurrency = "!PPCURRENCY!";
		
		if ($zahlungssystem[$gzahlungsart_index] == 233791) { ## Multi Account ?
			# Dann Daten überschreiben
			my $id = $zahlungssystemid[$gzahlungsart_index];
			$ppbusiness = $ZS{$id}[0];		
			$ppdescr = $ZS{$id}[1];
			$ppreturn = $ZS{$id}[2];
			$ppcancel_return = $ZS{$id}[3];
			$ppcurrency = $ZS{$id}[4];
		}
		if ($ppreturn =~ /^\d+$/ ) { ## eine Zahl  
			$ppreturn = "$xxpath?show$ppreturn";
        } else { ## eine html-Datei im Catalogverzeichnis
			$ppreturn = "$catalog_abs/$ppreturn";
        }
		if ($ppcancel_return =~ /^\d+$/ ) { ## eine Zahl  
			$ppcancel_return = "$xxpath?show$ppcancel_return";
        } else { ## eine html-Datei im Catalogverzeichnis
			$ppcancel_return = "$catalog_abs/$ppcancel_return";
        }
		print "Content-type: text/html\n\n";
		my ($testmode,$body,$button);
		if (length($sandbox)) {
		   $body = "<body>";
		   $button = "<input type=submit value=Go>";
		   $testmode = "<input type=hidden name=ipn_test value=1>";
		} else {
		   $body = "<body OnLoad=DoSubmit()>";
		   $button = "<noscript><input type=submit value=Go></noscript>";
		   $testmode = "";
		}		
		my $pt = qq|
<html>
<head>
<meta HTTP-EQUIV="Content-Type" CONTENT="text/html; charset=iso-8859-1">
<title>Transfer to PayPal</title>
<script type="text/javascript" language="JavaScript">
function DoSubmit() {
  document.formpp.submit();
}
</script>
</head>
$body
<p>Sie werden bald weitergeleitet ... nach PayPal<p>
<p>You are forwarded soon ... to PayPal</p>
<form name="formpp" action="https://www.$sandbox\paypal.com/cgi-bin/webscr" method=post>
<input type=hidden name="cmd" value="_xclick">
$testmode
<input type=hidden name="business" value="$ppbusiness">
<input type=hidden name="payer_email" value="$FORM{$pf_eMail}">
<input type=hidden name="item_name" value="$ppdescr">
<input type=hidden name="item_number" value="$key">
<input type=hidden name="amount" value="$sumto2dec">
<input type=hidden name="no_shipping" value="1">
<input type=hidden name="rm" value="2">
<input type="hidden" name="return" value="$ppreturn">
<input type="hidden" name="cancel_return" value="$ppcancel_return">

<input type=hidden name="notify_url" value="!XXPATH!?orderok3791,$key">
<input type=hidden name="currency_code" value="$ppcurrency">
$button
</form></p>
</body>
</html>|;

		print $pt;
		return 0;
	
	}
	return 1;
}

sub urlencode {
   my $url = $_[0];
   my $metachars = quotemeta( ';,/?\|=+)(*&^%$#@!~`:');
   $url =~ s/([$metachars\"\'\x80-\xFF])/"%" . uc(sprintf("%2.2x",ord($1)))/eg;
   $url =~ s/ /\+/g;
   return $url;
}

return 1;

