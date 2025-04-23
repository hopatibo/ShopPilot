#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
# 
#! 
#! Copyright (c)  2000-2020 by IBO. All rights reserved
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
	my $order = sprintf("%-12.12s %-30.30s %4.4s %12.12s %12.12s\n",lang::get("TEXT006"),lang::get("TEXT007"),lang::get("TEXT008"),lang::get("TEXT009"),lang::get("TEXT010"));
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
		$order .= sprintf("%61.61s %-12.12s\n",lang::get("TEXT218"),$rb[0]);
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
		$order .= sprintf("%61.61s %-12.12s\n",lang::get("TEXT012"),$rb[0]);
		if ($rb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$rb[1]);}
	}
	if (($myrabattbetrag < -0.001) || ($h_rabatt_immer_anz > 0)) { 
		my @rb = &numbercolumns(&fpm($myrabattbetrag),12);
		$order .= sprintf("%61.61s %-12.12s\n",lang::get("TEXT220"),$rb[0]);
		if ($rb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$rb[1]);}
	}
	if (($minderbetrag > 0.001) || ($h_minderk_immer_anz > 0)) {
		my @vb = &numbercolumns(&fpm($minderbetrag),12);
		$order .= sprintf("%61.61s %-12.12s\n",lang::get("TEXT216"),$vb[0]);
		if ($vb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$vb[1]);}
	}
	if (($versandbetrag > 0.001) || ($h_versandk_immer_anz > 0)) {
		my @vb = &numbercolumns(&fpm($versandbetrag),12);
		$order .= sprintf("%61.61s %-12.12s\n",lang::get("TEXT011"),$vb[0]);
		if ($vb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$vb[1]);}
	}
	if (($zahlkosten != 0) || ($h_zahlungsk_immer_anz > 0)) { 
		my @zk = &numbercolumns(&fpm($zahlkosten),12);
		$order .= sprintf("%61.61s %-12.12s\n",lang::get("TEXT217"),$zk[0]);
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
	$order .= sprintf("%61.61s %-12.12s\n",lang::get("TEXT219"),$rb[0]);
	if ($rb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$rb[1]);}

    # Umsatzsteuerbetraege ausgeben
	if (($cp_taxtotals[0] > 0.001) || ($h_ust_immer_anz > 0)) { 
		my @ub = &numbercolumns(&fpm($cp_taxtotals[0]),12);
		if ($g_val_add_tax[0]) {
			$order .= sprintf("%53.53s (%4.1f%%) %-12.12s\n",lang::get("TEXT013"),$g_val_add_tax[0],$ub[0]);
		}
		if ($ub[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$ub[1]);}
	}
	if (($cp_taxtotals[1] > 0.001) || ($h_ust_immer_anz > 0)) { 
		my @ub = &numbercolumns(&fpm($cp_taxtotals[1]),12);
		if (!UST2!) {
			$order .= sprintf("%53.53s (%4.1f%%) %-12.12s\n",lang::get("TEXT013"),$g_val_add_tax[1],$ub[0]);
		}
		if ($ub[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$ub[1]);}
	}
	if (($cp_taxtotals[2] > 0.001) || ($h_ust_immer_anz > 0)) { 
		my @ub = &numbercolumns(&fpm($cp_taxtotals[2]),12);
		if (!UST3!) {
			$order .= sprintf("%53.53s (%4.1f%%) %-12.12s\n",lang::get("TEXT013"),$g_val_add_tax[2],$ub[0]);
		}
		if ($ub[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$ub[1]);}
	}

	$order .= sprintf("%50s------------------------\n","");
	my @su = &numbercolumns(&fpm($cp_sumto),12);
	$order .= sprintf("%12.12s %-32.32s %3d %11s %-12.12s\n","",lang::get("TEXT214"),$count,lang::get("TEXT215"),$su[0]);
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
	
    my $xmltemplate;
    plog "D,do_order: $do_order_silent $actiontemplate\n";

	if ($do_order_silent && length($actiontemplate)) {
		$xmltemplate = "$catalog_home/$actiontemplate";
	} elsif (length($h_bestelldaten_vorl)) {
			$xmltemplate = "$catalog_home/$h_bestelldaten_vorl";
	}

	
	#Warenkorbdaten auslesen. bei SilentCommerce auch Notify ohne Artikel
	if (!get_cart() && !$do_order_silent) { ## keine Artikel, gleiche Fehlermeldung wie falsche Mail
		plog "E,",$log1,$log2,"\n";
		message(lang::get("TEXT001"). " (727)",lang::get("TEXT002"),0);
	}
	
	#Bestelldaten
	readCatalog("",$prodlist_sql,2);

	my $file = "$catalog_home/$h_cust_ack";
	my $zahlart;

	# Falls nur eine Zahlungsart vorhanden ist
	if ($gzahlungsart_selected == $unknown) {$zahlart = 1;}
	else {$zahlart = $gzahlungsart_index;}

	plog "D,$pgid,do_order $zahlungssystem[$zahlart] $mailtemplates[$zahlart]\n";
	
	read_sspfile("stdcart.ipl");
	calculateInvoice(); ## falls bisher noch nicht berechnet
	my $order = format_textmail($atype); # Textmail und Identifier für Textmail u.a. wg. $log2 immer erzeugen
	$sumto2dec = sprintf("%.2f",$cp_sumto); ## 2 Dezimalstellen

    # Bei silent order Zahlungssyteme nicht verwenden.
    # Hintergrund: Aktionsvorlagen. Hier würde sonst möglicherweise nach zb SaferPay weitergeleitet. 
    if (!$do_order_silent) { 
        if (!initpayment()) {return;}
    }

	plog "D, Order-Zahlungsart: pgid:$pgid index:$gzahlungsart_index system:$zahlungssystem[$gzahlungsart_index]\n";

	## Kunde eintragen, wenn nicht angemeldet und Flags entsprechend
	if (!length($my_kundennr) && ("!KUNDEAUTO!") && !$create_no_user) {
		require "Ibouser.pm";
		$my_kundennr = writeUser(); # Werte aus Formular eintragen
	}

    #Callback::before_process_order_template()
    if(defined(&Callback::before_process_order_template)) {
		## Kann FORM-Variablen für zusätzliche Ausgaben (z.B. Bonitätscheck definieren)
		&Callback::before_process_order_template();
    }

	## Warenkorbdatei lesen
	my $cart="$temp_cart_dir/$key";
	openCart("<", $cart); 
	my @clines = <CART>; closeCart();
    
    ## Diese Callback ermöglicht die Anpassung des Warenkorbes direkt vor einer Bestellung.
    ## Es wird eine Referenz auf die Zeilen aus der WK-Datei übergeben, sodass diese direkt bearbeitet werden könne.
    ## Bei Änderungen muss das Callback 1 zurückgeben damit die geänderten Zeilen auch wieder im gespeichert werden.
    ## Dass hier mit den WK Zeilen direkt gearbeitet wird ist absichtlich so realisiert.
    ## Würde man zb per ssp::set_var_cart arbeiten würde zig mal der WK geöffnet und geschlossen.
    ## Das bereitet zumindest unter Windows Probleme die oft dazu führen, dass der WK inkonsistent wird.
    if(defined(&Callback::modify_order_cart)) {
        if (&Callback::modify_order_cart(\@clines)) {
            ## update cart
            openCart(">", $cart) 
                ||  main::syserr("1168 $cart doesn't exist and I can`t create it $!\n"); 
            foreach my $line (@clines) {
                   print CART "$line";
            }
            closeCart();
            sleep(3);
        }
    }
    
	my $temp_atype = cart_read_var('atype');
	if (($atype==0) && ($temp_atype==100)) {
		$atype = 100; #AT_OFFER Angebot
		$no_mails = 1; # Keine Mails senden
	}
	
	my $carttext = join("\n",@clines);
	# Adsource auch in die DB
	$FORM{$pf_adsource} = $g_adsource;


	## Bestellung in DB eintragen
	if ($atype != 3) { # AT_MODIFY_CUSTOMER
		$gOrderId = logOrder($my_kundennr,$h_id,get_subcat(),$key,"FORM",$atype,$carttext);
	}
	if (length($mailtemplates[$zahlart]) > 3) {
		$file = $catalog_home .  "/" . $mailtemplates[$zahlart];
	}

	@c_alines =();
	if ($file =~ /\.htm?/i)  { ##html-mail
		$gm_clines_html = 1;
	    push(@c_alines,"MIME-Version: 1.0\nContent-Type: text/html;\n\n");
	} else {
		$gm_clines_html = 0;
		push(@c_alines,"\n"); ## Nach Subject eine Leerzeile
	}
	myshowcart($file,'','',"c_alines",'','',!$gm_clines_html);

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

	# optinale 2. Bestellmail für Händler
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

	# Felder wie XTOTALSUM sind erst nach showcart gefüllt
	foreach $i (@extordername) { ## benutzerdefinierte Felder Auftrag
		$log1 .= "," . quotl($FORM{$i});
	}


