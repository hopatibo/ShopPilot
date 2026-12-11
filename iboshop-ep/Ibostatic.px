#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
#! 
#! Copyright (c)  2000-2024 by IBO Internet Software, All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany
package Ibostatic;
#use CGI::Carp qw(fatalsToBrowser);
use DBI;
use Data::Dumper;

my $m_bUseModRewrite = !SB_USEMODREWRITE!;
my $m_bCatNamesInDeeplinks = 0; # !SB_CATNAMESINDEEPLINKS!;
!STATDIR_IBOSTATIC1!
my $m_strPseudoStatDir = $g_sdirurl;
my %m_linkbuffer = ();
my $m_tblSTATICURLS = "!PREFIX!STATICURLS";         # Durch dieses Modul erzeugte statische Dateinamen
my $m_tblSTATICURLSSB = "!PREFIX!STATICURLSSB";     # Vom alten Static Builder "importierte" statische Dateinamen
my $m_separator = "!SB_SEPARATOR!";                 # Trennezeichen zw. Wörtern
my $m_tblITEM = "!PREFIX!ITEM";
my $m_tblPAGE = "!PREFIX!PAGE";
my $m_tblISCAT = "!PREFIX!ISCAT";
my $m_tblPSCAT = "!PREFIX!PSCAT";
my $m_maxlength = "!SB_MAXLENGTH!";                 # maximal Länge URL
my $m_opt_filenames = "!SB_OPTFILENAMES!";          # Optimierte URL

my $m_startpgid = 0;
my $m_linkstartpage2htmlroot = 0;
my $m_domain = "";

my !SB_LINK!                                         # Linkliste ja/nein
my @link_text;
my @link_link;
my $m_split_linklist = "!SB_SPLITLINKLIST!";
my $m_split_linklist_int = "!SB_SPLITLINKLISTINT!";

my $m_Hauptkat_artikel = "!SB_HAUPTKATARTIKEL!";
my $m_Katpfad_seiten = "!SB_KATPFADSEITEN!";

my $count;

# Falls Tabelle $m_tblSTATICURLSSB existiert werden diese Links bevorzugt verwendet.
# Nur falls dort kein Link gefunden wird, oder die Tabelle nicht existiert, werden Links
# aus $m_tblSTATICURLS zurückgegeben.
# Somit bleiben die von Suchmaschinen schon indizierten Links erhalten!

#use strict; führt zu Fehler wg. "!"STATDIR"!"

# Highlighting der Links wenn $m_debug == 1
my $m_debug = 0;
my %m_debug_css = (
    default => 'background-color:black;',
    old => 'background-color:green;',
    old_cached => 'background-color:green; border:5px solid red;',
    new => 'background-color:yellow;',
    new_cached => 'background-color:yellow; border:5px solid red;',
);
my %m_linkbuffer_debug_css = ();


=head
// NEUE Dateien
CREATE TABLE STATICURLS (
  ITEMID VARCHAR(40) NOT NULL,
  PGID INTEGER NOT NULL,
  SUBPAGE INTEGER NOT NULL,
  SUBCATID INTEGER NOT NULL,
  URL VARCHAR(255) NOT NULL,
  CMD VARCHAR(250) NOT NULL,
  PRIMARY KEY (ITEMID,PGID,SUBPAGE,SUBCATID,URL),
  INDEX IDX_CMD (CMD)
);

// ALTE Dateien
CREATE TABLE STATICURLSSB (
  ITEMID VARCHAR(40) NOT NULL,
  PGID INTEGER NOT NULL,
  SUBPAGE INTEGER NOT NULL,
  SUBCATID INTEGER NOT NULL,
  URL VARCHAR(255) NOT NULL,
  CMD VARCHAR(250) NOT NULL,
  PRIMARY KEY (ITEMID,PGID,SUBPAGE,SUBCATID,URL),
  INDEX IDX_CMD (CMD)
);
=cut


