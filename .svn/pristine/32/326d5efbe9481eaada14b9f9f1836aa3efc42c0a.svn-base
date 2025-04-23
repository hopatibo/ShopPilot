
use LWP;
$ua = LWP::UserAgent->new;

sub mysbuild {
	if ($key == int("63930")) {
		## $prod = HändlerID für Erweiterung
		startprocessing();
	}
	else {
		&syserr("735 Operation not allowed.<br>Notification has been sent to webmaster.\n"); 
	}
}


%PAGE_NAME =();
%UNIQUE_NAME =();


# $_[0] = URL
sub GetUrl {
    my $url = "$_[0]$_[1]";
    print "URL:$url<br>\n";
    $req = HTTP::Request->new(GET,$url);
    $resp =  $ua->request($req);
    if (!$resp->is_success) {
		print("Error in requesting $url<br>\nErrcode: $resp->code:$resp->message<br>\n");
	}
    return $resp->content();

} 

$count = 0;
$linkliste = 0;
@linkliste = ();

# $_[0] = Datei
sub  msg_open_fehler {
	my $datei = $_[0];

	print "<b>Achtung:</b> $datei kann nicht erstellt werden<br>\n";
	print "Prüfen Sie die Pfadeinstellungen und die Datei- / Verzeichnisrechte.<br>\n";
	print "<p><b>Der aktuelle Lauf des Static Builder wird abgebrochen!</b></p>";
	exit;
}

sub parse_last {
	my $surl = $_[0];
	my $pg	 = $_[1];
	my @out  = ();
	my $ln;
	my $link_text;

	if (defined $UNIQUE_NAME{"index"}) {
	  return 0;
	}

	if (($count%5)==0) {sleep(1);}
	++$count;

	my @text  = split("\n",GetUrl($surl,$pg));
	print "Start-Seite: $pg <br>\n";
	print "erstelle Datei: $g_sdir/index.html<br>\n"; 
	foreach $ln (@text) {
	    if ($ln =~  /<title>(.*)<\/title>/i) {
			if (length($1)) {
			    $link_text = $1;
			} else {
				$link_text = "page$pg";
			} 
	    }

	    if ($ln =~ /^(.*)href\s*=\s*"(.+)iboshop.(cgi\?|pl\?)(showd((\w|!)+)),\d*,((\w|-)*)"(.*)$/i) {
			my $pre = "$1 href=\"$g_sdirurl/";
			my $post= ".html\"$9\n";
			#statischen Namen aus Liste holen
			my $pg = "d$5,,$7";
			my $name = $PAGE_NAME{$pg};
			$ln = $pre . $name . $post;
	    }

		# mehrfache Links in einer Zeile
	    # zweimal weil bei __catalog__ zwei links / weitere Seiten
		while ($ln =~/^(.*)href\s*=\s*"(.+)iboshop.(cgi\?|pl\?)show(\d*),\d*,?(\d*)"{1}(.*)/i) {
			my $pre = "$1 href=\"$g_sdirurl/";
			my $post= ".html\"$6\n";
			#statischen Namen aus Liste holen
			my $pg = $4 . ",," . $5;
			my $name = $PAGE_NAME{$pg};
			$ln = $pre . $name . $post;
	    }
        # Session ID's entfernen
		my $null="0";  ## Session ID zur Unterscheidung von Artikelnummer verlängert
	    $ln =~ s/,\d\d\d\d\d\d\d\d\d\d+/,$null/g;
	    push (@out,"$ln\n");
	}
	my $datei = "$g_sdir/index.html";
	if (!( open(OUT,">$datei") )) {
			msg_open_fehler("$datei");
	}
	print OUT @out;
	close OUT;
	print "speichern: <a href=\"$script_home/$g_sdirurl/index.html\" target=\"__new\">index.html</a><br>\n";

	if (($countfiles%5)==0) {sleep(1);}
	++$countfiles;

    if ($linkliste) {
		$link_text = "<a href=\"$script_home/$g_sdirurl/index.html\" target=\"__new\">$link_text</a><br>\n";
		push (@linkliste,$link_text);
	}

    if (0) {
		print "erstelle Datei: $g_sdir//index.html<br>\n"; 
		my $datei = "$g_sdir//index.html";
		if (!( open(OUT2,">$datei") )) {
			msg_open_fehler("$datei");
		}
		print OUT2 @out;
		close OUT2;
		print "speichern: <a href=\"$script_home/$g_sdirurl//index.html\" target=\"__new\">index.html</a><br>\n";
		
		if (($countfiles%5)==0) {sleep(1);}
		++$countfiles;

		if ($linkliste) {
			$link_text = "<a href=\"$script_home/$g_sdirurl//index.html\" target=\"__new\">$link_text</a><br>\n";
			push (@linkliste,$link_text);
		}

	}

	return 1;
}


