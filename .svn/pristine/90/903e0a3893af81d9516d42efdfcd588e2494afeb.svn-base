package altorder;
use strict; 
use Data::Dumper;

my $m_pSelf = 0;

## Benutzerdefinierte "die"-Nachrichtenbehandlung
## Programm gibt Meldung inkl. betroffener Codestelle aus
## und beendet den weiteren Programmablauf
$SIG{__DIE__} = \&dieerr;


#### used global functions ####
## main::syserr
## main::cart_read_var
## main::cart_write_var

#### used global variables ####
## %main::FORM

#### relevant formdata ####

sub new {
    my $invocant = shift;
    my $class   = ref($invocant) || $invocant;
    
    my %params = @_;
  
    ##Q## warum so viele Paramter ? 
    foreach my $param (qw/target step1templ step2templ step3templ step4templ funcWriteUser funcDoLogin funcCheckZahlungsdaten/) {
        main::syserr("missing param '$param'!") if (!defined $params{$param});
    }
    
    my $submitted;
    $submitted = $main::FORM{submitted};
    
    ## TODO LIEFERZONE? Ne entfällt, oder?
    ## Wahl der Zahlungsart kann nur auf Seite 3 erfolgen und ruft diese dann auch wieder auf.
    if ($params{target} eq 'chgzahl') {
        $params{target} = 'orderstep3';
    }
    
    if ($params{target} eq 'sshowidfr') {
        $params{target} = 'showidfr';
    }
    ##Q## warum so viele Variablen ? 
    
    my $self = {
        m_strTargetPage => $params{target},
        m_strSubmitted => $submitted,
        m_strStep1templ => $params{step1templ},
        m_strStep2templ => $params{step2templ},
        m_strStep3templ => $params{step3templ},
        m_strStep4templ => $params{step4templ},
        m_hAvailableSteps => { showidfr => 0, orderstep2 => 0, orderstep3 => 0, orderstep4 => 0, order => 0 },
        m_hFormdata => { showidfr => {}, orderstep2 => {}, orderstep3 => {}, orderstep4 => {}, order => {} },
        m_hRequired => { showidfr => {}, orderstep2 => {}, orderstep3 => {}, orderstep4 => {}, order => {} },
        m_hZahlErr => {},
        m_hRegisterErr => {},
        m_hLoginErr => {},
        m_strLogLevel => 'debug', # log | debug
        m_strRedirected => '',
        m_pFuncWriteUser => $params{funcWriteUser},
        m_pFuncDoLogin => $params{funcDoLogin},
        m_pFuncCheckZahlungsdaten => $params{funcCheckZahlungsdaten},
    };
    
    bless $self, $class;
    $m_pSelf = $self;
    
    if ($params{target} eq 'showidfr') {
        ## Schon angemeldet? Dann steht ordertype=login schon fest, erste Seite überspringen
        if ($main::userid) {
            $self->_debug("redirecting (already logged in [$main::userid]): " . $self->{m_strTargetPage} . " -> orderstep2" );
            my $location = "$ssp::xxpath?orderstep2,$ssp::xxsession,,,rd=" . $self->{m_strTargetPage};
            print "Status: 302 Found\n";
            print "Location: $location\n";
            print "URI: <$location>\n";
            print "Content-type: text/html\r\n\r\n";
        }
    }

    ##Q## warum wird statt diem Aufruf der richtigen Seite ien Redirekt gemacht ? 

    
    $self->_debug("\naltorder::new - start, target: " . $self->{m_strTargetPage} . ", submitted: $submitted, redirected: " . $main::FORM{rd} . ", params: " . Dumper(\%params));
    
    ## Alte Daten laden
    $self->_load_formdata();
    
    ## Wurden wir weitergeleitet?
    if (defined($main::FORM{rd})) {
        $self->{m_strRedirected} = $main::FORM{rd};
        delete $main::FORM{rd};
    }
    
    if ($self->{m_strSubmitted}) {
        ## Neue Daten einlesen
        $self->_update_formdata();
    }
    
    if ($self->{m_strTargetPage} eq 'orderstep2' && $self->{m_hRegisterErr}) {
        foreach my $key (keys(%{$self->{m_hRegisterErr}})) {
            $main::ERR_MESSAGE{$key} = $self->{m_hRegisterErr}->{$key};
            delete $self->{m_hRegisterErr}->{$key};
        }
    }
    
    if ($self->{m_strTargetPage} eq 'orderstep3' && $self->{m_hZahlErr}) {
        foreach my $key (keys(%{$self->{m_hZahlErr}})) {
            $main::ERR_MESSAGE{$key} = $self->{m_hZahlErr}->{$key};
        }
    }
    
    ## letzte Seite: alles nochmal verfügbar machen
    if (    $self->{m_strTargetPage} eq 'orderstep4' ||
            $self->{m_strTargetPage} eq 'order'
        ) {
        
        if ($self->{m_hFormdata}->{orderstep2}) {
            foreach my $key (keys(%{$self->{m_hFormdata}->{orderstep2}})) {
                $main::FORM{$key} = $self->{m_hFormdata}->{orderstep2}->{$key};
            }
        } 
        
        if ($self->{m_hFormdata}->{orderstep3}) {
            foreach my $key (keys(%{$self->{m_hFormdata}->{orderstep3}})) {
                $main::FORM{$key} = $self->{m_hFormdata}->{orderstep3}->{$key};
            }
        }
    }
    
    
    $self->_get_available_steps();
    
    if ($self->{m_strTargetPage} eq 'showidfr') {
        if ($self->{m_strRedirected} eq 'orderstep2') {
            foreach my $key (keys(%{$self->{m_hLoginErr}})) {
                $main::ERR_MESSAGE{$key} = $self->{m_hLoginErr}->{$key};
                delete $self->{m_hLoginErr}->{$key};
            }
        } else {
            foreach my $key (keys(%main::ERR_MESSAGE)) {
                delete $main::ERR_MESSAGE{$key};
            }
        }
    }
    
    $self->_store_formdata();
    
    if ($self->{m_hFormdata}) {
        if ($self->{m_hFormdata}->{$self->{m_strTargetPage}}) {
            foreach my $key (keys(%{$self->{m_hFormdata}->{$self->{m_strTargetPage}}})) {
                $main::FORM{$key} = $self->{m_hFormdata}->{$self->{m_strTargetPage}}->{$key};
            }
        }
    }
    
    $self->_debug("altorder::new -  ende, target: " . $self->{m_strTargetPage} . ", submitted: $submitted, redirected: " . $main::FORM{rd});
    $self->_debug("altorder::new - vaild, orderstep2: " . $self->{m_hAvailableSteps}->{orderstep2} .
                                        ", orderstep3: " . $self->{m_hAvailableSteps}->{orderstep3} .
                                        ", orderstep4: " . $self->{m_hAvailableSteps}->{orderstep4} .
                                        ", order: " . $self->{m_hAvailableSteps}->{order});
    $self->_debug("altorder::new - dump , " . Dumper($self));
    #$self->_debug("--- zahlung: " . $main::FORM{zahlung} );
    $self->_debug("--- ERR: " . Dumper(\%main::ERR_MESSAGE) );
    
    $main::FORM{ordertype} = $self->{m_hFormdata}->{ordertype};
    
    return $self;
}