#------------------------------------------------------------------------------------------------
	## Bestätigungsfenster
	if ($do_order_silent != 1) {
		message(lang::get("TEXT004"),lang::get("TEXT003"),1,1);
	}


	## Bestellung in der DB ergänzen
	if ($atype != 3) { # AT_MODIFY_CUSTOMER
	     updateOrder($gOrderId,$my_kundennr,$h_id,get_subcat(),$key,"FORM",$atype);
	}

	## füer Benutzer ohne Anmeldung
	$my_subcatid  = $my_subcatid || "-1";
	$log1 .= ",$h_id,$my_kundennr,$my_subcatid"; ## Ergänzungsfelder

	# für Identifier __transactionid__
	$FORM{'transactionid'} = $rawkey;
	$FORM{$pf_OrderId} = $gOrderId;

	if (!$no_mails) {
		my $c_mailtext;
		foreach $ln (@c_alines) {
			$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,$gm_clines_html,$h_url,$h_impressum);
			$c_mailtext .= $ln;
		}
		$_ = $h_csubj;	domacro(0,-1);	$h_csubj = $_; # macros durchführen wg. Sprachabhängigkeit  

		mailto($FORM{$pf_eMail},$h_emailreply,$c_mailtext,$h_csubj,$h_emailreply);

		my $m_mailtext;	
		foreach $ln (@m_alines) {
			$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,$gm_alines_html,$h_url,$h_impressum);
			$m_mailtext .= $ln;
		}
		$_ = $h_msubj;	domacro(0,-1);	$h_msubj = $_; # macros durchführen wg. Sprachabhängigkeit  
		
		mailto($h_email,$FORM{$pf_eMail},$m_mailtext,$h_msubj,$FORM{$pf_eMail});
	#	mailto($h_email,$FORM{$pf_eMail},$m_mailtext,$h_msubj,$h_emailreply);
		
		$m_mailtext = "";
		# optinale 2. Bestellmail für Händler
		if (length($h_merch_ack2) > 1) {
			foreach $ln (@m_a2lines) {
				$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,$gm_a2lines_html,$h_url,$h_impressum);
				$m_mailtext .= $ln;
			}
