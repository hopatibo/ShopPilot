#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
#! 
#! Copyright (c)  2000-2006 by IBO, All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany

sub udcmain {
	my $pgid    = $_[0];
	my $found;
	my $cmd;
	require "Ibocart.pm"; 
	$cmd = get_udform($pgid);
    if (length($cmd)) {
		  if (check_required($pgid)) {
			&$cmd($pgid,$key,$prod);  ##$prod = globale Itemid in Detailseiten
		  }
	} else { 
		ack_sys_err("ud-command not found: $pgid\n");
	}
}

sub get_udform {
	my $pgid = int($_[0]);

	my $sqlstr = qq{SELECT TYPE, PGID, MAIL_SUBJ, MERCH_MTEMPL, CUST_MTEMPL, NEXTPGID ,UDC,
	ATYPE,ATEMPL,CAPTCHA FROM $t_udform WHERE PGID = $pgid };
    
#	plog "xxxx:$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$res  = $sth->execute();
	my $found = 0;
	while ((@token) = $sth->fetchrow_array()) {
		$found = 1;
		$f_pgid{$token[0]}= $token[1];
		$f_mail_subj{$token[0]}= $token[2];
		$f_merch_mtempl{$token[0]}= $token[3];
		$f_cust_mtempl{$token[0]}= $token[4];
		$f_nextpgid{$token[0]}= $token[5];
		$f_udc{$token[0]}= $token[6]; ## Für alle Ergebnisseiten identsich
		$f_atype{$token[0]} = $token[7];
		$f_atempl{$token[0]} = $token[8];
        $f_captcha{$token[0]} = $token[9];
        
	    #plog "D,0: $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|$token[8]|$token[9]|\n";
	}
	if ($found) {return $f_udc{0};} ## gefunden
	else  {return "";}
}

# %ERR_MESSAGE wird ins split_post_data gesetzt
sub check_required {
	my $pgid = $_[0];
    my $email_required = $pf_eMail . "_required";
    
    if (defined $FORM{_CHECK}) {
        if ($FORM{_CHECK} eq "1") {
            CheckZahlungsdaten();
        }
    }
    
    if ($ENV{'REQUEST_METHOD'} ne 'POST') {
        $ERR_MESSAGE{_error} = ""; ## Erzwinge Abbruch
    }
    
    # nicht Testen wenn auch  Email_required nicht im Formular und eMail leer ist
    # bei Fehlermeldung bezgl. email ebenfalls nicht testen 
    if ( ((length($FORM{$email_required})) || (length($FORM{$pf_eMail}))) && !length($ERR_MESSAGE{$pf_eMail} )) {
		if (!CheckEmail($FORM{$pf_eMail})) {
			plog "E,021,",$log1,$log2,"\n";
			$ERR_MESSAGE{$pf_eMail} = $RES{"$lng-TEXT021"};
			if (!INLINEMESSAGES! == 0) { ## im Formular
				message($RES{"$lng-TEXT001"},$RES{"$lng-TEXT021"},0);
			}
		}
	}
    
    # Prüfen, ob für aktuelle Seite (UDFORM) CAPTCHA gesetzt ist
    if ($f_captcha{0} || length($FORM{'captcha_required'})) {
        my $curCaptcha = cart_read_var('captcha');
        if (!length($curCaptcha) || ($curCaptcha ne $FORM{captcha})) {
            # Captcha muss im WK eingetragen sein und es muss der Benutzereingabe entsprechen.
            # Ansonsten: Abbruch!
            $ERR_MESSAGE{'captcha'} = $FORM{'captcha_required'};
        }
    }
    
	if (keys(%ERR_MESSAGE) > 0) { 
		if (!INLINEMESSAGES!) { ## im Formular
			foreach my $e (keys(%ERR_MESSAGE)) {
				   $mlinemsg .= "<p>$ERR_MESSAGE{$e}</p>\n";
			}
			plog "E2,$mlinemsg\n"; ## log abschliessen
			show($pgid);  ## letzte Seite anzeigen
		 } else { ## als eigene Seite
			my $mlinemsg;
			foreach my $e (keys(%ERR_MESSAGE)) {
				   $mlinemsg .= "<p>$ERR_MESSAGE{$e}</p>\n";
			}
			message("$mlinemsg",$RES{"$lng-TEXT001"},0);
		}
		return 0;	## Fehler 
	}
	return 1; ## alles ok
}

