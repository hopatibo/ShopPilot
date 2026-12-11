#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
#! 
#! Copyright (c)  2000-2024 by IBO, All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany

package Ibolib;

my @MYL=(
'FF,$a,$b,$c,$d,$_[4],7,0xd76aa478,/* 1 */',
'FF,$d,$a,$b,$c,$_[5],12,0xe8c7b756,/* 2 */',
'FF,$c,$d,$a,$b,$_[6],17,0x242070db,/* 3 */',
'FF,$b,$c,$d,$a,$_[7],22,0xc1bdceee,/* 4 */',
'FF,$a,$b,$c,$d,$_[8],7,0xf57c0faf,/* 5 */',
'FF,$d,$a,$b,$c,$_[9],12,0x4787c62a,/* 6 */',
'FF,$c,$d,$a,$b,$_[10],17,0xa8304613,/* 7 */',
'FF,$b,$c,$d,$a,$_[11],22,0xfd469501,/* 8 */',
'FF,$a,$b,$c,$d,$_[12],7,0x698098d8,/* 9 */',
'FF,$d,$a,$b,$c,$_[13],12,0x8b44f7af,/* 10 */',
'FF,$c,$d,$a,$b,$_[14],17,0xffff5bb1,/* 11 */',
'FF,$b,$c,$d,$a,$_[15],22,0x895cd7be,/* 12 */',
'FF,$a,$b,$c,$d,$_[16],7,0x6b901122,/* 13 */',
'FF,$d,$a,$b,$c,$_[17],12,0xfd987193,/* 14 */',
'FF,$c,$d,$a,$b,$_[18],17,0xa679438e,/* 15 */',
'FF,$b,$c,$d,$a,$_[19],22,0x49b40821,/* 16 */',
'GG,$a,$b,$c,$d,$_[5],5,0xf61e2562,/* 17 */',
'GG,$d,$a,$b,$c,$_[10],9,0xc040b340,/* 18 */',
'GG,$c,$d,$a,$b,$_[15],14,0x265e5a51,/* 19 */',
'GG,$b,$c,$d,$a,$_[4],20,0xe9b6c7aa,/* 20 */',
'GG,$a,$b,$c,$d,$_[9],5,0xd62f105d,/* 21 */',
'GG,$d,$a,$b,$c,$_[14],9,0x2441453,/* 22 */',
'GG,$c,$d,$a,$b,$_[19],14,0xd8a1e681,/* 23 */',
'GG,$b,$c,$d,$a,$_[8],20,0xe7d3fbc8,/* 24 */',
'GG,$a,$b,$c,$d,$_[13],5,0x21e1cde6,/* 25 */',
'GG,$d,$a,$b,$c,$_[18],9,0xc33707d6,/* 26 */',
'GG,$c,$d,$a,$b,$_[7],14,0xf4d50d87,/* 27 */',
'GG,$b,$c,$d,$a,$_[12],20,0x455a14ed,/* 28 */',
'GG,$a,$b,$c,$d,$_[17],5,0xa9e3e905,/* 29 */',
'GG,$d,$a,$b,$c,$_[6],9,0xfcefa3f8,/* 30 */',
'GG,$c,$d,$a,$b,$_[11],14,0x676f02d9,/* 31 */',
'GG,$b,$c,$d,$a,$_[16],20,0x8d2a4c8a,/* 32 */',
'HH,$a,$b,$c,$d,$_[9],4,0xfffa3942,/* 33 */',
'HH,$d,$a,$b,$c,$_[12],11,0x8771f681,/* 34 */',
'HH,$c,$d,$a,$b,$_[15],16,0x6d9d6122,/* 35 */',
'HH,$b,$c,$d,$a,$_[18],23,0xfde5380c,/* 36 */',
'HH,$a,$b,$c,$d,$_[5],4,0xa4beea44,/* 37 */',
'HH,$d,$a,$b,$c,$_[8],11,0x4bdecfa9,/* 38 */',
'HH,$c,$d,$a,$b,$_[11],16,0xf6bb4b60,/* 39 */',
'HH,$b,$c,$d,$a,$_[14],23,0xbebfbc70,/* 40 */',
'HH,$a,$b,$c,$d,$_[17],4,0x289b7ec6,/* 41 */',
'HH,$d,$a,$b,$c,$_[4],11,0xeaa127fa,/* 42 */',
'HH,$c,$d,$a,$b,$_[7],16,0xd4ef3085,/* 43 */',
'HH,$b,$c,$d,$a,$_[10],23,0x4881d05,/* 44 */',
'HH,$a,$b,$c,$d,$_[13],4,0xd9d4d039,/* 45 */',
'HH,$d,$a,$b,$c,$_[16],11,0xe6db99e5,/* 46 */',
'HH,$c,$d,$a,$b,$_[19],16,0x1fa27cf8,/* 47 */',
'HH,$b,$c,$d,$a,$_[6],23,0xc4ac5665,/* 48 */',
'II,$a,$b,$c,$d,$_[4],6,0xf4292244,/* 49 */',
'II,$d,$a,$b,$c,$_[11],10,0x432aff97,/* 50 */',
'II,$c,$d,$a,$b,$_[18],15,0xab9423a7,/* 51 */',
'II,$b,$c,$d,$a,$_[9],21,0xfc93a039,/* 52 */',
'II,$a,$b,$c,$d,$_[16],6,0x655b59c3,/* 53 */',
'II,$d,$a,$b,$c,$_[7],10,0x8f0ccc92,/* 54 */',
'II,$c,$d,$a,$b,$_[14],15,0xffeff47d,/* 55 */',
'II,$b,$c,$d,$a,$_[5],21,0x85845dd1,/* 56 */',
'II,$a,$b,$c,$d,$_[12],6,0x6fa87e4f,/* 57 */',
'II,$d,$a,$b,$c,$_[19],10,0xfe2ce6e0,/* 58 */',
'II,$c,$d,$a,$b,$_[10],15,0xa3014314,/* 59 */',
'II,$b,$c,$d,$a,$_[17],21,0x4e0811a1,/* 60 */',
'II,$a,$b,$c,$d,$_[8],6,0xf7537e82,/* 61 */',
'II,$d,$a,$b,$c,$_[15],10,0xbd3af235,/* 62 */',
'II,$c,$d,$a,$b,$_[6],15,0x2ad7d2bb,/* 63 */',
'II,$b,$c,$d,$a,$_[13],21,0xeb86d391,/* 64 */');

