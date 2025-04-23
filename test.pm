	$catalog_abs ="http://www.metro-drachen.de/";

	$catalog_abs =~ /^http:\/\/([\w|\d\.|\-|:]*)\//; ## Domain extrahieren

	my $dom  = $1;
	print $dom . "\n";