####################
# PASSWORD
# PASSWORD2
# LOGIN
# EMAIL
sub udc_newpw {
#	plog "D,$FORM{$pf_pass},$FORM{$pf_pass2},$FORM{$pf_eMail},$FORM{$pf_user}\n";
	# sind beide Passwörter identisch
    if ($FORM{$pf_pass} ne $FORM{$pf_pass2}) {
		message($RES{"$lng-TEXT403"},$RES{"$lng-TEXT401"},0);
	}
    if (length($FORM{$pf_pass}) < 4) {
		message($RES{"$lng-TEXT402"},$RES{"$lng-TEXT401"},0);
	}
	if (length($FORM{$pf_user}) < 1) {
		message($RES{"$lng-TEXT410"},$RES{"$lng-TEXT410"},0);
	}
	# ist email Adr ok
    if ( length($FORM{$pf_eMail}) ) {
		if ( !CheckEmail( $FORM{$pf_eMail} ) ) {
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},0);
		}
	}
	if ($FORM{$pf_user} =~ /\s/) {
		message($RES{"$lng-TEXT412"},$RES{"$lng-TEXT410"},0);
	}
	# Eintrag in der DB ?
	readUser($FORM{$pf_user});
	if ($#u_name >= 0) {
		message($RES{"$lng-TEXT411"},$RES{"$lng-TEXT410"},0);
		## Fehlerseite anzeigen
	}
	#daten in WK eintragen
	cart_form("_npw");
	show($f_nextpgid{0});
}

####################
# 
# 
sub udc_newuser {
	my %SAVE;
	## Nur diejenigen FORM Vars wiederherstellen, die nicht neu geposted wurden!
	foreach my $key (keys(%FORM)) { $SAVE{$key} = $FORM{$key}; }
	cart_get_formvars("npw");
	foreach my $key (keys(%SAVE)) { $FORM{$key} = $SAVE{$key}; }
	register_new_user();
	if (dologin() == 1) {show($f_nextpgid{0});}
	else {show(2);} # Login misslungen
}

