#!/usr/bin/perl
#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatsich durch
#! ein Programm erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
# 
#! 
#! Copyright (c)  2000,2001, 2002 by Ingenieurbüro Ophüls, All rights reserved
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
$mailprog      = '/usr/lib/sendmail'; # Ihr Mailprogramm
$temp_cart_dir = './cart';  # Warenkorbverzeichnis 
#!---------------------------------------------------------

#$IBOShop_version = "e 1.5.10b2";
$IBOShop_version = 'e ' . '2.10.01';

require 5.000;			## This script requires perl version 5.000 or higher
$|=1;			   		## Don't buffer output

$called_by_cgi = 0; ## default Einstellung für Offline Betrieb; für Debug = 1

## wird bei release entfernt
use CGI::Carp qw(fatalsToBrowser); ##use strict;
#use strict;

# Online related
$script_home	   = 'http://127.0.0.1:81/cgi-bin'; ## absolute URL
$sec_script_home   = 'https://shoppilot.de/mein-server/cgi-bin';
$r_s_h		       = '../cgi-bin';    ## relative URL
$catalog_home	   = '../tabshop_wa';
$catalog_abs	   = 'http://127.0.0.1:81/tabshop_wa';
$sec_catalog_abs   = 'https://shoppilot.de/mein-server/tabshop_wa';  
$xxpath			   = "$script_home/iboshop.cgi";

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
$ph_reference = "__seite__";       ## reference to an other page
$ph_detail = "__detail__";      ## reference to detail page
$ph_detail2 = "__xdetail__";     ## reference to detail page raw
$ph_dimage = "__dimage__";      ## product	detail image
$ph_dtext = "__dtext__";       ## product	detail text
$ph_ebene1= "__ebene1__";		 ## first index level
$ph_suchen= "__suchen__";		 ## search form
$ph_xsuchen="__xsuchen__";

$ph_xformcart = "__xformcart__"; ##Placecart für MultiFormulare

$ph_tax	= "__steuer__";
$ph_tax_text = "__steuertext__";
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
$ph_ergaenz1 ="__ergaenz1__";  ## Ergaenzungstext 1
$ph_ergaenz2 ="__ergaenz2__";  ## Ergaenzungstext 2
$ph_delwk    ="__wkloeschen__";## Warenkorb loeschen
$ph_anzkaufen="__anzkaufen__"; ## Inputfeld für Anzahl
$ph_login ="__login__";
$ph_xlogin ="__xlogin__";


$ph_vanzkaufen="__vanzkaufen__"; ## Inputfeld für Anzahl bei Varianten
$ph_vproduct="__vprodukt__"; ## Produktbeschreibung bei Varianten
$ph_vprice="vpreis";         ## Preis für Varianten 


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

$ph_xxsession = "__xxsession__";
$ph_xxpath = "__xxpath__";
$ph_xxpgid = "__xxpgid__";
$ph_artnr  = "__artnr__";

$ph_ergaenz3 ="__ergaenz3__";  ## Ergaenzungstext 3
$ph_ergaenz4 ="__ergaenz4__";  ## Ergaenzungstext 4
$ph_stafm1   ="__stafm1__";    ## Staffelpreise
$ph_stafp1   ="stafp1";
$ph_stafm2   ="__stafm2__";
$ph_stafp2   ="stafp2";
$ph_stafm3   ="__stafm3__";
$ph_stafp3   ="stafp3";
$ph_stafm4   ="__stafm4__";
$ph_stafp4   ="stafp4";


$ph_minder	= "__minder__";
$ph_minder_text = "__mindertext__";

$ph_zahlungsart        = "__zahlart__";
$ph_zahlunradio        = "__zahlartradio__";
$ph_zahlungsart_text   = "__zahlarttext__";
$ph_zahlungsart_betrag = "__zahlartbetrag__";
$ph_zonen              = "__zonen__";

$pm_hid    = "hid";
$pm_name   = "hname";
$pm_zusatz = "hzusatz";
$pm_logo   = "hlogo";
$pm_url    = "hurl";
$pm_imp    = "himpressum";

$ph_favhinzu = "__favhinzu__";
$ph_favloesch= "__favloesch__";
$ph_xfavaufr = "__xfavaufr__";

$ph_wkcheck = "__wkcheck__";

$ph_tab ="__tab__";
@TD = ("tab/tab_left.gif","tab/tab_left_act.gif","tab/tab_topleft.gif","tab/tab_topleft_act.gif","tab/tab_top.gif","tab/tab_top_act.gif","tab/tab_topright.gif","tab/tab_topright_act.gif","tab/tab_right.gif","tab/tab_right_act.gif","#EEEECC","#006699","Arial, Helvetica, sans-serif","Arial, Helvetica, sans-serif","11px","11px","#000000","#FFFFFF","10px","10px","10px");

$ph_xchgsubcat = "xchgsubcat"; ## Nach Subkatalog 4 wechseln mit __xchgsubcat4__

#extenstion item name
@extitemname=('XSHIPPING','ITEMTYPE'); ## Liste
#extenstion item name (Subkatalog)
@extitemexname=('idescription','xdtemplate','xddescription'); ## Liste
#extenstion user name (Subkatalog)
@extusername=('ZAHLUNGSART','LIEFERZONE','LVORNAME','LNAME','LSTRASSE','LORT','LPLZ','LLKZ','NOCOOKIE','NOFAVORDER','XCSTORE','XCCLEAR'); ## Liste
#extenstion subitem name
@extsitemname=('ITEMTYPE'); ## Liste

#internal item name
@intitemname=($ph_price,$ph_stafp1,$ph_stafp2,$ph_stafp3,$ph_stafp4);

$KZGS = "_GS_";  ##Kennzeichen Gutschein (Gift Voucher)
$unknown = 999999; ##unbekannte Zahlungsart
$g_wkprodsum = 0;  ##produkt summe

@globalitemlistnames = ($ph_price,$ph_stafp1,$ph_stafp2,$ph_stafp3,$ph_stafp4,
"iimage","idescription","ustsatz","idtext","izusatz","ergaenz1","ergaenz2","ergaenz3","ergaenz4",
"istafm1","istafm2","istafm3","istafm4","iliste1","iliste2",
"page_items","ref_pages","itemid","ipagenr","ldescription","llistid"); 
push(@globalitemlistnames,@extitemname);
push(@globalitemlistnames,@extitemexname);

@globalpagelistnames= ("ppagenr","parent_pagenr","pdescription","template","pimage","ptitle","picon");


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
#
#   admin reqests
#	logdown
###########################################################################

@requests=( 'index','showcart','shownavi','jsmenu','sshowidfr','showidfr','showd','showwk',
			'show','chgcart','placecart','order','search','delwk','logdown','login',
			'favadd','favdel','chgzahl','chgzone','logoff','udc_','impressum', 'get', 'sbuild', 
			'smail','esd');

#Field Delimiter in Database 
$FD  ="!_!";    
#Value/Name	Delimiter
$VND ="=";
#Command Line Field Delimiter
$CLD =",";
$secflag="secure";

$liveview = 0;
if ($ENV{'SERVER_SOFTWARE'} =~ /LiveView HTTPD.*/) {
	$script_home	   = 'http://127.0.0.1:81'; 
	$sec_script_home   = $script_home;
	$r_s_h			   = '';    
	$catalog_home	   = '.';
	$liveview	       =  1;
}

$shoplog            = '.' . '/shoplog.txt';      ## logfile
$temp_shop_log		= "temp-shoplog.txt";  ## temporaere Datei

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


$input =""; $host =""; $browser = "";
clear_globals();

####### check request method ############################################################
# test request method
if ($ENV{'REQUEST_METHOD'}) { ##online
  if (($ENV{'REQUEST_METHOD'} ne 'POST') && ($ENV{'REQUEST_METHOD'} ne 'GET')) {
     exit (101);
  } else {
     $called_by_cgi = 1; ## we are working with a web server
  }
  if ($ENV{'REQUEST_METHOD'} eq 'POST') { 
     read(STDIN, $input, $ENV{'CONTENT_LENGTH'} );
#	 plog "POST:$input\n";
	 require "Ibocart.pm"; split_post_data();
  }
  $host = $ENV{'REMOTE_HOST'};$host =~ tr/,/ /;  ## ',' nach ' ',wg. logfile
  $browser = $ENV{'HTTP_USER_AGENT'}; $browser =~ tr/,/ /;  ## ',' nach ' ',wg. logfile
}  else   {	    ## for debug purpose only
  $input=$ARGV[1];
  $host = "localhost";
  $browser = "unknown";
}

