#!!PERL!
#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
# 
#! 
#! Copyright (c)  2000-2024 by IBO. All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany
############  Revision History ##############################################
#
#  Basis 2.03a
#  e1.01 Auslieferung Schulz
#  e1.02 Elefanten
#  e1.10 Schulz Stufe B
#  e1.11 Benutzerdefinierte Identifier
#  e1.12 Preisfaktor
#  e1.13 Benutzd. Kundenidentifier, JS-Menü
#  e1.14 Subcat-Vorlagen, Suchen überarbeitet
#  e1.5.1 SPSP
#  e1.5.2 xml
#  e1.5.2n (nordfoto oci)
#  e1.5.3 Korrekturen, Suchen, Logoff
#  e1.5.4 Freigabe
#  e1.5.8 Variantenartikel verbessert, Freigabe
#  e1.5.9 ibouser
#  e1.5.10  Freigabe
#  e1.5.10a Automatisierung
#  e1.5.13  SPSP neu
#  e1.5.14  mpay24, loopitemx.y
############################################################################
# This following code is not intendend to be readable, it is generated
# by program and subject of change.
# DO NOT CHANGE ANYTHING!
#!---------------------------------------------------------
$mailprog      = '!SENDMAIL!'; # Ihr Mailprogramm
$temp_cart_dir = '!CARTDIR!';  # Warenkorbverzeichnis 
#!---------------------------------------------------------

#$IBOShop_version = "e 1.5.10b2";
$IBOShop_version = 'e ' . '!VAKTUELL!';

binmode(STDOUT, ":encoding(iso-8859-1)");

require 5.000;			## This script requires perl version 5.000 or higher
$|=1;			   		## Don't buffer output
push(@INC,".");			## Arbeitsverzeichnis

$called_by_cgi = 0; ## default Einstellung für Offline Betrieb; für Debug = 1

## wird bei release entfernt
use CGI::Carp qw(fatalsToBrowser); ##use strict;
#use strict;

if (open(LOCKFILE, '<', 'lockfile.lock')) {
    print "Content-type: text/html\r\n\r\n";
    print <LOCKFILE>;
    close LOCKFILE;
    exit 0;
}

require "Ibolang.pm"; ## wird immer benötigt
require "Ibocart.pm";

#if (0) {
#$SIG{__WARN__} = \&_log;
#}
#sub _log(){
#	my $tmp=shift;
#	open(LOGW,">>warn.log");
#	print LOGW $tmp;
#	close(LOGW);
#}

# Online related
$script_home	   = '!ABSSCRIPT_HOME!'; ## absolute URL
$sec_script_home   = '!ABSSECSCRIPT_HOME!';
$r_s_h		       = '!SCRIPT_HOME!';    ## relative URL
$catalog_home	   = '!CATALOG_HOME!';
$catalog_abs	   = '!SERVER!/!CATALOG_BASE!';
$sec_catalog_abs   = '!SECSERVER!/!CATALOG_BASE!';
$base_path		   = "!BASE_PATH!";  
$xxpath			   = "!XXPATH!";
$xxspath		   = "$sec_script_home/!IBOSHOP!";

##################################################################
# place holder
##################################################################

$ph_id	= "__id__";          ## product into cart identifier
$ph_id2	= "__xid__";         ## product into cart identifier raw
$ph_xxid= "__xxid__";        ## for detail page
$ph_back = "__zurueck__"; 	 ## go back to last page
$ph_content	= "__inhalt__";      ## go to the table of contens
$ph_order = "__bestellen__";     ## go to order form
$ph_order2 = "__xbestellen__";   ## go to order form raw
$ph_sorder = "__sbestellen__";   ## go to secure order form
$ph_sorder2 = "__xsbestellen__"; ## go to secure order form raw
$ph_product	= "__produkt__";     ## product description
$ph_hproduct = "__hprodukt__";    ## product description Hauptartikel
$ph_count = "anzahl";		     ## product count
$ph_count_chg = "__anzaendern__";	 ## product count changeable (FORM)
$ph_xcount_chg = "__xanzaendern__";	 ## xproduct count changeable
$ph_price = "preis";		 ## product price
$ph_singlesum = "__gesamteinzel__";## sum of one row
$ph_totalsum = "__gesamtpreis__"; ## total sum over all Rows
$ph_totalcount = "__gesamtanzahl__";## total count over all Rows
$ph_image = "__image__";       ## product	image
$ph_ximage = "__ximage__";       ## product	image src
$ph_reference = "__seite__";       ## reference to an other page
$ph_detail = "__detail__";      ## reference to detail page
$ph_detail2 = "__xdetail__";     ## reference to detail page raw
$ph_dimage = "__dimage__";      ## product	detail image
$ph_dtext = "__dtext__";       ## product	detail text
$ph_ebene1= "__ebene1__";		 ## first index level
$ph_suchen= "__suchen__";		 ## search form
$ph_xsuchen="__xsuchen__";
$ph_suchvorschlag = "__suchvorschlag__"; ## Wortvorschläge von google wenn Tippfehler in der Suche (keine SUchergebnisse)

$ph_xformcart = "__xformcart__"; ##Placecart für MultiFormulare

$ph_tax	= "__steuer__";
$ph_tax_text = "__steuertext__";

$ph_tax1 = "__ust1betrag__";		 ## Steuerbetrag Satz 1
$ph_tax2 = "__ust2betrag__";		 ## Steuerbetrag Satz 2
$ph_tax3 = "__ust3betrag__";		 ## Steuerbetrag Satz 3
$ph_tax1_text = "__ust1__";		 ## Steuersatz1
$ph_tax2_text = "__ust2__";		 ## Steuersatz2
$ph_tax3_text = "__ust3__";		 ## Steuersatz3

$ph_rabatt = "__rabatt__";
$ph_rabatt_text	= "__rabatttext__";
$ph_versand	= "__versand__";
$ph_versand_text = "__versandtext__";
$ph_totalsum_netto = "__gesamtnetto__"; ## total sum over all Rows - without tax
$ph_list1 = "__listbox1__";  ## für Liste in Detailansicht
$ph_list2 = "__listbox2__";

$ph_zusatz1	= "__zusatz1__";   ## aus Liste ausgewählt
$ph_zusatz2	= "__zusatz2__";

$ph_e1img   = "__e1image__";	## Icon zur ersten Ebene
$ph_e1titel = "__e1titel__";	## Titel zur ersten Ebene
$ph_titel   = "__titel__";      ## Titel der aktuellen Seite
$ph_zusatz= "__zusatztext__";   ## Freie Verwendung in Produkt/Detailseiten
$ph_kdbestnr= "__kdbestnr__";		## Freie Verwendung in Produkt/Detailseiten

$ph_ws		="weitereseiten"; ## Fortsetzungsseiten
$ph_wk		="__wkorbanzeigen__"; ## Warenkorb anzeigen

$ph_ppage	="__pseite__";       ## Beschreibung der Parent-Seite
$ph_pimage	="__pimage__";       ## Bild der Parent-Seite
$ph_ptitel  ="__ptitel__";       ## (neu) Titel der Seite 


$ph_server = "__SERVER__";       ## forward-server for orders
$ph_udc    = "__UDC__";			 ## udc für forms

$ph_logo = "__logo__";          ## logo
$ph_wkanzahl = "__wkanzahl__";  ## Anzahl im Warenkorb
$ph_wkprodsum = "wkprodsum";	## Warensumme
$ph_ustsatz ="ustsatz";			## Umsatzsteuersatz pro Artikel
$ph_simage  ="__simage__";      ## Produktbild auf der Seite

$ph_netto    ="__netto__";     ## Nettopreis
$ph_listvar  ="__listvar__";   ## Produktvariante mit eigener Artikelnummer
$ph_radiovar ="__radiovar__";  ## Produktvariante mit eigener Artikelnummer
$ph_ergaenz1 ="ergaenz1";  ## Ergaenzungstext 1
$ph_ergaenz2 ="ergaenz2";  ## Ergaenzungstext 2
$ph_delwk    ="__wkloeschen__";## Warenkorb loeschen
$ph_anzkaufen="__anzkaufen__"; ## Inputfeld für Anzahl
$ph_login ="__login__";
$ph_xlogin ="__xlogin__";


$ph_vanzkaufen="__vanzkaufen__"; ## Inputfeld für Anzahl bei Varianten
$ph_vproduct="__vprodukt__"; ## Produktbeschreibung bei Varianten
$ph_vprice="vpreis";         ## Preis für Varianten 
$ph_vartnr="vartnr";         ## Preis für Varianten 


$pf_Anrede= "Anrede";
$pf_Vorname= "Vorname";
$pf_Name= "Name";
$pf_Firma= "Firma";
$pf_Strasse= "Strasse";
$pf_PLZ= "PLZ";
$pf_Ort= "Ort";
$pf_eMail= "eMail";
$pf_Telefon= "Telefon";
$pf_Fax= "Fax";
$pf_zahlung= "zahlung";
$pf_LKZ= "LKZ";
$pf_Konto= "Konto";
$pf_BLZ= "BLZ";
$pf_KNr= "KNr";
$pf_BIC= "BIC";
$pf_IBAN= "IBAN";
$pf_KGesellschaft= "KGesellschaft";
$pf_GMonat= "GMonat";
$pf_GJahr= "GJahr";
$pf_myrabatt= "myrabatt";
$pf_myrabbetrag= "myrabbetrag";
$pf_mycatalog = "mysubkat";
$pf_Kundennr ="Kundennr";
$pf_user = "user";
$pf_pass = "pass";
$pf_pass2 = "pass2";
$pf_pre_pass = "pre_pass"; ## altes Passwort
$pf_OrderId = "Bestellnr";
$pf_adsource ="ADSOURCE";
$pf_adsource_s ="adsource";

$ph_xxsession = "__xxsession__";
$ph_xxpath = "__xxpath__";
$ph_xxspath = "__xxspath__";
$ph_xxpgid = "__xxpgid__";
$ph_xxppgid = "__xxppgid__";

$ph_artnr  = "__artnr__";

$ph_ergaenz3 ="ergaenz3";  ## Ergaenzungstext 3
$ph_ergaenz4 ="ergaenz4";  ## Ergaenzungstext 4
$ph_stafm1   ="stafm1";    ## Staffelpreise
$ph_stafp1   ="stafp1";
$ph_stafm2   ="stafm2";
$ph_stafp2   ="stafp2";
$ph_stafm3   ="stafm3";
$ph_stafp3   ="stafp3";
$ph_stafm4   ="stafm4";
$ph_stafp4   ="stafp4";


$ph_minder	= "__minder__";
$ph_minder_text = "__mindertext__";

$ph_zahlungsart        = "__zahlart__";
$ph_zahlunradio        = "__zahlartradio__";
$ph_zahlungsart_text   = "__zahlarttext__";
$ph_zahlungsart_betrag = "__zahlartbetrag__";
$ph_zonen              = "__zonen__";
$ph_zonen_text = "__zonentext__";	## gibt die eingestellte Versandzone aus
$ph_zonen_liste = "zonenliste"; ## Stellt die Optionfelder für LKZ oder LLKZ  dar
$pm_hid    = "hid";
$pm_name   = "hname";
$pm_zusatz = "hzusatz";
$pm_logo   = "hlogo";
$pm_url    = "hurl";
$pm_imp    = "himpressum";
$pm_userhid= "userhid";

$ph_favhinzu = "__favhinzu__";
$ph_favloesch= "__favloesch__";
$ph_xfavaufr = "__xfavaufr__";

$ph_wkcheck = "__wkcheck__";
$ph_wkposloesch = "__wkposloesch__";

$ph_itemsperpage = "itemsperpage"; ## Anzahl Artikel pro Seite mit Zusatzparameter (select || links)

$ph_tab ="__tab__";
@TD = (!TABDEF!);

## Zugriff per $currency[0][feld][element]
!CURRENCY!

$ph_xchgsubcat = "xchgsubcat";  ## Nach Subkatalog 4 wechseln mit __xchgsubcat4__
$ph_xchlanguage= "xchglanguage"; ## Nach Sprache 2 wechseln mit __xchglanguage2__
$ph_xchcurrency= "xchgcurrency"; ## Nach Währung 2 wechseln mit __xchgcurrency2__

# erste Sprache ist Sprache 1
#extension item name
@extitemname=(!EXTITEMNAME!); ## Liste
#extension item name (Subkatalog)
@extitemexname=(!EXTITEMEXNAME!); ## Liste
#extension user name (Subkatalog)
@extusername=(!EXTUSERNAME!); ## Liste
#extension subitem name
@extsitemname=(!EXTSITEMNAME!); ## Liste
#extension order name
@extordername=(!EXTORDERNAME!); ## Liste
#extension orderpos name
@extorderposname=(!EXTORDERPOSNAME!); ## Liste
#extension Merch name
@extmerchname=(!EXTMERCHNAME!); ## Liste
#extension page name
@extpagename=(!EXTPAGENAME!); ## Liste

#internal item name
@intitemname=($ph_price,$ph_stafp1,$ph_stafp2,$ph_stafp3,$ph_stafp4);

$KZGS = "!KZGS!";  ##Kennzeichen Gutschein (Gift Voucher)
$unknown = 999999; ##unbekannte Zahlungsart
$g_wkprodsum = 0;  ##produkt summe

@globalitemlistnames = ($ph_price,$ph_stafp1,$ph_stafp2,$ph_stafp3,$ph_stafp4,
"iimage","idescription","ustsatz","idtext","xdimage","izusatz","ergaenz1","ergaenz2","ergaenz3","ergaenz4",
"istafm1","istafm2","istafm3","istafm4","iliste1","iliste2","kdbestnr",
"page_items","ref_pages","itemid","ipagenr","ldescription","llistid","sitem_id"); 
push(@globalitemlistnames,@extitemname);
push(@globalitemlistnames,@extitemexname);

@globalpagelistnames= ("ppagenr","parent_pagenr","pdescription","template","pimage","ptitle","picon");

@gidentname_ergaenz=($ph_ergaenz1,$ph_ergaenz2,$ph_ergaenz3,$ph_ergaenz4);
@gidentname_stafm=($ph_stafm1,$ph_stafm2,$ph_stafm3,$ph_stafm4);
@gidentname_stafp=($ph_stafp1,$ph_stafp2,$ph_stafp3,$ph_stafp4);

$g_itemsperpage_default = int('!ITEMSPERPAGE_DEFAULT!');
%g_itemsperpage_selectable = map { $_ => 1 } split(",", '!ITEMSPERPAGE_SELECTABLE!');

@g_val_add_tax = ('!UST!', '!UST2!', '!UST3!');
if (time() > !NEUEUSTDATE!) {@g_val_add_tax = ('!UST4!', '!UST5!', '!UST6!');} 

@g_val_add_tax_base = @g_val_add_tax;

$tagend ='!XHTMLTAGEND!'; ## für XHTML " /"; 
$gNewKeyGenerated = 0;  ## Damit GetNewKey nur einmal aufgerufen wird pro Seitenaufruf

# Einstellung für die MD5 Verschlüsselung der Passwörter
our $gMD5PWD = int('!MD5PWD!');             # Online nur MD5-Hashes?
our $gMD5PWD_WC = int('!MD5PWD_WC!');       # Workcenter nur MD5-Hashes?
our $gMD5PWD_SALT = '!MD5PWD_SALT!';        # zb 's1/?_';

# Variablen für das Warenkorb-Caching
our $gCARTDATA = {};
our $gCARTRELOAD = 1;

our %INC_IPL = (); # Beinhaltet die geladenen ipl-Scripte analog zum %INC Hash

########### CGI Requests #################################################
#
#	customers requests
#   showxxxx       xxxx=catalogpage   
#	showcart       shoping cart 
#	showidfr       show identify form       
#	showidfr       show secure identify form       
#   placecart      place product into cart
#   chgcart		   alter product nr in cart 
#   order          order
#	login
#	favadd		   merken
#	favdel         loeschen
#	search
#	logoff
#   sbuild         start static builder
#   sbuildmrw      start static builder (modrewrite-version - creates mapping table)
#	pdf			   creates pdf, next argument determines cmd (i.e. pdfshowd)  
#
#   admin reqests
#	logdown
###########################################################################

$adminrequest{'smail'} = 1;
$adminrequest{'sbuild'} = 1;
$adminrequest{'gwsql'} = 1;
$adminrequest{'sbuildmrw'} = 1;
@requests=( 'ajax','captcha','index','showcart','shownavi','jsmenu','sshowidfr','showidfr','showd','showwk',
			'show','chgcart','placecart','order','search','delwk','logdown','login',
			'favadd','favdel','chgzahl','chgzone','logoff','udc_','postcart','postorder','postregister',
			'impressum', 'get','esd','restorecart','smail','sbuildmrw','sbuild','gwsql','ecd_','pdf');
#Field Delimiter in Database 
$FD  ="!_!";    
#Value/Name	Delimiter
$VND ="=";
#Command Line Field Delimiter
$CLD =",";
$secflag="secure";
# Sprachen
$lng = 0;
!SCATLANG!

## Soll Session über Cookie oder über URL erhalten werden
$session_in_url = !(!COOKIE_BASED_SESSION!);

$liveview = 0;
if (($ENV{'SERVER_SOFTWARE'} =~ /LiveView HTTPD.*/) || -e("forceLiveview.txt")) {
    ## Diese Sonderbehandlung ist doch gar nicht nötig.
    ## Die Variablen sind doch weiter oben auch schon korrekt gesetzt.
	#$script_home	   = '!SERVER!'; 
	$sec_script_home   = $script_home;
	$r_s_h			   = '';    
	$catalog_home	   = '.';
	$liveview	       =  1;
}

$shoplog            = '!LOGDIR!' . '/!LOGFILE!';      ## logfile
$temp_shop_log		= "!LOGFILE-TEMP!";  ## temporaere Datei
$m_errorlog         = '!LOGDIR!' . '/shoperror.txt';

# determine the actual time
$acttime = time;
($sec,$min,$hour,$mday,$mon,$year) = localtime(time); 
$mon = $mon + 1;


###### open logfile #####################################################
# 
if (!(open(LOG, "<$shoplog"))) {
	if (open(LOG, ">$shoplog")) {
		chmod 0x1b6, $shoplog;
	} else {  &syserr("3 $shoplog doesn't exist and I can`t create it $!\n"); } } 
close LOG; open(LOG, ">>$shoplog");

if (!$liveview) {
    # Benutzerdefinierte "die"-Nachrichtenbehandlung
    # Programm schreibt Meldung inkl. betroffener Codestelle in ein eigenes error.log
    $SIG{__DIE__} = \&dieerr;

    # Hier nur prüfen, ob Anlegen der Datei möglich ist.
    # Das Handle wird erst im Fehlerfall geöffnet und dabei eine neue, leere Datei angelegt.
    if (!(open(ERRLOG, "<$m_errorlog"))) {
    	if (open(ERRLOG, ">$m_errorlog")) {
    		chmod 0x1b6, $m_errorlog;
    	} else {  &syserr("$m_errorlog doesn't exist and I can`t create it $!\n"); } } 
    close ERRLOG;
}

require "Ibodata.pm"; ## wird immer benötigt

$input =""; $host =""; $browser = "";
clear_globals();

####### check request method ############################################################
#ist die IP in der Liste der Proxies ?
if ('!HTTPSPROXY!' =~ /$ENV{'REMOTE_ADDR'}/) {
	$g_hostip = $ENV{'HTTP_X_FORWARDED_FOR'} || $ENV{'REMOTE_ADDR'};
    #{
    #    my $debug = "";
    #    plog("T,,HTTPSPROXY|found remote_addr($ENV{REMOTE_ADDR}) in httpsproxy(!HTTPSPROXY!)! g_hostip=$g_hostip\n");
    #    foreach my $key (sort(keys(%ENV))) {
    #        $debug .= "$key='$ENV{$key}'~";
    #    }
    #    plog("T,,-->$debug\n");
    #}
} else {
	$g_hostip = $ENV{'REMOTE_ADDR'};
}

# test request method
if ($ENV{'REQUEST_METHOD'}) { ##online
  if (($ENV{'REQUEST_METHOD'} ne 'POST') && ($ENV{'REQUEST_METHOD'} ne 'GET')) {
	if ($ENV{'REQUEST_METHOD'} eq 'HEAD') {
		
        !IBOSTATIC_REQUIRE_CALLBACKS!
        if (defined &Ibostatic_callbacks::on_head_request ) {
            Ibostatic_callbacks::on_head_request();
        }
        
        print "Content-type: text/plain\n\n";
		exit;
	}
    exit (101);  ## Unknown Method
  } else {
     $called_by_cgi = 1; ## we are working with a web server
  }
  $host = $ENV{'REMOTE_HOST'} || $g_hostip; $host =~ tr/,/ /;  ## ',' nach ' ',wg. logfile
  $browser = $ENV{'HTTP_USER_AGENT'}; $browser =~ tr/,/ /;  ## ',' nach ' ',wg. logfile
}  else   {	    ## for debug purpose only
  $input=$ARGV[1];
  $host = "localhost";
  $browser = "unknown";
}


# common Logo
$logotxt  ="!LOGOTEXT!";

###### validate request type #####################################################
# wegen Suche searchxx+yyy+zz (ARGV[0] = searchxx,ARGV[1] = yyy, ...)
if ($called_by_cgi) {
if (defined($ARGV[1])) {$ARGV[0] .= '+' . $ARGV[1];}
if (defined($ARGV[2])) {$ARGV[0] .= '+' . $ARGV[2];}
}
$QUERY = $ENV{'QUERY_STRING'} || $ARGV[0]; ## globale Variable
if ($QUERY !~ /,/) {
    $QUERY =~ s/%2c/,/gi; ## Falls die Kommas als urlcoded mitgegeebn werden -- ... dann wäre das ein Fehler! Wie sollte sonst zb die Suche nach "15,55" realisiert werden? Mit dieser Ersetzung hier hätten wir dann quasi einen neuen Parameter...
}

!IBOSTATIC_REQUIRE!
!IBOSTATIC_MAKE_DYNAMIC!

# check valid args
@args=split(/$CLD/,$QUERY);

#print LOG ("D,RAW:A1:$ARGV[0] A2:$ARGV[1] A3:$ARGV[2] A4:$ARGV[3] QS:$ENV{'QUERY_STRING'}\n");
#print LOG ("D,$ENV{'REQUEST_METHOD'},QUERY:$QUERY,Input:$input\n");
#print LOG ("D,cookie:$ENV{'HTTP_COOKIE'}\n");
 
my ($nokey,$set_key_cookie);
$key = 0; ## Sessionidentifikation
our $g_key_cookie = 0;
$userid = ""; ## druch Cookie
$h_id =0;    ## Händlerid durch Aufruf

$ebenerc_text = "";  ## Ergebnisvar. für ebenerc