# in Datenbank eintragen
# Rückgabe Kundennummer
sub writeUser {
	my $subc   = &get_subcat(); ## subkatalog
    my $t = $acttime;
	my $extusername_qry;
	my $t_usr = "!PREFIX!USROL";
	
## DefaultKunde feststellen in $h_defaultuser
	readHaendler($h_id);
	readUser("","",$h_defaultuser);
	my ($pfaktor,$rabatt);
	$rabatt = $u_rabatt[0] || 0;
	$pfaktor = $u_pfaktor[0] || 1; 
	$subc = $u_subcatid[0] || $subc;
	
	my $newctype = $u_ctype[0] || 1;
	
	$FORM{'ERSTKONTAKT'} =  time();
	if ($h_HKAUTOFREI) {
		$FORM{'DISABLED'} = 1;
	} else {
		$FORM{'DISABLED'} = 0;
	}
	
	## versteckte Angabe von PFAKTOR im Anmeldeformular
	if (defined $FORM{'PFAKTOR'}) {
		$pfaktor = $FORM{'PFAKTOR'};
	}
	
	my $usqlstr;
	foreach $i (@extusername) {
		if (defined $FORM{$i}) {
			$usqlstr .= ",'" . qdb($FORM{$i}) . "'";
			$extusername_qry .= ",$i";
#			plog "xx extuser form, wert:$i, $FORM{$i}\n";
		 } else { ## Werte vom Defaultuser
			$usqlstr .= ",'" . qdb($$i[0]) . "'";
			$extusername_qry .= ",$i";		 
#			plog "xx extuser default, wert:$i, $$i[0]\n";
		 }
	}
	my $max;
## Neue Kundennr = max + 1;
	if ("!DBVEND!" eq "MySQL") {
		my $sqlstr = qq[LOCK TABLES $t_usr WRITE];
		$sth=$dbh->prepare($sqlstr);
		if (!$sth->execute()) {plog "E,exec_sql_u136: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
## Implizite Typenwandlung durch + 0 : Trick um INT zu erhalten
## Normalerweise werden die Kundennummern der Admins nicht berücksichtigt ("Modul-Admins").
## Wenn aber Admins mit Kundennummer<99000 existieren sollen diese berücksichtigt werden!
		$sqlstr = qq[SELECT MAX(KUNDENNR + 0) FROM $t_usr WHERE (CTYPE<>2) OR (CTYPE=2 AND KUNDENNR<99000)];
		$sth=$dbh->prepare($sqlstr);
		if (!$sth->execute()) {plog "E,exec_sql_u140: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
		@token = $sth->fetchrow_array();
	    $max = $token[0] + 1;
	}
	else { ## für andere DB's ist es die SessionNr
		$max = $key;
	}
	if ($max < "!STARTKDNR!") { $max = "!STARTKDNR!";}
	$sqlstr = qq[INSERT INTO $t_usr (ANREDE,VORNAME,NAME,FIRMA,STRASSE,PLZ,ORT,EMAIL,
			  TEL,FAX,LKZ,PFAKTOR,RABATT,LOGIN,PASSWORD,HAENDLERID,SUBC,KUNDENNR,MODITIME,CTYPE
			  $extusername_qry)
	VALUES ('] . qdb($FORM{$pf_Anrede}) ."\',\'". qdb($FORM{$pf_Vorname})."\',\'".qdb($FORM{$pf_Name})."\',\'".qdb($FORM{$pf_Firma})
	   ."\',\'".qdb($FORM{$pf_Strasse})."\',\'".qdb($FORM{$pf_PLZ})."\',\'".qdb($FORM{$pf_Ort})."\',\'".qdb($FORM{$pf_eMail})
	   ."\',\'".qdb($FORM{$pf_Telefon})."\',\'".qdb($FORM{$pf_Fax})."\',\'".qdb($FORM{$pf_LKZ})."\',\'".qdb($pfaktor)."\',\'".qdb($rabatt)
	   ."\',\'".qdb(trans3($FORM{$pf_user}))."\',\'".qdb(trans3($FORM{$pf_pass}))."\',\'".qdb($h_id)."\'," . int($subc) . "," . int($max) . "," . int($t) . "," . int($newctype) . " $usqlstr)";
	# CTYPE = 1 CT_ONLINE
	$sth=$dbh->prepare($sqlstr);
	plog "D,WriteUser $sqlstr \n";
	$sth->{'ChopBlanks'} =1;
	if (!$sth->execute()) {plog "E,exec_sql_u159: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}

	if ("!DBVEND!" eq "MySQL") {
		$sqlstr = qq[UNLOCK TABLES];
		$sth=$dbh->prepare($sqlstr);
		if (!$sth->execute()) {plog "E,exec_sql_u164: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
	}

	# in Logdatei schreiben
	my $log1 = "$args[1],$host,$acttime," . quotl($browser) .",". quotl($FORM{$pf_Anrede}) .",". quotl($FORM{$pf_Vorname})
	.",".  quotl($FORM{$pf_Name}) .",". quotl($FORM{$pf_Firma})
	.",".  quotl($FORM{$pf_Strasse}) .",". quotl($FORM{$pf_PLZ}) .",". quotl($FORM{$pf_Ort}) .",". quotl($FORM{$pf_eMail})
	.",".  quotl($FORM{$pf_Telefon}) .",". quotl($FORM{$pf_Fax}) .",". quotl($FORM{$pf_zahlung}) .",". quotl($FORM{$pf_LKZ})
	.",".  quotl($FORM{$pf_user}) .",". quotl($FORM{$pf_pass}) . ",$h_id,$subc,$max,$newctype";
	if ( $FORM{$pf_zahlung} eq "Bankeinzug") {
		$log1 .= "," . quotl($FORM{$pf_Konto}) .",". quotl($FORM{$pf_BLZ});
	} elsif ($FORM{$pf_zahlung} eq "KKarte") {
		$log1 .= "," . quotl($FORM{$pf_KNr}) .",". quotl("$FORM{$pf_KGesellschaft}) $FORM{$pf_GMonat}/$FORM{$pf_GJahr}");
	} else {
		$log1 .= ",--  ,--";
	}
	foreach $i (@extusername) {
		if (defined $FORM{$i}) {
			$log1 .= "," . quotl($FORM{$i});
#			plog "xx loguser form, wert:$i, $FORM{$i}\n";
		 } else { ## Werte vom Defaultuser
			$log1 .= "," . quotl($$i[0]);
#			plog "xx loguser default, wert:$i, $$i[0]\n";
		 }
	}

#   nicht für OL	
#	plog "J,",$log1,"\n";	
	
	return $max;
}

# in Datenbank eintragen
sub updateUser {
	my $subc   = &get_subcat(); ## subkatalog
    my $t = time();
	my $usqlstr;
	my $t_usr = "!PREFIX!USROL";
	
	foreach $i (@extusername) {
		if (defined $FORM{$i}) {
			$usqlstr .= "$i = '" . qdb(trans3($FORM{$i})) . "',"; }
	}

	if (defined $FORM{$pf_Anrede}) {
		$usqlstr .= "ANREDE  ='" . qdb(trans3($FORM{$pf_Anrede})) . "',";
	}
	if (defined $FORM{$pf_Vorname}) {
		$usqlstr .= "VORNAME  ='" . qdb(trans3($FORM{$pf_Vorname})) . "',";
	}
	if (defined $FORM{$pf_Name}) {
		$usqlstr .= "NAME  ='" . qdb(trans3($FORM{$pf_Name})) . "',";
	}
	if (defined $FORM{$pf_Firma}) {
		$usqlstr .= "FIRMA  ='" . qdb(trans3($FORM{$pf_Firma})) . "',";
	}
	if (defined $FORM{$pf_Strasse}) {
		$usqlstr .= "STRASSE  ='" . qdb(trans3($FORM{$pf_Strasse})) . "',";
	}
	if (defined $FORM{$pf_LKZ}) {
		$usqlstr .= "LKZ  ='" . qdb(trans3($FORM{$pf_LKZ})) . "',";
	}
	if (defined $FORM{$pf_PLZ}) {
		$usqlstr .= "PLZ  ='" . qdb(trans3($FORM{$pf_PLZ})) . "',";
	}
	if (defined $FORM{$pf_Ort}) {
		$usqlstr .= "ORT  ='" . qdb(trans3($FORM{$pf_Ort})) . "',";
	}
	if (defined $FORM{$pf_eMail}) {
		$usqlstr .= "EMAIL  ='" . qdb(trans3($FORM{$pf_eMail})) . "',";
	}
	if (defined $FORM{$pf_Telefon}) {
		$usqlstr .= "TEL ='" . qdb(trans3($FORM{$pf_Telefon})) . "',";
	}
	if (defined $FORM{$pf_Fax}) {
		$usqlstr .= "FAX  ='" . qdb(trans3($FORM{$pf_Fax})) . "',";
	}
	if (defined $FORM{$pf_pass}) {
		$usqlstr .= "PASSWORD  ='" . qdb(trans3($FORM{$pf_pass})) . "',";
	}
    
    my $sqlstr  = "UPDATE $t_usr SET\
		$usqlstr\
		MODITIME = $t WHERE LOGIN='" . qdb($userid) . "'";
	$sth=$dbh->prepare($sqlstr); 
#	plog "1:updateUser $sqlstr \n";
	$sth->{'ChopBlanks'} =1;
	$rv = $sth->execute();
}
 
sub send_account_data {
	
	my $file = $_[0];
	my $to   = $_[1];
	my $subj = $_[2];
	my $from = $_[3];

	if (length($file) < 3) {return 0;} ## keine Vorlage

	$file = $catalog_home .  "/" . $file;

	
#	plog "xxxxx: $h_formemail, $file, $to, $subj";

	readCatalog("",$prodlist_sql,2); # Vorbereitung für myshowcart
	buildProduktArray();  # ""
	@u_alines =();
	if ( $file =~ /\.htm?/i)  { ##html-mail
		$gm_alines_html = 1;
	    push(@u_alines,"MIME-Version: 1.0\nContent-Type: text/html;\n\n");
	} else {
		$gm_alines_html = 0;
		push(@u_alines,"\n"); ## Nach Subject eine Leerzeile
	} 
	myshowcart($file,'','',"u_alines",'','',!$gm_alines_html);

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

	my ($mailtext,$ln);
	foreach $ln (@u_alines) {
		$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,$gm_alines_html,$h_url,$h_impressum);
		$mailtext .= $ln;
	}
	if (!length($from)) {$from = $h_emailreply;} 
	mailto($to,$from,$mailtext,$subj,$h_emailreply);
}

# finde user aufgrund der Mailadresse.
sub udc_pwlost {
	if ( !CheckEmail( $FORM{$pf_eMail} ) ) {
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},0);
	}
	readUser("",$FORM{$pf_eMail});
	my $found = -1;
	# bei mehreren Einträgen, den mit gesetztem Login und Password finden.
	for (my $i=0; $i <= $#u_login; ++$i) {
		if ( length($u_login[$i]) && length($u_passwd[$i]) ){
			$found = $i;
			last;
		}
	}
	if ($found >= 0) {
			$FORM{$pf_Anrede}=rtb($u_anrede[$found]);
			$FORM{$pf_Vorname}=rtb($u_vorname[$found]);
			$FORM{$pf_Name}=rtb($u_name[$found]);
			$FORM{$pf_Firma}=rtb($u_firma[$found]);
			$FORM{$pf_Ort}=rtb($u_ort[$found]);
			$FORM{$pf_PLZ}=rtb($u_PLZ[$found]);
			$FORM{$pf_Strasse}= rtb($u_strasse[$found]);
			$FORM{$pf_Telefon}=$u_tel[$found];
			$FORM{$pf_Fax}=$u_fax[$found];
			$FORM{$pf_LKZ}=$u_LKZ[$found];
			$FORM{$pf_user}=rtb($u_login[$found]);
			$FORM{$pf_pass}=rtb($u_passwd[$found]);
			# damit Link zum richtigen Händler gebildet werden kann
			$FORM{$pm_userhid}=$u_haendlerid[$found];
	#		plog "D, $FORM{'userhid'} $u_haendlerid[$found]\n";

			send_account_data($f_cust_mtempl{'0'},$FORM{$pf_eMail},$f_mail_subj{0});
 			send_account_data($f_merch_mtempl{'0'},($h_formemail || $h_email),$f_mail_subj{0},$FORM{$pf_eMail});
			show($f_nextpgid{0});
	} else { ## nicht gefunden
 		send_account_data($f_merch_mtempl{'10'},($h_formemail || $h_email),$f_mail_subj{10},$FORM{$pf_eMail});
		show($f_nextpgid{10});
	}
}

sub udc_chguserdata {
	# ist email Adr ok
	if (length($FORM{$pf_eMail}) ) {
		if ( !CheckEmail( $FORM{$pf_eMail} ) ) {
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},0);
		}
	}
	# für Log Ausgabe
	my $subc   = &get_subcat(); ## subkatalog

	if (length($FORM{$pf_pass})) {
	    if ($FORM{$pf_pass} ne $FORM{$pf_pass2}) {
			message($RES{"$lng-TEXT403"},$RES{"$lng-TEXT401"},0);
		}
	    if (length($FORM{$pf_pass}) < 4) {
			message($RES{"$lng-TEXT402"},$RES{"$lng-TEXT401"},0);
		}
	}

	updateUser();

	#user aus DB lesen, Voraussetzung userid ist eindeutig
	readUser($userid);

	#neu eintragen
	cart_user(0);
    
    ## Update Kommando, Leere Felder werden in SP ignoriert
    
    my $log1 = "$args[1],$host,$acttime," . quotl($browser) .",". quotl($FORM{$pf_Anrede}) .",". quotl($FORM{$pf_Vorname})
	.",".  quotl($FORM{$pf_Name}) .",". quotl($FORM{$pf_Firma})
	.",".  quotl($FORM{$pf_Strasse}) .",". quotl($FORM{$pf_PLZ}) .",". quotl($FORM{$pf_Ort}) .",". quotl($FORM{$pf_eMail})
	.",".  quotl($FORM{$pf_Telefon}) .",". quotl($FORM{$pf_Fax}) .",". quotl($FORM{$pf_zahlung}) .",". quotl($FORM{$pf_LKZ})
	.",".  quotl($FORM{$pf_user}) .",". quotl($FORM{$pf_pass}) . ",$h_id,$subc,$my_kundennr,,";

	foreach $i (@extusername) { ## benutzerdefinierte Felder
		$log1 .= "," . quotl($FORM{$i});
	}
	plog "K,",$log1,"\n";

	## Felder für Mail holen
	$FORM{$pf_Anrede}=rtb($u_anrede[0]);
	$FORM{$pf_Vorname}=rtb($u_vorname[0]);
	$FORM{$pf_Name}=rtb($u_name[0]);
	$FORM{$pf_Firma}=rtb($u_firma[0]);
	$FORM{$pf_Ort}=rtb($u_ort[0]);
	$FORM{$pf_PLZ}=rtb($u_PLZ[0]);
	$FORM{$pf_Strasse}= rtb($u_strasse[0]);
	$FORM{$pf_Telefon}=$u_tel[0];
	$FORM{$pf_Fax}=$u_fax[0];
	$FORM{$pf_LKZ}=$u_LKZ [0];
	$FORM{$pf_user}=rtb($u_login[0]);
	$FORM{$pf_pass}=rtb($u_passwd[0]);
	$FORM{$pf_eMail}=$u_email[0];

 	send_account_data($f_cust_mtempl{'0'},$FORM{$pf_eMail},$f_mail_subj{0});
	send_account_data($f_merch_mtempl{'0'},($h_formemail || $h_email),$f_mail_subj{0},$FORM{$pf_eMail});

    if ($f_atype{0}) { do_action($f_atype{0},$f_atempl{0}); } # do_action vor Account data
    
	show($f_nextpgid{0});
}

sub udc_recommend {
	my $pgid   = $_[0];
	my $key     = $_[1];
	##mail an Freund
	##
	## $prod ist schon für showd gesetzt und enthält die ItemId
	if (length($FORM{'femail'}) ) {
		if ( !CheckEmail( $FORM{'femail'}) ) {
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},0);
		}
	}
	if (length($FORM{'myemail'}) ) {
		if ( !CheckEmail( $FORM{'myemail'}) ) {
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},0);
		}
	}
	send_recommend_mail($f_merch_mtempl{'0'},$FORM{'femail'},$FORM{'myemail'},$f_mail_subj{0});
	show($f_nextpgid{0});
}