#### check offline command options ######################
#
@catline=();
if (!$called_by_cgi) {  ## offline
	for (my $i=1; $i <= $#ARGV; ++$i) {
		$_ = $ARGV[$i];
		if (/^-o/) {printf LOG "$_\n"; $_ =~ s/-o//;
				open(STDOUT,">".$_) || die "Can't redirect stdout";
		}
		if (/^-c/) { $_ =~ s/-c//; @catline = split(/\n/,$_);}
		if (/^-d/) {  ##data	- templates/images
			printf LOG "$_\n" ; $_ =~ s/-d//;$catalog_home = $_;
		}
	}
	foreach my $i (@catline)  { printf LOG  "$i\n";}
} else {
###### test open database #####################################################
# 
#	open(DATA, "<$catalog") 
#		|| open(DATA, ">$catalog") 
#			 ||  &syserr("4 $catalog doesn't exist and I can`t create it $!\n"); 
#	close(DATA);
}



# common Logo
#$logotxt  ="<CENTER><TABLE BORDER=0 COLS=2 WIDTH=250><TR><TD>" .
#           "<CENTER><IMAGE SRC=\"iboislog1.gif\" BORDER=0 HEIGHT=37 WIDTH=116></CENTER>" .
#           "</TD><TD><FONT FACE=\"Arial,Helvetica\"><FONT SIZE=-2>Copyright <A HREF=\"http://www.bitwerk.net/ibo\" TARGET=\"_new\">Ingenieurb&uuml;ro " .
#           "Oph&uuml;ls</A> 1997, 1998<BR>All rights reserved</FONT></FONT></TD></TR></TABLE></CENTER>";
$logotxt  ="<small>ShopPilot Enterprise</small>";

###### validate request type #####################################################
# wegen Suche searchxx+yyy+zz (ARGV[0] = searchxx,ARGV[1] = yyy, ...)
if ($called_by_cgi) {
if (defined($ARGV[1])) {$ARGV[0] .= '+' . $ARGV[1];}
if (defined($ARGV[2])) {$ARGV[0] .= '+' . $ARGV[2];}
}
$QUERY = $ENV{'QUERY_STRING'} || $ARGV[0]; ## gloable Variable

###########################################################

# check valid args
@args=split(/$CLD/,$QUERY);

#zusätzliche Argumente über GET
if (($#args > 3)  && ($ENV{'REQUEST_METHOD'} eq 'GET')){
   $input = join(',',@args[4..$#args]); ## wie Post behandeln
   require "Ibocart.pm"; split_post_data();
}

#print LOG ("D,RAW:A1:$ARGV[0] A2:$ARGV[1] A3:$ARGV[2] A4:$ARGV[3] QS:$ENV{'QUERY_STRING'}\n");
#print LOG ("D,$ENV{'REQUEST_METHOD'},QUERY:$QUERY,Input:$input\n");
#print LOG ("D,cookie:$ENV{'HTTP_COOKIE'}\n");
 
my ($nokey,$set_key_cookie);
$key = 0; ## Sessionidentifikation
$userid = ""; ## druch Cookie
$h_id =0;    ## Händlerid durch Aufruf

$ebenerc_text;  ## Ergebnisvar. für ebenerc

if ($args[1]=~/ID/) {$h_id=$args[1];$h_id=~s/^ID//;$key=0;} ## Haendlerid  (num)
else {$key =int($args[1]);}         ## user key
$rawkey = $args[1]; ##für Zahlungssysteme in ibocart

my ($cname,$cvalue,$cooky,@cookies);

if ($key == 0) {        ## noch kein Key, versuche aus Cookie zu ermitteln
	$nokey = 1;
	if ($ENV{'HTTP_COOKIE'}) {
		@cookies = split(/;/,$ENV{'HTTP_COOKIE'});
#		plog "yyy1:@cookies\n";
		foreach $cooky (@cookies) {	($cname,$cvalue) =	split(/=/,$cooky);
#			plog "yyy2:$cooky $cname $cvalue\n";
			if ($cname =~ /SHOPPILOT_KEY/) {$key = $cvalue; last;};
		}
	} ##  neuen Wert bilden
#	plog "yyy:$key\n";
# Testen ob die Session schon älter als 24h ist
	if (($key == 0)   ) {    ## auch kein vorhanden COOKIE
		$key = GetNewKey(); $set_key_cookie = 1; ## neues COOKIE setzen
	}
} else { ## key vorhanden, ist er vielleicht zu alt ?
    if (!IsSessionValid($key)) {
		$key = GetNewKey(); $set_key_cookie = 1; ## neues COOKIE setzen
		$nokey = 1;
	}
}


if ($ENV{'HTTP_COOKIE'}) {
		@cookies = split(/;/,$ENV{'HTTP_COOKIE'});
		foreach $cooky (@cookies) {	($cname,$cvalue) =	split(/=/,$cooky);
			if ($cname =~ /SHOPPILOT_USERID/) {$userid = $cvalue; last;};
		}
} ##  neuen Wert bilden
#plog "yyy:$ENV{'HTTP_COOKIE'} ::--$set_key_cookie\n";

require "Ibodata.pm";

#plog "-+uhk+$userid-+-$h_id-+-$key|$nokey\n";
#für Händlerwechsel mit Logoff
$h_id_on_logoff = $h_id;
# userid und haenlderid aus warenkorb lesen
if (!$nokey ) { # Warenkorb vorhanden
#	plog "Warenkorb vorh\n";
    get_cart();
	$userid=$my_login;
} else { ## kein Warenkorb
		if ($userid ne "") { ## erster Aufruf mit User Cookie aktiv
#			plog "(userid vorh nokey )\n";
			if (isuserallowed($userid)) {$my_haendlerid=$u_haendlerid[0];}
			else {$userid="";} ## nicht ueber Cookie erlaubt
			get_cart(); #Händler eintragen
	   } else {  ## erster Aufruf ohne Cookie und ohne Key
#			plog "userid leer nokey\n";
			get_cart(); #Händler eintragen
	   }
}

#plog ("-+uhk+$userid-+-$h_id-+-$key|$my_haendlerid\n");
# ist es der richige Haendler ?
if ($my_haendlerid != $h_id && ($my_haendlerid != -1)) { ## falscher Haendler ?
			$userid="";
}

## Subkatalog einstellen z.B. iboshop.cgi?show40,3595578461,,,subcat=0
if (defined ($FORM{subcat})) {
	my $subcat = $FORM{subcat};
	$gsubcat_selected = get_subcat($subcat);
	require Ibossp;
	ssp::cart_write_var("subc",$gsubcat_selected);	
} else {
	$gsubcat_selected = get_subcat();
}
@SCATLANG = (0,0,0,1,1,);

# Sprache für den Ausgwählten Subkatalog ermitteln
$lng = $SCATLANG[$gsubcat_selected - 1] || "0";  ## globale Sprachvariable
#plog ("subcat: $gsubcat_selected, language: $SCATLANG[$gsubcat_selected - 1] $lng\n");

$DLIM = $RES{"$lng-TEXT050"}; ## Dezimalzeichen



#plog ("D,userid:$userid,h_id:$h_id,key:$key\n");

$prod =$args[2]; ## produkt id oder Artikeloffset (bei Seiten)
$poffs=$args[3]; ## offset für addfav und placecart
## produkt-id is a ASCII string
## page-id is a number
#plog "D,cmd:$args[0],key:$key,prod:$args[2],poffs:$args[3]\n"; 

###### log request ###############################################################
#if ($input ne "") {
#   printf  LOG "I,$ENV{'CONTENT_LENGTH'},$input\n";
#}
# lokales Verzeichnis
push(@INC,".");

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
# plog "FUNCALL:$i,$pgid,$key,$subpage, $prod	\n";  	
	  &$i($pgid,$key,$subpage,$prod);
# Mit Händler
#	  printf LOG "R,%s,%s,%s,%s,%d,%s,%d,%s\n",$args[0],$args[1],$args[2],$host,$acttime,$browser,$h_id,$my_kundennr;
	  plog ("R,$args[0],$args[1],$args[2],$host,$acttime,$browser,$h_id,$my_kundennr\n");
	  exit(0);
   }  
}



&info;
exit(1);

sub info {
print "IBOShop $IBOShop_version Copyright Ingenieurbuero Ophuels 2000-2004 \n";
print "All rights reserved by IBO (ibo\@shoppilot.de)\n";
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

# Locking der logdatei
sub plog {print LOG @_;}

### udc_ ##########################################################################
# user defined commands
sub udc_ {
	require "Ibouser.pm";
	$args[0] =~ s/udc_//; ## udc_ Kommando entfernen
	udcmain($pgid,$key,$subpage);
}

### esd ##########################################################################
# electronic software distribution
sub esd {
	require "Iboesd.pm";
	esdmain($pgid,$key,$prod);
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
		require "Ibocart.pm";
		if (dologin() == 1) {$pgid ="";} ## Login ok, show0 aufrufen
		if (length($FORM{'HOOK_URL'})) { ## Aufruf über OCI
			cart_put_formvars("oci");
		}
	}
	pheader();
	foreach my $line (@lines) {$_ = $line;
		if (/<HEAD>/i && $called_by_cgi) {
			 $_ =~ s|<HEAD>|<HEAD>\n<BASE HREF=\"http://127.0.0.1:81/tabshop_wa/\" >\n|i;}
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

			my $url = "$script_home/iboshop.cgi?$pgid,$key";
			$_ =~ s/__CATALOG__/$url/g;
		}
	    print $_;
	}
}
###logoff############################################################################
# Servicefunktion alle Cookies zurücksetzen
sub logoff {
	$set_key_cookie=0;
	$do_not_print_content = 1;
	print "Content-type: text/html\n";
	if (!$pgid) {$pgid="show0";} ## Eingangsseite
	$args[0] =~ s/logoff//; ## logoff Kommando entfernen
	if ($args[0] =~ /login/) {
		$h_id=$h_id_on_logoff; ## Aufrufhändler wieder setzen
		$set_key_cookie = 1;   ## Key Cookie später setzen		
	} else {
		print "Set-Cookie: SHOPPILOT_KEY=; path=/; \n";
		print "Set-Cookie: SHOPPILOT_USERID=; path=/;\n\n";
	}
	undef $cart_prod_count; ## Warenkorb ungültig
	$key = GetNewKey() + 1;
	$userid="";
	get_cart(); ##Neuer Warenkorb, Händler eintragen
	goto parse_commands;
}

### smail ##########################################################################
sub smail { require "Ibouser.pm"; mysmail();}

### logdown ##########################################################################
sub logdown { require "Ibocart.pm"; mylogdown();}

### StaticBuilder ##########################################################################
sub sbuild { require "Ibosb.pm"; mysbuild();}

### search ##########################################################################
sub search {
		if ($FORM{'suchbegriff'} eq '') { ## falls ueber get aufgerufen
			($pgid,$FORM{'suchkategorie'},$FORM{'suchvon'},$FORM{'suchbis'}) = split(':',$pgid);
			$RAWF{'suchbegriff'} = $pgid;  ## 1. Argument = Suchstring
			$pgid=~ tr/+/ /;
			require "Ibocart.pm";
			$FORM{'suchbegriff'} = &retrans($pgid); 
		}
		
		$FORM{'suchbegriff'} =~ s/\s*$//; 

		#	plog "xxx $pgid $FORM{'suchbegriff'} $FORM{'suchkategorie'}, $FORM{'suchvon'}, $FORM{'suchbis'}\n";
		#	plog "xxx $pgid ", trans2($FORM{'suchbegriff'}),"\n";
		#	plog "raw $pgid $RAWF{'suchbegriff'}\n";
		#	plog "xxx $pgid $FORM{'suchtemplate'}\n";

		if ($FORM{'suchkategorie'} eq '') {
			$FORM{'suchkategorie'} = "01000000";
		}
		my @s = split(/ /,trans2($FORM{'suchbegriff'}));
		
		
		searchdb($FORM{'suchkategorie'},$FORM{'suchvon'},$FORM{'suchbis'},
				 $s[0],$s[1],$s[2],$s[3],$s[4],$s[5],$s[6],$s[7],$FORM{'suchtemplate'});
}

sub searchssp {searchdb(@_);}

### delwk ##########################################################################
sub delwk {require "Ibocart.pm"; mydelwk();}

### order ##########################################################################
# order products
sub order {	require "Ibocart.pm"; if ($prod eq $secflag) {$secure = 1;} myorder();}

### placecart ##########################################################################
# place produkt into cart
sub placecart {	require "Ibocart.pm"; myplacecart(); }

### showcart ##########################################################################
# show cart page
sub showcart {	require "Ibocart.pm"; 	myshowcart(6); }

sub showcartssp {require "Ibocart.pm"; myshowcart($_[0],$_[1],$_[2],$_[3],$_[4],$_[5]);}


### login ##########################################################################
# login as user
sub login {require "Ibocart.pm"; mylogin(@_);}

### chgcart ##########################################################################
# change produkt count in cart
sub chgcart {require "Ibocart.pm"; mychgcart();}

### chgzahl ##########################################################################
# Zahlungsart ändern
sub chgzahl {require "Ibocart.pm"; mychgzahl();}


### chgzone ##########################################################################
# Zahlungsart ändern
sub chgzone {require "Ibocart.pm"; mychgzone();}

### showwk ##########################################################################
# show cart
sub showwk { require "Ibocart.pm"; myshowcart(60);}

### showidfr ##########################################################################
# show order form
sub showidfr {
	require "Ibocart.pm";
	if (get_cart()) {
		myshowcart("",'',0);
	} else {no_products();}
}
### sshowidfr ##########################################################################
# show order form Secure
sub sshowidfr {
	require "Ibocart.pm";
	if (get_cart()) {
	  $secure = 1; myshowcart("",'',0);
	} else {no_products();}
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
var jsmRootLink   = "$script_home/iboshop.cgi?show0$CLD$key";
var jsmName       = "shoppilot_menu";
var jsmFrame      = "menu";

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
					 var i$ppagenr[$k] = m$pg.addItem(new jsmItem("$t","$r_s_h/iboshop.cgi?show$ppagenr[$k]$CLD$key","main","$picon[$k]"));
		    };
			if (($pg>=0) && ($PAGENR{$ppagenr[$k]})) {
					$jsmfile .= qq{ m$pg.items[i$ppagenr[$k]].makeSubmenu(m$ppagenr[$k]); };
					++$n;			 	
			}
			makejsmenu($ppagenr[$k],ix);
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
	my $file=$_[0];
	if (!$file) {$file = "$catalog_home/";}   

	local @lines;
	read_templ($file);

	readCatalog($pgid);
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
			 tmplpath =~ /^(.*\/)/;  $tmplpath = $1; 
			 print "<head>\n<base href=\"$script_home/$templpath\" >\n";
		}
		if (/__/) {
   		    $_ = &standardids($_);
			my $text;
			if (/$ph_ebene1/o) { 
				if ($pc <= $#ref_pages) {
				   my $page = $ppagenr[$ref_pages[$pc]];
				   if (length($ptitle[$ref_pages[$pc]]) > 1)  {$text = $ptitle[$ref_pages[$pc]];}
				   else {$text = $pdescription[$ref_pages[$pc]];}
				   my $linktext="<A HREF=\"$script_home/iboshop.cgi?show$page$CLD$key\">$text</A>";
				   $_ =~ s/$ph_ebene1/$linktext/;
				   ++$pc;
				} else {  $_ =~ s/$ph_ebene1//; }
			}
			if (/$ph_e1titel/o) { 
				if ($pct <= $#ref_pages) {
				   my $page = $ppagenr[$ref_pages[$pct]];
				   if ($ptitle[$ref_pages[$pct]])  {$text = $ptitle[$ref_pages[$pct]];}
				   else {$text = $pdescription[$ref_pages[$pc]];}
				   my $linktext="<A HREF=\"$script_home/iboshop.cgi?show$page$CLD$key\">$text</A>";
				   $_ =~ s/$ph_e1titel/$linktext/;
				   ++$pct;
				} else {  $_ =~ s/$ph_e1titel//; }
			}
			if (/$ph_e1img/o) { 
  			    my $img  = $picon[$ref_pages[$pci]];
				if (($pci <= $#ref_pages) && (length($img) > 3)) {
				   my $page = $ppagenr[$ref_pages[$pci]];
				   my $linktext="<A HREF=\"$script_home/iboshop.cgi?show$page$CLD$key\"><IMG SRC=\"$catalog_abs/$img\" border=0></A>";
				   $_ =~ s/$ph_e1img/$linktext/;
				   ++$pci;
				} else {  $_ =~ s/$ph_e1img//; }
			}
			domacro(0,-1);
		}
		print $_;
	}
}

### show ##########################################################################
# show a page (produkt or index)
sub show {
	# special_pages = $_[0];
	if ($_[0]) {$pgid = $_[0];} 
#    plog "+++ User ++++ $userid $pgid\n";

	# zurück aus Warenkorb
	if ($pgid =~ /search/) {
	  $pgid =~ s/^search//;
 	  search();
	  return;
	} 

	if ($pgid == 5) { ## Favoriten
	  get_cart();
	  if (!readOrder($my_kundennr)) { ## keine Favoriten
#		 plog "+1++ User ++++ $userid $pgid\n";
	  	 buildProduktArray(); ## um pimage zu finden
		 require "Ibocart.pm";
		 message("","",$pimage[$PGIDS_PAGEINDEX{$pgid}]); ## pimage wird für die Vorlage missbraucht
		 ## exit
	  }
#     plog "+++ User ++++ $userid $pgid\n";
	  buildProduktArray();  ## für favoritenliste 
	} else { readCatalog($pgid);}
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
	if ($p == $pgid) {$foundp=1; $pg=$i;} ++$i;}

#	if (defined($PGIDS_PAGEINDEX{$pgid})) {
#			$foundp=1; $pg=$PGIDS_PAGEINDEX{$pgid};
#	}

#	plog "yPages @ppagenr |$pgid|$foundp|$pg\n";

	#------- find referenced Pages ----------
	$i=0; my $foundrp=0;
	foreach my $p (@parent_pagenr) { if ($p == $pgid) {push(@ref_pages,$i);$foundrp=1;} ++$i;}

	#------- find items on Page ----------
	$i=0;  my $foundi=0;
	## subitems nicht berücksichtigen
	foreach my $p (@ipagenr) {
	if (($p == $pgid) && ($iimage[$i] != -1))
	  {push(@page_items,$i);$foundi=1;}++$i;}  ## page_items: Liste der Indizes für Artikel auf der Seite

	#------ special pages (LOGIN)
	if (($pgid >= 1) && ($pgid <= 3)) {
	   &createIndexPage($foundi);
		 return;
	}

#	plog "$foundi Pages $#ref_pages Items $#page_items $#ipagenr\n";
	if ($foundp==0) {
		 &not_avaliable($RES{"$lng-TEXT026"});
	}

	if ($pgid < 1200000000) {
		if (($foundi==0) && ($foundrp==0))	{
		 &not_avaliable($RES{"$lng-TEXT028"});
		}

		if ($#ref_pages >= 0) {
		 &createIndexPage($foundi); return;
		}
		if ($#page_items >= 0) {
		 &createShopPage($catalog_home .  "/"  . $template[$pg]);
		}
	} else { &createIndexPage($foundi); return; } ## feste Seiten
}


sub setStatusp {
	$i_pc=0;   $i_mc=0;   $i_ti=0; $i_ec = 0;
	$i_titel = $ptitle[$ref_pages[$i_refcnt]];
    $i_pdesc = $pdescription[$ref_pages[$i_refcnt]];
	$i_image = $pimage[$ref_pages[$i_refcnt]];
	$i_link  = $ppagenr[$ref_pages[$i_refcnt]];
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
	%PIDS_PRICE=();%PIDS_DESC=();%PIDS_HDESCR=();%PIDS_LIST1=();%PIDS_LIST2=();
	%PIDS_ZUSATZTEXT=();%PIDS_USTSATZ=();%PIDS_SUBITEM=();%PID_ITEMSUBS=();

	@u_anrede =();@u_vorname =();@u_name =();@u_firma =();@u_ort =();@u_PLZ =();@u_strasse =();@u_email =();
	@u_tel =();@u_fax =();@u_LKZ =();@u_login =();%LOGINS=();@u_passwd  =();@u_rabatt =();@u_haendlerid =();
	@u_subcatid =();@u_kundennr =();@u_pfaktor =();

	@lines = (); ## eingelesenes Template

	# my predefine
	$i_dc=0; $i_pc=0; $i_ic=0;$i_dc2=0;  $i_ic2=0; $i_rc=0; $i_sc=0; $i_nc=0; $i_uc =0; $i_zu=0; $i_e1=0; $i_e2=0;
	$i_ak=0; $i_an =0; $i_e3=0; $i_e4=0; $i_sp1=0; $i_sp2=0; $i_sp3=0; $i_sp4=0; $i_sm1=0; $i_sm2=0; $i_sm3=0; $i_sm4=0; $i_fh=0; $i_fl=0;
	$i_l1=0; $i_l2=0; $i_rv=0; $i_lv=0;

	$i_product=0;$i_price=0;$i_ustsatz=0;$i_netto=0;$i_itid=0;$i_simage=0;$i_detail=0;$i_zusatz=0;$i_ergaenz1=0;$i_ergaenz2=0;
	$i_ergaenz3=0;$i_ergaenz4=0;$i_stafp1=0;$i_stafp2=0;$i_stafp3=0;$i_stafm1=0;$i_stafm2=0;$i_stafm3=0; $i_stafm4=0;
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
}


sub setStatusv {
## Flags für Darstellung der Varianten mit V-Identifieren
	$v_ak   = 0; ## Anzahlkaufen
	$v_pd   = 0; ## Produktbeschreibung
	$v_pr   = 0; ## Preis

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
	$i_nc=0;   $i_uc =0; $i_zu=0; $i_e1=0; $i_e2=0;
	$i_ak=0;   $i_an =0; $i_e3=0; $i_e4=0;
	$i_sp1=0; $i_sp2=0; $i_sp3=0; $i_sp4=0;
	$i_sm1=0; $i_sm2=0; $i_sm3=0; $i_sm4=0;
	$i_fh=0;  $i_fl=0;
	$i_l1=0; $i_l2=0;
	$i_rv=0; $i_lv=0;
	$i_product = $idescription[$page_items[$i_itemcnt]];
	$i_price = &fp(@$ph_price[$page_items[$i_itemcnt]]);
	if ($ustsatz[$page_items[$i_itemcnt]] == 1) {$i_ustsatz = "7.000000";}
    elsif ($ustsatz[$page_items[$i_itemcnt]] == 2) {$i_ustsatz = "1.500000";}
    else {$i_ustsatz = "16.000000";}
	$i_netto = &fpf(ptonum(@$ph_price[$page_items[$i_itemcnt]])/(1+$i_ustsatz/100));
	$i_itid = $itemid[$page_items[$i_itemcnt]];
	$i_simage = $iimage[$page_items[$i_itemcnt]];
	$i_detail = $idtext[$page_items[$i_itemcnt]];
	$i_zusatz = $izusatz[$page_items[$i_itemcnt]];
	$i_ergaenz1 = $ergaenz1[$page_items[$i_itemcnt]];
	$i_ergaenz2 = $ergaenz2[$page_items[$i_itemcnt]];
	$i_ergaenz3 = $ergaenz3[$page_items[$i_itemcnt]];
	$i_ergaenz4 = $ergaenz4[$page_items[$i_itemcnt]];

	$i_stafp1 = &fp(@$ph_stafp1[$page_items[$i_itemcnt]]);
	$i_stafp2 = &fp(@$ph_stafp2[$page_items[$i_itemcnt]]);
	$i_stafp3 = &fp(@$ph_stafp3[$page_items[$i_itemcnt]]);
	$i_stafp4 = &fp(@$ph_stafp4[$page_items[$i_itemcnt]]);

	$i_stafm1 = $istafm1[$page_items[$i_itemcnt]];
	$i_stafm2 = $istafm2[$page_items[$i_itemcnt]];
	$i_stafm3 = $istafm3[$page_items[$i_itemcnt]];
	$i_stafm4 = $istafm4[$page_items[$i_itemcnt]];

	$liste1values = $LIDS_DESC{$iliste1[$page_items[$i_itemcnt]]};
	$liste2values = $LIDS_DESC{$iliste2[$page_items[$i_itemcnt]]};
	@sitem_id=();
	foreach my $i (@{$PID_ITEMSUBS{$i_itid}}) {
			push(@sitem_id,$i);
	};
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
	if (!$i_wk_min)  {$i_wk_min  =1;}
	if (!$i_wk_pack) {$i_wk_pack = $i_wk_min;} ## wk_pack ist default für Anzahl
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
					my $text = "<FORM NAME=\"Alv$xarticle\"><SELECT NAME=\"variant\">";
					foreach my $i (@sitem_id) {
					   my $p = &fp(@$ph_price[$i]);
					   $text = $text . " <OPTION Value=\"$itemid[$i]\">$idescription[$i] $p\n"; }
					$text = $text . "</SELECT></FORM>\n";	
					$_ =~ s/$ph_listvar/$text/;
				} else {
					$_ =~ s/$ph_listvar//;
				}
		   }
		   if (/$ph_radiovar/o) { if ($i_rv) {++$i_itemcnt; setStatusi();} ++$i_rv;
#  Variante nicht anzeigen wenn Preis leer
				if (($#sitem_id >= 0) && ($i_itemcnt <= $#page_items) && (length($i_price)) ) {
					my $k=0;
					my $text = "<FORM NAME=\"Arv$xarticle\">";
					foreach my $i (@sitem_id) {
					   my $p = &fp(@$ph_price[$i]);
					   my $linetext;
					   if (defined &Callback::set_simpleradio_text) {
						    $linetext = &Callback::set_simpleradio_text($itemid[$i],$idescription[$i],$p);
					   } else {
							$linetext = "$idescription[$i] $p<BR>";
					   } 
					   $text = $text . "<INPUT TYPE=RADIO NAME=\"variant\" Value=\"$itemid[$i]\">$linetext\n"; }
					$text = $text . "</FORM>\n";	
 					$_ =~ s/$ph_radiovar/$text/;
				} else {
					$_ =~ s/$ph_radiovar//;
				}
		   }
		   if (/$ph_anzkaufen/o) { if ($i_ak) {++$i_itemcnt; setStatusi();} ++$i_ak;
				if (($i_itemcnt <= $#page_items) && length($i_price)) {
					if ($pagetype ==  1) {
					  if ($#sitem_id >= 0 ) {
						$_ =~ s/$ph_anzkaufen//;
					  } else { 
						my $text= "<INPUT NAME=\"a__$i_itid\" VALUE=$i_wk_pack SIZE=4>";
						$_ =~ s/$ph_anzkaufen/$text/;
					  }
				   } else {
 					  my $repl = "ACTION=\"javascript:void(0)\" OnSubmit='inwk(\"$pgid!$subpage\",$key,\"$i_itid\",$i_itemcntstart,$i_wk_pack,$i_wk_min);return  false;'";
					  my $text= "<FORM $repl NAME=Anz$xarticle><INPUT NAME=A$xarticle VALUE=$i_wk_pack SIZE=4></FORM>"; 
					  $_ =~ s/$ph_anzkaufen/$text/;
				   }
				} else { $_ =~ s/$ph_anzkaufen//; }
		   }
   		   if (/$ph_wkcheck/o) { if ($i_ak) {++$i_itemcnt; setStatusi();} ++$i_ak;
				if (($i_itemcnt <= $#page_items) && length($i_price)) {
					my $text = "<input name=\"a__$i_itid\" type=checkbox value=\"1\">";				
					$_ =~ s/$ph_wkcheck/$text/;
				} else { $_ =~ s/$ph_wkcheck//; }
		   }


#---- Varaiantendarstellung
		   if (/$ph_vanzkaufen/o) { if ($v_ak) {++$v_itemcnt; setStatusv();} ++$v_ak;
				 if ($v_itemcnt <= $#sitem_id) {
					  my $article = $itemid[$sitem_id[$v_itemcnt]];
					  my $text= "<INPUT NAME=\"a__$article\" VALUE=0 SIZE=4>"; 
					  $_ =~ s/$ph_vanzkaufen/$text/;
	             } else { $_ =~ s/$ph_vanzkaufen//; }
		   }
		   if (/$ph_vproduct/o) { if ($v_pd) {++$v_itemcnt; setStatusv();} ++$v_pd;
				 if ($v_itemcnt <= $#sitem_id) {
					  my $text = $idescription[$sitem_id[$v_itemcnt]];
					  $_ =~ s/$ph_vproduct/$text/;
	             } else { $_ =~ s/$ph_vproduct//; }
		   }
		   if (/__$ph_vprice\__/o) { if ($v_pr) {++$v_itemcnt; setStatusv();} ++$v_pr;
				 if ($v_itemcnt <= $#sitem_id) {
					  my $vxarticle = $itemid[$sitem_id[$v_itemcnt]];
					  my $price = fp(@$ph_price[$sitem_id[$v_itemcnt]]);					   	
					  $_ =~ s/__$ph_vprice\__/$price/;
	             } else { $_ =~ s/__$ph_vprice\__//; }
		   }

#--- Varianten 
		   foreach my $i (@extsitemname) {
			   if (/__v$i\__/) {
				 if ($v_itemcnt <= $#sitem_id) {
#						plog "xxxx: $i |$vvalue{$i}| $_ \n";
						if ($vcount{$i})  {++$v_itemcnt; setStatusv();}
						++$vcount{$i};
						$_ =~ s/__v$i\__/$vvalue{$i}/;
			 	 } else {$_ =~ s/__v$i\__//;}
			   }
		   }

#--- Lisboxen
  		   if (/$ph_list1/o) { if ($i_l1) {++$i_itemcnt;setStatusi();} ++$i_l1;
		      if ((length($liste1values) > 3) && ($i_itemcnt <= $#page_items)) {
				my $text;
				my $k = 0;
			    if ($pagetype < 1) {
					$text = "<FORM NAME=\"A$xarticle" . '1' . "\"><SELECT NAME=\"liste1\">";
					foreach my $i (split(/,/,$liste1values)) {
					   my ($z1,$z2) = split(/:/,$i);   ## wg. Artikelnummerergänzung
					   $text = $text . " <OPTION value=$k> $z1\n"; $k++;
					}
					$text = $text . "</SELECT></FORM>\n";	
				} else {
					$text = "<SELECT NAME=\"l1__$i_itid\">";
					foreach my $i (split(/,/,$liste1values)) {
					   my ($z1,$z2) = split(/:/,$i);   ## wg. Artikelnummerergänzung
					   $text = $text . " <OPTION value=$k> $z1\n"; ; $k++;
					}
					$text = $text . "</SELECT>\n";					
				}	
				$_ =~ s/$ph_list1/$text/;
		      } else {
				$_ =~ s/$ph_list1//;
		      }
		   }

  		   if (/$ph_list2/o) { if ($i_l2) {++$i_itemcnt;setStatusi();} ++$i_l2;
		      if ((length($liste2values) > 3) && ($i_itemcnt <= $#page_items)) {
				my $text;
				my $k = 0;
			    if ($pagetype < 1) {
					$text = "<FORM NAME=\"A$xarticle" . '2' . "\"><SELECT NAME=\"liste2\">";
					foreach my $i (split(/,/,$liste2values)) {
					   my ($z1,$z2) = split(/:/,$i);   ## wg. Artikelnummerergänzung
					   $text = $text . " <OPTION value=$k> $z1\n"; $k++;
					}
					$text = $text . "</SELECT></FORM>\n";	
				} else {
					$text = "<SELECT NAME=\"l2__$i_itid\">";
					foreach my $i (split(/,/,$liste2values)) {
					   my ($z1,$z2) = split(/:/,$i);   ## wg. Artikelnummerergänzung
					   $text = $text . " <OPTION value=$k> $z1\n"; ; $k++;
					}
					$text = $text . "</SELECT>\n";					
				}	
				$_ =~ s/$ph_list2/$text/;
		      } else {
				$_ =~ s/$ph_list2//;
		      }
		   }

#------------------------------------------------------------------------------------------------------
		   if (/$ph_id/o) { if ($i_ic) {++$i_itemcnt; setStatusi();} ++$i_ic;
  					my $itid = $i_itid;
					if ($pagetype == 1)  {
 					    $_ =~ s|$ph_id|<input type=image src=\"$catalog_abs/design/warenkorb_grau.jpg\">|;
					} else {
						## Bestellen nur, wenn Preis vorhanden
						if (($i_itemcnt <= $#page_items) && length($i_price)) {
						  $_ =~ s|$ph_id|<A HREF=\"javascript:void(0)\" OnClick='inwk(\"$pgid!$subpage\"$CLD$key$CLD\"$itid\",$i_itemcntstart$CLD$i_wk_pack$CLD$i_wk_min);return  false;'><IMG BORDER=0 SRC=\"$catalog_abs/design/warenkorb_grau.jpg\" ALT=\"$RES{"$lng-TEXT103"}\"></A>|;
						} else {
    					  $_ =~ s/$ph_id//;
						}
					}
		   }
		   if (/$ph_id2/o) {
					if ($i_ic2) {++$i_itemcnt; setStatusi();} ++$i_ic2;
					if (($i_itemcnt <= $#page_items) && length($i_price)) {
						my $repl = "$script_home/iboshop.cgi?placecart$CLD$key$CLD$i_itid";
					    $_ =~ s|(http://)?$ph_id2|$repl|;
					} else { $_ =~ s/$ph_id2//;	}
		   }
		   if (/__$ph_price\__/o) {
#					plog "$i_itemcnt $i_rc\n";
					if ($i_rc) {++$i_itemcnt; setStatusi();} ++$i_rc;
#					plog "xxxx:|$$ph_price[$page_items[$i_itemcnt]]|\n";
					my $hideprice =0;
					if (($pagetype != 1) && ($#sitem_id >=0)) {
						$hideprice =1;
					}							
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
			my $identimg = $ph_image;
			if ($verzseite) { $identimg = $ph_simage; }
		    if (/$identimg/o) {
					if ($i_sc) {++$i_itemcnt; setStatusi();} ++$i_sc;
					if ( ($i_itemcnt <= $#page_items) && (length($i_simage) > 3) ) {
					      my $imgtxt;
						  if ($i_detail < 0) {	
							$imgtxt="<IMG BORDER=0 SRC=\"$catalog_abs/$i_simage\">";
						  } else {
		  					my $itid = $i_itid;
							$imgtxt="<A HREF=\"$script_home/iboshop.cgi?showd$pgid!$subpage$CLD$key$CLD$itid\"><IMG BORDER=0 SRC=\"$catalog_abs/$i_simage\" ALT=\"Detail\"></A>";
						  }
						  $_ =~ s/$identimg/$imgtxt/;
					} else {
    					  $_ =~ s/$identimg//o;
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
					    $_ =~ s|$ph_detail|<A HREF=\"$script_home/iboshop.cgi?showd$pgid!$subpage$CLD$key$CLD$itid\">Detail</A>|;
					} else {$_ =~ s/$ph_detail//;}
		   }
		   if (/$ph_detail2/o) {
					if ($i_dc2)  {++$i_itemcnt; setStatusi();} ++$i_dc2;
					if (($i_itemcnt <= $#page_items) && $i_detail >= 0 ) {
						my $dlink = "$script_home/iboshop.cgi?showd$pgid!$subpage$CLD$key$CLD$i_itid";
					    $_ =~ s|(http://)?$ph_detail2|$dlink|;
					} else {$_ =~ s/$ph_detail2//;}
		   }
		   if (/$ph_zusatz/o) {
					if ($i_zu)  {++$i_itemcnt; setStatusi();} ++$i_zu;
					if ($i_itemcnt <= $#page_items)  {
						$_ =~ s/$ph_zusatz/$i_zusatz/;
					} else {$_ =~ s/$ph_zusatz//;}
		   }
		   if (/$ph_ergaenz1/o) {
					if ($i_e1)  {++$i_itemcnt; setStatusi();} ++$i_e1;
					if ($i_itemcnt <= $#page_items)  {
						$_ =~ s/$ph_ergaenz1/$i_ergaenz1/;
					} else {$_ =~ s/$ph_ergaenz1//;}
		   }
		   if (/$ph_ergaenz2/o) {
					if ($i_e2)  {++$i_itemcnt; setStatusi();} ++$i_e2;
					if ($i_itemcnt <= $#page_items)  {
						$_ =~ s/$ph_ergaenz2/$i_ergaenz2/;
					} else {$_ =~ s/$ph_ergaenz2//;}
		   }
		   if (/$ph_ergaenz3/o) {
					if ($i_e3)  {++$i_itemcnt; setStatusi();} ++$i_e3;
					if ($i_itemcnt <= $#page_items)  {
						$_ =~ s/$ph_ergaenz3/$i_ergaenz3/;
					} else {$_ =~ s/$ph_ergaenz3//;}
		   }
		   if (/$ph_ergaenz4/o) {
					if ($i_e4)  {++$i_itemcnt; setStatusi();} ++$i_e4;
					if ($i_itemcnt <= $#page_items)  {
						$_ =~ s/$ph_ergaenz4/$i_ergaenz4/;
					} else {$_ =~ s/$ph_ergaenz4//;}
		   }
		   if (/$ph_stafm1/o) {
					if ($i_sm1) {++$i_itemcnt; setStatusi();} ++$i_sm1;
					if (($i_itemcnt <= $#page_items) && extr($i_stafm1)) {
					  $_ =~ s/$ph_stafm1/$i_stafm1/;
					} else { $_ =~ s/$ph_stafm1//; }
		   }
		   if (/$ph_stafm2/o) {
					if ($i_sm2) {++$i_itemcnt; setStatusi();} ++$i_sm2;
					if (($i_itemcnt <= $#page_items) && extr($i_stafm2)) {
					  $_ =~ s/$ph_stafm2/$i_stafm2/;
					} else { $_ =~ s/$ph_stafm2//; }
		   }
		   if (/$ph_stafm3/o) {
					if ($i_sm3) {++$i_itemcnt; setStatusi();} ++$i_sm3;
					if (($i_itemcnt <= $#page_items) && extr($i_stafm3)) {
					  $_ =~ s/$ph_stafm3/$i_stafm3/;
					} else { $_ =~ s/$ph_stafm3//; }
		   }
		   if (/$ph_stafm4/o) {
					if ($i_sm4) {++$i_itemcnt; setStatusi();} ++$i_sm4;
					if (($i_itemcnt <= $#page_items) && extr($i_stafm4)) {
					  $_ =~ s/$ph_stafm4/$i_stafm4/;
					} else { $_ =~ s/$ph_stafm4//; }
		   }
		   if (/__$ph_stafp1\__/o) {
					if ($i_sp1) {++$i_itemcnt; setStatusi();} ++$i_sp1;
					if (($i_itemcnt <= $#page_items) && extr($i_stafm1)) {
					  $_ =~ s/__$ph_stafp1\__/$i_stafp1/;
					} else { $_ =~ s/__$ph_stafp1\__//; }
		   }
		   if (/__$ph_stafp2\__/o) {
					if ($i_sp2) {++$i_itemcnt; setStatusi();} ++$i_sp2;
					if (($i_itemcnt <= $#page_items) && extr($i_stafm2)) {
					  $_ =~ s/__$ph_stafp2\__/$i_stafp2/;
					} else { $_ =~ s/__$ph_stafp2\__//; }
		   }
		   if (/__$ph_stafp3\__/o) {
					if ($i_sp3) {++$i_itemcnt; setStatusi();} ++$i_sp3;
					if (($i_itemcnt <= $#page_items) && extr($i_stafm3)) {
					  $_ =~ s/__$ph_stafp3\__/$i_stafp3/;
					} else { $_ =~ s/__$ph_stafp3\__//; }
		   }
		   if (/__$ph_stafp4\__/o) {
					if ($i_sp4) {++$i_itemcnt; setStatusi();} ++$i_sp4;
					if (($i_itemcnt <= $#page_items) && extr($i_stafm4)) {
					  $_ =~ s/__$ph_stafp4\__/$i_stafp4/;
					} else { $_ =~ s/__$ph_stafp4\__//; }
		   }
		   if (/$ph_favhinzu/o) { if ($i_fh) {++$i_itemcnt; setStatusi();} ++$i_fh;
  					my $itid = $i_itid;
					if ($i_itemcnt <= $#page_items) {
					  $_ =~ s|$ph_favhinzu|<A HREF=\"javascript:void(0)\" OnClick='infav(\"$pgid!$subpage\"$CLD$key$CLD\"$itid\"$CLD$i_itemcntstart);return  false;'><IMG BORDER=0 SRC=\"$catalog_abs/design/fav_in.jpg\" ALT=\"$RES{"$lng-TEXT112"}\"></A>|;
					} else {
    				  $_ =~ s/$ph_favhinzu//;
					}
		   }
		   if (/$ph_favloesch/o) { if ($i_fl) {++$i_itemcnt; setStatusi();} ++$i_fl;
  					my $itid = $i_itid;
					if ($i_itemcnt <= $#page_items) {
					  $_ =~ s/$ph_favloesch/$formtext/;
					} else {
    				  $_ =~ s|$ph_favloesch|<A HREF=\"javascript:void(0)\" OnClick='delfav(\"$pgid!$subpage\"$CLD$key$CLD\"$itid\"$CLD$i_itemcntstart);return  false;'><IMG BORDER=0 SRC=\"$catalog_abs/design/fav_del.jpg\" ALT=\"$RES{"$lng-TEXT113"}\"></A>|;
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
	my $buffername = $_[2]; ## falls Aufgabe in Buffer erfolgen soll
	local @lines;
	my $pagetype = read_templ($tmplfile,$#page_items);
#	plog "Page_items: $#page_items \n";
	
	pheader() if (!length($buffername));

	if (!$subpage) {$subpage = int($prod);}
	$i_itemcntstart=$subpage; ## new
	$i_itemcnt=$subpage;	   ## new

	setStatusi();

	foreach my $ln (@lines) {
  	   $_ = $ln;
  	   if (/HEAD>/i) {$_ = standardheader($_,0,$tmplfile) if (!length($buffername));}
 	   if (/__/)  {
# 		   plog "LINE $ln\n";
 		   if (/$ph_ppage/o) {  my $text;
#				  if (length($pdescription[$pg]) > 1) {$text = $pdescription[$pg];}
#				  else {$text = $ptitle[$pg]};
				  $text = $pdescription[$pg];
				  $_ =~ s/$ph_ppage/$text/;
		   }
   		   if (/$ph_ptitel/o) {
				  $_ =~ s/$ph_ptitel/$ptitle[$pg]/; }
		   if (/$ph_pimage/o) {
 				if  (length($pimage[$pg]) > 3) {
				  $_ =~ s/$ph_pimage/<IMG SRC="$catalog_abs\/$pimage[$pg]">/;} else {$_ =~ s/$ph_pimage//;}
		   }
		   if (/__$ph_ws(\d*)\__/o) {
				my  $count = $1;
				if (!length($g_weitereseiten)) { ## neu erstellen
					my $pages;
					my $ipp;

					if (!$items_per_page) {$ipp = $i_itemcnt - $i_itemcntstart + 1;}
					else {$ipp = $items_per_page;}
					if ($count) {$ipp = $count};

#					plog "D,$ipp,$items_per_page,$i_itemcnt,$i_itemcntstart,$count\n";	

					$pages = int(($#page_items+1)/$ipp);
					if (($#page_items+1)/$ipp - $pages) {++$pages;};
	#				plog "cccc lp$items_lat_page pages$pages\n";
					for ($pai=1;$pai <= $pages;++$pai) {
	#	  				  plog "aaaaa  S:$pai icSta:$i_itemcntstart stai:$startitem\n";
						  $startitem= ($ipp * ($pai-1));
	#	  				  plog "aaaaa  S:$pai icSta:$i_itemcntstart stai:$startitem\n";
						  if ($startitem == $i_itemcntstart) {
							$a= $a . "$pai ";
							$prev = $startitem - $ipp;
							$next = $startitem + $ipp;
						  } else {$a .= printws($suchen,$pai,$startitem);}
					}
					if ($prev >= 0) {$a = printws($suchen,"<<",$prev) . $a;} else {$a = "<< " . $a;}
					if (($next-1) < $#page_items) {$a .= printws($suchen,">>",$next);} else {$a .= ">>";}

					$g_weitereseiten = "[ $a ]";
				}
				$_ =~ s/__$ph_ws(\d*)\__/$g_weitereseiten/;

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
	   	   $_ =~ s|(http://)?$ph_xformcart|$script_home/iboshop.cgi?placecart$pgid!$subpage,$key|oi;
	    }

		if (length($buffername)) { ## für embedded Templates
			push(@$buffername,$_);
		} else {
			print $_;
		}
   }
}

# $_[0] = suchen
# $_[1] = text
# $_[2] = startitem
sub printws {
    if ($_[0]) {
		return "<a href=\"$script_home/iboshop.cgi?search$RAWF{'suchbegriff'}:$FORM{'suchkategorie'}:$FORM{'suchvon'}:$FORM{'suchbis'}$CLD$key$CLD$_[2]\">$_[1]</a> ";
		} else {
		return "<a href=\"$script_home/iboshop.cgi?show$pgid$CLD$key$CLD$_[2]\">$_[1]</a> ";
	}
}

## createIndexPage ###########################################################
sub createIndexPage {
	my $items_in_page = $_[0]; ## Artikel vorhanden

	local @lines;


	my $pagetype = read_templ($catalog_home .  "/"  . $template[$pg],$#page_items);
	pheader();

	plog "pagetype: $pagetype\n";
	if ($pagetype == 3) {
		create_user_page($catalog_home .  "/"  . $template[$pg]);
		return;
	}

	$i_refcnt=0;
	$i_itemcnt=0;
	$tabcnt = 0;

    $i_itemcntstart = 0; ## dummy
	if ($items_in_page) {setStatusi();}
	setStatusp();

	foreach my $ln (@lines) {

		$_ = $ln;
 	    if (/HEAD>/i) {$_ = standardheader($_,0,$catalog_home .  "/"  . $template[$pg]);}
		if (/__/) {
		   if (/$ph_ppage/o) { my $text;
#				  if (length($pdescription[$pg]) > 1) {$text = $pdescription[$pg];}
#				  else {$text = $ptitle[$pg]};
				  $text = $pdescription[$pg];
				  $_ =~ s/$ph_ppage/$text/;
		   }
   		   if (/$ph_ptitel/o) {
				  $_ =~ s/$ph_ptitel/$ptitle[$pg]/; }
		   if (/$ph_pimage/o) {
 				if  (length($pimage[$pg]) > 3) {
				  $_ =~ s/$ph_pimage/<IMG SRC="$catalog_abs\/$pimage[$pg]">/;} else {$_ =~ s/$ph_pimage//;}
		   }
		   if (/$ph_image/) {
				if ($i_mc) {++$i_refcnt; setStatusp();} ++$i_mc;
				if (($i_refcnt <= $#ref_pages) && (length($i_image) > 3)) {
					my $file = "$script_home/iboshop.cgi?show$i_link$CLD$key"; 
					my $imgtxt="<A HREF =\"$file\"><IMG BORDER=0 SRC=\"$catalog_abs/$i_image\"></A>";
					$_ =~ s/$ph_image/$imgtxt/;
				}			 
			}
			if (/$ph_reference/) { ## seite
				if ($i_ec) {++$i_refcnt; setStatusp();} ++$i_ec;
				if ($i_refcnt <= $#ref_pages) { my $linktxt;
					if ($i_ti) { $linktxt="$i_pdesc";} else {
					  my $file = "$script_home/iboshop.cgi?show$i_link$CLD$key"; 
					  $linktxt="<A HREF=\"$file\">$i_pdesc</A>";}
	 			    $_ =~ s/$ph_reference/$linktxt/;
				}
			}
		   if (/$ph_titel/) {
				if ($i_ti) {++$i_refcnt; setStatusp();} ++$i_ti;
				if ($i_refcnt <= $#ref_pages) {
				  my $file = "$script_home/iboshop.cgi?show$i_link$CLD$key"; 
				  my $linktxt="<A HREF=\"$file\">$i_titel</A>";
				  $_ =~ s/$ph_titel/$linktxt/;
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
		   if ($items_in_page) {$_ = pageItems($_,$pagetype,1);}
		   else {domacro(0,-1);}

	   	   $_ =~ s|(http://)?$ph_xformcart|$script_home/iboshop.cgi?placecart$pgid!$subpage,$key|oi;
   		   $_ = standardids($_);
		   $_ =~ s/__(\w|:)+__//g; ## remove unused tags
 		} 
		print $_;
    }  
}

sub setstatusup {
	foreach my $i (keys(%sspcount)) {
#			print LOG "xxxxx:$i|$sspcount{$i}\n";
			$sspcount{$i} = 0;
	}
}

sub create_user_page {
	my $basedir = $_[0];
	$i_itemcnt = 0;

	plog "user page\n";

	foreach my $ln (@lines) {
		$_ = $ln;
 	    if (/HEAD>/i) {$_ = standardheader($_, 3, $basedir);}
		if (/__/) {
			domacro($i_itemcnt,$g_user_count,0,0,1);
 			$_ = standardids($_);
		}
		print $_;
	}
}

# Catalog für Seite 0 bilden
sub ebene0_ebenerec {
	my $pg = 0; my $ppg = 0; my ($i,$ip); $i = 0;
	foreach $p (@parent_pagenr) {
		if ($p == $ppg) {$iref_pages = $i;$pg = $p;last;}
		++$i;
	}
	ebenerec(0,$iref_pages,"",findlevel($pg),1);
}


sub findlevel {
	my $pnr = $_[0]; ## seitennummer Startebene
	my $level = 0; my $k;
	while ($pnr > 0) {
#		plog "findl1: $pnr";
		for (my $k = 0; $k <= $#parent_pagenr; ++$k) {
#			plog "findl2: $pnr $k  | $parent_pagenr[$pnr] $ppagenr[$k]\n";
			if (($ppagenr[$k] == $parent_pagenr[$pnr])) {
			 $pnr = $PGIDS_PAGEINDEX{$ppagenr[$k]}; ++$level; last; }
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
#	plog "t:$t pnr:$pnr tmp:$tmp level:$level donotselect:$donotselect parent_pagenr[pnr]:$parent_pagenr[$pnr]\n";
	for (my $k = 1; $k <= $#parent_pagenr; ++$k) {
		if (($parent_pagenr[$k] == $parent_pagenr[$pnr]) ) {
		    for ($n=0; ($n < ($level-$t)*3); ++$n) {$tt .= ""} ## ein Zeichen ernrückem
		    my $img  = $picon[$k];
			#$tt .="<A HREF=\"$r_s_h/iboshop.cgi?show$ppagenr[$k]$CLD$key\">";
			$tt .="<A HREF=\"$script_home/iboshop.cgi?show$ppagenr[$k]$CLD$key\">";
			if (length($img) > 3) {	$tt .= "<IMG SRC=\"$catalog_abs/$img\" border=0>"; }
			my $s = $level - $t + 1;
			if ($k==$pnr && !$donotselect) {	$tt .= "<SPAN CLASS=msel$s>$ptitle[$k]</SPAN></A>\n";$tt .= $tmp;
			} else {$tt .= "<SPAN CLASS=menu$s>$ptitle[$k]</SPAN></A>\n";}
		}
	}
	if ($parent_pagenr[$pnr] > 0) {ebenerec(++$t,$PGIDS_PAGEINDEX{$parent_pagenr[$pnr]},$tt,$level);}
	else {$ebenerc_text=$tt;}	
}


sub standardids {
	$_ = $_[0];
	$showwkflag = $_[1]; ## Aufruf aus dem WK
	$ismail     = $_[2]; ## es ist eine Mail (kein Formular)

	$_ =~ s|$ph_logo|$logotxt|o;
	$_ =~ s|$ph_login|<form method=\"POST\" action=\"$script_home/iboshop.cgi?login$CLD$key\"><input type=text name=user value=Name size=13><br><input type=password name=pass value=pass size=13><br>
<input type=submit value=login name=noname></form>|o;
	$_ =~ s|(http://)?$ph_xlogin|$script_home/iboshop.cgi?login$CLD$key|oi;
	$_ =~ s|(http://)?$ph_xfavaufr|$script_home/iboshop.cgi?show5$CLD$key|oi;
	$_ =~ s|$ph_xxsession|$key|og;
	$_ =~ s|(http://)?$ph_xxpath|$script_home/iboshop.cgi|ogi;
	$_ =~ s|$ph_xxpgid|$pgid|og;

	if ($ismail) {return $_;} ## Bei Mail hier scon fertig

	$_ =~ s|$ph_content|<A HREF=\"$script_home/iboshop.cgi?show0$CLD$key\">Inhalt</A>|o;
	$_ =~ s|$ph_order|<A HREF=\"$script_home/iboshop.cgi?showidfr$CLD$key$CLD0$CLD$acttime\"><IMG BORDER=0 SRC=\"$catalog_abs/design/bestellen.jpg\" ALT=\"$RES{"$lng-TEXT104"}\"></A>|o;
	$_ =~ s|$ph_sorder|<A HREF=\"$script_home/iboshop.cgi?sshowidfr$CLD$key$CLD0$CLD$acttime\"><IMG BORDER=0 SRC=\"$catalog_abs/design/sbestellen.jpg\" ALT=\"$RES{"$lng-TEXT104"}\"></A>|o;
## Bestellformularaufruf mit __sxbestellen__
	if (/$ph_sorder2/o) { # Secure Bestellformular aus Warenkorb aufrufen
			$_ =~ s|$ph_sorder2|$sec_script_home/iboshop.cgi?sshowidfr$CLD$key|o;
	}
	$_ =~ s|$ph_suchen|<form method=\"POST\" action=\"$script_home/iboshop.cgi?search$CLD$key\"><input type=\"text\" name=\"suchbegriff\" size=\"12\" value=""><br><input type=\"submit\" value=\"$RES{"$lng-TEXT111"}\" name=\"ok\"></form>|o;
	$_ =~ s|(http://)?$ph_xsuchen|$script_home/iboshop.cgi?search$CLD$key|oi;
## benutzten Suchbegriff wieder eintragen
	if (/suchbegriff/) { $_=~ s|value=""|value="$FORM{suchbegriff}"|i;}

## Subkatalog wechseln
	$_ =~ s|(http://)?__$ph_xchgsubcat(\d+)__|$script_home/iboshop.cgi?$args[0],$args[1],$args[2],$args[3],subcat=$2|gi;

## <!--___--> notwendig 
   	if (/<option value="(\d+)">(.+)<\/op/i) { # Suchkategorie
 		if ($FORM{'suchkategorie'} eq $1) {
		   $_ = "<option value=\"$1\" selected>$2</option>\n";
		}
	}	 

	$_ =~ s|$ph_wk|<A HREF=\"$script_home/iboshop.cgi?showwk$pgid!$subpage$CLD$key\"> <IMG BORDER=0 SRC=\"$catalog_abs/design/warenkorb.jpg\"  ALT=\"$RES{"$lng-TEXT107"}\"></A>|o;
	  
	if ($showwkflag) { ## Warenkorb
		 $_ =~ s|$ph_back|<A HREF=\"$script_home/iboshop.cgi?show$pgid!$subpage$CLD$key\"><IMG BORDER=0 SRC=\"$catalog_abs/design/zurueck.jpg\" ALT=\"$RES{"$lng-TEXT102"}%\"></A>|o;
	} else {  ## andere Seiten
	    $_ =~ s|$ph_back|<A HREF=\"javascript:history.back()\"><IMG BORDER=0 SRC=\"$catalog_abs/design/zurueck.jpg\" ALT=\"$RES{"$lng-TEXT102"}\"></A>|o;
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
	$_ =~ s|__$pf_Name\__|$my_name|og;
	$_ =~ s|__$pf_Vorname\__|$my_vorname|og;
	$_ =~ s|__$pf_Anrede\__|$my_anrede|og;
	$_ =~ s|__$pf_Firma\__|$my_firma|og;
	$_ =~ s/__$pf_Kundennr\__/$my_kundennr/o;

	if ($pgid >= 1200000000) { # für Formulare
		$_ =~ s/__$pf_Ort\__/$my_ort/o;
		$_ =~ s/__$pf_PLZ\__/$my_PLZ/o;
		$_ =~ s/__$pf_eMail\__/$my_email/o;
		$_ =~ s/__$pf_Strasse\__/$my_strasse/o;
		$_ =~ s/__$pf_Telefon\__/$my_tel/o;
		$_ =~ s/__$pf_Fax\__/$my_fax/o;

 ## <!--___--> notwendig 
   		if (/<option.*>(\w+)<\/op/i) { ## Standard-Listbox
  				if ($my_LKZ eq $1) {
				   $_ = "<option selected>$my_LKZ</option>\n";
				}
				if ($my_anrede eq $1) {
				   $_ = "<option selected>$my_anrede</option>\n";
				}
		}

# Darstellung von Comboboxen mit benutzerdefinierten Variablen
# <option value="__IDENTIFIER__:VALUE" blabla>blablabla</option>
		if (/<option value="(.+)"(.*)>(.+)<\/op/i) { # Listbox
			my $name = $1;
			my $listentry = $3;
			foreach $i (@extusername) {
#					  plog "---$name  $i\n";
				if ($name =~ /__$i:(.+)__/) {
					  my $value = $1;
#					  plog "---++++ $value\n";
					  if ($value eq $my_ivalue{$i}) {
						 $_ = qq{<option value="$value" selected>$listentry</option>\n};
					  } else {	
						 $_ = qq{<option value="$value">$listentry</option>\n};
					  }
				}
			}
		}
		# benutzerdefinierte Kommandos für Forms
		$_ =~ s|(http://)?$ph_udc|$script_home/iboshop.cgi?udc_$pgid,$key,$prod|;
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
	$_ =~ s|__$pm_logo\__|$h_logo|og;
	$_ =~ s|__$pm_url\__|$h_url|og;
	$_ =~ s|__$pm_imp\__|$h_impressum|og; 
 
	foreach $i (@extusername) {
#		plog "$i $my_ivalue{$i}\n";
		$_ =~ s|__$i\__|$my_ivalue{$i}|g;
	}
	if (/<!--spmacro:__print\((.*)\)-->/) {
		my $out = eval $1;
		$out = $@ if $@; ## in case of execution error
		$_ =~ s/<!--spmacro:__print\(.*\)-->/$out/;
	}
	if (/<!--spmacro:__embedded\("(.*)","(.*)"\)-->/) {
		require "Ibocart.pm";
	    @out=();
		$y = $_;
		myshowcart("$catalog_home/$1",'','',"out",0,1);
		my $x = join('',@out);
		$y =~ s/<!--spmacro:__embedded\("(.*)","(.*)"\)-->/$x/;
		$_ = $y;
#		plog ("$x\n");
	}
	return $_;
}

##################################################################
## Warensumme
sub get_wkprodsum() {
 	require "Ibocart.pm";
	#Warenkorbdaten auslesen
	get_cart();

	#Bestelldaten
	readCatalog("",$prodlist_sql,2);
	buildProduktArray();

	calculateInvoice();
	return $zwischensumme;
}


##################################################################
## Endsumme
sub get_wktotalsum() {
 	require "Ibocart.pm";
	#Warenkorbdaten auslesen
	get_cart();

	#Bestelldaten
	readCatalog("",$prodlist_sql,2);
	buildProduktArray();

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
	  <table cellspacing="0" height="100%" style="border: 0px; padding: 0px">
	  <tr>
	 
		<td style="padding: 0px"><img src="$dir/$TD[1*2+$m]" width="$TD[19]" height="$TD[18]"></td>	
		<td style="padding: 0px"><img src="$dir/$TD[2*2+$m]" width="100%" height="$TD[18]"></td>
		<td style="padding: 0px"><img src="$dir/$TD[3*2+$m]" width="$TD[20]" height="$TD[18]"></td>
	  </tr>
	  <tr>
		<td width="$TD[19]" style="padding: 0px; height: 100%;" background="$dir/$TD[0+$m]"></td>
		<td height="100%" bgcolor="$TD[5*2+$m]" style="padding: 0px; padding-bottom: 10px"><a href="$script_home/iboshop.cgi?show$ppagenr[$page_tabs[$tabcnt]],$key"><span style="font-family: $TD[6*2+$m]; font-size: $TD[7*2+$m]; color: $TD[8*2+$m];">$ptitle[$page_tabs[$tabcnt]]</span></a></td>
		<td width="$TD[20]" style="padding: 0px; height: 100%;" background="$dir/$TD[4*2+$m]"></td>
	  </tr> </table>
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

	# Cart Datei nur einmal einlesen
#	plog "%GETCART %%%%%%% |$key|$cart_prod_count|$userid|\n";
	if (defined ($cart_prod_count)) {return $cart_prod_count;}
	$cart_prod_count = 0;
	if ($key) {
		my $cart="$temp_cart_dir/$key";
		open(CART, "<$cart"); 
		@clines = <CART>; close CART;
	}
	if ($#clines == -1) { ## kein Warenkorb
		require "Ibocart.pm";
		if (length($userid) > 0 )  { ## cookie  ?
			if (readUser($userid)) {
				cart_user(0); ## userid ist bei EP eindeutig
			} else { cart_user(-1); } ## leeren User eintragen
		} else { cart_user(-1); } ## leeren User eintragen
		cart_haendler($h_id); ## Händler eintragen
	} else {
# löschen, da wiederholter Aufruf möglich
	   my $userfound = 0;
	   @raw_product_id = ();
	   @product_id = ();
	   @zusatz1_id = ();
	   @zusatz2_id = ();
	   @product_cnt= ();
	   foreach my $line (@clines) {
		   $line  =~ s/[\x00-\x1f]//g; ## CR,LF TBAS entfernen 
	       my @token = split( /$FD/o, $line);
#		   plog "$line|$token[13]\n"; 
		   if ($token[0] eq "ord0") { 
			   push(@raw_product_id,$token[1]); ## mit Listenauswahl
			   ($sprod,$zusatz1,$zusatz2) = split( /:/,$token[1]); 
			   push(@product_id,$sprod);
			   if ($zusatz1 eq '') {$zusatz1 =-1;}
			   if ($zusatz2 eq '') {$zusatz2 =-1;}
			   push(@zusatz1_id,$zusatz1);
			   push(@zusatz2_id,$zusatz2);
			   push(@product_cnt,int($token[2]));
			   if (0) {$cart_prod_count += 1;} ## MGO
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
				my $c = 19;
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
			}
			if ($token[0] eq "zahl") {
				$gzahlungsart_selected = $token[1];
			}			 
			if ($token[0] eq "zone") {
				$gzone_selected = $token[1];
			}
			if ($token[0] eq "subc") {
				$gsubcat_selected = $token[1];
			}
		}
	}
	$prodlist_sql ="";
	for my $p (@product_id) {($p)=split(":",$p); ## Listenattribute entfernen
		$prodlist_sql.="\'$p\',"} ## für SQL Abfrage
	$prodlist_sql=substr($prodlist_sql,0,length($prodlist_sql) - 1);
	return $cart_prod_count;
}

### favadd ##########################################################################
# favoriten hinzufügen
sub favadd {
#   plog "FAVADD1: $pgid\n";
	get_cart();
	if (length($my_kundennr) > 0) {writeOrder($my_kundennr,$prod,$h_id,get_subcat()); }     
	$prod = $poffs; ## Artikeloffset bei Fortsetzungsseiten
	# sonderbehandlung für Suchergebnis
	if ($pgid =~ /search/) {
	  $pgid =~ s/^search//;
#	  plog "FAVADD: $pgid\n";
 	  search();
	} else {
	  show($pgid);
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
sub showd{
  my $file = $_[4];
  my $buffername = $_[5];
  my $l_prod = $_[3];
   
#  plog "showd: $prod,$l_prod\n";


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
	if ("$item" eq "$prod") {
		push(@page_items,$i); $foundi=1;
	}
	++$i;
  }
  @sitem_id=();
  foreach my $i (@{$PID_ITEMSUBS{$prod}}) {
			push(@sitem_id,$i);
  };

  if (($foundi==0))	{ &not_avaliable($RES{"$lng-TEXT024"});}
  &createDetailPage($opt1,$opt2,$file,$buffername);
}

## createDetailPage ###########################################################
sub createDetailPage {
	my $opt1 = $_[0];
	my $opt2 = $_[1];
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
	my $i_ergaenz1 = $ergaenz1[$item];
	my $i_ergaenz2 = $ergaenz2[$item];
	my $i_ergaenz3 = $ergaenz3[$item];
	my $i_ergaenz4 = $ergaenz4[$item];

	my $i_stafp1 = &fp(@$ph_stafp1[$item]);
	my $i_stafp2 = &fp(@$ph_stafp2[$item]);
	my $i_stafp3 = &fp(@$ph_stafp3[$item]);
	my $i_stafp4 = &fp(@$ph_stafp4[$item]);

	my $i_stafm1 = $istafm1[$item];
	my $i_stafm2 = $istafm2[$item];
	my $i_stafm3 = $istafm3[$item];
	my $i_stafm4 = $istafm4[$item];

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
	if (!$i_wk_min)  {$i_wk_min  =1;}
	if (!$i_wk_pack) {$i_wk_pack = $i_wk_min;} ## wk_pack ist default für Anzahl
	my $tax;
	if ($ustsatz[$item] == 1) {$tax = "7.000000";}
	elsif ($ustsatz[$item] == 2) {$tax = "1.500000";}
	else {$tax = "16.000000";}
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
 	   } else {
	 	   	 # letztes Element der Pfadliste (Dateiname) entfernen
			 $tmplpath =~ /^(.*\/)/;  $tmplpath = $1; 
			 my $s = "<head>\n<base href=\"$script_home/$templpath\">\n";
			 $_ =~ s|<HEAD>|$s|io;
	   }
	   if (/__/) {
		   if (/$ph_id/o) {
				if ($pagetype >= 1) { $_ =~ s|$ph_id|<input type=image src=\"$catalog_abs/design/warenkorb_grau.jpg\">|;
				} else {$_ =~ s|$ph_id|<A HREF=\"javascript:void(0)\" OnClick='inwk(\"$pgid!$subpage\"$CLD$key$CLD\"$itid\",$i_itemcntstart$CLD$i_wk_pack$CLD$i_wk_min);return  false;'><IMG BORDER=0 SRC=\"$catalog_abs/design/warenkorb_grau.jpg\" ALT=\"$RES{"$lng-TEXT103"}\"></A>|;}
# id wurde im Detail ausgeblendet wenn price leer war ??
#				} elsif (length(@$ph_price[$item])) {
#					$formtext="<A HREF=\"javascript:void(0)\" OnClick='inwk(\"$pgid!$subpage\"$CLD$key$CLD\"$itid\",$i_itemcntstart$CLD$i_wk_pack$CLD$i_wk_min);return  false;'><IMG BORDER=0 SRC=\"$catalog_abs/design/warenkorb_grau.jpg\" ALT=\"$RES{"$lng-TEXT103"}\"></A>";
#				} else {$formtext ="";}

		   }
		   ##-------------------------------------
		   if (/$ph_anzkaufen/o) {
				if ($pagetype==1) {
				  if ($#sitem_id >=0) {
					$_ =~ s/$ph_anzkaufen//;
				  } else {
					my $text= "<INPUT NAME=\"a__$itid\" VALUE=$i_wk_pack SIZE=4>";
 				    $_ =~ s/$ph_anzkaufen/$text/;
				  }
				} else {my $repl = "ACTION=\"javascript:void(0)\" OnSubmit='inwk(\"$pgid!$subpage\",$key,\"$itid\",$i_itemcntstart,$i_wk_pack,$i_wk_min);return  false;'";
					 my $text= "<FORM $repl NAME=Anz$xarticle><INPUT NAME=A$xarticle VALUE=$i_wk_pack SIZE=4></FORM>"; 
					 $_ =~ s/$ph_anzkaufen/$text/;
				}
		   }
		   if (/$ph_wkcheck/o) {
					my $text = "<input name=\"a__$itid\" type=checkbox value=\"1\">";				
					$_ =~ s/$ph_wkcheck/$text/;
		   }
			

		   if (/$ph_listvar/o) {
				if ($#sitem_id >= 0) {
				    my $text;
					if ($pagetype < 1) {
						$text = "<FORM NAME=\"Alv$xarticle\"><SELECT NAME=\"variant\">";
						foreach my $i (@sitem_id) {
						   my $p = &lfp(@$ph_price[$i]);
						   $text = $text . " <OPTION Value=\"$itemid[$i]\">$idescription[$i] $p\n"; }
						$text = $text . "</SELECT></FORM>\n";
					} else {
						$text = "<SELECT NAME=\"v__$xarticle\">";
						foreach my $i (@sitem_id) {
						   my $p = &lfp(@$ph_price[$i]);
						   $text = $text . " <OPTION Value=\"$itemid[$i]\">$idescription[$i] $p\n"; }
						$text = $text . "</SELECT>\n";
										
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
						$text = "<FORM NAME=\"Arv$xarticle\">";
						foreach my $i (@sitem_id) {
						   my $p = &fp(@$ph_price[$i]);
						   my $linetext;
						   if (defined &Callback::set_simpleradio_text) {
								$linetext = &Callback::set_simpleradio_text($itemid[$i],$idescription[$i],$p);
						   } else {
								$linetext = "$idescription[$i] $p<BR>";
						   } 
						   $text = $text . "<INPUT TYPE=RADIO NAME=\"variant\" Value=\"$itemid[$i]\">$linetext\n";
						}
						$text = $text . "</FORM>\n";	
 					} else {
						$text = "<FORM NAME=\"Arv$xarticle\">";
						foreach my $i (@sitem_id) {
						   my $p = &fp(@$ph_price[$i]);
						   my $linetext;
						   if (defined &Callback::set_simpleradio_text) {
								$linetext = &Callback::set_simpleradio_text($itemid[$i],$idescription[$i],$p);
						   } else {
								$linetext = "$idescription[$i] $p<BR>";
						   } 
						   $text = $text . "<INPUT TYPE=RADIO NAME=\"v__$xarticle\" Value=\"$itemid[$i]\">$linetext\n";
						}
					}
					$_ =~ s/$ph_radiovar/$text/;
				} else {
					$_ =~ s/$ph_radiovar//;
				}
		   }
		   ##---------------------------------------

		   if (/$ph_vanzkaufen/o) { if ($v_ak) {++$v_itemcnt; setStatusv();} ++$v_ak;
				 if ($v_itemcnt <= $#sitem_id) {
					  my $article = $itemid[$sitem_id[$v_itemcnt]];
					  my $text= "<INPUT NAME=\"a__$article\" VALUE=0 SIZE=4>"; 
					  $_ =~ s/$ph_vanzkaufen/$text/;
	             } else { $_ =~ s/$ph_vanzkaufen//; }
		   }
		   if (/$ph_vproduct/o) { if ($v_pd) {++$v_itemcnt; setStatusv();} ++$v_pd;
				 if ($v_itemcnt <= $#sitem_id) {
					  my $text = $idescription[$sitem_id[$v_itemcnt]];
					  $_ =~ s/$ph_vproduct/$text/;
	             } else { $_ =~ s/$ph_vproduct//; }
		   }


		   if (/__$ph_vprice\__/o) { if ($v_pr) {++$v_itemcnt; setStatusv();} ++$v_pr;
				 if ($v_itemcnt <= $#sitem_id) {
					  my $vxarticle = $itemid[$sitem_id[$v_itemcnt]];
					  my $price = fp(@$ph_price[$sitem_id[$v_itemcnt]]);					   	
					  $_ =~ s/__$ph_vprice\__/$price/;
	             } else { $_ =~ s/__$ph_vprice\__//; }
		   }


#--- Varianten 
		   foreach my $i (@extsitemname) {
			   if (/__v$i\__/) {
				 if ($v_itemcnt <= $#sitem_id) {
#						plog "xxxx: $i |$vvalue{$i}| $_ \n";
						if ($vcount{$i})  {++$v_itemcnt; setStatusv();}
						++$vcount{$i};
						$_ =~ s/__v$i\__/$vvalue{$i}/;
			 	 } else {$_ =~ s/__v$i\__//;}
			   }
		   }



		  ##---------------------------------


		   if (/$ph_id2/o) {
					  $_ =~ s|(http://)?$ph_id2|$script_home/iboshop.cgi?placecart$CLD$key$CLD$itid|;
		   }
		   if (/$ph_xxid/o) {
					  $_ =~ s/$ph_xxid/$itid/;
		   }
		   if (/$ph_dimage/o) {
					if ( (length($dimage) > 3) ) {
						  my $imgtxt="<IMG SRC=\"$catalog_abs/$dimage\">";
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
						  my $imgtxt="<IMG SRC=\"$catalog_abs/$image\">";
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
  				    $_ =~ s|$ph_favhinzu|<A HREF=\"javascript:void(0)\" OnClick='infav(\"$pgid!$subpage\"$CLD$key$CLD\"$itid\"$CLD$i_itemcntstart);return  false;'><IMG BORDER=0 SRC=\"$catalog_abs/design/fav_in.jpg\" ALT=\"$RES{"$lng-TEXT112"}\"></A>|;
		   }
		   if (/$ph_stafm1/o) {
					if (extr($i_stafm1)) {
					  $_ =~ s/$ph_stafm1/$i_stafm1/;
					} else { $_ =~ s/$ph_stafm1//; }
		   }
		   if (/$ph_stafm2/o) {
					if (extr($i_stafm2)) {
					  $_ =~ s/$ph_stafm2/$i_stafm2/;
					} else { $_ =~ s/$ph_stafm2//; }
		   }
		   if (/$ph_stafm3/o) {
					if (extr($i_stafm3)) {
					  $_ =~ s/$ph_stafm3/$i_stafm3/;
					} else { $_ =~ s/$ph_stafm3//; }
		   }
		   if (/$ph_stafm4/o) {
					if (extr($i_stafm4)) {
					  $_ =~ s/$ph_stafm4/$i_stafm4/;
					} else { $_ =~ s/$ph_stafm4//; }
		   }
		   if (/__$ph_stafp1\__/o) {
					if (extr($i_stafm1)) {
					  $_ =~ s/__$ph_stafp1\__/$i_stafp1/;
					} else { $_ =~ s/__$ph_stafp1\__//; }
		   }
		   if (/__$ph_stafp2\__/o) {
					if (extr($i_stafm2)) {
					  $_ =~ s/__$ph_stafp2\__/$i_stafp2/;
					} else { $_ =~ s/__$ph_stafp2\__//; }
		   }
		   if (/__$ph_stafp3\__/o) {
					if (extr($i_stafm3)) {
					  $_ =~ s/__$ph_stafp3\__/$i_stafp3/;
					} else { $_ =~ s/__$ph_stafp3\__//; }
		   }
		   if (/__$ph_stafp4\__/o) {
					if (extr($i_stafm4)) {
					  $_ =~ s/__$ph_stafp4\__/$i_stafp4/;
					} else { $_ =~ s/__$ph_stafp4\__//; }
		   }
		   if (/$ph_list1/o) {
		      if (length($liste1values) > 3) {
				my $text;
				my $k = 0;
			    if ($pagetype < 1) {
					$text = "<FORM NAME=\"A$xarticle" . '1' . "\"><SELECT NAME=\"liste1\">";
					foreach my $i (split(/,/,$liste1values)) {
					   my ($z1,$z2) = split(/:/,$i);   ## wg. Artikelnummerergänzung
					   if ($opt1 == $k) { $ot = "<OPTION SELECTED> $z1\n";}
					   else  {$ot = "<OPTION> $z1\n";}
					   $text = $text . $ot; ++$k;
					}
					$text = $text . "</SELECT></FORM>\n";
				} else {
					$text = "<SELECT NAME=\"l1__$xarticle\">";
					foreach my $i (split(/,/,$liste1values)) {
					   my ($z1,$z2) = split(/:/,$i);   ## wg. Artikelnummerergänzung
					   if ($opt1 == $k) { $ot = "<OPTION value=$k SELECTED> $z1\n";}
					   else  {$ot = "<OPTION value=$k> $z1\n";}
					   $text = $text . $ot; ++$k;
					}
					$text = $text . "</SELECT>\n";					
				}	
				$_ =~ s/$ph_list1/$text/;
		      } else {
				$_ =~ s/$ph_list1//;
		      }
		   }
		   if (/$ph_list2/o) {
		      if (length($liste2values) > 3) {
				my $text;
				my $k = 0;
			    if ($pagetype < 1) {
					$text = "<FORM NAME=\"A$xarticle" . '2' . "\"><SELECT NAME=\"liste2\">";
					foreach my $i (split(/,/,$liste2values)) {
						   my ($z1,$z2) = split(/:/,$i);   ## wg. Artikelnummerergänzung
						   if ($opt2 == $k) { $ot = "<OPTION value=$k SELECTED> $z1\n";}
						   else  {$ot = "<OPTION> $z1\n";}
						   $text = $text . $ot; ++$k;
					}
					$text = $text . "</SELECT></FORM>\n";	
				} else {
					$text = "<SELECT NAME=\"l2__$xarticle\">";
					foreach my $i (split(/,/,$liste2values)) {
						   my ($z1,$z2) = split(/:/,$i);   ## wg. Artikelnummerergänzung
						   if ($opt2 == $k) { $ot = "<OPTION value=$k SELECTED> $z1\n";}
						   else  {$ot = "<OPTION value=$k> $z1\n";}
						   $text = $text . $ot; ++$k;
					}
					$text = $text . "</SELECT>\n";	
				}
				$_ =~ s/$ph_list2/$text/;
		      } else {
				$_ =~ s/$ph_list2//;
		      }
		   }
 		   if ((/__catalog__/) &&  ($called_by_cgi)) {
				$ebenerc_text="";
				if ( ($pgid > 9) && ($pgid < 1200000000) ) { 
				#------- find referenced Pages ----------
					my ($i,$ip,$pg,$ppg,$u_ebene);
					foreach $p (@ppagenr) {if ($p == $pgid) {$ip = $i;} ++$i;}
					$ppg = $parent_pagenr[$ip];
	
					## Seitenindex finden
					$i = 0;
					foreach $p (@parent_pagenr) {
					if (($p == $ppg) && ($ppagenr[$i] == $pgid))
					{$iref_pages = $i;last;} ++$i;}

# Für Artikeldetails, wenn der Aufruf über eine Verzeichnisseite erfolgt, muss $iref_pages korrigiert werden
#                   Wird die aktuelle Seite als Parent gefunden, dann existieren Unterseiten
#					--> Unterebenen werden eingeblendet, es wird aber keine davon markiert
#					u_ebene korrigiert die Darstellung des Kataloges bei Artikeldetails auf Verzeichnisseiten
					$u_ebene = 0; $i = 0;
					foreach $p (@parent_pagenr) {
					if ($p == $pgid) {$iref_pages = $i; $u_ebene = 1; last;}++$i;}
					ebenerec(0,$iref_pages,"",findlevel($ip)-1+$u_ebene,$u_ebene);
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
		   $_ =~ s|$ph_ergaenz1|$i_ergaenz1|o;
		   $_ =~ s|$ph_ergaenz2|$i_ergaenz2|o;
		   $_ =~ s|$ph_ergaenz3|$i_ergaenz3|o;
		   $_ =~ s|$ph_ergaenz4|$i_ergaenz4|o;
	       
		   domacro(0,0,$v_itemcnt,$#sitem_id);

		   foreach my $i (@extitemname) {
			   if (/__$i\__/) {
					$_ =~ s/__$i\__/$ivalue{$i}/;
			   }
		   }
		   foreach my $i (@extitemexname) {
			   if (/__$i\__/) {
#  					plog "xxxx: @extitemexname $i $ivalue{$i} $_ \n";
					$_ =~ s/__$i\__/$ivalue{$i}/;
			   }
		   }
		   if ($pagetype == 2) { ## Kein anzkaufen Input
			   $_ =~ s|(http://)?$ph_xformcart|$script_home/iboshop.cgi?placecart$pgid!$subpage,$key,$itid:1|oi;
		   } else {
			   $_ =~ s|(http://)?$ph_xformcart|$script_home/iboshop.cgi?placecart$pgid!$subpage,$key|oi;
		   } 
		   $_ = &standardids($_);
	    }
		if (length($buffername)) { ## für HTMLMAIL
			push(@$buffername,$_);
		} else {
			print $_;
		}
   }
}

###############################################################################
#   read Catalog
#
sub readCatalog {
#	plog "readCatalog($_[0],$_[1],$_[2])\n";
    myreadCatalog($_[0],$_[1],$_[2]);
}

###############################################################################
#  system error
#
sub syserr {
	require "Ibocart.pm";
	ack_sys_err(@_);
}

###############################################################################
# not_avaliable
#
sub not_avaliable {
	require "Ibocart.pm";
	message($_[0],$RES{"$lng-TEXT030"},$pimage[$PGIDS_PAGEINDEX{8}]);
}

###########################################
# erezugt automatische Elemente des Headers
sub standardheader {
	 my $x =  $_[0];
	 my $pt = $_[1]; ## pagetype
	 my $tmplpath = $_[2];

	 # letztes Element der Pfadliste (Dateiname) entfernen
	 $tmplpath =~ /^(.*\/)/;  $tmplpath = $1; 

	 ## muss direkt hinter head stehen
	 if ($x =~ /<HEAD>/i && $called_by_cgi) {
			 my $s = "<head>\n<base href=\"$script_home/$tmplpath\">\n<!-- ShopPilot $IBOShop_version -->\n";
			 $x =~ s|<HEAD>|$s|io;
	 }
	 if ($x =~ /<\/HEAD>/i && $called_by_cgi && ($pt == 0)) {
 			 &JSFunct(); ## nur einblenden bei  pagetype 0
	 }
	 return $x;
}

###########################################
# javascript Funktionen
sub JSFunct {
	print "<SCRIPT> \n function inwk(pgid,id,article,start,pack,min) { \n";
	print "wkdate = new Date() \n";
	print "var fullpath, varart,wknr; var xarticle = article.replace(/-/g,\"\")\n";
	my $t = qq [
		if (eval('document.Anz' + xarticle)) {
			wknr = eval('document.Anz' + xarticle + '.A' + xarticle).value 
		} else {wknr = '1'}
	];
	print $t;

	$t = qq [
	if (eval('document.Arv' + xarticle)) {
		var radioGroup = eval('document.Arv' + xarticle + '.variant')
		var value; for (var b = 0; b < radioGroup.length; b++) {
		if (radioGroup[b].checked) value = radioGroup[b].value;}
		if (value) varart= value
		else { alert ('$RES{"$lng-TEXT120"}'); return;}
	} else if (eval('document.Alv' + xarticle)) {
		var list = eval('document.Alv' + xarticle + '.variant');
		if (!list.selectedIndex && 0) {alert ('$RES{"$lng-TEXT122"}'); return;}
		varart = list.options[list.selectedIndex].value;
	} else {
		varart = article;
	}
	if ((min > 1) && (wknr < min)) {alert ('$RES{"$lng-TEXT202"}'); return;}
	if ((pack > 1) && (wknr%pack != 0)) {alert ('$RES{"$lng-TEXT200"}'); return;}
	wknr = ':' + wknr;
	];
	print $t;
    $t = qq[
		var li1,li2,li1i,li2i;
		li1 = eval('document.A' + xarticle + '1');
		if (li1) { 
			li1i = eval('document.A' + xarticle + '1.liste1.selectedIndex');
			if (!li1i && 0) {alert ('$RES{"$lng-TEXT124"}'); return;}
		}
		li2 = eval('document.A' + xarticle + '2');
		if (li2) {
			li2i = eval('document.A' + xarticle + '2.liste2.selectedIndex');
			if (!li2i && 0) {alert ('$RES{"$lng-TEXT124"}'); return;}
		}
		if (li1 && li2) {
			fullpath=pgid +',' + id +','+ varart + ':' + li1i + ':' + li2i + wknr + ',' + start + ',' + wkdate.getTime() 
		} else if (li1)  {
			fullpath=pgid +',' + id +','+ varart + ':' + li1i + wknr +',' + start + ',' + wkdate.getTime() 
		} else if (li2) {
		    fullpath=pgid +',' + id +','+ varart + ':' + li2i + wknr + ',' + start + ',' + wkdate.getTime() 
		} else {
			fullpath=pgid +',' + id +','+ varart + wknr + ',' + start + ',' + wkdate.getTime() 
		}
	];
	print $t;
	if (defined &Callback::js_placecart_insertion) {
		print &Callback::js_placecart_insertion();
	}
	print "location.replace(\"$script_home/iboshop.cgi?placecart\" + fullpath)";
	print "\n}\n";

	print "function infav(pgid,id,article,start) { \n";
	print "wkdate = new Date() \n";
	print "var fullpath\n";
	print "fullpath=pgid +',' + id +','+ article + ',' + start + ',' + wkdate.getTime()\n";
	print "location.replace(\"$script_home/iboshop.cgi?favadd\" + fullpath)";
	print "\n}\n";
	print "function delfav(pgid,id,article,start) { \n";
	print "wkdate = new Date() \n";
	print "var fullpath\n";
	print "fullpath=pgid +',' + id +','+ article + ',' + start + ',' + wkdate.getTime()\n";
	print "location.replace(\"$script_home/iboshop.cgi?favdel\" + fullpath)";
	print "\n}\n";
	print "</SCRIPT>\n";
}

#print header
sub pheader {
#	plog "pheader $do_not_print_content\n";
	if ($called_by_cgi) {
			if (!$do_not_print_content) {print "Content-type: text/html\n";}
			if ($_[0] == 1) {print "Pragma: no-cache\n"; print "Expires: Thu, 01 Dec 1997 16:00:00 GMT\n";}
			if (!$set_key_cookie) {print "\n"} else { print "Set-Cookie: SHOPPILOT_KEY=$key; path=/; \n\n";}
	}
}

# format price für Listboxen
sub lfp {
	if (($_[0]=~/\d/) && ($_[0] >= 0)) { ## ist Preis vorhanden?
	my $f = "h,h A";
	# <BR> Tags raus, wg. Netscape
	$f =~ s/<BR>/ /g;
	$f =~ s/\s*$//;     ## remove trailing blanks
	return &dopformat($_[0],$f);
	} else {return "";}
}

# format price
sub fp {
	if (($_[0]=~/\d/)) { ## ist Preis vorhanden?
	my $f = "h,h A";
	$f =~ s/\s*$//;     ## remove trailing blanks
	return &dopformat($_[0],$f);
	} else {return "";}
}

# format price fixed
sub fpf {
	my $f = "h,h A";
	$f =~ s/\s*$//;     ## remove trailing blanks
	return &dopformat($_[0],$f,8);
}

# format price for mail
sub fpm {
#	plog "fpm:$_[0]\n";
	my $f = "h,h A";
	$f =~ s/<[^>]*>/ /g; ## HTML tags durch blank ersetzen.
	$f =~ s/&[^;]*;/ /g; ## Sonderzeichen durch blank ersetzen
	$f =~ s/\s*$//;      ## remove trailing blanks
	return &dopformat($_[0],$f,8); ## width = 8
}

# Wert, Format, Vorkommastellen
sub dopformat {
	my $p  = $_[0];
	my $fs = $_[1];
	my $w = $_[2];
	my ($t,$ta,$d,$da); ## tausender Z.,dezimal Z.
	my $h ='DM';
	my $a ='EUR';
	if ($fs eq '') {
		if ($w) {	
			$p  = sprintf("%$w.2f",$p);
			$p  =~s/\./$DLIM/;  ## Punkt durch Komma oder Punkt ersetzen
		}
#		plog "dopf:$p\n";
		return $p; 
	}
	my $l = "h"; ## Trennzeichen bestimmen
	$fs =~s/($l\.|$l,)?$l(\.|,)$l/#_/; ## #_ für Ersetzung
	$t= $1;$d= $2;
	$t=~s/h//;$l = "a";
	$fs =~s/($l\.|$l,)?$l(\.|,)$l/#_/;
	$ta= $1;$da= $2;
	$ta=~s/a//;
# Eingangszahl normieren
	if ($p =~/,\d/) {
		$p =~s/\.//; ## evtl. Tauender Punkt entfernen
		$p =~s/,/\./; ## Komma durch Punkt ersetzen
	} else {
		$p =~s/,//; ## evtl. Tausender Komma entfernen
	}
	$p =~ s/\D*([-]\d*\.{0,1}\d*).*/$1/; ## Text entfernen
	$pa  = $p /"1.955830";	my $rpa = $pa * 10000 % 100;
	if ($rpa >= 55) { ## kaufmaenische Rundung
	$pa = $pa - $rpa/10000 + 0.01;
	} else { $pa = $pa - $rpa/10000;}
	
	$p = sprintf("%$w.2f",$p);
	if ($t) {$p = inserttz($p,$t);}
	if ($d eq ',') {$p =~ s/\.(\d\d)$/,$1/;} 

	$pa = sprintf("%$w.2f",$pa);
	if ($t) {$pa = inserttz($pa,$ta);}
	if ($da eq ',') {$pa =~ s/\.(\d\d)$/,$1/;} 
	
	## nicht vorkommende Zeichen
	$fs =~ s/A/Y/; 	$fs =~ s/H/X/;
	$fs =~ s/#_/$p/; $fs =~ s/X/$h/;
	$fs =~ s/#_/$pa/;$fs =~ s/Y/$a/;
	return $fs;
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
  
# return PageType 0=normal
#                 1=form
#                 2=form detailseite ohne anzkauen
sub read_templ {
	my $file = $_[0];
	my $count = $_[1] + 1;
	@lines = (); ## sollte in aufrufender Funktio als local def.
	my $ret = read_templ_work($file,$count);
	if (defined &Callback::after_read_template) {
		&Callback::after_read_template($key,$file,$count);
	}
	return $ret
}

sub read_templ_work {
	my $file = $_[0];
	my $count = $_[1];
	my $found = 0;
	my $pagetype = 0;
	my ($items_per_line,$lines_per_page);
	my ($inmodule,$loopitem,$loopitem); 
	my @ltail =(); 	my @litem =();
 	my $looptail = 0; my $loopitem = 0;
	$items_per_page = 0; ## Anzahl der Items pro Seite
#	plog "-1--$file--$count\n";
    open($file, "< $file")
       ||  &syserr("23-6 $file doesn't exist $!\n"); 
 LINE: while (<$file>) {
		if ($looptail) { push(@ltail,$_); next LINE; }
		if ($loopitem) {
		    if (/(.*)<!--spmacro:enditem-->(.*)/) { push(@litem,$1); $loopitem = 0; $looptail=1;
			 push(@ltail,$2); }
		    else { push(@litem,$_); }  next LINE;
		}
		if (/<\s*body/i) { #Nach Ende des Headers aufrufen
			if (defined &Callback::begin_read_template) {
				# liest die Daten bei Adminseiten ein
				$count = &Callback::begin_read_template($key,$file,$count);
				$g_user_count = $count;
			}
		}		 
		if ($inmodule) {
		    if (/(.*)-->(.*)/) { $module.=$1; $inmodule = 0; push(@ltail,$2);
				## SSP Hilfsfunktionen laden
				require "Ibossp.pm";
				## Perl Code ausführen
				$module = "package $modulename;\n" . $module . "\nreturn 1;\n"; 
#				plog "++++ $module\n";
				my $out = eval $module;
				syserr("parsing error 123-6 in $file: $@\n") if $@; ## in case of execution error
			}
			else {$module.=$_;} next LINE;
		}
		if (/.*<!--spmacro:(.*)/) {
#			plog "$1\n";
# 	z.B.	<!--spmacro:loopitem4.2--> 4 zeilen a 2 Artikel
			if ($1 =~/loopitem(\d*)(\.(\d*))?-->(.*)/) { 
				push(@litem,$4);
				if ($1 > 0) { 
				   if ($3) { $items_per_line = $3;}
				   else  {$items_per_line = 1;}
				   $lines_per_page = $1;
				   $items_per_page = $items_per_line*$lines_per_page;
				   if (($count - $prod) > $items_per_page) { 
						$count = $lines_per_page; } else ## emuliert ceil-Funktion
						{$count= int(($count - $prod)/$items_per_line - 0.1) + 1;}
				}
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
			if ($1 =~/include\((.*\.(ipl|htm.?))\)-->(.*)/) {
				my $a=$1;
				if ($2 =~ /htm.?/) {$a = "$catalog_home/$a";} else {$a= $1;}
				read_templ_work($a,$count);
				$_ = $3; ## Rest der Zeile
			}
			if ($1 =~/pagetype\((\w*)\)/) {
				$pagetype = $1;	   
				$_ = $3; ## Rest der Zeile
			}

  		}
		if ((!$inmodule) && (!$loopitem) && (!$looptail)) {push(@lines,$_);}
 	}
	if ($#litem >= 0) {
	#	plog "-2----$count\n";
		my $n; for($n=0; $n < $count; ++$n) {push(@lines,@litem);}}
	push(@lines,@ltail);
	close(DATA);
	return $pagetype;
}

##################################################################
# Funktionen für SSP
#

# führt SPSP-Macro aus
sub domacro {
	my $itemnr  = $_[0];
	my $noitems = $_[1];
	my $vitemnr = $_[2];
	my $novitems= $_[3];
	my $iteration=$_[4]; ## zeigt Artikelauflistung an

#	print LOG "xxxxxxxxxx: $i_itemcnt|$itemnr\n";
	my $retvalue = 0;
    while (/__(\w+)::(\w+)__/) { ## Macros
			my $ln = $_;
	  	    $g_xp = "";
			my $c="$1\:\:$2";
			if ($iteration) {
				if ($sspcount{$c}) {
					++$i_itemcnt;
					++$itemnr;
					setStatusi(); $retvalue = 1;
				} 
				# ret ungleich "noinc" itemcnt erhöhen
				# ret "noinc" itemcnt nicht erhöhen
				if ( "noinc" ne (&$c($itemnr,$noitems,$vitemnr,$novitems)) ) {
					++$sspcount{$c};
				}
			} else {
				&$c($itemnr,$noitems,$vitemnr,$novitems);
			}
			$_ = $ln;
			s/__(\w+)::(\w+)__/$g_xp/; 
    }
	return $retvalue;
}

# Textausgabe anstelle eines Macros
sub mprint {
  $g_xp .= $_[0]; ## in globaler Variable ablegen
}

# Formvar ablegen
# $_[0] eindeutiges Kennzeichen
sub cart_put_formvars {
	require "Ibocart.pm"; cart_form("_" . $_[0]);
}

# Formvar lesen
# $_[0] eindeutiges Kennzeichen
sub cart_get_formvars {
	my $name = $_[0];
	require "Ibocart.pm";
    my $cart=$temp_cart_dir . "/" . $key;
#	plog "cart $cart\n";
	refresh_form($cart,"_" . $name);
}

sub GetNewKey {
	$_ = $host; my $ak = $host;
	if (/\d+\.\d+\.\d+\.\d+/) { $ak =~ s/(\d+\.\d+)\.\d+\.\d+.//;
	} else {  $ak = reverse($_); $ak =~ s/(\w+\.\w+)//; }
# zusätzlicher Key aus Hostnamen, wobei nur die ersten beiden
# Elemente berücksichtigt werden
	return int($acttime - 723346756) . unpack("%16i",$ak);
}

# bei abgelaufenen Sessions 0 zurückgeben
sub IsSessionValid() {
	my $x = $_[0];	$x =~ /^(\d{9})/;
	my $timeout = "0";
	if (($1 > 1000000) && ($timeout)) {
		if (time() - ($1 + 723346756) > 3600*$timeout) {
			return 0;
		} else {
		    return 1;
	    }
	}
	return 1;
}