sub _update_formdata {
    my $self = shift;
    
    my $deloldrequireds = 1;
    
    foreach my $key (keys(%main::FORM)) {
        if ($key eq 'ordertype') {
            $self->{m_hFormdata}->{ordertype} = $main::FORM{$key};
        } elsif ($key eq 'submitted') {
            $self->{m_strSubmitted} = $main::FORM{$key};
        } else {
            if ($key =~ /(\w+)_required/) {
                if ($deloldrequireds) {
                    ## Required-Felder neu einlesen.
                    ## Beim Wechsel der Zahlungsarten werden für dieselbe Seite unterschiedliche Felder verwendet.
                    if ($self->{m_hRequired}->{$self->{m_strSubmitted}}) {
                        foreach my $key (keys(%{$self->{m_hRequired}->{$self->{m_strSubmitted}}})) {
                            delete $self->{m_hRequired}->{$self->{m_strSubmitted}}->{$key};
                        }
                    }
                    $deloldrequireds = 0;
                }
                if (!$self->{m_hRequired}->{$self->{m_strSubmitted}}) {
                    $self->{m_hRequired}->{$self->{m_strSubmitted}} = { $1 => $main::FORM{$key} };
                } else {
                    $self->{m_hRequired}->{$self->{m_strSubmitted}}->{$1} = $main::FORM{$key};
                }
            } else {
                my $save = 1;
                if ($key eq 'zahlung') {
                    $save = 0 if ($self->{m_strSubmitted} ne 'orderstep3');
                }
                if ($save) {
                    if (!$self->{m_hFormdata}->{$self->{m_strSubmitted}}) {
                        $self->{m_hFormdata}->{$self->{m_strSubmitted}} = { $key => $main::FORM{$key} };
                    } else {
                        $self->{m_hFormdata}->{$self->{m_strSubmitted}}->{$key} = $main::FORM{$key};
                    }
                }
            }
        }
    }
}