sub mycreate_mappingtable {
    ## Multidomain + SBMRW
    
    !STATDIR_IBOSTATIC2!
    
    if (!USEMERCHDOMAINS!) {
        if (defined $main::h_XSTATICDIR && length($main::h_XSTATICDIR) && defined $main::h_XDOMAIN && length($main::h_XDOMAIN)) {
            $m_strPseudoStatDir = ($main::h_XDOMAIN !~ /^https?:/ ? 'http://' : '') . $main::h_XDOMAIN . "/" . $main::h_XSTATICDIR;
            #main::syserr("$m_strPseudoStatDir");
            
            # Verzeichnisse überschreiben
            # Insbesondere wichtig für die Generierung der Linklisten.
            $g_sdirurl = $main::h_XDOMAIN . '/' . $main::h_XSTATICDIR;
            if ($g_sdirurl !~ /^https?:\/\//i) { $g_sdirurl = 'http://' . $g_sdirurl; }
            if (length($CatalogOnServerAsym)) {
                $g_sdir = $CatalogOnServerAsym . '/../' . $main::h_XSTATICDIR
            } else {
                $g_sdir = $cpre . $main::h_XSTATICDIR;
            }
        }
    }

	if (int($main::args[1]) == int("!LICENSEKEY2!")) {
		_create_mappingtable();
	} else {
		&main::syserr("735 Operation not allowed.<br>Notification has been sent to webmaster.\n"); 
	}
}

sub make_static {
    my $str = shift;

  
    # Modul deaktiviert oder wird die Seite durch den alten SB aufgerufen?
    return $str if (!$m_bUseModRewrite);
    return $str if ($main::session eq '4711471147');
    return $str if ($main::liveview);
    
    ## Multidomain + SBMRW
    if (!USEMERCHDOMAINS!) {
        if (defined $main::h_XSTATICDIR && length($main::h_XSTATICDIR) && defined $main::h_XDOMAIN && length($main::h_XDOMAIN)) {
            $m_strPseudoStatDir = ($main::h_XDOMAIN !~ /^https?:/ ? 'http://' : '') . $main::h_XDOMAIN . "/" . $main::h_XSTATICDIR;
            #main::syserr("$m_strPseudoStatDir");
        }
    }
    
    if (!SB_LINKSTARTPAGE2HTMLROOT!) {
        $m_linkstartpage2htmlroot = 1;
        
        if ($m_strPseudoStatDir =~ /(https?:\/\/)?([^\/]+)/) {
            $m_domain = $1.$2;
        } else {
            main::syserr("could not get domain");
        }
    }
    
    my $REGEXPSEARCH  = qq/href\\s*=\\s*"$main::xxpath\\?([^#"]*)(#.*)?"/;
    
    my @lines = split("<", $str);
    
    foreach my $line (@lines) {
        if ($line =~ /$REGEXPSEARCH/im) {
            my $cgiparams = $1;
            my $anchor = $2;
            my @params = ();
            
            # Sonderbehandlung! Wird benötigt, wenn ssp::pageurl() benutzt wird.
            if ($1 =~ /^showstatic=(.*\.html)(,(.+))?$/) {
                push(@params, "showstatic");
                push(@params, $1);
                push(@params, $3) if ($3);
            } else {
                @params = split(",", $cgiparams);
            }
            
            my $cmd = $params[0];
            my @p_params = ();
            
            my $key_cmd = ''; # Hiernach wird später in den STATICURLS-Tabellen gesucht
            
            my $debug_is_cached = 0;
            my $debug_style = $m_debug_css{default};
#            ssp::trace("cmd:$cmd");
            
            if ($cmd =~ /^show(\d+)$/) { # Aufruf einer "normalen" Seite
                my $pgid = int($1);
                
                if ($pgid < 1300000000) { # Formulare und Ordner nicht berücksichtigen
                    my $subpage = int($params[2]);
                    
                    $key_cmd = "show$pgid";
                    
                    my $insertedSubpage = 0;
                    # Bei show-Aufrufen ist der 3. Parameter die subpage!!!
                    if (length($params[2])) {
                        $key_cmd .= ",,$subpage";
                        $insertedSubpage = 1;
                    }
                    if ($params[4]) {
                        if ($insertedSubpage) {
                            $key_cmd .= ",,$params[4]";
                        } else {
                            $key_cmd .= ",,,,$params[4]";
                        }
                    }
                    
                    if (!$m_linkbuffer{$key_cmd}) {
                        my ($url, $src) = _get_static_url_for_cmd($key_cmd);
                        if ($url) {
                            if ($m_linkstartpage2htmlroot) {
                                if ($key_cmd =~ /^show$m_startpgid\b/) { ## Startseite
                                    $url = $m_domain;
                                }
                            }
                            push(@p_params, $url);
                            $m_linkbuffer{$key_cmd} = $url;
                            $debug_style = $m_debug_css{$src};
                            $m_linkbuffer_debug_css{$key_cmd} = $m_debug_css{$src."_cached"};
                        }
                    } else {
                        push(@p_params, $m_linkbuffer{$key_cmd});
                        $debug_style = $m_linkbuffer_debug_css{$key_cmd};
                        $debug_is_cached = 1;
                    }
                }
            } elsif ($cmd =~ /^showd(\d+)(!(\d+)?)?$/) { # Artikeldetailseite, deckt auch den Fall "show90!" ab
                my $pgid = int($1);
                my $subpage = int($3);
                my $itemid = $params[2];
                
                $key_cmd = "showd$pgid!$subpage,,$itemid";
                
                if ($params[4]) {
                    $key_cmd .= ",,$params[4]";
                }
                
##	            ssp::trace("key_cmd:$key_cmd");
                
                if (!$m_linkbuffer{$key_cmd}) {
                    my ($url, $src) = _get_static_url_for_cmd($key_cmd,$pgid,$subpage,$itemid);
                    if ($url) {
                        push(@p_params, $url);
                        $m_linkbuffer{$key_cmd} = $url;
                        $debug_style = $m_debug_css{$src};
                        $m_linkbuffer_debug_css{$key_cmd} = $m_debug_css{$src."_cached"};
                    }
                } else {
                    push(@p_params, $m_linkbuffer{$key_cmd});
                    $debug_style = $m_linkbuffer_debug_css{$key_cmd};
                    $debug_is_cached = 1;
                }
            } elsif ($cmd eq 'showstatic') {
                # Das ist eine Sonderbehandlung, falls $ENV{'QUERY_STRING'} benutzt wird (zb durch ssp::pageurl()).
                # Dort würde ein erzeugter Link so lauten:
                #  http://.../iboshop.cgi?showstatic=statischerdateiname.html
                # @params = (
                #   'showstatic',
                #   'name_der_statischen_datei.html',
                #   'p1=p1&p2=p2...' (optional)
                # )
                my $dynlink = make_dynamic($params[0] . "=" . $params[1]);
                
                # Optionale Paramater anhängen
                if ($params[2]) {
                    my @parts = split(",", $dynlink);
                    while (scalar(@parts) < 4) {
                        push(@parts, "");
                    }
                    push(@parts, $params[2]);
                    $dynlink = join(",", @parts);
                }
                
                $debug_style = "orange";
                $line =~ s/$REGEXPSEARCH/style="background-color:$debug_style;" href="$main::xxpath\?$dynlink"/i;
            }
            
            # Ersetzung durchführen falls passender Link in aktueller $line
            if (scalar(@p_params)) {
                my $p_paramstring = join("/", @p_params);
                $p_paramstring .= $anchor if ($anchor);
                
                # Highlighting im Debug-Mode
                my $style = "";
                if ($m_debug) {
                    $style = qq| style="$debug_style"|;
                }
            
                # Ersetzung durchführen
                my $linkout = "";
                if ($p_paramstring =~ /^https?:/) {
                    ## Link auf Startseite!
                    $linkout = $p_paramstring;
                } else {
                    $linkout = "$m_strPseudoStatDir/$p_paramstring";
                }
                $line =~ s/$REGEXPSEARCH/$style href="$linkout"/img;
            }
        }
    } 
    
    return join("<", @lines);
}

