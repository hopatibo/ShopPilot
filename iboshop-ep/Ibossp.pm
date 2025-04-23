#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
#! 
#! Copyright (c)  2000-2024 by IBO Internet Software, All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany

package ssp;

require Ibodata;

$undefined = "undefined";
$noinc	   = "noinc";
$xxpath  = $main::xxpath;
$xxspath  = "$main::sec_script_home/!IBOSHOP!"; ## SSL
$xxsession = $main::key; # wird auch in GetNewKey() gesetzt
$liveview = $main::liveview;
$catalog_home = $main::catalog_home;
$catalog_abs = $main::catalog_abs;
$sec_catalog_abs = $main::sec_catalog_abs;
# Fest auf INT setzen, da dies so vom User erwartet wird und sonst uU zu Problemen fuehren koennte
$pgid = int($main::pgid);
$host = $main::host;
$nocart = '!KEINWARENKORB!'; ## Option: Warenkorb nicht anzeigen wenn etwas hineingelegt wird
$tagend = $main::tagend;
$dbvend = "!DBVEND!"; ##  "ACCESS", "MySQL", "SQLSRV", "ACCE97", "MariaDB"
$KZGS = "!KZGS!";  ##Kennzeichen Gutschein (Gift Voucher)


!SSPURLINFO!

sub get_shop_base_url {
	my $url;
	if (%h_sdirurl) {
		my $hid = get_var_merch('hid'); 
		return $h_sdirurl{$hid};
	}
}


# Variable eines Artikles von der Artikleseite lesen
# Parameter: Name, Index
sub get_var_article {
	my $i = $_[1];
	my $n = 'main::' . $_[0]; 
	#benutzerdefinierte Var + ausgewählte Standard
	if (exists $$n[$i]) {return $$n[$i];}
	return $undefined;
} 

# Variable eines Varianten-Artikles von der Artikleseite lesen
# Parameter: Name, Index
sub get_var_varticle {
	my $i = $_[1];
	my $n = 'main::' . $_[0];
	#benutzerdefinierte Var + ausgewählte Standard
#	main::plog(";;;;;$main::sitem_id[$i]\n");
	if (exists 	$$n[$main::sitem_id[$i]] ) {
	   return $$n[$main::sitem_id[$i]];
	} elsif ( $n eq "main::id" ) { # Artikelnummer
	   return $main::itemid[$main::sitem_id[$i]];
	}
	return $undefined;
} 

# Variable einer Seite lesen
# ppagenr = Seitennummer
# parent_pagenr = Elternseite
# pdescription = Bescreibung
# template = Vorlage
# pimage = Bild
# ptitle = Titel
# picon = Icon
sub get_var_page {
	my $i = $_[1]; ## Seitennummer
	my $n = 'main::' . $_[0];
	my $nud = 'main::pg_' . $_[0]; ## benutzerdefiniert
	$i = $main::PGIDS_PAGEINDEX{$i}; ## index der Seite
#	main::plog "D,$i|$n|$$n[$i]\n";
#	main::plog "D,$i|$nud|$$nud[$i]\n";
	#benutzerdefinierte Var + ausgewählte Standard
	if (exists $$n[$i]) {return $$n[$i];}
	if (exists $$nud[$i]) {return $$nud[$i];}
	return $undefined;
} 

# Vorhandene Unterseiten zu einer Seitennummer uebergeben
sub get_subpages {
	my $pagenr = $_[0]; ## Nummer der Vaterseite
    my $k = 0;
    my $i = 0;
    my @subpages;

    foreach $ppagenr (@main::parent_pagenr) {
      if (($pagenr == $ppagenr)  ) {
        my $subpage = $main::ppagenr[$k];
##        main::plog "D,---$subpage---\n";
        push(@subpages,$subpage);$i++;
      }
      $k++;
    }

	if ($i) {return @subpages;}
	return $undefined;
} 

sub get_var_list {
	my $name = shift; ## Name der Liste
	return $main::LIDS_DESC{$name};
}

# Anzahl Positionen im Warenkorb
sub get_cart_items {
	return $#main::cprice;
}

# Anzahl Positionen oder Anzahl Artikel im Warenkorb
sub get_wkanzahl {
	return main::get_cart();
}

# Warenwertsumme (nur im WK)
sub get_cart_wkprodsum {
	return $main::zwischensumme;
}

# Warenwertsumme überall abrufbar
sub get_wkprodsum {
	return &main::get_wkprodsum();
}

# Endbetrag
sub get_wktotalsum {
	return &main::get_wktotalsum();
}

# Endbetrag Netto
sub get_cart_wktotalsum_netto {
	return $main::cp_sumto_netto;
}

# Versandbetrag 
sub get_cart_versand {
	return $main::versandbetrag;
}

# Zahlungskosten 
sub get_cart_zahlartbetrag	 {
	return $main::zahlkosten;
}

# normaler Summen Rabatt 
sub get_cart_rabatt {
	return $main::rabattbetrag;
}

# normaler Summen Rabattsatz 
sub get_cart_rabatt_satz {
	return $main::h_RabattSatz;
}

# Kunden Rabattbetrag
sub get_cart_myrabatt {
	return $main::myrabattbetrag;
}

# Kunden Rabattsatz 
sub get_cart_myrabatt_satz {
	return $main::my_rabatt;
}

# Mindermengenzuschlag 
sub get_cart_minder {
	return $main::minderbetrag;
}

# Alle Zahlarten des Händlers
# Parameter ist der index, Rückgabe undefined, wenn kein Zahlart mehr vorhanden
sub get_merch_zahlart {
	my $c = $_[0];
	if (!$flag_alreadyread) {
		main::readZahlungssysteme();
		$flag_alreadyread = 1;
	}
	if ($c <= $#main::zahlungstext) {
			return ($main::zahlungssystemid[$c],$main::zahlungstext[$c]); 
	} 
	return ($undefined,$undefined);
}

# gibt eine Array mit den Zonenbezeichnungen für alle Länder zurück
# oder falls Parameter $full > 0 ein Array von Arrays
# Zugriff auf Anzeigtext z.B. $zones[13]->[1] 
sub get_all_zones {
	my $full = $_[0];
	my @zname;
	foreach my $k (sort { $a - $b } (keys(%main::LZ)))
	{
		my $zone;
		if (!$full) {
			$zone = $main::LZ{$k}[0];
		} else {
			$zone = $main::LZ{$k};
		}
		if (length($zone)) {
			push(@zname,$zone);
		}  
	}
	return (@zname);
}

# liefert eine Referenz auf das vollständige Hash-Array
sub get_zones_hash {
	return \%main::LZ;
}


# Aktuelle Zahlrat ID und Zahlarttext
sub get_cart_zahlart {
	for (my $c = 1; $c <= $#main::zahlungstext; ++$c) { ## 0 ist keine Zahlungsart ausgewählt
		if ($main::gzahlungsart_selected == $main::zahlungssystemid[$c]) {
			return ($main::zahlungssystemid[$c],$main::zahlungstext[$c]); 
		 }
	} 
	return ($undefined,$undefined);
}

# Aktuelle Zonen ID und Zonentext
sub get_cart_zone {
	if (exists $main::LZ{$main::gzone_selected}[0]) {
		return ($main::gzone_selected,$main::LZ{$main::gzone_selected}[0]);
	} 
	return ($undefined,$undefined);
}


# Variable eines eingeloggten Benutzers lesen
sub get_var_user {
	my $n = $_[0]; 
	if (exists $main::my_ivalue{$n}) {return $main::my_ivalue{$n};}
	elsif (defined ${"main::my_$n"}) {return ${"main::my_$n"};}
	else {return $undefined;}
}

# Variable aus dem Warenkorb lesen
sub get_var_cart {
	my $n = $_[0]; 
	my $i = $_[1];
	my $qn;
	#benutzerdefinierte Var + ausgewählte Standard
	if ($n eq 'preis') {$qn = "main::cprice";}
	elsif ($n eq 'ustsatz')  {$qn = "main::custsatz";}
	elsif ($n eq 'produkt')  {$qn = "main::cdesc";}
	elsif ($n eq 'hprodukt') {$qn = "main::chdesc";}
	elsif ($n eq 'anzahl')   {$qn = "main::product_cnt";}
	elsif ($n eq 'image')   {$qn = "main::cimage";}
	elsif ($n eq 'id') {$qn = "main::product_id";}
	elsif ($n eq 'rawid') {$qn = "main::raw_product_id";}
	elsif ($n eq 'hitid') {$qn = "main::chitid";}
	else { $qn = 'main::c' . $n;}
	if (exists $$qn[$i]) {return $$qn[$i];}
	else { $qn = 'main::cex' . $n;}
	if (exists $$qn[$i]) {return $$qn[$i];}
	else { $qn = 'main::ccartident_' . $n;}
	if (exists $$qn[$i]) {return $$qn[$i];}
	else {return $undefined;}
}


