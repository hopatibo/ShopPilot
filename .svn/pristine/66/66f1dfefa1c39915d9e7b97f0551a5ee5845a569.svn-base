    if ((!($pgid =~/^ok421355/)) && ($zahlungssystem[$gzahlungsart_index] == 421355)) {
        #-- APOSTO -----------------------------------------------------------------------
		#   Schritt 1 Übermittelung der Daten per AutoPost an aposto
		my $sum = $sumto2dec;
        $sum =~ s/\./,/; # aposto erwartet 1,99 und nicht 1.99
        
        my $hid = '!APOSTO_HID!';
        my $url = '!APOSTO_COMFORTCARD_URL!';
        my $pass = '!APOSTO_PASSWORD!';
        my $pgid_error = '!APOSTO_PGID_ERROR!';
        my $pgid_success = '!APOSTO_PGID_SUCCESS!';
        my $npage = "$xxpath?show$pgid_error,$key,,,npage=1";
        my $opage = "$xxpath?show$pgid_success,$key,,,opage=1";
        my $snr = transactionid_create(); # Eindeutige Transaktionsnummer bilden
        
        # Daten im WK speichern, damit die beiden nachfolgenden Calls verifiziert werden können
        my $cartkey = "aposto_421355_$snr";
        my $cartdata = "$hid;$sum;$currency;$pass;";
        cart_write_var($cartkey, $cartdata);
        
        print "Content-type: text/html\n\n";
        
        my $pt = qq|
<html>
<head>
<meta HTTP-EQUIV="Content-Type" CONTENT="text/html; charset=iso-8859-1">
<title>Transfer to aposto</title>
<script type="text/javascript" language="JavaScript">
function DoSubmit() {
  document.PAY.submit();
}
</script>
</head>
<body onload="DoSubmit()">
!APOSTO_INFOTEXT!
<form name="PAY" action="$url" method="post">

<input type="hidden" name="HID" value="$hid">
<input type="hidden" name="NPAGE" value="$npage">
<input type="hidden" name="OPAGE" value="$opage">
<input type="hidden" name="ECODE" value="ST000P1V">

<input type="hidden" name="WKZ" value="$currency">
<input type="hidden" name="SNR" value="$snr">
<input type="hidden" name="BETRAG" value="$sum">

<input type="hidden" name="Ecom_Payment_Card_Name" value="$FORM{APOSTO_CARD_NAME}">
<input type="hidden" name="Ecom_Payment_Card_Number" value="$FORM{APOSTO_CARD_NUMBER}">
<input type="hidden" name="Ecom_Payment_Card_ExpDate_Month" value="$FORM{APOSTO_CARD_EXPMONTH}">
<input type="hidden" name="Ecom_Payment_Card_ExpDate_Year" value="$FORM{APOSTO_CARD_EXPYEAR}">
<input type="hidden" name="CVC" size="4" value="$FORM{APOSTO_CARD_CVC}">
<noscript><input type=submit value="Absenden"> </noscript>

</form>
</body>
</html>|;

		print $pt;
		return 0;
	}