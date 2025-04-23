sub adcmain {
	my $pgid    = $_[0];
	my $found;
	my $cmd;
	require "Ibocart.pm"; 
	require "Ibodata.pm"; 

}

sub get_adform {
	my $pgid = $_[0];

	my $sqlstr = qq{SELECT TYPE, PGID, MAIL_SUBJ, MERCH_MTEMPL, CUST_MTEMPL, NEXTPGID ,UDC 
	FROM $t_adform WHERE FORMID = $pgid };
#	plog "xxxx:$sqlstr\n";
	$sth=$dbh->prepare($sqlstr);
	$sth->{'ChopBlanks'} =1;
	$res  = $sth->execute();
	my $found = 0;
	while ((@token) = $sth->fetchrow_array()) {
		$found = 1;
		$f_pgid{$token[0]}= $token[1];
		$f_mail_subj{$token[0]}= $token[2];
		$f_merch_mtempl{$token[0]}= $token[3];
		$f_cust_mtempl{$token[0]}= $token[4];
		$f_nextpgid{$token[0]}= $token[5];
		$f_udc{$token[0]}= $token[6];
#	    plog "0: $token[0]|$token[1]|$token[2]|$token[3]|$token[4]|$token[5]|$token[6]|$token[7]|\n";
	}
	if ($found) {return $f_udc{0};} ## gefunden
	else  {return 0;}
}