sub make_dynamic {
    my $query = shift;
    
    return $query if (!$m_bUseModRewrite);
    return $query if ($main::liveview);
    
#    main::plog "QUERY1: $query\n";

    my $subpage = undef;
    if ($query =~ s/!(\d+)\.html/.html/) {
        $subpage = $1;
    }
    
    my $cmd = $query;
    my $adsource;
#    main::plog "QUERY2: $query\n";
    if ($query =~ /^showstatic=(.*)/) {
		$cmd = "";
        my $page;
        $query =~ /(.*)\.html(,(.*))?/;
		$page="$1.html";
        $adsource=$3;
        $page =~ s/showstatic=//; 
        
        !IBOSTATIC_REQUIRE_CALLBACKS!
        if (defined &Ibostatic_callbacks::get_http_header ) {
            my $pHeader = Ibostatic_callbacks::get_http_header();
            
            print $pHeader->{as_string};
            exit if ($pHeader->{cancel}); ## bei Moved Permanently wird abgebrochen
    
            $cmd = $pHeader->{cmd};
        }
        
        # Standardbehandlung, falls die Callbacks nicht definiert sind
        if (!$cmd) {
            my $sql = qq|
                SELECT CMD, 0 FROM $m_tblSTATICURLSSB WHERE URL=?
                UNION
                SELECT CMD, XISLINK FROM $m_tblSTATICURLS WHERE URL=?
            |;
    #	    main::plog("SQL: $sql\n");
            my $sth = $main::dbh->prepare_cached($sql);
            $sth->execute($page, $page);
            #my $ref = $main::dbh->selectall_arrayref($sql, {}, $page, $page);
            
            while (my $pRS = $sth->fetchrow_arrayref()) {
                if (!$cmd || !$pRS->[1]) {
                    $cmd = $pRS->[0];
                }
            }
            
            if (!$cmd) {
                # 404 Status Code zurückgeben und dann die Standard-Fehlerseite des Shops anzeigen
                print "Status: 404 Not Found\r\n";
                #print "Content-Type: text/html\r\n\r\n";
                #print "<h1>404 File not found!</h1>";
                #exit 0;
                $cmd = "show-1";
            }
        }
        
        if (defined($subpage)) {
            my $strSubPage = (int($subpage) || '0');
            if ($cmd =~ /^show(\d+)$/) {
                $cmd .= ',,' . $strSubPage;
            } elsif ($cmd =~ /^showd(\d+)!0,,(.+)/) {
                $cmd = "showd$1!$strSubPage,,$2";
            }
        }
            
    }

	# Immer auf 4 Kommas erweitern 
	my @params = split(/,/, $cmd); 
	while (scalar(@params) < 4) {
		push(@params, "");
	}
    if (scalar(@params) == 5) {
        if ($adsource) {
            $params[4] .= "&" . $adsource;
        }
    } else {
        if ($adsource) {
            push(@params, $adsource) ;
        } else {
            push(@params, "");
        }
    }
    
    #main::plog("D, cmd old: $cmd\n");
    
	$cmd = join(",", @params);
    #main::plog("D, cmd new: $cmd\n");
    return $cmd;
}

