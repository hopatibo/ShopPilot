#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
#! 
#! Copyright (c)  2000-2024 by IBO Internet Software, All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany


sub esdmain {
	my $pgid    = $_[0];
	my $key		= $_[1];
	my $prod	= $_[2];
	require "Ibocart.pm"; 
    if ($pgid eq "get") {
		  &$pgid($pgid,$key,$prod); 
	} else { 
		ack_sys_err("esd cmd not found: $pgid\n");
	}
}

sub get {
	my $key		= $_[1];
	my $prod	= $_[2];
	my $esdfile;

   	readCatalog("","\'$prod\'",2);
	if ($FORM{'esdoffset'} == 0) {
		$esdfile = @ESDFILE[0];
	} else { ## weitere ESD Files
	    my $n = int($FORM{'esdoffset'}); ## 1..9
		$esdfile = @{"ESDFILE$n"}[0];
	}
	
	if (length($esdfile)) {
		my $file = $catalog_home . "/" . $esdfile;
		open(TEST, "< $file")
		   ||  &syserr("24-9 $file doesn't exist $!\n");
		close TEST;

		$main::key = $key; ## alten Key wiederherstellen
		cart_get_formvars("pay");
		if ($FORM{$prod} > 0) {
			my $relpath =  $esdfile;
			my @pparts = split(/[\/\\]/,$relpath); ## Dateinamen extrahieren
			my $filename = $pparts[$#pparts];  
			my $ct = _getmimetype($filename);
			print "Content-type: $ct\n";
			print "Content-Disposition: attachment; filename=\"$filename\"\n";

			open(DOWNLOAD, "< $file");
			binmode DOWNLOAD;
			my ($d,$d,$d,$d,$d,$d,$d,$size)= stat(DOWNLOAD);  		    
			print "Content-length: $size\n\n";
			my $buffer,$len;
			binmode STDOUT; ## für Windows
			while (read(DOWNLOAD,$buffer,16000) > 0) { 
				print $buffer;
			}
			close DOWNLOAD;
#			print "Location: !SERVER!/!CATALOG_BASE!/$file\n\n";

		} else {
			message(lang::get("TEXT501"),lang::get("TEXT001"),0);
		}
	} else {
			syserr("144-1 no valid file defined\n");
	}
}
# wird aus ssp Modul aufgerufen. deshalb muss überall main:: verwenden 
sub get_serial {
	my $index	= $_[0];
	my $key		= $_[1];
	my $prod	= $_[2];
	my $serial = "--not found--";
   	$main::key = $key;
	my $keyfile = ssp::get_var_cart("LKEYFILE",$index);
	if (length($keyfile) && ($keyfile ne $ssp::undefined)) {
#		ssp::trace("$keyfile,$key,$main::gOrderId,$prod\n");
		$serial = _get_serial($index,$keyfile,$key,$main::gOrderId,$prod);
	}
	return $serial;
}


# wird aus ssp Modul aufgerufen. deshalb muss überall main:: verwenden 
sub get_today {
	return _getdatestr(1); #dateonly
}

# wird aus ssp Modul aufgerufen. deshalb muss überall main:: verwenden 
# Verfügbare Seriennummern zählen
sub get_serial_left {
	my $index = $_[0];
	my $file = ssp::get_var_cart("LKEYFILE",$index);
	my $ret = open(LIC, "< $file" . ".w"); 
	my $count = 0; 
	if ($ret) { ## im Ordner Store öffnen
		my @numbers = <LIC>;
		chomp(@numbers);
		my ($odate,$ordernr,$session);
		foreach my $ln (@numbers) {
			if ($ln =~ /#.*/) {next;}      # ignore comments
			if ($ln =~ /^(\s)*$/) {next;}   # skip blank lines
			($serial,$odate,$ordernr,$session) = split(/;/,$ln);
#			ssp::trace("left:$serial onr:$ordernr, ses:$session news:$newsession newo:$newordernr\n");
			if (length($ordernr) || length($session)) {
				next; #schon abgerufen
			}
			++$count;
#			ssp::trace("left2:$count\n");
		}
		close LIC;
	} else {
		return -1; # Fehler
	}
#	ssp::trace("left3:$count\n");
	return $count; 
}

# Serial aus Datei lesen und als benutzt austragen.
sub _get_serial {
	my $index	   = $_[0];
	my $filename   = $_[1];
	my $newsession = $_[2];
	my $newordernr = $_[3];
	my $prod       = $_[4]; 
	
	my $file = "$filename" . ".w";

	if ((-e $filename) && !(-e $file)) {# liegt kein Lizenzfile in Bearbeitung vor ?
		_activate($index,0,$prod);  # versuche neues zu aktvieren
	}
	my $serial;
	my ($ordernr,$session);

#	main::plog("file: $file\n");
	my $ret;
	$ret = open(LIC, "+< $file"); 
	if ($ret) { ## im Ordner Store öffnen
		flock(LIC,2);
		my @numbers = <LIC>;
		chomp(@numbers);
		my $count = -1; 
		my ($odate,$ordernr,$session);
		foreach $ln (@numbers) {
		    ++$count;
			if ($ln =~ /#.*/) {next;}      # ignore comments
			if ($ln =~ /^(\s)*$/) {next;}   # skip blank lines
			($serial,$odate,$ordernr,$session) = split(/;/,$ln);
#			ssp::trace("ser1:$serial onr:$ordernr, ses:$session news:$newsession newo:$newordernr\n");
			if (($ordernr eq $newordernr) && ($newsession eq $session)) {
				last; #schon vom gleichen Benutzer abgerufen, zurückgeben aber keine Neue
			}
			if (length($odate) || length($ordernr) || length($session)) {
				next; # schon genutzt
			} else {  # frei
				last;
			}
		}
		if (!length($serial)) { # es konnte keine ermittelt werden
			main::syserr("144-2 no serial avaliable\n");
		} 
		@numbers[$count] = join(";",($serial,_getdatestr(),$newordernr,$newsession));  

		seek(LIC,0,0);  # Go to start of the file 
		print LIC join("\n",@numbers) . "\n";
		flock(LIC,8);
		close LIC;

#		ssp::trace("get_serial: $count $#numbers\n");
		if ($count == $#numbers) { # war es die letzte Serial ?
			_activate($index,0,$prod);  # versuche neues zu aktvieren
		} 
		
#		ssp::trace("ser2:$serial onr:$ordernr, ses:$session news:$newsession newo:$newordernr\n");
	} else {
		main::syserr("144-2 could not open $file $!\n");
	}
	main::plog("D,ESD serial generated\n");
	return $serial;
}

sub _activate {
	my $index	= $_[0];
	my $prod	= $_[2];
	my $filename = ssp::get_var_cart("LKEYFILE",$index);
	if (length($filename) && ($filename ne $ssp::undefined)) {
		my $wfilen = $filename . ".w"; # workfile
		my $afilen = $filename . ".a"; # archivefile
		
		# Testen ob $filename . ".w" existiert
		# Wenn ja, Datei an $filename.a anhängen.
		if (-e $wfilen) {
			open(WFILE,"< $wfilen");
			open(AFILE,">> $afilen");
		
			print AFILE "------" . _getdatestr() . "\n";
			while(<WFILE>) {
				print AFILE $_;
			}
			close WFILE;
			close AFILE;
		}
		unlink $wfilen;
		# kopieren, wenn Keyfile existiert
		if (-e $filename) {
			open(KEYFILE,"< $filename");
			open(WFILE,"> $wfilen");
			while(<KEYFILE>) {
				print WFILE $_;
			}
			close WFILE;
			close KEYFILE;
			unlink $filename;
			main::plog ("D,ESD: activation of keyfile for $prod is successfull\n");
		} else {
			main::syserr("144-2 Can not copy Keyfile ($filename) to Store:  $!\n");
		}
	} else {
		main::syserr("144-3 Can not copy Keyfile ($filename) to Store  $!\n");
	}
}


sub _getdatestr {
	my $dateonly = $_[0];
	# determine the actual time
	my ($sec,$min,$hour,$mday,$mon,$year) = localtime(time); 
	$mon = $mon + 1; $year += 1900;
	if (!$dateonly) {
		return sprintf("%02d.%02d.%4d %02d:%02d:%02d",$mday,$mon,$year,$hour,$min,$sec);
	} else {
		return sprintf("%02d.%02d.%4d",$mday,$mon,$year);
	}
}

sub _getmimetype {
	my $file = $_[0];
	foreach my $tl (@mime) {
		my ($mt,$et) = split(/\s+/,$tl);
		if ($file =~ /$et$/) {return $mt;} 
	}
	return "x-msdos-program";
}


!CONTENT-TYPE!
#push(@mime,"application/mac-binhex40 hqx");
#push(@mime,"application/mac-compactpro cpt");
#push(@mime,"application/msword doc");
#push(@mime,"application/octet-stream bin");
#push(@mime,"application/x-msdos-program exe");
#push(@mime,"application/pdf pdf");
#push(@mime,"application/zip zip");

return 1;