# Variable im Warenkorb schreiben
# nur benutzerdefinierte 
sub set_var_cart {
	my $n = $_[0]; # Name
	my $i = $_[1]; # Index
	my $v = $_[2]; # Value
	
	my $cart="$main::temp_cart_dir/$main::key";
	openCart("<", $cart); 
	my @clines = <CART>;
	closeCart();

	my $poscount = 0;
	my $linecount = 0;
	my $FD = $main::FD;
	my $found;
	foreach my $line (@clines) {
		if  ($line =~ /^ord0/) {# Bestellung
			if ($poscount == $i) { # richtige Zeile
				my @token = split( /$FD/o, $line);
				my $t = 4; 			
				foreach my $name (@main::extorderposname) {
					if ($name eq $n) {
						$token[$t] = $v;
						$clines[$linecount] = join($FD,@token);
						#neuen Wert direkt verfügbar machen
						@{"main::ccartident_$name"}[$poscount] = $v; 
						$found = 1;
					}
					last if ($found);
					++$t;
				}     
			}
			++$poscount;
		}
		last if ($found);
		++$linecount;	
	}
	$linecount=0;

	## update cart
	main::openCart(">", $cart) 
		||  main::syserr("1168 $cart doesn't exist and I can`t create it $!\n"); 
	foreach my $line (@clines) {
 		   print CART "$line";
 		   ++$linecount;
	}
	main::closeCart();
}






# Variablen des Händlers
sub get_var_merch {
	my $n = $_[0]; 
	#ausgewählte Standardvariablen
	if    ($n eq 'hid')          {$n = $main::h_id;}
	elsif ($n eq 'hname')        {$n = $main::h_name;}
	elsif ($n eq 'hlogo')        {$n = $main::h_logo;}
	elsif ($n eq 'hzusatz')      {$n = $main::h_zusatz;}
	elsif ($n eq 'hurl')         {$n = $main::h_url;}
	elsif ($n eq 'himpressum')   {$n = $main::h_impressum;}
	elsif ($n eq 'hemail')		 {$n = $main::h_email;}
	elsif ($n eq 'subcatid')	 {$n = $main::h_subcatid;}
	elsif ($n eq 'ust_netto_preise') {$n = $main::h_ust_netto_preise;}
	else  {
        # Benutzerdef. Felder
        my $bFound = 0;
        foreach my $field (@main::extmerchname) {
            if ($field eq $n) {
                $bFound = 1;
                my $varname = "main::h_$n";
                $n = $$varname;
            }
        }
        
        if (!$bFound) { return $undefined; }
    }
	return $n;
}

sub do_embedded {
	my $cmd=$_[0];		 ## Kommando
	my $templ  = $_[1];  ## Template
	my $arg1   = $_[2];  ## Artikelnr/Suchstring/Seitennummer

	my	$offset = $main::prod;  ## für WeitereSeiten zwischenspeichern
	@main::out=();      ## Ausgabe
	save_globals();
	
	if ($cmd eq 'showwk') {
		main::showcartssp("$main::catalog_home/$templ",'','',"main::out",0,1);
	}
	if ($cmd eq 'showd') {
		main::showd("","","",$arg1,"$main::catalog_home/$templ","main::out");
	}
	if ($cmd eq 'show') {
		main::show($arg1,"","","","$main::catalog_home/$templ","main::out");
	}
	my $excl;
#	main::plog "eeeee: $main::args[0],$main::args[1],$main::args[2],$main::args[3],$prod\n";
	if ($main::args[0] =~ /^showd/) { ## Auf Detailseiten Detailartikel ausschließen 
		$excl = $main::args[2];
	}

	if ($cmd eq 'search') {

#		$main::pgid="search";
		$main::prod = $offset; ## für WeitereSeiten

#		trace("SUCHEN: $arg1\n");

		## Suchsting "dies ist ein string:01010110:10:100:1:1:450"
	    my ($words,$kategorie,$von,$bis,$sfieldid,$sdir,$sort,$suchort) = split(':',$arg1);

#		trace("words: $arg1\n");

		my $literal;
	    if ($words =~ /.*\"(.*)".*/) { # Wortfolge in " ist ein Wort
			$literal = $1;
			$words =~ s/\"//g;      # " entfernen 
			$literal =~ s/\|/\\|/g; # | quoten
			$words =~ s/$literal//; # entfernen
			$literal =~ s/\\|//g;  # dequoten
		}
	
	 	my @w;
		(@w) =  split(/ /,$words);
		if (length($literal)) {unshift(@w,$literal);} # Literal ist der erste Suchbegriff

#		trace("SUCHEN: $w[0],$w[1],$w[2],$w[3]\n");
	
		if (exists($main::FORM{'sortierfeld'})) {
		    $sfieldid  = int($main::FORM{'sortierfeld'}); 
			$sdir = int($main::FORM{'sortierrichtung'});
			main::cart_write_var("sord","$sfieldid:$sdir"); 		
		}
		if (!exists($main::FORM{'sortierfeld'})) {
			if (!length($sfieldid)) {
				my $line = main::cart_read_var("sord");
				if (length($line)) {
				($sfieldid,$sdir)= split(":",$line);
				}
			}
			$FORM{'sortierfeld'} = $sfieldid;
			$FORM{'sortierrichtung'} = $sdir;
		}
	
		if ($kategorie eq '') { $kategorie = "!SEARCHFLAGS!";}


		main::searchssp($kategorie,$von,$bis,
			$w[0],$w[1],$w[2],$w[3],$w[4],$w[5],$w[6],$w[7],
			"$templ","main::out",0,$excl,$sfieldid,$sdir,$sort,$suchort);

	}
	if ($cmd eq 'csearch') {
		## Suchsting "132321,a23424,FGH_V34,676-4488d:01010110:10:100:1:1"
		## Kommaseparierte Wörter (Artikel Nr.)
	    my ($words,$kategorie,$von,$bis,$sortcol,$sortorder) = split(':',$arg1);
		
		if ($kategorie eq '') { $kategorie = "!SEARCHFLAGS!";}
##		main::plog("D,csearch Words:$words,Kat:$kategorie,von:$von,bis:$bis,scol:$sortcol,sorder:$sortorder\n");
		main::searchssp($kategorie,$von,$bis,$words,
			'','','','','','','',
			"$templ","main::out",1,$excl,$sortcol,$sortorder);

	}
	restore_globals();
	my $x = join('',@main::out);
	return $x;
}

sub get_embedded {
	my $out = do_embedded(@_);
	return $out;
}

sub embedded {
	my $out = do_embedded(@_);
	main::mprint($out);
} 


## Erzeugen eine Mail, die uA auch Artikel enthalten kann
sub createMail {
	my $pgid = $_[0];
	my $templ = $_[1];
	my $buffername = $_[2];
	
	## Session-ID temporär auf 0 setzen.
	save_globals();
	my $savekey = get_key(); 
	set_key(0);
	## Mail erzeugen
	main::show($pgid,'','','',$templ,$buffername,1);
	## Werte wieder zurücksetzen
	ssp::restore_globals();
	ssp::set_key($savekey);
}

sub createDetailPage {
	my $itemid = $_[0];
	my $templ = $_[1];
	my $buffername = $_[2];
	
	## Session-ID temporär auf 0 setzen.
	save_globals();
	my $savekey = get_key(); 
	set_key(0);
	## Mail erzeugen
	#main::show($pgid,'','','',$templ,$buffername,1);
	main::showd("","","",$itemid,$templ,$buffername);
	## Werte wieder zurücksetzen
	ssp::restore_globals();
	ssp::set_key($savekey);
}

sub get_key {
	return $main::key;
}

sub set_key {
    my $newSessionId = shift;
	$main::key = $newSessionId;
    $xxsession = $newSessionId;
}

sub get_mailprog {
	return $main::mailprog;
}

sub get_global_hashnames {
    my @globalhashnames = (qw/PIDS_PRICE
                            PIDS_PGID
                            PIDS_TEMPL
                            PIDS_DESC
                            PIDS_LIST1
                            PIDS_LIST2
                            PIDS_USTSATZ
                            PIDS_IIMAGE
                            PIDS_SUBITEM
                            PID_ITEMSUBS
                            PIDS_STAFM1
                            PIDS_STAFP1
                            PIDS_STAFM2
                            PIDS_STAFP2
                            PIDS_STAFM3
                            PIDS_STAFP3
                            PIDS_STAFM4
                            PIDS_STAFP4
                            PIDS_ERGAENZ1
                            PIDS_ERGAENZ2
                            PIDS_ERGAENZ3
                            PIDS_ERGAENZ4
                            PIDS_ZUSATZTEXT
                            PIDS_KDBESTNR/);
                            
    foreach $i (@main::extitemname) { push(@globalhashnames, "PIDE_$i"); }
	foreach $i (@extitemexname) { push(@globalhashnames, "PIDE_$i"); }
    return @globalhashnames;
}