#my $k="1000001";
#print make_md5($k);

####################################################################################
## MD5 berechnen
use strict;
use integer;

# I-Vektor
sub A() { 0x67_45_23_01 }
sub B() { 0xef_cd_ab_89 }
sub C() { 0x98_ba_dc_fe }
sub D() { 0x10_32_54_76 }

# for internal use
sub MAX() { 0xFFFFFFFF }

# padd a message to a multiple of 64
sub padding {
    my $l = length (my $msg = shift() . chr(128));    
    $msg .= "\0" x (($l%64<=56?56:120)-$l%64);
    $l = ($l-1)*8;
    $msg .= pack 'VV', $l & MAX , ($l >> 16 >> 16);
}


sub rotate_left($$) {
	($_[0] << $_[1]) | (( $_[0] >> (32 - $_[1])  )  & ((1 << $_[1]) - 1));
}

sub gen_code {

  # Discard upper 32 bits on 64 bit archs.
  my $MSK = ((1 << 16) << 16) ? ' & ' . MAX : '';
  my %f = (
	FF => "X0=rotate_left((X3^(X1&(X2^X3)))+X0+X4+X6$MSK,X5)+X1$MSK;",
	GG => "X0=rotate_left((X2^(X3&(X1^X2)))+X0+X4+X6$MSK,X5)+X1$MSK;",
	HH => "X0=rotate_left((X1^X2^X3)+X0+X4+X6$MSK,X5)+X1$MSK;",
	II => "X0=rotate_left((X2^(X1|(~X3)))+X0+X4+X6$MSK,X5)+X1$MSK;",
  );

  my %s = (  # shift lengths
	S11 => 7, S12 => 12, S13 => 17, S14 => 22, S21 => 5, S22 => 9, S23 => 14,
	S24 => 20, S31 => 4, S32 => 11, S33 => 16, S34 => 23, S41 => 6, S42 => 10,
	S43 => 15, S44 => 21
  );

  my $insert = "\n";
  foreach my $line (@MYL) {
	chomp $line;
	next unless ($line =~ /^[FGHI]/);
	my ($func,@x) = split(/,/,$line);
	my $c = $f{$func};
	$c =~ s/X(\d)/$x[$1]/g;
	$c =~ s/(S\d{2})/$s{$1}/;
	$c =~ s/^(.*)=rotate_left\((.*),(.*)\)\+(.*)$//;
	my $su = 32 - $3;
	my $sh = (1 << $3) - 1;

	$c = "$1=(((\$r=$2)<<$3)|((\$r>>$su)&$sh))+$4";
	$insert .= "\t$c\n";
  }
 
  my $dump = '
  sub round {
	my ($a,$b,$c,$d) = @_[0 .. 3];
	my $r;' . $insert . '
	$_[0]+$a' . $MSK . ', $_[1]+$b ' . $MSK . 
        ', $_[2]+$c' . $MSK . ', $_[3]+$d' . $MSK . ';
  }';
  eval $dump;
}

