    if ((($zahlungssystem[$gzahlungsart_index] == 792345) ||
		($zahlungssystem[$gzahlungsart_index] == 792346)  ||
		($zahlungssystem[$gzahlungsart_index] == 792347)
		)
		&& !(($pgid eq "tcGetOrderInfo" ) || ($pgid eq "tcNotifyShop"))
		)  {
        #-- TELECASH -----------------------------------------------------------------------
		#   Schritt 1 Übermittelung der Daten per AutoPost an Telecash
		my $sum = $sumto2dec;
		my $paymenttype = "CreditCard";
		if ($zahlungssystem[$gzahlungsart_index] == 792346) {
			$paymenttype = "DirectDebit";
		}    
		if ($zahlungssystem[$gzahlungsart_index] == 792347) {
			$paymenttype = "Giropay";
		}    
       my $hid = '!TC_MERCHANTID!';
       my $url = '!TC_URL!';
       my $info= '!TC_INFOTEXT!';
       my $deliverytype = "!TC_DELIVERYTYPE!";
       ## Für Bankeinzug immer immediate einstellen.
       if ($zahlungssystem[$gzahlungsart_index] == 792346) { $deliverytype = "immediate"; }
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
<form name="PAY" action="$url" method="post">

<input type="hidden" name="tcphMerchantID" value="$hid">
<input type="hidden" name="tcphTransactionID" value="$key">
<input type="hidden" name="tcphOrderDescription" value="$info">
<input type="hidden" name="tcphPaymentType" value="$paymenttype">
<input type="hidden" name="tcphCurrency" value="$currency">
<input type="hidden" name="tcphCustomerID" value="$my_kundennr">
<input type="hidden" name="tcphAmount" value="$sum">
<input type="hidden" name="tcphDeliveryType" value="$deliverytype">
<noscript><input type=submit value="Absenden"> </noscript>

</form>
</body>
</html>|;

		print $pt;
		return 0;
	}
