sub udcmain {
	my $pgid    = $_[0];
	my $found;
	my $cmd;
	require "Ibocart.pm"; 
	require "Ibodata.pm"; 
	$cmd = get_udform($pgid);
    if (length($cmd)) {
		  check_required();
		  &$cmd($pgid,$key,$prod);  ##$prod = globale Itemid in Detailseiten
	} else { 
		ack_sys_err("udc not found: $pgid\n");
	}
}

sub get_udform {
	my $pgid = $_[0];

	my $sqlstr = qq{SELECT TYPE, PGID, MAIL_SUBJ, MERCH_MTEMPL, CUST_MTEMPL, NEXTPGID ,UDC 
	FROM $t_udform WHERE PGID = $pgid };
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
		$f_udc{$token[0]}= $token[6];
#	    plog "0: $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|\n";
	}
	if ($found) {return $f_udc{0};} ## gefunden
	else  {return 0;}
}


# err_message wird ins split_post_data gesetzt
sub check_required {
	my $mlinemsg;
	if ($#err_message >= 0) { 
		plog "E,$log1\n"; ## log abschliessen
		foreach $e (@err_message) {
		   $mlinemsg .= "<P>$e</P>\n";
		}
		message("$mlinemsg",$RES{"$lng-TEXT001"},$pimage[$PGIDS_PAGEINDEX{8}]);
	}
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
		message($RES{"$lng-TEXT403"},$RES{"$lng-TEXT401"},$pimage[$PGIDS_PAGEINDEX{8}]);
	}
    if ( (length($FORM{$pf_pass}) < 4) || (length($FORM{$pf_user}) < 1) ) {
		message($RES{"$lng-TEXT402"},$RES{"$lng-TEXT401"},$pimage[$PGIDS_PAGEINDEX{8}]);
	}
	# ist email Adr ok
    if ( length($FORM{$pf_eMail}) ) {
		if ( !CheckEmail( $FORM{$pf_eMail} ) ) {
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},$pimage[$PGIDS_PAGEINDEX{8}]);
		}
	}
	if ($FORM{$pf_user} =~ /\s/) {
		message($RES{"$lng-TEXT412"},$RES{"$lng-TEXT410"},$pimage[$PGIDS_PAGEINDEX{8}]);
	}
	# Eintrag in der DB ?
	readUser($FORM{$pf_user});
	if ($#u_name >= 0) {
		message($RES{"$lng-TEXT411"},$RES{"$lng-TEXT410"},$pimage[$PGIDS_PAGEINDEX{8}]);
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
	cart_get_formvars("npw");
	register_new_user();
	if (dologin() == 1) {show($f_nextpgid{0});}
	else {show(2);} # Login misslungen
}

# in Datenbank eintragen
sub writeUser {
	my $subc   = &get_subcat(); ## subkatalog
    my $t = $acttime;
	my $extusername_qry;
	
## DefaultKunde feststellen in $h_defaultuser
	readHaendler($h_id);
	readUser("","",$h_defaultuser);
	my ($pfaktor,$rabatt);
	$rabatt = $u_rabatt[0] || 0;
	$pfaktor = $u_pfaktor[0] || 1; 
	$subc = $u_subcatid[0] || $subc;
	
	my $usqlstr;
	foreach $i (@extusername) {
		if (defined $FORM{$i}) {
			$usqlstr .= ",'" . $FORM{$i} . "'";
			$extusername_qry .= ",$i";
		 } else { ## Werte vom Defaultuser
			$usqlstr .= ",'" . $$i[0] . "'";
			$extusername_qry .= ",$i";		 
		 }
	}
	my $max;
## Neue Kundennr = max + 1;
	if ("ACCESS" eq "MySQL") {
		my $sqlstr = qq[LOCK TABLES $t_usr WRITE];
		$sth=$dbh->prepare($sqlstr);
		$rv = $sth->execute();
## Implizite Typenwandlung durch + 0 : Trick um INT zu erhalten
		$sqlstr = qq[SELECT MAX(KUNDENNR + 0) FROM $t_usr];
		$sth=$dbh->prepare($sqlstr);
		$rv = $sth->execute();
		@token = $sth->fetchrow_array();
	    $max = $token[0] + 1;
	}
	else { ## für andere DB's ist es die SessionNr
		$max = $key;
	}
	if ($max < "10000.000000") { $max = "10000.000000";}
	$sqlstr = qq[INSERT INTO $t_usr (ANREDE,VORNAME,NAME,FIRMA,STRASSE,PLZ,ORT,EMAIL,
			  TEL,FAX,LKZ,PFAKTOR,RABATT,LOGIN,PASSWORD,HAENDLERID,SUBC,KUNDENNR,MODITIME
			  $extusername_qry)
	VALUES ('$FORM{$pf_Anrede}','$FORM{$pf_Vorname}','$FORM{$pf_Name}','$FORM{$pf_Firma}',
	   '$FORM{$pf_Strasse}','$FORM{$pf_PLZ}','$FORM{$pf_Ort}','$FORM{$pf_eMail}',
	   '$FORM{$pf_Telefon}','$FORM{$pf_Fax}','$FORM{$pf_LKZ}','$pfaktor','$rabatt',
	   '$FORM{$pf_user}','$FORM{$pf_pass}','$h_id',$subc,'$max',$t $usqlstr)];

	$sth=$dbh->prepare($sqlstr);
#	plog "1 $sqlstr \n";
	$sth->{'ChopBlanks'} =1;
	$rv = $sth->execute();

	if ("ACCESS" eq "MySQL") {
		$sqlstr = qq[UNLOCK TABLES];
		$sth=$dbh->prepare($sqlstr);
		$rv = $sth->execute();
	}
	return $max;
}