sub is_page_available {
    my $self = shift;
    my %params = @_;
    
    my $target = $params{page} || $self->{m_strTargetPage};
    
    #return 1 if (($target eq 'sshowidfr' || $target eq 'showidfr') && $self->{m_hAvailablePages}->{step1});
    
    return $self->{m_hAvailableSteps}->{$target};
}

sub redirect_on_error {
    my $self = shift;
    my %params = shift;
    
    my $cmd = "";
    
    $cmd = "showcart" if ($self->{m_strTargetPage} eq 'showidfr');
    $cmd = "showidfr" if ($self->{m_strTargetPage} eq 'orderstep2');
    $cmd = "orderstep2" if ($self->{m_strTargetPage} eq 'orderstep3');
    $cmd = "orderstep3" if ($self->{m_strTargetPage} eq 'orderstep4');
    $cmd = "orderstep4" if ($self->{m_strTargetPage} eq 'order');
    
    if (!INLINEMESSAGES!) { ## Inline-Msgs
        $self->_debug("redirecting: " . $self->{m_strTargetPage} . " -> $cmd" );
        my $location = "$ssp::xxpath?$cmd,$ssp::xxsession,,,rd=" . $self->{m_strTargetPage};
        print "Status: 302 Found\n";
        print "Location: $location\n";
        print "URI: <$location>\n";
        print "Content-type: text/html\r\n\r\n";
    } else {
        ## Messageseite anzeigen
        main::message(join("<br>", values(%main::ERR_MESSAGE)));
    }
}



