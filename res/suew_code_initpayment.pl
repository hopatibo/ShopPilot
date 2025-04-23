   if ((!($pgid =~/^ok279128/)) && ($zahlungssystem[$gzahlungsart_index] == 279128)) {
       my $id = $zahlungssystemid[$gzahlungsart_index];
	   my $sue_user_id =  $ZS{$id}[0];
	   my $sue_project_id = $ZS{$id}[1]; 
	   my $sue_pass =  $ZS{$id}[2]; 
	   my $lang = uc(lang::get("TEXT000"));
	   my $sum = $sumto2dec;
	   my ($sec,$min,$hour,$mday,$mon,$year) = localtime($acttime); 
       $mon += 1; $year += 1900;
       my $datestr = sprintf("%02d.%02d.%02d.%02d",$mday,$hour,$min,$sec);
	   my $reason1;
	   if ("!REASONTYPE!" == 1){ ## Mit Kundennr.
	       my $datestr = sprintf("%02d.%02d.%04d",$mday,$mon,$year);
		  $reason1 = "Kd. $my_kundennr $datestr";
	   } else { ## Default
	       my $datestr = sprintf("%02d.%02d:%02d:%02d",$mday,$hour,$min,$sec);
		  $reason1 = "$key $datestr";
	   }
	   my $reason2 = substr($FORM{$pf_eMail},0,27);
	   my $uvar1 = "$FORM{$pf_Name},$FORM{$pf_Vorname}";
	   my $uvar2 = "$FORM{$pf_PLZ},$FORM{$pf_Ort}";
	   my $uvar3 = "$FORM{$pf_Strasse} - $FORM{$pf_eMail}";
 
	   my $tohash = "$sue_user_id|$sue_project_id|||||$sum|$currency|$reason1|$reason2|$key|$uvar1|$uvar2|$uvar3|||$sue_pass";
	   my $hash;
	   if ($ZS{$id}[3]) {
			require Digest::SHA1;
			$hash = Digest::SHA1::sha1_hex($tohash);
	   } else {
			require "Ibolib.pm";
			$hash = Ibolib::make_md5($tohash);
	   }				 
	   my $url =  "https://www.sofortueberweisung.de/payment/start";
       print "Content-type: text/html\n\n";
       my $pt = qq|
<html>
<head>
<meta HTTP-EQUIV="Content-Type" CONTENT="text/html; charset=iso-8859-1">
<title>Transfer nach Sofortüberweisung</title>
<script type="text/javascript" language="JavaScript">
function DoSubmit() {
  document.PAY.submit();
}
</script>
</head>
<body onload="DoSubmit()">
<form name="PAY" action="$url" method="post">

<input type="hidden" name="user_id" value="$sue_user_id">
<input type="hidden" name="project_id" value="$sue_project_id">
<input type="hidden" name="amount" value="$sum">
<input type="hidden" name="currency_id" value="$currency">
<input type="hidden" name="reason_1" value="$reason1">
<input type="hidden" name="reason_2" value="$reason2">
<input type="hidden" name="user_variable_0" value="$key">
<input type="hidden" name="user_variable_1" value="$uvar1">
<input type="hidden" name="user_variable_2" value="$uvar2">
<input type="hidden" name="user_variable_3" value="$uvar3">
<input type="hidden" name="language_id" value="$lang">
<input type="hidden" name="interface_version" value="$IBOShop_version">
<input type="hidden" name="hash" value="$hash">

<noscript><input type=submit value="Absenden"> </noscript>

</form>
</body>
</html>|;
		print $pt;
		return 0;
    }