sub parse {
	my $surl = $_[0];
	my $pg	 = $_[1];
	my @out  = ();
	my $ln;
	my $link_text;   # fuer Ausgabe in Linkliste
	my $title_found = 0; # Title-Tag ok?

	if (defined $PAGE_NAME{$pg}) {return $PAGE_NAME{$pg}};

	if (($count%5)==0) {sleep(1);}
	++$count;

	my @text  = split("\n",GetUrl($surl,$pg));
	print "Seite: $pg <br>\n";
	foreach $ln (@text) {
	    if ($ln =~  /<title>(.*)<\/title>/i) {
		    my $name;
			$title_found = 1;
			if (length($1)) {
			    $link_text = $1;
				$name = rtb2($1);
			} else {
				$name ="page$pg";
				$link_text = $name;
			} 
			if (defined $UNIQUE_NAME{$name}) {
				$name .= ",p$pg"; ## p =  damit diese nicht als SessionIDs genommen werden
			}
			$PAGE_NAME{$pg} = $name;
			$UNIQUE_NAME{$name} = 1;
			print "erstelle Datei: $PAGE_NAME{$pg}.html<br>\n"; 
	    }
	    if ($ln =~ /^(.*)href\s*=\s*"(.+)iboshop.(cgi\?|pl\?)(showd((\w|!)+)),\d*,((\w|-)*)"(.*)$/i) {
			my $pre = "$1 href=\"$g_sdirurl/";
			my $post= ".html\"$9\n";
			my $name = parse($surl,"d$5,,$7");
			$ln = $pre . $name . $post;
	    }

		# mehrfache Links in einer Zeile
	    # zweimal weil bei __catalog__ zwei links / weitere Seiten
		while ($ln =~/^(.*)href\s*=\s*"(.+)iboshop.(cgi\?|pl\?)show(\d*),\d*,?(\d*)"{1}(.*)/i) {
#			print "$1|$2|$3|$4|$5|$6|$7|$8|$9\n";
#			print "<pre>|$4|$5|$6|</pre>\n";
			my $pre = "$1 href=\"$g_sdirurl/";
			my $post= ".html\"$6\n";
			my $name = parse($surl,$4 . ",," . $5);
			$ln = $pre . $name . $post;
	    }
#	    if ($ln =~ /^(.*)href\s*=\s*"(.+)iboshop.(cgi\?|pl\?)show(\d*),\d*,? .*">(.*)/i) {
#			print "$1|$2|$3|$4|$5|$6|$7|$8|$9\n";
#			my $pre = "$1 href=\"$g_sdir/";
#			my $post= ".html\">$5\n";
#			my $name = parse($surl,$4);
#			$ln = $pre . $name . $post;
#	    }
        # Session ID's entfernen
		my $null="0";  ## Session ID zur Unterscheidung von Artikelnummer verlängert
	    $ln =~ s/,\d\d\d\d\d\d\d\d\d\d+/,$null/g;
	    push (@out,"$ln\n");
#	    print "-->$ln\n";
	}
	if (!$title_found) {
		print "<p><b>Achtung:</b> Es wurde kein Titel gefunden, \n";
		print "die statische Seite kann nicht erzeugt werden!<br>\n";
		print "Prüfen Sie die Vorlage von $surl$pg<br>\n";
		print "Mögliche Fehlerursache:<br>\n";
		print " - HTML-Title fehlt<br>\n";
		print " - &lt;title&gt; &lt;/title&gt; steht nicht in einer Zeile<br>\n";
		print " - bei der Ersetzung eines ShopPilot Identifiers im HTML-Title wird ein Zeilenumbruch eingefügt</p>\n";
		print "<p><b>Der aktuelle Lauf des Static Builder wird abgebrochen!</b></p>";
		exit;
	}
	my $datei = "$g_sdir/$PAGE_NAME{$pg}.html";
	if (!( open(OUT,">$datei") )) {
			msg_open_fehler("$datei");
	}
	print OUT @out;
	close OUT;
	print "speichern: <a href=\"$script_home/$g_sdirurl/$PAGE_NAME{$pg}.html\" target=\"__new\">$PAGE_NAME{$pg}.html</a><br>\n";

	if (($countfiles%5)==0) {sleep(1);}
	++$countfiles;

    if ($linkliste) {
		$link_text = "<a href=\"$script_home/$g_sdirurl/$PAGE_NAME{$pg}.html\" target=\"__new\">$link_text</a><br>\n";
		push (@linkliste,$link_text);
	}

	return $PAGE_NAME{$pg};
}

