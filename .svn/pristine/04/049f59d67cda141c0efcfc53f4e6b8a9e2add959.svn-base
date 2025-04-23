#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
#! 
#! Copyright (c)  2000-2024 by IBO Internet Software, All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany

use LWP;
use DBI;
my $ua = LWP::UserAgent->new( agent => 'StaticBuilder/1.0' );

my $m_linkstartpage2htmlroot = 0;
my $m_domain = "";

my $STATICURLSSB = "!PREFIX!STATICURLSSB";
my $STATICURLSSB_TMP = "!PREFIX!STATICURLSSB_TMP";
my $m_buildTblSTATICURLS = !SB_USEMODREWRITE!;

sub mysbuild {
	if (int($main::args[1]) == int("!LICENSEKEY2!")) {
		## $prod = HändlerID für Erweiterung
		$session = 4711471147; ## GetNewKey();
# Accesstime auswerten, falls cart nicht vorhanden 0
		my $cart="$temp_cart_dir/$session";
 	    my  @result = stat($cart);
		my $mytime = time();
 	    my $timediff1 = ($mytime -  $result[8]);  #Zugriffszeitpunkt ist nicht überall verfügbar
 	    my $timediff2 = ($mytime -  $result[9]);  #Deshalb auch Änderungszeitpunkt berücksichtigen
	    if (($timediff1 < 60 ) || ( $timediff2 < 60 )) {
				&syserr("736 Static Builder may be running allready<br>Last action was before $timediff seconds<br>Please wait until completed.\n"); 
		}
		if ($result[8]) { ## Falls cart existiert		
			unlink $cart; ## alten WK löschen
		}
		startprocessing();
		delete_old_files("!SB_AGE_OF_FILES!");
	}
	else {
		&syserr("735 Operation not allowed.<br>Notification has been sent to webmaster.\n"); 
	}
}


%PAGE_NAME =();
%UNIQUE_NAME =();

$m_separator = "!SB_SEPARATOR!";
$m_maxlength = "!SB_MAXLENGTH!";
$m_opt_filenames = "!SB_OPTFILENAMES!";
$m_split_linklist = "!SB_SPLITLINKLIST!";
$m_split_linklist_int = "!SB_SPLITLINKLISTINT!";


# $_[0] = URL
sub GetUrl {
    my $url = "$_[0]$_[1]";
    print "URL:$url<br>\n";

    # 3 Versuche mit 5 sek Pause dazwischen um temporäre Fehler auszuschliessen
    for (my $i = 1; $i <= 3; $i++) {

        $req = HTTP::Request->new(GET,$url);
        $resp =  $ua->request($req);
        if (!$resp->is_success) {
            print($i . ". Error in requesting $url<br>\nErrcode:" . $resp->code . ":" . $resp->message . "<br>\n");
            if ($i == 3) {
                my $cont = $resp->content();
                $cont =~ s/</&lt;/g;
                $cont =~ s/>/&gt;/g;
                print "content of response: $cont\n\n";
            }
            sleep(5);
        } else {
			my $cart="$temp_cart_dir/$session";
			system("touch $cart"); ## Zeitstempel vom WK aktualisieren
            last;
        }

    }

    return $resp->content();
} 

$count = 0;
!SB_LINK!
@linkliste = ();

# $_[0] = Datei
sub  msg_open_fehler {
	my $datei = $_[0];
	my $err   = $_[1];
	my $ln	  = $_[2];

	print "<b>Achtung:</b> $datei kann nicht erstellt werden<br>\n";
	print "<b>Fehler:</b> $err nahe Zeile $ln<br>\n";
	print "Prüfen Sie die Pfadeinstellungen und die Datei- / Verzeichnisrechte.<br>\n";
	print "<p><b>Der aktuelle Lauf des Static Builder wird abgebrochen!</b></p>";
	exit;
}

