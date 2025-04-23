    if (!$haendlerid && !$haendlerfound) {
        my $srv = $ENV{SERVER_NAME};
        $srv =~ s|^https?://||;
        $srv =~ s|/.*$||;
        plog "D,readhaendlerMD: merch for domain $srv: ";
        if (grep('XDOMAIN', @main::extmerchname) && length($srv)) {
            $sqlstr = $select . "WHERE (XDOMAIN = '$srv' OR XDOMAIN = 'http://$srv' OR XDOMAIN = 'https://$srv')";
            
            my $oldReadLen = $dbh->{'LongReadLen'};
            $dbh->{'LongReadLen'} = 65530;
            
            my $pRes = $dbh->selectall_arrayref($sqlstr);
            
            if (!$pRes) {
				plog "E,exec_sql_701: SQLERR: $sqlstr -- " . $dbh->errstr;
			} else {
            
				# Erster verfügbarer Händler. Wird verwendet wenn kein Std-Händler für diese Domain gefunden.
				my $pUseToken = 0; 
				# Standardhändler für diese Domain. Hat immer Vorrang.
				my $pStdToken = 0;
	            
				if (!scalar(@$pRes)) {
					plog "NOT FOUND";
				} else {
					foreach my $pToken (@$pRes) {
						if ($pToken->[11]) {
							## Standardhändler
							$pStdToken = $pToken;
							last;
						} else {
							$pUseToken = $pToken if (!$pUseToken);
						}
					}
					
					@token = ($pStdToken ? @$pStdToken : @$pUseToken);
					set_haendler();
					plog "$h_id";
    				$haendlerfound = 1;
				}
				
			}
            
            $dbh->{'LongReadLen'} = $oldReadLen;
        }
        plog "\n";
    }