
{
	package pex;
	use LWP;
	use URI::Escape qw(uri_escape uri_unescape);

	sub get {
		my $opt = $_[0];
		my %PAYPAL_EXPRESS = (	
			version => "!PPE_VERSION!",
			user => "!PPE_USER!",
			pwd => "!PPE_PWD!",
			signature => "!PPE_SIGNATURE!",
			returnpgid => "!PPE_RETURN_PGID!",  
			cancelpgid => "!PPE_CANCEL_PGID!",
			server =>  "https://api-3t.!PPE_SANDBOX!paypal.com/nvp",
			redir => "https://www.!PPE_SANDBOX!paypal.com/cgi-bin/webscr?cmd=_express-checkout"
		);
		return $PAYPAL_EXPRESS{$opt};
	}

   
   sub do_pex_payment {
		
	my $zscode = $_[0];
		
	if ($zscode != 9665784)  {return 1;} # no error anderes Zahliungssystem

	if (!length($main::FORM{PAYERID}) || !length($main::FORM{TOKEN})) {return 0;} # error


    my $sum=main::get_wktotalsum();

	$result = pex::send(
	  "METHOD=DoExpressCheckoutPayment",
      "PAYMENTREQUEST_0_AMT=$sum",
      "PAYMENTREQUEST_0_PAYMENTACTION=SALE",
      "PAYMENTREQUEST_0_CURRENCYCODE=!PPE_CURRENCY!", 
	  "TOKEN=$main::FORM{TOKEN}",
	  "PAYERID=$main::FORM{PAYERID}");

	foreach $key (keys(%$result)) { # für Ausgabe im Workcenter
		$main::FORM{$key} = $result->{$key};
	}

	if (($result->{PAYMENTINFO_0_ERRORCODE} == 0) && ($result->{PAYMENTINFO_0_ACK} eq 'Success')) {
		return 1; #ok
	} else {
		return 0; #err
	}
}
   
   sub send {
     my %result;
	 my @params;
	 $params[0] = $_[0]; # method
	 $params[1] = "VERSION=" . get(version);
	 $params[2] = "USER=" . get(user);
	 $params[3] = "PWD=" . get (pwd);
	 $params[4] = "SIGNATURE=" . get(signature);
	 my $first = 1;
	 foreach $e (@_) { # restelichen Parameter anhängen
		if ($first) { $first = 0; next;}
		push(@params,$e);
	 }

	  my $lwp = LWP::UserAgent->new;
	  $lwp->agent("ShopPilot-PayPal-NVP");
	  ssp::trace("SERVER:$pex::server\n");
	  my $req = HTTP::Request->new( POST => get('server'));
	  $req->content_type( 'application/x-www-form-urlencoded' );

	  my $i =0;
	  foreach $p (@params) {
		  my ($a,$b) = split(/=/,$p);
		  $a=uri_escape($a);
		  $b=uri_escape($b);
		  $params[$i]="$a=$b";
		  ++$i;
	  }
	  my $content = join('&',@params);
	  ssp::trace("POST:$content\n");
	  $req->content( $content );

	  my $res = $lwp->request($req);

	  unless( $res->code == 200 ) {
		  main::plog("Paypal Express Failure: " . $res->code . ': ' . $res->message);
		  return ();
	  }
	#  print Dumper \$res->content;
	  my $content = uri_unescape($res->content);
	  ssp::trace("Result:$content\n");
	  my @pairs =  split(/\&/,$content);
	  foreach $p (@pairs) {
		  my ($key,$value) =  split(/\=/,$p);
		  $result{$key} = $value;
	      ssp::trace("$key - $value\n");
	   }
	   return \%result;
	}
}