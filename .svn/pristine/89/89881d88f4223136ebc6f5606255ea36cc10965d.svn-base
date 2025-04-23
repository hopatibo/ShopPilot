=head1 NAME

Paysafe - Perl module implemeting the PaySafe Merchant-API

=head1 COPYRIGHT

Copyright (C) paysafeCard.com Wertkarten AG

=cut

package Paysafe;

use strict;
use LWP::Protocol::http;
use LWP::UserAgent;
use URI::Escape;
my $version     = '2.03';


###
### private variables for this module
###

# hash of error message strings

my %error_message = (
    0 => '',
    4001 => 'SSL error',
    4002 => 'invalid function request',
    4003 => 'bad value in function parameter number ',
    4004 => 'invalid proxy request',
    4005 => 'connection error',
    4006 => 'unexpected response from server',
    4007 => 'undefined error - this should not happen',
    4008 => 'error reported by backend',
    4010 => 'error opening config file: ',
    4011 => 'config file is no regular readable file: ',
    4012 => 'incorrect syntax in config file: ',
    4013 => 'incorrect value in config file: ',
    4014 => 'error HTTP response from API proxy: '
);

# the following are default values for the config parameters

my $error_code;
my $hostname='127.0.0.1';
my $port='9335';
my $create_disposition_func='CreateDispositionServlet';
my $get_disposition_state_func='GetDispositionStateServlet';
my $execute_debit_func='DebitServlet';
my $modify_disposition_value_func='ModifyDispositionServlet';
my $initialize_merchant_test_data_func='InitializeMerchantTestDataServlet';
my $create_microdisposition_func='CreateMicroDispositionServlet';
my $get_microdisposition_state_func='GetMicroDispositionStateServlet';
my $get_microdisposition_value_func='GetMicroDispositionValueServlet';
my $execute_microdebit_func='ExecuteMicroDebitServlet';
my $close_microdisposition_func='CloseMicroDispositionServlet';

###
### private functions for this module
###

# do_request gets an URI object and returns a HTTP::Response object

my $do_request = sub {
    my ($uri) = @_;
    my $user_agent = LWP::UserAgent->new;
    $user_agent->timeout(240);
    $user_agent->agent('Paysafe/' . $version . ' ' . $user_agent->agent);
    my $request = HTTP::Request->new(GET => $uri);
    my $response = $user_agent->request($request);
        return ($response);
};

# read_config takes a config file name and reads the contents into
# config variables where appropriate