sub parse_last {
	my $surl = $_[0];
	my $get_pg = $_[1];
	my $session= $_[2];
	my $pg	 = $_[3];
	my @out  = ();
	my $ln;
	my $link_text;

	if (defined $UNIQUE_NAME{"index"}) {
	  return 0;
	}

	if (($count%5)==0) {sleep(1);}
	++$count;

	my @text  = split("\n",GetUrl($surl,$get_pg));
	print "Start-Seite: $pg <br>\n";
	print qq|<b>$count</b> erstelle Datei: $g_sdir/index.html<br>\n|; 
	foreach $ln (@text) {
	    if ($ln =~  /<title>(.*)<\/title>/i) {
			if (length($1)) {
			    $link_text = $1;
			} else {
				$link_text = "page$pg";
			} 
	    }
		if (!SB_MAXDETAILLEVEL!) {
			if ($ln =~ /^(.*)href\s*=\s*"(.+)iboshop.(cgi\?|pl\?)(showd((\w|!)*)),\d*,((\w|-|)*)(,(\w*))?(#(\w|-)*)?"(.*)$/io) {
				my $pre = "$1 href=\"$g_sdirurl/";
				my $post= ".html$11\"$13\n";
				#statischen Namen aus Liste holen
				my $pg = "d$5,,$7";
				my $name = $PAGE_NAME{$pg};
				$ln = $pre . $name . $post;
			}
		}
		# mehrfache Links in einer Zeile
	    # zweimal weil bei __catalog__ zwei links / weitere Seiten
		while ($ln =~/^(.*)href\s*=\s*"(\w+)(.+)iboshop.(cgi\?|pl\?)show(\d*),\d*,?(\d*)"{1}(.*)/io) {
			if (!int("!ALLOW_HTTPS_EVERYWHERE!")) {
				if ($2 =~ /https/) { ## https nicht ersetzen
					last;            ## Voraussetung https link steht alleine in einer Zeile
				}
			}
			if ($5 >= 1300000000) {last;} ## keine Formulare   
            my $p1 = $1;
            my $p5 = $5;
            my $p7 = $7;
			my $pre = "$1 href=\"$g_sdirurl/";
			my $post= ".html\"$7\n";
			#statischen Namen aus Liste holen
			my $pg = $5 . ",," . $6;
			my $name = $PAGE_NAME{$pg};
			if ($m_linkstartpage2htmlroot && ($p5 == !SB_SNR!)) {
                $ln = "$p1 href=\"$m_domain\"$p7\n";
            } else {
                $ln = $pre . $name . $post;
            }
	    }
        # Session ID's entfernen
		my $null="0";  ## Session ID zur Unterscheidung von Artikelnummer verlängert
	    $ln =~ s/$session/$null/g;
	    push (@out,"$ln\n");
	}
	my $datei = "$g_sdir/index.html";
	if (!( open(OUT,">$datei") )) {
			msg_open_fehler("$datei",$!,160);
	}
	print OUT @out;
	close OUT;
	print "speichern: <a href=\"$g_sdirurl/index.html\" target=\"__new\">index.html</a><br>\n";

	if (($countfiles%5)==0) {sleep(1);}
	++$countfiles;

    if ($linkliste) {
        if ($m_linkstartpage2htmlroot) {
            $link_text = "<a href=\"$m_domain\" target=\"__new\">$link_text</a><br>\n";
        } else {
            $link_text = "<a href=\"$g_sdirurl/index.html\" target=\"__new\">$link_text</a><br>\n";
        }
		push (@linkliste,$link_text);
	}

    if (!SB_AUTO2!) {
		print qq|<b>$count</b> erstelle Datei: $g_sdir/!SB_AUTO2DIR!/index.html<br>\n|; 
		my $datei = "$g_sdir/!SB_AUTO2DIR!/index.html";
		if (!( open(OUT2,">$datei") )) {
			msg_open_fehler("$datei",$!,182);
		}
		print OUT2 @out;
		close OUT2;
		print "speichern: <a href=\"$g_sdirurl/!SB_AUTO2DIR!/index.html\" target=\"__new\">index.html</a><br>\n";
		
		if (($countfiles%5)==0) {sleep(1);}
		++$countfiles;

		if ($linkliste) {
            if (!$m_linkstartpage2htmlroot) { # andernfalls wären in der Linkliste mehrer Links auf http://www.domain.de
                $link_text = "<a href=\"$g_sdirurl/!SB_AUTO2DIR!/index.html\" target=\"__new\">$link_text</a><br>\n";
                push (@linkliste,$link_text);
            }
		}

	}

	return 1;
}