sub save_globals {
	$prod_save = $main::prod;
    $pgid_save = $main::pgid;	
    $pg_save   = $main::pg;
    %asn_result = %main::asn_result;	
	$subpage_save = $main::subpage;
	$items_per_page_save = $main::items_per_page;
	$i_itemcnt_save = $main::i_itemcnt;
	$i_itemcntstart_save = $main::i_itemcntstart;
	$main::prod  = 0;
	$main::subpage = 0;
	$main::items_per_page = 0;
	$g_xp_save = $main::g_xp; ## Ausgabe mit main::mprint;
	
    # Damit Felder nur 1x verarbeitet werden.
    # Ansonsten kann es zu Problemen kommen wenn Feldnamen mehrfach auftauchen.
    # zb wenn Felder für Artikel und Subkatalogartikel angelegt sind.
    my %uniqueNames = ();
    foreach my $name (@main::globalitemlistnames) {
        $uniqueNames{$name} = 1;
    }
    
	foreach my $n (keys(%uniqueNames)) { 
    	my $save = "save_$n";
		my $source = "main::$n";
#		main::plog("XXXX: @$source\n");
		@$save = @$source;
		@$source =();
	}
     
    foreach my $n (get_global_hashnames()) {
        my $save = "save_$n";
		my $source = "main::$n";
        foreach my $key (keys(%$save)) { delete $$save{$key}; }
        foreach my $key (keys(%$source)) { 
            $$save{$key} = $$source{$key};
            delete $$source{$key}; 
        }
    }
}

sub restore_globals {
	$main::prod = $prod_save;
    $main::pgid = $pgid_save;	
    $main::pg = $pg_save;	
    %main::asn_result = %asn_result;	
	$main::subpage = $subpage_save;
	$main::items_per_page =$items_per_page_save;
	$main::i_itemcnt = $i_itemcnt_save;
	$main::i_itemcntstart =  $i_itemcntstart_save; 
	$main::g_xp = $g_xp_save; ## Ausgabe mit main::mprint;
	
	%main::ccount = (); ## für embedded cart in der Warenkorbseite
    # Damit Felder nur 1x verarbeitet werden.
    # Ansonsten kann es zu Problemen kommen wenn Feldnamen mehrfach auftauchen.
    # zb wenn Felder für Artikel und Subkatalogartikel angelegt sind.
    my %uniqueNames = ();
    foreach my $name (@main::globalitemlistnames) {
        $uniqueNames{$name} = 1;
    }
    
	foreach my $n (keys(%uniqueNames)) { 
    	my $save = "save_$n";
		my $source = "main::$n";
		@$source = @$save;
#		main::plog("XXXX2: @$source\n");
		@$save =();
	} ## Variablen neu vorbelegen
    
    # globale Hashes wiederherstellen
    foreach my $n (get_global_hashnames()) {
        my $save = "save_$n";
		my $source = "main::$n";
        foreach my $key (keys(%$source)) { delete $$source{$key}; }
        foreach my $key (keys(%$save)) { 
            $$source{$key} = $$save{$key};
            delete $$save{$key}; 
        }
    }
    
    main::setStatusi();
	main::setStatusp();
}

# Variablen des Subkatalogs
# mysubcat -> Nr des Subkatalogs, -1 = Hauptkatalog
sub get_var_subcat {
	my $n = $_[0]; 
	#ausgewählte Standardvariablen
	if    (($n eq 'mysubkat') || ($n eq 'sid')) { $n = &main::get_subcat();}
	elsif ($n eq 'language') { $n = $main::lng; }
	else  { return $undefined; }
	return $n;
}

# Variablen eines Formulars
sub get_var_form {
	my $n = $_[0]; 
	if    (exists($main::FORM{$n})) {$n = $main::FORM{$n};}
	else  { return $undefined; }
	return $n;
}

# Variablen eines Formulars schreiben und alten Wert zurückgeben
sub set_var_form {
	my $field = shift; 
	my $value = shift;
	
	my $oldval = $undefined;
	if (exists($main::FORM{$field})) { $oldval = $main::FORM{$field}; }
	$main::FORM{$field} = $value;
	
	return $oldval;
}

# Dateiinhalt für Dateivariablen eines Formulars
sub get_var_form_filedata {
	my $n = $_[0]; 
	if    (exists($main::FORM_FILEDATA{$n})) {$n = $main::FORM_FILEDATA{$n};}
	else  { return $undefined; }
	return $n;
}

# Variable aus WK lesem
sub cart_read_var {
	my $label = $_[0];
	return main::cart_read_var($label);
}	

# Variable im WK speichern
sub cart_write_var {
	my $label = $_[0];
	my $value = $_[1];
	main::cart_write_var($label,$value);
}

# gibt DB Type zurück
#	"ACCESS", 
#	"MySQL",
#	"SQLSRV", 
#	"ACCE97" 
sub get_dbvend {
	return "!DBVEND!";
}

sub exec_sql {
	my $sqlstr = $_[0];
	my $nolog  = $_[1];
    my $pnAffectedRows = $_[2];
    if ($pnAffectedRows) { $$pnAffectedRows = -1; } # init 
#	main::plog("exec_sql\n");
#	trace($sqlstr);
	return main::exec_sql_log($sqlstr,$nolog, $pnAffectedRows);
}

sub get_last_sqlerr {
	return $main::m_dberrstr || $DBI::errstr;
}

# Variablen eines GET Aufrufs
# 3 = Detailartikel
sub get_var_httpget {
	my $n = $_[0]; 
	if    ($n == 3) {$n = $main::prod;}
	elsif ($n == 1) {$n = $main::args[0];}
	elsif ($n == 4) {$n = $main::args[3];}
	else  { return $undefined; }
	return $n;
}


sub trace {
	my $str = $_[0];
	$str =~ s/[\x00-\x1f]//g; ## CR,LF TBAS entfernen
	main::plog "T,$main::key,$str \n"; 
}

sub printtime {
	my $t = $_[0];
	($sec,$min,$hour,$mday,$mon,$year) = localtime($t); 
	$mon += 1; $year += 1900;
	$t = sprintf("%02d.%02d.%4d %02d:%02d:%02d",$mday,$mon,$year,$hour,$min,$sec);
	return $t;	
}
sub get_catalog_url() { return $main::catalog_abs; }

sub get_pgid_byname {
	my $title = $_[0];
	my $i = 0;
	foreach my $t (@main::ptitle) {
		if ($t eq $title) {last;} ++$i;
	}
	return $main::ppagenr[$i];
}

sub ansi2utf8 { ## für Where-Bedingung
	my $x = $_[0];
	$x=~s/ü/&_252;/g; $x=~s/Ü/&_220;/g;	$x=~s/ä/&_228;/g; $x=~s/Ä/&_196;/g;
	$x=~s/ö/&_246;/g; $x=~s/Ö/&_214;/g;	$x=~s/ß/&_223;/g;	return $x;
}

# ein Javascript Hash mit den Steuer-Eeigenschaften der Länder
# 1=inland  2=steuerfrei 3=ustid benötigt
sub js_taxproplist {
  my $out;
  $out = qq|<script type="text/javascript">|;
  $out .= qq|var taxprop = new Array();\n|;
  foreach my $i (@main::lzorder) {
	my $val = @{$main::LZ{$i}}[5] || "0";
	my $key = @{$main::LZ{$i}}[0];
	$key =~ s/'/\\'/; 
	$out .=qq|taxprop['$key']= $val;\n|;
  }
  $out .= qq|</script>\n|;
  return $out;
}


##################################################################################
# W e b a c c e s s / DB Zugriff
##################################################################################

# liefert die Werte der letzten Query
sub get_var_db {
	my $n = $_[0];  # name
	my $i = $_[1];  # index 
	$n = "main::rd_$n";
	#main::plog("STAFM: $main::rd_STAFM4\n\n");
	if (exists($$n[$i])) {
		return $$n[$i];
	} else {
		return $ssp::undefined;
	} 
}

# Prefix für die Tabellen (falls diese Option benutzt wird)
# sonst wird ein Leerstring zurückgegeben
sub db_get_prefix {
	return "!PREFIX!";
}

# Listen aller Spaltennamen inklusive benutzerdef. Werte (OHNE PRIMÄRSCHLÜSSEL!!!)
@COL_USR = ("CTYPE","HAENDLERID","LOGIN","PASSWORD","ANMERK","ANREDE","VORNAME","NAME","FIRMA",
	"ORT","PLZ","STRASSE","EMAIL","TEL","FAX","LKZ","RABATT","PFAKTOR","MODITIME","SUBC",@main::extusername);