if ($args[1]=~/ID/) {$h_id=$args[1];$h_id=~s/^ID//;$key=0;} ## Haendlerid  (num)
elsif ($session_in_url || &is_specialcmd()) {
	$key =int($args[1]); ## user key
	$rawkey = $args[1]; ##für Zahlungssysteme in ibocart und andere, die die Session in der URL brauchen
}

my ($nokey,$cname,$cvalue,$cooky,@cookies);

my $g_ignore_client;
foreach my $i (split(",","!IGNOREBROWSER!")) { # browser:x führt zum exit
    $i =~ s/^\s+//; ## trim left
    $i =~ s/\s+$//; ## trim right
    next if (!$i);  ## empty?
	my $doexit = ($i =~ s/:x$//);
    if ($browser =~ /$i/i){ 
		if($doexit) {exit();}
        $g_ignore_client = 1; 
        $key=0;
    } 
}
foreach my $i (split(",","!IGNOREHOSTS!")) { 
    $i =~ s/^\s+//; ## trim left
    $i =~ s/\s+$//; ## trim right
    next if (!$i);  ## empty?
    if ($host =~ /$i/i){ 
        $g_ignore_client = 1; 
        $key=0;
    } 
}

if (!$g_ignore_client) {  ## kein ausgeschlossener client
	if ($key == 0) {      ## noch kein Key, versuche aus Cookie zu ermitteln
		$nokey = 1;                             
		if (!($args[0] =~ /^logoff/)) {
            $g_key_cookie = get_sessionid_from_cookie();
            $key = $g_key_cookie;
		}
	#	plog "yyy:$key\n";

		if (!($session_in_url) && !(&is_specialcmd())) { 
			$rawkey = $key;
			$key = int($key);
		}
		$set_key_cookie = 1;     ## Session Cookie immer setzen
		if (($key == 0)   ) {    ## auch kein vorhanden COOKIE
			$key = GetNewKey();
		} else {
			$nokey = 0;  ## Key aus Cookie
		}
	} else { ## key vorhanden, ist er vielleicht zu alt ?
		## letzter Zugriff merken, darf nur einmal ausgeführt werden !
		$g_cart_lastaccess = (stat("$temp_cart_dir/$key"))[8]; ## last accesstime
		if (!($args[0] =~ /(^logdown|^sbuild|^esdget|^gwsql|^mysmail|^orderok|^ordernok|^restorecart)/)) { ## cmds mit abweichender Bedeutung von key   
            $g_key_cookie = get_sessionid_from_cookie();
            if (!IsSessionValid($key)) {
				$key = GetNewKey(); $set_key_cookie = 1;  ## neues COOKIE setzen
				$nokey = 1;
			}
		}
	}
} else {
    # Zumindest der Default-Händler muss eingelesen werden, damit später dessen Default-Subkatalog benutzt wird.
    readHaendler(0);
}


## Falls logoff darf Cookie nicht ausgelesen werden!
if (!($args[0] =~ /^logoff/)) {
	if ($ENV{'HTTP_COOKIE'}) {
		@cookies = split(/;/,$ENV{'HTTP_COOKIE'});
		foreach $cooky (@cookies) {	($cname,$cvalue) =	split(/=/,$cooky);
#			print LOG "+++++++++ $cname>>>$cvalue ++++++\n";
			if ($cname =~ /SHOPPILOT_USERID/) {$userid = $cvalue; last;};
		}
	} ##  neuen Wert bilden
}
#plog "yyy:$ENV{'HTTP_COOKIE'} ::--$set_key_cookie\n";

#plog "-+uhk+$userid-+-$h_id-+-$key|$nokey\n";
#für Händlerwechsel mit Logoff
$h_id_on_logoff = $h_id;
# userid und haenlderid aus warenkorb lesen
if (!$nokey ) { # Warenkorb vorhanden
    get_cart();
	$userid=$my_login;
	if ($my_ctype == 2) { ## Admin
		if (!IsSessionValid($key,3600)) { ## Admin Zugang mit Timeout 1 H
#		   $key = GetNewKey(); 
		   @args=split(/$CLD/,"logoffshow2"); ## Login Fehler anzeigen 
		}
	}
} else { ## kein Warenkorb
		if ($userid ne "") { ## erster Aufruf mit User Cookie aktiv
#			print LOG  ("userid $userid vorh nokey )\n");
			my $md5pw; ($userid,$md5pw) = split(/\|/,$userid);
			if (isuserallowed($userid,$md5pw,1)) {$my_haendlerid=$u_haendlerid[0]; $h_id = $my_haendlerid; }
			else {$userid="";} ## nicht ueber Cookie erlaubt
			get_cart(); #Händler eintragen
	   } else {  ## erster Aufruf ohne Cookie und ohne Key
#			print LOG  ("userid leer nokey\n");
			get_cart(); #Händler eintragen
	   }
}

#plog ("-+uhk+$userid-+-$h_id-+-$key|$my_haendlerid\n");
# ist es der richige Haendler ?
if ($my_haendlerid != $h_id && ($my_haendlerid != -1)) { ## falscher Haendler ?
	$userid="";
}

# session steht fest 
if ($ENV{'REQUEST_METHOD'} eq 'POST') { 
     read(STDIN, $input, $ENV{'CONTENT_LENGTH'} );
#	 plog "POST:$input\n";
	 split_post_data();
}

#zusätzliche Argumente über GET (nach Ermittelung von key aufrufen)
if (($#args > 3)  && ($ENV{'REQUEST_METHOD'} eq 'GET')){
#   plog("args:". $args[4] . "\n");
   $input = join(',',@args[4..$#args]); ## wie Post behandeln
   split_post_data();
}


## Subkatalog einstellen z.B. iboshop.cgi?show40,3595578461,,,subcat=0
if (defined ($FORM{subcat})) {
	my $subcat = int($FORM{subcat});
	$gsubcat_selected = get_subcat($subcat);
	cart_write_var("subc",$gsubcat_selected);	
} else {
	$gsubcat_selected = get_subcat();
}
# Subcat über Sprache auswählen
## Sprache einstellen z.B. iboshop.cgi?show40,3595578461,,,language=0
if (defined ($FORM{language})) {
	my $language = int($FORM{language} - 1);
	my $i = 0;
	foreach my $l (@SCATLANG) {
		#print LOG "D,lang: $language $l\n";
		if ($l == $language) {
			my $s = get_subcat($i+1);
			#print LOG "D,subcat: $s $i+1\n";
			if ($s ==  $i+1) {
				$gsubcat_selected = $s;
				cart_write_var("subc",$gsubcat_selected);	
				last;	
			}
		}
		++$i;
	}
}	
# Sprache für den Ausgwählten Subkatalog ermitteln
$lng = $SCATLANG[$gsubcat_selected - 1] || "0";  ## globale Sprachvariable
#plog ("subcat: $gsubcat_selected, language: $SCATLANG[$gsubcat_selected - 1] $lng\n");


## Währung einstellen z.B. iboshop.cgi?show40,3595578461,,,currency=1
if (defined ($FORM{currency})) {
	$g_currencyid = int($FORM{currency});
	cart_write_var("curc",$g_currencyid);	
}
## Werbequelle speichern
if ((defined ($FORM{$pf_adsource})) || (defined ($FORM{$pf_adsource_s})))  {
	$g_adsource = qform($FORM{$pf_adsource}) || qform($FORM{$pf_adsource_s});
	cart_write_var("adsc",$g_adsource . "&" . time());	
}
## Action-type sichern wg. Angebot
if (defined ($FORM{atype}))  {
	cart_write_var("atype",qform($FORM{atype}));	
}



# Benutzerauswahl "Anzahl Artikel pro Seite" im WK speichern
if (defined $FORM{itemsperpage}) {
    my $sel = int($FORM{itemsperpage});
    my $mode = "items";
    if ($g_itemsperpage_selectable{$sel}) {
        if (defined($FORM{mode})) {
            $mode = $FORM{mode};
        }
        cart_write_var("_ipp", $sel . "," . $mode);
    }
}


$DLIM = lang::get("TEXT050"); ## Dezimalzeichen



#plog ("D,userid:$userid,h_id:$h_id,key:$key\n");


$prod =$args[2]; ## produkt id oder Artikeloffset (bei Seiten)
$prod =~tr/\"\'´`\(\)}{//d; ## make secure
$poffs=$args[3]; ## offset für addfav und placecart
$poffs=~tr/\"\'´`\(\)}{//d; ## make secure
## produkt-id is a ASCII string
## page-id is a number
#print LOG  "D,cmd:$args[0],key:$key,prod:$args[2],poffs:$args[3]\n"; 

$prod = qform($prod); ## wg. XSS
$poffs = qform($poffs);
$args[0] = qform($args[0]);

# Globale Domain durch Händler-Domain ersetzen
if (!$liveview) { override_domain(); }

###### log request ###############################################################
#if ($input ne "") {
#   printf  LOG "I,$ENV{'CONTENT_LENGTH'},$input\n";
#}

## Parse Commands
parse_commands:

$pgid = 0;    ## Seitennummer
$subpage = 0; ## Fortsetzungsseite
$_=$args[0];
foreach my $i (@requests) {
   if (/^$i/) {
	  ($pgid = $_) =~ s/$i//;
	  ($pgid,$subpage) = split('!',$pgid);
	  if (!length($pgid)) {$pgid = "0";} ## wg. SB
	  $subpage = int($subpage);
	  if ($adminrequest{$i} && $called_by_cgi && !$liveview) {checkip()};
	  
	  # globales SSP einlesen und ausführen, falls vorhanden, nicht für ajax
	  read_sspfile("stdall.ipl") if (($i ne 'ajax') && ($i ne 'captcha'));
	  
#	  printf  LOG "FUNCALL:$i,$pgid,$key,$subpage, $prod	\n";  	
	  &$i($pgid,$key,$subpage,$prod);
# Mit Händler
#	  printf LOG "R,%s,%s,%s,%s,%d,%s,%d,%s\n",$args[0],$args[1],$args[2],$host,$acttime,$browser,$h_id,$my_kundennr;
endofcommand:
	  if ($g_ignore_client) {exit(0);}
	  if ($key == 4711471147) { exit(0);} ## Aufruf aus WC im LiveView-Fenster oder SB
	  plog ("R,$args[0],$key,$args[2],$host,$acttime,$browser,$h_id,$my_kundennr,$g_wkprodsum,$g_adsource\n");
	  plog_db("R",$args[0],$key,$args[2],0,$host,$acttime,$browser,$h_id,$my_kundennr,$g_wkprodsum,$g_adsource);
	  exit(0);
   }  
}

&info;
exit(1);

sub info {
	print "IBOShop $IBOShop_version Copyright IBO Internetsoftware 2000-2020 \n";
	print "All rights reserved by IBO (ibo\@shoppilot.de)\n";
}

#Special Commands do not have Session Timeout, Session must be in URL
sub is_specialcmd {
    ## sshowidfr weil SSL Server auf anderer Doamin sein kann.
    ## restorcart: auch bei cookiebased Session key aus Kommandozeile 
	if ($args[0] =~ /(^sshowidfr|^logdown|^sbuild|^esdget|^gwsql|^mysmail|^orderok|^ordernok|^restorecart)/) {
		if (($args[0] =~ /^sshowidfr/) || ($args[0] =~ /^restorecart/)) {
			$set_key_cookie = 1; 
		}
		return 1;
	} elsif ($args[1] == 4711471147)   { ## SB
		return 1;
	}
	return 0;
}

### get ##########################################################################
# read merchant exchange Data
sub get {
	if ($pgid eq "mxd") {
		my $file = "$temp_cart_dir/mxd$key.xml";
		open(MXD, "< $file")
		   ||  &syserr("24 $file doesn't exist $!\n"); 
		pheader();
		while (<MXD>) {
			print $_;
		}
		close MXD;
	}
}

# Locking der logdatei max. drei Parameter, Platzhalter wird durch Timestamp ersetzt
# Beginnt pre mit "X," wird main verschlüsselt
sub plog {
	my $pre = $_[0];
	my $main = $_[1];
	my $end = $_[2];
	my $text;

	$pre =~ s/([\x00-\x08\x0e-\x1f])/xdec0@{[ord($1)]}/ig; ## Sonderzeichen umwandeln aber ohne TAB CR LF
	$main =~ s/([\x00-\x08\x0e-\x1f])/xdec0@{[ord($1)]}/ig; ## Sonderzeichen umwandeln aber ohne TAB CR LF

!LOGLOCK!}

### udc_ ##########################################################################
# user defined commands
sub udc_ {
	require "Ibouser.pm";
	$args[0] =~ s/^udc_//; ## udc_ Kommando entfernen
    udcmain($pgid,$key,$subpage);
}

### ecd_ ##########################################################################
# encrypted data commands für Login über GET-URL
sub ecd_ {
	require "Ibosicom.pm";
	$args[0] =~ s/^ecd_//; ## udc_ Kommando entfernen
	@args=split(/$CLD/, decrypt($args[0]));
#	plog "++++++ @args \n";
	#zusätzliche Argumente über GET
	if (($#args > 3)  && ($ENV{'REQUEST_METHOD'} eq 'GET')){
	    $input = join(',',@args[4..$#args]); ## wie Post behandeln
		split_post_data();
		if (length($FORM{'user'})) { ## Aufruf mit Login Parametern
			if (dologin() == 1) {goto parse_commands; } ## Login ok, weitere aufrufen
		} 
	}
}

### esd ##########################################################################
# electronic software distribution
sub esd {
	require "Iboesd.pm";
	esdmain($pgid,$rawkey,$prod); ## rawkey weil Download von anderem Rechner möglich sein soll
}

sub ajax {
	local @lines;
	my $subcatid = get_subcat();

	read_pages($subcatid,$pgid);
	my $file = 	"$catalog_home/$template[0]";
#	plog "+++++++ $file\n";
	if (stat($file)) {
#		plog "+++++++2 $file\n";
		read_templ($file);
	}
}

# Darstellung eines Captcha-Bildes per Verlinkung
sub captcha {
	require "Ibouser.pm"; mycaptcha(@_);
}

# Pdf Ausgabe
sub pdf {
	@pdfbuffer; #global
	#zunächst nur showd implementiert
	if ($args[0] =~ /^pdfshowd/) {
		plog("D,pdf showd\n");
		showd("","","",$prod,"","pdfbuffer");
	}
	my $text = join("\n",@pdfbuffer);
	# Dateiname mit Sessionid
	my $file = "temp" . $key . ".html";
	plog("D,pdf $file|\n");
	open(HTMLFILE,"> $file");
	print HTMLFILE $text;
	close(HTMLFILE);
	system("./html2pdf.cgi $key $prod");
}





### index ##########################################################################
# generate index page with Frames
sub index {
	my $file = "$catalog_home/index2.html";
	open(DATA, "< $file")
	   ||  &syserr("24 $file doesn't exist $!\n"); 
	my $ln = 0;
	my @lines;
	while (<DATA>) {push(@lines,$_); ++$ln; }
	close(DATA);
	if (length($FORM{'user'})) { ## Aufruf mit Login Parametern
		if (dologin() == 1) {$pgid ="";} ## Login ok, show0 aufrufen
		if (length($FORM{'HOOK_URL'})) { ## Aufruf über OCI
			cart_put_formvars("oci");
		}
	}
	pheader();
	foreach my $line (@lines) {$_ = $line;
		if (/<head>/i && $called_by_cgi) {
			 $_ =~ s|<head>|<head>\n<base href=\"!SERVER!/!CATALOG_BASE!/\" !CATTARGET! $tagend>\n|i;}
		if (/__KEY__/) { $_ =~ s/__KEY__/$key/g;}
		## hinter index kann direkt die Angabe eines weitern Befehls folgen
		## z.B. indexshow10
		if (/__CATALOG__/) { 
#			plog "xxxx,$pgid\n";
			if (!$pgid) {$pgid="show0";} ## Eingangsseite
			else {
			  ($pgid = $QUERY) =~ s/^index//;
			   $pgid =~ s/,ID\d\d\d\d\d\d\d//;
			}
#			plog "xxxx,$pgid\n";

			my $url = "$script_home/!IBOSHOP!?$pgid,$key";
			$_ =~ s/__CATALOG__/$url/g;
		}
	    print $_;
	}
}
###logoff############################################################################
# Servicefunktion alle Cookies zurücksetzen
sub logoff {
	# do_not_print_headers = 1 verhindert die Ausgabe in logoff
	if (!$do_not_print_headers) {
		my $headerline = "Content-type: text/html\n";
        if (defined &Callback::override_contenttype) {
            $headerline = &Callback::override_contenttype($headerline);
        }
        print $headerline;
	}
	$set_key_cookie=0;
	$do_not_print_content = 1;

    {;} #!cdoption2! WK-Datei loeschen
	$key = GetNewKey(); 
    
    # Falls Ibossp schon geladen war, steht ohne diese Korrektur weiterhin die alte Sessionid in $ssp::xxsession!
    if (defined($ssp::xxsession)) {
        $ssp::xxsession = $key;
    }
	
	if (!$do_not_print_headers) {
	    print "Set-Cookie: SHOPPILOT_KEY=$key;!EXTENSION! path=/; \n";
	}
	if (!$pgid) {$pgid="show0";} ## Eingangsseite
	$args[0] =~ s/logoff//; ## logoff Kommando entfernen
	if ($args[0] =~ /login/) {
		$h_id=$h_id_on_logoff; ## Aufrufhändler wieder setzen
	} else {
		if (!$do_not_print_headers) {
			print "Set-Cookie: SHOPPILOT_USERID=; path=/;\n\n";
			$do_not_print_headers = 1; # Header sind schon ausgegeben
		}
	}
	$g_wkprodsum = 0; ## Produktsumme 0
	undef $cart_prod_count; ## Warenkorb ungültig
	undef $my_anrede;
	undef $my_vorname;
	undef $my_name;
	undef $my_firma;
	undef $my_login;
	undef $my_subcatid;
	undef $my_haendlerid;
	undef $gsubcat_selected;
	$userid="";
	get_cart(); ##Neuer Warenkorb, Händler eintragen
	goto parse_commands;
}

### restorecart ##########################################################################
sub restorecart { require "Ibodata.pm";
	$args[0] =~ s/^restorecart//; ## restorecart Kommando entfernen
	restore_cart($poffs); ##Orderid
	goto parse_commands;
}


### smail ##########################################################################
sub smail { require "Ibouser.pm"; mysmail();}

### logdown ##########################################################################
sub logdown { mylogdown();}

### StaticBuilder ##########################################################################
sub sbuild { require "Ibosb.pm"; mysbuild();}

### StaticBuilder - ModRewrite-Version #####################################################
### Legt Mapping-Datenbank neu an
sub sbuildmrw { require "Ibostatic.pm"; Ibostatic::mycreate_mappingtable(); }

### search ##########################################################################
sub search {


		my ($sfieldid,$sdir,$suchort);
		
		#plog "+++++1 $FORM{'suchbegriff'}\n";
        #plog "+++++2 $pgid\n";
        #plog "+++++3 " . (defined($FORM{suchbegriff}) ? "defined" : "not defined") . "\n";
        #plog "+++++4 $ENV{'REQUEST_METHOD'}\n";

		if (($ENV{'REQUEST_METHOD'} eq 'GET') || ## falls ueber get aufgerufen
            (!defined($FORM{suchbegriff}) && ($args[0] =~ /^placecartsearch/) && (!KEINWARENKORB!))   ## oder bei inwk per xformcart! bei aktiver Option "Kein WK anzeigen"
        ) { 
			($pgid,$FORM{'suchkategorie'},$FORM{'suchvon'},$FORM{'suchbis'}) = split(':',$pgid);
			$pgid  =~s/&#39;/'/; ## dequoten für ' (weil danach gesucht werden soll)
			$RAWF{'suchbegriff'} = $pgid;  ## 1. Argument = Suchstring
			$pgid=~ tr/+/ /;
			$FORM{'suchbegriff'} = &retrans($pgid); 

			my $line = cart_read_var("sord");
			if (length($line)) {
			   ($sfieldid,$sdir,$suchort)= split(":",$line);
			}
			if (defined($FORM{'suchort'})) {$suchort=int($FORM{'suchort'});} ## Get Form-Variable search..,,,,suchort=xx
		} else {
			## ueber POST	
			if (defined($FORM{'sortierfeld'}) || defined($FORM{'suchort'})) {
		        my $sordstr;
				if (defined($FORM{'sortierfeld'})) {
					$sfieldid  = int($FORM{'sortierfeld'}); ##also removes bad stuff
					$sdir = int($FORM{'sortierrichtung'}); ##also removes bad stuff
					$sordstr .= "$sfieldid:$sdir";
				} else {
					$sordstr .= ":";
				}
				
				if (defined($FORM{'suchort'})) {
					$suchort = int($FORM{'suchort'}); ##also removes bad stuff
					$sordstr .= ":$suchort";
				} else {
					$sordstr .= ":";
				}
				cart_write_var("sord",$sordstr);
			}
		}
#			plog "Suchbegriff1:$FORM{'suchbegriff'}\n";

		    $FORM{'suchbegriff'} =~ s/\&quot;/"/g;

#			plog "Suchbegriff2:$FORM{'suchbegriff'}\n";
#			plog "xxx1 pgid:$pgid,", trans2($FORM{'suchbegriff'}),"\n";
#			plog "raw1 pgid:$pgid,$RAWF{'suchbegriff'}\n";
#			plog "xxx  pgid:$pgid,$FORM{'suchtemplate'}\n";
			

		if ($FORM{'suchkategorie'} eq '') {
			$FORM{'suchkategorie'} = "!SEARCHFLAGS!";
		}

		# Remove Bad Stuff falls über GET  wurde das noch nicht gesichert
		
	    $FORM{'suchbegriff'} =~ /.*"(.*)".*/; # Wortfolge mit Leerzeichen in " 
	    my $literal = $1; 
	    $FORM{'suchbegriff'} =~ s/"$literal"//;
	    
	    $FORM{'suchbegriff'} =~tr/\´`\(\)}{;//d; ## make secure, wg. qdb() ' " erlaubt
		$literal =~tr/\´`\(\)}{;'//d; ## make secure ' nicht erlaubt
	    $FORM{'suchvon'}  =~tr/\"\'´`\(\)}{;//d; ## make secure;
	    $FORM{'suchbis'}  =~tr/\"\'´`\(\)}{;//d; ## make secure;
#		plog "+++++2 $literal|$FORM{'suchbegriff'}\n";

		$FORM{'suchbegriff'} =~ s/\s*$//; # Leerzeichen am Ende entfernen
	    $FORM{'suchbegriff'} =~ s/^\s*//;  # Leerzeichen am Anfang entfernen
	    
		my @s = split(/\s+/,trans2(qdb($FORM{'suchbegriff'})));
		
		if (length($literal)) {unshift(@s,$literal);} # Literal ist der erste Suchbegriff
#		plog "+++++3 $literal|$FORM{'suchbegriff'}|$s[0]|$s[1]|$s[2]\n";
		
		searchdb(qdb($FORM{'suchkategorie'}),qdb($FORM{'suchvon'}),qdb($FORM{'suchbis'}),
				 $s[0],$s[1],$s[2],$s[3],$s[4],$s[5],$s[6],$s[7],'',
				 "","","",$sfieldid,$sdir,$suchort); ## SECURITY kein Template per FOrm
}

sub searchssp {searchdb(@_);}

### delwk ##########################################################################
sub delwk { mydelwk();}

### order ##########################################################################
# order products
sub order {	if ($prod eq $secflag) {$secure = 1;} myorder();}

### postorder ##########################################################################
# order products
sub postorder {	require "Ibosicom.pm";  mypostorder();}
sub postcart {	require "Ibosicom.pm";  mypostcart();}
sub postregister {	require "Ibosicom.pm";  mypostregister();}


### placecart ##########################################################################
# place produkt into cart
sub placecart {	myplacecart(0,$prod); }

### showcart ##########################################################################
# show cart page
sub showcart {	myshowcart(6); }

sub showcartssp {
#plog "showcartssp $i_itemcnt\n";
myshowcart($_[0],$_[1],$_[2],$_[3],$_[4],$_[5]);
#plog "showcartssp $i_itemcnt\n";
}


### login ##########################################################################
# login as user
sub login { mylogin(@_);}

### chgcart ##########################################################################
# change produkt count in cart
sub chgcart { mychgcart();}

### chgzahl ##########################################################################
# Zahlungsart ändern
sub chgzahl { mychgzahl();}


### chgzone ##########################################################################
# Zahlungsart ändern
sub chgzone { mychgzone();}

### showwk ##########################################################################
# show cart
sub showwk {  myshowcart(60);}

### showidfr ##########################################################################
# show order form
sub showidfr {
	sshowidfr(1);	## not secure
}
### sshowidfr ##########################################################################
# show order form Secure
sub sshowidfr {
	my $notsecure = $_[0];
	if (get_cart()) {
		# Mindestbestellsumme für Gutscheine überprüfen Wertgutscheine abziehen
		if (($gvoucherinwk) && ((get_wkprodsum() - $cp_sumto_wertgs) < $gvoucher_min_order_value/100)) {
			voucher_minimum_not_reached(); return;
		}
		## Subcatalog bestimmen
		my $subcatid = get_subcat();
		## Alle Seiten lesen
		read_pages($subcatid);
		buildPageArray();
		if (defined($PGIDS_PAGEINDEX{'9'})) { ## altenativer Bestellablauf
			if (length($userid)) { ## Benutzer ist schon angemeldet 
				$pgid =  "step2";
				myorder();
			} else {
                # ahe: entfernt, da sonst nach einem Wechsel in den WK die Kundendaten wieder neu eingegeben werden müssen.
                #      Schon eingegebene Daten werden beim Login ausserdem korrekterweise überschrieben, 
                #      sodass das Löschen hier scheinbar unnötig ist.
			    #cart_write_var('_st2',"");  ## evtl. vorh. Formulardaten löschen  
				show(9);  ## Benutzer soll den  gewünschten Ablauf wählen
			}
#			plog "+++++ alternativer Bestellablauf\n";
		} else {
			if (!$notsecure) { $secure = 1; }; ## globale Variable
			myshowcart("",'',0);
	    }
	} else {
		if (!$notsecure) { $secure = 1; }; ## globale Variable
		no_products();
	}
}

### jsmenu ##########################################################################
# create a js-File with the Menu Definitons
sub jsmenu {
	readCatalog();
	my $k; ## Seite 0
	for ($k = 0; $k <= $#parent_pagenr; ++$k) {
		$p0 = $k if ($ppagenr[$k] == 0);
		$PAGENR{$parent_pagenr[$k]} = $ppagenr[$k];
	}
	
	makejsmenu(0);
	print "Content-type: text/plain\n\n";
	my $t = qq{
var m0 = new jsm();
var jsmRoot       = "$ptitle[$p0]";
var jsmRootIcon   = "$picon[$p0]";
var jsmRootLink   = "$script_home/!IBOSHOP!?show0$CLD$key";
var jsmName       = "shoppilot_menu";
var jsmFrame      = "menu";
!JSMVARS!
};
	print $t . $jsmfile;
}

sub makejsmenu {
	my $pg = $_[0];
	my ($k,$n);
	my $found;
#	print "$#parent_pagenr ";
	$n=0;
	for ($k = 0; $k <= $#parent_pagenr; ++$k) {
		if (($pg == $parent_pagenr[$k]) && ($ppagenr[$k] >= 10) ) {
#	 		print "$parent_pagenr[$k] $ppagenr[$k]\n";
			my $t =  $ptitle[$k];
			$t =~ s/\"/&quote;/g;
		    $jsmfile .= qq{
					 var m$ppagenr[$k] = new jsm();
					 var i$ppagenr[$k] = m$pg.addItem(new jsmItem("$t","$r_s_h/!IBOSHOP!?show$ppagenr[$k]$CLD$key","main","$picon[$k]"));
		    };
			if (($pg>=0) && ($PAGENR{$ppagenr[$k]})) {
					$jsmfile .= qq{ m$pg.items[i$ppagenr[$k]].makeSubmenu(m$ppagenr[$k]); };
					++$n;			 	
			}
			makejsmenu($ppagenr[$k]);
		}
	}
}

### impressum ##########################################################################
# show impressum of active Merchant
sub impressum {
	createShopPage($catalog_home .  "/"  . $h_impdatei);
}

### shownavi ##########################################################################
# show the naviagton frame
# parameter template file
sub shownavi {
    my @clines;
#	my $file=$_[0];
#	if (!$file) {$file = "$catalog_home/!NAVI_TEMPL!";}   

	my $file = "$catalog_home/!NAVI_TEMPL!";
	local @lines;
	read_templ($file);

	readCatalog(0); # Startseite
	
	#------- find referenced Pages ----------
	my $i=0;
	my $foundrp=0;
	foreach my $p (@parent_pagenr) {
		if ($p == 0) {
			push(@ref_pages,$i);
			$foundrp=1; }
		++$i;
	}
	pheader();
	my $pc = 0;
	my $pci = 0;
	my $pct = 0;
	foreach my $ln (@lines) {
		$_ = $ln;
		if (/<HEAD>/i && $called_by_cgi) {
			my $templpath = $file;
			$tmplpath =~ /^(.*)\//;  $tmplpath = $1;
 			## für Asym ist $catalog_home ne $base_path
			$tmplpath =~s/^$catalog_home//;        ##etl. asym Verz entfernen
			$tmplpath = $base_path . $tmplpath . "/";
			  
			 print "<head>\n<base href=\"$script_home/$templpath\" target=\"main\" $tagend>\n";
		}
		if (/__/) {
			domacro(0,-1);
   		    $_ = &standardids($_);
			my $text;
			if (/$ph_ebene1/o) { 
				if ($pc <= $#ref_pages) {
				   my $page = $ppagenr[$ref_pages[$pc]];
				   if (length($ptitle[$ref_pages[$pc]]) > 1)  {$text = $ptitle[$ref_pages[$pc]];}
				   else {$text = $pdescription[$ref_pages[$pc]];}
				   my $linktext="<a href=\"$script_home/!IBOSHOP!?show$page$CLD$key\">$text</a>";
				   $_ =~ s/$ph_ebene1/$linktext/;
				   ++$pc;
				} else {  $_ =~ s/$ph_ebene1//; }
			}
			if (/$ph_e1titel/o) { 
				if ($pct <= $#ref_pages) {
				   my $page = $ppagenr[$ref_pages[$pct]];
				   if ($ptitle[$ref_pages[$pct]])  {$text = $ptitle[$ref_pages[$pct]];}
				   else {$text = $pdescription[$ref_pages[$pc]];}
				   my $linktext="<a href=\"$script_home/!IBOSHOP!?show$page$CLD$key\">$text</a>";
				   $_ =~ s/$ph_e1titel/$linktext/;
				   ++$pct;
				} else {  $_ =~ s/$ph_e1titel//; }
			}
			if (/$ph_e1img/o) { 
  			    my $img  = $picon[$ref_pages[$pci]];
				if (($pci <= $#ref_pages) && (length($img) > 3)) {
				   my $page = $ppagenr[$ref_pages[$pci]];
				   my $linktext="<a href=\"$script_home/!IBOSHOP!?show$page$CLD$key\"><img src=\"$catalog_abs/$img\" alt=\"" . qat($img) . "\" border=\"0\" $tagend></a>";
				   $_ =~ s/$ph_e1img/$linktext/;
				   ++$pci;
				} else {  $_ =~ s/$ph_e1img//; }
			}
		}
		print $_;
	}
}

### show ##########################################################################
# show a page (produkt or index)
sub show {

	my $file = $_[4];
    my $buffername = $_[5];
	my $mailtempl = $_[6];	
	# special_pages = $_[0];
	if (length($_[0]) && ($_[0] >= 0)) {$pgid = $_[0];} 

#    plog "+++ User ++++ $userid $pgid\n$pgidurl\n";

	## über Form abgeschickt / Direkteingabe
	if ($FORM{'directPage'}) {
	    $pgid = $FORM{'directPage'};
		$pgid =~s/ $//; ## Leerzeichen am Ende entfernen
		$pgid = int($pgid); ##14.5.2007 neu Security
#		plog "--- $pgid \n";
	}


	# zurück aus Warenkorb
	if ($pgid =~ /^search/) {
	  $pgid =~ s/^search//;
 	  search();
	  return;
	} 
	if ($pgid != 5) { $pgid = readCatalog($pgid);} 
	else { ## Favoriten
	  get_cart();
	  if (!readOrder($my_kundennr)) { ## keine Favoriten
#		 plog "+1++ User ++++ $userid $pgid\n";
		 message("","",5); ## pimage wird für die Vorlage missbraucht
		 ## exit
	  }
	}
#   Login-Eingangsseite vorhanden ?
	if ((length($PGIDS_PAGEINDEX{'3'}) > 0) && ($pgid != 2) && ($pgid != 1) 
	&& ($pgid < 1200000000)  ){ # Login err/ok oder Formular/Infoseite
#		plog "+2++ User ++++ $userid $pgid\n";
		if (length($userid) < 1) { ## Cookie
			get_cart();
#			plog "+++ UserCart ++++ $userid $pgid\n";
			if (length($userid) < 1) { 	# userid im wk ?
				##Login-Eingang erzeugen
				$pgid = 3;  
#				plog "+++ UserCartIndex ++++ $userid $pgid\n";
			}
		}
	} 

	#------- findPage ----------
	my $foundp=0; my $i=0;			## achtung $pgid ist global
							        ## $pg ist index, auch global
	foreach my $p (@ppagenr) {
	if ($p == $pgid) {$foundp=1; $pg=$i;last;} ++$i;}

pagefound:
#	plog "yPages @ppagenr |$pgid|$foundp|$pg\n";

	#------- Parent-Page ----------
	$ppgid = $parent_pagenr[$pg];
	if ($ppgid < 0 ) {$ppgid = 0;}

	#------- find referenced Pages ----------
	$i=0; my $foundrp=0;
	foreach my $p (@parent_pagenr) { if ($p == $pgid) {push(@ref_pages,$i);$foundrp=1;} ++$i;}

	#------- find items on Page ----------
	$i=0;  my $foundi=0;
	## subitems nicht berücksichtigen
	foreach my $p (@ipagenr) {
	if (($p == $pgid) && ($xdimage[$i] != -1))
	  {push(@page_items,$i);$foundi=1;}++$i;}  ## page_items: Liste der Indizes für Artikel auf der Seite


	my $templpath;
	if (length($buffername)) { 
		$templpath = $file; } else {$templpath ="$catalog_home/$template[$pg]";}

	#------ special pages (LOGIN) ALT_ORDER
	if ( (($pgid >= 1) && ($pgid <= 3)) || ($pgid == 9) ) {
	   &createIndexPage($templpath,$foundi,$buffername,$mailtempl);
		 return;
	}

#	plog "$templpath $foundi $foundp Page $pgid $#ref_pages Items $#page_items $#ipagenr\n";


	if ($foundp==0) {
		 &not_avaliable(lang::get("TEXT026"));
	}
	if ($pgid < 1200000000) {
		if (($foundi==0) && ($foundrp==0) && !("!EMPTYNOERR!"))	{
		 &not_avaliable(lang::get("TEXT028"));
		}
		if (($#ref_pages >= 0)) {
			&createIndexPage($templpath,$foundi,$buffername,$mailtempl); return;
		}
		if ($#page_items >= 0) {
			 &createShopPage($templpath,0,$buffername,$mailtempl); return;
		}
		if ("!EMPTYNOERR!") {
			 &createShopPage($templpath,0,$buffername,$mailtempl);
		}
	} else {## feste Seiten
		 &createIndexPage($templpath,$foundi,$buffername,$mailtempl);
	} 
}


sub setStatusp {
	$i_pc=0;   $i_mc=0;   $i_ti=0; $i_ec = 0;
	$i_titel = $ptitle[$ref_pages[$i_refcnt]];
    $i_pdesc = $pdescription[$ref_pages[$i_refcnt]];
	$i_image = $pimage[$ref_pages[$i_refcnt]];
	$i_link  = $ppagenr[$ref_pages[$i_refcnt]];
#	foreach $i (@extpagename) {
#		my $n = "pg_$i";
#		$pcount{$i} = 0;
#		$pvalue{$i} = $n[$i_itemcnt]];
#	}

}


sub clear_globals {
#	@$ph_price=();
#	@$ph_stafp1=();@$ph_stafp2=();@$ph_stafp3=();@$ph_stafp4=();
#
#	@idescription=();@ustsatz=();@idtext=();@izusatz=();@ergaenz1=();@ergaenz2=();
#	@ergaenz3=();@ergaenz4=();@istafm1=();@istafm2=();@istafm3=();@istafm4=();
#	@iliste1=();@iliste2=();@ptitle=();@pdescription=();@pimage=();@ppagenr=();@parent_pagenr=();
#	@page_items=();@ref_pages=();@itemid=();@ipagenr=();@ldescription=();@llistid=();
#   @pdescription = ();@template = (); @pimage = (); @ptitle = (); @picon = ();


	for my $n (@globalitemlistnames) { @$n =(); }
	for my $n (@globalpagelistnames) { @$n =(); }
			
	%PGIDS_PAGEINDEX=();%LIDS_DESC=();%PIDS_STAFM1=();%PIDS_STAFM2=();%PIDS_STAFM3=();%PIDS_STAFM4=();
	%PIDS_STAFP1=();%PIDS_STAFP2=();%PIDS_STAFP3=();%PIDS_STAFP4=();
	%PIDS_ERGAENZ1=();%PIDS_ERGAENZ2=();%PIDS_ERGAENZ3=();%PIDS_ERGAENZ4=();
	%PIDS_PRICE=();%PIDS_DESC=();%PIDS_LIST1=();%PIDS_LIST2=();
	%PIDS_ZUSATZTEXT=();%PIDS_USTSATZ=();%PIDS_SUBITEM=();%PID_ITEMSUBS=();

	@u_anrede =();@u_vorname =();@u_name =();@u_firma =();@u_ort =();@u_PLZ =();@u_strasse =();@u_email =();
	@u_tel =();@u_fax =();@u_LKZ =();@u_login =();%LOGINS=();@u_passwd  =();@u_rabatt =();@u_haendlerid =();
	@u_subcatid =();@u_kundennr =();@u_pfaktor =();@u_ctype=();

	@lines = (); ## eingelesenes Template

	# my predefine
	$i_dc=0; $i_pc=0; $i_ic=0;$i_dc2=0;  $i_ic2=0; $i_rc=0; $i_sc=0; $i_nc=0; $i_uc =0; $i_zu=0; $i_kb=0; 
	$i_ak=0; $i_an =0;  $i_fh=0; $i_fl=0;
	$i_l1=0; $i_l2=0; $i_rv=0; $i_lv=0;

	$i_product=0;$i_price=0;$i_ustsatz=0;$i_netto=0;$i_itid=0;$i_simage=0;$i_detail=0;$i_zusatz=0;
	
	$liste1values=0;$liste2values=0;@sitem_id=();$xarticle=0;$i_wk_pack=0;$i_wk_min=0;
	$i_itemcnt=0;$i_itemcntstart=0;
	
	$i_refcnt=0;$i_pc=0;$i_mc=0;$i_ti=0;$i_ec=0;
	$i_titel=0;$i_pdesc=0;$i_image=0;$i_link=0;

	$pg =0; ## Seitenindex

	## Formularfelder, konvertiert und unkonvertiert
	%FORM=();
	%RAWF=();
	# Flag ob wk schon gelesen
	undef $cart_prod_count;

	$gzone_selected = -1;
	$gzahlungsart_selected = -1;
	$gzahlungsart_index = -1;
	$g_currencyid = 0;
}


sub setStatusv {
## Flags für Darstellung der Varianten mit V-Identifieren
	$v_ak   = 0; ## Anzahlkaufen
	$v_pd   = 0; ## Produktbeschreibung
	$v_pr   = 0; ## Preis
	$v_an   = 0; ## Artikelnr
	foreach $i (@extsitemname) {
		$vcount{$i} = 0;
		$vvalue{$i} = $$i[$sitem_id[$v_itemcnt]];
#plog "cnt: $v_itemcnt  pageitems: $page_items[$v_itemcnt] value $vvalue{$i}\n";
	}
}

sub setStatusi {
	my $i;

	$i_dc=0;   $i_pc=0;   $i_ic=0;
	$i_dc2=0;  $i_ic2=0;  $i_rc=0; $i_sc=0;
	$i_nc=0;   $i_uc =0; $i_zu=0;
#	$i_e1=0; $i_e2=0;
	$i_ak=0;   $i_an =0;
#	$i_e3=0; $i_e4=0;
#	$i_sp1=0; $i_sp2=0; $i_sp3=0; $i_sp4=0;
#	$i_sm1=0; $i_sm2=0; $i_sm3=0; $i_sm4=0;
	$i_fh=0;  $i_fl=0;
	$i_l1=0; $i_l2=0;
	$i_rv=0; $i_lv=0;
	$i_product = $idescription[$page_items[$i_itemcnt]];
#	plog "+++++++  $i_product $page_items[$i_itemcnt] $i_itemcnt\n";

# bei begin_read_template und Ausgabe der Werte als Item
# wurden in der Liste @$ph_price u.a. leer Einträge erzeugt.
# __wkprodsum__ im Kundenkonto hat dann nicht funktioniert.	
	if (defined(@$ph_price[$page_items[$i_itemcnt]])) {
		$i_price = &fp(@$ph_price[$page_items[$i_itemcnt]]);
#		plog "+++++++  $i_price $page_items[$i_itemcnt] $i_itemcnt\n";
		if ($ustsatz[$page_items[$i_itemcnt]] == 1) {$i_ustsatz =  $g_val_add_tax[1];}
		elsif ($ustsatz[$page_items[$i_itemcnt]] == 2) {$i_ustsatz =  $g_val_add_tax[2];}
		else {$i_ustsatz = $g_val_add_tax[0];}
		$i_netto = &fpf(ptonum(@$ph_price[$page_items[$i_itemcnt]])/(1+$i_ustsatz/100));
		$i_itid = $itemid[$page_items[$i_itemcnt]];
		$i_simage = $iimage[$page_items[$i_itemcnt]];
		$i_detail = $idtext[$page_items[$i_itemcnt]];
		$i_zusatz = $izusatz[$page_items[$i_itemcnt]];
		$i_kdbestnr = $kdbestnr[$page_items[$i_itemcnt]];
	}
	
##  Ergaenz
    foreach my $in (@gidentname_ergaenz) {
		$in_value{$in} = $$in[$page_items[$i_itemcnt]];
		$in_count{$in} = 0;
    }
## Staffelmenge 
    foreach my $in (@gidentname_stafm) {
        my $inm = "i$in";
		$in_value{$in} = $$inm[$page_items[$i_itemcnt]];
		$in_count{$in} = 0;
    }
## Staffelpreis
    foreach my $in (@gidentname_stafp) {
        if (length('!STAFFPROZENT1!')) {
            $in_value{$in} = $$in[$page_items[$i_itemcnt]] . ' %';
        } else {
            $in_value{$in} = &fp($$in[$page_items[$i_itemcnt]]);
        }
        
		$in_count{$in} = 0;
    }

	$liste1values = $LIDS_DESC{$iliste1[$page_items[$i_itemcnt]]};
	$liste2values = $LIDS_DESC{$iliste2[$page_items[$i_itemcnt]]};
	@sitem_id=();
	foreach my $i (@{$PID_ITEMSUBS{$i_itid}}) {
			push(@sitem_id,$i);
	}
	
## Zähler für Darstellung der Varianten mit V-Identifieren
	$v_itemcnt =0;
	setStatusv();

    $xarticle=$i_itid; $xarticle=~ s/-//g;

	foreach $i (keys(%sspcount)) {
#			print LOG "xxxxx:$i|$sspcount{$i}\n";
			$sspcount{$i} = 0;
	}
	foreach $i (@extitemname) {
		$icount{$i} = 0;
		$ivalue{$i} = $$i[$page_items[$i_itemcnt]];
	}
	foreach $i (@extitemexname) { ##subkatalog
		$icount{$i} = 0;
		$ivalue{$i} = $$i[$page_items[$i_itemcnt]];
	}

# packs und mindestmenge
	$i_wk_pack =0;
	$i_wk_min  =0;
	foreach my $ex (@extitemname) {
		if ($ex eq "WKPACK") {$i_wk_pack = extr($ivalue{$ex});}
		if ($ex eq "WKMIN")  {$i_wk_min = extr($ivalue{$ex});}
	}
	foreach my $ex (@extitemexname) { ## subkatalog Items
		if ($ex eq "WKPACK") {$i_wk_pack = extr($ivalue{$ex});}
		if ($ex eq "WKMIN")  {$i_wk_min = extr($ivalue{$ex});}
	}
	$anzkaufen_default = 1;
	if (!$i_wk_pack) {$i_wk_pack = 1;}
	else {$anzkaufen_default = $i_wk_pack; }
	if (!$i_wk_min) {$i_wk_min  =1;}
	else {$anzkaufen_default = $i_wk_min; }
}


sub pageItems {
		   $_ = $_[0];
		   my $pagetype = $_[1];
		   my $verzseite = $_[2]; ## es handelt sich um eine Verzeichnisseite
#		   print "\nXXXXX: $i_itemcnt\n"; 

#Ausführung von Makros an den Anfang, damit Identifier verwendet werden können
		   domacro($i_itemcnt,$#page_items,$v_itemcnt,$#sitem_id,1);

		   if (/$ph_listvar/o) { if ($i_lv) {++$i_itemcnt; setStatusi();} ++$i_lv;
#  Variante nicht anzeigen wenn Preis leer
	 			if (($#sitem_id >= 0) && ($i_itemcnt <= $#page_items) && (length($i_price)) ) {
					my $k=0;
					my $text = "<form name=\"Alv$xarticle\" action=\"\"><select name=\"variant\">";
					if (!LB_FIRSTENTRYTEXT!) {$text .= "<option selected>" . lang::get("TEXT125"). "</option>\n";}
					foreach my $i (@sitem_id) {
					   my $p = &fp(@$ph_price[$i]);
					   $text = $text . " <option value=\"$itemid[$i]\">$idescription[$i] $p\n"; }
					$text = $text . "</select></form>\n";	
					$_ =~ s/$ph_listvar/$text/;
				} else {
					$_ =~ s/$ph_listvar//;
				}
		   }
		   if (/$ph_radiovar/o) { if ($i_rv) {++$i_itemcnt; setStatusi();} ++$i_rv;
#  Variante nicht anzeigen wenn Preis leer
				if (($#sitem_id >= 0) && ($i_itemcnt <= $#page_items) && (length($i_price)) ) {
					my $k=0;
					my $text = "<form name=\"Arv$xarticle\" action=\"\">";
					foreach my $i (@sitem_id) {
					   my $p = &fp(@$ph_price[$i]);
					   my $linetext;
					   if (defined &Callback::set_simpleradio_text) {
						    $linetext = &Callback::set_simpleradio_text($itemid[$i],$idescription[$i],$p);
					   } else {
							$linetext = "$idescription[$i] $p<br>";
					   } 
					   $text = $text . "<input type=\"radio\" name=\"variant\" value=\"$itemid[$i]\"$tagend>$linetext\n"; }
					$text = $text . "</form>\n";	
 					$_ =~ s/$ph_radiovar/$text/;
				} else {
					$_ =~ s/$ph_radiovar//;
				}
		   }
		   if (/$ph_anzkaufen/o) { if ($i_ak) {++$i_itemcnt; setStatusi();} ++$i_ak;
				if (($i_itemcnt <= $#page_items) && length($i_price)) {
					if ($pagetype > 0) {
					  if ($#sitem_id >= 0 ) {
						$_ =~ s/$ph_anzkaufen//;
					  } else { 
	  				    my $size = 4;
					    if ($pagetype == 11) {$size = 6; $anzkaufen_default = "";}

						my $text= "<input name=\"a__$i_itid\" value=\"$anzkaufen_default\" size=\"$size\"$tagend>";
						$_ =~ s/$ph_anzkaufen/$text/;
					  }
				   } else {
 					  my $repl = "action=\"javascript:void(0)\" OnSubmit='inwk(\"$pgidurl!$subpage\",$key,\"$i_itid\",$i_itemcntstart,$i_wk_pack,$i_wk_min);return  false;'";
					  my $text= "<form $repl name=\"Anz$xarticle\"><input name=\"A$xarticle\" value=\"$anzkaufen_default\" size=\"4\"$tagend></form>"; 
					  $_ =~ s/$ph_anzkaufen/$text/;
				   }
				} else { $_ =~ s/$ph_anzkaufen//; }
		   }
   		   if (/$ph_wkcheck/o) { if ($i_ak) {++$i_itemcnt; setStatusi();} ++$i_ak;
				if (($i_itemcnt <= $#page_items) && length($i_price)) {
					my $text = "<input name=\"a__$i_itid\" type=\"checkbox\" value=\"1\"$tagend>";				
					$_ =~ s/$ph_wkcheck/$text/;
				} else { $_ =~ s/$ph_wkcheck//; }
		   }
 		   ##- Varianten --------------------------------
		   my $match = 1; # solange V-Identifier gefunden werden
		   while (/__v/ && $match) {
				($_,$match) = work_variants($_);
		   }

#--- Listboxen
  		   if (/$ph_list1/o) { if ($i_l1) {++$i_itemcnt;setStatusi();} ++$i_l1;
 			  my $text;
		      if ($i_itemcnt <= $#page_items) {
				$text = create_listbox(1,$liste1values,$xarticle,$pagetype,0);
			  }
			  $_ =~ s/$ph_list1/$text/;
		   }
  		   if (/$ph_list2/o) { if ($i_l2) {++$i_itemcnt;setStatusi();} ++$i_l2;
 			  my $text;
		      if ($i_itemcnt <= $#page_items) {
				$text = create_listbox(2,$liste2values,$xarticle,$pagetype,0);
			  }
			  $_ =~ s/$ph_list2/$text/;
		   }

#------------------------------------------------------------------------------------------------------
		   if (/$ph_id/o) { if ($i_ic) {++$i_itemcnt; setStatusi();} ++$i_ic;
  					my $itid = $i_itid;
					if ($pagetype == 1)  {
 					    $_ =~ s|$ph_id|&lang::systemtext("!LWK_FORM!")|e;
					} else {
						## Bestellen nur, wenn Preis vorhanden
						if (($i_itemcnt <= $#page_items) && length($i_price)) {
						  $_ =~ s|$ph_id|&lang::systemtext("!LWARENKORB!")|e;
						} else {
    					  $_ =~ s/$ph_id//;
						}
					}
		   }
		   if (/$ph_id2/o) {
					if ($i_ic2) {++$i_itemcnt; setStatusi();} ++$i_ic2;
					if (($i_itemcnt <= $#page_items) && length($i_price)) {
						my $repl = "$script_home/!IBOSHOP!?placecart$CLD$key$CLD$i_itid";
					    $_ =~ s|(http://)?$ph_id2|$repl|;
					} else { $_ =~ s/$ph_id2//;	}
		   }
		   if (/__$ph_price\__/o) {
#					plog "$i_itemcnt $i_rc\n";
					if ($i_rc) {++$i_itemcnt; setStatusi();} ++$i_rc;
#					plog "xxxx:|$$ph_price[$page_items[$i_itemcnt]]|\n";
					my $hideprice =0;
#					if (($pagetype != 1) && ($#sitem_id >=0)) {
#						$hideprice =1;
#					}							
					if (($i_itemcnt <= $#page_items) &&
# Orginaleingabe für Preis
					 length(@$ph_price[$page_items[$i_itemcnt]]) &&
# Bei Varianten kein Preis
					 (!$hideprice)) { $_ =~ s/__$ph_price\__/$i_price/;
					} else { $_ =~ s/__$ph_price\__//; }
		   }
		   if (/$ph_netto/o) {
					if ($i_nc) {++$i_itemcnt; setStatusi();} ++$i_nc;
					if ($i_itemcnt <= $#page_items) {
    				 $_ =~ s/$ph_netto/$i_netto/;
					} else { $_ =~ s/$ph_netto//;}
		    }
		    if (/__$ph_ustsatz\__/o) { ## Steuersatz pro Produkt
					if ($i_uc) {++$i_itemcnt; setStatusi();} ++$i_uc;
					if ($i_uc <= $#page_items) {
					  my $ust = sprintf("%.1f%%",$i_ustsatz);
					  $ust =~ s/\./$DLIM/; ## Punkt ersetzen
					  $_ =~ s/__$ph_ustsatz\__/$ust/;
					} else { $_ =~ s/__$ph_ustsatz\__//;}
		    }
			my $simage = $ph_simage;
			my $image = $ph_image;
		   	if ($verzseite) {$image = "__x_x__"; } # dummy
		   	# Auf Verzeichnisseiten ist __image__  hier nicht gültig
			if (/$simage/o || /$image/o) {
				if ($i_sc) {++$i_itemcnt; setStatusi();} ++$i_sc;
				if ( ($i_itemcnt <= $#page_items) && (length($i_simage) > 3) ) {
				    my $imgtxt;
				    my $produkt = $i_product;
				    $produkt =~ s/["<>]//g;
				    if ($i_detail < 0) {	
						$imgtxt="<img border=\"0\" src=\"$catalog_abs/$i_simage\" alt=\"" . qat($produkt) . "\" title=\"" . qat($produkt) . "\" $tagend>";
				    } else {
		  				my $itid = $i_itid;
						$imgtxt="<a href=\"$script_home/!IBOSHOP!?showd$pgid!$subpage$CLD$key$CLD$itid\" title=\"Details: $produkt\"><img border=\"0\" src=\"$catalog_abs/$i_simage\" alt=\"" . qat($produkt) . "\" title=\"" . qat($produkt) . "\" $tagend></a>";
					}
					$_ =~ s/$simage/$imgtxt/; $_ =~ s/$image/$imgtxt/;
				} else {
    					$_ =~ s/$simage//; $_ =~ s/$image//;
				}
		   }
		   if (/$ph_artnr/o) {
					if ($i_an) {++$i_itemcnt; setStatusi();} ++$i_an;
					if ($i_itemcnt <= $#page_items) {
					    $_ =~ s/$ph_artnr/$i_itid/;
					} else {$_ =~ s/$ph_artnr//;}
		   }
		   if (/$ph_product/o) {
					if ($i_pc) {++$i_itemcnt; setStatusi();} ++$i_pc;
					if ($i_itemcnt <= $#page_items) {
					    $_ =~ s/$ph_product/$i_product/;
					} else {$_ =~ s/$ph_product//;}
		   }
		   if (/$ph_detail/o) {
					if ($i_dc) {++$i_itemcnt; setStatusi();} ++$i_dc;
					if (($i_itemcnt <= $#page_items) && $i_detail >= 0 ) {
	  					my $itid = $i_itid;
					    $_ =~ s|$ph_detail|&lang::systemtext("!LDETAIL!")|e;
					} else {$_ =~ s/$ph_detail//;}
		   }
		   if (/$ph_detail2/o) {
					if ($i_dc2)  {++$i_itemcnt; setStatusi();} ++$i_dc2;
					if (($i_itemcnt <= $#page_items) && $i_detail >= 0 ) {
						my $dlink = "$script_home/!IBOSHOP!?showd$pgid!$subpage$CLD$key$CLD$i_itid";
					    $_ =~ s|(http://)?$ph_detail2|$dlink|;
					} else {$_ =~ s/$ph_detail2//;}
		   }
		   if (/$ph_zusatz/o) {
					if ($i_zu)  {++$i_itemcnt; setStatusi();} ++$i_zu;
					if ($i_itemcnt <= $#page_items)  {
						$_ =~ s/$ph_zusatz/$i_zusatz/;
					} else {$_ =~ s/$ph_zusatz//;}
		   }
		   
		   if (/$ph_kdbestnr/o) {
					if ($i_kb)  {++$i_itemcnt; setStatusi();} ++$i_kb;
					if ($i_itemcnt <= $#page_items)  {
						$_ =~ s/$ph_kdbestnr/$i_kdbestnr/;
					} else {$_ =~ s/$ph_kdbestnr//;}
		   }

		   foreach my $in (@gidentname_ergaenz) {
				if (/__$in\__/) {
						if ($in_count{$in})  {++$i_itemcnt; setStatusi();} ++$in_count{$in};
						if ($i_itemcnt <= $#page_items)  {
							$_ =~ s/__$in\__/$in_value{$in}/;
						} else {$_ =~ s/__$in\__//;}
				}
		   }
		   foreach my $in (@gidentname_stafm) {
				if (/__$in\__/) {
						if ($in_count{$in})  {++$i_itemcnt; setStatusi();} ++$in_count{$in};
						if (($i_itemcnt <= $#page_items) && extr($in_value{$in}) ) {
							$_ =~ s/__$in\__/$in_value{$in}/;
						} else {$_ =~ s/__$in\__//;}
				}
		   }
		   my $n = 0;
		   foreach my $in (@gidentname_stafp) {
				my $inm = $gidentname_stafm[$n];
				if (/__$in\__/) {
						if ($in_count{$in})  {++$i_itemcnt; setStatusi();} ++$in_count{$in};
						if (($i_itemcnt <= $#page_items) && extr($in_value{$inm}) ) {
							$_ =~ s/__$in\__/$in_value{$in}/;
						} else {$_ =~ s/__$in\__//;}
				}
				++$n;
		   }

		   if (/$ph_favhinzu/o) { if ($i_fh) {++$i_itemcnt; setStatusi();} ++$i_fh;
  					my $itid = $i_itid;
					if ($i_itemcnt <= $#page_items) {
					  $_ =~ s|$ph_favhinzu|&lang::systemtext("!LFAVHINZU!")|e;
					} else {
    				  $_ =~ s/$ph_favhinzu//;
					}
		   }
		   if (/$ph_favloesch/o) { if ($i_fl) {++$i_itemcnt; setStatusi();} ++$i_fl;
  					my $itid = $i_itid;
					if ($i_itemcnt <= $#page_items) {
    				  $_ =~ s|$ph_favloesch|&lang::systemtext("!LFAVLOESCH!")|e;
					  					} else {
    				  $_ =~ s|$ph_favloesch||;
					}
		   }
			

#--- Artikelfelder
		   foreach my $i (@extitemname) {
			   if (/__$i\__/) {
#						plog "xxxx: @extitemname $i $ivalue{$i} $_ \n";
						if ($icount{$i})  {++$i_itemcnt; setStatusi();}
						++$icount{$i};
						if ($i_itemcnt <= $#page_items)  {
							$_ =~ s/__$i\__/$ivalue{$i}/;
						} else {$_ =~ s/__$i\__//;}
			   }
		   }
#--- Subkatalog Artikelfelder
#		   plog "$_\nxxxx: @extitemexname\n";
		   foreach my $i (@extitemexname) {
			   if (/__$i\__/) {
#						plog "xxxx:$i_itemcnt $#page_items $i $ivalue{$i} $icount{$i}\n";
						if ($icount{$i})  {++$i_itemcnt; setStatusi();}
						++$icount{$i};
						if ($i_itemcnt <= $#page_items)  {
							$_ =~ s/__$i\__/$ivalue{$i}/;
						} else {$_ =~ s/__$i\__//;}
			   }
		   }

		   return $_
}
# 
sub extr { my $a = $_[0]; $a =~ s/\D*(\d*).*/$1/; ## Text entfernen
	return $1;}

## createShopPage ###########################################################
sub createShopPage {
	my $tmplfile = $_[0];
	my $suchen  = $_[1];
	my $buffername = $_[2]; ## falls Ausgabe in Buffer erfolgen soll
	my $mailtempl = $_[3];  ## Sonderbehandlung für Mails
    my $suggested_text = $_[4]; ##Wortvorschlag für die Suche
    
    #Quoten damit es für die inwk URL nicht zu einem js Syntaxfehler kommt
   	$pgidurl = $pgid;
	$pgidurl =~ s/"/\\"/g; 
	$pgidurl =~ s/\&quot;/\\"/g;
    
    local @lines;
	if ($subpage) {$prod  = $subpage;} ## für loopitem in read_templ (nach Ausruf aus WK)

	if (defined &Callback::override_template) {
        my $newfilename = &Callback::override_template($tmplfile);
        if ($newfilename) {
            $tmplfile = $newfilename;
        }
    }
    
    my $pagetype = read_templ($tmplfile,$#page_items);
#	plog "Page_items: $#page_items \n";
	
	pheader() if (!length($buffername));

	if (!$subpage) {$subpage = int($prod);}
	$i_itemcntstart=$subpage; ## new
	$i_itemcnt=$subpage;	   ## new

	setStatusi();

	foreach my $ln (@lines) {
  	   $_ = $ln;
  	   ## Bei Mails auch base und Js einfügen
  	   if (/head>/io) {$_ = standardheader($_,0,$tmplfile) if ((!length($buffername)) || $mailtempl);}
	   if (defined &ShopControl::printateob) {
	  	   if (/\/body>/io) {$_ = shop_control($_) if ((!length($buffername)) || $mailtempl);}
 	   }
 	   if (/__/o)  {
# 		   plog "LINE $ln\n";
 		   if (/$ph_ppage/o) {  my $text;
#				  if (length($pdescription[$pg]) > 1) {$text = $pdescription[$pg];}
#				  else {$text = $ptitle[$pg]};
				  $text = $pdescription[$pg];
				  $_ =~ s/$ph_ppage/$text/;
		   }
   		   if (/$ph_ptitel/o) {
				  $_ =~ s/$ph_ptitel/$ptitle[$pg]/; }
		   foreach $extpg (@extpagename) {  ## benutzedef. Felder dieser Seite
				if (/__p$extpg__/) {
					my $n = "pg_$extpg";
					my $ident = "__p$extpg\__";
					$_ =~ s/$ident/$$n[$pg]/;
				}
		   }
		   if (/$ph_pimage/o) {
 				if  (length($pimage[$pg]) > 3) {
 				  my $txt = "<img src=\"$catalog_abs\/$pimage[$pg]\" alt=\"". qat($ptitle[$pg]) . "\" $tagend>";
 				  $_ =~ s/$ph_pimage/$txt/;} else {$_ =~ s/$ph_pimage//;}
		   }
           if ($suggested_text){ ## Wenn Text vorhanden (Parameter übergeben wurde) ersetzen des Identifiers
                my $tmp =  lang::get("TEXT230"); ## Es wurde nicht gefunden ...
                my $stext = qq|$tmp $suggested_text|;
                if (/$ph_suchvorschlag/o){
                    $_ =~ s/$ph_suchvorschlag/$stext/;
                }
           }
           else
           {
                 if (/$ph_suchvorschlag/o){ ## Ansonsten ersetzen des Identifiers durch "", wenn dieser in der Vorlage vorhanden ist.
                    $_ =~ s/$ph_suchvorschlag//;
                }
           }

		   if (/__$ph_ws(\d*)(\.(\d*))?__/o) {
			   $g_weitereseiten = weitereseiten($_,$1,$3);

			   $_ =~ s/__$ph_ws(\d*)(\.\d*)?__/$g_weitereseiten/;
 			}
            
            # Auswahlmöglichkeit für Anzahl Artikel pro Seite
            if (/__$ph_itemsperpage(\(([^\)]+)\))?__/o) {
                my $cmd = 'select'; # || links
                my $mode = 'items'; # || rows
                if ($1) {
                    my @params = split(/,/, $2);
                    if (scalar(@params) >= 1) {
                        $cmd = $params[0];
                    }
                    if (scalar(@params) >= 2) {
                        $mode = $params[1];
                    }
                }
                
                # Zur Darstellung der Auswahlmöglichkeit müssen in der project.ini mindestens 2 gültige Optionen angegeben sein.
                if (scalar(keys(%g_itemsperpage_selectable)) >= 2) {
                    # Aktuelle Auswahl mit Default-Wert vorbelegen (ist 0 (=alle anzeigen) falls nicht explizit in project.ini angegeben)
                    my $ipp = $g_itemsperpage_default;
                    
                    # "Artikel pro Seite" im Warenkorb gespeichert?
                    # Dann Default-Wert damit überschreiben
                    my ($t, $dummy) = split(/,/, cart_read_var("_ipp"));
                    if (length($t)) {
                        $t = int($t);
                        # Nur verwenden, wenn es ein gültiger Wert ist
                        if ($g_itemsperpage_selectable{$t}) {
                            $ipp = $t;
                        }
                    }
                    
                    ## Nur ausgeben, falls gewünschte Einstellung gültig ist
                    if ($g_itemsperpage_selectable{$ipp}) {
                        my $out = qq|<div class="itemsperpage_container">|;
                        $out .= qq|<div class="itemsperpage_label">lang::get("TEXT260")</div>|;
                        
                        if ($cmd eq 'links') {
                            $out .= qq|<div class="itemsperpage_links">|;
                            foreach my $option (sort {$a <=> $b} keys(%g_itemsperpage_selectable)) {
                                if ($option == $ipp) {
                                    $out .= qq|<a href="javascript:void(0)" class="itemsperpage_links_link_selected">$option</a>|;
                                } else {
                                    $out .= qq|<a href="http://__xxpath__?show__xxpgid__,__xxsession__,,,itemsperpage=$option&amp;mode=$mode" class="itemsperpage_links_link">$option</a>|;
                                }
                            }
                            $out .= qq|</div>|;
                        } else { # per Default
                            $out .= qq|<div class="itemsperpage_select">|;
                            $out .= qq|<form method="post" id="itemsperpage" action="http://__xxpath__?show__xxpgid__,__xxsession__">|;
                            $out .= qq|<input type="hidden" name="mode" value="$mode">|;
                            $out .= qq|<select name="itemsperpage" onchange="document.getElementById('itemsperpage').submit();">|;
                            foreach my $option (sort {$a <=> $b} keys(%g_itemsperpage_selectable)) {
                                $out .= qq|<option value="$option" |.($option == $ipp ? 'selected="selected"' : '').qq|>$option</option>|;
                            }
                            $out .= qq|</select><noscript><input type="submit" value="lang::get("TEXT261")"></noscript></form></div>|;
                        }
                        
                        $out .= qq|</div>|;
                        $_ =~ s/__$ph_itemsperpage(\(([^\)]+)\))?__/$out/;
                    }
                }
            }
            
			if ((/__catalog__/o) && ($called_by_cgi)) {
					$ebenerc_text="";
					if (($pgid > 9) && ($pgid < 1200000000)) {
#						plog "kkk1:$pgid $pg\n";
						ebenerec(0,$pg,"",findlevel($pg)-1);
					} else {
#						plog "kkk2:$pgid $pg\n";
						ebene0_ebenerec();

					}	
					$_ =~ s/__catalog__/$ebenerc_text/;
		   }
		   if ((/$ph_tab/o) && ($called_by_cgi)) {
				if ((!$tabcnt) || ($tabcnt <= $#page_tabs)) {
					my $tmp = printtab($tabcnt);
					$_ =~ s/$ph_tab/$tmp/;
					++$tabcnt;
				} else {$_ =~ s/$ph_tab//;}
		   }
		   $_ = pageItems($_,$pagetype);
		   $_ = standardids($_);
		   
		   my $myprod =$args[2]; ## produkt id aus URL
		   $myprod = qrawf($myprod); ## make secure

	   	   $_ =~ s|(http://)?$ph_xformcart|!XXPATH!?placecart$pgid!$subpage,$key,$myprod|ogi;
	    }

		if (length($buffername)) { ## für embedded Templates
			push(@$buffername,$_);
		} else {
			print !IBOSTATIC_MAKE_STATIC!;
		}
   }
}

sub weitereseiten {
	my $line = $_[0];
	my $count = $_[1]; ## Anzahl Links auf Seiten
	my $iVisibleItems = $_[2] || 5; ## n Einträge vor und nach dem aktuellen anzeigen 
	
    my $suchen = 0; ## Flag für Aufruf der Funktion printws()
    if ($main::pgid =~ /^search/) {
        $suchen = 1;
    }    
    
	if (!length($g_weitereseiten)) { ## neu erstellen 
		my $pages; 
		my $ipp;

		# $items_per_page		loopitem-Wert
		# $i_itemcnt			Index des letzten ausgegebenen Artikels
		# $i_itemcntstart		Startindex
		# $ipp					Artikel pro Seite
		# $#page_items			Anzahl aller Artikel, die auf akt. Seite dargestellt werden müssen
		
		if (!$items_per_page) { ## loopitem nicht begrenzt, aber __weitereseiten__ gefunden
#			$ipp = $#page_items + 1;  ## TODO: ungeklärt, ob die Zeile unten einen Fehler hat
			$ipp = $i_itemcnt - $i_itemcntstart + 1;
		} else { ## loopitem begrenzt und __weitereseiten__ gefunden
			$ipp = $items_per_page;
		}
		
		if ($count) { ## __weitereseitenX__
			$ipp = $count;
		}


		$pages = int( ($#page_items+1) / $ipp );

#		plog "D,$ipp,$items_per_page,$i_itemcnt,$i_itemcntstart,$count,Seiten: $pages\n";	
		
		## Rundungsfehler korrigieren ?!
		if (($#page_items+1)/$ipp - $pages) {
			++$pages;
		}
		
		## Wenn nur eine Seite vorhanden ist: nichts anzeigen
		if ($pages > 1) {
			## Aktuelle Seite
			my $iCurPage = int($i_itemcntstart / $ipp) + 1;
			
			## Festlegen, welche Seiten angezeigt werden sollen
			my %showpages;
			$showpages{1} = 1;				## Erste 
			$showpages{$pages} = $pages;	## Letzte
			
			$showpages{$iCurPage} = $iCurPage;
			for (my $i = 1; $i <= $iVisibleItems; $i++) {
				$showpages{$iCurPage-$i} = $iCurPage-$i;
				$showpages{$iCurPage+$i} = $iCurPage+$i;
			}
			
			for (my $iCur = 1; $iCur <= $pages; $iCur++) {
				if (defined $showpages{$iCur}) {
					my $startitem= ($ipp * ($iCur-1));
					
					my $style = "ws_inactive";
					if ($iCur == $iCurPage) {
						$style = "ws_active";
					}
					
					if ($startitem == $i_itemcntstart) {
						$prev = $startitem - $ipp;
						$next = $startitem + $ipp;
					}
					
					## Punkte am Ende
					if (($iCur == $pages) && ($pages > 1) && !defined $showpages{$pages-1}) {
						$a .= qq|<span class="ws_dots">... </span>|;
					}
					
					$a .= printws($suchen, $iCur, $startitem, $style);
					
					## Punkte am Anfang
					if (($iCur == 1) && ($pages > 1) && !defined $showpages{2}) {
						$a .= qq|<span class="ws_dots">... </span>|;
					}
				}
			}

			## Vor und zurück Texte aus Sprachdatei lesen
			my $txtprev = lang::get("TEXT203");
			my $txtnext = lang::get("TEXT204");
			
			if ($prev >= 0) {
				$a = printws($suchen,"<span class=\"ws_navi\">$txtprev</span>",$prev) . $a;
			}
			
			if (($next-1) < $#page_items) {
				$a .= printws($suchen,"<span class=\"ws_navi\">$txtnext</span>",$next);
			}
			$g_weitereseiten = qq|<span class="weitereseiten"><span class="ws_brackets">[</span> $a <span class="ws_brackets">]</span></span>|;
		} else {
		    $g_weitereseiten ="";
		}
	}
	return $g_weitereseiten;
}

# $_[0] = suchen
# $_[1] = text
# $_[2] = startitem
# $_[3] = CSS-Klasse
sub printws {
    my $nCurASNLevel = int($FORM{asnlevel});
    if ($_[0]) {
		my $tsube =  qrawf($RAWF{'suchbegriff'});
		my $sukat =  qform($FORM{'suchkategorie'});
		my $suvon =  qform($FORM{'suchvon'});
		my $subis =  qform($FORM{'suchbis'});
		my $suort =  qform($FORM{'suchort'});
		my $itemcats = int($FORM{'itemcats_flag'});
		if ($itemcats){ $itemcats = "&amp;itemcats_flag=$itemcats";}
		return "<a class=\"$_[3]\" href=\"$xxpath?search$tsube:$sukat:$suvon:$subis$CLD$key$CLD$_[2]$CLD$CLD"."suchort=$suort&amp;asnlevel=$nCurASNLevel$itemcats\">$_[1]</a> ";
	} else {
		return "<a class=\"$_[3]\" href=\"$xxpath?show$pgid$CLD$key$CLD$_[2]\">$_[1]</a> ";
	}
}

## createIndexPage ###########################################################
sub createIndexPage {
	my $tmplfile = $_[0];
	my $items_in_page = $_[1]; ## Artikel vorhanden
	my $buffername = $_[2]; ## falls Ausgabe in Buffer erfolgen soll
	my $mailtempl = $_[3]; ## Sonderbehandlung für Mails
    my $suggested_text = $_[4]; ## Für Wortvorschläge von Google

	local @lines;

#	plog "subpage $subpage prod $prod\n";

	if ($subpage) {$prod = $subpage;} ## für loopitem in read_templ (nach Ausruf aus WK)

#	plog "Page_items: $#page_items \n";

	if (defined &Callback::override_template) {
        my $newfilename = &Callback::override_template($tmplfile);
        if ($newfilename) {
            $tmplfile = $newfilename;
        }
    }
    
    my $pagetype = read_templ($tmplfile,$#page_items);
#	plog "Page_items: $#page_items $pagetype\n";
	
	pheader() if (!length($buffername));

	$i_refcnt=0;
	$i_itemcnt=0;
	$tabcnt = 0;

	if (!$subpage) {$subpage = int($prod);}
	$i_itemcntstart=$subpage; ## new
	$i_itemcnt=$subpage;	  ## new

	if ($items_in_page || $g_user_count) {setStatusi();}
	setStatusp();
    
    my $nNextASNLevel = int($FORM{asnlevel}) + 1;
	my $tsube =  qrawf($RAWF{'suchbegriff'});
	my $sukat =  qform($FORM{'suchkategorie'});
	my $suvon =  qform($FORM{'suchvon'});
	my $subis =  qform($FORM{'suchbis'});
	my $suort =  qform($FORM{'suchort'});

	foreach my $ln (@lines) {

		$_ = $ln;
		## für Mails auch JS und base-tag
   	    if (/HEAD>/i) {$_ = standardheader($_,0,$tmplfile) if ((!length($buffername)) || $mailtempl);}
 	    if (defined &ShopControl::printateob) {
	  	   if (/\/body>/io) {$_ = shop_control($_) if ((!length($buffername)) || $mailtempl);}
 	    }
		if (/__/) {
		   if (/$ph_ppage/o) { my $text;
#				  if (length($pdescription[$pg]) > 1) {$text = $pdescription[$pg];}
#				  else {$text = $ptitle[$pg]};
				  $text = $pdescription[$pg];
				  $_ =~ s/$ph_ppage/$text/;
		   }
           
           ## Wenn google Vorschläge übernommen wurden
           if ($suggested_text){ ## Wenn Text vorhanden (Parameter übergeben wurde) ersetzen des Identifiers
                my $tmp =  lang::get("TEXT230");
                my $stext = qq|$tmp $suggested_text|;
                if (/$ph_suchvorschlag/o){
                    $_ =~ s/$ph_suchvorschlag/$stext/;
                }
           }
           else
           {
                 if (/$ph_suchvorschlag/o){ ## Ansonsten ersetzen des Identifiers durch "", wenn dieser in der Vorlage vorhanden ist.
                    $_ =~ s/$ph_suchvorschlag//;
                }
           }
           #####
   		   if (/$ph_ptitel/o) {
				  my $txt = "$ptitle[$pg]";
  				  $_ =~ s/$ph_ptitel/$txt/;
  		   }
		   if (/$ph_pimage/o) {
 				if  (length($pimage[$pg]) > 3) {
 				  my $txt = "<img src=\"$catalog_abs\/$pimage[$pg]\" alt=\"" . qat($ptitle[$pg]) . "\"$tagend>";
				  $_ =~ s/$ph_pimage/$txt/;} else {$_ =~ s/$ph_pimage//;}
		   }
		   foreach $extpg (@extpagename) {  ## benutzedef. Felder dieser Seite
				if (/__p$extpg__/) {
					my $n = "pg_$extpg";
					my $ident = "__p$extpg\__";
					$_ =~ s/$ident/$$n[$pg]/;
				}
		   }
		   if (/$ph_image/) {
				if ($i_mc) {++$i_refcnt; setStatusp();} ++$i_mc;
				if (($i_refcnt <= $#ref_pages) && (length($i_image) > 3)) {
                    my $res = $asn_result{$ref_pages[$i_refcnt]};
                    my $imgtext;
                    if ($res) {
                        my $file = "$script_home/!IBOSHOP!?search$tsube:$sukat:$suvon:$subis$CLD$key$CLD$CLD$CLD\suchort=$i_link&amp;asnlevel=$nNextASNLevel"; 
                        $imgtxt="<a href =\"$file\"><img border=\"0\" src=\"$catalog_abs/$i_image\" alt=\"" . qat($i_titel) . "\"$tagend></a>";
                    } else {
                        my $file = "$script_home/!IBOSHOP!?show$i_link$CLD$key"; 
                        $imgtxt="<a href =\"$file\"><img border=\"0\" src=\"$catalog_abs/$i_image\" alt=\"" . qat($i_titel) . "\"$tagend></a>";
                    }
					$_ =~ s/$ph_image/$imgtxt/;
				}			 
			}
			if (/$ph_reference/) { ## seite
				if ($i_ec) {++$i_refcnt; setStatusp();} ++$i_ec;
				if ($i_refcnt <= $#ref_pages) {
                    my $linktxt;
					if ($i_ti) {
                        $linktxt="$i_pdesc";
                    } else {
                        my $res = $asn_result{$ref_pages[$i_refcnt]};
                        my $file;
                        if ($res) {
                       		my $temp = qrawf($RAWF{'suchbegriff'});
                            $file = "$script_home/!IBOSHOP!?search$tsube:$sukat:$suvon:$subisCLD$key$CLD$CLD$CLD\suchort=$i_link&amp;asnlevel=$nNextASNLevel"; 
                        } else {
                            $file = "$script_home/!IBOSHOP!?show$i_link$CLD$key"; 
                        }
                        $linktxt="<a href=\"$file\">$i_pdesc</a>";
                    }
	 			    $_ =~ s/$ph_reference/$linktxt/;
				}
			}
		   if (/$ph_titel/) {
				if ($i_ti) {++$i_refcnt; setStatusp();} ++$i_ti;
				if ($i_refcnt <= $#ref_pages) {
					my $txt;
                    my $res = $asn_result{$ref_pages[$i_refcnt]};
					if ($res) {
						my $temp = qrawf($RAWF{'suchbegriff'});
                        my $file = "$script_home/!IBOSHOP!?search$tsube:$sukat:$suvon:$subis$CLD$key$CLD$CLD$CLD\suchort=$i_link&amp;asnlevel=$nNextASNLevel"; 
						$txt="<div class=\"asn_resultline\"><a class=\"asn_link\" href=\"$file\">$res</a></div>";
					} else {
						my $file = "$script_home/!IBOSHOP!?show$i_link$CLD$key"; 
						$txt="<a href=\"$file\">$i_titel</a>";
					}   	
					$_ =~ s/$ph_titel/$txt/;
				}
		   }
 		   if ((/__catalog__/) &&  ($called_by_cgi)) {
				$ebenerc_text="";
#				plog "----------- $pgid. $pg\n";
				if (($pgid > 9) && ($pgid < 1200000000)) { 
					# eine Ebene tiefer darstellen
					ebenerec(0,$ref_pages[0],"",findlevel($pg),1);
				} else {
					ebene0_ebenerec();}	
				$_ =~ s/__catalog__/$ebenerc_text/;
		   }
		   if ((/$ph_tab/o) && ($called_by_cgi)) {
				if ((!$tabcnt) || ($tabcnt <= $#page_tabs)) {
					my $tmp = printtab($tabcnt);
					$_ =~ s/$ph_tab/$tmp/;
					++$tabcnt;
				} else {$_ =~ s/$ph_tab//;}
		   }
		   if (/__$ph_ws(\d*)(\.(\d*))?__/o) {
			   $g_weitereseiten = weitereseiten($_,$1,$3);
			   $_ =~ s/__$ph_ws(\d*)(\.\d*)?__/$g_weitereseiten/;
 		   }


		   if ($items_in_page || $g_user_count) {$_ = pageItems($_,$pagetype,1);}
		   else {domacro(0,-1);}

	   	   $_ =~ s|(http://)?$ph_xformcart|!XXPATH!?placecart$pgid!$subpage,$key|ogi;
   		   $_ = standardids($_);
		   $_ =~ s/__(\w|:)+__//g; ## remove unused tags
		   ## für newsletter unqote
		   ##$_ =~ s/\\_\\_(\w|:)+\\_\\_/__($1)__/g; 
		   $_ =~ s/\\_\\_([\w:]+)\\_\\_/__$1__/g; 
		} 
		if (length($buffername)) { ## für embedded Templates
			push(@$buffername,$_);
		} else {
			print !IBOSTATIC_MAKE_STATIC!;
		}
    }  
}

sub setstatusup {
	foreach my $i (keys(%sspcount)) {
#			print LOG "xxxxx:$i|$sspcount{$i}\n";
			$sspcount{$i} = 0;
	}
}


# Catalog für Seite 0 bilden
sub ebene0_ebenerec {
	my $pg = 0; my $ppg = 0; my ($i,$ip); $i = 0;
	foreach $p (@parent_pagenr) {
		if ($p == $ppg) {
				$iref_pages = $i;$pg = $p;
		last;}
		++$i;
	}
	ebenerec(0,$iref_pages,"",findlevel($pg),1);
}


sub findlevel {
	my $pnr = $_[0]; ## seitennummer Startebene
	my $level = 0; my $k;
	while ($pnr > 0) {
		my $oldpnr = $pnr;
#		plog "findl1: $pnr";
		for (my $k = 0; $k <= $#parent_pagenr; ++$k) {
#			plog "findl2: $pnr $k  | $parent_pagenr[$pnr] $ppagenr[$k]\n";
			if (($ppagenr[$k] == $parent_pagenr[$pnr])) {
			 $pnr = $PGIDS_PAGEINDEX{$ppagenr[$k]}; ++$level; last; }
		}
		if ($pnr == $oldpnr) {
			return $level;
		}
	}
	return $level;
}

sub ebenerec {
	my $t   = $_[0]; ## Ebene
	my $pnr = $_[1]; ## seitennumemr Startebene
	my $tmp = $_[2]; ## text
	my $level= $_[3]; ## tiefe
	my $donotselect =$_[4];
	my $n;
	my $tt;
	my $first = 1;
	my $last  = 0;
	my $s;
#	plog "t:$t pnr:$pnr tmp:$tmp level:$level donotselect:$donotselect parent_pagenr[pnr]:$parent_pagenr[$pnr]\n";
	for (my $k = 1; $k <= $#parent_pagenr; ++$k) {
		if (($parent_pagenr[$k] == $parent_pagenr[$pnr]) && ($parent_pagenr[$pnr] >=0)) {
		    for ($n=0; ($n < ($level-$t)*3); ++$n) {$tt .= "!CATCSS1!"} ## ein Zeichen ernrückem

		    my $img  = $picon[$k];
			my $link ="$script_home/!IBOSHOP!?show$ppagenr[$k]$CLD$key";
			if (exists $FORM{'filter'}) {
				$link .="$CLD$CLD$CLD" . "filter=$FORM{'filter'}";
			}
			my $title = $ptitle[$k];
			my $pagenr = $ppagenr[$k];
			$s = $level - $t + 1;
			
			if (defined(&Callback::get_catalog_markup)) {
				if ($k==$pnr && !$donotselect) {
					$tt .= &Callback::get_catalog_markup($s,1,$first,0,$link,$title);
					$tt .= $tmp;
				} else {
					$tt .= &Callback::get_catalog_markup($s,0,$first,0,$link,$title);
				}
				$first = 0; 
			} else { ## Standard
				if ($k==$pnr && !$donotselect) {
					$tt .="<a class=\"msel$s\" id=\"pgesel$pagenr\" href=\"$link\">";
				} else {
					$tt .="<a class=\"menu$s\" id=\"pgnsel$pagenr\" href=\"$link\">";
				} 
				if (length($img) > 3) {	
					$tt .= "<img src=\"$catalog_abs/$img\" border=\"0\" alt=\"" . qat($title) . "\"$tagend>"; 
				}
				if ($k==$pnr && !$donotselect) { 
					$tt .= "$title</a>!CATCSS2!\n";$tt .= $tmp; 
				} else {
					$tt .= "$title</a>!CATCSS2!\n";
				}
			}			
		}
	}
	if (defined(&Callback::get_catalog_markup)) {
		$tt .= &Callback::get_catalog_markup($s,0,0,1,'',''); # gestetztes last übergeben
	}
	if ($parent_pagenr[$pnr] > 0) {ebenerec(++$t,$PGIDS_PAGEINDEX{$parent_pagenr[$pnr]},$tt,$level);}
	else {$ebenerc_text=$tt;}	
}


sub standardids {
	$_ = $_[0];
	$showwkflag = $_[1]; ## Aufruf aus dem WK
	$ismail     = $_[2]; ## es ist eine Mail (kein Formular)
	$is_orderform=$_[3]; ## Bestellformular

	if (!(@quoted_extusername_data)) {
		foreach $i (@extusername) { ##benutzerdef. Felder
			push(@quoted_extusername_data,qform($FORM{$i} || $my_ivalue{$i}));
		}
	}

    ## muss am Anfang von standardids stehen
	if (/__$ph_zonen_liste(\d?)\__/o) { ## für LLKZ __zonenliste2__
		if ($#lzorder > 0) {
  		my $t; my $llkz;
  		if ($1 == 2) {$llkz = 1;}
		my %ZHASH =();
		my %VHASH =();
		make_zhash(\%ZHASH,\%VHASH); # Vhash value für select
 		foreach my $l (@lzorder) { # lzorder ist die Sortierreihenfolge
				if (defined($ZHASH{$l})) { # nur zonen die auch bei Zahlungssystem berücksichtigt sind
					my $z = $ZHASH{$l};
					my $v = $VHASH{$l} || $ZHASH{$l};

		 			if ((!$my_ivalue{'ZALZLOCK'}) || ($gzone_selected == $l)) {
		 			if (!$llkz) { 
				 		$t .= qq{<option class="__" value="$v"};
				 	} else {
				 		$t .= qq{<option  value="__LLKZ:$v\__"};
				 	}
#							if ($gzone_selected == $l) { $t .= " selected "; }
					$t .= ">$z</option>\n";
					}
				}
			}
			$_ =~ s/__$ph_zonen_liste(\d?)\__/$t/;
		} else {$_ =~ s/__$ph_zonen_liste(\d?)\__//};
	}

	$_ =~ s|$ph_logo|$logotxt|o;
	$_ =~ s|$ph_login|!LLOGIN!|o;
	$_ =~ s|(http://)?$ph_xlogin|!XLOGIN!|oi;
	$_ =~ s|(http://)?$ph_xfavaufr|!XFAVAUFR!|oi;
	$_ =~ s|$ph_xxsession|$key|og;
	$_ =~ s|(http://)?$ph_xxpath|!XXPATH!|ogi;
	$_ =~ s|(http(s)?://)?$ph_xxspath|$sec_script_home/!IBOSHOP!|ogi;
	$_ =~ s|$ph_xxpgid|$pgid|og;
	$_ =~ s|$ph_xxppgid|$ppgid|o;
	

	$_ =~ s|__$pf_OrderId\__|$gOrderId|og; 
	$_ =~ s|__$pf_adsource\__|$g_adsource|oig; ## früher war es __adsource__
	
	if ($ismail) {return $_;} ## Bei Mail hier schon fertig !

	$_ =~ s|$ph_content|&lang::systemtext("!LINHALT!")|e;
	$_ =~ s|$ph_order|&lang::systemtext("!LBESTELLEN!")|e;
	$_ =~ s|$ph_sorder|&lang::systemtext("!LSBESTELLEN!")|e;
## Bestellformularaufruf mit __sxbestellen__
	if (/$ph_sorder2/o) { # Secure Bestellformular aus Warenkorb aufrufen
			$_ =~ s|$ph_sorder2|$sec_script_home/!IBOSHOP!?sshowidfr$CLD$key|o;
	}
	$_ =~ s|$ph_suchen|!LSUCHEN!|o;
	$_ =~ s|(http://)?$ph_xsuchen|!XLSUCHEN!|oi;

my $urlargs;
if ($ENV{'REQUEST_METHOD'} eq 'POST') {
	# Bei Post die Seite nicht nochmal aufrufen, da dies zu Fehlern führen kann
	$urlargs = "show0,$args[1],$args[2],$args[3]"; # Statt dessen Startseite
} else {
	$urlargs = "$args[0],$args[1],$args[2],$args[3]";
}
## Subkatalog wechseln
	$_ =~ s|(http://)?__$ph_xchgsubcat(\d+)__|!XXPATH!?$urlargs,subcat=$2|gi;
## Sprache wechseln
	$_ =~ s|(http://)?__$ph_xchlanguage(\d+)__|!XXPATH!?$urlargs,language=$2|gi;
## Währung wechseln
	$_ =~ s|(http://)?__$ph_xchcurrency(\d+)__|!XXPATH!?$urlargs,currency=$2|gi;


## benutzten Suchbegriff wieder eintragen
	my $temp = qform($FORM{suchbegriff});
	$_=~ s|value="__suchbegriff__"|value="$temp"|i;
## benutzten Suchkategorie wieder eintragen
	my $temp = qform($FORM{'suchkategorie'});
	$_=~ s|value="__suchkategorie__"|value="$temp"|i;
## benutzten Suchort wieder eintragen
	my $temp = qform($FORM{'suchort'});
	$_=~ s|value="__suchort__"|value="$temp"|i;
## <!--___--> notwendig (alt aus Kompatiblität)
   	if (/<option value="(\d+)">(.+)<\/op/i) { # Suchkategorie
 		if ($FORM{'suchkategorie'} eq $1) {
		   $_ = "<option value=\"$1\" selected>$2</option>\n";
		}
	}	 

## neu für alle Suchmodifier
    if (/<option/i) {
		foreach my $n ('suchkategorie','sortierfeld','sortierrichtung','suchort') {
			if (/<option value="__$n:(\d+)__"(.*)>(.+)<\/op/i) { # Suchkategorie
                my ($kat, $usertags, $value) = ($1, $2, $3);
                if (($FORM{$n} eq $kat) && ($usertags !~ /\bselected\b/i)) { # Kategorie passt und "selected" nicht durch User fest eingetragen
                    $_ = "<option value=\"$kat\"$usertags selected>$value</option>\n";
				} else {
					$_ = "<option value=\"$kat\"$usertags>$value</option>\n";
				}
				last;
			}
		}	 
	}
	
	$_ =~ s|$ph_wk|&lang::systemtext("!LSHOWWK!")|e;
	  
	if ($showwkflag && !$is_orderform) { ## Warenkorb aber kein Bestellformular
		 $_ =~ s|$ph_back|&lang::systemtext("!LZURUECK2!")|e;
	} else {  ## andere Seiten
	    $_ =~ s|$ph_back|&lang::systemtext("!LZURUECK!")|e;
	}
	# $_ zwischenspeichern
    if ( /$ph_wkanzahl/) { 
		my $stand_ln = $_; my $art_count = &get_cart();$_ = $stand_ln;
	    $_ =~ s|$ph_wkanzahl|$art_count|og;
	}
	if (/__$ph_wkprodsum\__/) {
		my $ln = $_;
	    if (!$g_wkprodsum) { ## neu ermitteln
			$g_wkprodsum= get_wkprodsum();
		}
		my $sum = &fpf($g_wkprodsum);
		$_ = $ln;
		$_ =~ s/__$ph_wkprodsum\__/$sum/;
	}
	$_ =~ s|__$pf_Kundennr\__|$my_kundennr|og;

	my $v;
	# Identifier ersetzen mit Formularinhalt oder Kundendaten, Vorrang hat Formularinhalt
	
	$v = qform($FORM{$pf_Name}) || $my_name;
	$_ =~ s|__$pf_Name\__|$v|og;
	
	$v = qform($FORM{$pf_Vorname}) || $my_vorname;
	$_ =~ s|__$pf_Vorname\__|$v|og;
	$v = qform($FORM{$pf_Anrede}) || $my_anrede;
	$_ =~ s|__$pf_Anrede\__|$v|og;
	$v = qform($FORM{$pf_LKZ}) || $my_LKZ;
	$_ =~ s|__$pf_LKZ\__|$v|og;
	$v = qform($FORM{$pf_Firma}) || $my_firma;
	$_ =~ s|__$pf_Firma\__|$v|og;

	$v = qform($FORM{$pf_Ort}) || $my_ort;
	$_ =~ s/__$pf_Ort\__/$v/o;

	$v = qform($FORM{$pf_PLZ}) || $my_PLZ;
	$_ =~ s/__$pf_PLZ\__/$v/o;

	$v = qform($FORM{$pf_eMail}) || $my_email;
	$_ =~ s/__$pf_eMail\__/$v/o;

	$v = qform($FORM{$pf_Strasse}) || $my_strasse;
	$_ =~ s/__$pf_Strasse\__/$v/o;

	$v = qform($FORM{$pf_Telefon}) || $my_tel;
	$_ =~ s/__$pf_Telefon\__/$v/o;

	$v = qform($FORM{$pf_Fax}) || $my_fax;
	$_ =~ s/__$pf_Fax\__/$v/o;
	
 	## Fehlermeldungen
	foreach my $k (keys(%ERR_MESSAGE)) {
			if (/__error/) {
#				plog "D,$k:$ERR_MESSAGE{$k}:$_\n";
				my $em = qform($ERR_MESSAGE{$k});
				$_ =~ s/__error$k\__/$em/;
#				plog "D2,$_\n";
			}
	} 
	$_ =~ s/__error(\w+)__//; ## entfernen
	
	if (($pgid >= 1200000000)  || ($showwkflag)) { # für Formulare oder Bestellformular

		#plog ":::::$_\n";

 ## <!--___--> oder class="__" in Zeile notwendig 
   		if (/<option(.*)>(.+)<\/op/i) { ## Standard-Listbox
   			my $tags = $1;
   			my $title = $2;
   			my $value;
   			my $bUseVal = 0;
#			plog "++++++++++++:::::$my_LKZ $sel_LKZ $_\n";
   			
   			if (!(/value="__([\w:]+)__/i)) { ## keine benutzerdef Var.
				my $sel_anrede = qform($FORM{$pf_Anrede}) || $my_anrede;
				my $sel_LKZ = qform($FORM{$pf_LKZ}) || $my_LKZ;
			#	plog "++++++++++++$my_LKZ $sel_LKZ $_\n";
   			    # vereinfachte Behandlung für Anrede und LKZ
   				# Nacheinander versuchen zu ersetzen.
   				# Bei erfolgreicher Ersetzung KEINE WEITEREN Ersetzungen durchführen
   				if (!($_ =~ s/<option(.*)value="$sel_anrede"(.*)>(.*)<\/option>/<option selected="selected"$1value="$sel_anrede"$2>$3<\/option>/i)) {
                    if (!($_ =~ s/(.*)<option(.*)value="$sel_LKZ"(.*)>(.*)<\/option>(.*)/$1<option selected="selected"$2value="$sel_LKZ"$3>$4<\/option>$5/i)) {
                        if (!($_ =~ s/<option(.*)>$sel_anrede<\/option>/<option selected="selected"$1>$sel_anrede<\/option>/i)) {
                            $_ =~ s/<option(.*)>$sel_LKZ<\/option>/<option selected="selected"$1>$sel_LKZ<\/option>/i;
                        }
                    }
                }
   			}
		}

# Darstellung von Comboboxen mit benutzerdefinierten Variablen
# <option value="__IDENTIFIER:VALUE__" blabla>blablabla</option>
        if (/<option\s+value="(.+)"(.*)>(.+)<\/op/i) { # Listbox
			foreach my $udef (@extusername) {
				# eine option mit matchendem $udef:$sel_value ersetzen
				my $sel_value = qform($FORM{$udef}) || $my_ivalue{$udef};
                my $sel_value_regex = $sel_value;
                $sel_value_regex =~ s/([\(\)\*\+\-\|.\\\{\}])/\\$1/g;
				$_ =~ s/<option\s+value="__$udef:$sel_value_regex\__"\s*>(.*)<\/option>/<option selected="selected" value="$sel_value">$1<\/option>/i;
				$_ =~ s/__$udef:(.*)\__/$1/gi;  # bei allen anderen Optionen $udef: entfernen
			}
		}

		# benutzerdefinierte Kommandos für Forms
		if (!$secure) {
			$_ =~ s|(http://)?$ph_udc|$xxpath?udc_$pgid,$key,$prod|;
		} else {
			$_ =~ s|(http://)?$ph_udc|$xxspath?udc_$pgid,$key,$prod|;
		}		
	}
	my $t = sprintf("-%.2f%%",$my_rabatt);
	$_ =~ s|__$pf_myrabatt\__|$t|og;
	if (/__$pf_mycatalog\__/) {
		my $subcat = get_subcat();
		$_ =~ s|__$pf_mycatalog\__|$subcat|og;
	}

	$_ =~ s|__$pm_hid\__|$h_id|og;

	$_ =~ s|__$pm_name\__|$h_name|og;
	$_ =~ s|__$pm_zusatz\__|$h_zusatz|og;
	$_ =~ s|__$pm_imp\__|$h_impressum|og; 

	$_ =~ s|(http://)?__$pm_logo\__|$catalog_abs/$h_logo|og;
	$_ =~ s|(http://)?__$pm_url\__|$h_url|og;
	my $temp = qform($FORM{'userhid'});
    $_ =~ s|__$pm_userhid\__|$temp|og;
    
    foreach my $i (@extmerchname) { ##benutzerdef. Felder
        my $varname = "h_$i";
#		plog "$i $$varname\n";
		my $v = $$varname; 
		$_ =~ s|__$i\__|$v|g;
	}
    
 	my $k = 0;
	foreach my $d (@quoted_extusername_data) { ##benutzerdef. Felder
#		plog "$i $my_ivalue{$i}\n";
		my $i = $extusername[$k]; 
		$_ =~ s|__$i\__|$d|g;
		++$k;
	}
    
    if (/__captcha(\d*)__/) {
        my $line = $_;
        my $captchaLength = $1 || 4;
        if ($captchaLength > 12) { $captchaLength = 12; }
        if ($captchaLength < 1) { $captchaLength = 1; } # Kann zwar eigentlich nicht vorkommen, aber sicher ist sicher
        my $curCode = "";
        my $script = $xxpath;
        if ($secure) {
            $script = $xxspath;
        }
        my $out = qq|<table class="captcha" cellpadding="0" cellspacing="0"><tr>|;
        require "Ibouser.pm";
        my $availableChars = captcha_getAvailableChars();
        
    	for (my $i = 1; $i <= $captchaLength; $i++) {
            my $index = int(rand(length($availableChars)));
    		$curCode .= substr($availableChars, $index, 1);
            $out .= qq|<td><img src="$script?captcha,$key,,,index=$i&amp;tmp=|. (time+$i) . qq|" alt="captcha$i" border="0" $tagend></td>|;
    	}    	cart_write_var('captcha', $curCode);
        
        $out .= "</tr></table>";

        $_ = $line;
        $_ =~ s/__captcha(\d*)__/$out/;
    }

	if (/__(\w+)__/) { ## übrige Formularidentifier
		my $n = $1;
		if (defined($FORM{$n})) {
			my $temp = qform($FORM{$n});
			$_ =~ s/__$n\__/$temp/;	## nur gequoted ausgeben
		}
	}
# wird nicht mehr unterstützt
#	if (/<!--spmacro:__print\((.*)\)-->/) {
#		my $out = eval $1;
#		$out = $@ if $@; ## in case of execution error
#		$_ =~ s/<!--spmacro:__print\(.*\)-->/$out/;
#	}
#	if (/<!--spmacro:__embedded\("(.*)","(.*)"\)-->/) {
#		require "Ibocart.pm";
#	    @out=();
#		$y = $_;
#		myshowcart("$catalog_home/$1",'','',"out",0,1);
#		my $x = join('',@out);
#		$y =~ s/<!--spmacro:__embedded\("(.*)","(.*)"\)-->/$x/;
#		$_ = $y;
#		plog ("$x\n");
#	}
	return $_;
}

##################################################################
## Warensumme
sub get_wkprodsum {
 	#Warenkorbdaten auslesen
	get_cart();
#	plog "get_wkprodsum +++++ $prodlist_sql\n";
	#Bestelldaten
	readCatalog("",$prodlist_sql,2);
	buildProduktArray();
	read_sspfile("stdcart.ipl");
	calculateInvoice();
	return $zwischensumme;
}


##################################################################
## Endsumme
sub get_wktotalsum() {
 	#Warenkorbdaten auslesen
	get_cart();

	#Bestelldaten
	readCatalog("",$prodlist_sql,2);
	buildProduktArray();
	read_sspfile("stdcart.ipl");
	calculateInvoice();
	return $cp_sumto;
}


sub printtab {
	  my $m = 0;  ## standard = 0, active = 1
	  my $tabcnt = $_[0];
	  my $i = 0;
	  my $p;

#	  Beim ersten Aufruf @page_tabs anlegen
	  if ($#page_tabs <= 0) {
		  foreach $p (@parent_pagenr) { 
			if ( ($p == 0) || ($ppagenr[$i] == 0) ) {
#				plog "push $p $i $parent_pagenr[$i]\n";
				push(@page_tabs,$i);
			} 
			++$i;
		  }
	  }

	  $p = $PGIDS_PAGEINDEX{$pgid};
#	  plog "--- $p - $parent_pagenr[$p]  - $pgid\n";

# Seite 0 (Startseite) finden
	  while($parent_pagenr[$p] > 0) {
		 $p = $PGIDS_PAGEINDEX{$parent_pagenr[$p]};
#		 plog "+++ $p - $parent_pagenr[$p] - $pgid;\n";
	  }
	  	 
	  ## Aktive Seite ?
	  if ($page_tabs[$tabcnt] == $p) { $m=1; }	
	  my $dir = "$catalog_abs";

	  my $tab = qq{
	  <table cellspacing="0" style="border:none; padding:0px; height:100%;">
	  <tr>
		<td style="padding: 0px"><img src="$dir/$TD[1*2+$m]" width="$TD[19]" height="$TD[18]" alt=""$tagend></td>	
		<td style="padding: 0px"><img src="$dir/$TD[2*2+$m]" width="100%" height="$TD[18]" alt=""$tagend></td>
		<td style="padding: 0px"><img src="$dir/$TD[3*2+$m]" width="$TD[20]" height="$TD[18]" alt=""$tagend></td>
	  </tr>
	  <tr>
		<td width="$TD[19]" style="padding: 0px; height: 100%; background:url($dir/$TD[0+$m]) repeat-y top left;"></td>
		<td height="100%" style="padding: 0px; padding-bottom: 10px; background-color:$TD[5*2+$m]"><a href="!XXPATH!?show$ppagenr[$page_tabs[$tabcnt]],$key"><span style="font-family: $TD[6*2+$m]; font-size: $TD[7*2+$m]; color: $TD[8*2+$m];">$ptitle[$page_tabs[$tabcnt]]</span></a></td>
		<td width="$TD[20]" style="padding: 0px; height: 100%; background:url($dir/$TD[4*2+$m]) repeat-y top right;"></td>
	  </tr>
	  </table>
	  };
#	  plog "$tab \n";
	  return $tab;
}

#####################################################################
# Rueckgabe Artikelpositionen im Warenkorb
# globale Arrays @product_id und @raw_product_id
sub get_cart {
    my @clines;
	my ($sprod,$zusatz1,$zusatz2);

	if (!$called_by_cgi) { return 0; }
	if ($g_ignore_client) { return 0; } ## Suchmaschinen
    
    ## Hiermit können zb benutzerdefinierte Wiederherstellungen von alten Warenkörben realisiert werden.
    if (defined(&Callback::before_get_cart)) {
        &Callback::before_get_cart(
            cartdir => $temp_cart_dir,
            requested_sessionid => $args[1],
            assigned_sessionid => $key,
        );
        $gCARTRELOAD = 1;
    }

	# Cart Datei nur einmal einlesen
#	plog "%GETCART %%%%%%% |$key||$userid|\n";
	if (defined ($cart_prod_count)) {return $cart_prod_count;}
	$cart_prod_count = 0;
	if ($key) {
		my $cart="$temp_cart_dir/$key";
		openCart("<", $cart); 
		@clines = <CART>; closeCart();
	}
#	plog "%GETCART2 ++++++ $#clines |$key|$cart_prod_count|$userid|\n";
	if ($#clines == -1) { ## kein Warenkorb
		cart_haendler($h_id); ## Händler eintragen
		cart_voucher();       ## evtl. Gutschein eintragen
		if (length($userid) > 0 )  { ## cookie  ?
			if (readUser($userid)) {
				cart_user(0); ## userid ist bei EP eindeutig
			} else { cart_user(-1); } ## leeren User eintragen
		} else { cart_user(-1); } ## leeren User eintragen
	} else {
# löschen, da wiederholter Aufruf möglich
	   my $userfound = 0;
	   @raw_product_id = ();
	   @product_id = ();
	   @zusatz1_id = ();
	   @zusatz2_id = ();
	   @product_cnt= ();
	   @cart_custp=(); ## customprice
   	   foreach my $n (@extorderposname) {@{"ccartident_$n"} = ();} ## Benutzerdef Positiosnfelder
	   
	   foreach my $line (@clines) {
		   $line  =~ s/[\x00-\x1f]//g; ## CR,LF TBAS entfernen 
	       my @token = split( /$FD/o, $line);
#	       plog "$line|$token[19]\n"; 
		   if ($token[0] eq "ord0") { 
			   push(@raw_product_id,$token[1]); ## mit Listenauswahl
			   ($sprod,$zusatz1,$zusatz2) = split( /:/,$token[1]); 
			   push(@product_id,$sprod);
			   if ($zusatz1 eq '') {$zusatz1 =-1;}
			   if ($zusatz2 eq '') {$zusatz2 =-1;}
			   push(@zusatz1_id,$zusatz1);
			   push(@zusatz2_id,$zusatz2);
			   push(@product_cnt,int($token[2]));
			   push(@cart_custp,$token[3]);
	
				my $i =4;
				foreach my $n (@extorderposname) {
					push(@{"ccartident_$n"},$token[$i]);
#					plog "ccartident_$n  $token[$i]\n"; 
					++$i;
			   }
			   if (!POSITIONENZAEHLEN!) {$cart_prod_count += 1;} ## MGO
			   else {$cart_prod_count +=int($token[2]);}
			}
			if ($token[0] eq "user") { 
				$my_anrede=	$token[1];
				$my_vorname= $token[2];
				$my_name =	$token[3];
				$my_firma =	$token[4];
				$my_ort =	$token[5];
				$my_PLZ =	$token[6];
				$my_strasse= $token[7];
				$my_email =	$token[8];
				$my_tel =	$token[9];
				$my_fax =	$token[10];
				$my_LKZ =	$token[11];
				$my_login =	$token[12];
				$my_passwd =	$token[13];
				$my_rabatt = $token[14];
				$my_haendlerid = $token[15];
				$my_subcatid = $token[16];
				$my_kundennr = $token[17];
				$my_pfaktor = $token[18];
				$my_ctype = $token[19];
				my $c = 20;
				foreach $i (@extusername) {
					$my_ivalue{$i} = $token[$c++];
				}
			}
			if ($token[0] eq "merc") { 
				$h_id  =		$token[1];
				$h_email =		$token[2];
				$h_emailreply =	$token[3];
				$h_merch_ack =	$token[4];
				$h_cust_ack =	$token[5];
				$h_logo =		$token[6];
				$h_name  =		$token[7];
				$h_url =		$token[8];
				$h_zusatz	=	$token[9];
				$h_csubj   =	$token[10];
				$h_msubj   =	$token[11];
				$h_standard =	$token[12];
				$h_subcatid =	$token[13];
				$h_impressum =	$token[14];
				$h_impdatei =	$token[15];
				$h_rabatt_immer_anz = $token[16];
				$h_RabattText = $token[17];
				$h_RabattSatz = $token[18];
				$h_RabattAb   = $token[19];
				$h_versandk_immer_anz = $token[20];
				$h_VersandKBetrag = $token[21];
				$h_VersandKText   = $token[22];
				$h_VersandKBis    = $token[23];
				$h_minderk_immer_anz = $token[24];
				$h_MinderKBetrag     = $token[25];
				$h_MinderKText = $token[26];
				$h_MinderKBis  = $token[27];
				$h_zahlungsk_immer_anz = $token[28];
				$h_bestelldaten_vorl   = $token[29];
				$h_ust_immer_anz    = $token[30];
				$h_ust_netto_preise =  $token[31];
				$h_email2 = $token[32];
				$h_merch_ack2 = $token[33];
				$h_formemail = $token[34];
                
                # Benutzerdef. Felder aus DB nachladen (falls Felder vorhanden)
                if (scalar(@extmerchname)) {
                    readHaendler_UserdefFieldsOnly($h_id);
                }
                
			}
			if ($token[0] eq "zahl") {
				$gzahlungsart_selected = $token[1];
			}			 
			if ($token[0] eq "zone") {
				$gzone_selected = $token[1];
				set_ust();
			}
			if ($token[0] eq "subc") {
				$gsubcat_selected = $token[1];
			}
			if (($token[0] eq "curc") && !length($h_XMODIFYCUR)) { ## Falls überschrieben nicht laden
				$g_currencyid = $token[1];
			}
			if ($token[0] eq "adsc") {
				($g_adsource,$g_adtime) = split(/&/,$token[1]);
#				plog("g_adsource $g_adsource g_adtime $g_adtime\n");
				if (("!ADSOURCE_TIMEOUT!") && (time() - $g_adtime) > "!ADSOURCE_TIMEOUT!") {
					cart_write_var("adsc","");
				}
			}
		}
		readZahlungssysteme();
		# index bestimmen
		$gzahlungsart_index = get_zahlungsart_index();
	}
	$prodlist_sql =""; $gvoucherinwk = 0;
	for my $p (@product_id) {($p)=split(":",$p); ## Listenattribute entfernen
		$prodlist_sql.="\'$p\',";  ## für SQL Abfrage
		if ($p =~ /^$KZGS/) {$gvoucherinwk = 1;} ## WK enthält Gutschein
	}
	$prodlist_sql=substr($prodlist_sql,0,length($prodlist_sql) - 1);
	return $cart_prod_count;
}

###################################################################
# Variable aus WK lesem
sub cart_read_var {
	my $label = $_[0];
    my $cart="$temp_cart_dir/$key";
#	plog "cart_get_var: $cart $label\n";
    
    if ($gCARTRELOAD) {
        $gCARTDATA = {};
        openCart("<", $cart); 
        my @clines = <CART>; closeCart();
        foreach $line (@clines) {
#		    plog "refresh_form: $line\n";
            $line =~ s/\r?\n$//g;
            if ($line) {
                my ($k, $v) = split(/$FD/, $line, 2);
                $gCARTDATA->{$k} = $v;
            }
        }
        $gCARTRELOAD = 0;
	}
    
	return $gCARTDATA->{$label};
}


###################################################################
# Variable im WK speichern
sub cart_write_var {
	my $label = $_[0];
	my $value = $_[1];
    
    if (defined($gCARTDATA->{$label})) {
        if ($gCARTDATA->{$label} eq $value) {
            return;
        }
    }
    
    $gCARTRELOAD = 1;
    
	my $line;
	my @lines;
    $line = $label . $FD . $value . "\n";
#	plog "write cart $line";

    $cart=$temp_cart_dir . "/" . $key;
	open_new_cart($cart,63);
	
	my $found = 0;
	while (<CART>) {
		if (/^$label$FD/) {
			$found = 1;
			if (($value != $unknown) || ($label eq 'zahl')) { 
                #unknown nicht eintragen wenn Wert schon definiert
                # ahe: ausser es handelt sich um die Zahlart. 
                # Dort muss es so sein, dass diese beim Wechsel der Zone auf unknown gesetzt wird.
                # Andernfalls wird zwar die Combo resettet, aber der Wert im WK bleibt erhalten, 
                # weshalb dann die Bestellung trotzdem durchgeführt werden kann.
				$_ = $line;
			}
		}
		push(@lines,$_);
	}
	if (!$found) {
		push(@lines,$line);
	} 
	closeCart();

	## update cart
	openCart(">", $cart) 
		||  &ack_sys_err("641 $label $value $cart doesn't exist and I can`t create it $!\n"); 
	foreach $line (@lines) {
		   print CART "$line";
	}
	closeCart();
}


### favadd ##########################################################################
# favoriten hinzufügen
sub favadd {
#   plog "FAVADD1: $pgid\n";
	get_cart();
	if (length($my_kundennr) > 0) {writeFavorite($my_kundennr,$prod,$h_id,get_subcat()); }     
	my $item  = $prod;
	$prod = $poffs; ## Artikeloffset bei Fortsetzungsseiten
	# sonderbehandlung für Suchergebnis
	if ($pgid =~ /search/) {
	  $pgid =~ s/^search//;
#	  plog "FAVADD: $pgid\n";
 	  search();
	} else {
	  if (!(!ZWK_LETZTE_SEITE!)) {
		show($pgid);
	  } else {
		showd(0,0,0,$item);  ## Detailseite aufrufen
	  }
	}
}

### favdel ##########################################################################
# favoriten löschen
sub favdel {
	get_cart();
	if (length($my_kundennr) > 0) {deleteOrder($my_kundennr,$prod); }     
	$prod = $poffs; ## Artikeloffset bei Fortsetzungsseiten
	show($pgid);	
}


### showd ##########################################################################
# show a detailpage (produkt)
sub showd {
	my $file = $_[4];
	my $buffername = $_[5];
	my $l_prod = $_[3];
   
# plog "showd: $prod,$l_prod\n";


  my ($opt1,$opt2);

  ($prod,$opt1,$opt2)=split(":",$l_prod); ## Listenattribute entfernen 



	readCatalog("","\'$prod\'",1);
	buildListArray();	
	buildPageArray();	

#   Login-Eingangsseite vorhanden ?
	if (length($PGIDS_PAGEINDEX{'3'}) > 0) {
		if (length($userid) < 1) { ## Cookie
			get_cart();
			if (length($userid) < 1) { 	# userid im wk ?
				##Login-Eingang erzeugen
				show(3);
				return;  
			}
		}
	} 

  #------- find items ----------
  my $i=0; 
  my $foundi=0;
  foreach my $item (@itemid) {
	if ("$item" eq "$prod") { ## gibts eine Detailtemplate ?
		if ((length($xdtemplate[0]) > 3) || (length($buffername) > 3)) { 	
			push(@page_items,$i); $foundi=1;
		}
	}
	++$i;
  }
  @sitem_id=();
  foreach my $i (@{$PID_ITEMSUBS{$prod}}) {
		push(@sitem_id,$i);
  };

  if (($foundi==0))	{ &not_avaliable(lang::get("TEXT024"));}

  &createDetailPage($opt1,$opt2,$file,$buffername);
}

## createDetailPage ###########################################################
sub createDetailPage {
	my $opt1 = $_[0];  # Option für Listboxen
	my $opt2 = $_[1];  # dito
	my $file = $_[2];
	my $buffername = $_[3];

	my $item = pop(@page_items);    ## itemnr, es gibt nur ein item
	my $dimage;
	my $product = $idescription[$item];
	my $price =	&fp(@$ph_price[$item]);
	my $itid = $itemid[$item];
	my $xarticle=$itid; $xarticle=~ s/-//g;

	my $image  = $iimage[$item];
	my $zusatz = $izusatz[$item];

	my %in_value =();
	

	#gequotet pgid aus der URL wird verwendet
	# Steht im Makro als $pgidurl z.B. in IDS_HWARENKORB_TEXT
	$pgidurl = $pgid;

##  Ergaenz
    foreach my $in (@gidentname_ergaenz) {
		$in_value{$in} = $$in[$item];
    }
## Staffelmenge 
    foreach my $in (@gidentname_stafm) {
        my $inm = "i$in";
		$in_value{$in} = $$inm[$item];
    }
## Staffelpreis
    foreach my $in (@gidentname_stafp) {
        if (length('!STAFFPROZENT1!')) {
            $in_value{$in} = $$in[$item] . ' %';
        } else {
            $in_value{$in} = &fp($$in[$item]);
        }
    }

#	plog "------$i_stafm1 $i_stafp1 $i_stafm2 $i_stafp2 $i_stafm3 $i_stafp3 $i_stafm4 $i_stafp4\n";

	foreach my $i (@extitemname) {
		$ivalue{$i} = $$i[$item];
	}
	foreach my $i (@extitemexname) { ##subkatalog
		$ivalue{$i} = $$i[$item];
	}

## Zähler für Darstellung der Varianten mit V-Identifieren
	$v_itemcnt =0;
	setStatusv();

# packs und mindestmenge
	my $i_wk_pack =0;
	my $i_wk_min  =0;
	foreach my $ex (@extitemname) {
		if ($ex eq "WKPACK") {$i_wk_pack = extr($ivalue{$ex});}
		if ($ex eq "WKMIN")  {$i_wk_min = extr($ivalue{$ex});}
	}
	foreach my $ex (@extitemexname) { ## subkatalog Items
		if ($ex eq "WKPACK") {$i_wk_pack = extr($ivalue{$ex});}
		if ($ex eq "WKMIN")  {$i_wk_min = extr($ivalue{$ex});}
	}
	$anzkaufen_default = 1;
	if (!$i_wk_pack) {$i_wk_pack = 1;}
	else {$anzkaufen_default = $i_wk_pack; }
	if (!$i_wk_min) {$i_wk_min  =1;}
	else {$anzkaufen_default = $i_wk_min; }
	
	my $tax;
	if ($ustsatz[$item] == 1) {$tax = $g_val_add_tax[1];}
	elsif ($ustsatz[$item] == 2) {$tax = $g_val_add_tax[2];}
	else {$tax = $g_val_add_tax[0];}
	my $netto = &fpf(ptonum(@$ph_price[$item])/(1 + $tax/100));  


   $i_itemcntstart = 0; ## dummy

#  $pgid muss gesetzt sein !!

   my ($detailtext);

#  $dtemplate,$dimage sind global aus readCatalogText
#  für Schnellansicht 
 
   if ($called_by_cgi) {
	   $detailtext  = $xddescription[0];
	   $dtemplate   = $xdtemplate[0];
	   $dimage      = $xdimage[0];
   } else { $detailtext = $idtext[$item];}
	my $listbox1 = $iliste1[$item]; ####
	my $listbox2 = $iliste2[$item];

	my $liste1values = $LIDS_DESC{$listbox1};
	my $liste2values = $LIDS_DESC{$listbox2};


   if (defined &Callback::modify_detail_template) {
      $dtemplate = &Callback::modify_detail_template($dtemplate,$itid,get_subcat());
      $file = "$catalog_home/$dtemplate";
   }
   
	if (defined &Callback::override_template) {
        my $newfilename = "";
        if (length($buffername)) { ## für HTMLMAIL
            $newfilename = &Callback::override_template($file);
        } else {
            $newfilename = &Callback::override_template($catalog_home . '/' . $dtemplate);
        }
        if ($newfilename) {
            $file = $newfilename;
            $dtemplate = $file;
            $dtemplate =~ s/$catalog_home\///;
        }
    }
    
    local @lines;
	my $pagetype;
	if (length($buffername)) { ## für HTMLMAIL
		$pagetype=read_templ($file);
	} else {
		$pagetype=read_templ("$catalog_home/$dtemplate");
		pheader(0);
	}
	my $tmplpath = "$catalog_home/$dtemplate";
	foreach my $ln (@lines) {
  	   $_ = $ln;
  	   if (!length($buffername)) { ## für HTML-Seite / nicht für HTML-Mail
	 	   if (/HEAD>/i) {$_ = standardheader($_,$pagetype,$tmplpath);}
		   if (defined &ShopControl::printateob) {
	  		   if (/\/body>/io) {$_ = shop_control($_);}
 		   }
 	   } else {# Keine Js Funktionen durch -1;
 	 	   if (/HEAD>/i) {$_ = standardheader($_,-1,$tmplpath);}
	   }
	   if (/__/) {
		   # Am Anfang, damit identifier benutzt werden können
		   domacro(0,0,$v_itemcnt,$#sitem_id);
# Seitentitel der Seite, von der Detail aufgerufen wurde
  		   if (/$ph_ptitel/o) {
  				my $pg = $PGIDS_PAGEINDEX{$pgid};
		 	    if (length($pg)) {
				  $_ =~ s/$ph_ptitel/$ptitle[$pg]/; 
				} else {
				  $_ =~ s/$ph_ptitel//; 
				}
		   }					
		   if (/$ph_id/o) {
				if ($pagetype >= 1) { $_ =~ s|$ph_id|&lang::systemtext("!LWK_FORM!")|e;
				} else {$_ =~ s|$ph_id|&lang::systemtext("!LWARENKORB!")|e;}
		   }
		   ##-------------------------------------
		   if (/$ph_anzkaufen/o) {

				if ($pagetype > 0) {
				  if ($#sitem_id >=0) {
					$_ =~ s/$ph_anzkaufen//;
				  } else {
				    my $size = 4;
				    if ($pagetype == 11) {$size = 6; $anzkaufen_default = "";}
					my $text= "<input name=\"a__$itid\" value=\"$anzkaufen_default\" size=\"$size\" $tagend>";
 				    $_ =~ s/$ph_anzkaufen/$text/;
				  }
				} else {my $repl = "action=\"javascript:void(0)\" OnSubmit='inwk(\"$pgidurl!$subpage\",$key,\"$itid\",$i_itemcntstart,$i_wk_pack,$i_wk_min);return  false;'";
					 my $text= "<form $repl name=\"Anz$xarticle\"><input name=\"A$xarticle\" value=$anzkaufen_default size=\"4\" $tagend></form>"; 
					 $_ =~ s/$ph_anzkaufen/$text/;
				}
		   }
		   if (/$ph_wkcheck/o) {
					my $text = "<input name=\"a__$itid\" type=checkbox value=\"1\"$tagend>";				
					$_ =~ s/$ph_wkcheck/$text/;
		   }
			

		   if (/$ph_listvar/o) {
				if ($#sitem_id >= 0) {
				    my $text;
					if ($pagetype < 1) {
						$text = "<form name=\"Alv$xarticle\" action=\"\"><select name=\"variant\">";
						if (!LB_FIRSTENTRYTEXT!) {$text .= "<option selected>" . lang::get("TEXT125"). "</option>\n";}
						foreach my $i (@sitem_id) {
						   my $p = &lfp(@$ph_price[$i]);
						   $text .= "<option Value=\"$itemid[$i]\">$idescription[$i] $p\n"; }
						$text .=  "</select></form>\n";
					} else {
						$text = "<select name=\"v__$xarticle\">";
						if (!LB_FIRSTENTRYTEXT!) {$text .= "<option selected>" . lang::get("TEXT125"). "</option>\n";}
						foreach my $i (@sitem_id) {
						   my $p = &lfp(@$ph_price[$i]);
						   $text = $text . " <option value=\"$itemid[$i]\">$idescription[$i] $p\n"; }
						$text = $text . "</select>\n";
										
					}	
					$_ =~ s/$ph_listvar/$text/;
				} else {
					$_ =~ s/$ph_listvar//;
				}
		   }
		   if (/$ph_radiovar/o) {
				if ($#sitem_id >= 0) {
				    my $text;
					if ($pagetype < 1) {
						$text = "<form name=\"Arv$xarticle\" action=\"\">";
						foreach my $i (@sitem_id) {
						   my $p = &fp(@$ph_price[$i]);
						   my $linetext;
						   if (defined &Callback::set_simpleradio_text) {
								$linetext = &Callback::set_simpleradio_text($itemid[$i],$idescription[$i],$p);
						   } else {
								$linetext = "$idescription[$i] $p<br>";
						   } 
						   $text = $text . "<input type=radio name=\"variant\" Value=\"$itemid[$i]\"$tagend>$linetext\n";
						}
						$text = $text . "</form>\n";	
 					} else {
						$text = "<form name=\"Arv$xarticle\" action=\"\">";
						foreach my $i (@sitem_id) {
						   my $p = &fp(@$ph_price[$i]);
						   my $linetext;
						   if (defined &Callback::set_simpleradio_text) {
								$linetext = &Callback::set_simpleradio_text($itemid[$i],$idescription[$i],$p);
						   } else {
								$linetext = "$idescription[$i] $p<br>";
						   } 
						   $text = $text . "<input type=radio name=\"v__$xarticle\" value=\"$itemid[$i]\"$tagend>$linetext\n";
						}
					}
					$_ =~ s/$ph_radiovar/$text/;
				} else {
					$_ =~ s/$ph_radiovar//;
				}
		   }
 		   ##- Varianten --------------------------------
		   my $match = 1; # solange V-Identifier gefunden werden
		   while (/__v/ && $match) {
				($_,$match) = work_variants($_);
		   }

		   if (/$ph_id2/o) {
					  $_ =~ s|(http://)?$ph_id2|$script_home/!IBOSHOP!?placecart$CLD$key$CLD$itid|;
		   }
		   if (/$ph_xxid/o) {
					  $_ =~ s/$ph_xxid/$itid/;
		   }
		   if (/$ph_dimage/o) {
					if ( (length($dimage) > 3) ) {
						my $produkt = $product;
						$produkt =~ s/["<>]//g;
						my $imgtxt="<img src=\"$catalog_abs/$dimage\" alt=\"" . qat($produkt) . "\" title=\"" . qat($produkt) . "\"$tagend>";
						  $_ =~ s/$ph_dimage/$imgtxt/;
					} else { $_ =~ s/$ph_dimage//; }
		   }
		   if (/$ph_dtext/o) {
					if ( (length($detailtext) > 0) ) {
					  $_ =~ s/$ph_dtext/$detailtext/;
					} else { $_ =~ s/$ph_dtext//; }
		   }
		   if (/$ph_image/o) {
					if ( (length($image) > 3) ) {
						my $produkt = $product;
						$produkt =~ s/["<>]//g;
						my $imgtxt="<img src=\"$catalog_abs/$image\" alt=\"" . qat($produkt) . "\" title=\"" . qat($produkt) . "\"$tagend>";
						$_ =~ s/$ph_image/$imgtxt/;
					} else { $_ =~ s/$ph_image//;}
		   }
		   if (/__$ph_price\__/o) { ## nur wenn Preis vorhanden
		              if (length(@$ph_price[$item])) {
					  $_ =~ s/__$ph_price\__/$price/;
					  } else {$_ =~ s/__$ph_price\__//;}
		   }
  	       if (/$ph_netto/o) {
					  $_ =~ s/$ph_netto/$netto/;
		   }
		   if (/$ph_product/o) {
					  $_ =~ s/$ph_product/$product/;
		   }
		   if (/$ph_artnr/o) {
					  $_ =~ s/$ph_artnr/$itid/;
		   }
 	       if (/__$ph_ustsatz\__/o) { 
					  my $ust = sprintf("%.1f%%",$tax);
					  $ust =~ s/\./$DLIM/; ## Punkt ersetzen
					  $_ =~ s/__$ph_ustsatz\__/$ust/;
		   }
		   if (/$ph_favhinzu/o) {
  					#  $itid wird benutzt
  				    $_ =~ s|$ph_favhinzu|&lang::systemtext("!LFAVHINZU!")|e;
		   }


		   foreach my $in (@gidentname_ergaenz) {
				$_ =~ s/__$in\__/$in_value{$in}/g;
		   }
		   foreach my $in (@gidentname_stafm) {
				if (/__$in\__/) {
						if (extr($in_value{$in}) ) {
							$_ =~ s/__$in\__/$in_value{$in}/;
						} else {$_ =~ s/__$in\__//;}
				}
		   }
		   my $n = 0;
		   foreach my $in (@gidentname_stafp) {
				my $inm = $gidentname_stafm[$n];
				if (/__$in\__/) {
					if (extr($in_value{$inm})) {
						$_ =~ s/__$in\__/$in_value{$in}/;
					} else {$_ =~ s/__$in\__//;}
				}
				++$n;
		   }
		   if (/$ph_list1/o) {
				my $text = create_listbox(1,$liste1values,$xarticle,$pagetype,$opt1);
				$_ =~ s/$ph_list1/$text/;
		   }
		   if (/$ph_list2/o) {
				my $text = create_listbox(2,$liste2values,$xarticle,$pagetype,$opt2);
				$_ =~ s/$ph_list2/$text/;
		   }
 		   if ((/__catalog__/) &&  ($called_by_cgi)) {
				$ebenerc_text="";
				if ( ($pgid > 9) && ($pgid < 1200000000) ) { 
				#------- find referenced Pages ----------
					my ($i,$ip,$pg,$ppg,$u_ebene);
					foreach $p (@ppagenr) {if ($p == $pgid) {$ip = $i;} ++$i;}
					if (!length($ip)) { # Eigentlich Fehler, nicht gefunden
						ebene0_ebenerec();
					} else {
						$ppg = $parent_pagenr[$ip];
		
						## Seitenindex finden
						$i = 0;
						foreach $p (@parent_pagenr) {
						if (($p == $ppg) && ($ppagenr[$i] == $pgid))
						{$iref_pages = $i;last;} ++$i;}

# Für Artikeldetails, wenn der Aufruf über eine Verzeichnisseite erfolgt, muss $iref_pages korrigiert werden
#						 Wird die aktuelle Seite als Parent gefunden, dann existieren Unterseiten
#						--> Unterebenen werden eingeblendet, es wird aber keine davon markiert
#						u_ebene korrigiert die Darstellung des Kataloges bei Artikeldetails auf Verzeichnisseiten
						$u_ebene = 0; $i = 0;
						foreach $p (@parent_pagenr) {
						if ($p == $pgid) {$iref_pages = $i; $u_ebene = 1; last;}++$i;}
						ebenerec(0,$iref_pages,"",findlevel($ip)-1+$u_ebene,$u_ebene);
					}
				} else {
					ebene0_ebenerec();
				}	
				$_ =~ s/__catalog__/$ebenerc_text/;
		   }
		   if ((/$ph_tab/o) && ($called_by_cgi)) {
				if ((!$tabcnt) || ($tabcnt <= $#page_tabs)) {
					my $tmp = printtab($tabcnt);
					$_ =~ s/$ph_tab/$tmp/;
					++$tabcnt;
				} else {$_ =~ s/$ph_tab//;}
		   }
		   $_ =~ s|$ph_zusatz|$zusatz|o;

		   foreach my $i (@extitemname) {
			   if (/__$i\__/) {
					$_ =~ s/__$i\__/$ivalue{$i}/g;
			   }
		   }
		   foreach my $i (@extitemexname) {
			   if (/__$i\__/) {
#  					plog "xxxx: @extitemexname $i $ivalue{$i} $_ \n";
					$_ =~ s/__$i\__/$ivalue{$i}/g;
			   }
		   }
		   if ($pagetype == 2) { ## Kein anzkaufen Input
			   $_ =~ s|(http://)?$ph_xformcart|!XXPATH!?placecart$pgid!$subpage,$key,$itid:1|ogi;
		   } else {
			   $_ =~ s|(http://)?$ph_xformcart|!XXPATH!?placecart$pgid!$subpage,$key|ogi;
		   } 
		   $_ = &standardids($_);
	    }
		if (length($buffername)) { ## für HTMLMAIL
			push(@$buffername,$_);
		} else {
			print !IBOSTATIC_MAKE_STATIC!;
		}
   }
}

# erzeugt den Code für eine Listbox
sub create_listbox {
	my $nr      = $_[0]; #(1,2)
	my $values  = $_[1]; # values: green:3,blue:4,black:5 ....
	my $xarticle= $_[2]; # Artikelnummer ohne "-"
	my $pagetype= $_[3]; # pagetype
	my $selected= $_[4]; # bestimmte Auswahl einstellen 0..n 

	my $text;
    if (length($values) > 3) {
		my $k = 0;
		if ($pagetype < 1) {
			$text = "\n<form name=\"A$xarticle" . $nr . "\" action=\"\"><select name=\"liste$nr\">\n";
			if (!LB_FIRSTENTRYTEXT!) {
			    my  $seltext;
				if (!$selected) {$seltext ="selected"; $selected = -1;} 	
				$text .= "<option $seltext>" . lang::get("TEXT125"). "</option>\n";
			}
			foreach my $i (split(/,/,$values)) {
					my ($z1,$z2) = split(/:/,$i);   ## wg. Artikelnummerergänzung
					if ($selected == $k) { $ot = "<option selected> $z1 </option>\n";}
					else  {$ot = "<option> $z1 </option>\n";}
					$text = $text . $ot; ++$k;
			}
			$text = $text . "</select></form>\n";
		} else { ## Pagetype 1 im vorh. Formular
			$text = "\n<select name=\"l$nr\__$xarticle\">";
			if (!LB_FIRSTENTRYTEXT!) {
			    my  $seltext;
				if (!$selected) {$seltext ="selected";} 	
				$text .= "<option $seltext>" . lang::get("TEXT125"). "</option>\n";
			}
			foreach my $i (split(/,/,$values)) {
					my ($z1,$z2) = split(/:/,$i);   ## wg. Artikelnummerergänzung
					if (($opt1 == $k) && !!LB_FIRSTENTRYTEXT!) { $ot = "<option value=\"$k\" selected> $z1 </option>\n";}
					else  {$ot = "<option value=\"$k\"> $z1 </option>\n";}
					$text = $text . $ot; ++$k;
			}
			$text = $text . "</select>\n";					
		}	
	}	
	return $text;	
}

###############################################################################
#   read Catalog
#
sub readCatalog {
#	plog "readCatalog($_[0],$_[1],$_[2])\n";
    return myreadCatalog($_[0],$_[1],$_[2]);
}

###############################################################################
#  system error
#
sub syserr {
	ack_sys_err(@_);
}

###############################################################################
# not_avaliable
#
sub not_avaliable {
	message($_[0],lang::get("TEXT030"),0);
}

###########################################
# erzeugt automatische Elemente des Headers
sub standardheader {
	 my $x =  $_[0];
	 my $pt = $_[1]; ## pagetype
	 my $tmplpath = $_[2];
	 my $s;
	 # letztes Element der Pfadliste (Dateiname) entfernen
	 $tmplpath =~ /^(.*)\//;  $tmplpath = $1;

 	 ## für Asym ist $catalog_home ne $base_path
	 $tmplpath =~s/^$catalog_home//;        ##etl. asym Verz entfernen
	 $tmplpath = $base_path . $tmplpath . "/";

	 ## muss direkt hinter head stehen
	 if ($x =~ /<HEAD>/io && $called_by_cgi) {
#		foreach my $i (keys(%ENV)) {
#			print LOG "|$i = $ENV{$i}|\n";
#		}
		$secure = is_ssl();
		if (($secure != 1) || ($liveview)) { ## bei Liveview kein Secure
			$s = "<head>\n<base href=\"$script_home/$tmplpath\" $tagend>\n";
		} else { 
			$s = "<head>\n<base href=\"$sec_script_home/$tmplpath\" $tagend>\n";
			$catalog_abs = $sec_catalog_abs; 
		}
		$s .= "<!-- ShopPilot $IBOShop_version -->\n";
		if (("!ENABLE_JSFUNCT!" eq "on") || (("!ENABLE_JSFUNCT!" eq "on_login") && length($userid))) {
			$s .= JSFunct($pt); ## abhängig vom pagetype einblenden
		}
		$x =~ s|<HEAD>|$s|io;
		
	 }
	 return $x;
}

sub is_ssl { 
		my $mysec = 0;
        my $bSSLProxy = 0;
        !SSLPROXYOPTION!

# $ENV{'HTTPS'} ne 'off' wg IIS
        if (int("!ALLOW_HTTPS_EVERYWHERE!")) {
            if ((length($ENV{'HTTPS'}) || $bSSLProxy || $ENV{'SERVER_PORT'} eq '443') && ($ENV{'HTTPS'} ne 'off')) { ## Kennzeichen für SSL HTTPS=on
                $mysec  = 1;  ## überall erlauben
            } 
        } else {
            if ((length($ENV{'HTTPS'}) || $bSSLProxy || $ENV{'SERVER_PORT'} eq '443') && ($ENV{'HTTPS'} ne 'off') && ( ($pgid >= 1200000000) || ($pgid == 1) || ($pgid == 2) || ($pgid == 3) || ($pgid == 9) || ($pgid eq 'step2') || ($pgid eq 'step3') || ($pgid eq 'step4') )) { ## Kennzeichen für SSL HTTPS=on
                $mysec  = 1;  ## nur bei Formular/Info und Loginseiten SSL weiternutzen
            } 
        }
        
        
		return $mysec; 
}

###########################################
# javascript Funktionen
sub JSFunct {
	#Gesammte Funktionalität in Javascript-Datei ausgelagert. 
	#Nur noch Variablen, placecart_insertion und Pfad zum Javascript werden direkt in die Seite geschrieben
	my $t = "";
	my $text120 = lang::get("TEXT120");
	my $text122 = lang::get("TEXT122");
	my $text202 = lang::get("TEXT202");
	my $text200 = lang::get("TEXT200");
	my $text124 = lang::get("TEXT124");
		
		
	$t .= qq|<script type="text/javascript">|;
	if (defined &Callback::js_placecart_insertion) {
		$t .= qq| function placecart_insertion(pgid,id,article,start,pack,min){|; 
		$t .= &Callback::js_placecart_insertion();
		$t .= "}";
	}
	$t .= qq|
	var lang120 = "$text120";
	var lang122 = "$text122";
	var lang202 = "$text202";
	var lang200 = "$text200";
	var lang124 = "$text124";
	var script_home_js = "$script_home";
</script>
	|;
	$t .= "\n\n";
	
	my $slink = "";
	$t .= qq|<script type="text/javascript" src="$catalog_abs/jsfunct.js"></script>|;
			
	return $t;
}

#print header
sub pheader {
	#plog "pheader do_not_print_content:$do_not_print_content set_key_cookie:$set_key_cookie\n";
    $set_key_cookie =  $set_key_cookie || is_ssl(); #bei SSL immer setzen da Server sich verändern kann
	if ($called_by_cgi && !$do_not_print_headers ) {
			if (!$do_not_print_content) {
                my $headerline = "Content-type: text/html\n";
                if (defined &Callback::override_contenttype) {
                    $headerline = &Callback::override_contenttype($headerline);
                }
                print $headerline;
            }
			if ($_[0] == 1) {print "Pragma: no-cache\n"; print "Expires: Thu, 01 Dec 1997 16:00:00 GMT\n";}
			if (!$set_key_cookie) {print "\n"} else { print "Set-Cookie: SHOPPILOT_KEY=$key;!EXTENSION! path=/; \n\n";}
	}
}

# format price für Listboxen
sub lfp {
	if (($_[0]=~/\d/) && ($_[0] >= 0)) { ## ist Preis vorhanden?
	my $f = $currency[$g_currencyid][2];
	# <br> Tags raus, wg. Netscape
	$f =~ s/<br>/ /ig;
	$f =~ s/\s*$//;     ## remove trailing blanks
	return &dopformat($_[0],$f);
	} else {return "";}
}

# format price
sub fp {
	if (($_[0]=~/\d/)) { ## ist Preis vorhanden?
	my $f = $currency[$g_currencyid][2];
	$f =~ s/\s*$//;     ## remove trailing blanks
	return &dopformat($_[0],$f);
	} else {return "";}
}

# format price fixed
sub fpf {
	my $f = $currency[$g_currencyid][2];
	$f =~ s/\s*$//;     ## remove trailing blanks
	return &dopformat($_[0],$f,8);
}

# format price for mail
sub fpm {
#	plog "fpm:$_[0]\n";
	my $f = $currency[$g_currencyid][2];
	$f =~ s/<[^>]*>/ /g; ## HTML tags durch blank ersetzen.
	$f =~ s/&euro;/€/;   ## EURO Entity durch Zeichen erstezen
	$f =~ s/&[^;]*;/ /g; ## Sonderzeichen durch blank ersetzen
	$f =~ s/\s*$//;      ## remove trailing blanks

#	plog "fpm:$f\n";
	return &dopformat($_[0],$f,8); ## width = 8
}

# Wert, Format, Vorkommastellen
sub dopformat {
	my $p  = $_[0];
	my $fs = $_[1];
	my $w = $_[2];
	my ($t,$ta,$d,$da); ## tausender Z.,dezimal Z.
	
	
	my $c_name = "";
	my $c_format = "";
	my $c_factor = 1;
	
	
	##die "$c_id, $c_name, $c_format, $c_factor";
	##$g_currencyid = 0;
	##die $g_currencyid;
    
    if (defined &Callback::modify_currency) {
        &Callback::modify_currency($g_currencyid, \@currency);
    }

	$c_factor = $currency[$g_currencyid][3];

	my $h = $currency[$g_currencyid][0];
	my $a = $currency[$g_currencyid][1];
	##die "$g_currencyid, $c_id, $c_factor";
	if ($fs eq '') {
		if ($w) {	
			$p  = sprintf("%$w.2f",$p);
			$p  =~s/\./$DLIM/;  ## Punkt durch Komma oder Punkt ersetzen
		}
#		plog "dopf:$p\n";
		return $p; 
	}
	my $l = "h"; ## Trennzeichen bestimmen
	$fs =~s/($l\.|$l,|$l')?$l(\.|,)$l/#h_/; ## #h_ für Ersetzung (Hauptwaehrung)
	$t= $1;$d= $2;
	$t=~s/h//;$l = "a";
	$fs =~s/($l\.|$l,|$l')?$l(\.|,)$l/#a_/; ## #a_ für Ersetzung (Alternativwaehrung)
	$ta= $1;$da= $2;
	$ta=~s/a//;
# Eingangszahl normieren
	if ($p =~/,\d/) {
		$p =~s/\.//; ## evtl. Tauender Punkt entfernen
		$p =~s/,/\./; ## Komma durch Punkt ersetzen
	} else {
		$p =~s/,//; ## evtl. Tausender Komma entfernen
	}
	my $numc = "0123456789\.";
	$p =~ s/^([^$numc-]*)([$numc-]*)(.*)/$2/; ## Text entfernen und merken
	my $pret = $1; my $postt = $3;

    # Kaufmaennisch runden
	$pa  = round_num($p * $c_factor, 2);
    $p   = round_num($p, 2);
    
    $p = sprintf("%$w.2f",$p);
	if ($t) {$p = inserttz($p,$t);}
	if ($d eq ',') {$p =~ s/\.(\d\d)$/,$1/;} 

	$pa = sprintf("%$w.2f",$pa);
	if ($t) {$pa = inserttz($pa,$ta);}
	if ($da eq ',') {$pa =~ s/\.(\d\d)$/,$1/;} 
	
	## nicht vorkommende Zeichen
	$fs =~ s/A/#Y/; 	$fs =~ s/H/#X/;
	$fs =~ s/#h_/$p/; $fs =~ s/#X/$h/;
	$fs =~ s/#a_/$pa/;$fs =~ s/#Y/$a/;
#	plog "dddd: $pret $fs $postt\n";
	return $pret . $fs . $postt;
}

# fügt Tausender Zeichen ein.
sub inserttz {
	$p = $_[0]; ## Zahl
	$t = $_[1]; ## tausenderzeichen
	my (@v,$x);
	my $i= 0;
	my $tf=0;
	my $l=length($p);
	my $n=$p;$n =~s/ //g;my $dl=length($n);
	if ($n =~ /^-/) { $dl-=1;}  # Minus nicht für 1000er Trenner beruecksichtigen
	while($i < $l) {
		$c = chop($p);
		push(@v,$c);
#		print "xx:$c|$i|$p|@v\n";
		if ($tf) {
			if ((($i - 2) % 3 == 0) && (($dl-1) > $i)){
				push(@v,$t);
		 	}
		}
		if ($c eq '.') {$tf=1; }
		++$i;
	}
	$i=$#v;
	while ($i >= 0) {
		$x .= $v[$i];
		--$i;
	} 
#	print "iz:$x\n";
	return $x;
}


# price to num
sub ptonum {
	   $_[0] =~s/,/\./;   ## Komma durch Punkt ersetzen
	   $_[0] =~ s/\D*(\d*\.{0,1}\d*).*/$1/; ## Text entfernen
	   return $_[0];	
}
  
sub read_sspfile {
	my $sspfile = $_[0];
	## nur einmal einlesen
	if (!defined($SSPFILE{$sspfile})) {
		$SSPFILE{$sspfile} = 1;
		if (stat($sspfile)) {
			read_templ_work($sspfile,0);
		}
	}
}
  
# return PageType 0=normal
#                 1=form
#                 2=form detailseite ohne anzkauen
sub read_templ {
	my $file = $_[0];
	my $testfile = $_[0];
    # siehe unten: my $count = $_[1] + 1;
	# siehe unten: my $sspfile = $_[2]; ## SSP Datei zur Vorlage
    my $iscarttempl = $_[3];
    
#	plog "++++file:$file catalog_home:$catalog_home\n";
	my $regex = $catalog_home;
	$regex =~ s/\./\\./g;
	$regex = "^$regex.*\$";
	if (!($file =~ /$regex/)) {
		plog "E,file_access271-2: $file\n";
		syserr("Error 271-2\n"); ## Zugriffsverusch auf Datei ausserhalb des Katalogs
	}
	$testfile =~ s/$catalog_home//; ## catalog_home entfernen, da .. enthalten sein kann
#	plog "++++testfile: $testfile\n";
	if ($testfile =~ /\.\./) {
		plog "E,file_access271-3: $file\n";
		syserr("Error 271-3\n"); ## Zugriffsversuch mit .. im Pfadnamen
	}
#	plog "++++$file\n";
	my $count = $_[1] + 1;
	my $sspfile = $_[2]; ## SSP Datei zur Vorlage
	@lines = (); ## sollte in aufrufender Funktion als local def.
	if (length($sspfile)) {
		## nur einmal einlesen
		if (!defined($SSPFILE{$sspfile})) {
			$SSPFILE{$sspfile} = 1;
			if (stat($sspfile)) {
				read_templ_work($sspfile,$count);
			}
		}
	}
	my $ret = read_templ_work($file,$count,$iscarttempl);
	if (defined &Callback::after_read_template) {
		&Callback::after_read_template($key,$file,$count);
	}
#	print LOG "@lines\n";
#	plog "ddddd2: $ret\n";

	return $ret
}

sub read_templ_work {
	my $filename = $_[0];
	my $count = $_[1];
    my $iscarttempl = $_[2];
	my $found = 0;
	my $pagetype = 0;
	my $file;
	my ($items_per_line,$lines_per_page);
	my ($inmodule,$loopitem, $looptail); 
	my @ltail =(); 	my @litem =();
 	
	#plog "-1--$file--$count\n";
    if (!open($file, "< $filename")) { 
		plog "E,file_access3349: $filename\n";
		$filename  =~ s/.*((\/|\\).*)$/$1/; ## Pfad abtrennen,um keine Hinweise auf interne Struktur zu geben
        &syserr("23-6 $filename doesn't exist $!\n");
    }  
 LINE: while (<$file>) {
		my $line = $_;
#		plog "+++++ $line";
		if ($loopitem) {
		    if ($line =~ /(.*)<!--spmacro:enditem-->(.*)/) { if (length($1)) { push(@litem,$1);}  ## keine unnötigen Zeilenumbrüche
 			    $loopitem = 0; $looptail=1; if (length($2)) {push(@ltail,$2);}
				if ($#litem >= 0) {
					my $n; for($n=0; $n < $count; ++$n) {push(@lines,@litem);}
				}
				push (@lines,@ltail);
 		    }  ## keine unnötigen Zeilenumbrüche
		    else { push(@litem,$line); }
    		next LINE;
		}
		if ($line =~ /<\s*body/i) { #Nach Ende des Headers aufrufen
			if (defined &Callback::begin_read_template) {
				# liest die Daten bei Adminseiten ein
				my $cnt = &Callback::begin_read_template($key,$file,$count);
				if ($cnt != -1) {
					$count = $cnt;
					$g_user_count = $count;
				}
			}
		}
#		if ($line !~ /\s*#/) { # Komentare nicht prüfen		 
#			if ($line =~ /(.*)<\s*\/body>(.*)/i)  { #Ende von body
#				$line = set_footer($1,$2);
#			}
#		}		 
		if ($inmodule) {
		    if ($line =~ /(.*)-->(.*)/) { $module.=$1; $inmodule = 0; push(@ltail,$2);
				## SSP Hilfsfunktionen laden
				require "Ibossp.pm";
				## Perl Code ausführen
				$module = "package $modulename;\n" . $module . "\nreturn 1;\n"; 
#				plog "++++ $module\n";
				my $out = eval $module;
				syserr("parsing error 123-6 in $filename: $@\n") if $@; ## in case of execution error
			}
			else {$module.=$line;} next LINE;
		}
		if (($line =~ /.*<!--spmacro:(.*)/) && !($line =~/^\s*#/)) {  ## Kein Kommentarzeichen am Anfang erlaubt 
#			plog "$1\n";
# 	z.B.	<!--spmacro:loopitem4.2--> 4 zeilen a 2 Artikel
			if ($1 =~/loopitem(\d*)(\.(\d*))?-->(.*)/) { 
				$items_per_page = 0; ## Anzahl der Items pro Seite
				if (length($4)) {push(@litem,$4);} ## keine unnötigen Zeilenumbrüche
                
                my $_ipp = $1;
                
                if (!$_ipp) {
                    # Auf den hier angegebenen Seiten die Benutzerauswahl ignorieren!
                    if (!$iscarttempl) {
                        # "Artikel pro Seite" im Warenkorb gespeichert?
                        my ($t, $mode) = split(/,/, cart_read_var("_ipp"));
                        if (length($t)) {
                            $_ipp = int($t);
                            plog("D, *** items per page (read from cart) = $_ipp ~ $mode\n");
                        } else {
							if ($count != 0) {
	                            # Weder aus WK noch als Parameter von loopitem angegeben.
		                        # Dann hier den Defaultwert setzen (ist 0 (=alle anzeigen) falls nicht explizit in project.ini angegeben)
		                        $_ipp = $g_itemsperpage_default;
		                    } else { $_ipp = 0; } ## keine Zeilen dann auf jeden Fall 0
                        }
                        
                        # Korrektur für Anzahl Artikel pro Seiten
                        # Normalerweise würden die Anzahl der Artikel als Anzahl von Zeilen benutzt. (loopitem-Wiederholungen)
                        # Bei eingestellter Anzahl von Artikel sollte es dann auch wirklich die Anzahl von Artikeln darstellen.
                        if ($3) {
                            if ($mode eq 'items') {
                                $_ipp /= $3; # "forward-Korrektur" für die Multiplikation im nächsten if-Block
                            }
                        }
                    }
                }
                
				if ($_ipp > 0) { 
				   if ($3) { $items_per_line = $3;}
				   else  {$items_per_line = 1;}
				   $lines_per_page = $_ipp;
				   $items_per_page = $items_per_line*$lines_per_page;
				   if (($count - $prod) > $items_per_page) { 
						$count = $lines_per_page; } else ## emuliert ceil-Funktion
						{$count= int(($count - $prod)/$items_per_line - 0.1) + 1;}
				}
#				plog "$count $prod $items_per_page $items_per_line $lines_per_page\n";

			    $loopitem = 1;
				next LINE;
			}
#module
			if ($1 =~/module\((\w*)\)(.*)/) {
				$inmodule = 1;
				$modulename = $1;	   
				$module=$2; ## Rest der Zeile
			}

#include (ipl = cgi Verzeichnis, htm? = catalogverz.)
			if ($1 =~/include\((.*\.(ipl|htm.?))(,[\$\w|\d|\:]*)?\)-->(.*)/) {
                my $bIsHtml = 0;
                my $bLoadFile = 1;
				my $a=$1;
				$line = $4; ## Rest der Zeile
				if ($2 =~ /htm.?/) {
                    $a = "$catalog_home/$a";
                    $bIsHtml = 1;
                } else {
                    $a= $1;
                }
				my $res = 1;
		        if ($3) { # there is a condition
					my $qualifier = $3;
					$qualifier =~s/^,//;
					if  ($qualifier =~ /^\$/) { #Variable
						 $res = eval($qualifier);
					} else { # Funktionsname
						$qualifier = '&' . $qualifier;
						$res = eval($qualifier);
					}
				}
				if ($res) {
                    if (!$bIsHtml) { ## HTML-Dateien dürfen beliebig oft eingebunden werden!
                        if ($INC_IPL{$a}) { # geladene Dateien nicht erneut laden
                            # Wurde schon geladen!
                            $bLoadFile = 0;
                            #plog("D, spmacro:include - skip reload: $a\n"); # Nicht loggen, das fuehrt je nach Shop zu einer Verdopplung der Log-Ausgaben
                        }
					   $INC_IPL{$a} = 1;
                    }
                    
                    if ($bLoadFile) {
                        read_templ_work($a,$count);
                    }
			    }
			}
			if ($1 =~/pagetype\((\d*)\)/) {
				$pagetype = $1;	   
				$line = $3; ## Rest der Zeile
			}

  		}
		if ((!$inmodule) && (!$loopitem) ) {
            if ($file =~ /\.ipl$/) {
                if ($line =~ /^\s*$/) {
                    ## Zeile besteht nur aus Sonderzeichen... Nicht ausgeben.
                    next LINE;
                }
            }
            push(@lines,$line);
        }
 	}
	push(@lines,@ltail);
	close($file);
#	plog "ddddd: $pagetype\n";
	return $pagetype;
}

##################################################################
# Funktionen für SSP
#

# führt SPSP-Macro aus $_ enthält aktuelle Zeile
sub domacro {
	my $itemnr  = $_[0];
	my $noitems = $_[1];
	my $vitemnr = $_[2];
	my $novitems= $_[3];
	my $iteration=$_[4]; ## zeigt Artikelauflistung an 1 für items 2 für WK

	my $retvalue = 0;

    while (/__(\w+)::(\w+)(\(([,\-\w]+)\))?__/) { ## Macros: $4 enthält Parameter
			my $ln = $_;
	  	    $g_xp = "";
			my $c="$1\:\:$2";
#			print LOG " $ln\n$c($4)\n";
			my @params;
			if (length($4)) { ## Identifier mit Parameter
		    	 push(@params,$4);
			}
			if ($iteration) {
#				print LOG "xxxxxxxxxx: $i_itemcnt|$itemnr|$c|$sspcount{$c}\n";
				if ($sspcount{$c}) {
					++$itemnr;
					if ($iteration == 1) {
						++$i_itemcnt;
						setStatusi();
						$novitems =  $#sitem_id;
					} else {
						setStatuswk(); 
					}
					$retvalue = 1;
				} 
				# ret ungleich "noinc" itemcnt erhöhen
				# ret "noinc" itemcnt nicht erhöhen

 			    push(@params,$itemnr,$noitems,$vitemnr,$novitems);
		
				my $status = &$c(@params);
				if ( $ssp::noinc ne $status ) {
					++$sspcount{$c};
				}
#				print LOG "iter $c xxxxxxxxxx: $status |$_\n";
				
			} else {
 			    push(@params,$itemnr,$noitems,$vitemnr,$novitems);
				my $status = &$c(@params);
#				print LOG "noiter $c xxxxxxxxxx: $status |$_\n";
			}
			$_ = $ln;
            s/__(\w+)::(\w+)(\(([,\-\w]+)\))?__/$g_xp/;  ## Durch Ausgabe ersetzen
    }
	return $retvalue;
}

# Textausgabe anstelle eines Macros
sub mprint {
  $_ = $_[0];
  $g_xp .= !IBOSTATIC_MAKE_STATIC!; ## in globaler Variable ablegen
}

# Formvar ablegen
# $_[0] eindeutiges Kennzeichen
sub cart_put_formvars {
	cart_form("_" . $_[0]);
}

# Formvar lesen
# $_[0] eindeutiges Kennzeichen
sub cart_get_formvars {
	my $name = $_[0];
	my $cart=$temp_cart_dir . "/" . int($key); ## Security RISK $key muss int werden
#	plog "cart $cart\n";
	refresh_form($cart,"_" . $name);
}

#sub GetNewKey {
#	$_ = $host; my $ak = $host;
#	if (/\d+\.\d+\.\d+\.\d+/) { $ak =~ s/(\d+\.\d+)\.\d+\.\d+./$1/;
#	} else {  $ak = reverse($_); $ak =~ s/(\w+\.\w+)//; }
# zusätzlicher Key aus Hostnamen, wobei nur die ersten beiden
# Elemente berücksichtigt werden
#	return int($acttime - 723346756) . unpack("%16i",$ak); #!cdoption1!
#}


sub GetClientKey {
	my $myhost;
	my $sldn = $host; ## globale Var
	$sldn =~ s/^.*\.(\w+\.\w+)$/$1/; ## zusätzlicher Key aus Hostnamen, wobei nur die letzten beiden Elemente berücksichtigt werden
    if ( ( (length($g_hostip)) && !('!CHECKIPEDN!' =~ /$sldn/ ) )  || !length($sldn) ) {
		$myhost = $g_hostip;
		$myhost =~ s/(\d+\.\d+)\.\d+\.\d+/$1/; ## wg. AOL nur die ersten beiden Zahlen
	} else {
		$myhost = $sldn; 
	}

	my $sum;
	for (my $i=0; $i < length($myhost); ++$i) {
		$sum += $i * unpack("%C",substr($myhost,$i,1));
	}
	$sum =  10127 + (($sum*131) % 89131);
#    plog "D,$myhost, clientkey: $sum\n";
    return $sum; 
}

sub GetNewKey() {
    return $key if ($gNewKeyGenerated);
	srand(time ^ ($$ + ($$ << 15)));
	NEXT_TRY:
	my $newkey = int(rand(9000000000)) + 1000000000 . GetClientKey(); #!cdoption1!
	if ( -e ($temp_cart_dir . "/" . $newkey)) {
		plog "D,WARNING: $pgid DUPLICATE KEY GENERATED $newkey\n";
		goto NEXT_TRY;
	} # else {
#		plog "D,UNIQUE KEY GENERATED $newkey\n";
#	}
#	plog "OldKey:$key  NewKey: $newkey\n";
    # nur neu setzen falls Ibossp schon eingebunden wurde!
    # Andernfalls wird die Variable eh korrekt gesetzt, sobald Ibossp eingebunden wird.
	if (defined($ssp::xxsession)) { 
        $ssp::xxsession = $newkey;
    }
    $gNewKeyGenerated = 1;
	return $newkey;
}

# Cache für ungültige Sessionids.
# Damit kann IsSessionValid auch zb in stdall benutzt werden,
# ohne dass dann alle Prüfungen in der Funktion mehrmals komplett durchlaufen werden. 
my %INVALIDSESSIONIDS = (); 
# bei abgelaufenen Sessions 0 zurückgeben
sub IsSessionValid {
	my $mykey = $_[0];
    
    # Zunächst den Cache prüfen, falls diese Funktion schonmal aufgerufen wurde.
    if ($INVALIDSESSIONIDS{$mykey}) {
        return 0;
    }
    
	my $stio = "!SESSTIMEOUT!";
	if ($stio =~/^(\d+)([mh]?)/) {
		if ($2 eq 'm') { ## Minuten
			$stio = $1*60;
		} else {
			$stio = $1*3600;
		}
	}
	my $timeout = $_[1] || $stio;
#	plog "D,1 key: $key $mykey\n"; 

	if ($mykey == 4711471147) {return 1;}  ## Staticbuilder	
	if (length($mykey) != 15) { ## Länge prüfen 
        $INVALIDSESSIONIDS{$mykey} = 1; ## Fehlerhafte Ids cachen
        return 0;
    }  
	$mykey =~ /^(\d{10})(\d{5})/;
	my $t = $1; ## Zufall aus Session
	## ist der Host identisch (Clientkey) ?
	my $ck = $2;
#	plog "D,CLIENTKEY: $ck \n";
	my $actck =  GetClientKey();
	if (($ck != $actck) && ('!CHECKIP!' eq 'on')) {
		plog "D,cmd,key: $args[0],$mykey wrong clientkey $host ($g_hostip): $ck expected $actck timeout($timeout):" . ($timeout-$t) . "\n"; 
        $INVALIDSESSIONIDS{$mykey} = 1; ## Fehlerhafte Ids cachen
		return 0;
	}
    
    ## check-session-cookie =<off (Standard)|on>
    ## Prüft die Sessionid mithilfe des im Browser gespeicherten Session-Cookies.
    ## Wenn diese Option aktiviert ist, kann eine bestehende Session nur von dem Client aus verwendet werden, auf dem das entsprechende Session-Cookie gesetzt wurde, sprich die Session gestartet wurde.
    ## Eine "Entführung der Session" durch andere Clients wird hiermit nahezu unmöglich.
    ## Aus diesem Grund kann man das Session-Timeout auch wesentlich höher ansetzen sofern diese Option aktiv ist.
    ## !!! Dies ist eine inoffizielle Funktion !!!
    ## Sie darf nur verwendet werden, wenn die SSL-Seiten unter der gleichen Domain laufen wie der Rest des Shops.
    ## Andernfalls ist eine Bestellung unmöglich!
    if ('!CHECKSESSIONCOOKIE!' eq 'on') {
        { ## Prüfen, ob die im Cookie gespeicherte Session-ID zur Session-ID passt die per Get übergeben wurde
            if (!$g_key_cookie || ($g_key_cookie != $mykey)) {
                plog "D,key: no valid sessionid in session cookie. mykey=$mykey, key_cookie=$g_key_cookie\n"; 
                $INVALIDSESSIONIDS{$mykey} = 1; ## Fehlerhafte Ids cachen
                return 0;
            }
        }
    }
    
	## überschreibt vordefiniertes Sessiontimeout
	## LiveView-Korrektur (Timeout immer 24h)
	## Grund: Accesstime ist bei Dateien auf FAT32-Platten nicht komplett gültig
	## Es wird immer die Zeit 00:00:00 zurückgegeben...
	if ($liveview) { $timeout = 24 * 3600; }
	if ($timeout) {
		## letzter Zugriff merken
		my $lastaccess =  $g_cart_lastaccess;
		if (!$g_cart_lastaccess) {
			$lastaccess = (stat("$temp_cart_dir/$mykey"))[9]; ## last modification time
		}
		my $diff = time() - $lastaccess;
#		plog "D,TIME: diff: $diff la:$lastaccess ti:$timeout wk: $t \n"; 
		if ($diff > $timeout) {
			plog "D,key: $mykey session expired timediff: $diff la:$lastaccess ti:$timeout wk:$t\n"; 
            $INVALIDSESSIONIDS{$mykey} = 1; ## Fehlerhafte Ids cachen
			return 0; ## abgelaufen
		} else {
		    return 1;
	    }
	}
	return 1;
}



sub checkip {
  my @a = split('.',$g_hostip);
  my $adr = ((($a[0] * 256) + $a[1])* 256 + $a[2])*256 + $a[3];
  if (($adr < !IPSTART!) || ($adr > !IPEND!)) {
	&syserr("145 IP $g_hostip not allowed.<br>class 3: webmaster notify\n"); 
  }  
}

#für Logdatei quoten
sub quotl {
	my $x = $_[0];
	$x =~s/\\/\\\\/g; ## Quote durch Doppelquote
	$x =~s/,/\\,/g;   ## Komma durch Quote Komma ersetzen
	$x =~s/\n/\\n/g;  ## Newline  durch Quote n ersetzen
	$x =~s/\r/\\r/g;  ## CR durch Quote r ersetzen
	return $x;
}

#für DB quoten
sub qdb {
	my $x = $_[0];
	$x =~s/'/''/g;	  ## Quote durch Doppelquote
	$x =~s/\\/\\\\/g; ## Backslash durch Doppelbackslash
	$x =~s/"/\"/g;	  ## Doppelte Anführungszeichen im Text

	return $x;
}

#für für HTML Attribzute quoten
sub qat {
	my $x = $_[0];
	$x =~ s/<[^>]*>//g; ##HTML entf.
	$x =~s/"//g;	    ## Doppelquote entf.
	return $x;
}

sub work_variants {
	$_ = $_[0];	
	my $match = 0;
	if (/$ph_vanzkaufen/o) { if ($v_ak) {++$v_itemcnt; setStatusv();} ++$v_ak;
			$match = 1;
			if ($v_itemcnt <= $#sitem_id) {
				my $article = $itemid[$sitem_id[$v_itemcnt]];
				my $text= "<input name=\"a__$article\" value=0 size=\"4\" $tagend>"; 
				$_ =~ s/$ph_vanzkaufen/$text/;
	        } else { $_ =~ s/$ph_vanzkaufen//; }
	}
	if (/$ph_vproduct/o) { if ($v_pd) {++$v_itemcnt; setStatusv();} ++$v_pd;
			$match = 1;
			if ($v_itemcnt <= $#sitem_id) {
				my $text = $idescription[$sitem_id[$v_itemcnt]];
				$_ =~ s/$ph_vproduct/$text/;
	        } else { $_ =~ s/$ph_vproduct//; }
	}
	if (/__$ph_vprice\__/o) { if ($v_pr) {++$v_itemcnt; setStatusv();} ++$v_pr;
			$match = 1;
			if ($v_itemcnt <= $#sitem_id) {
				my $vxarticle = $itemid[$sitem_id[$v_itemcnt]];
				my $price = fp(@$ph_price[$sitem_id[$v_itemcnt]]);					   	
				$_ =~ s/__$ph_vprice\__/$price/;
	        } else { $_ =~ s/__$ph_vprice\__//; }
	}
	if (/__$ph_vartnr\__/o) { if ($v_an) {++$v_itemcnt; setStatusv();} ++$v_an;
			$match = 1;
			if ($v_itemcnt <= $#sitem_id) {
				my $text = $itemid[$sitem_id[$v_itemcnt]];
				$_ =~ s/__$ph_vartnr\__/$text/;
	        } else { $_ =~ s/__$ph_vartnr\__//; }
	}
#--- Varianten 
	foreach my $i (@extsitemname) {
		if (/__v$i\__/) {
			$match = 1;
			if ($v_itemcnt <= $#sitem_id) {
#						plog "xxxx: $i |$vvalue{$i}| $_ \n";
				if ($vcount{$i})  {++$v_itemcnt; setStatusv();}
				++$vcount{$i};
				$_ =~ s/__v$i\__/$vvalue{$i}/;
			} else {$_ =~ s/__v$i\__//;}
		}
	}
	return ($_,$match);
}

## erzeugt globales filehandle CART
## Falls WK nicht existiert wird er angelegt
sub open_new_cart {
	my $cart = $_[0];
    my $err = $_[1];
	openCart("<", $cart) 
	  || (openCart(">", $cart) && chmod(0666,$cart))
	  || mkdir ($temp_cart_dir,0x1ff) 
	  || (openCart(">", $cart) && chmod(0666,$cart))
	  || &ack_sys_err("$err $cart can't create cart in directory. $script_home/$temp_cart_dir $!\n"); 
}

sub shop_control {
   my $x = $_[0];
   my $z = "__ShopControl::printateob__\n"; ## Print at end of body
   $x =~ s/(<\/body>)/$z$1/i;
   return $x;	
}

#sub set_footer {
#	$pre = $_[1];
#	$post = $_[2];
#	my @text = ("Shopsystem ShopPilot","Powered by ShopPilot","Onlineshop Software ShopPilot","Shoplösung ShopPilot","Internetshop ShopPilot","Shopsoftware ShopPilot");
#	my $index = (!LICENSEKEY2!)% scalar @text;
#	my $index2 = (!LICENSEKEY2! + 3)% scalar @text;
#	my $year = localtime(time)[5] + 1900;
#	return "$pre<div id="shoppilot_footer" style=\"text-align:center;\"><a title="$text[$index2]" style=\"font-size:8px;\" href=\"www.shoppilot.de\">$text[$index] $year</a></div></body>$post";
#}


# gequotete Formulardaten wieder entquoten  z.B. zum Abspeichern in der DB
sub deqform {
	my $value = $_[0];
	$value =~s/&lt;/</g;
	$value =~s/&gt;/>/g; 
	$value =~s/&quot;/"/g;
	$value =~s/&#39;/'/g; 
	return $value;
}

# Formulardaten für Ausgabe (auf einer HTML Seite) quoten
sub qform {
	my $value = $_[0];
	$value =~s/</&lt;/g; 
	$value =~s/>/&gt;/g;
	$value =~s/"/&quot;/g; 
	$value =~s/'/&#39;/g;
	$value =~s/\[br\]/<br\/>/g;
	$value =~s/\[b\]/<b>/g;
	$value =~s/\[\/b\]/<\/b>/g;
	$value =~s/\[i\]/<i>/g;
	$value =~s/\[\/i\]/<\/i>/g;
#	$value =~s/__/&#95;&#95;/gs;
	return $value;
}

# Formulardaten (raw) oder Daten aus URL für Ausgabe quoten
sub qrawf {
	my $value = $_[0];
	$value=~s/%27/&#39;/ig;	
	$value=~s/%22/&quot;/ig;	
	$value=~s/%3C/&lt;/ig;    
	$value=~s/%3E/&gt;/ig; 
	return $value;   
}

# gequotete URL-Daten wieder entquoten  z.B. zum Abspeichern in der DB
sub deqrawf {
	my $value = $_[0];
	$value=~s/&#39;/%27/ig;	
	$value=~s/&quot;/%22/ig;	
	$value=~s/&lt;/%3c/ig;    
	$value=~s/&gt;/%3e/ig; 
	return $value;   
}

# Shop-Domain mit benutzerdef. Feld XDOMAIN des akt. Händlers überschreiben
sub override_domain {
	if (!USEMERCHDOMAINS!) {
		if (defined $h_XDOMAIN && length($h_XDOMAIN)) {
			my $newurl = $h_XDOMAIN;
			if ($newurl !~ /^https?:/) { $newurl = "http://" . $newurl; }
			$main::script_home =~ s|^(https?://[^/]+)|$newurl|;
			$main::catalog_abs =~ s|^(https?://[^/]+)|$newurl|;
            $main::xxpath =~ s|^(https?://[^/]+)|$newurl|;
		}
        # Secure Webserver überschreiben
        if (defined $h_XDOMAINSEC && length($h_XDOMAINSEC)) {
			my $newurl = $h_XDOMAINSEC;
			if ($newurl !~ /^http[s]?:/) { $newurl = "https://" . $newurl; }
			$main::sec_script_home =~ s|^(http[s]?://[^/]+)|$newurl|;
			$main::sec_catalog_abs =~ s|^(http[s]?://[^/]+)|$newurl|;
            $main::xxspath =~ s|^(http[s]?://[^/]+)|$newurl|;
		}
	}
}

# Eigene Behandlung für Scriptfehler (alles was per zu einem 'die' führt)
# $msg beinhaltet die Fehlermeldung, weitere Infos werden in Ibolib ausgelesen und ausgegeben
sub dieerr {
    my $msg = shift;
    require "Ibolib.pm"; 
    Ibolib::process_signal_die($msg, $m_errorlog);
}	

sub get_sessionid_from_cookie {
    my $res = 0;
    
    if ($ENV{'HTTP_COOKIE'}) {
        my @cookies = split(/;/,$ENV{'HTTP_COOKIE'});
#		plog "yyy1:@cookies\n";
        foreach $cooky (@cookies) {	
            my ($cname,$cvalue) =	split(/=/,$cooky);
#			plog "yyy2:$cooky $cname $cvalue\n";
            if ($cname =~ /SHOPPILOT_KEY/) {
                $res = $cvalue; 
                last;
            }
        }
    }
    
    return $res;
}

sub round_num {
    my $num = $_[0]; # Zu rundende Zahl
    my $fractional_digits = $_[1] || 2; # Gewuenschte Anzahl an Nachkommastellen
    
    my $neg = 0;
    if ($num < 0) {
        $num *= -1.;
        $neg = 1;
    }
    
    # Auf Cent umrechnen
    $num *= 10**$fractional_digits;
    
    # Kommen Nachkommastellen?
    # Das waeren dann mehr als 3 Nachkommastellen in der ursprünglichen Zahl.
    # Falls die 3. Nachkommastelle >= 5 ist muss aufgerundet werden, sonst abgerundet.
    if ($num =~ /\.(\d)/) {
        my $c = $1;
        $num =~ s/\.\d*//;
        if ($c >= 5) {
            $num++;
        }
    }
    
    # Auf Euro umrechnen
    $num /= 10**$fractional_digits;
    
    if ($neg) {
        $num *= -1.;
    }
    
    return $num;
}

# wird benötigt, um in externen Modulen Module im main Context nachzuladen
sub mod_loader {
	require $_[0];
}

!PAYPAL_EXPRESS_CHECKOUT!		   
		   