sub parse {
	my $surl = $_[0];
	my $get_pg = $_[1];
	my $session= $_[2];
	my $pg	 = $_[3];
	my $detaillevel = $_[4]; # Rekursive Aufrufe für Detailseite begrenzen
	#print "parse: $surl, $get_pg , $pg, $detaillevel<br>\n"; 
	
	my @out  = ();
	my $ln;
	my $link_text;   # fuer Ausgabe in Linkliste
	my $title_found = 0; # Title-Tag ok?
	my $dupicate_content;
	
	if (defined $PAGE_NAME{$pg}) {return $PAGE_NAME{$pg};}

	if (($count%5)==0) {sleep(1);}
	++$count;

	my @text  = split("\n",GetUrl($surl,$get_pg));
	print "Seite: $pg <br>\n";
	foreach $ln (@text) {
	    if ($ln =~  /<title>(.*)<\/title>/io) {
		    my $name;
			$title_found = 1;
			if (length($1)) {
			    $link_text = $1;
				$name = rtb2($1);
			} else {
				$name ="page$pg";
				$link_text = $name;
			} 
			if (defined $UNIQUE_NAME{$name} && !SB_UNIQUEDEAIL! ) {
				if ($pg =~ /^d/) {  ## nur für Detailseiten
					$dupicate_content = 1; 
				} else {
				    $name .= ",p$pg"; ## p =  damit diese nicht als SessionIDs genommen werden
				}
			} elsif (defined $UNIQUE_NAME{$name}) {
                $name .= ",p$pg"; ## p =  damit diese nicht als SessionIDs genommen werden
            }
            my ($seo_url, $pgid, $subpage) = is_seo_url_avaliable($pg); ## Wenn ja, dann die nehmen
            if (length($seo_url) > 3) {
				$name = rtb2($seo_url);
                ## Unterstützung von "weitereseiten" für SEO-URLs
                if (length($subpage)) {
                    $name .= ",p$pgid,,$subpage";
                }
			} 
            $PAGE_NAME{$pg} = $name;
			$UNIQUE_NAME{$name} = 1;
			print qq|<b>$count</b> erstelle Datei: $PAGE_NAME{$pg}.html<br>\n|; 
	    }
	    if (($ln =~  /<body>/io) && (!$title_found)) { last; } ## Body beginnt und noch kein Titel gefunden
		if (($detaillevel < !SB_MAXDETAILLEVEL!) || (($dupicate_content == 0) && !SB_UNIQUEDEAIL!) ) {## nicht bei rekursiven Detailseiten, außer die Seite ist noch nicht erzeugt
		    if ($ln =~ /^(.*)href\s*=\s*"(.+)iboshop.(cgi\?|pl\?)(showd((\w|!)*)),\d*,((\w|-|)*)(,(\w*))?(#(\w|-)*)?"(.*)$/io) {
#				print("source:$ln<br>"); 
#				print("<pre>1:$1 2:$2 3:$3 4:$4 5:$5 6:$6 7:$7 8:$8 9:$9 10:$10 11:$11 12:$12 13:$13</pre>\n"); 
				my $pre = "$1 href=\"$g_sdirurl/";
				my $post= ".html$11\"$13\n";
				my $name;
				if (!$11) { 
#					print("parsex:<br>"); 
					$name = parse($surl,"d$5,$session,$7",$session,"d$5,,$7",$detaillevel + 1);
				} else { # Bei Anchor-Tag URL der aktuellen Seite und Tag anhängen
					$name = $PAGE_NAME{$pg};
#					print("namex:$name<br>"); 
				}	
				$ln = $pre . $name . $post;
				#print("statisch:$ln<br>"); 
		    }
		}

		# mehrfache Links in einer Zeile
	    # zweimal weil bei __catalog__ zwei links / weitere Seiten
        while ($ln =~  /^(.*)href\s*=\s*"(\w+)(.+)iboshop.(cgi\?|pl\?)show(\d*),\d*(,(\d*))?(#(\w|-)*)?"{1}(.*)/io  ) {
#            print "RegEx:$1|$2|$3|$4|$5|$6|$7|$8|$9|$10\n";
#            print "$ln\n";
# Links mit Anchor müssen eine Komma vor dem Anchor haben: 3232332,#achor
			if (!int("!ALLOW_HTTPS_EVERYWHERE!")) {
				if ($2 =~ /https/io) { ## https nicht ersetzen
					last;            ## Voraussetung https link steht alleine in einer Zeile
				}
			}
			if ($5 >= 1300000000) {last;} ## keine Formulare   
            my $p1 = $1;
            my $p5 = $5; #pgid , $8 anchor
            my $p7 = $10;
            my $pre = "$1 href=\"$g_sdirurl/";
            my $post= ".html$8\"$p7\n";
            my $name = parse($surl,$5 . ",$session," . $7,$session,$5 . ",," . $7);
			if ($m_linkstartpage2htmlroot && ($p5 == !SB_SNR!)) {
                $ln = "$p1 href=\"$m_domain\"$p7\n";
            } else {
                $ln = $pre . $name . $post;
            }
	    }
        # Session ID's entfernen
		my $null="0";  ## Session ID zur Unterscheidung von Artikelnummer verlängert
	    $ln =~ s/$session/$null/g;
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
	if (!$dupicate_content) {
		my $datei = "$g_sdir/$PAGE_NAME{$pg}.html";
		if (!( open(OUT,">$datei") )) {
				msg_open_fehler("$datei",$!,300);
		}
		print OUT @out;
		close OUT;
		print "speichern: <a href=\"$g_sdirurl/$PAGE_NAME{$pg}.html\" target=\"__new\">$PAGE_NAME{$pg}.html</a><br>\n";
	} else {
		print "schon vorhanden: <a href=\"$g_sdirurl/$PAGE_NAME{$pg}.html\" target=\"__new\">$PAGE_NAME{$pg}.html</a><br>\n";
	}	
	    
    # Aktuelle Datei in Mapping-Tabelle eintragen
	# Es werden alle Dateien eingetragen, weil nicht unterschieden werden kann, ob Verknüpfung oder Original
	# und weil der Lister keine Verknüpfungen nimmt
    my ($page, $dummy, $itemid) = split(",", $pg);
    my ($pgid, $subpage) = split("!", $page);
    my $url = "$PAGE_NAME{$pg}.html";
    my $scid = $main::gsubcat_selected;
    my $cmd = "";
        
    if ($pgid =~ /^d/) { # Detailseite
        $pgid =~ s/^d//;
		$pgid = int($pgid); # muss eine Zahl sein
        $subpage = "0" if (!$subpage);
        $cmd = "showd$pgid!$subpage,,$itemid";
    } else { # Normale Seite
        $pgid = "0" if (!$pgid);
        $subpage = $itemid;
        $itemid = "";
        $cmd = "show$pgid" . (length($subpage) ? ",,$subpage" : ""); # Subpage in 3. Param speichern!
    }
    $subpage = "0" if (!$subpage);
        
    my $sql = "REPLACE INTO $STATICURLSSB (ITEMID,PGID,SUBPAGE,SUBCATID,URL,BASE,CMD) VALUES ('$itemid',$pgid,$subpage,999,'$url','$g_sdirurl','$cmd');";
    if (!$main::dbh->do($sql)) {
        print "<b>Achtung:</b> Fehler beim ausführen des SQL-Statements:<br>\n$sql<br>\n<br>\n";
        print "Fehler: " . $main::dbh->errstr . "<br>\n<br>\n";
        print "<p><b>Der aktuelle Lauf des Static Builder wird abgebrochen!</b></p>";
        exit;
    }
	if (($countfiles%5)==0) {sleep(1);}
	++$countfiles;

    if ($linkliste) {
        if ($m_linkstartpage2htmlroot) {
            if ($pg eq '!SB_SNR!') {
                $link_text = "<a href=\"$m_domain\" target=\"__new\">$link_text</a><br>\n";
            } else {
                my $startseite = !SB_SNR!;
                if ($pg !~ /^$startseite[^\d]/) {
                    $link_text = "<a href=\"$g_sdirurl/$PAGE_NAME{$pg}.html\" target=\"__new\">$link_text</a><br>\n";
                } else {
                    $link_text = "";
                }
            }
            if ($link_text) {
                push (@linkliste,$link_text);
            }
    	} else {
            $link_text = "<a href=\"$g_sdirurl/$PAGE_NAME{$pg}.html\" target=\"__new\">$link_text</a><br>\n";
            push (@linkliste,$link_text);
        }
    }
    
	return $PAGE_NAME{$pg};
}

# Datei mit allen links zu den statischen Dateien erzeugen
sub gen_linkliste {

	print qq|<b>$count</b> erstelle Datei: linkliste.html<br>\n|; 
	my $items = scalar(@linkliste);
	my $curitem = 0;
	if (0 == $m_split_linklist || $m_split_linklist_int > $items || $m_split_linklist_int eq ""){
		$m_split_linklist_int = $items;	
	}
	my $lists = $items / $m_split_linklist_int;
	$lists = sprintf("%d", $lists + 1); # Aufrunden
	my $count = 1;
	my $lists_links = "";
	#Alle Links für Linklisten generieren
	for (my $i = 1; $i <= $lists; $i++){
		my $tmp = $i;
		if ($i == 1){
			$tmp = "";
		}
		 $lists_links .= qq|<a href ="$g_sdirurl/linkliste$tmp.html" target="__new">Linkliste$tmp</a><br>|;
	}
	
	

	while ($count <= $lists){	
		my $suf = "";
		if ($count != 1){
			$suf = $count; 
		}
		my $datei = qq|$g_sdir/linkliste$suf.html|;
		if (!( open(OUT,">$datei") )) {
				msg_open_fehler("$datei",$!,396);
		}
	    # HTML-Linkliste erzeugen
		print OUT "<html>\n";
		print OUT "<head><title>Linkliste</title>\n";
		print OUT "<meta name=\"robots\" content=\"noindex,follow\" />\n";
		print OUT "</head>\n<body>\n";

		my $out = "";
		print OUT $lists_links;
		my %MAKEUNIQE;
		for (my $i = $curitem; $i < $m_split_linklist_int * $count; $i++){
			if (!$MAKEUNIQE{$linkliste[$i]}) {
				$MAKEUNIQE{$linkliste[$i]} = 1;	
				$out .= $linkliste[$i];
			}
			$curitem++;
		}
			
		print OUT $out;
			
		print OUT "</body></html>\n";
		close OUT;

		++$countfiles;

		my $link_text;
			
		$link_text = qq|<a href=\"$g_sdirurl/linkliste$suf.html\" target=\"__new\">linkliste$suf.html</a><br>\n|;;
		print "speichern: $link_text";

		$count++;
	}
}

# html/urlencode -> filename
sub rtb2 {
	my $x = $_[0];
	$x = lc($x) if ("!SB_CONVERT_TO_LC!"); # evtl. in Kleinbuchstaben
    $x =~ s/%([a-fA-F0-9][a-fA-F0-9])/pack("C",hex($1))/eg;
    $x =~ s/&#([0-9][0-9][0-9]);/pack("C",$1)/eg;  ## z.B. &#228; -> ä
	$x=~s/&uuml;/ü/g;$x=~s/&Uuml;/Ü/g;$x=~s/&auml;/ä/g;
	$x=~s/&Auml;/Ä/g;$x=~s/&ouml;/ö/g;$x=~s/&Ouml;/Ö/g;
	$x=~s/&aring;/å/g;$x=~s/&Aring;/Å/g;
	$x=~s/&Oslash;/Ø/g;
	$x=~s/&szlig;/ss/g;
	$x=~s/&nbsp;/ /g;
	$x =~ s/<[^>]*>//g; ##HTML entf.
#	$x =~ s/ /$m_separator/g; ## Leerzeichen
	$x =~ s/ä/ae/g;	$x =~ s/ü/ue/g; $x =~ s/ö/oe/g;
	$x =~ s/Ä/ae/g;	$x =~ s/Ü/ue/g; $x =~ s/Ö/oe/g;
	$x =~ s/ß/ss/g; 
	$x =~ s/å/aa/g; $x =~ s/Å/aa/g; 
	$x =~ s/Ø/o/g;
	$x =~ s/é/e/g; $x =~ s/è/e/g;
	
#	$x =~ tr/{}[]~(),+#"&;`´:.\/\\?*°/___________________________/; ## Sonderzeichenbehandlung siehe naechste Zeile
	$x =~ s/\W/$m_separator/g; ## nicht alphanumerische Zeichen ersetzen
	$x =~ s/($m_separator)+/$m_separator/g; ## mehere Aufeinaderfolgende Sepeartoren durch einen ersetzen
	$x =~ s/^$m_separator//; ## Seperator am Anfang entfernen
	$x =~ s/$m_separator$//; ## Seperator am Ende entfernen
	
	## versuche Wortgrenze einzuhalten
	if (length($x) > $m_maxlength){
		#Leerzeichen rechts und links suchen
		my $r_index = index($x,$m_separator,$m_maxlength); #Position 1. Leerzeichen rechts von maxlength
		my $l_index = rindex($x,$m_separator,$m_maxlength); #Position 1. Leerzeichen links von maxlength
		
		if ($r_index == -1){
			$r_index = length($x);
		}
		if ($l_index == -1){
			$l_index = 0;
		}
		
		if (0 == $m_opt_filenames || "0" eq $m_opt_filenames){
			$r_index = $m_maxlength;
			$l_index = $m_maxlength;
		}
		
		if ($m_maxlength - $l_index >= $r_index - $m_maxlength || $l_index == 0){
			## Hinter maxlength abschneiden
			$x = substr($x,0,$r_index); ## Länge beschränken
		}
		else
		{
			## Vor maxlength abschneiden
			$x = substr($x,0,$l_index); ## Länge beschränken
		}
		my $l = length($x);
	}
	return $x;

    ## neue Sonderzeichen, 
	## å Å &aring; &Aring; --> eretzen mit aa; aa
	## Ø &Oslash; --> ersetzen mit o
}

sub startprocessing {

	
	#determine the variables and their values
	print "Content-type: text/html\n\n";
	print qq{<!DOCTYPE html PUBLIC "-//W3C//DTD XHTML 1.0 Transitional//EN" "http://www.w3.org/TR/xhtml1/DTD/xhtml1-transitional.dtd">
<html xmlns="http://www.w3.org/1999/xhtml">
<head>
<meta http-equiv="Content-Type" content="text/html; charset=iso-8859-1"/>
<title>ShopPilot Static Builder</title>
</head>
<body>
<h1>ShopPilot Static Builder</h1>\n};
   
    if (!SB_LINKSTARTPAGE2HTMLROOT!) {
        $m_linkstartpage2htmlroot = 1;
        
        if ($main::catalog_abs =~ /(https?:\/\/)?([^\/]+)/) {
            $m_domain = $1.$2;
        } else {
            main::syserr("could not get domain");
        }
    }

	$g_cgidir  = $r_s_h;
	$starturl  = "$script_home/!IBOSHOP!?show";

	!STATDIR!


##	! STATDIR! = ASYNC:  $g_sdirurl = "htp://www.meinserver.de/staticfolder"; $g_sdir = $catalog_home . "_s"; 

##	! STATDIR! =  NORMAL: $g_sdirurl = "htp://www.meinserver.de/staticfolder"; 
##				 $g_sdir = "path from script dir to html-root" + "/staticfolder"; 
	
    
    ## führende ../ entfernen (nach der Domain)
    if (length($CatalogOnServerAsym) && $ismd) {
        my @tokens = split(/\//, $starturl);
        while (scalar(@tokens) >= 4) {
            if ($tokens[3] eq '..') {
                splice(@tokens, 3, 1);
            } else {
                last;
            }
        }
        $starturl = join("/", @tokens);
    }
    
    # Abschliessendes . entfernen.
    # Kann auftreten wenn die Dateien im HTML-Root (also ".") abgelegt werden sollen.
    $g_sdir =~ s/\/\.$//;
    $g_sdirurl =~ s~^http://https://~https://~; ## Kann bei HTTPS-Only-MD-Shops auftreten
    $g_sdirurl =~ s/\/\.$//;
 
	print "<h3>Parameter:<br>dyn cat: $catalog_home<br>static cat: $g_sdir<br>
			static url: $g_sdirurl<br>start: $starturl<br></h3>\n";
            
	
    my $scid = $main::gsubcat_selected;
    
    # Die Tabelle muss neu angelegt werden wenn
    # a) sie noch nicht existiert
    # b) die Spalten nicht dem Soll entsprechen
    # andernfalls wird die Tabelle NICHT neu angelegt.
    # Hintergrund: MD-Version, da wird der SB mehrfach gestartet!
    
    my $bReCreateTable = 0;
    
    {
        my $tablefound = 0;
        my $sth = $main::dbh->prepare("SHOW TABLES;");
        $sth->execute();
        while (my $pRS = $sth->fetchrow_arrayref()) {
            if ($pRS->[0] eq $STATICURLSSB) {
                $tablefound = 1;
            }
        }
        if (!$tablefound) {
            print "Zuordnungstabelle '$STATICURLSSB' nicht gefunden!<br>\n";
            $bReCreateTable = 1;
        }
    }
    
    if (!$bReCreateTable) {
        my %found = (
            ITEMID => 0,
            PGID => 0,
            SUBPAGE => 0,
            SUBCATID => 0,
            URL => 0,
            BASE => 0,
            CMD => 0,
        );
        my $sth = $main::dbh->prepare("SHOW COLUMNS FROM $STATICURLSSB;");
        $sth->execute();
        while (my $pRS = $sth->fetchrow_arrayref()) {
            $found{$pRS->[0]} = 1;
        }
        foreach my $key (keys(%found)) {
            if (!$found{$key}) {
                print "Zuordnungstabelle '$STATICURLSSB': Spalte '$key' nicht gefunden!<br>\n";
                $bReCreateTable = 1;
            }
        }
    }
    
    if ($bReCreateTable) {
        # Mapping-Tabelle anlegen !
        my $createAttribs = $main::gTableCreateAttribs;
        print "Zuordnungstabelle '$STATICURLSSB' wird neu angelegt!<br>\n";
        print "CREATE Attribute: $createAttribs<br>\n";
        
        $main::dbh->do("DROP TABLE IF EXISTS $STATICURLSSB;");
        $main::dbh->do(qq|
            CREATE TABLE $STATICURLSSB (
                ITEMID VARCHAR(40) NOT NULL,
                PGID INTEGER NOT NULL,
                SUBPAGE INTEGER NOT NULL,
                SUBCATID INTEGER NOT NULL,
                URL VARCHAR(255) NOT NULL,
                BASE VARCHAR(255) NOT NULL,
                CMD VARCHAR(250) NOT NULL,
                PRIMARY KEY (ITEMID,PGID,SUBPAGE,SUBCATID,URL),
                INDEX IDX_CMD (CMD)
            ) $createAttribs;
        |);
    } else {
        # Mapping-Tabelle anlegen !
        print "Zuordnungstabelle '$STATICURLSSB' wird aktualisiert!<br>\n";
    }
    print "Subcat=$scid<br>\n";
    
    # 1. dynamische Seiten rekursiv vollständig durchlaufen
	parse($starturl,"0,$session",$session,"0,,");

	# 2. eine Seite des Shops als Startseite festlegen (nicht rekursiv)
	if (!parse_last($starturl,"!SB_SNR!,$session",$session,!SB_SNR!)) {
		print("<b>Achtung:</b> index.html kann nicht erzeugt werden. Der Dateiname wird bereits verwendet!<br>\n");
    }

    # wenn gewünscht, automatisch Linkliste erzeugen
    if ($linkliste) {
		gen_linkliste();
	}
	$countfiles = int($countfiles);
	print "<p><b>$countfiles Dateien generiert ... fertig !</b></p>\n";
    print qq{</body>\n</html>};
    # Korrekten Subkatalog eintragen, sodass die neuen / geänderten Einträge aktiv werden
    $main::dbh->do("DELETE FROM $STATICURLSSB WHERE SUBCATID=$scid;");
    $main::dbh->do("UPDATE $STATICURLSSB SET SUBCATID=$scid WHERE SUBCATID=999;");
}

# remove old files from statdir
sub	delete_old_files {
	my $age_of_files = $_[0];
	my $now = time();
	my ($count,$all);
	$count = 0;
	if (!$age_of_files) {
		return; ## no Action if 0
	}
	foreach my $file (glob("$g_sdir/*.html")) { ## Modifikation Time
		if (($now - (stat($file))[9]) > $age_of_files) {
			if ($file =~ /google/) {
				print "nicht gelöscht $file<br>\n";
			} else {
				print "Lösche $file<br>\n";
				unlink $file;
		    }
			++$count;
		} 
		++$all;
	}
	print "<p>$count Datei(en) von $all gelöscht.</p>\n";
}

sub is_seo_url_avaliable {
	my $pg = $_[0];
	my $m_tblITEM = "!PREFIX!ITEM";
	my $m_tblPAGE = "!PREFIX!PAGE";
	my @token;
	my $sqlstr;
    
    my $pgid = "";
    my $subpage = "";
	
	if ($pg =~ /^d/) {
		#Detailseite
		my ($dummy,$dummy,$itemid) = split(/,/,$pg);
	    $sqlstr = qq|SELECT SEOURL FROM $m_tblITEM WHERE ITEMID = '$itemid' AND XISLINK =0 |;
		$sth=$dbh->prepare($sqlstr);
		if (!$sth->execute()) {plog "E,exec_sql_609: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
		@token = $sth->fetchrow_array()
	} else {
		#Artikel od. Verzeichnisseite
		$pg =~ /^(\d+)(,,(\d*))?/;
		$pgid = $1;
        $subpage = $3 || '';
	    $sqlstr = qq|SELECT SEOURL FROM $m_tblPAGE WHERE PGID = $pgid|;
		$sth=$dbh->prepare($sqlstr);
		if (!$sth->execute()) {plog "E,exec_sql_618: SQLERR: $sqlstr -- " . $sth->errstr . "\n";}
		@token = $sth->fetchrow_array()
    }
    
    # Verhindern, dass 2x .html verwendet wird.
    # Einmal wird .html nämlich noch vom Shop angehangen.
    $token[0] =~ s/\.html?$//i;
    
    if (@token[0]) {print "seo_url: $pg @token[0] ($subpage)<br>\n";}  
	return (@token[0], $pgid, $subpage);
}

return 1;