sub send_recommend_mail {
	my $file = $catalog_home .  "/" . $_[0];
	my $to   = $_[1];
	my $from = $_[2];
	my $subj = $_[3];

	@u_alines =();

    push(@u_alines,"MIME-Version: 1.0\nContent-Type: text/html;\n\n");
	showd('','','',$prod,$file,"u_alines");
	my ($mailtext,$ln);
	foreach $ln (@u_alines) {
		$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,1,$h_url,$h_impressum);
		$mailtext .= $ln;
	}
	mailto($to,$from,$mailtext,$subj,$h_emailreply);
}


sub udc_newuser_autopw {
	autopw();
	my %SAVE;
	## Nur diejenigen FORM Vars wiederherstellen, die nicht neu geposted wurden!
	foreach my $key (keys(%FORM)) { $SAVE{$key} = $FORM{$key}; }
	cart_get_formvars("feb");  # Variablen aus Feedbackformular
	foreach my $key (keys(%SAVE)) { $FORM{$key} = $SAVE{$key}; }
	register_new_user();
	show($f_nextpgid{0});
}

sub udc_newuser_autopw_check {
	# ist email Adr ok
#	plog "---- $f_nextpgid{10}\n";
	## Kommagetrennte Liste "abc.com,abc.de,xyz.it"
	my @domainlist = split(/,/,$h_zusatz); 

	## Mailadr splitten um domainamen zu finden
	my @maild = split(/\@/,$FORM{$pf_eMail});
	my $found = 0;
	foreach my $domain (@domainlist) {
		if($domain =~ /$maild[1]$/i) {
			$found=1;
		};
	}
	if (!$found) {
		show($f_nextpgid{10}); ## Mailadr gehört nicht zur Firma
		return;
	}
	autopw();
	my %SAVE;
	## Nur diejenigen FORM Vars wiederherstellen, die nicht neu geposted wurden!
	foreach my $key (keys(%FORM)) { $SAVE{$key} = $FORM{$key}; }
	cart_get_formvars("feb");  # Variablen aus Feedbackformular
	foreach my $key (keys(%SAVE)) { $FORM{$key} = $SAVE{$key}; }
	register_new_user();
	show($f_nextpgid{0});
}