#			mailto($h_email2,$FORM{$pf_eMail},$m_mailtext,$h_msubj,$FORM{$pf_eMail});
			mailto($h_email2,$FORM{$pf_eMail},$m_mailtext,$h_msubj,$h_emailreply);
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
	my %KNOWNFIELDS = {}; 	## um weitere Felder für logdatei zu finden 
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
	if ($atype == 3) { # AT_MODIFY_CUSTOMER
		$favorder = 0;
	}
	#vollständigen LOG ausgeben, $log1 ist global
	#flock(LOG,2);  my $t = time(); $text =~s/xxx21TiMe34xxx/$t/;  print LOG $text;  flock(LOG,8);
	if ("!LICENSEKEY!" != 0) {plog "X,",$log1 . "," . $gOrderId . $xmlstring . $log2,"\n";}
	else {plog "I,",$log1 . "," . $gOrderId . $xmlstring . $log2,"\n";}

	if (1) { # war früher !$no_mails, aber mit Mails hat das ja hier nichts zu tun

		if ($atype != 100) { # kein Angebot AT_OFFER
			#budget verwalten
			#Wenn Var. definiert und nicht leer
			if ((defined $my_ivalue{'XCBUDGET'}) && length($my_ivalue{'XCBUDGET'}) ) {
				$my_ivalue{'XCBUDGET'} = get_db_user_value('XCBUDGET',$my_kundennr);
				my $new = $my_ivalue{'XCBUDGET'} - $cp_sumto_netto; ## Nettoendsumme 
				exec_sql_log("UPDATE $t_usr SET XCBUDGET = '$new' WHERE KUNDENNR  = '$my_kundennr'");  	
				readUser("","",$my_kundennr);
				cart_user(0);
			}
		}
		$input =""; ## Globale Variable
		
		for ($i=0; $i <= $#product_id;++$i) {
			$input .= "$raw_product_id[$i]=1&"; ## für ESD merken    
			if ($atype != 100) { # kein Angebot AT_OFFER
				if ($favorder) {
					my $storeitemid = $product_id[$i];
					if ($storeitemid ne $chitid[$i]) {
						# Dies ist eine Variante!
						# Hauptartikel in Fav-Liste eintragen.
						$storeitemid = $chitid[$i];
					} 
					writeFavorite($my_kundennr,$storeitemid,$h_id,get_subcat());
				}
			}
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
			if ($atype != 3) { # AT_MODIFY_CUSTOMER
				logOrderItem($raw_product_id[$i],$key,$product_cnt[$i],$cp,$gOrderId, $i, $descr, $vdescr,$custsatz[$i]);
			}
			if ($atype != 100) { # kein Angebot AT_OFFER
				my $lbsauto = "cexLBSAUTO";
				if ((!$testmode) && (@$lbsauto[$i]=~ /[-|\d]+/)) { ## Vorname enthält nicht test
					## und Lagerbestand muss Zahl sein
					foreach my $ex (@extitemname) {
						if ($ex eq "LBSAUTO") { ## Lagerstand updaten
							update_item($ex,-$product_cnt[$i],$raw_product_id[$i],$t_item,1); 
							if (defined &Callback::short_stock_warning) {
									&Callback::short_stock_warning($raw_product_id[$i],$product_cnt[$i],$i);
							}
						}
					}
					foreach my $ex (@extsitemname) { ## Varianten
						if ($ex eq "LBSAUTO") { ## Lagerstand updaten
							update_item($ex,-$product_cnt[$i],$raw_product_id[$i],$t_sitm,1); 
							if (defined &Callback::short_stock_warning) {
									&Callback::short_stock_warning($raw_product_id[$i],$product_cnt[$i],$i);
							}
						}
					}
				}
				# Anzahl verfügbarer Gutscheine updaten
				if ($product_id[$i] =~ /^$KZGS/) {
						my ($islimited) = split(":",$PIDS_STAFM2{$product_id[$i]});
						if ($islimited > 0) {
							update_item("STAFP2",-1,$raw_product_id[$i],$t_item,1); 
						}			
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
			if ($atype != 3) { # AT_MODIFY_CUSTOMER
				mydelwk(1);  ## Warenkorb löschen ohne Anzeige
			}
		}
	} ## ende !$no_mail


#	require Ibolib;
#	my $name ="ibodaemon";

#	my $diff = substr(Ibolib::make_md5("!ABSSCRIPT_HOME!!LICENSEKEY2!"),4,8);
#	my $processname = "$name$diff.pl";

#	my $res = qx|cp ./$name.pl ./$processname|;

#	my $res = qx~ps ax | grep $name~;
#	foreach my $line (split(/\r?\n/, $res)) {
#		if ($line =~ /$processname/) {
#		  $line =~ s/^\s+//;
#		  my ($id, @dummy) = split(/\s+/, $line);
#		  $res = qx~kill $id~;
#		}
#	}
#	$res = qx|./$processname >ibo_daemon_log.txt 2>&1  &|; 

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
#    ICLEAR:      $pgid=ok4389   
#	 MAPY24:      $pgid=ok5382
#	 SAFERPAY:	  $pgid=ok9228
#	 SAFERPAY-win $pgid=ok9228
#	 SAFERPAY-hi  $pgid=ok943462
#    worldpay:    $pgid=ok2202
#    aposto:      $pgid=ok421355
#    PAYSAFE:     $pgid=sonstiges

# Return: Silent Order  = 1


# 
# Callback::external_payment_response
#     Funktion für alle Zahlungssysteme, deren Rückgaben hier verarbeitet werden.
#     Kann zb zum Testen oder zur externen Verarbeitung von Transaktionsdaten verwendet werden.
# 
# Definition:
# Callback::external_payment_response (
#   $strZahlungssystem,                         # Konstanter Name des Zahlungssystems
# 	{                                           # Kann beliebige Objekte enthalten
#       'ersterParameter'   => $pObj1,
#       'zweiterParameter'  => $strTest1,
#       ...
#   }
# )
#



	$timekey = (time()%9000) + 1000; ## 4 Stellen
	plog "D, checkcallback:|$pgid|$ENV{'REQUEST_METHOD'}\n";
	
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
			message(lang::get("TEXT150"),lang::get("TEXT151"),0,1);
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
			message(lang::get("TEXT150"),lang::get("TEXT151"),0,1);
			exit;
		 }
		($FORM{$pf_Name},$FORM{$pf_Vorname},$FORM{$pf_Firma},$lfirma2,$FORM{$pf_Strasse},$FORM{$pf_PLZ},$FORM{$pf_Ort},
			$FORM{$pf_LKZ},$FORM{$pf_Telefon},$FORM{$pf_eMail})=split(/::/,$ICFORM{'Lieferadresse'});
		($FORM{'icName'},$FORM{'icVorname'},$FORM{'icFirma'},
		 $kfirma2,$FORM{'icStrasse'},$FORM{'icPLZ'},
		 $FORM{'icOrt'},$FORM{'icLKZ'},$FORM{'icTelefon'})=split(/::/,$ICFORM{'Kundenadresse'});
	  }

      # externe Zahlungsmodule mit GET Aufruf
         !EXTERNALS_GET_CALLBACK! 
	  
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
#			message(lang::get("TEXT150"),lang::get("TEXT151"),0,1);
#			exit;
#		 }
		 ## ok Bestellung abschicken
	  }
	  elsif  ($pgid eq 'ok9228') {
		 my $key = int($rawkey); ## Falls neuer Key erzeugt wurde, alten wieder herstellen
	     my $cart=$temp_cart_dir . "/" . $key;
		 plog "D, saferpay: $cart $prod\n";
 	     refresh_form($cart); ## zusätzliche Daten holen
		 $FORM{$pf_zahlung} = "KKarte-saferpay";
	  }
	  !SAFERPAYHI1!
