			} elsif (
                $pgid =~/^ok792355/ ||  # CC
                $pgid =~/^ok792356/ ||  # Lastschrift
                $pgid =~/^ok792357/     # Giropay
            ) { 
            
            # POST immer beantworten
            print "content-type: text/plain\n\n";
            
            plog "D, telecash2 checkcallback key $key, pgid $pgid\n";
            #my %params = ();
            #
            #foreach my $field (qw/
            #    approval_code
            #    oid
            #    refnumber
            #    status
            #    txndate_processed
            #    tdate
            #    fail_reason
            #    notification_hash
            #    processor_response_code
            #    fail_rc
            #    terminal_id
            #    ccbin
            #/) {
            #    $params{$field} = $main::FORM{$field};
            #    #$main::FORM{'tc' . $field}  = $params{$field};
            #}
            
=head
$VAR1 = {
          'status' => 'GENEHMIGT',
          'refnumber' => '887652',
          'oid' => '68591565372618929297',
          'expmonth' => '12',
          'txntype' => 'sale',
          'response_code_3dsecure' => '7',
          'processor_response_code' => '00',
          'comments' => 'Hello world',
          'currency' => 978,
          'paymentMethod' => 'M',
          'expyear' => '2016',
          'terminal_id' => '54000015',
          'approval_code' => 'Y:223344:0000454292:PPXM:1976527708',
          'ccbin' => '550000',
          'txndate_processed' => '04.10.11 13:55:04',
          'timezone' => 'CET',
          'notification_hash' => '2745d5285a9be788857a7fa97c0485f2b20037e4',
          'cardnumber' => '(MasterCard) ... 0004',
          'tdate' => '1317729304',
          'chargetotal' => '20,00'
        };

=cut            
            
            ## Alle Variablen umbenennen, damit kein Konflikt zu den restlichen Shop-Daten entstehen kann
            my %tmp = ();
            foreach my $key (keys(%main::FORM)) {
                $tmp{'telecash_' . $key} = $main::FORM{$key};
                delete $main::FORM{$key};
            }
            foreach my $key (keys(%tmp)) {
                $main::FORM{$key} = $tmp{$key};
            }
            
            
            
            # Callback kann zur Fehlersuche oder zum Mitloggen verwendet werden.
            if (defined &Callback::external_payment_response) {
                &Callback::external_payment_response(
                    'telecash2',
                    { 
                        notification        => \%main::FORM,
                    }
                );
            }
            
            my ($sessionid, $timekey) = transactionid_split($main::FORM{telecash_oid});
            
            my $cart=$temp_cart_dir . "/" . $sessionid;
            
            if (!-e($cart)) {
                main::plog("D, telecash2 checkcallback ($sessionid): ERR cart doesnt exist\n");
                exit;
            }
            
            refresh_form($cart); ## zusätzliche Daten holen
            undef $cart_prod_count; ## damit WK in jedem Fall  neu gelesen wird
            
            {
                my $cartstate = cart_read_var('myTelecashProcessed_' . $main::FORM{telecash_oid});
                $cartstate = '' if ($cartstate eq $ssp::undefined);
                if (length($cartstate)) {
                    main::plog("D, telecash2 checkcallback ($sessionid): Notification already processed ($main::FORM{telecash_oid}) - ".$cartstate."\n");
                    exit;
                }
            }
            
            my $txndatetime = cart_read_var('myTelecashTxndatetime');
            if ($txndatetime eq $ssp::undefined) {
                main::plog("D, telecash2 checkcallback ($sessionid): ERR myTelecashTxndatetime not found\n");
                exit;
            }
            
            require Digest::SHA1;
            my $str =   $main::FORM{telecash_chargetotal} . 
                        '!TC2_SHAREDSECRET!' . 
                        $main::FORM{telecash_currency} . 
                        $txndatetime . 
                        '!TC2_MERCHANTID!' . 
                        $main::FORM{telecash_approval_code};
            my $hex = "";
            for (my $i = 0; $i < length($str); $i++) {
                $hex .= sprintf("%x", ord(substr($str, $i, 1)));
            }

            my $hash = Digest::SHA1::sha1_hex($hex);
            
            if ($hash ne $main::FORM{telecash_notification_hash}) {
                main::plog("D, telecash2 checkcallback ($sessionid): ERR hash mismatch (given: $main::FORM{telecash_notification_hash}, calc: $hash)\n");
                exit;
            }
            
            # Alles ok!
            
            # Merken, damit die nächsten zig Notifications nicht berücksichtigt werden...
            cart_write_var('myTelecashProcessed_' . $main::FORM{telecash_oid}, $main::FORM{telecash_status});
            
            
            ## GENEHMIGT
            ## FEHLGESCHLAGEN
            ## ABGELEHNT
            
            # besser auf Y testen da telecash_status nicht zuverlässig
            # Beispiel: Y:685362:0025452289:PPXM:0002930285
            my $check_approval = $main::FORM{telecash_approval_code};
            $check_approval = substr($check_approval,0,1); # erstes Zeichen
            
            if ($check_approval ne 'Y') {
                my $reason = $main::FORM{telecash_fail_reason};
                $reason =~ s/[\r\n]/ /g;
                main::plog("D, telecash2 checkcallback ($sessionid): $main::FORM{telecash_approval_code} $main::FORM{telecash_status} - $reason\n");
                exit;
            }
            
            ## Alles ok, CC-Nummer aus FORM maskieren, damit das nicht ins Workcenter heruntergeladen wird.
            for (my $i = 0; $i < length($main::FORM{TC_CC_CARDNUMBER}); $i++) {
                if (($i > 2) && ($i < (length($main::FORM{TC_CC_CARDNUMBER}) - 4))) {
                    substr($main::FORM{TC_CC_CARDNUMBER}, $i, 1, '*');
                }
            }

            
            #if (open(DBG, ">", "dummy.txt")) {
            #    use Data::Dumper;
            #    print DBG Dumper(\%main::FORM);
            #    close(DBG);
            #}
            
            
            #$main::FORM{$main::pf_KGesellschaft} = 'MasterCard' if ($paymenttype eq 'M');
            #$main::FORM{$main::pf_KGesellschaft} = 'Visa' if ($paymenttype eq 'V');
            #$main::FORM{$main::pf_KGesellschaft} = 'American Express' if ($paymenttype eq 'A');
            #$main::FORM{$main::pf_KGesellschaft} = 'Diners' if ($paymenttype eq 'C');
            #$main::FORM{$main::pf_KGesellschaft} = 'JCB' if ($paymenttype eq 'J');
		    
            #$main::FORM{$main::pf_KNr} = $main::FORM{cardnumber};
            #$main::FORM{$main::pf_GMonat} = $main::FORM{expmonth};
            #$main::FORM{$main::pf_GJahr} = $main::FORM{expyear};
            
            return 1;
            