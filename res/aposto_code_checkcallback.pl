} elsif ($pgid =~/^ok421355/) { ## aposto Antwortet auch mit POST
    plog "D, aposto callback (pretest=$FORM{PRETEST}): STATUS=$FORM{STATUS};BETRAG=$FORM{BETRAG};WKZ=$FORM{WKZ};MID=$FORM{MID};TRANSNR=$FORM{TRANSNR};HID=$FORM{HID};TNR=$FORM{TNR};\n";

    my $transnr = $FORM{TRANSNR};
    my ($sessionid, $time) = transactionid_split($transnr);
    my $result = "0"; ## Default: Error
    
    # IP des abfragenden Rechners bekannt? 
    if ($ENV{REMOTE_ADDR} eq '!APOSTO_IP!') {
        # Konnte TRANSNR korrekt aufgesplittet werden?
        if ($sessionid != -1 && $time != -1) {
            $key = $sessionid;
            my $cart=$temp_cart_dir . "/" . $key;
            
            # Cart-Datei vorhanden?
            if (open(CARTTEST, "<$cart")) {
                close(CARTTEST);
                refresh_form($cart); ## zusätzliche Daten holen
                undef $cart_prod_count; ## damit WK in jedem Fall  neu gelesen wird
                
                # Referenzeintrag aus Cart-Datei lesen
                my $chkdata = cart_read_var("aposto_421355_" . $FORM{TRANSNR});
                if ($chkdata) {
                    # und alle Referenzewerte mit den übergebenen Werten vergleichen
                    my ($hid, $sum, $currency, $pass) = split(";", $chkdata);
                    if ($hid eq $FORM{HID} &&
                         $sum eq $FORM{BETRAG} &&
                         $currency eq $FORM{WKZ} &&
                         $pass eq $FORM{PWT}
                    ) {
                        # Alles OK!
                        $result = $FORM{TRANSNR};
                    } else {
                        plog "D, aposto: data not matching [$hid=$FORM{HID}|$sum=$FORM{BETRAG}|$currency=$FORM{WKZ}|$pass=$FORM{PWT}]\n";
                    }
                } else {
                    plog "D, aposto: found no matching data for aposto_421355_$FORM{TRANSNR}\n";
                }
            } else {
                plog "D, aposto: found no matching cart for sessionid=$sessionid and time=$time\n";
            }
        } else {
            plog "D, aposto: invalid TRANSNR($FORM{TRANSNR})\n";
        }
    } else {
        plog "D, aposto: call from unknown ip $ENV{REMOTE_ADDR}\n";
    }
    
    if ($FORM{PRETEST} eq '1') { # Vorabprüfung
        plog "D, check1 returning $result\n";
        print "Content-type: text/html\n\n";
        print $result;
        exit;
    } else { # PRETEST <> '1' && STATUS == '000' # Buchung erfolgt, ebenfalls bestätigen
        if ($FORM{STATUS} ne '000') { # 
            plog "D, aposto: payment not executed (status=$FORM{STATUS})!";
            $result = "0";
        }
        plog "D, check2 returning $result\n";
        print "Content-type: text/html\n\n";
        print $result;
        
        if (!$result) {
            # Hier abbrechen um Durchführung der Bestellung zu verhinden.
            plog "D, aposto: aborting order process!\n";
            exit;
        }
    }