## page = step2 | step3 | step4 | order
sub _get_available_steps {
    my $self = shift;
    my %params = @_;
    
    $self->{m_hAvailableSteps}->{showidfr} = 1;
    
    ## Ab Step2 muss eine Auswahl getroffen worden sein
    my $bMadeSelection =    $self->{m_hFormdata}->{ordertype} eq 'login' ||
                            $self->{m_hFormdata}->{ordertype} eq 'register' ||
                            $self->{m_hFormdata}->{ordertype} eq 'noacc';
    
    if (!$bMadeSelection) {
        $self->_debug("no selection made");
        return;
    }
    
    
    ## Ab Step3 muss 
    ## - eine Kundennr verfügbar sein bzw. alle Pflichtfelder müssen ausgefüllt worden sein
    ## - Email muss auch korrekt aufgebaut sein
    ## - pass == pass2
    my $bValidAccount =     $main::userid || 
                            $self->{m_hFormdata}->{ordertype} eq 'noacc';
    
    #$self->{m_hFormdata}->{*_required} gesetzt!!!
    
    {
        #return 1 if ($params{page} eq 'step2');
        $self->_debug("C: _check_required_fields(page => 'showidfr')");
        if (!$main::userid && $self->{m_hFormdata}->{ordertype} eq 'login') {
            if ($self->{m_strRedirected}) {
                if (!$self->_check_required_fields(page => 'showidfr')) {
                    return;
                }
            }
            
            
                #$self->_debug("Not logged in... Retry ;)");
                
                my $status = $self->{m_pFuncDoLogin}();
                if ($status != 1) {
                    if (!scalar(%main::ERR_MESSAGE)) {
                        $main::ERR_MESSAGE{pass} = "Einloggen nicht erfolgreich...";
                    }
                    #main::show(9);
                    #exit 0;
                    #$self->{m_hAvailableSteps}->{showidfr} = 0;
                    $self->_debug("USER *NOT* LOGGED IN! ($status), ERR_MESSAGE: " . Dumper(\%main::ERR_MESSAGE));
                    return;
                } else {
                    #require "Ibossp.pm";
                    $self->_debug("DELETING orderstep2 DATA!");
                    if ($self->{m_hFormdata}->{orderstep2}) {
                        foreach my $key (keys(%{$self->{m_hFormdata}->{orderstep2}})) {
                            delete $self->{m_hFormdata}->{orderstep2}->{$key};
                        }
                    }
                    
                    ## Nach dem Neueinlesen der Kundendaten kann erst mal nur das Bestellformular angezeigt werden
                    $self->{m_hAvailableSteps}->{orderstep2} = 1;
                    return;
                    #die Dumper($self);
                    #main::readUser($main::userid);
                }
                
            
        }
        
        ###
        ## Step2 kann aufgerufen werden
        ###
        $self->{m_hAvailableSteps}->{orderstep2} = 1;
        
        $self->_debug("C: _check_required_fields(page => 'orderstep2')");
        if (!$self->_check_required_fields(page => 'orderstep2')) {
            return;
        }
        
        $self->_debug("C: registering?");
        ## Sonderbehandlung: Neuanmeldung!
        if ($self->{m_hFormdata}->{ordertype} eq 'register' && $self->{m_strSubmitted} eq 'orderstep2') {
            ## Der Benutzername ist die eMail Adresse 
            
            if (!$main::userid) {
                $main::FORM{$main::pf_user} = $main::FORM{$main::pf_eMail};
                
                
                my $pre = ssp::db_get_prefix();
                my $USR = $pre . "USR";
                my $ref = $main::dbh->selectall_arrayref("SELECT COUNT(*) FROM $USR WHERE LOGIN='" . $main::FORM{$main::pf_user} . "'");
                if ($ref->[0]->[0]) {
                    ## Benutzername schon vergeben
                    
                    # Registrierung nicht erlaubt, Hinweis auf Passwort vergessen ausgeben
                    
                    $self->{m_hRegisterErr}->{pass2} = $main::RES{"$main::lng-TEXT413"} || "Für die angegebene Email-Adresse wurde schon ein Account angelegt.[br]Bitte melden Sie sich unter diesem Account an.[br]Sollten Sie Ihr Passwort vergessen haben, wählen Sie bitte die Erinnerungsfunktion.";
                    $self->_debug("USERNAME ALREADY TAKEN");
                    return;
                } else {
                    my $userid = $self->{m_pFuncWriteUser}();
                    $self->_debug("USER REGISTERED (" . $main::FORM{$main::pf_user} . ", " . $userid . ")");
                    my $status = $self->{m_pFuncDoLogin}();
                    if ($status != 1) {
                        $self->_debug("USER *NOT* LOGGED IN! ($status), ERR_MESSAGE: " . Dumper(\%main::ERR_MESSAGE));
                        return;
                    }
                    $self->_debug("USER LOGGED IN!");
                }
            } else {
                $self->_debug("USER ALREADY LOGGED IN ($main::userid)");
            }
        }
        
        $self->_debug("C: step3 ok?");
        ## Ab Step3 muss eine Kundennr verfügbar sein
        if ($main::userid || 
            $self->{m_hFormdata}->{ordertype} eq 'noacc') ## Shopeinstellung prüfen!!! 
        {
        
           

            ###
            ## Step3 kann aufgerufen werden
            ###
            $self->{m_hAvailableSteps}->{orderstep3} = 1;
            
            if (!$self->{m_hFormdata}->{orderstep3}) {
                return;
            }
            
            if (!$self->_check_required_fields(page => 'orderstep3')) {
                return;
            }
            
            my $invoice = $self->{m_pFuncCheckZahlungsdaten}();
            if (scalar(keys(%main::ERR_MESSAGE))) {
                $self->_debug("Zahlungsdaten nicht ok: " . Dumper(\%main::ERR_MESSAGE));
                $self->{m_hZahlErr} = { %main::ERR_MESSAGE };
                return;
            } else {
                if ($self->{m_hZahlErr}) {
                    foreach my $key (keys(%{$self->{m_hZahlErr}})) {
                        delete $self->{m_hZahlErr}->{$key};
                    }
                }
            }
            
            $self->{m_hAvailableSteps}->{orderstep4} = 1;
            
            if (!$self->_check_required_fields(page => 'orderstep4')) {
                return;
            }
            
            $self->{m_hAvailableSteps}->{order} = 1;
            
            
            
            ### 
            ## Step4 es muss 
            ## - eine Zahlart gewählt sein
            ## - evtl. Bankdaten müssen korrekt sein
            ## - evtl. KK-Daten müssen korrekt sein
            ## - evtl. Zahlungssystem!!!
            ###
            
        } else {
            $self->_debug("no account and not ordertype == noacc");
        }
    }
    
    return;
}