@COL_ITEM = ("SID","DESCR","PRICE","IMG","ZTEXT","UST","ERG1","ERG2","LIST1",
	"LIST2","TEMPL","DIMG","DETAIL","ERG3","ERG4","STAFM1","STAFP1","STAFM2","STAFP2", "STAFM3",
	"STAFP3","STAFM4","STAFP4","XISLINK", @main::extitemname);
@COL_PAGE = ("SID","PPGID","DESCR","TITLE","ICON","IMG","TEMPL");
@COL_ORDERS = ("ORDERNR", "KUNDENNR", "SCID", "MERCHID", "SESSIONID", "STATUS", "SHIPPINGINFO", "OTIME", @main::extordername);
@COL_OITEMS = ("ITEMLIST1", "ITEMLIST2", "ITEMMEMO1", "ITEMMEMO2", "COUNT", "PRICE", "OTIME", "SESSIONID", "STATUS");
@COL_ISCAT = ("MODI", "BESTNR", "PRICE", 
	"STAFM1", "STAFP1", "STAFM2", "STAFP2", "STAFM3", "STAFP3", "STAFM4", "STAFP4",
	@main::extitemexname);

#Spaltennamen zurückgeben
# Argument: USR,ITEM,PAGE,ORDER,...
sub get_table_cols {
	$tablename  = "COL_" . $_[0];
	return @$tablename;
}

## Erzeugt den kompletten SET Teil der SQL Query aus den beiden Feldern
## COLs und VALs. Wird für alle Tabellen UPDATES des WA's benutzt.
## Ausserdem werden die angegebenen und gültigen Spalten zurückgegeben
sub buildSetString {
	
	## main::plog("..... @_\n\n");
	
	my $iColVals = $_[0];
	my @colvals = @_[1..$iColVals];
	my $iIntegerVals = $_[$iColVals+1];
	my @integervals = @_[$iColVals+2..$iColVals+2+$iIntegerVals];
	
   	## main::plog("$iColVals @colvals\n$iIntegerVals @integervals\n");
	
	my $i=0;
	my $updcnt = 0;
	my $komma = "";
	my $str = "";
	my @validcols = ();
	
	while ($i <= $#colvals) {
		if ($updcnt >= 1) {$komma = ",";};
		my $found = 0;
		if ($colvals[$i+1] ne $undefined) {
			push(@validcols, $colvals[$i]);
			foreach my $ic (@integervals) {
				if ($ic eq  $colvals[$i]) { ## Integer
					$str .= "$komma $colvals[$i] = " . int($colvals[$i+1]);
					$found = 1; last;
			  	}
			}
			if (!$found) {	## VARCHAR	  
				$str .= "$komma $colvals[$i] = \'" .  main::qdb($colvals[$i+1]) . "\'";
			}
			++$updcnt;
			
		}
		++$i;++$i; 
	}
	
	return ($str, @validcols);
}

# O R D E R S
# Abfrage der Bestelllungen
# Rückgabe Anzahl gelesenen Zeilen
sub db_query_orders {
	my $where = $_[0];	## Where Bedingung wird mitgegeben
	if (($where eq $ssp::undefined) || (!length($where))) { $where = "1=1"; }
	
	my $read = 0;
	my $query = "";
	my $query_count = "";
	
	$query_count = qq{SELECT DISTINCT !PREFIX!ORDERS.OTIME, Sum(!PREFIX!OITEMS.COUNT*!PREFIX!OITEMS.PRICE) AS OSUM, Count(*) AS POS
FROM !PREFIX!ORDERS INNER JOIN !PREFIX!OITEMS ON !PREFIX!ORDERS.ORDERNR = !PREFIX!OITEMS.ORDERNR WHERE $where
GROUP BY !PREFIX!ORDERS.OTIME
ORDER BY !PREFIX!ORDERS.OTIME DESC};
	$read = readSQLData($query_count, "OTIMECOUNT", "PRICE", "POSITIONS");
		
	$query = "SELECT DISTINCT ";
	my $i = 0;
	my $ordercols;
	foreach my $col (@COL_ORDERS) {
		$ordercols .= "!PREFIX!ORDERS.$col";
		$i++;
		$ordercols .= ", ";
	} 
	
	$query .= $ordercols . qq{!PREFIX!USR.NAME, !PREFIX!USR.FIRMA
 FROM ((!PREFIX!ORDERS INNER JOIN !PREFIX!USR ON !PREFIX!ORDERS.KUNDENNR = !PREFIX!USR.KUNDENNR)
 INNER JOIN !PREFIX!OITEMS ON !PREFIX!ORDERS.ORDERNR = !PREFIX!OITEMS.ORDERNR) 
 LEFT JOIN !PREFIX!ITEM ON !PREFIX!OITEMS.ITEMID = !PREFIX!ITEM.ITEMID WHERE  $where 
 GROUP BY $ordercols !PREFIX!USR.NAME, !PREFIX!USR.FIRMA
 ORDER BY !PREFIX!ORDERS.OTIME DESC};

	$read = readSQLData($query,@COL_ORDERS, "NAME", "FIRMA");
	return $read;
}