# in Datenbank eintragen
sub updateUser {
	my $subc   = &get_subcat(); ## subkatalog
    my $t = time();
	my $usqlstr;

	foreach $i (@extusername) {
		if (defined $FORM{$i}) {
			$usqlstr .= "$i = '" . trans3($FORM{$i}) . "',"; }
	}

	if (length($FORM{$pf_Anrede})) {
		$usqlstr .= "ANREDE  ='" . trans3($FORM{$pf_Anrede}) . "',";
	}
	if (length($FORM{$pf_Vorname})) {
		$usqlstr .= "VORNAME  ='" . trans3($FORM{$pf_Vorname}) . "',";
	}
	if (length($FORM{$pf_Name})) {
		$usqlstr .= "NAME  ='" . trans3($FORM{$pf_Name}) . "',";
	}
	if (length($FORM{$pf_Firma})) {
		$usqlstr .= "FIRMA  ='" . trans3($FORM{$pf_Firma}) . "',";
	}
	if (length($FORM{$pf_Strasse})) {
		$usqlstr .= "STRASSE  ='" . trans3($FORM{$pf_Strasse}) . "',";
	}
	if (length($FORM{$pf_LKZ})) {
		$usqlstr .= "LKZ  ='" . trans3($FORM{$pf_LKZ}) . "',";
	}
	if (length($FORM{$pf_PLZ})) {
		$usqlstr .= "PLZ  ='" . trans3($FORM{$pf_PLZ}) . "',";
	}
	if (length($FORM{$pf_Ort})) {
		$usqlstr .= "ORT  ='" . trans3($FORM{$pf_Ort}) . "',";
	}
	if (length($FORM{$pf_eMail})) {
		$usqlstr .= "EMAIL  ='" . trans3($FORM{$pf_eMail}) . "',";
	}
	if (length($FORM{$pf_Telefon})) {
		$usqlstr .= "TEL ='" . trans3($FORM{$pf_Telefon}) . "',";
	}
	if (length($FORM{$pf_Fax})) {
		$usqlstr .= "FAX  ='" . trans3($FORM{$pf_Fax}) . "',";
	}
	if (length($FORM{$pf_pass})) {
		$usqlstr .= "PASSWORD  ='" . trans3($FORM{$pf_pass}) . "',";
	}
	my $sqlstr  = "UPDATE $t_usr SET\
		$usqlstr\
		MODITIME = $t WHERE LOGIN='$userid'";
	$sth=$dbh->prepare($sqlstr); 
	plog "1:updateUser $sqlstr \n";
	$sth->{'ChopBlanks'} =1;
	$rv = $sth->execute();
}
 
sub send_account_data {
	
	my $file = $_[0];
	my $to   = $_[1];
	my $subj = $_[2];
	my $from = $_[3];
	@alines =();

	if (length($file) < 3) {return 0;} ## keine Vorlage

	$file = $catalog_home .  "/" . $file;

	
#	plog "xxxxx: $h_formemail, $file, $to, $subj";

	if ( $file =~ /\.htm?/i)  { ##html-mail
		$gm_alines_html = 1;
	    push(@alines,"MIME-Version: 1.0\nContent-Type: text/html;\n\n");
		myshowcart($file,'','',"alines");
	} else {
		$gm_alines_html = 0;
		push(@alines,"\n"); ## Nach Subject eine Leerzeile
		open(M_ACK, "<$file") 
				||  &ack_sys_err("no mail template '$file' found"); 
		while (<M_ACK>) { 
			push(@alines,$_);
		}
		close M_ACK;
	}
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
	foreach $ln (@alines) {
		$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,$gm_alines_html,$h_url,$h_impressum);
		$mailtext .= $ln;
	}
	if (!length($from)) {$from = $h_emailreply;} 
	mailto($to,$from,$mailtext,$subj,$h_emailreply);
}

