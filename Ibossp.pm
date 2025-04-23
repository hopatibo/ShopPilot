package ssp;

# Variable eines Artikles von der Artikleseite lesen
# Parameter: Name, Index
sub get_var_article {
	my $i = $_[1];
	my $n = 'main::' . $_[0]; 
	#benutzerdefinierte Var + ausgewählte Standard
	if (defined $$n[$i]) {return $$n[$i];}
	return "undefined";
} 

# Variable eines Varianten-Artikles von der Artikleseite lesen
# Parameter: Name, Index
sub get_var_varticle {
	my $i = $_[1];
	my $n = 'main::' . $_[0];
	#benutzerdefinierte Var + ausgewählte Standard
#	main::plog(";;;;;$main::sitem_id[$i]\n");
	if (defined 	$$n[$main::sitem_id[$i]] ) {
	   return $$n[$main::sitem_id[$i]];
	} elsif ( $n eq "main::id" ) { # Artikelnummer
	   return $main::itemid[$main::sitem_id[$i]];
	}
	return "undefined";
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
	if (defined $$n[$i]) {return $$n[$i];}
	return "undefined";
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


# Variable eines eingeloggten Benutzers lesen
sub get_var_user {
	my $n = $_[0]; 
	if (defined $main::my_ivalue{$n}) {return $main::my_ivalue{$n};}
	elsif (defined ${"main::my_$n"}) {return ${"main::my_$n"};}
	else {return "undefined";}
}

# Variable aus dem Warenkorb lesen
sub get_var_cart {
	my $n = $_[0]; 
	my $i = $_[1];
	#benutzerdefinierte Var + ausgewählte Standard
	if ($n eq 'preis') {$n = "main::cprice";}
	elsif ($n eq 'anzahl') {$n = "main::product_cnt";}
	elsif ($n eq 'produkt') {$n = "main::cdesc";}
	elsif ($n eq 'id') {$n = "main::product_id";}
	else { $n = 'main::cex' . $n;}
	if (defined $$n[$i]) {return $$n[$i];}
	else {return "undefined";}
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
	else  {return "undefined";}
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
	if ($cmd eq 'search') {
		my $words;
		my $kategorie;
		my ($von,$bis);
		## Suchsting "dies ist ein string:01010110:10:100"
	    ($words,$kategorie,$von,$bis) = split(':',$arg1);
		my @w;
		(@w) =  split(/ /,$words);
		
		if ($kategorie eq '') { $kategorie = "01000000";}


		main::searchssp($kategorie,$von,$bis,
			$w[0],$w[1],$w[2],$w[3],$w[4],$w[5],$w[6],$w[7],
			"$templ","main::out");


	}
	if ($cmd eq 'csearch') {
		my $words;
		my $kategorie;
		my ($von,$bis);
		## Suchsting "132321,a23424,FGH_V34,676-4488d:01010110:10:100"
		## Kommaseparierte Wörter (Artikel Nr.)
	    ($words,$kategorie,$von,$bis) = split(':',$arg1);
		
		if ($kategorie eq '') { $kategorie = "01000000";}


		main::searchssp($kategorie,$von,$bis,$words,
			'','','','','','','',
			"$templ","main::out",1);

	}
	restore_globals();
	my $x = join('',@main::out);
	main::mprint($x);
}

sub save_globals {
	$prod_save = $main::prod;
	$subpage_save = $main::subpage;
	$subpage_save = $main::subpage;
	$items_per_page_save = $main::items_per_page;
	$main::prod  = 0;
	$main::subpage = 0;
	$main::items_per_page = 0;
	# nur für Artikeldaten
	foreach my $n (@main::globalitemlistnames) { 
		my $save = "save_$n";
		my $source = "main::$n";
		@$save = @$source;
		@$source =();
	 }
}

sub restore_globals {
	$main::prod = $prod_save;
	$main::subpage = $subpage_save;
	$main::items_per_page =$items_per_page_save;
	foreach my $n (@main::globalitemlistnames) { 
		my $save = "save_$n";
		my $source = "main::$n";
		@$source = @$save;
		@$save =();
	 }
}

# Variablen des Subkatalogs
sub get_var_subcat {
	my $n = $_[0]; 
	#ausgewählte Standardvariablen
	if    (($n eq 'mysubkat') || ($n eq 'sid')) { $n = &main::get_subcat();}
	else  { return "undefined"; }
	return $n;
}

# Variablen eines Formulars
sub get_var_form {
	my $n = $_[0]; 
	if    (defined($main::FORM{$n})) {$n = $main::FORM{$n};}
	else  { return "undefined"; }
	return $n;
}

# Variable aus WK lesem
sub cart_read_var {
	my $label = $_[0];
    my $cart="$main::temp_cart_dir/$main::key";
#	plog "cart_get_var: $cart $label\n";
	open(CART, "<$cart"); 
	my @clines = <CART>; close CART;
	foreach $line (@clines) {
#		plog "refresh_form: $line\n";
		if ($line =~ /^$label$main::FD(.*)/) {
			return $1;
		}
	}
	return "undefined";
}

# Variable im WK speichern
sub cart_write_var {
	my $label = $_[0];
	my $value = $_[1];
	my (@clines,$line);
    my $cart="$main::temp_cart_dir/$main::key";
	
	open(CART, "<$cart"); 
	@clines = <CART>; close CART;
	my $i =0;
	my $k;
	my $found = 0;
	my $formdata = "$label$main::FD$value";

    foreach $line (@clines) {
 	    $line  =~ s/[\x00-\x1f]//g; ## CR,LF TBAS entfernen 
		## überschreiben
		if ($line =~ /^$label/) {
			$clines[$i] =$formdata;
			$found = 1;
		}
		++$i;
	}
	if (!$found) { ## neu eintragen
		push(@clines,$formdata);
	}
	## update cart
	open(CART, ">$cart") 
		||  &ack_sys_err("136 $cart doesn't exist and I can`t create it $!\n"); 
	foreach $line (@clines) {
 		   print CART "$line\n";
	}
	close(CART);

}

sub exec_sql {
	my $sqlstr = $_[0];
	my $nolog  = $_[1];
#	trace($sqlstr);
	require Ibodata;
	return main::exec_sql($sqlstr,$nolog);
}

# Variablen eines GET Aufrufs
# 3 = Detailartikel
sub get_var_httpget {
	my $n = $_[0]; 
	if    ($n == 3) {$n = $main::prod;}
	elsif ($n == 1) {$n = $main::args[0];}
	elsif ($n == 4) {$n = $main::args[3];}
	else  { return "undefined"; }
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
	$t = sprintf("%02d.%02d.%4d %d:%02d.%02d",$mday,$mon,$year,$hour,$min,$sec);
	return $t;	
}


$xxpath  = $main::xxpath;
$xxsession = $main::key; ## funktioniert nur, wenn per require geladen



return 1;
























