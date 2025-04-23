#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
#! 
#! Copyright (c)  2000-2007 by IBO Internet Software, All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany

package ssp;

require Ibodata;

$undefined = "undefined";
$noinc	   = "noinc";
$xxpath  = $main::xxpath;
$xxspath  = "$main::sec_script_home/!IBOSHOP!"; ## SSL
$xxsession = $main::key; ## funktioniert nur, wenn per require geladen
$liveview = $main::liveview;
$catalog_home = $main::catalog_home;
$catalog_abs = $main::catalog_abs;
$sec_catalog_abs = $main::sec_catalog_abs;
$pgid = $main::pgid; 
$host = $main::host;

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
	$i = $main::PGIDS_PAGEINDEX{$i}; ## index der Seite
#	main::plog "D,$i|$n|$$n[$i]\n";
	#benutzerdefinierte Var + ausgewählte Standard
	if (exists $$n[$i]) {return $$n[$i];}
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


# Anzahl Positionen im Warenkorb
sub get_cart_items {
	return $#main::cprice;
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

# Kunden Rabatt 
sub get_cart_myrabatt {
	return $main::myrabattbetrag;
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
#	main::plog("get_var_user: $n" . ${"main::my_$n"} . "\n"); 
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
	elsif ($n eq 'produkt')  {$qn = "main::cdesc";}
	elsif ($n eq 'hprodukt') {$qn = "main::chdesc";}
	elsif ($n eq 'anzahl')   {$qn = "main::product_cnt";}
	elsif ($n eq 'image')   {$qn = "main::cimage";}
	elsif ($n eq 'id') {$qn = "main::product_id";}
	elsif ($n eq 'rawid') {$qn = "main::raw_product_id";}
	else { $qn = 'main::c' . $n;}
	if (exists $$qn[$i]) {return $$qn[$i];}
	else { $qn = 'main::cex' . $n;}
	if (exists $$qn[$i]) {return $$qn[$i];}
	else { $qn = 'main::ccartident_' . $n;}
	if (exists $$qn[$i]) {return $$qn[$i];}
	else {return $undefined;}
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
	elsif ($n eq 'himpressum')   {$n = $main::h_name;}
	elsif ($n eq 'hemail')		 {$n = $main::h_email;}
	elsif ($n eq 'subcatid')	 {$n = $main::h_subcatid;}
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

sub embedded {
	my $cmd=$_[0];		## Kommando
	my $templ = $_[1];  ## Template
	my $arg1 = $_[2];   ## Artikelnr/Suchstring/Seitennummer
	@main::out=();      ## Ausgabe
	save_globals();
	if ($cmd eq 'showwk') {
		main::showcartssp("$main::catalog_home/$templ",'','',"main::out",0,1);
	}
#	if ($cmd eq 'showd') {
#		main::showd("","","",$arg1,"$main::catalog_home/$templ","main::out");
#	}
	if ($cmd eq 'show') {
		main::show($arg1,"","","","$main::catalog_home/$templ","main::out");
	}
	my $excl;
#	main::plog "eeeee: $main::args[0],$main::args[1],$main::args[2],$main::args[3],$prod\n";
	if ($main::args[0] =~ /^showd/) { ## Auf Detailseiten Detailartikel ausschließen 
		$excl = $main::args[2];
	}

	if ($cmd eq 'search') {
		my $words;
		my $kategorie;
		my ($von,$bis,$fid,$sdir,$sort);
		## Suchsting "dies ist ein string:01010110:10:100:1:1:450"
	    ($words,$kategorie,$von,$bis,$fid,$sdir,$sort) = split(':',$arg1);
		my @w;
		(@w) =  split(/ /,$words);
	
#		foreach $i (keys(%main::FORM)) {
#			main::plog "eeeee: $i = $FORM{$i}\n";
#		}
		if (exists($main::FORM{'sortierfeld'})) {
		    $fid  = int($main::FORM{'sortierfeld'}); 
			$sdir = int($main::FORM{'sortierrichtung'});
			main::cart_write_var("sord","$fid:$sdir"); 		
		}
		if (!exists($main::FORM{'sortierfeld'})) {
			if (!length($fid)) {
				my $line = main::cart_read_var("sord");
				if (length($line)) {
				($fid,$sdir)= split(":",$line);
				}
			}
			$FORM{'sortierfeld'} = $fid;
			$FORM{'sortierrichtung'} = $sdir;
		}
	
		if ($kategorie eq '') { $kategorie = "!SEARCHFLAGS!";}


		main::searchssp($kategorie,$von,$bis,
			$w[0],$w[1],$w[2],$w[3],$w[4],$w[5],$w[6],$w[7],
			"$templ","main::out",0,$excl,$fid,$sdir,$sort);

	}
	if ($cmd eq 'csearch') {
		## Suchsting "132321,a23424,FGH_V34,676-4488d:01010110:10:100"
		## Kommaseparierte Wörter (Artikel Nr.)
	    my ($words,$kategorie,$von,$bis,$sortcol,$sortorder) = split(':',$arg1);
		
		if ($kategorie eq '') { $kategorie = "!SEARCHFLAGS!";}

		main::searchssp($kategorie,$von,$bis,$words,
			'','','','','','','',
			"$templ","main::out",1,$excl,$sortcol,$sortorder);

	}
	restore_globals();
	my $x = join('',@main::out);
	main::mprint($x);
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
	$main::key = $_[0];
}

sub get_mailprog {
	return $main::mailprog;
}

sub save_globals {
	$prod_save = $main::prod;
    $pgid_save = $main::pgid;	
    $pg_save   = $main::pg;	
	$subpage_save = $main::subpage;
	$items_per_page_save = $main::items_per_page;
	$i_itemcnt_save = $main::i_itemcnt;
	$i_itemcntstart_save = $main::i_itemcntstart;
	$main::prod  = 0;
	$main::subpage = 0;
	$main::items_per_page = 0;
	$g_xp_save = $main::g_xp; ## Ausgabe mit main::mprint;
	# nur für Artikeldaten
	foreach my $n (@main::globalitemlistnames) { 
		my $save = "save_$n";
		my $source = "main::$n";
#		main::plog("XXXX: @$source\n");
		@$save = @$source;
		@$source =();
	 }
}

sub restore_globals {
	$main::prod = $prod_save;
    $main::pgid = $pgid_save;	
    $main::pg = $pg_save;	
	$main::subpage = $subpage_save;
	$main::items_per_page =$items_per_page_save;
	$main::i_itemcnt = $i_itemcnt_save;
	$main::i_itemcntstart =  $i_itemcntstart_save; 
	$main::g_xp = $g_xp_save; ## Ausgabe mit main::mprint;
	foreach my $n (@main::globalitemlistnames) { 
		my $save = "save_$n";
		my $source = "main::$n";
		@$source = @$save;
#		main::plog("XXXX2: @$source\n");
		@$save =();
	} ## Variablen neu vorbelegen
	main::setStatusi();
	main::setStatusp();
}

# Variablen des Subkatalogs
# mysubcat -> Nr des Subkatalogs, -1 = Hauptkatalog
sub get_var_subcat {
	my $n = $_[0]; 
	#ausgewählte Standardvariablen
	if    (($n eq 'mysubkat') || ($n eq 'sid')) { $n = &main::get_subcat();}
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

sub cart_refresh_form {
    my $cart=$main::temp_cart_dir . "/" . $main::key;
	main::refresh_form($cart); ## zusätzliche Daten holen
};

sub cart_refresh_form_to_hash {
	my $orderid = $_[0]; ## Bestellnummer
	my $href = $_[1]; ## Referenz auf Hash
	my ($carttext, $osessionid) = main::get_old_cart($orderid);
	main::refresh_form_to_hash($carttext,$href); ## Formulardaten in Hash ablegen
};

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
#	main::plog("exec_sql\n");
#	trace($sqlstr);
	return main::exec_sql_log($sqlstr,$nolog);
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
	main::plog "T,,$str \n"; 
}

sub printtime {
	my $t = $_[0];
	($sec,$min,$hour,$mday,$mon,$year) = localtime($t); 
	$mon += 1; $year += 1900;
	$t = sprintf("%02d.%02d.%4d %02d:%02d.%02d",$mday,$mon,$year,$hour,$min,$sec);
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
##################################################################################
# W e b a c c e s s / DB Zugriff
##################################################################################

# liefert die Werte der letzten Query
sub get_var_db {
	my $n = $_[0];  # name
	my $i = $_[1];  # index 
	$n = "main::rd_$n";
#	main::plog("Index: $i Name: $n " . $$n[$i] . "\n");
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
	
	$query .= $ordercols . qq{!PREFIX!USROL.NAME, !PREFIX!USROL.FIRMA
 FROM ((!PREFIX!ORDERS INNER JOIN !PREFIX!USROL ON !PREFIX!ORDERS.KUNDENNR = !PREFIX!USROL.KUNDENNR)
 INNER JOIN !PREFIX!OITEMS ON !PREFIX!ORDERS.ORDERNR = !PREFIX!OITEMS.ORDERNR) 
 LEFT JOIN !PREFIX!ITEM ON !PREFIX!OITEMS.ITEMID = !PREFIX!ITEM.ITEMID WHERE  $where 
 GROUP BY $ordercols !PREFIX!USROL.NAME, !PREFIX!USROL.FIRMA
 ORDER BY !PREFIX!ORDERS.OTIME DESC};

	$read = readSQLData($query,@COL_ORDERS, "NAME", "FIRMA");
	return $read;
}

# O R D E R S für O L
# Abfrage der Bestelllungen
# Rückgabe Anzahl gelesenen Zeilen
sub db_query_orders_ol {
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
	chop($ordercols); ## letztes blank entfernen
	chop($ordercols); ## letztes Komma entfernen
	
	$query .= $ordercols . qq{
 FROM (ORDERS INNER JOIN !PREFIX!OITEMS ON !PREFIX!ORDERS.ORDERNR = !PREFIX!OITEMS.ORDERNR) 
 LEFT JOIN !PREFIX!ITEM ON !PREFIX!OITEMS.ITEMID = !PREFIX!ITEM.ITEMID WHERE $where 
 GROUP BY $ordercols 
 ORDER BY !PREFIX!ORDERS.OTIME DESC};

	$read = readSQLData($query,@COL_ORDERS);
	return $read;
}


# O R D E R S
# Tabelle ORDERS updaten
sub db_update_orders {
	my $orderid = main::qdb($_[0]);      ## Primärschlüssel
	my @colvals = @_[1..$#_]; ## abwechselnd col values 
	# ist val = undefined wird das Werte Paar übersprungen
	my @integervals = ('STATUS'); ## Integercolumns
	
	my @res = buildSetString($#colvals+1, @colvals, $#integervals+1, @integervals);
	my $str = $res[0];

	return exec_sql("UPDATE $main::t_orders SET $str WHERE ORDERNR = $orderid"); 
}

# Bestellung und Positionen löschen 
sub db_delete_orders {
	my $orderid = main::qdb($_[0]);      ## Primärschlüssel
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
	my $ordernr = main::qdb($_[0]);
	my $position = main::qdb($_[4]);
	
	## Alle notwendigen Parameter vorhanden?
	if (!length($ordernr)) { main::syserr("ssp::db_delete_oitems: missing parameter 'ordernr'"); }
	if (!length($position)) { main::syserr("ssp::db_delete_oitems: missing parameter 'position'"); }
	
	## Statement bilden
	my $query = qq|
		DELETE FROM $main::t_oitems
		WHERE
			ORDERNR=$ordernr AND 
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
	
	$query .= qq{!PREFIX!OITEMS.ORDERNR, !PREFIX!OITEMS.POSITION, !PREFIX!OITEMS.ITEMID, !PREFIX!ITEM.DESCR, !PREFIX!USROL.NAME,
				 !PREFIX!USROL.FIRMA, !PREFIX!USROL.KUNDENNR FROM ((!PREFIX!ORDERS
				 INNER JOIN !PREFIX!USROL ON !PREFIX!ORDERS.KUNDENNR = !PREFIX!USROL.KUNDENNR)
				 INNER JOIN !PREFIX!OITEMS ON !PREFIX!ORDERS.ORDERNR = !PREFIX!OITEMS.ORDERNR)
				 LEFT JOIN !PREFIX!ITEM ON !PREFIX!OITEMS.ITEMID = !PREFIX!ITEM.ITEMID WHERE $where};

	my $read = readSQLData($query,@COL_OITEMS, "ORDERNR", "POSITION", "ITEMID", "DESCR", "NAME", "FIRMA", "KUNDENNR");
	##main::plog("QUERY! ($read) | $query\n");
	return $read;
}


# O I T E M S _ O L
# Abfrage der Bestellpositionen
# Rückgabe Anzahl gelesenen Zeilen
sub db_query_oitems_ol {
	my $where = $_[0];	## Where Bedingung wird mitgegeben
	if (($where eq $ssp::undefined) || (!length($where))) { $where = "1=1"; }
	
	my $query = "SELECT DISTINCT ";
	my $i = 0;
	foreach my $col (@COL_OITEMS) {
		$query .= "!PREFIX!OITEMS.$col";
		$i++;
		$query .= ", ";
	} 
	
	chop($ordercols); ## letztes blank entfernen
	chop($ordercols); ## letztes Komma entfernen

	$query .= qq{!PREFIX!OITEMS.ORDERNR, !PREFIX!OITEMS.POSITION, !PREFIX!OITEMS.ITEMID, !PREFIX!ITEM.DESCR  
				 FROM (!PREFIX!ORDERS
				 INNER JOIN !PREFIX!OITEMS ON !PREFIX!ORDERS.ORDERNR = !PREFIX!OITEMS.ORDERNR)
				 LEFT JOIN !PREFIX!ITEM ON !PREFIX!OITEMS.ITEMID = !PREFIX!ITEM.ITEMID WHERE $where};

	my $read = readSQLData($query,@COL_OITEMS, "ORDERNR", "POSITION", "ITEMID", "DESCR", "KUNDENNR");
	##main::plog("QUERY! ($read) | $query\n");
	return $read;
}





# Tabelle OITEMS updaten
sub db_update_oitems {
	my $orderid = main::qdb($_[0]);      ## Primärschlüssel
	my $position = main::qdb($_[1]);      ## Primärschlüssel
	my @colvals = @_[2..$#_]; ## abwechselnd col values 
	# ist val = undefined wird das Werte Paar übersprungen
	my @integervals = ('COUNT','PRICE'); ## Integercolumns
	
	my @res = buildSetString($#colvals+1, @colvals, $#integervals+1, @integervals);
	my $str = $res[0];

	return exec_sql("UPDATE $main::t_oitems SET $str WHERE ORDERNR = $orderid AND POSITION = $position"); 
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
	# ist val = undefined wird das Werte Paar übersprungen
	my @integervals = ("SID"); ## keine Integercolumns
	
	my @res = buildSetString($#colvals+1, @colvals, $#integervals+1, @integervals);
	my $str = $res[0];
	
	my $query = "UPDATE $main::t_item SET $str WHERE ITEMID = \'$itemid\' AND PGID = $pgid";

	##main::plog("--- UPDATE ITEM ---\n$query\n---------------\n");
	return exec_sql($query); 
}

# Artikel neu anlegen 
sub db_insert_item {
    my $scids = $_[0];      ## Subkatalog (0 = Hauptkatalog)
	my $itemid = $_[1];		## Primärschlüssel
	my $pgid = $_[2];		## Primärschlüssel
	my @colvals = @_[3..$#_]; ## abwechselnd col values 
	## ist val = undefined wird das Werte Paar übersprungen
	my @integervals = ('PGID', 'SID');## Integercolumns
	
#	main::plog("CV: @colvals\n");
	push(@colvals, ("ITEMID", $itemid, "PGID", $pgid));
##	main::plog("CV2: @colvals\n");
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
	my $query = "INSERT INTO $main::t_item (@cols) VALUES (@vals)";
	return exec_sql($query); 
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
	return exec_sql($query);
}

######### ITEM - OL ######################################################################## 
# Artikelabfrage
# Rückgabe Anzahl gelesenen Zeilen
sub db_query_item_ol {
	my $where = $_[0];	
	if (($where eq $ssp::undefined) || (!length($where))) { $where = "1=1"; }
	
	my $query = "SELECT DISTINCT ";
	my $i = 0;
	foreach my $col (@COL_ITEM) {
		$query .= "!PREFIX!$main::t_itemol.$col";
		$i++;
		$query .= ", ";
	}
	
	$query .= "!PREFIX!$main::t_itemol.ITEMID, !PREFIX!$main::t_itemol.PGID, !PREFIX!$main::t_itemol.MERCHID FROM !PREFIX!$main::t_itemol WHERE " . $where;

	return readSQLData($query,@COL_ITEM, "ITEMID", "PGID", "MERCHID");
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

######### U S R - OL ######################################################################## 
# Abfrage der Kunden
# Rückgabe Anzahl gelesenen Zeilen
sub db_query_usr_ol {
	my $where = $_[0];	
	if (($where eq $ssp::undefined) || (!length($where))) { $where = "1=1"; }
	
	my $query = "SELECT DISTINCT ";
	my $i = 0;
	foreach my $col (@COL_USR) {
		$query .= "!PREFIX!$main::t_usrol.$col";
		$i++;
		$query .= ", ";
	}
	
	$query .= "!PREFIX!$main::t_usrol.KUNDENNR FROM !PREFIX!$main::t_usrol WHERE " . $where;

	return readSQLData($query,@COL_USR, "KUNDENNR");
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
##                          |20 (impressum)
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
	##						9: (nicht vergeben)
	## 10+				Verzeichnisseite | Artikelseite | Detailseite
	## 1200000000+		Verzeichnisseite
	## 1300000000+		Verzeichnisseite

	## Korrektur Suchergebnisseite (da Seitennummer=searchSUCHSTRING,FLAGS)
	if ($main::args[0] =~ /^search.*/) { 
		$pgid = 7;
	}
	
	if ($pgid =~ /^byname(.*)/) {
		$pgid = get_pgid_byname($1);
	}
	
	## Warenkorb korrigieren, da main::pgid==0 wenn WK angezeigt wird.
	if ($main::args[0] =~ /^(showwk|delwk|placecart|showcart|chgcart|chgzahl|chgzone|showidfr|impressum).*/) {
#		$pgid = 6;
		$ptype = 11 if ($main::args[0] =~ /^showwk/);
		$ptype = 12 if ($main::args[0] =~ /^delwk/);
		$ptype = 13 if ($main::args[0] =~ /^placecart/);
		$ptype = 14 if ($main::args[0] =~ /^showcart/);
		$ptype = 15 if ($main::args[0] =~ /^chgcart/);
		$ptype = 16 if ($main::args[0] =~ /^chgzahl/);
		$ptype = 17 if ($main::args[0] =~ /^chgzone/);		 
		$ptype = 19 if ($main::args[0] =~ /^showidfr/);		 
		$ptype = 18 if ($main::args[0] =~ /^showidfrpre/);	## aus 19 wird 18
        $ptype = 20 if ($main::args[0] =~ /^impressum/);
	} elsif ($main::args[0] =~ /^order.*/) {
		## Medung nach Bestellung Warenkorb korrigieren, da main::pgid==0 wenn WK angezeigt wird.
		$pgid = 8;
		$msgtype = $main::g_msgtype;
	} elsif ($pgid == 0) {
		# Startseite
		$ptype = 1;
	} elsif (($pgid >= 10) && ($pgid < 1200000000)) {
		## Weiter untersuchen, da Katalogbereich
		if ($main::args[0] =~ /^showd.*/) { ## Detailseite
			$ptype = 3;
		} else {
			if (scalar(@main::ref_pages)) {	## Unterseiten vorhanden?
				$ptype = 1; ## Verzeichnisseite
			} else {
				$ptype = 2; ## Artikelseite
			}
		}
	} elsif (($pgid >= 1200000000) && ($pgid < 1399999999)) {
		$ptype = 1;
	}
	
#	main::plog "+++$main::args[0]+++ pt: $ptype mt: $msgtype pi: $pgid\n";
	
	return ( pagetype => $ptype, pageid => $pgid, msgtype => $msgtype, rawpageid => $main::pgid);
}

# Formulardaten für Ausgabe quoten
sub qform {
	return main::qform(shift);
}

# für DB quoten
sub qdb {
	return main::qdb(shift);
}

sub getTaxes {
    return ('!UST!', '!UST2!', '!UST3!');
}

sub is_netto {
    return ($main::h_ust_netto_preise);
}

# URL der aktuellen Seite
# $without_sessionid =  1 entfernt die Session
sub pageurl {
	my $without_sessionid = shift;
	my $e = qform($ENV{'QUERY_STRING'});
	my $url ="$xxpath"; 
	if ($without_sessionid > 0) {
		$e =~ s/$main::key//g;  	
	} 
	$url .=  $e;
}

return 1;