# Datei mit allen links zu den statischen Dateien erzeugen
sub gen_linkliste {

	print "erstelle Datei: linkliste.html<br>\n"; 

	my $datei = "$g_sdir/linkliste.html";
	if (!( open(OUT,">$datei") )) {
			msg_open_fehler("$datei");
	}

    # HTML-Linkliste erzeugen
	print OUT "<HTML>\n";
	print OUT "<HEAD><TITLE>Linkliste</TITLE></HEAD>\n";

	print OUT "<BODY>\n";

	print OUT @linkliste;

	print OUT "</BODY></HTML>\n";
	close OUT;

	++$countfiles;

	my $link_text;
    $link_text = "<a href=\"$script_home/$g_sdirurl/linkliste.html\" target=\"__new\">linkliste.html</a><br>\n";
	print "speichern: $link_text";

}

# html/urlencode -> filenmane
sub rtb2 {
	my $x = $_[0];
	$x = lc($x);
    $x =~ s/%([a-fA-F0-9][a-fA-F0-9])/pack("C",hex($1))/eg;
    $x =~ s/&#([0-9][0-9][0-9]);/pack("C",$1)/eg;  ## z.B. &#228; -> ä
	$x=~s/&uuml;/ü/g;$x=~s/&Uuml;/Ü/g;$x=~s/&auml;/ä/g;
	$x=~s/&Auml;/Ä/g;$x=~s/&ouml;/ö/g;$x=~s/&Ouml;/Ö/g;
	$x=~s/&aring;/å/g;$x=~s/&Aring;/Å/g;
	$x=~s/&Oslash;/Ø/g;
	$x=~s/&szlig;/ss/g;
	$x=~s/&nbsp;/ /g;
	$x =~ s/<[^>]*>//g; ##HTML entf.
	$x =~ s/ /_/g; ## Leerzeichen
	$x =~ s/ä/ae/g;	$x =~ s/ü/ue/g; $x =~ s/ö/oe/g;
	$x =~ s/Ä/ae/g;	$x =~ s/Ü/ue/g; $x =~ s/Ö/oe/g;
	$x =~ s/ß/ss/g; 
	$x =~ s/å/aa/g; $x =~ s/Å/aa/g; 
	$x =~ s/Ø/o/g;
#	$x =~ tr/{}[]~(),+#"&;`´:.\/\\?*°/___________________________/; ## Sonderzeichenbehandlung siehe naechste Zeile
	$x =~ s/\W/_/g; ## nicht alphanumerische Zeichen ersetzen
	$x = substr($x,0,40); ## Länge beschränken
	return $x;

    ## neue Sonderzeichen, 
	## å Å &aring; &Aring; --> eretzen mit aa; aa
	## Ø &Oslash; --> ersetzen mit o
}

sub startprocessing {

	#determine the variables and their values
	print "Content-type: text/html\n\n";
	print "<h1>ShopPilot Static Builder</h1>\n";

	$g_sdirurl = '../'; $g_sdir = $g_sdirurl;

##	ASYNC:  $g_sdirurl = "$g_sdirurl = '../'; $g_sdir = $g_sdirurl;"; $g_sdir = $catalog_home . "_s"; 

##	NORMAL: $g_sdirurl = "$g_sdirurl = '../'; $g_sdir = $g_sdirurl;"; $g_sdir = $g_sdirurl; 
	
	
	$g_cgidir  = $r_s_h;
	$starturl  = "$script_home/iboshop.cgi?show";
 
	print "<h3>Parameter:<br>dyn cat: $catalog_home<br>static cat: $g_sdir<br>
			static url: $g_sdirurl<br>start: $starturl<br></h3>\n";

    # 1. dynamische Seiten rekursiv vollständig durchlaufen
	parse($starturl,"0,,");


	# 2. eine Seite des Shops als Startseite festlegen (nicht rekursiv)
	if (!parse_last($starturl,0)) {
		print("<b>Achtung:</b> index.html kann nicht erzeugt werden. Der Dateiname wird bereits verwendet!<br>\n");
    }

    # wenn gewünscht, automatisch Linkliste erzeugen
    if ($linkliste) {
		gen_linkliste();
	}
	print "<p><b>$countfiles Dateien generiert ... fertig !</b></p>";

}

return 1;