sub _get_static_url_for_cmd {
    my $cmd = shift;
    my $pgid  = shift;
    my $subpage  = shift;
    my $itemid  = shift;

    #my $subcatid = main::get_subcat(); # Momentan zugewiesener Subkatalog
    my $subcatid = -1;
    if (!USEMERCHDOMAINS!) {
        $subcatid = main::get_subcat();
    }
    
    
    return ("", "") if ($main::liveview);
    
    my @args = split(/,/, $cmd);
    
    my $injectSubpage = undef;
    if ($cmd =~ /show(\d+),,(\d*)/) {
        $cmd = "show$1";
        $injectSubpage = $2;
    } elsif ($cmd =~ /showd(\d+)!(\d+),,(.+)/) {
        $cmd = "showd$1!0,,$3";
        $injectSubpage = $2;
    }
    
    ## Evtl. Parameter, die statisch abgebildet wurden?
    ## Dann müssen die angehangen werden!
    ## Beispiel Filterfunktionen bei denen statische URLs für bestimmte Filter gesetzt werden sollen.
    ## Diese URLs kommen nicht durch den normalen StaticBuilderMRW in den DB, sondern wurden nachträglich eingetragen!
    if ($args[4]) {
        my @splittedCmd = split(",", $cmd);
        while (scalar(@splittedCmd) < 4) {
            push(@splittedCmd, "");
        }
        push(@splittedCmd, $args[4]);
        my $testcmd = join(",", @splittedCmd);
        #die $testcmd;
        
        ##    SELECT URL,'new' FROM $m_tblSTATICURLS WHERE CMD='$cmd' AND SUBCATID=$subcatid
        my $sql = qq|
            SELECT URL,'old' FROM $m_tblSTATICURLSSB WHERE CMD=? AND SUBCATID=?
            UNION
            SELECT URL,'new' FROM $m_tblSTATICURLS WHERE CMD=? AND SUBCATID=?
        |;
        
        #main::plog("SQL:$sql\n");
        
        my $ref = $main::dbh->selectall_arrayref($sql, {}, $testcmd, $subcatid, $testcmd, $subcatid);
        if ($ref) {
            if (scalar(@$ref)) {
                my $url = $ref->[0]->[0];
                $url =~ s/\.html$/!$injectSubpage.html/ if ($injectSubpage);
                
                return ($url, $ref->[0]->[1]);
            }
        }
    }
    
    
    ##    SELECT URL,'new' FROM $m_tblSTATICURLS WHERE CMD='$cmd' AND SUBCATID=$subcatid
    my $sql = qq|
        SELECT URL,'old' FROM $m_tblSTATICURLSSB WHERE CMD=? AND SUBCATID=?
        UNION
        SELECT URL,'new' FROM $m_tblSTATICURLS WHERE CMD=? AND SUBCATID=?
    |;
    
    #main::plog("SQL:$sql\n");
    
    my $ref = $main::dbh->selectall_arrayref($sql, {}, $cmd, $subcatid, $cmd, $subcatid);
    if ($ref) {
        if (scalar(@$ref)) {
            my $url = $ref->[0]->[0];
            $url =~ s/\.html$/!$injectSubpage.html/ if ($injectSubpage);
            
            if ($args[4]) {
                $url .= ",$args[4]";
            }
            
            return ($url, $ref->[0]->[1]);
        }
    }

    # may be dynamic content
	if (($cmd =~ /^showd/) && (($pgid != 0) || ($subpage != 0))) { ## Z.B. Crossartikel
		$cmd = "showd,,$itemid"; 
	}

    ##   SELECT URL,'new' FROM $m_tblSTATICURLS WHERE ITEMID='$itemid' AND SUBCATID=$subcatid

	#einfachen Detailink suchen
    my $sql = qq|
        SELECT URL,'old' FROM $m_tblSTATICURLSSB WHERE ITEMID=? AND SUBCATID=?
        UNION
        SELECT URL,'new' FROM $m_tblSTATICURLS WHERE ITEMID=? AND SUBCATID=?
    |;

    my $ref = $main::dbh->selectall_arrayref($sql, {}, $itemid, $subcatid, $itemid, $subcatid);
    if ($ref) {
        if (scalar(@$ref)) {
            my $link = $ref->[0]->[0];
            if ($args[4]) {
                $link .= ",$args[4]";
            }
            return ($link, $ref->[0]->[1]);
        }
    }
    return ('','');
}