sub autopw {
    if ( !length($FORM{$pf_eMail}) ) {
		if ( !CheckEmail( $FORM{$pf_eMail} ) ) {
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},0);
		}
	}
	# Eintrag in der DB ?
	readUser($FORM{$pf_user});
	if ($#u_name >= 0) {
		message($RES{"$lng-TEXT411"},$RES{"$lng-TEXT410"},0);
		## Fehlerseite anzeigen
	}
	if ($FORM{$pf_user} =~ /\s/) {
		message($RES{"$lng-TEXT412"},$RES{"$lng-TEXT410"},0);
	}

	## pw generieren (10000-99999)
	srand(time ^ ($$ + ($$ << 15)));
	$FORM{$pf_pass} = int((rand(90000)+10000));
}

sub register_new_user {
	# ist email Adr ok
    if ( length($FORM{$pf_eMail}) ) {
		if ( !CheckEmail( $FORM{$pf_eMail} ) ) {
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},0);
		}
	}


	# für Log Ausgabe
	my $subc   = &get_subcat(); ## subkatalog

	my $kdnr = writeUser();
	$FORM{$pf_Kundennr} = $kdnr;
	$my_kundennr = $kdnr; ## Damit Kundennr. in myshowcart zur Verfügung steht
    
    if ($f_atype{0}) { do_action($f_atype{0},$f_atempl{0}); } # do_action vor Account data
    
	send_account_data($f_cust_mtempl{'0'},$FORM{$pf_eMail},$f_mail_subj{0});
	send_account_data($f_merch_mtempl{'0'},($h_formemail || $h_email),$f_mail_subj{0},$FORM{$pf_eMail});
}