#########################################
# Private output converter functions:
sub _encode_hex { unpack 'H*', $_[0] }
sub _encode_base64 {
	my $res;
	while ($_[0] =~ /(.{1,45})/gs) {
		$res .= substr pack('u', $1), 1;
		chop $res;
	}
	$res =~ tr|` -_|AA-Za-z0-9+/|;#`
	chop $res; chop $res;
	$res
}

#########################################
# Procedural interface:
sub md5 {
	my $message = padding(join'',@_);
	my ($a,$b,$c,$d) = (A,B,C,D);
	my $i;
	for $i (0 .. (length $message)/64-1) {
		my @X = unpack 'V16', substr $message,$i*64,64;	
		($a,$b,$c,$d) = round($a,$b,$c,$d,@X);
	}
	pack 'V4',$a,$b,$c,$d;
}

sub make_md5 {
	my $x;
	gen_code();
	$x = _encode_hex &md5(@_);
	return $x;
}

sub expires {
    my($time) = @_;
 
    my(@MON)=qw/Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec/;
    my(@WDAY) = qw/Sun Mon Tue Wed Thu Fri Sat/;

    # pass through preformatted dates for the sake of expire_calc()
    $time = expire_calc($time);
    return $time unless $time =~ /^\d+$/;

    # make HTTP/cookie date string from GMT'ed time
    # (cookies use '-' as date separator, HTTP uses ' ')
    my($sc) = '-';
    my($sec,$min,$hour,$mday,$mon,$year,$wday) = gmtime($time);
    $year += 1900;
    return sprintf("%s, %02d$sc%s$sc%04d %02d:%02d:%02d GMT",
                   $WDAY[$wday],$mday,$MON[$mon],$year,$hour,$min,$sec);
}

# This internal routine creates an expires time exactly some number of
# hours from the current time.  It incorporates modifications from 
# Mark Fisher.
sub expire_calc {
    my($time) = @_;
    my(%mult) = ('s'=>1,
                 'm'=>60,
                 'h'=>60*60,
                 'd'=>60*60*24,
                 'M'=>60*60*24*30,
                 'y'=>60*60*24*365);
    # format for time can be in any of the forms...
    # "now" -- expire immediately
    # "+180s" -- in 180 seconds
    # "+2m" -- in 2 minutes
    # "+12h" -- in 12 hours
    # "+1d"  -- in 1 day
    # "+3M"  -- in 3 months
    # "+2y"  -- in 2 years
    # "-3m"  -- 3 minutes ago(!)
    # If you don't supply one of these forms, we assume you are
    # specifying the date yourself
    my($offset);
    if (!$time || (lc($time) eq 'now')) {
      $offset = 0;
    } elsif ($time=~/^\d+/) {
      return $time;
    } elsif ($time=~/^([+-]?(?:\d+|\d*\.\d*))([smhdMy])/) {
      $offset = ($mult{$2} || 1)*$1;
    } else {
      return $time;
    }
    return (time+$offset);
}