sub _check_required_fields {
    my $self = shift;
    my %params = @_;
    
    my $page = $params{page};
    
    my @missing = ();
    
    return 1 if (!$self->{m_hRequired}->{$page});
    
    my @req_fields = keys(%{$self->{m_hRequired}->{$page}});
    if (!scalar(@req_fields)) { ## Irgendeines muss es geben...
        $self->_debug("no required fields for page '$page'");
        return;
    }
    
    #die Dumper(@req_fields);
    #die Dumper($self->{m_hRequired}->{$self->{m_strTargetPage}});
    foreach my $field (@req_fields) {
        my $bCheckNow = (defined $self->{m_hRequired}->{$page}->{$field} ? 1 : 0);
        my $strMustCheckIn = 0;#$self->{m_hRequired}->{$self->{m_strTargetPage}}->{$field}->{page};

=head        
        if ($page eq 'orderstep2') {
            $bCheckNow = 1 if ( $strMustCheckIn eq 'orderstep2');
        } elsif ($page eq 'orderstep3') {
            $bCheckNow = 1 if ( $strMustCheckIn eq 'orderstep2' ||
                                $strMustCheckIn eq 'orderstep3');
        } elsif ($page eq 'orderstep4') {
            $bCheckNow = 1 if ( $strMustCheckIn eq 'orderstep2' ||
                                $strMustCheckIn eq 'orderstep3' ||
                                $strMustCheckIn eq 'orderstep4');
        } elsif ($page eq 'order') {
            $bCheckNow = 1 if ( $strMustCheckIn eq 'orderstep2' ||
                                $strMustCheckIn eq 'orderstep3' ||
                                $strMustCheckIn eq 'orderstep4' ||
                                $strMustCheckIn eq 'order');
        }        
=cut
        
        if ($bCheckNow) {
            my $test = $field;
            $test =~ s/_required//;
            if (!length($self->{m_hFormdata}->{$page}->{$test})) {
                ## Required-Feld nicht gefüllt
                push(@missing, $test);
                $main::FORM{$test} = "";
                $main::ERR_MESSAGE{$test} = $self->{m_hRequired}->{$page}->{$field};
            }
        }
    }
    
    ## Sonderbehandlung Kundenneuanmeldung
    if (!$main::ERR_MESSAGE{pass}) { ## Eh schon ein Fehler?
        if ($self->{m_hFormdata}->{ordertype} eq 'register' && $page eq 'orderstep2') {
            if ($self->{m_hFormdata}->{$page}->{pass} ne $self->{m_hFormdata}->{$page}->{pass2}) {
                $main::ERR_MESSAGE{pass} = $main::RES{"$main::lng-TEXT403"};#,$main::RES{"$main::lng-TEXT401"},0);
                push(@missing, 'pass');
            }
            if (length($self->{m_hFormdata}->{$page}->{pass}) < 4) {
                $main::ERR_MESSAGE{pass} = $main::RES{"$main::lng-TEXT402"};#,$main::RES{"$main::lng-TEXT401"},0);
                push(@missing, 'pass');
            }
        }
    }
    
    
    if (scalar(@missing)) {
        $self->_debug("missing required fields for page $page: " . join(", ", @missing) . " ERR_MESSAGE: " . Dumper(\%main::ERR_MESSAGE));
        return 0;
    } else {
        return 1;
    }
}

sub _load_formdata {
    my $self = shift;
    
    my $formdata = ssp::cart_read_var('altorder_formdata');
    my $required = ssp::cart_read_var('altorder_required');
    my $zahlerr = ssp::cart_read_var('altorder_zahlerr');
    my $registererr = ssp::cart_read_var('altorder_registererr');
    my $loginerr = ssp::cart_read_var('altorder_loginerr');
    
    $self->{m_hFormdata} = unserialize($formdata) if ($formdata);
    $self->{m_hRequired} = unserialize($required) if ($required);
    $self->{m_hZahlErr} = unserialize($zahlerr) if ($zahlerr);
    $self->{m_hRegisterErr} = unserialize($registererr) if ($registererr);
    $self->{m_hLoginErr} = unserialize($loginerr) if ($loginerr);
}

sub _store_formdata {
    my $self = shift;
    
    main::cart_write_var('altorder_formdata', serialize($self->{m_hFormdata}));
    main::cart_write_var('altorder_required', serialize($self->{m_hRequired}));
    main::cart_write_var('altorder_zahlerr',  serialize($self->{m_hZahlErr}));
    main::cart_write_var('altorder_registererr',  serialize($self->{m_hRegisterErr}));
    main::cart_write_var('altorder_loginerr',  serialize($self->{m_hLoginErr}));
}


sub _dumpObj {
    my $self = shift;
    main::syserr("<pre>" . Dumper($self) . "</pre>");
}

sub _log {
    my $self = shift;
    my $msg = shift;
    
    $self->_writelogline("L, " . $msg) if ($self->{m_strLogLevel} eq 'log' || $self->{m_strLogLevel} eq 'debug');
}

