
	$rawkey=$ARGV[0];

	sleep(600);

	$ENV{'REQUEST_METHOD'} = 'GET';
    $ENV{'QUERY_STRING'} = "orderok7845,$rawkey";

	exec("perl iboshop.cgi \"orderok7845,$rawkey\"");

	exit;