#  	  elsif ($pgid eq 'ok943462') { ## saferpay hi
#		require LWP::UserAgent;
#		my $ua = new LWP::UserAgent;
#		my $url;
#		$url="https://www.saferpay.com/hosting/VerifyPayConfirm.asp?";
#		$url .= "DATA=" . deqrawf($RAWF{'DATA'}) . "&SIGNATURE=" . deqrawf($RAWF{'SIGNATURE'});
#		my $req = new HTTP::Request 'GET',$url;
#		my $res = $ua->request($req);
#		my $txt = $res->content;
#		if ($txt =~ /^ERROR/) {
#			message("SaferPay hi Message","$txt",0,1);
#			exit;
#		}
#	    my $key = int($rawkey); ## Falls neuer Key erzeugt wurde, alten wieder herstellen
#	    my $cart=$temp_cart_dir . "/" . $key;
#		plog "D, saferpay-hi: $cart $prod\n";
#	    refresh_form($cart); ## zusätzliche Daten holen
#	    $FORM{$pf_zahlung} = "KKarte-saferpay hi";
#	  }
	  else { ## GET paysafe
      
            if (defined &Callback::epms_checkcallback) {
                &Callback::epms_checkcallback($pgid, 'get');
            }
      
		    my $key = int($rawkey); ## Falls neuer Key erzeugt wurde, alten wieder herstellen
	        my $cart=$temp_cart_dir . "/" . $key;
			plog "D,33 refresh_form: $QUERY\n"; 
			refresh_form($cart);
	  }	
	}	
    # POST 
    # worldpay     $pgid=ok2202=
    # paypal	   $pgid=ok3791
    # aposto	   $pgid=ok421355
	# Telecash     $pgid=tcGetOrderInfo 
	# Telecash     $pgid=tcNotifyShop
    # Telecash2 1  $pgid=ok792355 # CC
    # Telecash2 2  $pgid=ok792356 # Lastschrift
    # Telecash2 3  $pgid=ok792357 # Giropay
    # Sofortuberw  $pgid=ok279128
    # Paymorrow    $pgid=ok3229129
	 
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
						message(lang::get("TEXT150"),lang::get("TEXT151"),0,1);
						exit;
					}	
					$FORM{$pf_zahlung} = "KKarte-worldpay";
				} else {
					message(lang::get("TEXT150"),lang::get("TEXT151"),0,1);
					exit;
				}
			} 
			elsif ($pgid =~/^ok3791/) { ## paypal antwortet mit POST
				my $key = int($rawkey); ## Falls neuer Key erzeugt wurde, alten wieder herstellen
				my $cart=$temp_cart_dir . "/" . $key;
				plog "D, paypal: $key, $FORM{'item_number'}, $FORM{'payment_status'}, $FORM{'payer_email'}, $FORM{'payer_id'}, $FORM{'payment_date'}\n";
           
				# POST immer beantworten
                print "content-type: text/plain\n\n";

                $input .= '&cmd=_notify-validate';

				# post back to PayPal system to validate
				require LWP::UserAgent;
				my $ua = LWP::UserAgent->new(
                        ssl_opts => {
                                SSL_version => 'SSLv23:!SSLv3:!SSLv2',
                                #SSL_version => 'TLSv12:!SSLv2:!SSLv3:!TLSv1:!TLSv11',#only 1 protocol without !
                                #verify_hostname => 0,#$ENV{'PERL_LWP_SSL_VERIFY_HOSTNAME'} = 0; (CURLOPT_SSL_VERIFYHOST)
                                #SSL_verify_mode => SSL_VERIFY_NONE #(CURLOPT_SSL_VERIFYPEER )
                        }
                );
                my $url = "https://ipnpb.paypal.com/cgi-bin/webscr";
                if (length($sandbox)) {
                    $url = "https://ipnpb.sandbox.paypal.com/cgi-bin/webscr";
                }
				my $req = new HTTP::Request 'POST',$url;
				$req->content_type('application/x-www-form-urlencoded');
				$req->content($input);
				my $res = $ua->request($req);
                
                # Callback kann zur Fehlersuche oder zum Mitloggen verwendet werden.
                if (defined &Callback::external_payment_response) {
                    &Callback::external_payment_response(
                        'paypal',
                        { 
                            notification        => $input,
                            validation_response => $res
                        }
                    );
                } 

				if ($res->is_error) {
					# HTTP error
					message("PayPal Message", "HTTP-Error " . $res->status_line,0,1);
					exit;
				}
				elsif ($res->content eq 'VERIFIED') {
					if ($FORM{'payment_status'} ne 'Completed') {
						message("PayPal Message","Payment not completed: " . $FORM{'payment_status'} ,0,1);
						exit;
					}
					if (scalar(stat($cart))) { ## ist Datei vorhanden ?
	 					refresh_form($cart); ## zusätzliche Daten holen
						undef $cart_prod_count; ## damit WK in jedem Fall  neu gelesen wird
						$FORM{$pf_zahlung} = "PayPal";
						$FORM{'PayPalItemNumber'} = $FORM{'item_number'};
                        $FORM{'PayPalInfos'} = join ("\n", map {"$_=$FORM{$_}"} sort keys %FORM);
					}
                    
                    {
                        my $paypalsum = sprintf("%.02f", $FORM{mc_gross});
                        # Zwischengespeicherten Preis auslesen und gegenchecken
                        my $sum = cart_read_var('PayPalSum'); 
                        $sum = sprintf("%.02f",$sum);
                     
                    
                       if (cart_read_var('PayPalTransactionStatus') eq $FORM{'txn_id'}) {
							exit; ##Bestellung ist schon verarbeitet
                       }
                       if ($sum != $paypalsum) {
                            cart_write_var('PayPalTransactionStatus', "Paid price ($paypalsum) does not match ($sum)!");
                            my $msubj = "PayPal: Moeglicher Betrugsversuch festgestellt / possible fraud detected!";
                            my $mtext = "Der bei PayPal bezahlte Betrag ($paypalsum) entspricht nicht dem zu zahlenden Betrag ($sum)!\nZu zahlender Preis: $sum\nBei PayPal bezahlter Preis: $paypalsum\n\n";
                            
                            # Dump FORM
                            $mtext .= "--- PayPal Verify Data: \n";
                            foreach my $key (sort(keys(%FORM))) {
                                $mtext .= "- $key: " . $FORM{$key} . "\n";
                            }
                            
                            mailto($h_email,$h_email,$mtext,$msubj,$h_email);
                            # Bestellung zunächst trotzdem durchführen
                            # Im Fehlerfall kann der Betreiber den Auftrag stornieren.
                            #message($msubj, $mtext,0,1);
                        } else {
                            cart_write_var('PayPalTransactionStatus',$FORM{'txn_id'});
                        }
                    }
                    
# funktioniert so nicht, da WK immer angelegt wird
#					 else { ## Wenn nicht, dann Mail an Händler
#						plog "D, paypal_cart_not_found: $FORM{'item_number'}, $FORM{'payment_status'}, $FORM{'payer_email'}, $FORM{'payer_id'}, $FORM{'payment_date'}\n";
#						my $msubj = "paypal_cart_not_found: $FORM{'item_number'} cart: ($key)";
#						my $mtext = "item_number: $FORM{'item_number'}\npayment_status: $FORM{'payment_status'}\npayer_email: $FORM{'payer_email'}\npayer_id: $FORM{'payer_id'} payment_date: $FORM{'payment_date'}";
#						mailto($h_email,$h_email,$mtext,$msubj,$h_email);
#						message("PayPal Message", "Cart ($key) not found ",0,1);
#						exit;
#					}
				}
				else {
				# error
                    message("PayPal Message", "Transaction not verified",0,1);
					exit;
				}
            !APOSTO_CODE_CHECKCALLBACK!
#			} elsif ($pgid =~/^ok421355/) { ## aposto Antwortet auch mit POST
#                plog "D, aposto callback (pretest=$FORM{PRETEST}): STATUS=$FORM{STATUS};BETRAG=$FORM{BETRAG};WKZ=$FORM{WKZ};MID=$FORM{MID};TRANSNR=$FORM{TRANSNR};HID=$FORM{HID};TNR=$FORM{TNR};\n";
#            
#                my $transnr = $FORM{TRANSNR};
#                my ($sessionid, $time) = transactionid_split($transnr);
#                my $result = "0"; ## Default: Error
#                
#                # IP des abfragenden Rechners bekannt? 
#                if ($ENV{REMOTE_ADDR} eq '!APOSTO_IP!') {
#                    # Konnte TRANSNR korrekt aufgesplittet werden?
#                    if ($sessionid != -1 && $time != -1) {
#                        $key = $sessionid;
#                        my $cart=$temp_cart_dir . "/" . $key;
#                        
#                        # Cart-Datei vorhanden?
#                        if (open(CARTTEST, "<$cart")) {
#                            close(CARTTEST);
#                            refresh_form($cart); ## zusätzliche Daten holen
#                            undef $cart_prod_count; ## damit WK in jedem Fall  neu gelesen wird
#                            
#                            # Referenzeintrag aus Cart-Datei lesen
#                            my $chkdata = cart_read_var("aposto_421355_" . $FORM{TRANSNR});
#                            if ($chkdata) {
#                                # und alle Referenzewerte mit den übergebenen Werten vergleichen
#                                my ($hid, $sum, $currency, $pass) = split(";", $chkdata);
#                                if ($hid eq $FORM{HID} &&
#                                     $sum eq $FORM{BETRAG} &&
#                                     $currency eq $FORM{WKZ} &&
#                                     $pass eq $FORM{PWT}
#                                ) {
#                                    # Alles OK!
#                                    $result = $FORM{TRANSNR};
#                                } else {
#                                    plog "D, aposto: data not matching [$hid=$FORM{HID}|$sum=$FORM{BETRAG}|$currency=$FORM{WKZ}|$pass=$FORM{PWT}]\n";
#                                }
#                            } else {
#                                plog "D, aposto: found no matching data for aposto_421355_$FORM{TRANSNR}\n";
#                            }
#                        } else {
#                            plog "D, aposto: found no matching cart for sessionid=$sessionid and time=$time\n";
#                        }
#                    } else {
#                        plog "D, aposto: invalid TRANSNR($FORM{TRANSNR})\n";
#                    }
#                } else {
#                    plog "D, aposto: call from unknown ip $ENV{REMOTE_ADDR}\n";
#                }
#                
#                if ($FORM{PRETEST} eq '1') { # Vorabprüfung
#                    plog "D, check1 returning $result\n";
#                    print "Content-type: text/html\n\n";
#                    print $result;
#                    exit;
#                } else { # PRETEST <> '1' && STATUS == '000' # Buchung erfolgt, ebenfalls bestätigen
#                    if ($FORM{STATUS} ne '000') { # 
#                        plog "D, aposto: payment not executed (status=$FORM{STATUS})!";
#                        $result = "0";
#                    }
#                    plog "D, check2 returning $result\n";
#                    print "Content-type: text/html\n\n";
#                    print $result;
#                    
#                    if (!$result) {
#                        # Hier abbrechen um Durchführung der Bestellung zu verhinden.
#                        plog "D, aposto: aborting order process!\n";
#                        exit;
#                    }
#                }
            !TC2_CODE_CHECKCALLBACK!
			} elsif ($pgid =~/^tcGetOrderInfo/) { ## telecash Antwortet auch mit POST
	            plog "D, telecash callback GetOrderInfo ($FORM{tcphTransactionID},$FORM{tcphMerchantID}};\n";
				my $cart = $temp_cart_dir . "/" . int($FORM{tcphTransactionID});
				$key = int($FORM{tcphTransactionID}); ## Globale Variable für WK-Id
				refresh_form($cart); ## zusätzliche Daten holen
				
				undef $cart_prod_count;
				my $sum=get_wktotalsum();
				$sum = sprintf("%.02f",$sum);

				print "Content-type: text/html\n\n";
#				print "tcphMerchantID=\"$FORM{tcphMerchantID}\"\n";
#				plog "tcphMerchantID=\"$FORM{tcphMerchantID}\"\n";
				print "tcphOrderDescription=\"!TC_INFOTEXT!\"\n";
				plog "tcphOrderDescription=\"!TC_INFOTEXT!\"\n";
				print "tcphAmount=\"$sum\"\n";
				plog "tcphAmount=\"$sum\"\n";
				print "tcphCurrency=\"!PSCCURENCY!\"\n";
				plog "tcphCurrency=\"!PSCCURENCY!\"\n";
				print "tcphDeliveryType=\"!TC_DELIVERYTYPE!\"\n";
				plog "tcphDeliveryType=\"!TC_DELIVERYTYPE!\"\n";
				exit;
				
			} elsif ($pgid =~/^tcNotifyShop/) { ## telecash Antwortet auch mit POST
				# do Silent Order
	            plog "D, telecash callback NotifyShop ($FORM{tcphTransactionID},$FORM{tcphMerchantID},$FORM{tcphResultCode}};\n";
				if ($FORM{tcphResultCode} ne 'OK') {				
					my $error_url = "$xxpath?!TC_ERRORPAGE!,$key";
					print "Content-type: text/html\n\n";
					print "tcphMerchantID=\"$FORM{tcphMerchantID}\"\n";
					plog "tcphMerchantID=\"$FORM{tcphMerchantID}\"\n";
					print "tcphNotifyResultCode=\"OK\"\n"; ## OK bedeutet hier Nachricht empfangen
					plog "tcphNotifyResultCode=\"OK\"\n";
					print "tcphAnswerPageTemplateURL=\"$error_url\"\n";
					plog "tcphAnswerPageTemplateURL=\"$error_url\"\n";
					exit;
				}
				
				my $cart = $temp_cart_dir . "/" . int($FORM{tcphTransactionID});
				$key = int($FORM{tcphTransactionID}); ## Globale Variable für WK-Id
				refresh_form($cart); ## zusätzliche Daten holen
				
				undef $cart_prod_count;
				get_cart();
				
				my $thankyou_url = "$xxpath?!TC_THANKYOUPAGE!,$key";

				print "Content-type: text/html\n\n";
				print "tcphMerchantID=\"$FORM{tcphMerchantID}\"\n";
				plog "tcphMerchantID=\"$FORM{tcphMerchantID}\"\n";
				print "tcphNotifyResultCode=\"OK\"\n";
				plog "tcphNotifyResultCode=\"OK\"\n";
				print "tcphAnswerPageTemplateURL=\"$thankyou_url\"\n";
				plog "tcphAnswerPageTemplateURL=\"$thankyou_url\"\n";
				return 1; ## silent Order
#### Sofortüberweisung	
			!SUEW_CODE_CALLBACK!
#			} elsif ($pgid =~/^ok279128/) { ## Sofortüberwesiung Antwortet auch mit POST
#				my $tohash = $FORM{'transaction'} . "|" .
#				$FORM{'user_id'} . "|" .
#				$FORM{'project_id'} . "|" .
#				$FORM{'sender_holder'} . "|" .
#				$FORM{'sender_account_number'} . "|" .
#				$FORM{'sender_bank_code'} . "|" .
#				$FORM{'sender_bank_name'} . "|" .
#				$FORM{'sender_bank_bic'} . "|" .
#				$FORM{'sender_iban'} . "|" .
#				$FORM{'sender_country_id'} . "|" .
#				$FORM{'recipient_holder'} . "|" .
#				$FORM{'recipient_account_number'} . "|" .
#				$FORM{'recipient_bank_code'} . "|" .
#				$FORM{'recipient_bank_name'} . "|" .
#				$FORM{'recipient_bank_bic'} . "|" .
#				$FORM{'recipient_iban'} . "|" .
#				$FORM{'recipient_country_id'} . "|" .
#				$FORM{'international_transaction'} . "|" .
#				$FORM{'amount'} . "|" .
#				$FORM{'currency_id'} . "|" .
#				$FORM{'reason_1'} . "|" .
#				$FORM{'reason_2'} . "|" .
#				$FORM{'security_criteria'} . "|" .
#				$FORM{'user_variable_0'} . "|" .
#				$FORM{'user_variable_1'} . "|" .
#				$FORM{'user_variable_2'} . "|" .
#				$FORM{'user_variable_3'} . "|" .
#				$FORM{'user_variable_4'} . "|" .
#				$FORM{'user_variable_5'} . "|" .
#				$FORM{'created'} . "|" . "!SUEW_PASSWORD!"; 
#
#	            plog "D, sofortueberweisung checkcallback $tohash\n";
#	            
#			    require "Ibolib.pm";
#		 	    my $hash = Ibolib::make_md5($tohash);
#				if ($FORM{'hash'} ne $hash) {
#                   # Hier abbrechen um Durchführung der Bestellung zu verhinden.
#		            plog "E, sofortueberweisung  error hash: calck:$hash formdata: $FORM{'hash'} from $tohash\n";
#                    exit;
#				}
#				
#				$key  = $FORM{'user_variable_0'};  ## Globale Variable für WK-Id
#				my $cart=$temp_cart_dir . "/" . $key;
#
#				refresh_form($cart); ## zusätzliche Daten holen
#				undef $cart_prod_count;
#				get_cart();
#	  		   $FORM{$pf_zahlung} = "Sofortueberweisung";

      	  !PAYMORROW_CALLBACK! 
          
          !EXTERNALS_CALLBACK! 
          
		  }	else {  ## POST Bestellformular abgeschickt

			!PAYPAL_EXPRESS_PAYMENT!

             if (defined &Callback::epms_checkcallback) {
                &Callback::epms_checkcallback($pgid, 'post');
             }
          
				# Zeitschlüssel mitspeichern
				$input .= "&_timekey_=$timekey";
				plog "D,22 cart_form\n";
				cart_form(); ## Variablen aus dem Bestellformular zwischenspeichern
				return 0;
			}
		}
    }	 
}