sub _debug {
    my $self = shift;
    my $msg = shift;
    
    $self->_writelogline("D, " . $msg) if ($self->{m_strLogLevel} eq 'debug');
}

sub _writelogline {
    my $self = shift;
    my $msg = shift;
    
    if ($msg !~ /\n$/) { $msg .= "\n"; }
    
    my ($sec,$min,$hour,$mday,$mon,$year,$wday,$yday,$isdst) = localtime(time);
    $year += 1900;
    $mon += 1;
    
    #open(F, ">>", "altorder_log.txt") or die $!;
    #print F sprintf("%02d.%02d.%04d %02d:%02d:%02d %s", $mday, $mon, $year, $hour, $min, $sec, $msg);
    #close(F);
}

sub _get_next_page {
    my $self = shift;
    
    return 'orderstep2' if ($self->{m_strTargetPage} eq 'showidfr' || $self->{m_strTargetPage} eq 'sshowidfr');
    return 'orderstep3' if ($self->{m_strTargetPage} eq 'orderstep2');
    return 'orderstep4' if ($self->{m_strTargetPage} eq 'orderstep3');
    return 'order'      if ($self->{m_strTargetPage} eq 'orderstep4');
    
    return 'showidfr'; ## nötig?
}
















## Parameter: 
##		$msg		Auszugebende Nachricht
## Rückgabe:
##		-
sub dieerr {
	my $msg = shift;
	
    no strict; 
    
    $msg = ssp::qform($msg);
    $msg =~ s/\r//g;
    $msg =~ s/\n/<br>/g;
    
	print "Content-type:text/html\n\n";
	my $out = qq|
		<html>
			<head>
                <title>Kritischer Fehler</title>
                <style type="text/css">
                    p {padding-left:20px;}
                    th {text-align:left;}
                </style>
            </head>
			<body>
				<h1>Kritischer Fehler</h1>
			|;
	
	## Fehlermeldung		
	$out .= qq|<h2>Died in</h2><p>| . (caller(1))[3] . " (" . (caller(1))[2] . ")</p>";
    $out .= qq|<h2>Error</h2><p>$msg</p>|;
    
    ## Ab hier nur dem Admin anzeigen!
    if (1) {
        $out .= qq|<h2>Call-stack</h2><ul>|;
    	
    	## Call-Stack ausgeben
    	my $i = 2;
    	my $caller = (caller($i))[3];
    	while (length($caller)) {
    		$out .= "<li>" . ($i-1) . ": " . (caller($i))[3] . "</li>";
    		$i++;
    		$caller = (caller($i))[3];
    	}
    	$out .= "</ul>";
        
        $out .= "<h2>\$self</h2>";
        $out .= "<pre>" . Dumper($m_pSelf) . "</pre>";
        
        $out .= "<h1>System infos</h1>";
        $out .= "<h2>OS</h2><p>".$^O."</p>";
        $out .= "<h2>Perl</h2><p>$]<br>".$^X."</p>";
        
    	$out .= qq|
            <h2>Include paths (\@INC)</h2>
            <p><ul><li>|.join("</li><li>", @INC).qq|</li></ul></p>
            |;        
                   
        
        $out .= qq|<h2>Loaded modules (\%INC)</h2><p><table><tr><th>Module</th><th>Version</th><th>Key</th><th>Path</th></tr>|;
        foreach my $key (sort(keys(%INC))) {
            my $mod = $key;
            $mod =~ s/\//::/g;
            $mod =~ s/\.\w+$//g;
            my $versionvar = "$mod" . "::VERSION";
            my $version = $$versionvar;
            $out .= qq|
                <tr>
                    <td>$mod</td>
                    <td>$version</td>
                    <td>$key</td>
                    <td>$INC{$key}</td>
                </tr>
            |;
        }
        $out .= "</table></p>";
        
        $out .= "<h2>Env</h2><p><table>";
        foreach my $key (sort(keys(%ENV))) {
            $out .= qq|<tr><td>$key</td><td>$ENV{$key}</td></tr>|;
        }
        $out .= "</p></table>";
    }
                
    $out .= qq| <p>
                	<form>
						<input type="button" value="zurück" onClick="history.back()">
					</form>
				</p>
			</body>
		</html>|;
	
	print $out;
	exit(1);
}

sub serialize {
  my ($ref) = @_;
  my $s;

  #if this is a hash/array, recurse down into it.
  if (ref($ref) =~ /hash|array/i) {
	$s = serialize_sub($ref, '', 1);
  }

  #if this is a single value (string or int)
  #  thanks to Ron Grabowski [ronnie (at) catlover.com] for pointing
  #  out the the need for serialization of single values
  else {
  	return serialize_value($ref);
  }

  return $s;
}

