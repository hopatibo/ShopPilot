    if (
        ((!($pgid =~/^ok792355/)) && ($zahlungssystem[$gzahlungsart_index] == 792355)) ||   # CC
        ((!($pgid =~/^ok792356/)) && ($zahlungssystem[$gzahlungsart_index] == 792356)) ||   # Lastschrift
        ((!($pgid =~/^ok792357/)) && ($zahlungssystem[$gzahlungsart_index] == 792357))      # Giropay
        ) {
    
        #-- TELECASH -----------------------------------------------------------------------
		#   Schritt 1 Übermittelung der Daten per AutoPost an Telecash
		my $sum = $sumto2dec;
		my $paymenttype = "";
        my %paymentfields = ();
        my $txntype = '!TC2_TXNTYPE!'; #'sale' || 'preauth'; ## preauth geht nur bei CC
        
		if ($zahlungssystem[$gzahlungsart_index] == 792355) {
            $paymenttype = 'M' if ($main::FORM{TC_CC_COMPANY} eq 'MasterCard');
            $paymenttype = 'V' if ($main::FORM{TC_CC_COMPANY} eq 'Visa');
            $paymenttype = 'A' if ($main::FORM{TC_CC_COMPANY} eq 'American Express');
            $paymenttype = 'C' if ($main::FORM{TC_CC_COMPANY} eq 'Diners');
            $paymenttype = 'J' if ($main::FORM{TC_CC_COMPANY} eq 'JCB');
		
            $paymentfields{cardnumber} = $main::FORM{TC_CC_CARDNUMBER};
            $paymentfields{expmonth} = $main::FORM{TC_CC_EXPMONTH};
            $paymentfields{expyear} = $main::FORM{TC_CC_EXPYEAR};
            $paymentfields{cvm} = $main::FORM{TC_CC_CVM};
		} elsif ($zahlungssystem[$gzahlungsart_index] == 792356) {
            $paymenttype = "debitDE";
            $txntype = 'sale';
            
            $paymentfields{accountnumber} = main::qform($main::FORM{TC_BANK_ACCOUNTNUMBER});
            $paymentfields{bankcode} = main::qform($main::FORM{TC_BANK_BANKID});
		} elsif ($zahlungssystem[$gzahlungsart_index] == 792357) {
			$paymenttype = "giropay";
            $txntype = 'sale';
            
            $paymentfields{accountnumber} = main::qform($main::FORM{TC_BANK_ACCOUNTNUMBER});
            $paymentfields{bankcode} = main::qform($main::FORM{TC_BANK_BANKID});
		}    
        
        
        ## Rechnungsdaten hinzufügen
        $paymentfields{bcompany} = $main::FORM{Firma};
        $paymentfields{bname} = $main::FORM{Vorname} . " " . $main::FORM{Name};
        $paymentfields{baddr1} = $main::FORM{Strasse};
        $paymentfields{bcity} = $main::FORM{Ort};
        $paymentfields{bcountry} = $main::FORM{LKZ};
        $paymentfields{bzip} = $main::FORM{PLZ};
        $paymentfields{phone} = $main::FORM{Telefon};
        $paymentfields{fax} = $main::FORM{Fax};
        $paymentfields{email} = $main::FORM{eMail};
        
        ## Lieferdaten hinzufügen
        $paymentfields{sname} = $main::FORM{LVORNAME} . " " . $main::FORM{LVORNAME};
        $paymentfields{saddr1} = $main::FORM{LSTRASSE};
        $paymentfields{scity} = $main::FORM{LORT};
        $paymentfields{scountry} = $main::FORM{LLKZ};
        $paymentfields{szip} = $main::FORM{LPLZ};
        
        my $hid = '!TC2_MERCHANTID!';
        my $url = "!TC2_URL!";
        my $url_ok = "$main::xxpath?!TC2_THANKYOUPAGE!,$key";
        my $url_err = "$main::xxpath?!TC2_ERRORPAGE!,$key";
        my $url_notify = "$main::xxpath?orderok".$zahlungssystem[$gzahlungsart_index].",$key";
        my $info= '!TC2_INFOTEXT!';
        my $sharedsecret = "!TC2_SHAREDSECRET!";
        
        my $txndatetime = '';
        {
            my ($sec,$min,$hour,$mday,$mon,$year,$wday,$yday,$isdst) = localtime(time);
            $txndatetime = sprintf("%04d:%02d:%02d-%02d:%02d:%02d", $year+1900, $mon+1, $mday, $hour, $min, $sec);
        }
        my $chargetotal = $sum;
        my $currency = "!TC2_CURRENCY!";# || '978';
        
        my $hash = "";
        {
            my $str = $hid . $txndatetime . $chargetotal . $currency . $sharedsecret;
            my $hex = "";
            for (my $i = 0; $i < length($str); $i++) {
                $hex .= sprintf("%x", ord(substr($str, $i, 1)));
            }
            require Digest::SHA1;
            $hash = Digest::SHA1::sha1_hex($hex);
        }
        
        # Wird später benötigt um die Benachrichtigung zu verifizieren
        ssp::cart_write_var('myTelecashTxndatetime', $txndatetime);
        
        
        print "Content-type: text/html\n\n";

       my $pt = qq|
<html>
<head>
<meta HTTP-EQUIV="Content-Type" CONTENT="text/html; charset=iso-8859-1">
<title>Transfer to Telecash</title>
<script type="text/javascript" language="JavaScript">
function DoSubmit() {
  document.PAY.submit();
}
</script>
</head>
<body onload="DoSubmit()">
Transfer to Telecash...
<form name="PAY" action="$url" method="post">

<input type="hidden" name="txntype" value="$txntype">
<input type="hidden" name="timezone" value="CET"/>
<input type="hidden" name="txndatetime" value="$txndatetime"/>
<input type="hidden" name="hash" value="$hash"/>
<input type="hidden" name="storename" value="$hid"/>
<input type="hidden" name="mode" value="payonly"/>
<input type="hidden" name="chargetotal" value="$chargetotal"/>
<input type="hidden" name="currency" value="$currency"/>
<input type="hidden" name="oid" value="|.transactionid_create().qq|"/>
<input type="hidden" name="customerid" value="$my_kundennr"/>

<input type="hidden" name="responseSuccessURL" value="$url_ok"/><br><br>
<input type="hidden" name="responseFailURL" value="$url_err"/><br><br>
<input type="hidden" name="transactionNotificationURL" value="$url_notify"/><br><br>

<input type="hidden" name="paymentMethod" value="$paymenttype"/>
|;
        foreach my $key (keys(%paymentfields)) {
            $pt .= qq|<input type="hidden" name="$key" value="$paymentfields{$key}"/>|;
        }
        $pt .= qq|


<input type="hidden" name="comments" value="$info">
<noscript><input type=submit value="Absenden"> </noscript>

</form>
</body>
</html>|;

        print $pt;
		return 0;
	}