# Rückgabe der statischen URLs per variablen Filterkriterien
sub _get_static_urls_for_item {
    my $pParams = shift;
    my @result = ();
    
    return @result if (!$pParams);
    return @result if ($main::liveview);
    
    my @where;
    my @whereparams = ();
    
    if (defined $pParams->{itemid}) {
        push(@where, "ITEMID=?");
        push(@whereparams, $pParams->{itemid});
    }
    
    if (defined $pParams->{pgid}) {
        my $pgid = int($pParams->{pgid}) || "0";
        push(@where, "PGID=?");
        push(@whereparams, $pgid);
    }
    
    if (defined $pParams->{subcatid}) {
        my $subcatid = int($pParams->{subcatid}) || "-1";
        push(@where, "SUBCATID=?");
        push(@whereparams, $subcatid);
    }
    
    if (defined $pParams->{subpage}) {
        my $subpage = int($pParams->{subpage}) || "0";
        push(@where, "SUBPAGE=?");
        push(@whereparams, $subpage);
    }
    
    # Mindestens eine Bedingung ist Pflicht.
    if (scalar(@where)) {
        my $wherestr = join(" AND ", @where);
        my $sql = qq|
            SELECT ITEMID,PGID,SUBCATID,SUBPAGE,URL,CMD,'old' FROM $m_tblSTATICURLSSB WHERE $wherestr 
            UNION
            SELECT ITEMID,PGID,SUBCATID,SUBPAGE,URL,CMD,'new' FROM $m_tblSTATICURLS WHERE $wherestr 
        |;
        my $ref = $main::dbh->selectall_arrayref($sql, {}, @whereparams, @whereparams);
        if ($ref) {
            for (my $i = 0; $i < scalar(@$ref); $i++) {
                push(@result, {
                    itemid      => $ref->[$i]->[0],
                    pgid        => $ref->[$i]->[1],
                    subcatid    => $ref->[$i]->[2],
                    subpage     => $ref->[$i]->[3],
                    url         => $m_strPseudoStatDir . "/" . $ref->[$i]->[4],
                    cmd         => $ref->[$i]->[5],
                    src         => $ref->[$i]->[6]
                });
            }
        } else {
            main::syserr("Error in 'Ibostatic::_get_static_urls_for_item': " . $main::dbh->errstr);
        }
    }
    
    return @result;
}