# Feedbackformular
sub udc_feedback {
	do_feedback(0);
}

sub do_feedback {
	my $f = $_[0]; ## 0 für normal 10 für alternativ
	my %SAVE;
	
	# ist email Adr ok
    if ( length($FORM{$pf_eMail}) ) {
		if ( !CheckEmail( $FORM{$pf_eMail} ) ) {
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},0);
		}
	}

	# Falls Zahlart und Lieferzone über das Formular kommen
	if (length($FORM{'zahlartwert'})) {
		cart_zahl($FORM{'zahlartwert'});
	}
	if (length($FORM{'zone'})) {
		cart_zone($FORM{'zone'});
	} elsif (length($FORM{'zonebyname'})) {
	    my $myzone = $FORM{'zonebyname'};
	    
		readZahlungssysteme();
#		plog "+++++++++++ Zone finden Zahlarten: $#zahlungstext \n";
		my %ZHASH =(); 
		for (my $c = 1; $c <= $#zahlungssystemid; ++$c) { ## vorhandene Lieferzonen für Zahlart finden
#			plog "ZAHLART: $c\n";
			if ($zahlungssystemid[$c] == $FORM{'zahlartwert'}) {
				for my $x (@{$PZ{$zahlungssystemid[$c]}})  {
#					plog "+++++++++++ lieferzone: $x\n";
					$ZHASH{$x} = ${@LZ{$x}}[0];
				}
			    last;
			}
		}
		
		foreach my $k (keys(%ZHASH)){
#			plog "ZONEk: $k\n";
			if ($LZ{$k}[0] eq $myzone) {
				cart_zone($k);
				last;
			}
		}
	}

	## Nur diejenigen FORM Vars wiederherstellen, die nicht neu geposted wurden!
	foreach my $key (keys(%FORM)) { $SAVE{$key} = $FORM{$key}; }
	cart_get_formvars("feb");  ## Variablen aus letzten Feedbackformular

	foreach my $key (keys(%SAVE)) { $FORM{$key} = $SAVE{$key}; }
	## falls Input "continueform" vorhanden folgen noch weiter Seiten
	if ($f_nextpgid{$f} < 1300000000) {
		if ($f_atype{$f}) {do_action($f_atype{$f},$f_atempl{$f});} # do_action vor Account data
		send_account_data($f_cust_mtempl{$f},$FORM{$pf_eMail},$f_mail_subj{$f});
		send_account_data($f_merch_mtempl{$f},($h_formemail || $h_email),$f_mail_subj{$f},$FORM{$pf_eMail});
	} else {
		cart_form("_feb", 1); ##Daten in WK eintragen
	}
	show($f_nextpgid{$f});
}