sub serialize_sub {
  my ($ref, $k, $no_key) = @_;
  my $s;

  #The key's name
  $s .= serialize_value($k)
  	unless ($no_key);
  	#the very top level of a hash/array should *not* have a keyname

  if ($no_key) {
	#print "\n\nno_key is set, ref=$ref, ". ref($ref) .", k=$k, s=$s\n\n";
  }

  #This is a hash ref (recurse thru the structure)
  if ( ref($ref) =~ /hash/i) {
	#The data in the hashref
	my $num = keys(%{$ref});
	$s .= "a:$num:{";
	foreach my $k ( keys(%$ref) ) {
		$s .= serialize_sub( $$ref{$k}, $k );
	}
	$s .= "}";

  }

  #This is an array ref (recurse thru the structure)
  elsif ( ref($ref) =~ /array/i) {
	#The data in the arrayref
	my $num = @{$ref};
	$s .= "a:$num:{";
	for (my $k=0; $k < @$ref; $k++ ) {
		$s .= serialize_sub( $$ref[$k], $k ) ;
	}
	$s .= "}";

  }

  #Scalar value (doesn't have a ref)
  elsif ( !ref($ref) ) {
	$s .= serialize_value($ref);
  }

  #Some type of reference that can't be handled. Throw error.
  else {
	  die("Cannot handle $ref = type (". ref($ref) .")" )
  }

  return $s;
}

sub serialize_value {
  my ($value) = @_;
  my $s;

  #this is an integer
  # Thanks to Konrad Stepien <konrad@interdata.net.pl>
  # for pointing out correct handling of negative numbers.
  if ($value =~ /^\-?\d+$/) {
	# if larger than 32 bits, serialize it as a double
	if (abs($value) > 2**32) {
		$s = "d:$value;";
	}
	else {
		$s = "i:$value;";
	}
  }

  #this is a double
  # Thanks to Konrad Stepien <konrad@interdata.net.pl>
  # for pointing out correct handling of negative numbers.
  elsif ($value =~ /^\-?(\d+)\.(\d+)$/) {
  	$s = "d:$value;";
  }

  #this is a NULL value
  #
  # Only values of "\0" will be serialized as NULL
  # Empty strings are not NULL, they are simply empty.
  # Note: this differs from v0.7 where a string "NULL" would
  #     be serialized as NULL.
  elsif ($value eq "\0")  {
  	##print "NULL: \"$value\" \n";
  	$s = "N;";
  }

  #this is a string
  else {
	my $vlen = length($value);
  	$s = "s:$vlen:\"$value\";";
  }

  return $s;
}