sub _create_staticurlssb_ifnotexists {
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
            if (lc($pRS->[0]) eq lc($m_tblSTATICURLSSB)) {
                $tablefound = 1;
            }
        }
        if (!$tablefound) {
            print "Zuordnungstabelle '$m_tblSTATICURLSSB' nicht gefunden!<br>\n";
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
        my $sth = $main::dbh->prepare("SHOW COLUMNS FROM $m_tblSTATICURLSSB;");
        $sth->execute();
        while (my $pRS = $sth->fetchrow_arrayref()) {
            $found{$pRS->[0]} = 1;
        }
        foreach my $key (keys(%found)) {
            if (!$found{$key}) {
                print "Zuordnungstabelle '$m_tblSTATICURLSSB': Spalte '$key' nicht gefunden!<br>\n";
                $bReCreateTable = 1;
            }
        }
    }
    
    if ($bReCreateTable) {
        # Mapping-Tabelle anlegen !
        my $createAttribs = $main::gTableCreateAttribs;
        print "Zuordnungstabelle '$m_tblSTATICURLSSB' wird neu angelegt!<br>\n";
        print "CREATE Attribute: $createAttribs<br>\n";
        
        $main::dbh->do("DROP TABLE IF EXISTS $m_tblSTATICURLSSB;");
        $main::dbh->do(qq|
            CREATE TABLE $m_tblSTATICURLSSB (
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
    }
}

# Neuanlage der Linktabelle
sub _create_mappingtable {
    my $dbh = $main::dbh;
    $dbh->{'LongReadLen'} = 65530;
    my $STATICURLS = $m_tblSTATICURLS;
    my %urls = ();
    my %pageUrls = ();
    my %itemUrls = ();
    my $sthInsert = $dbh->prepare_cached("INSERT INTO $STATICURLS (ITEMID,PGID,SUBCATID,SUBPAGE,XISLINK,CMD,URL) VALUES (?,?,?,?,?,?,?);");
    
    print "Content-type: text/html\n\n";
    print qq|<html>
        <head>
            <title>ShopPilot Static Builder - ModRewrite-Version</title>
            <style type="text/css">
                html, body, td { font-family:Arial, sans-serif; }
            </style>
        </head>
        <body>
    |;
	print "<h1>ShopPilot Static Builder - ModRewrite-Version</h1>\n";
    
    _create_staticurlssb_ifnotexists();

    
    my $subcatid = -1;
    if (!USEMERCHDOMAINS!) {
        $subcatid = main::get_subcat() || -1;
    }
    
    ## MD Version muss Subkatalog-Überschreibungen berücksichtigen
    if (!USEMERCHDOMAINS!) {
        $dbh->do("DELETE FROM $STATICURLS WHERE SUBCATID=?;", {}, $subcatid);
    } else {
        $dbh->do("DELETE FROM $STATICURLS;");
    }

    my %pages;
    my %items;
    my %storedLinks = ();

    print "<h2>Reading pages...</h2>\n";
    my $ref = 0;
    
    ## MD Version muss Subkatalog-Überschreibungen berücksichtigen
    if (!USEMERCHDOMAINS!) {
        $ref = $dbh->selectall_arrayref(qq|
            SELECT 
                p.PGID,
                p.PPGID,
                IF (ps.TITLE<>'', ps.TITLE, p.TITLE),
                IF (ps.DESCR<>'', ps.DESCR, p.DESCR),
                p.SEOURL 
            FROM $m_tblPSCAT AS ps LEFT JOIN $m_tblPAGE AS p ON p.PGID=ps.PGID 
            WHERE ps.SCID=?
            HAVING p.PGID IS NOT NULL
            ORDER BY p.PPGID ASC, p.SID ASC;
        |, {}, $subcatid);
    } else {
        $ref = $dbh->selectall_arrayref(qq|SELECT PGID,PPGID,TITLE,DESCR,SEOURL FROM $m_tblPAGE AS p;|);
    }
    
    foreach my $pg (@$ref) {
        $pages{$pg->[0]} = {
            pgid => $pg->[0],
            ppgid => $pg->[1],
            title => $pg->[2],
            descr => $pg->[3],
            filename => $pg->[4], #SEOURL
            cmd => "show".$pg->[0],
            categories => [],
        };
    }
    
    my $pagesOK = 0;
    my $pagesERR = 0;
    
    print "<h2>Storing pages...</h2>\n";
    foreach my $pgid (keys(%pages)) {
        if ($pgid < 1300000000) {
            my $pPageData = $pages{$pgid};
            $pPageData->{categories} = [];

		    #if ($linkliste) {
			#	my $text = $pPageData->{title};
			#	push (@link_text,$text);
			#}
			if (length($pPageData->{filename}) < 3) { ## keine SEO URL, dann automatsich ermitteln
			
				_get_full_page_path($pPageData,\%pages,$pages{$pgid}->{categories});
				@{$pages{$pgid}->{categories}} = reverse(@{$pages{$pgid}->{categories}});
				
				my $path;
				if ($m_Katpfad_seiten) {
				    # letztes Pfad Element nicht anzeigen
				    for ($i = 0; $i < (scalar(@{$pages{$pgid}->{categories}}) - 1); ++$i) {
						$path .= ${$pages{$pgid}->{categories}}[$i] . "/"; 
					}
				}
				no strict;
				if (defined &Callback::get_seo_page_filename ) {
					Callback::get_seo_page_filename($pPageData,$pages{$pgid}->{categories});
				} else {
        			$pPageData->{filename} = $path . $pPageData->{title};
				} 
				use strict; 
			}
            $pPageData->{filename} = urlencode($pPageData->{filename});
       
            if (!defined $urls{$pPageData->{filename}}) {
                $urls{$pPageData->{filename}} = 1;
                $pageUrls{$pPageData->{filename}} = 1;
            } else {
                $urls{$pPageData->{filename}} = $urls{$pPageData->{filename}}+1;
                $pageUrls{$pPageData->{filename}} = $urls{$pPageData->{filename}};
                # Eine Zahl (-n) anhängen, weil die URL schon da war
                $pPageData->{filename} .= "$m_separator" . ($pageUrls{$pPageData->{filename}}-1); 
            }
            
		    #if ($linkliste) {
			#    my $link = $pPageData->{filename};
			#	push (@link_link,$link);
			#}
		    ## my $subcatid = main::get_subcat(); ## Momentan zugewiesener Subkatalog, funktioniert nicht
            #if (!$dbh->do("INSERT INTO $STATICURLS (ITEMID,PGID,SUBCATID,SUBPAGE,CMD,URL) VALUES ".
            #    "('',".$pPageData->{pgid}.",-1,0,'".$pPageData->{cmd}."', '".$pPageData->{filename}.".html');")) {
            
            if (!$sthInsert->execute('',$pPageData->{pgid},$subcatid,0,0,$pPageData->{cmd}, $pPageData->{filename}.".html")) {
                print "$pgid couldnt be inserted - ".$main::dbh->errstr."<br>\n";
                print "Data: ".Dumper($pPageData)."<br>\n";
                $pagesERR++;
            } else {
                $storedLinks{$pPageData->{filename}} = 1;
                $pagesOK++;
            }
        }
    }

    print "<h2>Reading items...</h2>\n";
    ## MD Version muss Subkatalog-Überschreibungen berücksichtigen
    if (!USEMERCHDOMAINS!) {
        my $strDescr = "i.DESCR AS DESCR";
        
        if (grep(/^idescription$/, @main::extitemexname)) {
            $strDescr = "IF (si.idescription<>'', si.idescription, i.DESCR) AS DESCR";
        }

        $ref = $dbh->selectall_arrayref(qq|
            SELECT
                i.ITEMID,
                i.PGID,
                $strDescr,
                i.ERG1,
                i.ERG2,
                i.ERG3,
                i.ERG4,
                i.SEOURL,
                i.XISLINK
            FROM $m_tblISCAT AS si LEFT JOIN $m_tblITEM AS i ON si.ITEMID = i.ITEMID AND si.PGID = i.PGID
            WHERE si.SCID=?;
        |, {}, $subcatid);
    } else {
        $ref = $dbh->selectall_arrayref(qq|SELECT ITEMID,PGID,DESCR,ERG1,ERG2,ERG3,ERG4,SEOURL,XISLINK FROM $m_tblITEM;|);
    }
    
    foreach my $item (@$ref) {
        next if (!$item->[0]);
        $items{$item->[0].",".$item->[1]} = {
            itemid => $item->[0],
            pgid => $item->[1],
            title => $item->[2],
            erg1 => $item->[3],
            erg2 => $item->[4],
            erg3 => $item->[5],
            erg4 => $item->[6],
            filename => $item->[7], ## SEOURL
            xislink => $item->[8],
            cmd => "showd".$item->[1]."!0,,".$item->[0],
        };
    }
    
    my $itemsOK = 0;
    my $itemsERR = 0;
    
    my %itemid2url = ();

    print "<h2>Storing items...</h2>\n";
    foreach my $key (keys(%items)) {
        my $pItemData = $items{$key};
		my $page_path = $pages{$pItemData->{pgid}}->{categories};
	
	    if ($linkliste) {
	        my $text = $pItemData->{title};
			push (@link_text,$text);
		}

		if (length($pItemData->{filename}) < 3) { ## keine SEO URL, dann automatsich ermitteln

			no strict;
			if (defined &Callback::get_seo_item_filename) {
				Callback::get_seo_item_filename($pItemData,$page_path);
			} else {
				$pItemData->{filename} = $pItemData->{title};
				if ($m_Hauptkat_artikel) {
					my $kat = pop(@$page_path);;
					push(@$page_path,$kat);					
					$pItemData->{filename} = $kat . "/" . $pItemData->{filename};
				}
			}  
			use strict;
		}		    
#		print("D,x2 $pItemData->{filename}<br>\n");
        $pItemData->{filename} = urlencode($pItemData->{filename});
#		print("D,x2b $pItemData->{filename}<br>\n");

 
		#identische URL's unterscheidbar machen
        if (!defined $urls{$pItemData->{filename}}) {
            $urls{$pItemData->{filename}} = 1;
            $itemUrls{$pItemData->{filename}} = 1;
        } else {
            my $incrementID = 1;
            
            if (!SB_UNIQUEDEAIL!) {
                ## Option "nur eine einzige Detailseite erzeugen" aktiv!
                
                if (!defined($pageUrls{$pItemData->{filename}})) {
                    ## Diese URL gehört nicht zu einer Seite
                    $incrementID = 0;
                } else {
                    ## Die URL für diesen Artikel wurde auch schon für eine Seite vergeben
                    if ($itemid2url{$pItemData->{itemid}}) {
                        ## Für diesen Artikel wurde schon eine neue URL generiert
                        $incrementID = 0;
                        $pItemData->{filename} = $itemid2url{$pItemData->{itemid}};
                    } else {
                        ## Erste neue URL für diesen Artikel
                        ## Inkrement durchführen
                    }
                }
            }
            
            if ($incrementID) {
                $urls{$pItemData->{filename}} = $urls{$pItemData->{filename}}+1;
                $itemUrls{$pItemData->{filename}} = $urls{$pItemData->{filename}};
                $pItemData->{filename} .= $m_separator . ($itemUrls{$pItemData->{filename}}-1);
            }
        }
        $itemid2url{$pItemData->{itemid}} = $pItemData->{filename};
        
	    if ($linkliste) {
	        my $link = $pItemData->{filename};
			push (@link_link,$link);
		}
		#print("D,x1 $pItemData->{filename}<br>\n");
        #if (!$dbh->do("INSERT INTO $STATICURLS (ITEMID,PGID,SUBCATID,SUBPAGE,CMD,URL) VALUES ".
        #    "('".$pItemData->{itemid}."',".$pItemData->{pgid}.",-1,0,'".$pItemData->{cmd}."', '".$pItemData->{filename}.".html');")) {
        
        my $subcatid = -1;
        if (!USEMERCHDOMAINS!) {
            $subcatid = main::get_subcat();
        }
            
        if (!$sthInsert->execute($pItemData->{itemid}, $pItemData->{pgid}, $subcatid, 0, $pItemData->{xislink}, $pItemData->{cmd}, $pItemData->{filename}.".html")) {
            print "$key for cmd ".$pItemData->{cmd}." couldnt be inserted - ".$main::dbh->errstr."<br>\n";
            $itemsERR++;
        } else {
            $storedLinks{$pPageData->{filename}} = 1;
            $itemsOK++;
        }
    }
    
    my $userdefOK = 0;
    my $userdefERR = 0;
    my @userdef_links = (); #{ itemid => , pgid => , cmd => , filename => , linktext =>  }
    my $showUserdefSummary = 0;
    no strict;
    if (defined &Callback::add_seo_links ) {
        print "<h2>Storing userdef links...</h2>\n";
        Callback::add_seo_links(\@userdef_links, \%storedLinks, $subcatid, $dbh);
        $showUserdefSummary = 1;
        if (scalar(@userdef_links)) {
            foreach my $pUserdefLink (@userdef_links) {
#                print("D,x2 $pUserdefLink->{filename} ($pUserdefLink->{cmd})<br>\n");
                $pUserdefLink->{filename} = urlencode($pUserdefLink->{filename});
#                print("D,x2b $pUserdefLink->{filename} ($pUserdefLink->{cmd})<br>\n");
                if (!$sthInsert->execute($pUserdefLink->{itemid},$pUserdefLink->{pgid},$subcatid,0,0,$pUserdefLink->{cmd}, $pUserdefLink->{filename}.".html")) {
                    print "$pgid couldnt be inserted - ".$main::dbh->errstr."<br>\n";
                    print "Data: ".Dumper($pUserdefLink)."<br>\n";
                    $userdefERR++;
                } else {
                    $userdefOK++;
                    $storedLinks{$pUserdefLink->{filename}} = 1;
                    
                    if ($linkliste) {
                        push(@link_link, $pUserdefLink->{filename});
                        push(@link_text, $pUserdefLink->{linktext});
                    }
                }
            }
        }
        print "<br>\n";
    } 
    use strict; 
    
    $dbh->disconnect();
    
    if ($linkliste) {
		make_linklists(\@link_link,\@link_text);
    }
    
   
    print "<h2>Done!</h2>\n";
    print qq|
        <table border="0" cellspacing="2pt">
        <tr><td>Seiten:</td><td>$pagesOK ok</td><td>$pagesERR errors</td></tr>
        <tr><td>Artikel:</td><td>$itemsOK ok</td><td>$itemsERR errors</td></tr>
    |;
    if ($showUserdefSummary) {
        print qq|
        <tr><td>Benutzerdefinierte:</td><td>$userdefOK ok</td><td>$userdefERR errors</td></tr>
        |;
    }
    print qq|
        </table>
    |;
    print "</body></html>";
}


# Dateiname rekursiv aufbauen
sub _get_full_page_path {
    my $pPageData = shift; ## Der Hash
    my $pAllPages = shift; ## Alle Hashes
	my $categories = shift; ## Auflistung der Kategorien
	    
    return if (($pPageData->{pgid} > 1300000000) || ($pPageData->{pgid} == 0));
    
     push(@$categories,$pPageData->{title});
#     main::plog("$pPageData->{pgid} $pPageData->{ppgid}: @$categories\n\n");
       
	## Rekursiv
    ## Startseite, Formulare und Ordner nicht in Kategoriepfad aufnehmen.
     if ($pPageData->{ppgid} > 0 && $pPageData->{ppgid} < 1300000000) {
        _get_full_page_path($pAllPages->{$pPageData->{ppgid}},$pAllPages, $categories)
     }
}



# Datei mit allen links zu den statischen Dateien erzeugen
sub make_linklists {
	my ($link_link,$link_text) = @_;
	my $countfiles;
	
	print qq|<b>$count</b> erstelle Datei: linkliste.html<br>\n|; 
	my $items = scalar(@$link_link) + 1;
	my $curitem = 0;
	if (0 == $m_split_linklist || $m_split_linklist_int > $items || $m_split_linklist_int eq ""){
		$m_split_linklist_int = $items;	
	}
	my $lists = $items / $m_split_linklist_int;
	$lists = sprintf("%d", $lists + 0.5); # Aufrunden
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
			msg_open_fehler2("$datei");
		}
	    # HTML-Linkliste erzeugen
		print OUT "<html>\n";
		print OUT "<head><title>Linkliste</title>\n";
		print OUT "<meta name=\"robots\" content=\"noindex,follow\" />\n";
		print OUT "</head>\n<body>\n";

		my $out = "";
		print OUT $lists_links;
		for (my $i = $curitem; $i < $m_split_linklist_int * $count; $i++){
			$out .= qq|<a href="$g_sdirurl/$$link_link[$i].html" target="__new">$$link_text[$i]</a><br>\n|;	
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



# urlencode 
sub urlencode {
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
	$x =~ s/ä/ae/g;	$x =~ s/ü/ue/g; $x =~ s/ö/oe/g;
	$x =~ s/Ä/ae/g;	$x =~ s/Ü/ue/g; $x =~ s/Ö/oe/g;
	$x =~ s/ß/ss/g; 
	$x =~ s/å/aa/g; $x =~ s/Å/aa/g; 
	$x =~ s/Ø/o/g;
	$x =~ s/é/e/g; $x =~ s/è/e/g;
	$x =~ s/[^a-z0-9\/]/$m_separator/ig; ## nicht alphanumerische Zeichen ersetzen ohne /
	$x =~ s/\s/$m_separator/g; ## nicht alphanumerische Zeichen ersetzen ohne /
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


# $_[0] = Datei
sub  msg_open_fehler2 {
	my $datei = $_[0];
	my $err   = $_[1];
	my $ln	  = $_[2];

	print "<b>Achtung:</b> $datei kann nicht erstellt werden<br>\n";
	print "<b>Fehler:</b> $err nahe Zeile $ln<br>\n";
	print "Prüfen Sie die Pfadeinstellungen und die Datei- / Verzeichnisrechte.<br>\n";
	print "<p><b>Der aktuelle Lauf des Static Builder wird abgebrochen!</b></p>";
	exit;
}


return 1;