# finde user aufgrund der Mailadresse.
sub udc_pwlost {
	readUser("",$FORM{$pf_eMail});
	if ($#u_name >= 0) { ## gefunden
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
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},$pimage[$PGIDS_PAGEINDEX{8}]);
		}
	}
	# für Log Ausgabe
	my $subc   = &get_subcat(); ## subkatalog

	if (length($FORM{$pf_pass})) {
	    if ($FORM{$pf_pass} ne $FORM{$pf_pass2}) {
			message($RES{"$lng-TEXT403"},$RES{"$lng-TEXT401"},$pimage[$PGIDS_PAGEINDEX{8}]);
		}
	    if (length($FORM{$pf_pass}) < 4) {
			message($RES{"$lng-TEXT402"},$RES{"$lng-TEXT401"},$pimage[$PGIDS_PAGEINDEX{8}]);
		}
	}

	updateUser();

	#user aus DB lesen, Voraussetzung userid ist eindeutig
	readUser($userid);

	#neu eintragen
	cart_user(0);

	## Update Kommando, Leere Felder werden in SP ignoriert
	my $log1 = "$args[1],$host,$acttime,$browser,$FORM{$pf_Anrede},$FORM{$pf_Vorname},$FORM{$pf_Name},$FORM{$pf_Firma},"
	. "$FORM{$pf_Strasse},$FORM{$pf_PLZ},$FORM{$pf_Ort},$FORM{$pf_eMail},"
	. "$FORM{$pf_Telefon},$FORM{$pf_Fax},,$FORM{$pf_LKZ},"
	. "$FORM{$pf_user},$FORM{$pf_pass},$h_id,$subc,$my_kundennr,,";
	foreach $i (@extusername) { ## benutzerdefinierte Felder
		$log1 .= ",$FORM{$i}";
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

 	send_account_data($f_cust_mtempl{'0'},$FORM{$pf_eMail},$f_mail_subj{0});
	send_account_data($f_merch_mtempl{'0'},($h_formemail || $h_email),$f_mail_subj{0},$FORM{$pf_eMail});

	show($f_nextpgid{0});
}

sub udc_recommend {
	my $pgid   = $_[0];
	my $key     = $_[1];
	##mail an Freund
	##
	## $prod ist schon für showd gesetzt und enthält die ItemId
	send_recommend_mail($f_merch_mtempl{'0'},$FORM{'femail'},$FORM{'myemail'},$f_mail_subj{0});
	show($f_nextpgid{0});
}


sub send_recommend_mail {
	my $file = $catalog_home .  "/" . $_[0];
	my $to   = $_[1];
	my $from = $_[2];
	my $subj = $_[3];

	@alines =();

    push(@alines,"MIME-Version: 1.0\nContent-Type: text/html;\n\n");
	showd('','','',$prod,$file,"alines");
	my ($mailtext,$ln);
	foreach $ln (@alines) {
		$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,1,$h_url,$h_impressum);
		$mailtext .= $ln;
	}
	mailto($to,$from,$mailtext,$subj,$h_emailreply);
}


sub udc_newuser_autopw {
	autopw();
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
	register_new_user();
	show($f_nextpgid{0});
}

sub autopw {
    if ( !length($FORM{$pf_eMail}) ) {
		if ( !CheckEmail( $FORM{$pf_eMail} ) ) {
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},$pimage[$PGIDS_PAGEINDEX{8}]);
		}
	}
	# Eintrag in der DB ?
	readUser($FORM{$pf_user});
	if ($#u_name >= 0) {
		message($RES{"$lng-TEXT411"},$RES{"$lng-TEXT410"},$pimage[$PGIDS_PAGEINDEX{8}]);
		## Fehlerseite anzeigen
	}
	if ($FORM{$pf_user} =~ /\s/) {
		message($RES{"$lng-TEXT411"},$RES{"$lng-TEXT410"},$pimage[$PGIDS_PAGEINDEX{8}]);
	}

	## pw generieren
	for(my $i=0; $i < length($key); ++$i) { $c = substr($key,$i,1); $pass1 += ord($c) + 13;}	
	for($i=0; $i < length($name); ++$i) { $c = substr($name,$i,1); $pass2 += ord($c) + 17;}	
    $FORM{$pf_pass} = (($pass1*$pass2) % 89999) + 11111; ##pw als pseudo-eingabe eíntragen
}