# O R D E R S
# Tabelle ORDERS updaten
sub db_update_orders {
	my $orderid = $_[0];      ## Primärschlüssel
	my @colvals = @_[1..$#_]; ## abwechselnd col values 
	# ist val = undefined wird das Werte Paar übersprungen
	my @integervals = ('STATUS'); ## Integercolumns
	
	my @res = buildSetString($#colvals+1, @colvals, $#integervals+1, @integervals);
	my $str = $res[0];

	return exec_sql("UPDATE $main::t_orders SET $str WHERE ORDERNR = $orderid"); 
}

# Bestellung und Positionen löschen 
sub db_delete_orders {
	my $orderid = $_[0];      ## Primärschlüssel
	my $status;
	
	## Die Bestellpositionen müssen zuerst gelöscht werden, da auf diese 
	## in SQLToDataObj sonst nicht mehr zugegriffen werden kann
	## nachdem die Bestellung gelöscht wurde!
	
	## Zunächst die existierenden OITEMS abfragen...
	my $query = qq|SELECT ORDERNR,ITEMID,ITEMLIST1,ITEMLIST2,POSITION FROM $main::t_oitems WHERE ORDERNR=$orderid|;
	my $read = readSQLData($query, "TMP_ORDERNR","TMP_ITEMID","TMP_ITEMLIST1","TMP_ITEMLIST2","TMP_POSITION");
	if ($read == -1) { return $read; } ## Im Fehlerfall abbrechen
		
	## ...und dann einzeln löschen
	for (my $i = 0; $i < $read; $i++) {
		my $ordernr = ssp::get_var_db("TMP_ORDERNR", $i);
		my $itemid = ssp::get_var_db("TMP_ITEMID", $i);
		my $itemlist1 = ssp::get_var_db("TMP_ITEMLIST1", $i);
		my $itemlist2 = ssp::get_var_db("TMP_ITEMLIST2", $i);
		my $position = ssp::get_var_db("TMP_POSITION", $i);
		
		$status = db_delete_oitems($ordernr, $itemid, $itemlist1, $itemlist2, $position);
		if ($status == -1) { return $status; } ## Im Fehlerfall abbrechen
	}
	
	## Bis hier hin ist alles in Ordnung, also auch die Bestellung löschen
	$query = "DELETE FROM !PREFIX!ORDERS WHERE !PREFIX!ORDERS.ORDERNR = $orderid";
	return exec_sql($query);
}

## Löschen einer einzelnen Bestellposition
## Die einzelnen Bestandteile des Primärschlüssels sind Pflichtangaben!
sub db_delete_oitems {
	my $ordernr = shift;
	my $itemid = shift;
	my $itemlist1 = shift;
	my $itemlist2 = shift;
	my $position = shift;
	
	## Alle notwendigen Parameter vorhanden?
	if (!length($ordernr)) { main::syserr("ssp::db_delete_oitems: missing parameter 'ordernr'"); }
	if (!length($itemid)) { main::syserr("ssp::db_delete_oitems: missing parameter 'itemid'"); }
	if (!length($itemlist1)) { main::syserr("ssp::db_delete_oitems: missing parameter 'itemlist1'"); }
	if (!length($itemlist2)) { main::syserr("ssp::db_delete_oitems: missing parameter 'itemlist2'"); }
	if (!length($position)) { main::syserr("ssp::db_delete_oitems: missing parameter 'position'"); }
	
	## Statement bilden
	my $query = qq|
		DELETE FROM $main::t_oitems
		WHERE
			ORDERNR=$ordernr AND 
			ITEMID='$itemid' AND
			ITEMLIST1=$itemlist1 AND
			ITEMLIST2=$itemlist2 AND
			POSITION=$position
	|;
	$query =~ s/^\s+//;
	$query =~ s/[\r\n\t]+/ /g;
	
	## Statement ausführen und Statuscode zurückgeben
	return exec_sql($query);
}


# O I T E M S
# Abfrage der Bestellpositionen
# Rückgabe Anzahl gelesenen Zeilen
sub db_query_oitems {
	my $where = $_[0];	## Where Bedingung wird mitgegeben
	if (($where eq $ssp::undefined) || (!length($where))) { $where = "1=1"; }
	
	my $query = "SELECT DISTINCT ";
	my $i = 0;
	foreach my $col (@COL_OITEMS) {
		$query .= "!PREFIX!OITEMS.$col";
		$i++;
		$query .= ", ";
	} 
	
	$query .= qq{!PREFIX!OITEMS.ORDERNR, !PREFIX!OITEMS.ITEMID, !PREFIX!ITEM.DESCR, !PREFIX!USR.NAME,
				 !PREFIX!USR.KUNDENNR FROM ((!PREFIX!ORDERS
				 INNER JOIN !PREFIX!USR ON !PREFIX!ORDERS.KUNDENNR = !PREFIX!USR.KUNDENNR)
				 INNER JOIN !PREFIX!OITEMS ON !PREFIX!ORDERS.ORDERNR = !PREFIX!OITEMS.ORDERNR)
				 LEFT JOIN !PREFIX!ITEM ON !PREFIX!OITEMS.ITEMID = !PREFIX!ITEM.ITEMID WHERE $where};

	my $read = readSQLData($query,@COL_OITEMS, "ORDERNR", "ITEMID", "DESCR", "NAME", "KUNDENNR");
	##main::plog("QUERY! ($read) | $query\n");
	return $read;
}







# I T E M ##############################################################################
# Abfrage der Artikel mit Berücksichtigung des Subkatalogs
# Rückgabe Anzahl gelesenen Zeilen
sub db_query_item {
    my $scid = $_[0];   ## Subkatalog (0 = Hauptkatalog)
	my $where = $_[1];	## Where Bedingung wird mitgegeben
	#  z.b. $where: "A='x' AND B=23"
	if (($where eq $ssp::undefined) || (!length($where))) { $where = "1=1"; }
	
	my $count;
	my $query = "SELECT DISTINCT ";
	my $i = 0;
	foreach my $col (@COL_ITEM) {
		$query .= "!PREFIX!ITEM.$col";
		$i++;
		$query .= ", ";
	} 
	my @ISCATVARS = (); ## (Modifizierte) Variablennamen für Subkatalog
	if ($scid >=  1) { ## Subkataloge vorhanden
	    $i = 0;
		foreach my $col (@COL_ISCAT) {
			$query .= "!PREFIX!ISCAT.$col";
			if (($col =~/STAF[P|M]\d+/) || ($col eq "PRICE")) {
				push(@ISCATVARS,"SUBCAT_$col"); # SUBCAT Davorsetzen
			} else {
				push(@ISCATVARS,$col);
			}
			$i++;
			$query .= ", ";
		} 
		$query .= "!PREFIX!ITEM.ITEMID, !PREFIX!ITEM.PGID FROM !PREFIX!ITEM, !PREFIX!ISCAT WHERE ";
		$query .= "!PREFIX!ISCAT.SCID = $scid AND !PREFIX!ITEM.ITEMID = !PREFIX!ISCAT.ITEMID AND " . $where  . " ORDER BY !PREFIX!ITEM.SID ASC";
	    $count = readSQLData($query,@COL_ITEM,@ISCATVARS, "ITEMID", "PGID");
		my $i = 0;
		foreach my $m  (@rd_modi) { 
		   if ($m) {
			 $rd_PRICE[$i] = $rd_SUBCAT_PIRCE[$i];
			 $rd_STAFM1[$i] = $rd_SUBCAT_STAFM1[$i];
			 $rd_STAFP1[$i] = $rd_SUBCAT_STAFP1[$i];
			 $rd_STAFM2[$i] = $rd_SUBCAT_STAFM2[$i];
			 $rd_STAFP2[$i] = $rd_SUBCAT_STAFP2[$i];
			 $rd_STAFM3[$i] = $rd_SUBCAT_STAFM3[$i];
			 $rd_STAFP3[$i] = $rd_SUBCAT_STAFP3[$i];
			 $rd_STAFM4[$i] = $rd_SUBCAT_STAFM4[$i];
			 $rd_STAFP4[$i] = $rd_SUBCAT_STAFP4[$i];
		   }
		   # Überschreibung für Mehrsprachigkeit
		   if (length($rd_idescription[$i])) {
				$rd_DESCR[$i] = $rd_idescription[$i];
			}
		   if (length($rd_xdtemplate[$i])) {
				$rd_TEMPL[$i] = $rd_xdtemplate[$i];
			}
		   if (length($rd_xddescription[$i])) {
				$rd_DETAIL[$i] = $rd_xddescription[$i];
			}
 		   ++$i; 
	    }
	} else {
		$query .= "!PREFIX!ITEM.ITEMID, !PREFIX!ITEM.PGID FROM !PREFIX!ITEM WHERE " . $where . " ORDER BY !PREFIX!ITEM.SID ASC";
	    $count = readSQLData($query,@COL_ITEM, "ITEMID", "PGID");
	}
	return $count;
}

# Tabelle ITEM updaten
sub db_update_item {
    my $scid = $_[0];		 ## Subkatalog (0 = Hauptkatalog)
	my $itemid = $_[1];      ## Primärschlüssel
	my $pgid = $_[2];
	my @colvals = @_[3..$#_]; ## abwechselnd col values 
	my @iscat_colvals;
	# ist val = undefined wird das Werte Paar übersprungen
	my @integervals = ("SID"); ## keine Integercolumns

	# Alle Spalten entfernen, die zum Subkatalog gehören	
	my $count = 0; 
	foreach my $qcol (@colvals) {
		if (($count%2) == 0) {
			my $found = 0;
			foreach my $col (@COL_ITEM) {
				if ($col eq $qcol) {
					$found  = 1;
					last;
				}
			}
			if (!$found) {
				# ISCAT Spalten aus Liste entfernen und in iscat_colvals einfügen
				push(@iscat_colvals,splice(@colvals,$count,2));
			}
		}
		++$count;
	}	
	
	my @res = buildSetString($#colvals+1, @colvals, $#integervals+1, @integervals);
	my $str = $res[0];
	
	my $query = "UPDATE $main::t_item SET $str WHERE ITEMID = \'$itemid\' AND PGID = $pgid";
	my $res = exec_sql($query);
	if ($res) {return $res;}
	
	if ($scid > 0) { #Update für Subkatalog machen
		
		my @res = buildSetString($#iscat_colvals+1, @iscat_colvals);
		my $str = $res[0];

		my $query = "UPDATE $main::t_iscat SET $str WHERE ITEMID = \'$itemid\' AND PGID = $pgid AND SCID = $scid";
		$res = exec_sql($query);
	}

	##main::plog("--- UPDATE ITEM ---\n$query\n---------------\n");
	return $res;  
}

# Artikel neu anlegen 
sub db_insert_item {
    my $scid  = $_[0];      ## Subkatalog (0 = Hauptkatalog)
	my $itemid = $_[1];		## Primärschlüssel
	my $pgid = $_[2];		## Primärschlüssel
	my @colvals = @_[3..$#_]; ## abwechselnd col values 
	## ist val = undefined wird das Werte Paar übersprungen
	my @integervals = ('PGID', 'SID');## Integercolumns
	
#	main::plog("CV: @colvals\n");
	push(@colvals, ("ITEMID", $itemid, "PGID", $pgid));
##	main::plog("CV2: @colvals\n");

	# Alle Spalten entfernen, die zum Subkatalog gehören	
	my $count = 0; 
	foreach my $qcol (@colvals) {
		if (($count%2) == 0) {
			my $found = 0;
			foreach my $col (@COL_ITEM,"ITEMID","PGID") {
				if ($col eq $qcol) {
					$found  = 1;
					last;
				}
			}
			if (!$found) {
				# ISCAT Spalten aus Liste entfernen und in iscat_colvals einfügen
				push(@iscat_colvals,splice(@colvals,$count,2));
			}
		}
		++$count;
	}	
	
	my @cols = ();
	my @vals = ();
	my $i = 0;
	## Aufteilen in COL-Array und VAL-Array
	for ($i = 0; $i < $#colvals; $i = $i + 2) {
		my $c = $colvals[$i];
		my $v = $colvals[$i+1];	
		if ($v eq $ssp::undefined) { $v = ""; }
		if (!(($c eq "PGID") || ($c eq "SID"))) {
			$v = "\'" . main::qdb($v) . "\'";
		} else {
			if ($v eq "") { $v = 1; }
			$v = int($v);
		}
		if ($i >= 2) { $v = ", ".$v; $c = ", ".$c; }
		push(@cols, $c);
		push(@vals, $v);
	}

	#nicht vorhandene Spalten mit Leerstring füllen
	foreach my $col (@COL_ITEM) {
		$found = 0;
		foreach my $qcol (@cols) {
		    my $test = $qcol; 		
			$test =~ s/[\s|,]*//;  # qcol enthält Leerzeichen und Komma		
			if ($col eq $test) {
				$found  = 1;
				last;
			}
		}
		if (!$found) {
				push(@cols, ",$col");
				push(@vals, ",''");
		}
	}


	my $query = "INSERT INTO $main::t_item (@cols) VALUES (@vals)";
	my $res = exec_sql($query);
	if ($res!=0) {return $res;}
	
	
	if ($scid > 0) { #Insert für Subkatalog machen
		push(@iscat_colvals, ("ITEMID", $itemid, "PGID", $pgid, "SCID", $scid, MODI, 1));

		my @cols = ();
		my @vals = ();
		my $i = 0;
		## Aufteilen in COL-Array und VAL-Array
		for ($i = 0; $i < $#iscat_colvals; $i = $i + 2) {
			my $c = $iscat_colvals[$i];
			my $v = $iscat_colvals[$i+1];	
			if ($v eq $ssp::undefined) { $v = ""; }
			if (!(($c eq "PGID") || ($c eq "SID"))) {
				$v = "\'" . main::qdb($v) . "\'";
			} else {
				if ($v eq "") { $v = 1; }
				$v = int($v);
			}
			if ($i >= 2) { $v = ", ".$v; $c = ", ".$c; }
			push(@cols, $c);
			push(@vals, $v);
		}
		
		#nicht vorhandene Spalten mit Leerstring füllen
		foreach my $col (@COL_ISCAT) {
			$found = 0;
			foreach my $qcol (@cols) {		
				my $test = $qcol;
				$test =~ s/[\s|,]*//; 		
				if ($col eq $test) {
					$found  = 1;
					last;
				}
			}
			if (!$found) {
					push(@cols, ",$col");
					push(@vals, ",''");
			}
		}
		
		my $query = "INSERT INTO $main::t_iscat (@cols) VALUES (@vals)";
		$res = exec_sql($query);
	 }
	 return $res;
}

# Subkatalog wird noch nicht ausgewertet
# TODO bei Subkatalog nur Eintrag in ISCAT
#      bei Hauptkatalog auch alle Subkatalogeinträge löschen
sub db_delete_item {
    my $scid = $_[0];   ## Subkatalog (0 = Hauptkatalog)
	my $itemid = $_[1];	
	my $pgid = $_[2];
	
	my $where = qq{!PREFIX!ITEM.ITEMID = '$itemid' AND !PREFIX!ITEM.PGID = $pgid};
	my $query = "DELETE FROM !PREFIX!ITEM WHERE " . $where;
	my $res= exec_sql($query);
	if ($res !=0) {return $res;}

	if ($scid) {
		my $where = qq{!PREFIX!ISCAT.ITEMID = '$itemid' AND !PREFIX!ISCAT.PGID = $pgid AND !PREFIX!ISCAT.SCID = $scid};
		my $query = "DELETE FROM !PREFIX!ISCAT WHERE " . $where;
		$res =  exec_sql($query);
	}
	return $res;	
}

####### I S C A T #############################################################
# Subkatalog
# Abfrage der Subkatalog-Artikel und diverser Felder aus ITEM
# Rückgabe Anzahl gelesenen Zeilen
sub db_query_iscat {
	my $where = $_[0];	
	if (($where eq $ssp::undefined) || (!length($where))) { $where = "1=1"; }
	
	my $query = "SELECT DISTINCT ";
	foreach my $col (@COL_ISCAT) {
		$query .= "!PREFIX!ISCAT.$col";
		$query .= ", ";
	}
	$query .= qq{!PREFIX!ITEM.DESCR, !PREFIX!ISCAT.SCID, !PREFIX!ISCAT.PGID, !PREFIX!ISCAT.ITEMID
			     FROM !PREFIX!ISCAT, !PREFIX!ITEM WHERE $where AND
			     !PREFIX!ITEM.ITEMID = !PREFIX!ISCAT.ITEMID};

	##main::plog("QUERY!: $query\n");
	return readSQLData($query,@COL_ISCAT, "DESCR", "SCID", "PGID", "ITEMID");
}

# Tabelle ISCAT updaten
sub db_update_iscat {
	my $scid = $_[0];		## "
	my $itemid = $_[1];     ## Primärschlüssel
	my $pgid = $_[2];		## "
	my @colvals = @_[3..$#_]; ## abwechselnd col values 
	
	## Ungültige Parameter abfangen
	if (($itemid eq $undefined) || ($scid eq $undefined) || ($pgid eq $undefined) 
		|| (length($itemid) == 0) || (length($scid) == 0) || (length($pgid) == 0)) {
		return -1;
	}
	
	# ist val = undefined wird das Werte Paar übersprungen
	my @integervals = ('SCID', 'MODI', 'PGID');#('STATUS'); ## Integercolumns
	my @res = buildSetString($#colvals+1, @colvals, $#integervals+1, @integervals);
	my $str = $res[0];
	
	my $query = "UPDATE $main::t_iscat SET $str WHERE ITEMID = \'$itemid\' AND SCID = $scid AND PGID = $pgid";
	return exec_sql($query); 
}

sub db_insert_iscat {
	my $scid = $_[0];		## Primärschlüssel
	my $itemid = $_[1];		## Primärschlüssel
	my $pgid = $_[2];       ## Primärschlüssel
	my @colvals = @_[3..$#_]; ## abwechselnd col values 
	## ist val = undefined wird das Werte Paar übersprungen
	my @integervals = ('SCID', 'MODI', 'PGID'); ## Integercolumns
	## PGID normalerweise durch Hauptartikel vorgegeben
	push(@colvals,"ITEMID",$itemid,"SCID",$scid,"PGID",$pgid);

	my @cols = ();
	my @vals = ();
	my $i = 0;
	## Aufteilen in COL-Array und VAL-Array
	for ($i = 0; $i < $#colvals; $i = $i + 2) {
		my $c = $colvals[$i];
		my $v = $colvals[$i+1];	
		if ($v eq $ssp::undefined) { $v = ""; }
		if (! (($c eq "SCID") || ($c eq "MODI") || ($c eq "PGID")) ) {
			$v = "\'" . main::qdb($v) . "\'";
		} else {
			if ($v eq "") { $v = 1; }
			$v = int($v);
		}
		if ($i >= 2) { $v = ", ".$v; $c = ", ".$c; }
		push(@cols, $c);
		push(@vals, $v);
	}
	
	#nicht vorhandene Spalten mit Leerstring füllen
	my $count;
	foreach my $col (@COL_ISCAT) {
		$found = 0;
		foreach my $qcol (@cols) {
		    my $test = $qcol; 		
			$test =~ s/[\s|,]*//; 		
			if ($col eq $test) {
				$found  = 1;
				last;
			}
		}
		if (!$found) {
				push(@cols, ",$col");
				push(@vals, ",''");
		}
	}
	
	my $query = "INSERT INTO $main::t_iscat (@cols) VALUES (@vals)";
	return exec_sql($query); 
}


sub db_delete_iscat {
	my $scid = $_[0];
	my $itemid = $_[1];	
	my $pgid = $_[2];
	
	my $where = qq{!PREFIX!ISCAT.ITEMID = '$itemid' AND !PREFIX!ISCAT.PGID = $pgid AND !PREFIX!ISCAT.SCID = $scid};
	my $query = "DELETE FROM !PREFIX!ISCAT WHERE " . $where;
	return exec_sql($query);
}




######### U S R ######################################################################## 
# Abfrage der Kunden
# Rückgabe Anzahl gelesenen Zeilen
sub db_query_usr {
	my $where = $_[0];	
	if (($where eq $ssp::undefined) || (!length($where))) { $where = "1=1"; }
	
	my $query = "SELECT DISTINCT ";
	my $i = 0;
	foreach my $col (@COL_USR) {
		$query .= "!PREFIX!USR.$col";
		$i++;
		$query .= ", ";
	}
	
	$query .= "!PREFIX!USR.KUNDENNR FROM !PREFIX!USR WHERE " . $where;

	return readSQLData($query,@COL_USR, "KUNDENNR");
}

# Tabelle USR updaten
sub db_update_usr {
	my $userid = $_[0];      ## Primärschlüssel
	my @colvals = @_[1..$#_]; ## abwechselnd col values 
	# ist val = undefined wird das Werte Paar übersprungen
	my @integervals = ("MODITIME", "SUBC");#('STATUS'); ## Integercolumns
	## main::plog("DB_UPDATE_USER: @colvals\n");
	my @res = buildSetString($#colvals+1, @colvals, $#integervals+1, @integervals);
	my $str = $res[0];
	
	return exec_sql("UPDATE $main::t_usr SET $str WHERE KUNDENNR = \'$userid\'"); 
}

# Eintrag aus USR löschen
sub db_delete_usr {
	my $userid = $_[0];      ## Primärschlüssel
	my $query = "DELETE FROM !PREFIX!USR WHERE KUNDENNR = \'$userid\'";
	return exec_sql($query); 
}

############ P A G E #################################################################
# Abfrage der Seiten
# Rückgabe Anzahl gelesenen Zeilen
sub db_query_page {
	my $where = $_[0];	
	if (($where eq $ssp::undefined) || (!length($where))) { $where = "1=1"; }
	
	my $query = "SELECT DISTINCT ";
	my $i = 0;
	foreach my $col (@COL_PAGE) {
		$query .= "!PREFIX!PAGE.$col";
		$i++;
		$query .= ", ";
	}
	
	$query .= "!PREFIX!PAGE.PGID FROM !PREFIX!PAGE WHERE " . $where;

	return readSQLData($query,@COL_PAGE, "PGID");
}

sub db_update_page {
	my $pageid = $_[0];      ## Primärschlüssel
	my @colvals = @_[1..$#_]; ## abwechselnd col values 
	# ist val = undefined wird das Werte Paar übersprungen
	my @integervals = ("SID", "PPGID");#('PGID'); ## Integercolumns
	my @res = buildSetString($#colvals+1, @colvals, $#integervals+1, @integervals);
	my $str = $res[0];
	return exec_sql("UPDATE $main::t_page SET $str WHERE PGID = $pageid"); 
}

sub readSQLData {
	my @query = @_;
	
	## Löschen von etvl. vorhandener Feldern aus vorhergehenden Abfragen
	shift(@_);
	my @cols = @_;
	foreach my $col (@cols) {
		$n = "main::rd_$col";
		@$n=();
	} 
	return main::readSQLData(@query);
}

# Speichert den Index der zuletzt dargestellten Seite
$XTAB_LAST = -1;

## Initialisieren der glob. Var per Funktion
sub init_xtabs {
	$XTAB_LAST = -1;
}

### Stellt einen XTab dar 
# Eingabe:
# 	$[0] Pfad zur Templatedatei des aktiven Tabs
# 	$[1] Pfad zur Templatedatei des inaktiven Tabs
# Ausgabe:
#	"noinc"
sub xtab {
	my $file_active   = shift;#"$main::catalog_home/<file_active>";
	my $file_inactive = shift;#"$main::catalog_home/<file_inactive>";
	
	# Seitenarray einlesen
	my @pages = get_subpages(0);

	# Seiten vorhanden und XTAB_LAST im Arr-Bereich
	if (($#pages>-1) && ($XTAB_LAST<($#pages+1))) {
		my $_pgid;
		my $_title;
		my $_descr;
		my $_img;
		my $_icon;
		if ($XTAB_LAST == -1) {	## Startseite...
			$_pgid = 0;
			$_title = get_var_page("ptitle",0);
			$_descr = get_var_page("pdescription",0);
			$_img = get_var_page("pimage",0);
			$_icon = get_var_page("picon",0);
		} else {
			$_pgid = $pages[$XTAB_LAST];
			$_title = get_var_page("ptitle",$_pgid);
			$_descr = get_var_page("pdescription",$_pgid);
			$_img = get_var_page("pimage",$_pgid);
			$_icon = get_var_page("picon",$_pgid);
		}
		$XTAB_LAST++;
		my $sessid = get_key();
		my $link = "$xxpath?show$_pgid,$sessid";
		
		my $cur = $pgid;
		my $bActive = 0;
		
		# Festellen, ob aktuelle Seite (bzw Unterseite davon) dargestellt werden soll
		if ($_pgid != 0) {
			while ($cur != -1) {
				if ($cur == $_pgid) {
					$bActive=1; last;
				}
				$cur = get_var_page("parent_pagenr",$cur);
			}
		} else {
			if ($pgid == $_pgid) { $bActive = 1;}
		}
		
		# Entsprechendes File zuweisen
		if ($bActive) { 
			$file = $file_active;
		} else {
			$file = $file_inactive;
		}
		
		# Vorlage für aktive Reiter einlesen
		open(XTAB1,"<$main::catalog_home/$file");
		my @html = <XTAB1>;
		close(XTAB1);
		
		# Platzhalter ersetzen
		my $str = join(' ', @html);
		$str =~ s/__xtab_link__/$link/g;
		$str =~ s/__xtab_descr__/$_descr/g;
		$str =~ s/__xtab_title__/$_title/g;
		$str =~ s/__xtab_img__/$_img/g;
		$str =~ s/__xtab_icon__/$_icon/g;
		$str =~ s/__xtab_count__/$XTAB_LAST/g;
		
		# Ausgeben
		main::mprint($str);
	}
	return "$ssp::noinc";
}

# schaltet den Zugriff mit den Funktionen
# exec_sql_log, ReadSQLData auf eine andere Datenbank eines Clients um
sub useClientDB {
	my %params = @_;
	# target=client: Direktzugriff per DBI
	# target=clientgw: Zugriff per Gateway
	
	### Fehlerprüfungen
	## Momentan nur mysql!
	## Connect-String MUSS mit mysql: anfangen, da das so in uexec_sql erwartet wird!
	## Alles andere führt zu Verbindungsfehlern
	if (!($params{database} =~ /^mysql:/)) {
		#return (status => 0, errormsg => "Wert für database ($params{database}) ungültig! Muss mit mysql: oder odbc: anfangen.");
		$params{database} = 'mysql:' . $params{database};
	}	
	
	## Nur nötig wenn per GW zugegriffen werden soll
	if ($target eq 'clientgw') {
		if (!length($params{licensekey2})) {
			return (status => 0, errormsg => "Licensekey 2 nicht angegeben!");
		}
	
		if (!($params{scripturl} =~ /\/iboshop\.\w+$/)) {
			return (status => 0, errormsg => "Scripturl ($params{scripturl}) muss iboshop enthalten!");
		}
	}
	
	$main::m_database{target}		= $params{target};	
	$main::m_database{host}			= $params{host};	
	$main::m_database{port}			= $params{port};
	$main::m_database{uid}			= $params{uid};
	$main::m_database{pwd}			= $params{pwd};
	$main::m_database{database}		= $params{database};
	$main::m_database{licensekey2}	= $params{licensekey2};
	$main::m_database{scripturl}	= $params{scripturl};	
	return (status => 1, errormsg => '');
}

sub usePrivateDB {
	$main::m_database{target}		= 'private';
	$main::m_database{host}			= '';	
	$main::m_database{port}			= '';
	$main::m_database{uid}			= '';
	$main::m_database{pwd}			= '';
	$main::m_database{database}		= '';
	$main::m_database{licensekey2}	= '';
	$main::m_database{scripturl}	= '';
}

###############################################################################
## Bestimmt "Seitentyp"-Informationen zur aktuellen Seite
##	Parameter:
##		-
##  Rückgabe:
##		{				## Hash
##			pagetype,	## 	 -1 (FEHLER: unbekannte Seite)
##							|0 (Interne Seite) 
##							|1 (Verzeichnisseite)
##							|2 (Artikelseite)
##							|3 (Detailseite)
##							|11 (showwk Warenkorb anzeigen)
##							|12 (delwk Warenkorb löschen)
##							|13 (placecart bfüllen)
##							|14 (showcart Warenkorb anzeigen)
##							|15 (chgcart ändern)
##							|16 (chgzahl Zahlungsart)
##							|17 (chgzone Versandzone)	
##							|18 (showidfr Bestellhinweise)	
##							|19 (showidfr Bestellformular)	
##							|20 (impressum)	
##                          |101 (oderstep1 AltOrder Step1)
##                          |102 (oderstep2 AltOrder Step2)
##                          |103 (oderstep3 AltOrder Step3)
##                          |104 (oderstep4 AltOrder Step4)
##			pageid		## Seitennummer
##			msgtype     ## Meldungsseite
##						    |1 Fehlermelung
##							|2 Dankeseite 
##							|6 Keine Favoriten
##			rawpgid		## Seitennummer ($main::pgid), wegen Suche wo $main::pgid != 7
##		}
sub getCurrentPageInfo {
	my $ptype = 0;
	my $msgtype = -1;
	my $pgid = $ssp::pgid;
    
	## Seitenbereiche:
	## 0 				Verzeichnisseite
	## 1+ 				Interne Seite
	##						1: Login OK
	##						2: Login Fehler
	##						3: Login Eingang
	##						4: Bestellhinweise
	##						5: Favouriten
	##						6: Warenkorb
	##						7: Suchen
	##						8: Meldungen
	##						9: altorder
	## 10+				Verzeichnisseite | Artikelseite | Detailseite
	## 1200000000+		Verzeichnisseite
	## 1300000000+		Verzeichnisseite

    my $arg0 = $main::args[0];
    
	## Korrektur Suchergebnisseite (da Seitennummer=searchSUCHSTRING,FLAGS)
	if ($arg0 =~ /^search.*/) { 
		$pgid = 7;
	}
	
	if ($arg0 =~ /^showbyname(.*)/) {
        $pgid = get_pgid_byname($1);
    }
	
    ## Korrektur wenn etwas in den WK gelegt wird bei aktivierter Option "kein WK anzeigen..."
    if ($arg0 =~ /^placecart/ && $nocart) {
        $arg0 =~ s/^placecart//;
		## Warenkorb korrigieren, da main::pgid==0 wenn WK angezeigt wird.
    }
	if ($arg0 =~ /^showd.*/) {
		$ptype = 3;
	} elsif ($arg0 =~ /^(showwk|delwk|placecart|showcart|chgcart|chgzahl|chgzone|showidfr|impressum).*/) {
#		$pgid = 6;
		$ptype = 11 if ($arg0 =~ /^showwk/);
		$ptype = 12 if ($arg0 =~ /^delwk/);
		$ptype = 13 if ($arg0 =~ /^placecart/);
		$ptype = 14 if ($arg0 =~ /^showcart/);
		$ptype = 15 if ($arg0 =~ /^chgcart/);
		$ptype = 16 if ($arg0 =~ /^chgzahl/);
		$ptype = 17 if ($arg0 =~ /^chgzone/);		 
		$ptype = 19 if ($arg0 =~ /^showidfr/);		 
		$ptype = 18 if ($arg0 =~ /^showidfrpre/);	## aus 19 wird 18
        $ptype = 20 if ($arg0 =~ /^impressum/);
	} elsif ($arg0 =~ /^orderstep(\d).*/) {
		$pgid = 9;
		$ptype = 100 + $1; # Altorder Step1 - Step4
	} elsif ($arg0 =~ /^order.*/) {
		## Medung nach Bestellung Warenkorb korrigieren, da main::pgid==0 wenn WK angezeigt wird.
		$pgid = 8;
		$msgtype = $main::g_msgtype;
	} elsif ($pgid == 0) {
		# Startseite
		$ptype = 1;
	} elsif (($pgid >= 10) && ($pgid < 1200000000)) {
		if (scalar(@main::ref_pages)) {	## Unterseiten vorhanden?
			$ptype = 1; ## Verzeichnisseite
		} else {
			$ptype = 2; ## Artikelseite
		}
	} elsif (($pgid >= 1200000000) && ($pgid < 1399999999)) {
		$ptype = 1;
	}
	
#	main::plog "+++$main::args[0]+++ pt: $ptype mt: $msgtype pi: $pgid\n";
	my $rawpgid;
	if ($main::subpage) { ## Fortsetzungseiten ?
		$rawpgid = "$main::pgid!$main::subpage";
	} else {
		$rawpgid = $main::pgid;
	}
	return ( pagetype => $ptype, pageid => $pgid, msgtype => $msgtype, rawpageid => $rawpgid);
}

# Formulardaten für Ausgabe quoten
sub qform {
	my $value = $_[0];
	$value =~s/</&lt;/g; 
	$value =~s/>/&gt;/g;
	$value =~s/"/&quot;/g; 
	$value =~s/'/&#39;/g;
	return $value;
}

# für DB quoten
sub qdb {
	return main::qdb(shift);
}

sub getTaxes {
    return ($main::g_val_add_tax[0],$main::g_val_add_tax[1],$main::g_val_add_tax[2]);
}


sub getCurrency {
    return cart_read_var("curc");
}


sub getChildCategoriesRecursive {
    my $catid = shift;
    my $pHashOut = shift;
    
    if (!$catid) {
        main::plog("D, ssp::getChildCategoriesRecursive for Page 0 not allowed.\n");
    } else {
        main::getChildCategoriesRecursive($catid, $pHashOut);
    }
}

sub is_netto {
    return ($main::h_ust_netto_preise);
}

# URL der aktuellen Seite
# $without_sessionid =  1 entfernt die Session
sub pageurl {
	my $without_sessionid = shift;
	my $e = qform($ENV{'QUERY_STRING'});
	my $url ="$xxpath?"; 
	if ($without_sessionid > 0) {
		$e =~ s/$main::key//g;  	
	} 
	$url .=  $e;
}

sub getItemsPerPage {
    my ($ipp, $mode) = split(/,/, cart_read_var("_ipp"));
    
    if (int($ipp) > 0) { return int($ipp); }
    if (!length($ipp)) { return $main::g_itemsperpage_default; }
    if ($ipp eq '0' && defined($main::g_itemsperpage_selectable{'0'})) { return $ipp; }
    
    return $main::g_itemsperpage_default;
}

sub setItemsPerPage {
    my $newval = int(shift);
    my $newmode = shift || 'items';
    cart_write_var("_ipp", $newval . "," . $newmode);
}

sub getItemsPerPageOptions {
    return (sort {$a <=> $b} keys(%main::g_itemsperpage_selectable));
}

# Gibt die statischen URLs für Artikel / Seiten zurück.
# Suche erfolgt per variabler Parameterangabe, mindestens eine Filterbedingung muss angegeben werden.
# Falls Dateien durch den alten SB erzeugt wurden, und diese in die Tabelle STATICURLSSB importiert wurden, 
# werden diese Datensätze als Erstes zurückgegeben und danach dann die neuen URLS.
# IN:
#   $pParams->{
#       itemid => ...,
#       pgid => ...,
#       subcatid => ...,
#       subpage => ...
#   }
# OUT:
#   @(
#       {   itemid      => 'item123',           (Artikelnummer)
#           pgid        => 1100,                (Seitennummer)
#           subcatid    => -1,                  (Subkatalog-ID)
#           subpage     => 0,                   (Unterseite)
#           url         => 'test.html',         (Statischer Link )
#           cmd         => 'show1234,           (Paremeter für iboshop.cgi?)
#           src         => 'old' | 'new'        (old: Link vom alten SB, new: Link vom neuen Static Builder MRW
#       },
#       [+evtl weitere Datensätze]
#   )

sub get_static_urls {
    my $pParams = shift;
    return () if (!defined &Ibostatic::_get_static_urls_for_item);
    # wird in iboshop.cgi eingebunden, ist also auch hier verfügbar...
    return Ibostatic::_get_static_urls_for_item($pParams);
}

# String für Suchkategorie aus Liste von Feldnamen erzeugen
# Bsp:
### my $str = ssp::get_suchkategorie(qw/ITEMID DESCR ERG1 ZTEXT DETAIL ERG4 VTITEL UESSEITE FILME SUCHEN FREMDART EAN/);
sub get_suchkategorie {
    my %searchfields = map {$_ => 1 } @_;
    
    my $nID = 0;
    my @arr_items = (0,0,0,0,0,0,0,0);
    my @arr_variants = (0,0,0,0,0,0,0,0);
    
    # Standardfelder
    $arr_items[0] = 1 if ($searchfields{ITEMID});
    $arr_items[1] = 1 if ($searchfields{DESCR});
    $arr_items[2] = 1 if ($searchfields{ERG1});
    $arr_items[3] = 1 if ($searchfields{ERG2});
    $arr_items[4] = 1 if ($searchfields{ZTEXT});
    $arr_items[5] = 1 if ($searchfields{DETAIL});
    $arr_items[6] = 1 if ($searchfields{ERG3});
    $arr_items[7] = 1 if ($searchfields{ERG4});
    
    # Benutzerdef. Felder
    foreach my $field (@main::extitemname) {
        push(@arr_items, ($searchfields{$field} ? 1 : 0));
    }
    foreach my $field (@main::extsitemname) {
        push(@arr_variants, ($searchfields{$field} ? 4 : 0));
    }
    
    my $res = "";
    while (scalar(@arr_items)) {
        my $fi = shift(@arr_items);
        my $fv = 0;
        
        if (scalar(@arr_variants)) {
            $fv = shift(@arr_variants);
        }
        
        $res .= ($fi + $fv) || "0";
    }
    
    return $res;
}

sub do_not_print_headers {
	$main::do_not_print_headers = 1;
}

sub get_cmdln_arg {
	my $argnr = $_[0];
	my @arg = split(/,/,$main::QUERY);
	return $arg[$argnr];
}

sub get_merch_conf_values {
	return ($main::h_MinderKBis,
            $main::h_MinderKBetrag,
            $main::h_VersandKBis,
            $main::h_VersandKBetrag,
            $main::h_RabattAb,
            $main::h_RabattSatz);
}

sub is_mobile {
	if($ENV{'HTTP_USER_AGENT'} =~ /Android|webOS|iPhone|iPad|iPod|BlackBerry/i) {
		return 1;
	} else {
		return 0;
    }
}


return 1;