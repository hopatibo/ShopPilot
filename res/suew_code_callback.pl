			} elsif ($pgid =~/^ok279128/) { ## Sofortüberwesiung antwortet auch mit POST

				$key  = $FORM{'user_variable_0'};  ## Globale Variable für WK-Id
	            plog "D, sofortueberweisung checkcallback key $key\n";

				my $cart=$temp_cart_dir . "/" . $key;
				refresh_form($cart); ## zusätzliche Daten holen

				$gzahlungsart_selected=cart_read_var("zahl");

				readZahlungssysteme();
				## index bestimmen
				for(my $i=0; $i <= $#zahlungssystemid; ++$i) {
					if ($zahlungssystemid[$i] == $gzahlungsart_selected) {
						$gzahlungsart_index = $i;
						last;
					}
				}

				my $id = $zahlungssystemid[$gzahlungsart_index];

				## Falls Benachrichtigungspasswort nicht leer dieses nehmen, sonst Projektpasswort
				my $password = $ZS{$id}[4] || $ZS{$id}[2];
				
				my $tohash = $FORM{'transaction'} . "|" .
				$FORM{'user_id'} . "|" .
				$FORM{'project_id'} . "|" .
				$FORM{'sender_holder'} . "|" .
				$FORM{'sender_account_number'} . "|" .
				$FORM{'sender_bank_code'} . "|" .
				$FORM{'sender_bank_name'} . "|" .
				$FORM{'sender_bank_bic'} . "|" .
				$FORM{'sender_iban'} . "|" .
				$FORM{'sender_country_id'} . "|" .
				$FORM{'recipient_holder'} . "|" .
				$FORM{'recipient_account_number'} . "|" .
				$FORM{'recipient_bank_code'} . "|" .
				$FORM{'recipient_bank_name'} . "|" .
				$FORM{'recipient_bank_bic'} . "|" .
				$FORM{'recipient_iban'} . "|" .
				$FORM{'recipient_country_id'} . "|" .
				$FORM{'international_transaction'} . "|" .
				$FORM{'amount'} . "|" .
				$FORM{'currency_id'} . "|" .
				$FORM{'reason_1'} . "|" .
				$FORM{'reason_2'} . "|" .
				$FORM{'security_criteria'} . "|" .
				$FORM{'user_variable_0'} . "|" .
				$FORM{'user_variable_1'} . "|" .
				$FORM{'user_variable_2'} . "|" .
				$FORM{'user_variable_3'} . "|" .
				$FORM{'user_variable_4'} . "|" .
				$FORM{'user_variable_5'} . "|" .
				$FORM{'created'} . "|" . "$password"; 

	            plog "D, sofortueberweisung checkcallback tohash $tohash\n";
	            my $hash;
	            if ("$ZS{$id}[3]") {
					require Digest::SHA1;
					$hash = Digest::SHA1::sha1_hex($tohash);
				} else {
					require "Ibolib.pm";
		 			$hash = Ibolib::make_md5($tohash);
				}				 
				if ($FORM{'hash'} ne $hash) {
                    # Hier abbrechen um Durchführung der Bestellung zu verhinden.
		            plog "E, sofortueberweisung  error hash: calck:$hash formdata: $FORM{'hash'} from $tohash\n";
                    exit;
				}
				
				get_cart(); ## Warenkorbdaten
				undef $cart_prod_count;
	  		    $FORM{$pf_zahlung} = "Sofortueberweisung"; 
