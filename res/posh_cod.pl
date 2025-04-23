        if (!$liveview && ($zahlungssystem[$gzahlungsart_index] == 735884) && length($posh_user) && length($posh_pass)) {
            use LWP::UserAgent; 
            use Crypt::SSLeay; # force early warning if not installed
            
            # Warenkorb bilden damit Gesamtpreis zur Verfügung steht
            $main::TMPBUFFER = "";
            myshowcart('','',0,'TMPBUFFER',0,1,1,1); 
            
            my $auth_server = 'coposweb.companydirect.de:443';
            my $auth_realm = 'POSH';
            my $posh_url = "https://coposweb.companydirect.de/posh/cmd/posh/tpl/txn_result.tpl";
            my $posh_timeout = 35;
            my @posh_credentials = ( $auth_server, $auth_realm, $posh_user, $posh_pass );
            my $bLogCardnumber = ('!POSH_LOG_CARDNUMBER!' eq 'yes' ? 1 : 0);
            
            # Meldung: Falsche Daten
            my @posherr_errors = (100, 2014,2016,2018,2040,2042,2048,2090,2092,2094,2202,2204);
            # Meldung: Momentan nicht prüfbar, evtl. wiederholen
            my @posherr_retry = (8001,8003,8005,8007,8009,8011,8031,8033,9001,9003);
            
            # Vorgangsnummer muss eindeutig sein.
            # Bei 2 Bestellungen pro Session hilft dann das Anhängen eines Index an die Sessionid
            my $posh_id = int(main::cart_read_var('POSH_ORDERID')); $posh_id++;
            main::cart_write_var('POSH_ORDERID', $posh_id);
            my $orderid = $key . "_" . $posh_id;
            
            my $expdate = substr($FORM{$pf_GJahr}, 2, 2);
            $expdate .= sprintf("%02d", $FORM{$pf_GMonat});
            
            if (length($FORM{KPSumme}) > 4) {
                $FORM{KPSumme} = "";
            }
            
            my %posh_vals = (
                orderid   => "$orderid",                # muß eindeutig sein
                command   => "preauthorization",        # Reservierung, wird später über Software gebucht
                creditc   => $FORM{$pf_KNr},            # Kreditkartennummer
                cvcode    => $FORM{KPSumme},            # Kartenprüfwert
                expdat    => $expdate,                  # Verfall JJMM
                currency  => $currency,                 # Währung
                amount    => int($cp_sumto * 100),      # Betrag in Cent
            );
            
            undef $FORM{KPSumme};
            
            my $ua = new LWP::UserAgent;
            $ua->timeout($posh_timeout);
            $ua->credentials('coposweb.companydirect.de:443', 'POSH', $posh_user, $posh_pass);
            my $resp = $ua->post($posh_url, \%posh_vals);

            # store HTTP status
            my %result = ();
            $result{httpstat} = $resp->status_line;

            # parse response (URL-encoded string) and return as hash to calling function
            if ( $resp->is_success ) {
                my @arr = split ('&', $resp->content);
                for (@arr) {
                    /^(.+)=(.*)$/;
                    if ( defined($1) && defined($2) ) {
                        $result{$1} = $2;
                        $result{$1} =~ s/%([\dA-Fa-f][\dA-Fa-f])/pack "C", hex($1)/eg;
                    }
                }
            }
            
            if ($result{httpstat} =~ /^(\d+)/) {
                if ($1 < 200 || $1 > 299) { # 200-299: Success
                    # Verbindungsfehler wie interne Fehler behandeln
                    $result{posherr} = -1;
                }
            }
            
            # Prüfsumme darf nicht gespeichert werden. Also sicherheitshalber nochmal löschen.
            delete $posh_vals{cvcode};
            my $cardnumberBAK = $FORM{$pf_KNr};
            # Kartennummer nicht komplett speichern
            if (!$bLogCardnumber) {
                my $masked = $result{creditc};
                if (!length($masked)) { 
                    $masked = $FORM{$pf_KNr}; 
                    if (!($masked =~ s/(\d)(.*)(\d{4})/$1***********$3/)) {
                        $masked = "***";
                    }
                }
                # Es kann die zurückgegebene Nummer verwendet werden.
                # Dort sind die meisten Ziffern durch * maskiert.
                $posh_vals{creditc} = $masked;
                $FORM{$pf_KNr} = $masked;
                $log1 =~ s/$cardnumberBAK/$masked/g;
                $log2 =~ s/$cardnumberBAK/$masked/g;
            }
            
            ## Call und Result loggen
            main::plog("D,POSHCALL: " . join ('&', map {"$_=$posh_vals{$_}"} sort keys %posh_vals) . "\n");
            main::plog("D,POSHRESULT: " . join ('&', map {"$_=$result{$_}"} sort keys %result) . "\n");
            ## Und für Mailausgabe bereitstellen
            $FORM{POSHInfos} = join ("\n", map {"$_=$result{$_}"} sort keys %result);
            
            ## Rückgaben auswerten
            my $errmsg = "";
            my $errabort = 0;
            
            if ($result{posherr} != 0) { ## Fehler...
                if (grep(/$result{posherr}/, @posherr_errors)) {
                    $errmsg .= lang::get("TEXT170");
                } elsif (grep(/$result{posherr}/, @posherr_retry)) {
                    $errmsg .= lang::get("TEXT171");
                } else {
                    ## interner Fehler, nicht ausgeben
                    $errmsg .= lang::get("TEXT172");
                }
            }
            
            if ($invoice eq "KKarte") {
                if ($result{posherr} != 0) {
                    plog "E,",$log1,$log2,"\n";
                    $ERR_MESSAGE{$pf_KNr} = $errmsg;
                    if (!INLINEMESSAGES! == 0) { ## im Formular
                        message($errmsg,lang::get("TEXT014"),0);
                    }
                }
                $invoice .= "\nKartenTyp:".$FORM{$pf_KGesellschaft}."\nKartennummer:". $FORM{$pf_KNr};
                $invoice .= "\nGültigkeit:" . $FORM{$pf_GMonat} ."/" . $FORM{$pf_GJahr};
            } else {
                ## unknown invoice
            }
            
            $bIsChecked = 1;
        }