# Feedbackformular mit Bedingung
sub udc_cond_feedback {
	if ($FORM{'UDCCOND'} > 0) { # wenn nicht 0
		do_feedback(10);
	} else {
		do_feedback(0);
	}
}

# Nimmt Daten aus externen Auktionen entgegen
sub udc_auction_data {
#	plog("udc_auction_data\n");
	# Kunde Registrieren
	my %SAVE;
	
	## Nur diejenigen FORM Vars wiederherstellen, die nicht neu geposted wurden!
	foreach my $key (keys(%FORM)) { $SAVE{$key} = $FORM{$key}; }
	cart_get_formvars("feb");  # Variablen aus Feedbackformular
	foreach my $key (keys(%SAVE)) { $FORM{$key} = $SAVE{$key}; }
	autopw();
	# ist email Adr ok
    if ( length($FORM{$pf_eMail}) ) {
		if ( !CheckEmail( $FORM{$pf_eMail} ) ) {
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},0);
		}
	}
	## Login ist email, falls nicht schon vorbelegt
	if (!defined($FORM{$pf_user})) {$FORM{$pf_user} = $FORM{$pf_eMail};} 
	$userid = $FORM{$pf_user};
	# Eintrag in der DB ?
	if (readUser($FORM{$pf_user})) {
		## Falls schon vorhanden: In DB hinterlegtes Password in FORM-Daten schreiben
		## Grund: In Mail wird ecd_-Link mit $FORM{pass} gebildet!
		$FORM{pass} = $u_passwd[0];
	}
	if ($#u_name < 0) { # neuer User
		register_new_user();
	} else {
		## Bei weiteren Bestellungen auch wieder Mails schicken
		##$FORM{$pf_Kundennr} = $kdnr;
		send_account_data($f_cust_mtempl{'0'},$FORM{$pf_eMail},$f_mail_subj{0});
		send_account_data($f_merch_mtempl{'0'},($h_formemail || $h_email),$f_mail_subj{0},$FORM{$pf_eMail});
	}
	readUser($FORM{$pf_user});
	cart_user(0);
	myplacecart(1); # keine Seite generieren
	cart_haendler(9990001); ## Händerlid für externe Auktionen
	undef $cart_prod_count; ## Neu Einlesen des WK erzwingen
	show($f_nextpgid{0});
}

# Stellt den Warenkorb dar
sub udc_show_cart {
#	plog("udc_show_cart\n");

	updateUser();

	#user aus DB lesen, Voraussetzung userid ist eindeutig
	readUser($userid);

	#neu eintragen
	cart_user(0);

    # LKZ oder LLKZ muss mit Zonenbezeichnung übereinstimmen
	# Lieferzone setzen
	my $myzone;
	if (length($FORM{'LLKZ'}) &&  length($FORM{LNAME}) &&  length($FORM{LORT})) {
		$myzone = $FORM{'LLKZ'};
	}
	else {
		$myzone = $my_LKZ;
	}
	if (length($FORM{'zone'})) {	
		$myzone = $FORM{'zone'};
	}
#	plog "ZONE: $myzone\n";
	
	
	
	foreach my $k (keys(%LZ)){
		if ($LZ{$k}[0] eq $myzone) {
			cart_zone($k);
			last;
		}
	}


	readCatalog("","",2); # Vorbereitung für myshowcart
	buildProduktArray();  # ""
	
	my $i;
	foreach my $p (@ppagenr) {
	if ($p == $f_nextpgid{0}) {$foundp=1; last;} ++$i;}
	
	myshowcart("$catalog_home/$template[$i]");
}