sub register_new_user {
	# ist email Adr ok
    if ( length($FORM{$pf_eMail}) ) {
		if ( !CheckEmail( $FORM{$pf_eMail} ) ) {
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},$pimage[$PGIDS_PAGEINDEX{8}]);
		}
	}


	# für Log Ausgabe
	my $subc   = &get_subcat(); ## subkatalog

	my $kdnr = writeUser();


	my $log1 = "$args[1],$host,$acttime,$browser,$FORM{$pf_Anrede},$FORM{$pf_Vorname},$FORM{$pf_Name},$FORM{$pf_Firma},"
	. "$FORM{$pf_Strasse},$FORM{$pf_PLZ},$FORM{$pf_Ort},$FORM{$pf_eMail},"
	. "$FORM{$pf_Telefon},$FORM{$pf_Fax},$FORM{$pf_zahlung},$FORM{$pf_LKZ},"
	. "$FORM{$pf_user},$FORM{$pf_pass},$h_id,$subc,$kdnr";
	if ( $FORM{$pf_zahlung} eq "Bankeinzug") {
		$log1 .= ",$FORM{$pf_Konto},$FORM{$pf_BLZ}";
	} elsif ($FORM{$pf_zahlung} eq "KKarte") {
		$log1 .= ",$FORM{$pf_KNr},$FORM{$pf_KGesellschaft} $FORM{$pf_GMonat}/$FORM{$pf_GJahr}";
	} else {
		$log1 .= ",--  ,--";
	}
	foreach $i (@extusername) { ## benutzerdefinierte Felder
		$log1 .= ",$FORM{$i}";
	}
	plog "J,",$log1,"\n";

	send_account_data($f_cust_mtempl{'0'},$FORM{$pf_eMail},$f_mail_subj{0});
	send_account_data($f_merch_mtempl{'0'},($h_formemail || $h_email),$f_mail_subj{0},$FORM{$pf_eMail});
}


# Feedbackformular
sub udc_feedback {
	## falls Input "continueform" vorhanden folgen noch weiter Seiten
	if ($f_nextpgid{0} < 1300000000) {
		cart_get_formvars("feb"); 	#Daten aus WK lesen
		send_account_data($f_cust_mtempl{'0'},$FORM{$pf_eMail},$f_mail_subj{0});
		send_account_data($f_merch_mtempl{'0'},($h_formemail || $h_email),$f_mail_subj{0},$FORM{$pf_eMail});
	} else {
		cart_form("_feb"); #Daten in WK eintragen
	}
	show($f_nextpgid{0});
}



##########################################
# versendet Mails
sub mysmail {
	if ($key != int("63930")) {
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

	my $x = $RAWF{'body'};
	$x =~ s/%([a-fA-F0-9][a-fA-F0-9])/pack("C",hex($1))/eg;
	$x =~ tr/+/ /; ## '+' nach ' ' 


	if ($FORM{'type'} =~ /htm/) {
		$x ="MIME-Version: 1.0\nContent-Type: text/html;\n\n" . $x;
	}
	@rlist = split(";",$FORM{'recipients'});

	require "Ibodata.pm";
	foreach my $kdnr (@rlist) {
		sleep(1);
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
#				print "$name $userdata{$name}<br>";
				$x =~ s/__$name\__/$userdata{$name}/g ;
			}

			mailto($u_email[0],$FORM{'from'},$x,$FORM{'subject'},$FORM{'from'});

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
	my $oldkey = readUsrDyn($userid);
	if (($oldkey) && ($oldkey != $key)) {

		## alten WK lesen 
		my @clines;

		my $cart="$temp_cart_dir/$oldkey";
		open(CART, "<$cart"); 
		@clines = <CART>; close CART;

		if ($#clines == -1) { ## kein Warenkorb
			return '';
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
				# nur wenn Artikelnr vorhanden und Lagbestand (wenn LBSAUTO definiert)
				if (length(is_item_valid($token[1],$collbs,$scollbs))) {
					push(@content,$line);
				}
		   }
		}
	}
	## neue SessionId in Usrdyn eintragen
	setUsrDyn($userid,$key,$oldkey); 

#	plog "kkkkkkkk|@content\n"
	return @content;
}


return 1;
