# aposto - Kreditkarte / ComfortCard
if ($input =~ /APOSTO_CARD_NUMBER=([\d\w]+)/) {
    my $nr = $1;
    if ($input !~ s/APOSTO_CARD_NUMBER=([\d\w]{1})[\d\w]+([\d\w]{3})/APOSTO_CARD_NUMBER=$1***$2/) {
        $input =~ s/APOSTO_CARD_NUMBER=[\d\w]*/APOSTO_CARD_NUMBER=***/;
    }
}   
$input =~ s/APOSTO_CARD_CVC=([\d\w]+)/APOSTO_CARD_CVC=***/;
$input =~ s/APOSTO_CARD_EXPMONTH=([\d\w]+)/APOSTO_CARD_EXPMONTH=**/;
$input =~ s/APOSTO_CARD_EXPYEAR=([\d\w]+)/APOSTO_CARD_EXPYEAR=**/;
        