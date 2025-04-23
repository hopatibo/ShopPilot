			print "1\n";

			$to = "hop@shoppilot.de";
			$reply ="info@shoppilot.de";
			$subject ="test";
			$text = "bla bla";
			
			@INC=@main::INC;
	 		require IO::Socket;

			my @list = split(/,/,"www.shoppilot.de,25");
			print "2\n";

			my $SMTPserver = $list[1];
			my $Port= $list[2] ? $list[2] : "25";
			if ($pipe = IO::Socket::INET->new( Proto => "tcp", PeerAddr => $SMTPserver, PeerPort => $Port) or die "$!\n") {
				print "3\n";
				$pipe->autoflush(1);
			 	print $pipe "HELO localhost\n";$pipe->recv($t,500);
				print $pipe "MAIL FROM:$reply\n";$pipe->recv($t,500);
				@rec = split(/,/,$to);
				foreach $r (@rec) {
					print $pipe "RCPT TO:$to\n";$pipe->recv($t,500);
				}	
				print $pipe "DATA\n"; $pipe->recv($t,500);
				print $pipe "To: $to\n";
				print $pipe "From: $reply\n";
				print $pipe "Subject: $subj\n";
				print $pipe "$text\n";
				print $pipe ".\n";    $pipe->recv($t,500);
				print $pipe "QUIT\n"; $pipe->recv($t,500);
				close $pipe;
			}
			print "ready\n";