####################################################################################
# return 0 script beenden =  Übergabe der Daten  an Zahlungssystem initiert
# return 1 Bestellung positiv abgeschlossen, Mails verschicken etc. 
sub initpayment {

	my ($rc, $code, $msg, $r_amount, $r_currency);
	my $mid		 = '!PSCMERCHID!';
	my $config	 = '!PSCCONFDIR!';
	my $currency = '!PSCCURENCY!';
    my $zsid = $zahlungssystem[$gzahlungsart_index];

#	plog "D, initpayment:|$pgid|$ENV{'REQUEST_METHOD'}\n";

	# Überprüfen ob eine Zahlungsart eingestellt ist
	if (($pgid ne "ok7845") && (($zsid == 7845)
	                            || ($zsid == 7844))) {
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

	if (($pgid ne "ok5382") && ($zsid == 5382)) {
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
	if (($pgid ne "ok4389") && ($zsid == 4389)) {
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
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",lang::get("TEXT012"),"_r1",1,$rnetto,$rbrutto,$g_val_add_tax[0]);
		}
		if (($minderbetrag > 0.001) || ($h_minderk_immer_anz > 0)) { ++$i;
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",lang::get("TEXT216"),"_m1",1,$mnetto,$mbrutto,$g_val_add_tax[0]);
		}
		if (($versandbetrag > 0.001) || ($h_versandk_immer_anz > 0)) { ++$i;
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",lang::get("TEXT011"),"_v1",1,$vnetto,$vbrutto,$g_val_add_tax[0]);
		}
		if (($zahlkosten != 0) || ($h_zahlungsk_immer_anz > 0)) { ++$i;
			$artikel .= sprintf("%s::%s::%d::%.4f::%.4f::%.2f:::",lang::get("TEXT217"),"_z1",1,$znetto,$zbrutto,$g_val_add_tax[0]);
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
    # Saferpay Variablen
	my $spaccountid = $h_XSPACCOUNTID || '!SPACCOUNTID!';
    my $spcurrency = $h_XSPCURRENCY || '!PSCCURENCY!';
    my $spdescription = $h_XSPDESCRIPT || '!SPDESCRIPTION!';
	my $scriptlink =  "$script_home/!IBOSHOP!";
	my $sec_scriptlink =  "$sec_script_home/!IBOSHOP!";
    my $spccname = $h_XSPCCNAME || '!SPCCNAME!';
    my $spautoclose = $h_XSPAUTOCLOSE || '!SPAUTOCLOSE!';

	########## Saferpay Hosting Interface  ############################################
	!SAFERPAYHI2!


#	if ( ($pgid ne "ok943462")&& ($zsid == 943462) ) {
#		require LWP::UserAgent;
#		my $ua = new LWP::UserAgent;
#		my $url;
#		my ($backlink,$successlink);
#		if (!$secure) {
#			$backlink = "$scriptlink?showidfr,$key,";
#			$successlink = "$scriptlink?orderok943462,$key,,,DUMMY=0";
#		}		
#		else {
#			$backlink = "$sec_scriptlink?sshowidfr,$key,";
#			$successlink = "$sec_scriptlink?orderok943462,$key,$secflag,,DUMMY=0";
#		}
#		$url="https://www.saferpay.com/hosting/CreatePayInit.asp?";
#		$url .="AMOUNT=" . $sumto2dec*100 . "&CURRENCY=$spcurrency&";
#		$url .="ACCOUNTID=$spaccountid&";
#		$url .="DESCRIPTION=" . urlencode($spdescription) ."&";
#		$url .="ORDERID=$key&";
#		$url .="CCCVC=yes&";
#		$url .="CCNAME=$spccname&";
#		$url .="SUCCESSLINK=" . urlencode($successlink) . "&";
#		$url .="BACKLINK=" . urlencode($backlink) . "&";
#		$url .="FAILLINK=" . urlencode($backlink);
#	
#		if (length($spautoclose) > 0) {		
#			$url .= "&AUTOCLOSE=$spautoclose";
#		}
#		my $req = new HTTP::Request 'GET',$url;
#		my $res = $ua->request($req);
#		if ($res->is_error()) {
#			# HTTP error
#			message("SaferPay hi Message", "HTTP-Error",0,1);
#			exit;
#		}
#		my $txt = $res->content;
#		if ($txt =~ /^ERROR/) {
#			message("SaferPay hi Message","$txt",0,1);
#			exit;
#		}
#		# Redirect to VT
#		print "Content-type: text/html\n";
#		print "Location:  $txt\n\n";
#		return 0;
#   }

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
			message(lang::get("TEXT150"),lang::get("TEXT151"),0,1);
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
		my $posturl = "!WPPOSTURL!" || 'https://select.worldpay.com/wcc/purchase'; ##default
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
<p>Sie werden bald weitergeleitet ... zu WorldPay<p>
<p>You are forwarded soon ... to WorldPay</p>
<form Name="formwp" action="$posturl" method=post>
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
		my $item_number = transactionid_create();
		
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
			$ppreturn = "$xxpath?show$ppreturn,$key,,,";
        } else { ## eine html-Datei im Catalogverzeichnis
			$ppreturn = "$catalog_abs/$ppreturn";
        }
		if ($ppcancel_return =~ /^\d+$/ ) { ## eine Zahl  
			$ppcancel_return = "$xxpath?show$ppcancel_return,$key,,,";
        } else { ## eine html-Datei im Catalogverzeichnis
			$ppcancel_return = "$catalog_abs/$ppcancel_return";
        }
        
        ## Lieferadresse
		my	$strVorname	 = $FORM{'LVORNAME'} || $FORM{'LVorname'} || $FORM{$pf_Vorname};
		my	$strNachname = $FORM{'LNAME'}    || $FORM{'LName'}    || $FORM{$pf_Name};
		my	$strStrasse  = $FORM{'LSTRASSE'} || $FORM{'LStrasse'} || $FORM{$pf_Strasse};
		my	$strPLZ		 = $FORM{'LPLZ'}     || $FORM{$pf_PLZ};
		my	$strOrt	 	 = $FORM{'LORT'}     || $FORM{'LOrt'}     || $FORM{$pf_Ort};
		my	$strLKZ		 = $FORM{'LLKZ'}     || $FORM{$pf_LKZ};
        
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
        
        # Merken der Summe, damit diese später mit der durchgeführten Bezahlung abgeglichen werden kann.
        cart_write_var('PayPalSum', $sumto2dec);
        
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
<p>Sie werden bald weitergeleitet ... zu PayPal<p>
<p>You are forwarded soon ... to PayPal</p>
<form name="formpp" action="https://www.$sandbox\paypal.com/cgi-bin/webscr" method=post>
<input type=hidden name="cmd" value="_xclick">
$testmode
<input type=hidden name="business" value="$ppbusiness">
<input type=hidden name="payer_email" value="$FORM{$pf_eMail}">
<input type=hidden name="item_name" value="$ppdescr">
<input type=hidden name="item_number" value="$item_number">
<input type=hidden name="amount" value="$sumto2dec">
<input type=hidden name="no_shipping" value="1">
<input type=hidden name="rm" value="2">
<input type="hidden" name="return" value="$ppreturn">
<input type="hidden" name="cancel_return" value="$ppcancel_return">

<input type=hidden name="notify_url" value="!XXPATH!?orderok3791,$key">
<input type=hidden name="currency_code" value="$ppcurrency">

<input type="hidden" name="address_override" value="1">
<input type="hidden" name="first_name" value="$strVorname">
<input type="hidden" name="last_name" value="$strNachname">
<input type="hidden" name="address1" value="$strStrasse">
<input type="hidden" name="zip" value="$strPLZ">
<input type="hidden" name="city" value="$strOrt">
<input type="hidden" name="country" value="$strLKZ">
<input type="hidden" name="custom" value="$my_kundennr"> 

$button
</form></p>
</body>
</html>|;
#Versuch Pariser-Mode
#<input type="hidden" name="noshipping" value="2">

		print $pt;
		return 0;
	
	}
    
    !APOSTO_CODE_INITPAYMENT!
#    if ((!($pgid =~/^ok421355/)) && ($zahlungssystem[$gzahlungsart_index] == 421355)) {
#        #-- APOSTO -----------------------------------------------------------------------
#		#   Schritt 1 Übermittelung der Daten per AutoPost an aposto
#        my $sum = $sumto2dec;
#        $sum =~ s/\./,/; # aposto erwartet 1,99 und nicht 1.99
#        
#        my $hid = '!APOSTO_HID!';
#        my $url = '!APOSTO_COMFORTCARD_URL!';
#        my $pass = '!APOSTO_PASSWORD!';
#        my $pgid_error = '!APOSTO_PGID_ERROR!';
#        my $pgid_success = '!APOSTO_PGID_SUCCESS!';
#        my $npage = "$xxpath?show$pgid_error,$key,,,npage=1";
#        my $opage = "$xxpath?show$pgid_success,$key,,,opage=1";
#        my $snr = transactionid_create(); # Eindeutige Transaktionsnummer bilden
#        
#        # Daten im WK speichern, damit die beiden nachfolgenden Calls verifiziert werden können
#        my $cartkey = "aposto_421355_$snr";
#        my $cartdata = "$hid;$sum;$currency;$pass;";
#        cart_write_var($cartkey, $cartdata);
#        
#        print "Content-type: text/html\n\n";
#        
#        my $pt = qq|
#<html>
#<head>
#<meta HTTP-EQUIV="Content-Type" CONTENT="text/html; charset=iso-8859-1">
#<title>Transfer to aposto</title>
#<script type="text/javascript" language="JavaScript">
#function DoSubmit() {
#  document.PAY.submit();
#}
#</script>
#</head>
#<body onload="DoSubmit()">
#!APOSTO_INFOTEXT!
#<form name="PAY" action="$url" method="post">
#
#<input type="hidden" name="HID" value="$hid">
#<input type="hidden" name="NPAGE" value="$npage">
#<input type="hidden" name="OPAGE" value="$opage">
#<input type="hidden" name="ECODE" value="ST000P1V">
#
#<input type="hidden" name="WKZ" value="$currency">
#<input type="hidden" name="SNR" value="$snr">
#<input type="hidden" name="BETRAG" value="$sum">
#
#<input type="hidden" name="Ecom_Payment_Card_Name" value="$FORM{APOSTO_CARD_NAME}">
#<input type="hidden" name="Ecom_Payment_Card_Number" value="$FORM{APOSTO_CARD_NUMBER}">
#<input type="hidden" name="Ecom_Payment_Card_ExpDate_Month" value="$FORM{APOSTO_CARD_EXPMONTH}">
#<input type="hidden" name="Ecom_Payment_Card_ExpDate_Year" value="$FORM{APOSTO_CARD_EXPYEAR}">
#<input type="hidden" name="CVC" size="4" value="$FORM{APOSTO_CARD_CVC}">
#<noscript><input type=submit value="Absenden"> </noscript>
#
#</form>
#</body>
#</html>|;
#
#		print $pt;
#		return 0;
#	}
   !TC2_CODE_INITPAYMENT!
   !TC_CODE_INITPAYMENT!

#    if ((($zahlungssystem[$gzahlungsart_index] == 792345) ||
#		($zahlungssystem[$gzahlungsart_index] == 792346))
#		&& !(($pgid eq "tcGetOrderInfo" ) || ($pgid eq "tcNotifyShop"))
#		)  {
#       #-- TELECASH -----------------------------------------------------------------------
#		#   Schritt 1 Übermittelung der Daten per AutoPost an Telecash
#		my $sum = $sumto2dec;
#		my $paymenttype = "CreditCard";
#		if ($zahlungssystem[$gzahlungsart_index] == 792346) {
#			$paymenttype = "DirectDebit";
#		}    
#      my $hid = '!TC_MERCHANTID!';
#      my $url = '!TC_URL!';
#      my $info= '!TC_INFOTEXT!';        
#       print "Content-type: text/html\n\n";
#       
#       my $pt = qq|
#<html>
#<head>
#<meta HTTP-EQUIV="Content-Type" CONTENT="text/html; charset=iso-8859-1">
#<title>Transfer to Telecash</title>
#<script type="text/javascript" language="JavaScript">
#function DoSubmit() {
#  document.PAY.submit();
#}
#</script>
#</head>
#<body onload="DoSubmit()">
#<form name="PAY" action="$url" method="post">
#
#<input type="hidden" name="tcphMerchantID" value="$hid">
#<input type="hidden" name="tcphTransactionID" value="$key">
#<input type="hidden" name="tcphOrderDescription" value="$info">
#<input type="hidden" name="tcphPaymentType" value="$paymenttype">
#
#<input type="hidden" name="tcphCurrency" value="$currency">
#<input type="hidden" name="tcphAmount" value="$sum">
#
#<noscript><input type=submit value="Absenden"> </noscript>
#
#</form>
#</body>
#</html>|;
#
#		print $pt;
#		return 0;
#	}

######## Sofortüberweisung
!SUEW_CODE_INITPAYMENT!
#    if ((!($pgid =~/^ok279128/)) && ($zahlungssystem[$gzahlungsart_index] == 279128)) {
#	   my $sue_user_id =  "!SUEW_USER_ID!";
#	   my $sue_project_id = "!SUEW_PROJ_ID!"; 
#	   my $sue_pass =  "!SUEW_PASSWORD!"; 
#	   my $lang ="DE";
#	   my $sum = $sumto2dec;
#	   my ($sec,$min,$hour,$mday,$mon,$year) = localtime($acttime); 
#      $mon += 1; $year += 1900;
#       my $datestr = sprintf("%02d. %02d.%02d.%02d",$mday,$hour,$min,$sec);
#	   my $reason1 = "$key $datestr";
#	   my $reason2 = substr($FORM{$pf_eMail},0,27);
#	   my $tohash = "$sue_user_id|$sue_project_id|||||$sum|$currency|$reason1|$reason2|$key||||||$sue_pass";
#	   require "Ibolib.pm";
#	   my $hash = Ibolib::make_md5($tohash);
#	   my $url =  "https://www.sofortueberweisung.de/payment/start";
#       print "Content-type: text/html\n\n";
#       my $pt = qq|
#<html>
#<head>
#<meta HTTP-EQUIV="Content-Type" CONTENT="text/html; charset=iso-8859-1">
#<title>Transfer nach Sofortüberweisung</title>
#<script type="text/javascript" language="JavaScript">
#function DoSubmit() {
#  document.PAY.submit();
#}
#</script>
#</head>
#<body onload="DoSubmit()">
#<form name="PAY" action="$url" method="post">
#
#<input type="hidden" name="user_id" value="$sue_user_id">
#<input type="hidden" name="project_id" value="$sue_project_id">
#<input type="hidden" name="amount" value="$sum">
#<input type="hidden" name="currency_id" value="$currency">
#<input type="hidden" name="reason_1" value="$reason1">
#<input type="hidden" name="reason_2" value="$reason2">
#<input type="hidden" name="language_id" value="$lang">
#<input type="hidden" name="user_variable_0" value="$key">
#<input type="hidden" name="hash" value="$hash">
#
#<noscript><input type=submit value="Absenden"> </noscript>
#
#</form>
#</body>
#</html>|;
#		print $pt;
#		return 0;
#   }
    #Paymorrow
	!PAYMORROW_INITPAYMENT!
    
    !EXTERNALS_INITPAYMENT!

    if (defined &Callback::epms_initpayment) {
        return &Callback::epms_initpayment($pgid, $zsid);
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

# Die letzten 5 Ziffern der aktuellen Zeit (time) werden zurückgegeben.
# Sessionid + diese 5 Ziffern werden dann als eindeutige Transaktionsnummer verwendet.
sub transactionid_create {
    my $time = time;
    return $key . substr($time, length($time) - 5, 5);
}

# Aufsplitten einer Transaktionsnumer in Sessionid und Timekey.
# Rückgabe
#   (Sessionid, Timekey)    oder
#   (-1, -1)                falls nicht korrekt gesplittet werden kann
sub transactionid_split {
    my $id = shift; # Sessionid+Timekey
    
    my $sessionid = -1;
    my $timekey = -1;
    
    if ($id =~ /^(\d+)(\d{5})$/) {
        $sessionid = $1;
        $timekey = $2;
    }
    
    return ($sessionid, $timekey);
}

return 1;