##########################################
# versendet Mails
sub mysmail {
	if ($rawkey != int("!LICENSEKEY2!")) {
		&syserr("735 Operation not allowed.<br>Notification has been sent to webmaster.\n");
		return;
	}
	require "Ibocart.pm";
	head();

	my @usernames = ($pf_Anrede,$pf_Vorname,$pf_Name,$pf_Firma,$pf_Strasse,$pf_PLZ,$pf_Ort,$pf_eMail,
	$pf_Telefon,$pf_Fax,$pf_LKZ,$pf_user,$pf_pass,$pf_myrabatt,$pf_hid,$pf_mycatalog,$pf_Kundennr,
	"preisfaktor");

	push(@usernames,@extusername);

#	print "D, $FORM{'subject'}<br>\n";
#	print "D, $FORM{'from'}<br> \n";
#	print "D, $FORM{'recipients'}<br> \n";
#	print "D, $FORM{'type'}<br> \n";
#	print "D, $RAWF{'body'}<br> \n";

	my $bodytempl = $RAWF{'body'};
	$bodytempl =~ s/%([a-fA-F0-9][a-fA-F0-9])/pack("C",hex($1))/eg;
	$bodytempl =~ tr/+/ /; ## '+' nach ' ' 


	if ($FORM{'type'} =~ /htm/) {
		$bodytempl ="MIME-Version: 1.0\nContent-Type: text/html;\n\n" . $bodytempl;
	}
	@rlist = split(";",$FORM{'recipients'});

	foreach my $kdnr (@rlist) {
		sleep(1);
		my $body = $bodytempl;
		if(&readUser("","",$kdnr)) {
			print("- $kdnr $u_email[0]<br>                                                       \n"); 

			my %userdata = ();

			$userdata{$usernames[0]} =$u_anrede[0];
			$userdata{$usernames[1]} =$u_vorname[0];
			$userdata{$usernames[2]} =$u_name[0];
			$userdata{$usernames[3]} =$u_firma[0];
			$userdata{$usernames[4]} =$u_ort[0];
			$userdata{$usernames[5]} =$u_PLZ[0];
			$userdata{$usernames[6]} =$u_strasse[0];
			$userdata{$usernames[7]} =$u_email[0];
			$userdata{$usernames[8]} =$u_tel[0];
			$userdata{$usernames[9]} =$u_fax[0];
			$userdata{$usernames[10]} =$u_LKZ[0];
			$userdata{$usernames[11]} =$u_login[0];
			$userdata{$usernames[12]} =$u_passwd[0];
			$userdata{$usernames[13]} =$u_rabatt[0];
			$userdata{$usernames[14]} =$u_haendlerid[0];
			$userdata{$usernames[15]} =$u_subcatid[0];
			$userdata{$usernames[16]} =$u_kundennr[0];
			$userdata{$usernames[17]} =$u_pfaktor[0];
			foreach my $i (@extusername) {
				$userdata{$i} = $i[0];
			}
			
			foreach my $name (@usernames) {
#				print "$name $userdata{$name}<br>---<br>\n";
				$body =~ s/__$name\__/$userdata{$name}/g ;
			}
#			print "D, $body<br> \n";
			if (CheckEmail($u_email[0])) {
				mailto($u_email[0],$FORM{'from'},$body,$FORM{'subject'},$FORM{'from'});
			}

		} else {
			print("*** not found $kdnr ***<br>\n"); 
		}
	}
	my $k  =  $#rlist + 1;
	print "Anzahl Mails: $k versandt<br>fertig.<br>\n";
	print("</body></html>");
}

## prüft, ob das benutzedef. Feld $flag > 0 ist
sub get_user_flag {
	my $flag = $_[0];
	foreach my $name (@extusername) {
		if ($name eq $flag) {
			if ($$name[0]) {
			  return 1;
			}
		}
	}
	return 0;
}

sub restore_cart_data {
	my $userid = $_[0];
	my $key    = $_[1];

	require Ibodata;

	my @content=();

	## In Usrdyn alte Session Id überprüfen
	my $oldkey = int(readUsrDyn($userid));
	if (($oldkey) && ($oldkey != $key)) {

		## alten WK lesen 
		my $cart="$temp_cart_dir/$oldkey.old";

		my @clines;
 		## Benutzer hat sich abgemeldet oder Session ist ausgelaufen
	 	if (!stat($cart)) { ## zuerst mit .old Datei
	 		$cart="$temp_cart_dir/$oldkey"; ## für Benutzer, die den Shop verlassen haben
		} 		

		open(CART, "<$cart"); 
		@clines = <CART>; close CART;

		if ($#clines == -1) { ## kein Warenkorb
			goto ende;
		}
		
		my $collbs;
		foreach my $ex (@extitemname) {
			if ($ex eq "LBSAUTO") { ## Lagerstand 
			$collbs = $ex; }
		}
		my $scollbs;
		foreach my $ex (@extsitemname) {
			if ($ex eq "LBSAUTO") { ## Lagerstand Variante
			$scollbs = $ex; }
		}

		foreach my $line (@clines) {
		   my @token = split( /$FD/o, $line);
		   if ($token[0] eq "ord0") { 
				if (!($token[1] =~ /^$KZGS/)) { ##keine Gutscheine 
					# nur wenn Artikelnr vorhanden und Lagbestand (wenn LBSAUTO definiert)
					if (length(is_item_valid($token[1],$collbs,$scollbs))) {
						push(@content,$line);
					}
				}
		   }
		}
	}
ende:
	## neue SessionId in Usrdyn eintragen
	setUsrDyn($userid,$key,$oldkey); 

#	plog "kkkkkkkk|@content\n"
	return @content;
}

sub do_action {
	my $atype = $_[0];
	my $atempl = $_[1];
	require "Ibosicom.pm";
	if ($atype == 1) { ## AT_SILENTORDER
		mypostorder($atempl,0,$atype);
	}
	if ($atype == 2) { ## AT_MESSAGE
		mypostorder($atempl,1,$atype); ## keine Bestellemails
	}
	if ($atype == 3) { ## AT_MODIFY_CUSTOMER
        mypostorder($atempl,1,$atype); ## keine Mails
	}
	if ($atype == 4) { ## AT_CREATE_CUSTOMER
        mypostorder($atempl,1,$atype); ## keine Mails
	}
}

return 1;