sub process_signal_die {
    die @_ if $^S; # do not process die-msgs generated in eval-blocks
    
    { ## Die obere Zeile funktioniert nicht 100%, je nach Perl Version
        my $in_eval = 0;
        for( my $stack = 1;  my $sub = (CORE::caller($stack))[3];  $stack++ ) {
            die @_ if $sub =~ /^\(eval\)/;
        }
    }
    
	my $msg = shift;
    my $logfile = shift;
	
    no strict; 
    
    $msg =~ s/\r//g;
    
    my ($sec,$min,$hour,$mday,$mon,$year,$wday,$yday,$isdst) = localtime(time);
    my $timestr = sprintf("%02d.%02d.%04d - %02d:%02d:%02d", $mday, $mon+1, $year+1900, $hour, $min, $sec);
    
	my $out = "=== script error ($timestr) ===\n\n";
	
	## Fehlermeldung		
	$out .= qq|=== Died in ===\n| . (caller(1))[3] . " (" . (caller(1))[2] . ")\n\n";
    $out .= qq|=== Error ===\n$msg\n\n|;
    
    $out .= qq|=== Call-stack ===\n|;
    
    # Call-Stack ausgeben
    my $i = 2;
    my $caller = (caller($i))[3];
    while (length($caller)) {
        $out .= ($i-1) . ": " . (caller($i))[3] . "\n";
        $i++;
        $caller = (caller($i))[3];
    }
    $out .= "\n";
    
    #$out .= "<h2>\$self</h2>";
    #$out .= "<pre>" . Dumper($m_pSelf) . "</pre>";
    
    $out .= "=== System infos ===\n";
    $out .= "OS: ".$^O."\n";
    $out .= "Perl: $] - ".$^X."\n\n";
    
    $out .= qq|=== Include paths (\@INC) ===\n|;
    $out .= join("\n", @INC).qq|\n\n|;        
               
    
    $out .= "=== Loaded modules (\%INC) ===\n";
    foreach my $key (sort(keys(%INC))) {
        my $mod = $key;
        $mod =~ s/\//::/g;
        $mod =~ s/\.\w+$//g;
        my $versionvar = "$mod" . "::VERSION";
        my $version = $$versionvar;
        $out .= qq|$mod $version - $INC{$key}\n|;
    }
    $out .= "\n";
    
    $out .= "=== Env ===\n";
    foreach my $key (sort(keys(%ENV))) {
        $out .= qq|$key: $ENV{$key}\n|;
    }
    $out .= "\n";
    
    open(ERRLOG, ">$logfile");
	print ERRLOG $out;
    close(ERRLOG);
    
    # Ausgabe, damit Benutzer wenigstens etwas sieht...
    #print "Content-type:text/html\n\n";
    #print "<h1>internal server error</h1>";
    #print "details can be found in your shoplog_err.txt";
    
	exit(1);
}

sub utc_datetime {
	my $t = $_[0];  ##Unix-Time
	my $z = $_[1];  ##Zeitverschiebung z.B. +2:00
	my ($sec,$min,$hour,$mday,$mon,$year) = localtime($t); 
	$mon += 1; $year += 1900;
	$t = sprintf("%4d-%02d-%02dT%02d:%02d:%02d%s",$year,$mon,$mday,$hour,$min,$sec,$z);
	return $t;	
}

sub urlencode {
   my $url = $_[0];
   my $metachars = quotemeta( ';,/?\|=+)(*&^%$#@!~`:');
   $url =~ s/([$metachars\"\'\x80-\xFF])/"%" . uc(sprintf("%2.2x",ord($1)))/eg;
   $url =~ s/ /\+/g;
   return $url;
}

sub generate_password {
    my @alpha = ('a' .. 'z', 'A'..'Z', 0..9);
    my $out = "";
    srand;
    for (my $i = 0; $i < 12; $i++) {
        my $idx = int(rand(scalar(@alpha)));
        $out .= $alpha[$idx];
    }
    return $out;
}


use Math::BigInt;
# error codes
use constant IBAN_FORMAT => 3;
use constant IBAN_FORMAT2 => 4;
use constant IBAN_INVALID => 5;

# --------------------------------------
sub is_iban_invalid {
    my $ib = $_[0];
	if ($ib eq 'bekannt') {return 0;} # IBAN im WaWi hinterlegt
	# remove spaces
	$ib =~ tr/ //d;
	$ib =~ s/^IBAN//i;
#	print "1|$ib|\n";
	if (!($ib =~ m/^[A-Z][A-Z]/i)) {return IBAN_FORMAT;} 
	my $iso = substr $ib, 0, 2, "";
	$iso =~ s/([A-Z])/(ord $1)-55/eg;
	my $check = substr $ib, 0, 2, "";
#	print "2|$ib|\n";
	# convert alpha characters to their ascii code
	$ib =~ s/([A-Z])/(ord $1)-55/eg;
#	print "3|$ib|\n";
	# iban still contains characters which are not numbers!
	if ($ib =~ tr/0-9//c) {return IBAN_FORMAT2;}
	$ib .= "$iso$check";
	$ib = Math::BigInt->new($ib);
#	print "4|$ib|\n";
	if (($ib % 97)!=1) {return IBAN_INVALID } 
	return 0; ## Null IBAN is ok
}


sub is_bic_invalid {
	my $bic = $_[0];
	if ($bic eq 'bekannt') {return 0;} # BIC im WaWi hinterlegt
	if ($bic =~ /^[a-zA-Z]{4}[a-zA-Z]{2}[a-zA-Z0-9]{2}([a-zA-Z0-9]{3})?$/) {
		return 0; ## BIC ok
	}
	return 1;
}




return 1;