my $read_config = sub {
    my ($file_name) = @_;

    # check config file for existence and readability

    unless ((-r $file_name) && ((-f $file_name) || (-l $file_name))) {
        $error_code = 4011;
        return undef;
    }

    # open config file

    if (!defined(open(CONFIG, $file_name))) {
        $error_code = 4010;
        return undef;
    }

    # loop lines

    LINE: while(<CONFIG>) {
        next LINE if /^\s*(#.*)?$/;	# skip comments and empty lines
        if (/^[^=]*=[^=]$/) {		# no '=' in line ===> error
            $error_code = 4012;
            close CONFIG;
            return undef;
        }
        my $tail = $_;
        $tail =~ s/^.*=\s*(.*)\s*$/$1/;

        # compare part of line before "=" to various possible names
        # set variable to part after "=" after error checking

        if (/^\s*hostname\s*=/) {
            if ($tail =~ /^\w(\w|[.-_])*\w$/) {
                $hostname = $tail;
            } else {
                $error_code = 4013;
                close CONFIG;
                return undef;
            }
        }
        elsif (/^\s*port\s*=/) {
            if ($tail =~ /^\d{2,5}$/) {
                $port = $tail;
            } else {
                $error_code = 4013;
                close CONFIG;
                return undef;
            }
        }
    }
    close CONFIG;
    return 1;
};

my $generic_debit = sub {
    my ($mid, $mtid, $amount, $currency, $close, $config, $func) = @_;
    my $p;

    #check function parameters
    unless ($p=1,(($mid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=2,($mtid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=3,($amount =~ /^\d{1,15}\.\d{2}$/)) &&	# decimal 15.2
        ($p=4,($currency =~ /^\w{3,5}$/)) &&		# character 3-5
        ($p=5,($close =~ /^1|0$/)) &&			# "0" or "1"
        ($p=6,($config =~ /^.{1,}$/))) {		# character 1-
        return (2, 4003, $error_message{4003}."$p");
    }

    #read configuration file
    if (! &$read_config($config)) {
        return (2, $error_code, $error_message{$error_code} . $config);
    }

    # compose URI
    my $uri = URI->new("http://" . $hostname . ":" . $port .
        "/pscmerchant/" . $func . "?mid=" .
        uri_escape($mid, '^A-Za-z0-9') . "&mtid=" .
        uri_escape($mtid, '^A-Za-z0-9') . "&amount=" . $amount .
        "&currency=" . $currency .  "&close=" . $close . "&config=" .
        uri_escape($config, '^A-Za-z0-9') . "\n");

    # send HTTP request and read response
    my $resp = &$do_request($uri);

    # interpret result and return appropriate values
    if ($resp->is_success) {
        ${$resp->content_ref} =~ s/\r//g;
        my ($rc, $err, $msg) = split /[\n]/, ${$resp->content_ref};
        return ($rc, $err, $msg);
    } else {
        $error_code = 4014;
        my $msg = $resp->title;
        if ($msg eq "") {
            $msg = $resp->as_string;
            $msg =~ s/\r//;
            ($msg) = split (/\n/, $msg);
        }
        return (2, $error_code, $error_message{$error_code} . $msg);
    }
};

my $generic_disposition_state = sub {
    my ($mid, $mtid, $config, $func) = @_;
    my $p;

    #check function parameters
    unless ($p=1,(($mid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=2,($mtid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=3,($config =~ /^.{1,}$/))) {		# character 1-
        return (2, 4003, $error_message{4003}."$p");
    }

    #read configuration file
    if (! &$read_config($config)) {
        return (2, $error_code, $error_message{$error_code} . $config);
    }

    # compose URI
    my $uri = URI->new("http://" . $hostname . ":" . $port .
        "/pscmerchant/" . $func . "?mid=" .
        uri_escape($mid, '^A-Za-z0-9') . "&mtid=" .
        uri_escape($mtid, '^A-Za-z0-9') .  "&config=" .
        uri_escape($config, '^A-Za-z0-9') . "\n");

    # send HTTP request and read response
    my $resp = &$do_request($uri);

    # interpret result and return appropriate values
    if ($resp->is_success) {
        ${$resp->content_ref} =~ s/\r//g;
        my ($rc, $err, $msg, $amount, $currency, $state) =
            split /[\n]/, ${$resp->content_ref};
        return ($rc, $err, $msg, $amount, $currency, $state);
    } else {
        $error_code = 4014;
        my $msg = $resp->title;
        if ($msg eq "") {
            $msg = $resp->as_string;
            $msg =~ s/\r//;
            ($msg) = split (/\n/, $msg);
        }
        return (2, $error_code, $error_message{$error_code} . $msg);
    }
};

###
### public functions of the module
###

=head1 SYNOPSIS

    use Paysafe;

    ($resultcode, $errorcode, $errormessage) =
        Paysafe::create_disposition ($mid, $mtid, $amount, $currency,
                                     $okurl, $nokurl, $config,
                                     $businesstype, $reportingcrit);

    # $businesstype and $reportingcrit are optional and only for use
    # with Release 2 of the merchant-API protocol.

    ($resultcode, $errorcode, $errormessage,
                                     $amount, $currency, $state) =
        Paysafe::get_disposition_state ($mid, $mtid, $config);

    ($resultcode, $errorcode, $errormessage) =
        Paysafe::execute_debit ($mid, $mtid, $amount, $currency,
                                $closeflag, $config);

    ($resultcode, $errorcode, $errormessage) =
        Paysafe::modify_disposition_value ($mid, $mtid, $amount,
                                           $currency, $config);

    # Against the test server only:

    ($resultcode, $errorcode, $errormessage) =
        Paysafe::initialize_merchant_test_data ($mid, $config);

    # Micro payment functions, only with Release 2 of the merchant-API

    ($resultcode, $errorcode, $errormessage) =
        Paysafe::create_microdisposition ($mid, $mtid, $amount,
                      $currency, $reportingcrit, $limitamount,
                      $micropaymentid, $okurl, $nokurl, $config);

    ($resultcode, $errorcode, $errormessage,
                                     $amount, $currency, $state) =
        Paysafe::get_microdisposition_state ($mid, $mtid, $config);

    ($resultcode, $errorcode, $errormessage, $amount, $currency) =
        Paysafe::get_microdisposition_value ($mid, $mtid);

    ($resultcode, $errorcode, $errormessage) =
        Paysafe::execute_microdebit ($mid, $mtid, $amount, $currency,
                                $closeflag, $config);

    ($resultcode, $errorcode, $errormessage) =
        Paysafe::close_microdisposition ($mid, $mtid, $config);

=cut

sub create_disposition ($$$$$$$;$$) {
    my ($mid, $mtid, $amount, $currency, $okurl, $nokurl, $config,
        $businesstype, $reportingcrit) = @_;
    my $p;

    #check function parameters
    unless ($p=1,(($mid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=2,($mtid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=3,($amount =~ /^\d{1,15}\.\d{2}$/)) &&	# decimal 15.2
        ($p=4,($currency =~ /^\w{3,5}$/)) &&		# character 3-5
        ($p=5,($okurl =~ /^.{1,}$/)) &&			# character 1-
        ($p=6,($nokurl =~ /^.{1,}$/)) &&		# character 1-
        ($p=7,($config =~ /^.{1,}$/)) &&		# character 1-
        ($p=8,($businesstype =~ /^\w?$/)) &&		# optional character 1
        ($p=9,($reportingcrit =~ /^.{0,8}$/))) {	# character 0-8
        return (2, 4003, $error_message{4003}."$p");
    }

    #read configuration file
    if (! &$read_config($config)) {
        return (2, $error_code, $error_message{$error_code} . $config);
    }

    # compose URI
    my $uri_string = "http://" . $hostname . ":" . $port .
        "/pscmerchant/" . $create_disposition_func . "?mid=" .
        uri_escape($mid, '^A-Za-z0-9') . "&mtid=" .
        uri_escape($mtid, '^A-Za-z0-9') .
        "&amount=" . $amount . "&currency=" . $currency .
        "&okurl=" . uri_escape($okurl, '^A-Za-z0-9') . "&nokurl=" .
        uri_escape($nokurl, '^A-Za-z0-9') . "&config=" .
        uri_escape($config, '^A-Za-z0-9');
    if (not ($businesstype . $reportingcrit)) {
        $uri_string .= "&businesstype=" . $businesstype .
            "&reportingcriteria=" . uri_escape($reportingcrit, '^A-Za-z0-9');
    }
    my $uri = URI->new($uri_string . "\n");

    # send HTTP request and read response
    my $resp = &$do_request($uri);

    # interpret result and return appropriate values
    if ($resp->is_success) {
        ${$resp->content_ref} =~ s/\r//g;
        my ($rc, $err, $msg) = split /[\n]/, ${$resp->content_ref};
        return ($rc, $err, $msg);
    } else {
        $error_code = 4014;
        my $msg = $resp->title;
        if ($msg eq "") {
            $msg = $resp->as_string;
            $msg =~ s/\r//;
            ($msg) = split (/\n/, $msg);
        }
        return (2, $error_code, $error_message{$error_code} . $msg);
    }
}

sub get_disposition_state ($$$) {
    my ($mid, $mtid, $config) = @_;
    return &$generic_disposition_state ($mid, $mtid, $config,
                           $get_disposition_state_func);
}

sub get_microdisposition_state ($$$) {
    my ($mid, $mtid, $config) = @_;
    return &$generic_disposition_state ($mid, $mtid, $config,
                           $get_microdisposition_state_func);
}

sub execute_debit ($$$$$$) {
    my ($mid, $mtid, $amount, $currency, $close, $config) = @_;
    return &$generic_debit ($mid, $mtid, $amount, $currency, $close,
                           $config, $execute_debit_func);
}

sub execute_microdebit ($$$$$$) {
    my ($mid, $mtid, $amount, $currency, $close, $config) = @_;
    return &$generic_debit ($mid, $mtid, $amount, $currency, $close,
                           $config, $execute_microdebit_func);
}

sub modify_disposition_value ($$$$$) {
    my ($mid, $mtid, $amount, $currency, $config) = @_;
    my $p;

    #check function parameters
    unless ($p=1,(($mid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=2,($mtid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=3,($amount =~ /^\d{1,15}\.\d{2}$/)) &&	# decimal 15.2
        ($p=4,($currency =~ /^\w{3,5}$/)) &&		# character 3-5
        ($p=5,($config =~ /^.{1,}$/))) {		# character 1-
        return (2, 4003, $error_message{4003}."$p");
    }

    #read configuration file
    if (! &$read_config($config)) {
        return (2, $error_code, $error_message{$error_code} . $config);
    }

    # compose URI
    my $uri = URI->new("http://" . $hostname . ":" . $port .
        "/pscmerchant/" . $modify_disposition_value_func . "?mid=" .
        uri_escape($mid, '^A-Za-z0-9') . "&mtid=" .
        uri_escape($mtid, '^A-Za-z0-9') . "&amount=" . $amount .
        "&currency=" . $currency . "&config=" .
        uri_escape($config, '^A-Za-z0-9') . "\n");

    # send HTTP request and read response
    my $resp = &$do_request($uri);

    # interpret result and return appropriate values
    if ($resp->is_success) {
        ${$resp->content_ref} =~ s/\r//g;
        my ($rc, $err, $msg) = split /[\n]/, ${$resp->content_ref};
        return ($rc, $err, $msg);
    } else {
        $error_code = 4014;
        my $msg = $resp->title;
        if ($msg eq "") {
            $msg = $resp->as_string;
            $msg =~ s/\r//;
            ($msg) = split (/\n/, $msg);
        }
        return (2, $error_code, $error_message{$error_code} . $msg);
    }
}

sub initialize_merchant_test_data ($$) {
    my ($mid, $config) = @_;
    my $p;

    #check function parameters
    unless ($p=1,(($mid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=2,($config =~ /^.{1,}$/))) {		# character 1-
        return (2, 4003, $error_message{4003}."$p");
    }

    #read configuration file
    if (! &$read_config($config)) {
        return (2, $error_code, $error_message{$error_code} . $config);
    }

    # compose URI
    my $uri = URI->new("http://" . $hostname . ":" . $port .
        "/pscmerchant/" . $initialize_merchant_test_data_func .
        "?mid=" . uri_escape($mid, '^A-Za-z0-9') . "&config=" .
        uri_escape($config, '^A-Za-z0-9') . "\n");

    # send HTTP request and read response
    my $resp = &$do_request($uri);

    # interpret result and return appropriate values
    if ($resp->is_success) {
        ${$resp->content_ref} =~ s/\r//g;
        my ($rc, $err, $msg) = split /[\n]/, ${$resp->content_ref};
        return ($rc, $err, $msg);
    } else {
        $error_code = 4014;
        my $msg = $resp->title;
        if ($msg eq "") {
            $msg = $resp->as_string;
            $msg =~ s/\r//;
            ($msg) = split (/\n/, $msg);
        }
        return (2, $error_code, $error_message{$error_code} . $msg);
    }
}

sub create_microdisposition ($$$$$$$$$$) {
    my ($mid, $mtid, $amount, $currency, $reportingcrit, $limitamount,
        $micropaymentid, $okurl, $nokurl, $config) = @_;
    my $p;

    #check function parameters
    unless ($p=1,(($mid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=2,($mtid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=3,($amount =~ /^\d{1,15}\.\d{2}$/)) &&	# decimal 15.2
        ($p=4,($currency =~ /^\w{3,5}$/)) &&		# character 3-5
        ($p=5,($reportingcrit =~ /^.{0,8}$/)) &&	# character 0-8
        ($p=6,($limitamount =~ /^\d{1,15}\.\d{2}$/)) &&	# decimal 15.2
        ($p=7,($micropaymentid =~ /^.{0,30}$/)) &&	# 0-30 characters
        ($p=8,($okurl =~ /^.{1,}$/)) &&			# character 1-
        ($p=9,($nokurl =~ /^.{1,}$/)) &&		# character 1-
        ($p=10,($config =~ /^.{1,}$/))) {		# character 1-
        return (2, 4003, $error_message{4003}."$p");
    }

    #read configuration file
    if (! &$read_config($config)) {
        return (2, $error_code, $error_message{$error_code} . $config);
    }

    # compose URI
    my $uri = URI->new("http://" . $hostname . ":" . $port .
        "/pscmerchant/" . $create_microdisposition_func . "?mid=" .
        uri_escape($mid, '^A-Za-z0-9') . "&mtid=" .
        uri_escape($mtid, '^A-Za-z0-9') .
        "&amount=" . $amount . "&currency=" . $currency .
        "&reportingcriteria=" . uri_escape($reportingcrit, '^A-Za-z0-9') .
        "&limitamount=" . $limitamount .
        "&micropaymentid=" . uri_escape($micropaymentid, '^A-Za-z0-9') .
        "&okurl=" . uri_escape($okurl, '^A-Za-z0-9') . "&nokurl=" .
        uri_escape($nokurl, '^A-Za-z0-9') . "&config=" .
        uri_escape($config, '^A-Za-z0-9') . "\n");

    # send HTTP request and read response
    my $resp = &$do_request($uri);

    # interpret result and return appropriate values
    if ($resp->is_success) {
        ${$resp->content_ref} =~ s/\r//g;
        my ($rc, $err, $msg) = split /[\n]/, ${$resp->content_ref};
        return ($rc, $err, $msg);
    } else {
        $error_code = 4014;
        my $msg = $resp->title;
        if ($msg eq "") {
            $msg = $resp->as_string;
            $msg =~ s/\r//;
            ($msg) = split (/\n/, $msg);
        }
        return (2, $error_code, $error_message{$error_code} . $msg);
    }
}

sub get_microdisposition_value ($$) {
    my ($mid, $mtid) = @_;
    my $p;

    #check function parameters
    unless ($p=1,(($mid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=2,($mtid =~ /^.{1,30}$/))) {		# 1-30 characters
        return (2, 4003, $error_message{4003}."$p");
    }

    # compose URI
    my $uri = URI->new("http://" . $hostname . ":" . $port .
        "/pscmerchant/" . $get_microdisposition_value_func . "?mid=" .
        uri_escape($mid, '^A-Za-z0-9') . "&mtid=" .
        uri_escape($mtid, '^A-Za-z0-9') . "\n");

    # send HTTP request and read response
    my $resp = &$do_request($uri);

    # interpret result and return appropriate values
    if ($resp->is_success) {
        ${$resp->content_ref} =~ s/\r//g;
        my ($rc, $err, $msg, $amount, $currency) =
            split /[\n]/, ${$resp->content_ref};
        return ($rc, $err, $msg, $amount, $currency);
    } else {
        $error_code = 4014;
        my $msg = $resp->title;
        if ($msg eq "") {
            $msg = $resp->as_string;
            $msg =~ s/\r//;
            ($msg) = split (/\n/, $msg);
        }
        return (2, $error_code, $error_message{$error_code} . $msg);
    }
}

sub close_microdisposition {
    my ($mid, $mtid, $config) = @_;
    my $p;

    #check function parameters
    unless ($p=1,(($mid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=2,($mtid =~ /^.{1,30}$/)) &&		# 1-30 characters
        ($p=3,($config =~ /^.{1,}$/))) {		# character 1-
        return (2, 4003, $error_message{4003}."$p");
    }

    #read configuration file
    if (! &$read_config($config)) {
        return (2, $error_code, $error_message{$error_code} . $config);
    }

    # compose URI
    my $uri = URI->new("http://" . $hostname . ":" . $port .
        "/pscmerchant/" . $close_microdisposition_func . "?mid=" .
        uri_escape($mid, '^A-Za-z0-9') . "&mtid=" .
        uri_escape($mtid, '^A-Za-z0-9') .  "&config=" .
        uri_escape($config, '^A-Za-z0-9') . "\n");

    # send HTTP request and read response
    my $resp = &$do_request($uri);

    # interpret result and return appropriate values
    if ($resp->is_success) {
        ${$resp->content_ref} =~ s/\r//g;
        my ($rc, $err, $msg) =
            split /[\n]/, ${$resp->content_ref};
        return ($rc, $err, $msg);
    } else {
        $error_code = 4014;
        my $msg = $resp->title;
        if ($msg eq "") {
            $msg = $resp->as_string;
            $msg =~ s/\r//;
            ($msg) = split (/\n/, $msg);
        }
        return (2, $error_code, $error_message{$error_code} . $msg);
    }
}

=head1 DESCRIPTION

These functions implement the Merchant-API of PaySafe in Perl.

Each function composes an HTTP request and sends it to the API-Proxy, an HTTP
server which handles the encrypted communication with the PaySafe server and
should be bound to 'localhost' and running on the same machine as the Paysafe
module for security reasons.
The response is analyzed and passed back to the caller.

=head2 Parameters

The following parameters are used by the functions:

    $mid        non-empty string containing the unique Merchant-ID
                for the requesting merchant

    $mtid       non-empty string containing the Transaction-ID,
                which must be unique per merchant

    $amount     fixed decimal value, the decimal separator must
                be '.' and there must be at most 15 digits before
                and exactly 2 digits after the decimal separator

    $currency   ISO-code string designating the currency of $amount

    $businesstype   single character indicating the type of the
                transaction, possible values are
                'O' .... old style, this is the default value
                'M' .... micropayment
                'T' .... tangible, goods are being bought
                'I' .... intangible, services are being bought

    $reportingcrit  string; one merchant can have several reporting
                criteria, payment statistics can be generated
                separately for different reporting criteria

    $closeflag  must be 0 or 1, where 1 means that the transaction
                will be closed after successful completion

    $state      single character indicating a disposition's state,
                returned by get_disposition_state
                'C' .... transaction created, no disposition made yet
                'D' .... transaction open, disposition has been made
                'X' .... disposition closed or invalidated

    $okurl      non-empty URL string to which the customer will be
                transferred after successful payment

    $nokurl     non-empty URL string to which the customer will be
                transferred after unsuccessful payment

    $config     name of the configuration file (see below)

=head2 Configuration file

Configuration parameters are passed to the function in a config file, the
name of which is supplied as the last parameter. The Syntax of this file is
as follows:

    - comments (lines starting with a #) and empty lines are ignored

    - all other lines must be of the form
          <variable name>=<value>

    - the following variables are used to build the HTTP request:

          hostname       name of the host where the API-Proxy runs
                         defaults to '127.0.0.1'

          port           TCP port where the API-Proxy listens
                         defaults to 9335

    - the following variable applies to micro payment only:

         threshold_value micro debits are cached locally; a request
                         is sent to the Paysafe server only when the
                         locally cached amount (measured in merchant
                         currency) exceeds this integer value
                         default value is 1

=head1 RETURN VALUES

Each function returns a list as return value, the first 3 members of which are
defined as follows:

    $resultcode          0: function completed sucessfully
                         1: logical error occured during processing
                         2: technical error occured during processing

    $errorcode           contains an error number if $resultcode
                         is not equal to 0 (for logging purposes)
                         4001: SSL error
                         4002: invalid function request
                         4003: bad parameter
                         4004: invalid proxy request
                         4005: connection error
                         4006: unexpected response from server
                         4007: undefined error - this should not happen
                         4008: error reported by backend
                         4010: error opening config file
                         4011: config file is no regular readable file
                         4012: incorrect syntax in config file
                         4013: incorrect value in config file
                         4014: error HTTP response from API proxy: %1

    $errormessage        contains a string describing the error
                         if $resultcode is not equal to 0

Additionally the get_disposition_state returns $amount, $currency and
$state as defined in the 'Parameters' section if no error has occurred.

=cut

1;