sub unserialize {
  my ($string) = @_;


  #this is a serialized hash/array
  # "s" added to regexp, email from: Joel A. Chornik [joel (at) elserver.com]
  if ( $string =~ /^a:(\d+):({(.*)})$/s )
  {
  	my $keys  = $1 * 2;  		#keys in this serialized array
	my @chars = split(//, $2);	#turn the data into an array of chars
	undef $string;			#to save memory.

	return unserialize_sub( {}, $keys, \@chars);
  }


  #thanks to Ron Grabowski [ronnie (at) catlover.com] for the following
  #single value string and integer code

  #this is a single string
  elsif ($string =~ /^s/)
  {
  	$string =~ /^s:(\d+):/;
	return substr($string, length($1) + 4, $1);
  }

  #this is a single integer or double value
  #  handled the same way
  elsif ($string =~ /^i|^d/)
  {
  	return substr($string, 2) + 0;
  }

  #thanks to Julian Jares [jjares (at) uolsinectis.com.ar] for pointing out
  #the lack of, and contributing code for NULL value handling.

  #this is a NULL value
  #return something equivilent to "NULL" in perl-world
  elsif ($string == /^N/i) {
  	#return equivalant of NULL
  	return "\0";
  }

  #invalid data
  else
  {
  	#die("Trying to unserialize bad data!");
  	return '';
  }


}


sub unserialize_sub {
  my ($hashref, $keys, $chars) = @_;
  my ($temp, $keyname, $skip, $strlen);
  my $mode = 'normal';		#default mode

  #it loops through each
  #
  #
  while ( defined(my $c = shift @{$chars}) )
  {
	

  #string processing
  #format: s:length:"data"

	if ($mode eq 'string') {
		$skip = 1;	#how many chars should 'readstring' skip?
				#consider all strings have '"' at beginning...

		#find out how many chars need to be read
		if ($c =~ /\d+/) {
			#get the length of string
			$strlen = $strlen . $c;
			
		}

		#if we already have a length, and see ':', we know that
		#the actual string is coming next (see format above)

		if (($strlen =~ /\d+/) && ($c eq ':')) {
			$mode = 'readstring';
		}

	}

	#read in $strlen number of characters (aka. the whole string)
	elsif ($mode eq 'readstring') {
		#skip the appropriate amount of chars
		next 			if ($skip-- > 0);
		$mode = 'set', next	if (!$strlen--);

		#grab characters until we reach $strlen
		$temp .= $c;

	}


  #integer processing
  #format: i:data
	elsif ($mode eq 'integer') {
		next 			if ($c eq ':');
		$mode = 'set', next	if ($c eq ';');

		#grab integers
		# Thanks to Konrad Stepien <konrad@interdata.net.pl>
		# for pointing out correct handling of negative numbers.
		if ($c =~ /\-|\d+/) {
			if ($c eq '-') {
				$temp .= $c unless $temp;
			} else {
				$temp .= $c;
			}
		}


	}


  #double processing
  #format: d:data
	elsif ($mode eq 'double') {
		next 			if ($c eq ':');
		$mode = 'set', next	if ($c eq ';');

		#grab integers and decimal points
		# Thanks to Konrad Stepien <konrad@interdata.net.pl>
		# for pointing out correct handling of negative numbers.
		if ($c =~ /\-|\d+|\./) {
			if ($c eq '-') {
				$temp .= $c unless $temp;
			} else {
				$temp .= $c;
			}
		}

	}


  #thanks to Julian Jares [jjares (at) uolsinectis.com.ar] for pointing out
  #the lack of, and contributing code for NULL value handling.

  #null value processing
  #format: N
	elsif ($mode eq 'null') {

		#set $temp to something equivilent to PHP's NULL,
		#AFAIK, in perl-speak, is "\0".
		#temp should not be set to an empty string, becuase PHP serializes
		#empty strings as 's:0:"";', not 'N;' -- only true NULL values
		#should be serialized as 'N;', thus when we un-serialize, we should
		#be faithful and give perl a "\0" or equivilent NULL value.

		$temp = "\0";

		$mode = 'set', next;
	}


  #array processing
  #format: a:num_of_keys:{...}
	elsif ($mode eq 'array') {

		#end of array definition, start processing it
		if ($c eq '{') {

			#recurse to get the sub-array
			$$hashref{$keyname} =
				unserialize_sub( $$hashref{$keyname}, ($temp * 2), $chars );

			#begin processing as normal again
			undef $keyname;
			$mode = 'normal';

		}

		#find out how many keys are in this sub-array
		elsif ($c =~ /\d+/) {
			$temp = $temp . $c;
			
		}

	}


  #set the thing that's waiting for information ('key' or 'value')
  #to the current data held in $temp
	elsif ($mode eq 'set') {

  		#(the keyname has already been specified)
  		#so, $temp is a value for the keyname
  		if (defined($keyname)) {
  			$$hashref{$keyname} = $temp;

			#blank out keyname
			undef $keyname;

		}

  		#$temp is a keyname
  		else {
  			$keyname = $temp;
  		}

		$mode = 'normal';
	}





	if ($mode eq 'normal') {
		#blank out temp vars
		$strlen = $temp = '';

		if (!$keys)
		{
			return $hashref;
		}

		#Upcoming information is integer
		if ($c eq 'i')
		{
			$mode = 'integer';
			$keys--;
		}
		#Upcoming information is a double
		if ($c eq 'd')
		{
			$mode = 'double';
			$keys--;
		}
		#Upcoming information is a bool,
		#which is the same as an int in perl.
		if ($c eq 'b')
		{
			$mode = 'integer';
			$keys--;
		}
		#Upcoming information is string
		if ($c eq 's')
		{
			$mode = 'string';
			$keys--;
		}
		#Upcoming information is array/hash
		if ($c eq 'a')
		{
			$mode = 'array';
			$keys--;
		}
		#Upcoming information is a null value
		if ($c eq 'N')
		{
		        $mode = 'null';
			$keys--;
	        }

	}



  }#while



  #technically, you should never hit this, becuase
  #the value of $keys should be exactly the value of
  #keys that need to be unserialized, and the loop
  #should never exit from lack of characters
  return $hashref;
}


return 1;