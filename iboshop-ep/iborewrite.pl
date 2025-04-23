#!/usr/bin/perl
#
# Copyright IBO Internet Software OHG 2011
# Author: Hans Ophüls
use strict;
use DBI;

select (STDOUT); # ungebuffertes Output
$| = 1;


	my $dbh = DBI->connect('dbi:!DB_DB!','!DB_UID!','!DB_PWD!');
    my $sth = $dbh->prepare("SELECT CMD FROM !PREFIX!REWRITE WHERE URL = ?");
	my $CMD;
	#Rewrite static links to dynamic links
	while ($in = <STDIN>) {
	  chomp($in);
      $sth->execute($in);
      $sth->bind_columns(\$CMD);
      $sth->fetch;
      print "$CMD\n";
	}                                                     }

exit;
