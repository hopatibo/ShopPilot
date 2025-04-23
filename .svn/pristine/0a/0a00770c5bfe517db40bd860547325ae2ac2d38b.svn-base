// Shop.cpp: Implementierung der Klasse CShop.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "istool.h"
#include "Util.h"
#include "istooldoc.h"
#include "catobj.h"
#include "StyleTempl.h"
#include "catattrib.h"
#include "pilotini.h"
#include "Shop.h"
#include "StaticBuilder.h"
#include "Regex.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////
HTMLMakro::HTMLMakro()
{
	selected = 0; //standard
	Picture.catfile = FALSE;
}

HTMLMakro::~HTMLMakro()
{

}

void HTMLMakro::SetText(int index,CString str) {
	str.Replace("\\\"","\"");
	Text[index] = str;
	if (index == 1)  {//Picture als Datei merken
		Picture.SetFilenameNoChange(str);
	}
};

CString HTMLMakro::GetText(int index) {
	CString s = Text[index];
	s.Replace("\"","\\\""); // lang::systemtext benötigt geqotete "
	return s; 
};

CString HTMLMakro::GetTextHTML(int index) {
	CString s;
	CUtil::HTMLConv(Text[index],s);
	s.Replace("\"","\\\""); // lang::systemtext benötigt geqotete "
	return s;
};




//-------------------------------------------------------------------------------------
IMPLEMENT_SERIAL( od_selected_attrib, CObject,VERSIONABLE_SCHEMA | SCHEMA)
void od_selected_attrib::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << name;
		ar << description;
		ar << defaultcol;
	} else {	// loading code
		ar >> name;
		ar >> description;
		ar >> defaultcol;
	}
}

IMPLEMENT_SERIAL( CSubCatalog, CObject,VERSIONABLE_SCHEMA | SCHEMA)


CSubCatalog::CSubCatalog () {
	// für ODBC-Import
	subcat[0].description =  _T("Artikel-Ident.");
	subcat[1].description =  _T("KD-Bestellnr");
	subcat[2].description =  _T("Preis");
	subcat[3].description = _T("Staffelmenge 1");
	subcat[4].description = _T("Staffelpreis 1");
	subcat[5].description = _T("Staffelmenge 2");
	subcat[6].description = _T("Staffelpreis 2");
	subcat[7].description = _T("Staffelmenge 3");
	subcat[8].description = _T("Staffelpreis 3");
	subcat[9].description = _T("Staffelmenge 4");
	subcat[10].description = _T("Staffelpreis 4");

	subcat_pages[0].description = DN_PAGEEX_PGID;
	subcat_pages[1].description = DN_PAGEEX_DESCR;
	subcat_pages[2].description = DN_PAGEEX_TITLE;
	subcat_pages[3].description = DN_PAGEEX_TEMPL;

	od_table_subcat_pages = "";
	m_subcat_pages_import_mode = -1; // nichts ausgewählt

	m_zeilenumbruch = 1;

	auto_hide_page =  FALSE;
	auto_active_newitem = FALSE;
	auto_active_newpage = FALSE;
}

CSubCatalog::~CSubCatalog () {
	while (subcat_extra_attribs.GetCount()) {
		od_selected_attrib* pAttr = (od_selected_attrib*) subcat_extra_attribs.RemoveHead();
		delete pAttr;
	}
}

void CSubCatalog::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		ar << name;
		ar << subcatid;
		ar << od_table_subcat;

		for ( int k = 0;  k <= MAX_SUBARTIKEL_ATTRIB ; ++k) {
			ar << subcat[k].name;
			ar << subcat[k].description;
		}
		ar << m_subcat_import_mode;
		ar << m_zeilenumbruch;
		ar << langname;
		ar << auto_active_newitem;
		ar << auto_hide_page;
		ar << auto_active_newpage; //reserviert

		ar << od_table_subcat_pages;
		ar << m_subcat_pages_import_mode;
		for ( int k = 0;  k <= MAX_SUBPAGES_ATTRIB ; ++k) {
			ar << subcat_pages[k].name;
			ar << subcat_pages[k].description;
		}

		subcat_extra_attribs.Serialize(ar);
		subcat_page_extra_attribs.Serialize(ar);
	} else {
		ar >> name;
		ar >> subcatid;
		ar >> od_table_subcat;

		for ( int k = 0;  k <= MAX_SUBARTIKEL_ATTRIB_1512 ; ++k) {
			ar >> subcat[k].name;
			ar >> subcat[k].description;
		}
        // Staffelpreis 4
        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 139) {
    		for ( int k = MAX_SUBARTIKEL_ATTRIB_1512 + 1;  k <= MAX_SUBARTIKEL_ATTRIB ; ++k) {
    			ar >> subcat[k].name;
    			ar >> subcat[k].description;
	    	}
        }
        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 145) {
			ar >> m_subcat_import_mode;
		} else
			m_subcat_import_mode = -1; //keine Anwahl

        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 147) {
			ar >> m_zeilenumbruch;
		}
        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 150) {
			ar >> langname;
		}
        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 151) {
			ar >> auto_active_newitem;
			ar >> auto_hide_page;
			ar >> auto_active_newpage; //reserviert
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 160) {
			ar >> od_table_subcat_pages;
			ar >> m_subcat_pages_import_mode;
    		for ( int k = 0;  k <= MAX_SUBPAGES_ATTRIB ; ++k) {
    			ar >> subcat_pages[k].name;
    			ar >> subcat_pages[k].description;
	    	}
        }

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 166) {
			subcat_extra_attribs.Serialize(ar);
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 176) {
			subcat_page_extra_attribs.Serialize(ar);
		}

	}
}


IMPLEMENT_SERIAL( CShop, CObject,VERSIONABLE_SCHEMA | SCHEMA)

//		ACCESS = 0,
//		MySQL  = 1,
//		SQLSRV = 2,
//		ACCE97 = 3,
//		MARIADB =4,


// für Shop auf Server und lokaler Shop (im perl script)
CString CShop::dbi_connect_str[MAX_DB]      = {"ODBC:","mysql:","ODBC:","ODBC:","mysql:"};
// für Replikation zum Server und lokal gilt der Connect-String

// Maximallänge eines Statments
int CShop::db_stmt_length[MAX_DB] = {32000,32000,64000,32000,32000};
// Wieviel Inserts in einem Statment
int CShop::db_multi_insert[MAX_DB] = {1,30,1,1,30};
 
CString CShop::db_sql_pricerange[MAX_DB] = {
	" AND (INT($t_item.PRICE) BETWEEN $pvon AND $pbis)", 
	" AND ( REPLACE($t_item.PRICE,',','.') >= $pvon AND REPLACE($t_item.PRICE,',','.') <= $pbis)",
	" AND (INT($t_item.PRICE) BETWEEN $pvon AND $pbis)", 
	" AND (INT($t_item.PRICE) BETWEEN $pvon AND $pbis)", 
	" AND ( REPLACE($t_item.PRICE,',','.') >= $pvon AND REPLACE($t_item.PRICE,',','.') <= $pbis)"
};

CString CShop::db_sql_pricerange_variants[MAX_DB] = {
	" AND (INT($t_sitm.PRICE) BETWEEN $pvon AND $pbis)", 
	" AND ( REPLACE($t_sitm.PRICE,',','.') >= $pvon AND REPLACE($t_sitm.PRICE,',','.') <= $pbis)",
	" AND (INT($t_sitm.PRICE) BETWEEN $pvon AND $pbis)", 
	" AND (INT($t_sitm.PRICE) BETWEEN $pvon AND $pbis)", 
	" AND ( REPLACE($t_sitm.PRICE,',','.') >= $pvon AND REPLACE($t_sitm.PRICE,',','.') <= $pbis)"
};

CString CShop::db_vend_name[MAX_DB] = {
	"ACCESS", 
	"MySQL",
	"SQLSRV", 
	"ACCE97",
	"MySQL"
};

CString CShop::db_vend_driver[MAX_DB] = {
	"DRIVER={Microsoft Access Driver (*.mdb)};", 
	"DRIVER={MySQL ODBC 3.51 Driver};",
	"DRIVER={SQL Server};", 
	"DRIVER={Microsoft Access Driver (*.mdb)};", 
	"DRIVER={MySQL ODBC 5.3 ANSI Driver};"
};

CShop::CShop()
{
	SetDefaults();
	m_pStaticBuilder = new CStaticBuilder(this);
	m_pLogfile = new CFile();

	CString username = ""; username.GetEnvironmentVariable("USERNAME");
	CString computername = ""; computername.GetEnvironmentVariable("COMPUTERNAME");
	m_strLogfile = "pilotlog-" + username + "@" + computername + ".txt";
	m_strLogfileOld = "pilotlog-" + username + "@" + computername + ".txt.old";
	
	{ // Versionsinformationen dyn. auslesen und in VERSION und V_DATUM speichern
		CString filename = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\spilot.exe";
		DWORD dwHandle = 0;
		DWORD dwLength = 0;
		char *pData;
		dwLength = GetFileVersionInfoSize(filename, &dwHandle);
		pData = (char*) malloc(dwLength);
		GetFileVersionInfo(filename, NULL, dwLength, pData);

		char *bufferVersion;
		DWORD dwBufferVersionLength = 0;
		char *bufferBuild;
		DWORD dwBufferBuildLength = 0;
		VerQueryValue(pData, "\\StringFileInfo\\040704b0\\FileVersion", (LPVOID*)&bufferVersion, (PUINT)&dwBufferVersionLength); 
		VerQueryValue(pData, "\\StringFileInfo\\040704b0\\InternalName", (LPVOID*)&bufferBuild, (PUINT)&dwBufferBuildLength); 

		VERSION = CString(bufferVersion);
		V_DATUM = CString(bufferBuild);

#if defined _DEMO
		VERSION += " CE";
#endif

		delete pData;
	}
}

CShop::~CShop()
{
	delete m_pStaticBuilder; m_pStaticBuilder = NULL;
	delete m_pLogfile; m_pLogfile = NULL;
}



CShop::zs CShop::Zahlungssysteme[] = {
	{"easykonto",ZS_EASYKONTO,0},
	{"easykonto2",ZS_EASYKONTO2,0},
	{"paybox basic",7711,0},
	{"paybox standard",7712,0},
	/*{"cybercash POSH",3787,0},*/
	{"paysafecard test",7844,0},
	{"paysafecard",7845,0},
	{"iclear",4389,0},
	{"mpay24",5382,0},
	{"saferpay",9228,0},
	{"saferpay-windows",9229,0},
	{"saferpay-hi",ZS_SAFERPAY_HI,0},
	{"worldpay",2202,0},
	{"paypal",3791,0},
	{"paypal Multi Account",PAYPALMUTIACCOUNT,5},
	{"POSH",ZS_POSH,0},
	{"aposto",ZS_APOSTO,0},
	{"telecash CreditCard",ZS_TELECASH_CC,0},
	{"telecash DebitCard",ZS_TELECASH_DC,0},
	{"telecash Giropay",ZS_TELECASH_GP,0},
	{"telecash v2 CreditCard",ZS_TELECASH2_CC,0},
	{"telecash v2 DebitCard",ZS_TELECASH2_DC,0},
	{"telecash v2 Giropay",ZS_TELECASH2_GP,0},
	{"Sofortueberweisung",ZS_SOFORTUEBW,4},
	{"Paymorrow",ZS_PAYMORROW,0},
	{"CIC",ZS_CIC,0},
	{"Klarna",ZS_KLARNA,0},
	{"MultiSafepay",ZS_MULTISAFEPAY,0},
	{"saferpay-hi2",ZS_SAFERPAY_HI2,0},
	{"paypal express", ZS_PAYPAL_EXPRESS,0},
	{"PayDirekt", ZS_PAYDIREKT,0},
	{"PayPal Plus", ZS_PAYPALPLUS,0},
	{"PayPal Checkout", ZS_PAYPALCHECKOUT,0},
	{"",0}
};



void CShop::SetDefaults()
{   // sprachabhängig
	Makro[M_DETAIL].standard ="TEXT100";
	Makro[M_INHALT].standard ="TEXT101";
	Makro[M_ZURUECK].standard ="TEXT102";
	Makro[M_BESTELLEN].standard ="TEXT104"; 
	Makro[M_WARENKORB].standard ="TEXT103";
	Makro[M_SBESTELLEN].standard ="TEXT105";
	Makro[M_SHOWWK].standard ="TEXT107";
	Makro[M_DELWK].standard ="TEXT109";
	Makro[M_FAVHINZU].standard ="TEXT112";
	Makro[M_FAVLOESCH].standard ="TEXT113";
	Makro[M_DELART].standard ="TEXT113";

	Makro[M_DETAIL].ident ="__detail__";
	Makro[M_INHALT].ident ="__inhalt__";
	Makro[M_ZURUECK].ident ="__zurueck__";
	Makro[M_BESTELLEN].ident ="__bestellen__";
	Makro[M_WARENKORB].ident ="__id__";
	Makro[M_SBESTELLEN].ident ="__sbestellen__";
	Makro[M_SHOWWK].ident ="__wkorbanzeigen__";
	Makro[M_DELWK].ident ="__wkloeschen__";
	Makro[M_FAVHINZU].ident ="__favhinzu__";
	Makro[M_FAVLOESCH].ident ="__favloesch__";
	Makro[M_DELART].ident ="__wkposloesch__";

	iboshop.SetFilename(CC_iboshop);
	iboshop.cgi		= TRUE;
	iboshop.catfile = FALSE;
	iboshop.autogen = TRUE;

	ibocart.SetFilename(CC_ibocart);
	ibocart.cgi		= TRUE;
	ibocart.catfile = FALSE;
	ibocart.autogen = TRUE;

	ibouser.SetFilename(CC_ibouser);
	ibouser.cgi		= TRUE;
	ibouser.catfile = FALSE;
	ibouser.autogen = TRUE;

	ibodata.SetFilename(CC_ibodata);
	ibodata.cgi		= TRUE;
	ibodata.catfile = FALSE;
	ibodata.autogen = TRUE;

	ibolang.SetFilename(CC_ibolang);
	ibolang.cgi		= TRUE;
	ibolang.catfile = FALSE;
	ibolang.autogen = TRUE;

	mytexts.SetFilename(CC_mytexts);
	mytexts.cgi		= TRUE;
	mytexts.catfile = FALSE;
	mytexts.autogen = TRUE;

	ibossp.SetFilename(CC_ibossp);
	ibossp.cgi		= TRUE;
	ibossp.catfile = FALSE;
	ibossp.autogen = TRUE;

	ibosb.SetFilename(CC_ibosb);
	ibosb.cgi		= TRUE;
	ibosb.catfile = FALSE;
	ibosb.autogen = TRUE;

	ibopay.SetFilename(CC_ibopay);
	ibopay.cgi		= TRUE;
	ibopay.catfile = FALSE;
	ibopay.autogen = TRUE;

	iboesd.SetFilename(CC_iboesd);
	iboesd.cgi		= TRUE;
	iboesd.catfile = FALSE;
	iboesd.autogen = TRUE;

	ibosicom.SetFilename(CC_ibosicom);
	ibosicom.cgi = TRUE;
	ibosicom.catfile = FALSE;
	ibosicom.autogen = TRUE;

	ibolib.SetFilename(CC_ibolib);
	ibolib.cgi = TRUE;
	ibolib.catfile = FALSE;
	ibolib.autogen = TRUE;

	ibostatic.SetFilename(CC_ibostatic);
	ibostatic.cgi = TRUE;
	ibostatic.catfile = FALSE;
	ibostatic.autogen = TRUE;

	//Javascript-Funktionen aus iboshop.cgi ausgelagert und eigene Datei erstellt.
	jsfunct.SetFilename(CC_jsfunct);
	jsfunct.catfile = FALSE;
	jsfunct.autogen = TRUE;

	index2.SetFilename("index2.html");
	index2.catfile    = FALSE;
	index2.autogen    = TRUE;

	IndexName.catfile = FALSE;
	IndexName.autogen = TRUE;

	// HTML-Startseite
	jsm_html.SetFilename("jsm.html");
	jsm_html.catfile    = FALSE;
	jsm_html.enabled    = FALSE;
	jsm_html.autogen    = TRUE;

	// Javascript Menü
	jsm_js.SetFilename("jsm.js");
	jsm_js.catfile    = FALSE;
	jsm_js.enabled    = FALSE;
	jsm_js.autogen    = TRUE;

	incr_save = FALSE;
	m_destin = 0;

    CgiOnSrvAlias    ="";
	m_password       ="";
	LocWebServer     ="";
	LocCgiOnServer   ="";
	LocCgiOnSrvAlias ="";
	for (int i = 0; i < M_LAST; ++i) {
		CString s;
		Makro[i].selected=0;
		s; Makro[i].SetText(0,"") ;
		s; Makro[i].SetText(1,"");
		s; Makro[i].SetText(2,"");
	    Makro[i].miticon = FALSE;
	}
	m_username;
	m_ftpwwwroot;
	m_ftpserver;
	m_destin;
	incr_save = FALSE;
	CTime t1(1990, 3, 19, 22, 15, 0);
	LastSaved = t1 ;
	LastSavedLoc = t1 ;
	LicenseKey = "";

	m_ust_immer_anz = 0;
	m_UstSatz = 19.0f;
	m_UstSatz2 = 7.0f;
	m_UstSatz3 = 1.5f;
	m_UstSatz4 = 16.0f;
	m_UstSatz5 = 5.0f;
	m_UstSatz6 = 0.5f;
	m_neueustdate = "1593558001"; // 1. Juli 2020
	m_UstText = "Umsatzsteuer";

	m_rabatt_immer_anz = 0;
	m_RabattSatz    = 2.5f;
	m_RabattText    = "Rabatt";
	m_RabattAb.SetCurrency(1000,0);

	m_versandk_immer_anz = 0;
	m_VersandKText = "Versandkosten" ;
	m_VersandKBis.SetCurrency(0,0);
	m_VersandKBetrag.SetCurrency(200,0);

	m_rabatt_imWK_anz = 0; 
	m_ust_imWK_anz = 1;   
	m_versandk_imWK_anz = 0;
	SecureWebServer = "";

	HauptWaehrung	= "EUR";
	AltWaehrung		= "EUR";
	wumrechnung		= 1.00000;
	wformat			= 0;
	
    // bei Neuanlage default
	lang_name = "deutsch,de";

	crypt_on = 0;

	// für ODBC-Import
	artikel[0].description =  _T("Seiten-Ref.");
	artikel[0].defaultcol = CN_PGID;
	artikel[1].description =  _T("Artikel-Nr");
	artikel[1].defaultcol = CN_ARTIKEL;
	artikel[2].description =  _T("Beschreibung");
	artikel[2].defaultcol = CN_BESCHR;
	artikel[3].description =  _T("Preis");
	artikel[3].defaultcol = CN_PREIS;
	artikel[4].description =  _T("Bild-Datei");
	artikel[4].defaultcol = CN_BILD;
	artikel[5].description =  _T("Zustatztext");
	artikel[5].defaultcol = CN_ZUSATZT;
	artikel[6].description =  _T("Deltailvorlage");
	artikel[6].defaultcol = CN_DETAILV;
	artikel[7].description =  _T("Detailbild");
	artikel[7].defaultcol = CN_DETAILBILD;
	artikel[8].description =  _T("Detailbeschr.");
	artikel[8].defaultcol = CN_DETAILBESCHR;
	artikel[9].description =  _T("Listenref1");
	artikel[9].defaultcol = CN_LISTE1;
	artikel[10].description = _T("Listenref2");
	artikel[10].defaultcol = CN_LISTE2;
	artikel[11].description = _T("Steuersatz");
	artikel[11].defaultcol = CN_STEUERSATZ;
	artikel[12].description = _T("Hauptartikel");
	artikel[12].defaultcol = "";
	artikel[13].description = _T("Ergaenzung1");
	artikel[13].defaultcol = CN_ERGAENZ1;
	artikel[14].description = _T("Ergaenzung2");
	artikel[14].defaultcol = CN_ERGAENZ2;
	artikel[15].description = _T("Ergaenzung3");
	artikel[15].defaultcol = CN_ERGAENZ3;
	artikel[16].description = _T("Ergaenzung4");
	artikel[16].defaultcol = CN_ERGAENZ4;
	artikel[17].description = _T("Staffelmenge 1");
	artikel[17].defaultcol = CN_STAFFELMENGE1;
	artikel[18].description = _T("Staffelpreis 1");
	artikel[18].defaultcol = CN_STAFFELPREIS1;
	artikel[19].description = _T("Staffelmenge 2");
	artikel[19].defaultcol = CN_STAFFELMENGE2;
	artikel[20].description = _T("Staffelpreis 2");
	artikel[20].defaultcol = CN_STAFFELPREIS2;
	artikel[21].description = _T("Staffelmenge 3");
	artikel[21].defaultcol = CN_STAFFELMENGE3;
	artikel[22].description = _T("Staffelpreis 3");
	artikel[22].defaultcol = CN_STAFFELPREIS3;
	artikel[23].description = _T("Staffelmenge 4");
	artikel[23].defaultcol = CN_STAFFELMENGE4;
	artikel[24].description = _T("Staffelpreis 4");
	artikel[24].defaultcol = CN_STAFFELPREIS4;

	seiten[0].description =  _T("Seiten-Ident.");
	seiten[0].defaultcol = CN_PAGE_PGID;
	seiten[1].description =  _T("Seiten-Ref.");
	seiten[1].defaultcol = CN_PAGE_PPGID;
	seiten[2].description =  _T("Beschreibung");
	seiten[2].defaultcol = CN_PAGE_DESCR;
	seiten[3].description =  _T("Vorlage-Datei");
	seiten[3].defaultcol = CN_PAGE_TEMPL;
	seiten[4].description =  _T("Bild-Datei");
	seiten[4].defaultcol = CN_PAGE_IMG;
	seiten[5].description =  _T("Titel");
	seiten[5].defaultcol = CN_PAGE_TITLE;
	seiten[6].description =  _T("Icon");
	seiten[6].defaultcol = CN_PAGE_ICON;

	listen[0].description =  _T("Listen-Ident.");
	listen[0].defaultcol = "LIID";
	listen[1].description =  _T("Listenwert");
	listen[1].defaultcol = "DESCR";

	autoindex  = 1;
	autoindex2 = 1;

	zusatzinmail = 0;
	index_keywords = 0;

	logotext="<small>ShopPilot Enterprise</small>";
	CatalogOnServerAsym="";
	logotext3="0"; //ftp_passive

	m_db_protokoll = true;
	m_db_verbose = 2; //ausführlich

	m_minderk_immer_anz = 0;
	m_MinderKText = "Mindermenge" ;
	m_MinderKBis.SetCurrency(50,0);
	m_MinderKBetrag.SetCurrency(4,80);

   	m_afe = afeiboshop;


	db_loc_vend = ACCESS;
	db_vend = MySQL;

	userrec[0].description = "KundenNr";
	userrec[0].defaultcol = CN_KUNDENID;
	userrec[1].description = "HaendlerId";
	userrec[1].defaultcol = CN_HAENDLER;
	userrec[2].description = "Loginname";
	userrec[2].defaultcol = CN_LOGIN;
	userrec[3].description = "Password";
	userrec[3].defaultcol = CN_PASSWD;
	userrec[4].description = "Anmerkung";
	userrec[4].defaultcol = CN_ANMERKUNG;
	userrec[5].description = "Anrede";
	userrec[5].defaultcol = CN_ANREDE;
	userrec[6].description = "Vorname";
	userrec[6].defaultcol = CN_VORNAME;
	userrec[7].description = "Name";
	userrec[7].defaultcol = CN_NAME;
	userrec[8].description = "Firma";
	userrec[8].defaultcol = CN_FIRMA;
	userrec[9].description = "Ort";
	userrec[9].defaultcol = CN_ORT;
	userrec[10].description = "PLZ";
	userrec[10].defaultcol = CN_PLZ;
	userrec[11].description = "Strasse";
	userrec[11].defaultcol = CN_STRASSE;
	userrec[12].description = "email";
	userrec[12].defaultcol = CN_EMAIL;
	userrec[13].description = "tel";
	userrec[13].defaultcol = CN_TEL;
	userrec[14].description = "fax";
	userrec[14].defaultcol = CN_FAX;
	userrec[15].description = "LKZ";
	userrec[15].defaultcol = CN_LKZ;
	userrec[16].description = "Rabatt";
	userrec[16].defaultcol = CN_GENERALRABATT;
	userrec[17].description = "Preisfaktor";
	userrec[17].defaultcol = CN_PREISFAKTOR;
	userrec[18].description = "Subkatalog";
	userrec[18].defaultcol = CN_SUBCATID;
	userrec[19].description = "Benutzertyp";
	userrec[19].defaultcol = CN_CUSTTYPE;


	addressrec[0].description = "AddressNr";
	addressrec[0].defaultcol = CN_ADRNR;
	addressrec[1].description = "KundenNr";
	addressrec[1].defaultcol = CN_KUNDENID;
	addressrec[2].description = "Adr. Type";
	addressrec[2].defaultcol = CN_ADRTYPE;
	addressrec[3].description = "Anmerkung";
	addressrec[3].defaultcol = CN_ANMERKUNG;
	addressrec[4].description = "Anrede";
	addressrec[4].defaultcol = CN_ANREDE;
	addressrec[5].description = "Vorname";
	addressrec[5].defaultcol = CN_VORNAME;
	addressrec[6].description = "Name";
	addressrec[6].defaultcol = CN_NAME;
	addressrec[7].description = "Firma";
	addressrec[7].defaultcol = CN_FIRMA;
	addressrec[8].description = "Ort";
	addressrec[8].defaultcol = CN_ORT;
	addressrec[9].description = "PLZ";
	addressrec[9].defaultcol = CN_PLZ;
	addressrec[10].description = "Strasse";
	addressrec[10].defaultcol = CN_STRASSE;
	addressrec[11].description = "email";
	addressrec[11].defaultcol = CN_EMAIL;
	addressrec[12].description = "tel";
	addressrec[12].defaultcol = CN_TEL;
	addressrec[13].description = "fax";
	addressrec[13].defaultcol = CN_FAX;
	addressrec[14].description = "LKZ";
	addressrec[14].defaultcol = CN_LKZ;
	addressrec[15].description = "Zusatz";
	addressrec[15].defaultcol = CN_ZUSATZ;


	kiprec[0].description = CN_ARTIKEL;
	kiprec[0].defaultcol = CN_ARTIKEL;
	kiprec[1].description = CN_KUNDENID;
	kiprec[1].defaultcol = CN_KUNDENID;
	kiprec[2].description = CN_PREIS;
	kiprec[2].defaultcol = CN_PREIS;
	kiprec[3].description = CN_USERITEM;
	kiprec[3].defaultcol = CN_USERITEM;
	kiprec[4].description = CN_STAFFELMENGE1;
	kiprec[4].defaultcol = CN_STAFFELMENGE1;
	kiprec[5].description = CN_STAFFELPREIS1;
	kiprec[5].defaultcol = CN_STAFFELPREIS1;
	kiprec[6].description = CN_STAFFELMENGE2;
	kiprec[6].defaultcol = CN_STAFFELMENGE2;
	kiprec[7].description = CN_STAFFELPREIS2;
	kiprec[7].defaultcol = CN_STAFFELPREIS2;
	kiprec[8].description = CN_STAFFELMENGE3;
	kiprec[8].defaultcol = CN_STAFFELMENGE3;
	kiprec[9].description = CN_STAFFELPREIS3;
	kiprec[9].defaultcol = CN_STAFFELPREIS3;
	kiprec[10].description = CN_STAFFELMENGE4;
	kiprec[10].defaultcol = CN_STAFFELMENGE4;
	kiprec[11].description = CN_STAFFELPREIS4;
	kiprec[11].defaultcol = CN_STAFFELPREIS4;


	lb_default = "0";
	auto_hide  = "0";

	bool_prefixenable = 0;

	lv_index_datei = TRUE; //mit index Datei
	lv_logoff = FALSE;
	lv_haendler ="";

	auto_download_lines = 1000;
	auto_download = FALSE;

	m_exp_xml = FALSE;
	m_exp_xml_dir = "";
	m_exp_csv = FALSE;
	m_exp_csv_file ="";
	m_exp_newonly = FALSE;

	ReactionSheet *myRS;

	//-----------------------------------------------
	all_udcs[0].Name	       = "udc_newpw";
	all_udcs[0].Description    = "Neuanmeldung: Benutzer kann Passwort eingeben";

	myRS  = new ReactionSheet;
	all_udcs[0].Reactions.RemoveAll();
	all_udcs[0].Reactions.Add(myRS);
    myRS->CaptionID  = IDD_FSHEET_CAPTION1_1; //"Passwort OK";
	myRS->nameofmail1 = "Mail an Händler"; 
	myRS->nameofmail2 = "Mail an Kunde";
	myRS->nameofsubj  = "Betreff";

	//-----------------------------------------------
	all_udcs[1].Name	       = "udc_newuser";
	all_udcs[1].Description    = "Neuanmeldung: Benutzer kann Daten eingeben";

	myRS  = new ReactionSheet;
	all_udcs[1].Reactions.RemoveAll();
	all_udcs[1].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION2_1; //"Benutzerdaten OK";
	myRS->nameofmail1 = "Mail an Händler"; 
	myRS->nameofmail2 = "Mail an Kunde";
	myRS->nameofsubj  = "Betreff";
	
	
	//-----------------------------------------------
	all_udcs[2].Name	       = "udc_pwlost";
	all_udcs[2].Description    = "Benutzer kann Password über Email anfordern";

	myRS  = new ReactionSheet;
	all_udcs[2].Reactions.RemoveAll();
	all_udcs[2].Reactions.Add(myRS);
	myRS->CaptionID  =  IDD_FSHEET_CAPTION3_1; //Anforderung ok
	myRS->nameofmail1 = "Mail an Händler"; 
	myRS->nameofmail2 = "Mail an Kunde";
	myRS->nameofsubj  = "Betreff";
	
	myRS  = new ReactionSheet;
	all_udcs[2].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION3_2; //"Email nicht gefunden";
	myRS->nameofmail1 = "Mail an Händler";
	myRS->nameofmail2 = "";
	myRS->nameofsubj  = "Betreff";
	
	//-----------------------------------------------
	all_udcs[3].Name	       = "udc_chguserdata";
	all_udcs[3].Description    = "Benutzer kann seine Daten und/oder Passwort ändern";

	myRS  = new ReactionSheet;
	all_udcs[3].Reactions.RemoveAll();
	all_udcs[3].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION4_1; //"Daten geändert";
	myRS->nameofmail1 = "Mail an Händler"; 
	myRS->nameofmail2 = "Mail an Kunde";
	myRS->nameofsubj  = "Betreff";
	
	//-----------------------------------------------
	all_udcs[4].Name	       = "udc_recommend";
	all_udcs[4].Description    = "Benutzer kann Empfehlungsmail versenden";

	myRS  = new ReactionSheet;
	all_udcs[4].Reactions.RemoveAll();
	all_udcs[4].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION5_1;  // "abschicken";
	myRS->nameofmail1 = "Empfehlungsmail"; 
	myRS->nameofmail2 = "Mail an Händler";
	myRS->nameofsubj  = "Betreff";


	//-----------------------------------------------
	all_udcs[5].Name	       = "udc_newuser_autopw";
	all_udcs[5].Description    = "Neuanmeldung: Benutzer kann Daten eingeben, erhält Pasword per eMail";

	myRS  = new ReactionSheet;
	all_udcs[5].Reactions.RemoveAll();
	all_udcs[5].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION2_1; //"Benutzerdaten OK";
	myRS->nameofmail1 = "Mail an Händler"; 
	myRS->nameofmail2 = "Mail an Kunde";
	myRS->nameofsubj  = "Betreff";


	//-----------------------------------------------
	all_udcs[6].Name	       = "udc_newuser_autopw_check";
	all_udcs[6].Description    = "Neuanmeldung: Benutzer kann Daten eingeben, erhält Pasword per eMail\
 die Anmeldung ist nur gültig, wenn der Domainname des Kunden mit dem des Händlers übereinstimmt";

	myRS  = new ReactionSheet;
	all_udcs[6].Reactions.RemoveAll();
	all_udcs[6].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION2_1; //"Benutzerdaten OK";
	myRS->nameofmail1 = "Mail an Händler"; 
	myRS->nameofmail2 = "Mail an Kunde";
	myRS->nameofsubj  = "Betreff";

	myRS  = new ReactionSheet;
	all_udcs[6].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION7_2; //"falsche eMail";
	myRS->nameofmail1 = ""; 
	myRS->nameofmail2 = "";
	myRS->nameofsubj  = "";

	//-----------------------------------------------
	all_udcs[7].Name	       = "udc_feedback";
	all_udcs[7].Description    = "Allgemeines Kontakt- oder Feedbackformular, kann auch für mehrstufieg Formulare verwendet werden.";

	myRS  = new ReactionSheet;
	all_udcs[7].Reactions.RemoveAll();
	all_udcs[7].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION2_1; //"Benutzerdaten OK";
	myRS->nameofmail1 = "Mail an Händler"; 
	myRS->nameofmail2 = "Mail an Kunde";
	myRS->nameofsubj  = "Betreff";

	//-----------------------------------------------
	all_udcs[8].Name	       = "udc_cond_feedback";
	all_udcs[8].Description    = "Allgemeines Formular mit Verzweigungsmöglichkeit. Dazu dient das Feld UDCCOND.";

	myRS  = new ReactionSheet;
	all_udcs[8].Reactions.RemoveAll();
	all_udcs[8].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION6_1; //"Bedingung trifft zu";
	myRS->nameofmail1 = "Mail an Händler"; 
	myRS->nameofmail2 = "Mail an Kunde";
	myRS->nameofsubj  = "Betreff";

	myRS  = new ReactionSheet;
	all_udcs[8].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION6_2; //"Bedingung trifft nicht zu";
	myRS->nameofmail1 = "Mail an Händler";
	myRS->nameofmail2 = "Mail an Kunde";
	myRS->nameofsubj  = "Betreff";

	//-----------------------------------------------
	all_udcs[9].Name	       = "udc_auction_data";
	all_udcs[9].Description    = "Übergabe von Auktionsdaten in den Shop: Artikel-, Kundendaten .";

	myRS  = new ReactionSheet;
	all_udcs[9].Reactions.RemoveAll();
	all_udcs[9].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION2_1; //"Benutzerdaten OK";
	myRS->nameofmail1 = "Mail an Händler"; 
	myRS->nameofmail2 = "Mail an Kunde";
	myRS->nameofsubj  = "Betreff";

	//-----------------------------------------------
	all_udcs[10].Name	       = "udc_show_cart";
	all_udcs[10].Description   = "Aufruf des Warenkorbs.";

	myRS  = new ReactionSheet;
	all_udcs[10].Reactions.RemoveAll();
	all_udcs[10].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION2_1; //"Benutzerdaten OK";
	myRS->nameofmail1 = "Mail an Händler"; 
	myRS->nameofmail2 = "Mail an Kunde";
	myRS->nameofsubj  = "Betreff";

	//-----------------------------------------------
	all_udcs[11].Name	       = "udc_newuser_singlestep";
	all_udcs[11].Description    = "Neuanmeldung: Benutzer kann Daten und Login/Passwort in einem einzigen Formular eingeben";

	myRS  = new ReactionSheet;
	all_udcs[11].Reactions.RemoveAll();
	all_udcs[11].Reactions.Add(myRS);
	myRS->CaptionID  = IDD_FSHEET_CAPTION2_1; //"Benutzerdaten OK";
	myRS->nameofmail1 = "Mail an Händler"; 
	myRS->nameofmail2 = "Mail an Kunde";
	myRS->nameofsubj  = "Betreff";

	/*m_sb_auto = FALSE;
    m_sb_linkliste = FALSE;
    m_sb_autoindex2 = FALSE;
    m_sb_index_seiten_nr = 0;*/

	m_catcss = FALSE;

	//TEMP_AHE
	m_strTabHeight = "5px";
	m_strTabWidthLeft = "5px";
	m_strTabWidthRight = "5px";

	m_zeilenumbruch				= 1; //Zeilenumbruch entfernen
	m_cat_import_mode			= 1;
	m_user_import_mode			= 1;		
	m_address_import_mode			= 1;		
	m_order_import_mode			= 1;
	artikel_bei_import_loeschen	= 0;

	kundeauto = FALSE; // Kunden automatisch anlegen
	startkdnr  = 0;	// Startnummer für Kundennr
	startbstnr = 0; // Startnummer für Bestellnummer

	haendlerwechsel_erlauben = FALSE;
	m_wk_loeschen = FALSE;

	orderrec[0].description = "BestellNr";
	orderrec[0].defaultcol = CN_ORDERNR;
	orderrec[1].description = "Subkatalog";
	orderrec[1].defaultcol = CN_ITEMEX_SCID;
	orderrec[2].description = "HaendlerId";
	orderrec[2].defaultcol = "MERCHID";
	orderrec[3].description = "SessionId";
	orderrec[3].defaultcol = CN_OITEM_SESSIONID;
	orderrec[4].description = "Status";
	orderrec[4].defaultcol = CN_STATUS;
	orderrec[5].description = "Shippinginfo";
	orderrec[5].defaultcol = CN_TRACKINGCODE;
	orderrec[6].description = "Bestellzeit";
	orderrec[6].defaultcol = CN_ORDERDATE;
	orderrec[7].description = "KundenNr";
	orderrec[7].defaultcol = CN_KUNDENID;

	oposrec[0].description = "BestellNr";
	oposrec[0].defaultcol = CN_OITEM_ORDERNR;
	oposrec[1].description = "Artikel-Nr";
	oposrec[1].defaultcol = CN_OITEM_ITEMID;
	oposrec[2].description = "Listenwert1";
	oposrec[2].defaultcol = CN_OITEM_ITEMLIST1;
	oposrec[3].description = "Listenwert2";
	oposrec[3].defaultcol = CN_OITEM_ITEMLIST2;
	oposrec[4].description = "Anzahl";
	oposrec[4].defaultcol = CN_OITEM_COUNT;
	oposrec[5].description = "Preis";
	oposrec[5].defaultcol = CN_OITEM_PRICE;
	oposrec[6].description = "Status";
	oposrec[6].defaultcol = CN_OITEM_STATUS;
	oposrec[7].description = "Memo1";
	oposrec[7].defaultcol = CN_OITEM_ITEMMEMO1;
	oposrec[8].description = "Memo2";
	oposrec[8].defaultcol = CN_OITEM_ITEMMEMO2;

	// Datenreplikation abschalten
	dra_orders = FALSE;
	dra_user = FALSE;
	dra_address = FALSE;
	dra_items = FALSE;
	dra_pages = FALSE;
	dra_lists = FALSE;
	dra_kip = FALSE;


	datenbankschema_veraendert_local = FALSE;
	datenbankschema_veraendert_remote = FALSE;
	m_nopics = FALSE;
	m_noerrmsg = FALSE;
	m_bNoMD5 = FALSE;
	m_nNoMD5Size = 1; // 1 MB

	m_bAutoUpdateCurrencys = FALSE;
	m_strSortName = "";
	m_bSortAscending = TRUE;

	staffel_prozent = 0;
	staffel_varianten_prozent = 0;

	m_bSyncAutoGenImagesOnReplication = FALSE;
    m_bInlineMessages =  FALSE;
    m_lb_fetext = FALSE;

	datenbankschema_veraendert_local_reason = DB_STRUCT_CHANGE_UNKNOWN;
	datenbankschema_veraendert_remote_reason = DB_STRUCT_CHANGE_UNKNOWN;

	m_bASN = FALSE;
	m_bASNSub = FALSE;
	m_nASNStart = 10;
	m_nASNSubStart = 20;
	m_bASNSortByCount = FALSE;

	od_table_merch = "";
	m_merch_import_mode = 0;

	m_bTolSuche = FALSE;
	m_bSynSuche = FALSE;

	m_usesftp = FALSE;

}

void CShop::Serialize( CArchive& ar )
{
	CString temp;
	if( ar.IsStoring( ) )
	{
		ar << m_LocalWeb;
		ar << m_Catalog;
		ar << lang_name;
		ar << (int) ShopLayout;

		ar << WebServer;
		ar << CatalogOnServer;
		ar << CgiOnServer;

		ar << CgiOnSrvAlias;
		ar << m_password;

		ar << LocWebServer;
		ar << LocCgiOnServer;
		ar << LocCgiOnSrvAlias;


		for (int i = 0; i <= M_LAST - 3 - 4; ++i) {
			ar << Makro[i].selected;
			ar << Makro[i].GetText(0);
			ar << Makro[i].GetText(1);
			ar << Makro[i].GetText(2);
			ar << (int) Makro[i].miticon;
		}
		ar << m_username;
		ar << m_ftpwwwroot;
		ar << m_ftpserver;
		ar << m_destin;
        // neu SCHEMA 146 
        ar << m_afe;

		ar << (int) incr_save;
		ar << LastSaved;
		ar << LastSavedLoc;
		ar << LicenseKey;

		ar << m_ust_immer_anz;
		ar << m_UstSatz;     
		ar << m_UstText;     
		ar << m_ust_netto_preise;

		ar <<  m_rabatt_immer_anz;
		ar <<  m_RabattSatz; 
		ar <<  m_RabattText; 
		ar <<  m_RabattAb;   

		ar << m_versandk_immer_anz;
		ar << m_VersandKBetrag;    
		ar << m_VersandKText;  
		ar << m_VersandKBis;

		// sicher bestellen
		ar << Makro[M_LAST - 3 - 3].selected;
		ar << Makro[M_LAST - 3 - 3].GetText(0);
		ar << Makro[M_LAST - 3 - 3].GetText(1);
		ar << Makro[M_LAST - 3 - 3].GetText(2);
		ar << (int) Makro[M_LAST - 3 - 3].miticon;

		ar << SecureWebServer;

		// ab 1.1
		ar << HauptWaehrung;
		ar << AltWaehrung;
		ar << wumrechnung;
		ar << wformat;
		ar << wformatstr;
		ar << wfformatstr;

		ar << crypt_on;

		// Warenkorb anzeigen
		ar << Makro[M_LAST - 3 - 2].selected;
		ar << Makro[M_LAST - 3 - 2].GetText(0);
		ar << Makro[M_LAST - 3 - 2].GetText(1);
		ar << Makro[M_LAST - 3 - 2].GetText(2);
		ar << (int) Makro[M_LAST - 3 - 2].miticon;

		// ab 1.22
		for (int k = 0; k <= MAX_ARTIKEL_ATTRIB_203 -4 ; ++k) {
			ar << artikel[k].name;
			ar << artikel[k].description;
			ar << seiten[k].name;
			ar << seiten[k].description;
			ar << listen[k].name;
			ar << listen[k].description;
		}
		ar <<  od_table_artikel;
		ar <<  od_table_seiten;
		ar <<  od_table_listen;

		ar <<  od_database;
		ar <<  autoindex;
		ar <<  autoindex2;
 
		// Steuersatz ab 2.0
		ar << artikel[MAX_ARTIKEL_ATTRIB_203 -3].name;
		ar << artikel[MAX_ARTIKEL_ATTRIB_203 -3].description;
		ar << seiten[MAX_ARTIKEL_ATTRIB_203  -3].name;
		ar << seiten[MAX_ARTIKEL_ATTRIB_203  -3].description;
		ar << listen[MAX_ARTIKEL_ATTRIB_203  -3].name;
		ar << listen[MAX_ARTIKEL_ATTRIB_203  -3].description;

		ar << zusatzinmail;
		ar << index_keywords;

		ar << m_UstSatz2;
		ar << m_UstSatz3;

		// Hauptartikel ab 2.02
		// Ergaenzung1 und Ergaenzung2
		for ( int k = MAX_ARTIKEL_ATTRIB_203 -2; k <= MAX_ARTIKEL_ATTRIB_203 ; ++k) {
			ar << artikel[k].name;
			ar << artikel[k].description;
			ar << seiten[k].name;
			ar << seiten[k].description;
			ar << listen[k].name;
			ar << listen[k].description;
		}
		ar << logotext;
		ar << CatalogOnServerAsym;

		logotext3.Format("%d",ftp_passive);
		ar << logotext3;

		ar << def_templ_verz;
		ar << def_templ_produ;

		ar << def_templ_detail;

		// Warenkorb loeschen
		ar << Makro[M_LAST - 3 - 1].selected;
		ar << Makro[M_LAST - 3 - 1].GetText(0);
		ar << Makro[M_LAST - 3 - 1].GetText(1);
		ar << Makro[M_LAST - 3 - 1].GetText(2);
		ar << (int) Makro[M_LAST - 3 - 1].miticon;

		ar << m_SelStyleName;

		ar << m_db_name;
		ar << m_loc_db_name;

		//Enterprise
		for ( int k = MAX_ARTIKEL_ATTRIB_203 + 1; k <= MAX_ARTIKEL_ATTRIB_1512 ; ++k) {
			ar << artikel[k].name;
			ar << artikel[k].description;
			ar << seiten[k].name;
			ar << seiten[k].description;
			ar << listen[k].name;
			ar << listen[k].description;
		}

		ar << m_db_protokoll;
		ar << m_minderk_immer_anz;
		ar << m_MinderKBetrag;
		ar << m_MinderKText;
		ar << m_MinderKBis;
		ar << m_db_verbose;

		ar << db_loc_vend;
		ar << db_vend;
	
		
		for(int k = 0; k <= MAX_USERREC_ATTRIB - 3 ; ++k) {
			ar << userrec[k].name;
			ar << userrec[k].description;
		}
		ar << od_table_userrec;

		for ( int i = M_LAST - 3; i < M_LAST; ++i) {
			ar << Makro[i].selected;
			ar << Makro[i].GetText(0);
			ar << Makro[i].GetText(1);
			ar << Makro[i].GetText(2);
			ar << (int) Makro[i].miticon;
		}
		ar << lb_default;
		ar << auto_hide;
		ar << auto_active;
		ar << xhtmltagend;

		ar << bool_prefixenable;

		int k = MAX_USERREC_ATTRIB -2; //preisfaktor
		ar << userrec[k].name;
		ar << userrec[k].description;
		++k;
		ar << userrec[k].name;  // subkatalog
		ar << userrec[k].description;
		++k;
		ar << userrec[k].name;  // Benutzerdatentyp
		ar << userrec[k].description;

		ar << datenbankschema_veraendert_local;
		ar << datenbankschema_veraendert_remote;

		iboshop.Serialize(ar);
		ibocart.Serialize(ar);
		ibodata.Serialize(ar);
		index2.Serialize(ar); // index2
		IndexName.Serialize(ar); //index
		jsm_html.Serialize(ar);
		jsm_js.Serialize(ar);
		ibouser.Serialize(ar);

		ar << auto_download_lines;
		ar << auto_download; 

		ar << m_exp_xml;
		ar << m_exp_xml_dir;
		ar << m_exp_csv;
		ar << m_exp_csv_file;

        // Staffelpreis 4
   		for ( int k = MAX_ARTIKEL_ATTRIB_1512 + 1; k <= MAX_ARTIKEL_ATTRIB ; ++k) {
			ar << artikel[k].name;
			ar << artikel[k].description;
			ar << seiten[k].name;
			ar << seiten[k].description;
			ar << listen[k].name;
			ar << listen[k].description;
		}

		ar << artikel_bei_import_loeschen; // 141

		// ENTFERNT IN VERSION 2.20 (SCHEMA 154)
		// ar <<  m_sb_folder; // 142
		// ar <<  m_sb_auto;
		// erweitert 146
		// ar <<  m_sb_linkliste;
		// ar <<  m_sb_index_seiten_nr;
		// ar <<  m_sb_autoindex2;
		// ar <<  m_sb_index_folder;
		// bis 146 

		ar <<  last_mail_subject;
		ar <<  last_mail_from;
		ar <<  last_mail_template;

		ar <<  m_cat_import_mode;
		ar <<  m_user_import_mode;
		ar <<  m_bwegdaten_naendern;

        // neu 146
        ar <<  lv_index_datei;
	    ar <<  lv_logoff;
	    ar <<  lv_haendler;
        ar <<  m_catcss;
		ar <<  m_zeilenumbruch;

		// Serialisierung der Tabs - nachträglich in eingebaut!
		m_fileTab_left.Serialize(ar); 
		m_fileTab_left_a.Serialize(ar); 
		m_fileTab_topleft.Serialize(ar);
		m_fileTab_topleft_a.Serialize(ar);
		m_fileTab_top.Serialize(ar);
		m_fileTab_top_a.Serialize(ar);
		m_fileTab_topright.Serialize(ar);
		m_fileTab_topright_a.Serialize(ar);
		m_fileTab_right.Serialize(ar);
		m_fileTab_right_a.Serialize(ar);
		ar << m_strTabBgcolor;
		ar << m_strTabBgcolor_a;
		ar << m_strTabFontname;
		ar << m_strTabFontname_a;
		ar << m_strTabFontsize;
		ar << m_strTabFontsize_a;
		ar << m_strTabFontcolor;
		ar << m_strTabFontcolor_a;
		ar << m_strTabCurrentTemplateDir;
		ar << m_strTabHeight,
		ar << m_strTabWidthLeft,
		ar << m_strTabWidthRight;
		//neu 150 (2.10)
		ar << kundeauto ; // Kunden automatisch anlegen
		ar << startkdnr;	// Startnummer für Kundennr
		ar << startbstnr ; // Startnummer für Bestellnummer
		ar << haendlerwechsel_erlauben ;
		// 151 2.10 beat5
		ar << m_wk_loeschen;
		for (int i = 0; i <= MAX_ORDERREC_ATTRIB; ++i) {
			ar << orderrec[i].name;
			ar << orderrec[i].description;
		}
		for (int i = 0; i <= MAX_OPOSREC_ATTRIB - 2; ++i) {
			ar << oposrec[i].name;
			ar << oposrec[i].description;
		}
		ar << od_table_order; //2.10
		ar << od_table_opos;  //2.10

		// 2.10 RC1 (152)
		ar << dra_orders;
		ar << dra_user;
		ar << dra_items;
		ar << dra_pages;

		ar << m_exp_newonly;

		ar << m_order_import_mode;
		ar << m_exp_xmltoansi;

		// 2.20
		ar << m_nopics;
		ar << m_noerrmsg;
		m_waehrungen.Serialize(ar); 
		ar << m_bAutoUpdateCurrencys;
		m_pStaticBuilder->Serialize(ar);
		ar << m_strSortName;
		ar << m_bSortAscending;

		for (int i = MAX_OPOSREC_ATTRIB - 1; i <= MAX_OPOSREC_ATTRIB; ++i) {
			ar << oposrec[i].name;
			ar << oposrec[i].description;
		}
		// 2.50 TODO
		ar << staffel_prozent;
		ar << staffel_varianten_prozent;

		ar << m_sqlscript;
		ar << m_strReserve2;
		ar << m_strReserve3;

		ar << m_nASNStart;
		ar << m_nASNSubStart;
		ar << m_nReserve3;

		ar << m_bInlineMessages;
		ar << m_lb_fetext;
		ar << m_bSyncAutoGenImagesOnReplication;

		ar << datenbankschema_veraendert_local_reason;
		ar << datenbankschema_veraendert_remote_reason;

		ar << m_bASN;
		ar << m_bASNSub;
		ar << m_bASNSortByCount;
		ar << online_daten_einlesen;
		ar << dra_lists;
		ar << m_bMD5PWDOnline;
		ar << m_bMD5PWDWorkcenter;
		ar << m_bMD5PWDRewriteAllOnlinePasswords;
		ar << m_bMD5PWDRewriteAllLiveviewPasswords;
		ar << m_bReserve10;

		ar << od_table_merch;
		ar << m_merch_import_mode;

		ar << m_bNoMD5;
		ar << m_nNoMD5Size;
		m_SynonymList.Serialize(ar); // FÜR SCHEMA 164
		ar << m_bTolSuche;
		ar << m_bSynSuche;
		//ab 171
		ar << m_neueustdate;
		CString temp;
		temp.Format("%f.2",m_UstSatz4);
		ar << temp;
		temp.Format("%f.2",m_UstSatz5);
		ar << temp;
		temp.Format("%f.2",m_UstSatz6);
		ar << temp;
		ar << m_str171Reserve5;
		ar << m_str171Reserve6;
		ar << m_str171Reserve7;

		ar << m_kip_import_mode;
		ar << m_n171Reserve2;
		ar << m_n171Reserve3;
		ar << m_n171Reserve4;
		ar << m_n171Reserve5;
		ar << m_n171Reserve6;
		ar << m_n171Reserve7;

		ar << dra_kip;
		ar << m_usesftp;
		ar << m_b171Reserve3;
		ar << m_b171Reserve4;
		ar << m_b171Reserve5;
		ar << m_b171Reserve6;
		ar << m_b171Reserve7;

		for (int i = 0; i <= MAX_ADDRESSREC_ATTRIB; ++i) {
			ar << addressrec[i].name;
			ar << addressrec[i].description;
		}
		ar << od_table_addressrec;
		ar << dra_address;
		ar << m_address_import_mode;

		for (int i = 0; i <= MAX_KIPREC_ATTRIB; ++i) {
			ar << kiprec[i].name;
			ar << kiprec[i].description;
		}
		ar << od_table_kiprec;
		ar << m_kip_import_mode;
	}
	else /*----------------------------------------------------------*/
	{  
		int nVersion = ar.GetObjectSchema();
		int k = ((CIstoolApp*) AfxGetApp())->DocVersion;
		if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;
		CString dummy;
		ar >> m_LocalWeb;
		ar >> dummy; // m_Catalog wird aus Document ermittelt !!!
		ar >> lang_name;
		int i; ar >> i; ShopLayout = (CShop::Layouts) i;

		if (((CIstoolApp*) AfxGetApp())->DocVersion < 132) {
			ar >> temp;
			IndexName.SetFilename(temp);
		}
		ar >> WebServer;
		ar >> CatalogOnServer;
		ar >> CgiOnServer;
		if (CatalogOnServer.GetLength() < 2) {
			// Aus Sicherheitsgründen darf nicht auf die Root des Webservers zugegriffen werden, es muss immer ein Unterverzeichnis sein
			// . und leer ist hier nicht erlaubt.
			AfxMessageBox("Das Katalogverzeichnis darf nicht leer sein.\n Es muss ein Ordnername (z.B. meinkatalog) angegeben werden.\n\
Sie können den Eintrag unter Projekt | Webeinstellungen korrigieren",MB_ICONSTOP);
		}	
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 7) {
			ar >> CgiOnSrvAlias;
			ar >> m_password;

			ar >> LocWebServer;
			ar >> LocCgiOnServer;
			ar >> LocCgiOnSrvAlias;

			for (int i = 0; i <= M_LAST - 3 - 4; ++i) {
				CString s;
				ar >> Makro[i].selected;
				ar >> s; Makro[i].SetText(0,s);
				ar >> s; Makro[i].SetText(1,s);
				ar >> s; Makro[i].SetText(2,s);
				int k; ar >> k;
			    Makro[i].miticon = (k != 0);
			}

			ar >> m_username;
			ar >> m_ftpwwwroot;
			ar >> m_ftpserver;
			ar >> m_destin;
            if (((CIstoolApp*) AfxGetApp())->DocVersion >= 146) {
			    int i;
			    ar >> i;
			    m_afe  = (EAutoFtpErstellen) i;
            }

			int k;
			ar >> k;
			incr_save =  (k != 0);
			ar >> LastSaved;
			ar >> LastSavedLoc;
		} 
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 8) {
			ar >> LicenseKey;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 9) {
			ar >> m_ust_immer_anz;
			ar >> m_UstSatz;     
			ar >> m_UstText;     
			ar >> m_ust_netto_preise;

			// wg. Fehler in < 2.02
 			if (((CIstoolApp*) AfxGetApp())->DocVersion >= 15) {
				ar >>  m_rabatt_immer_anz;
			} else 	ar <<  m_rabatt_immer_anz;

			ar >>  m_RabattSatz; 
			ar >>  m_RabattText; 
			ar >>  m_RabattAb;   

			ar >> m_versandk_immer_anz;
			ar >> m_VersandKBetrag;    
			ar >> m_VersandKText;  
			ar >> m_VersandKBis;

			// sicher bestellen
			CString s;
			ar >> Makro[M_LAST - 3 - 3].selected;
			ar >> s; Makro[M_LAST - 3 - 3].SetText(0,s);
			ar >> s; Makro[M_LAST - 3 - 3].SetText(1,s);
			ar >> s; Makro[M_LAST - 3 - 3].SetText(2,s);
			int k; ar >> k;
			Makro[M_LAST - 3 - 3].miticon =  (k != 0);

			ar >> SecureWebServer;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 10) {

			ar >> HauptWaehrung;
			ar >> AltWaehrung;
			ar >> wumrechnung;
			ar >> wformat;
			ar >> wformatstr;
			ar >> wfformatstr;
			ar >> crypt_on;

		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 12){
			// Warenkorb anzeigen
			CString s;
			ar >> Makro[M_LAST - 3 - 2].selected;
			ar >> s; Makro[M_LAST - 3 - 2].SetText(0,s);
			ar >> s; Makro[M_LAST - 3 - 2].SetText(1,s);
			ar >> s; Makro[M_LAST - 3 - 2].SetText(2,s);
			int k; ar >> k;
			Makro[M_LAST - 3 - 2].miticon = (k != 0);
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 13){
		// ab 1.22
			for (int i = 0; i <= (MAX_ARTIKEL_ATTRIB_203 -4); ++i) {
				ar >> artikel[i].name;
				ar >> artikel[i].description;
				ar >> seiten[i].name;
				ar >> seiten[i].description;
				ar >> listen[i].name;
				ar >> listen[i].description;
			}
			ar >>  od_table_artikel;
			ar >>  od_table_seiten;
			ar >>  od_table_listen;

			ar >>  od_database;
			ar >>  autoindex;
			ar >>  autoindex2;
		}
		//ab 2.0
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 14 ){
			// Steuersatz
			ar >> artikel[MAX_ARTIKEL_ATTRIB_203-3].name;
			ar >> artikel[MAX_ARTIKEL_ATTRIB_203-3].description;
			ar >> seiten[MAX_ARTIKEL_ATTRIB_203-3].name;
			ar >> seiten[MAX_ARTIKEL_ATTRIB_203-3].description;
			ar >> listen[MAX_ARTIKEL_ATTRIB_203-3].name;
			ar >> listen[MAX_ARTIKEL_ATTRIB_203-3].description;

			ar >> zusatzinmail;
			ar >> index_keywords;

			ar >> m_UstSatz2;
			ar >> m_UstSatz3;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 15 ){
			// Hauptartikel, Ergaenzung1, Ergaenzung2
			for (int i = MAX_ARTIKEL_ATTRIB_203 -2; i <= MAX_ARTIKEL_ATTRIB_203; ++i) {
				ar >> artikel[i].name;
				ar >> artikel[i].description;
				ar >> seiten[i].name;
				ar >> seiten[i].description;
				ar >> listen[i].name;
				ar >> listen[i].description;
			
			}
			ar >> logotext;

			ar >> CatalogOnServerAsym;

			ar >> logotext3;
			if ((logotext3=="0") || (logotext3=="")) 
			  ftp_passive =false;
			else
			  ftp_passive =true;

			ar >> def_templ_verz;
			ar >> def_templ_produ;
			CPage::def_temp_produ = def_templ_produ;
			CPage::def_temp_verz = def_templ_verz;	
			
			if (DOCVER >= 156) { // e2.50
				ar >> def_templ_detail;
			}
			CItem::def_templ_detail = def_templ_detail;

			// Warenkorb loeschen
			CString s;
			ar >> Makro[M_LAST - 3 - 1].selected;
			ar >> s; Makro[M_LAST - 3 - 1].SetText(0,s);
			ar >> s; Makro[M_LAST - 3 - 1].SetText(1,s);
			ar >> s; Makro[M_LAST - 3 - 1].SetText(2,s);
			int k; ar >> k;
			Makro[M_LAST - 3 - 1].miticon =  (k != 0);
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 18 ){
				ar >> m_SelStyleName;
		}
		else  m_SelStyleName = "advanced";

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 100 ) {
			ar >> m_db_name;
			ar >> m_loc_db_name;

			// Sonderbehandlung MS Access
			// Wenn der Parameter DefaultDir nicht gesetzt ist kann es zu Problemen kommen weil CColumns dann scheinbar nicht mehr korrekt funktionert.
			// Das äussert sich dann in den Meldungen "Tabelle xxx nicht gefunden" beim lokalen Veröffentlichen.
			// So würde ein gültiger Connect String zb aussehen:
			// DRIVER={Microsoft Access Driver (*.mdb)};;;DBQ=liveview.mdb;DriverId=25;FIL=MS Access;MaxBufferSize=2048;PageTimeout=5;DefaultDir=.\;
			if (CRegex::Match(m_loc_db_name, "driver=\\{microsoft access", FALSE)) {	// MS Access?
				if (!CRegex::Match(m_loc_db_name, "defaultdir=", FALSE)) {				// DefaultDir noch nicht gesetzt?
					if (CRegex::Match(m_loc_db_name, "dbq=[^\\/:]+\\.mdb", FALSE)) {	// Keine Pfadangaben enthalten? Also nur xxx.mdb eingetragen?
						m_loc_db_name += "DefaultDir=.\\;";								// Dann DefaultDir auf das aktuelle Verzeichnis = Projektverzeichnis setzen
					}
				}
			}
			
			for ( k = MAX_ARTIKEL_ATTRIB_203 + 1; k <= MAX_ARTIKEL_ATTRIB_1512 ; ++k) {
				ar >> artikel[k].name;
				ar >> artikel[k].description;
				ar >> seiten[k].name;
				ar >> seiten[k].description;
				ar >> listen[k].name;
				ar >> listen[k].description;
			}
			int i;
			ar >> i; m_db_protokoll=  (i != 0);
			ar >> m_minderk_immer_anz;
			ar >> m_MinderKBetrag;
			ar >> m_MinderKText;
			ar >> m_MinderKBis;
			ar >> m_db_verbose;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 102 ) {
			int i;
			ar >> i;
			db_loc_vend = (db_vendor) i;
			ar >> i; 
			db_vend = (db_vendor) i;
		}


		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 103 ) {
			for ( int k = 0; k <= MAX_USERREC_ATTRIB - 3 ; ++k) {
				ar >> userrec[k].name;
				ar >> userrec[k].description;
			}
			ar >> od_table_userrec;
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 106 ) {
			for (int i = M_LAST - 3; i < M_LAST; ++i) {
				CString s;
				ar >> Makro[i].selected;
				ar >> s; Makro[i].SetText(0,s);
				ar >> s; Makro[i].SetText(1,s);
				ar >> s; Makro[i].SetText(2,s);
				int t;
				ar >> t;
				Makro[i].miticon =  (t != 0);
			}
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 108 ) {
			ar >> lb_default;
			ar >> auto_hide;
			if (((CIstoolApp*) AfxGetApp())->DocVersion >= 145 ) 
				ar >> auto_active;
			ar >> xhtmltagend;
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 120 ) {
			ar >> bool_prefixenable;
		}
		//preisfaktor
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 121 ) {
			k = MAX_USERREC_ATTRIB-2;
			ar >> userrec[k].name;
			ar >> userrec[k].description;
		}
		// Subkatalog
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 124 ) {
			k = MAX_USERREC_ATTRIB-1;
			ar >> userrec[k].name;
			ar >> userrec[k].description;
		}

		// Benutzerdatentyp
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 170 ) {
			k = MAX_USERREC_ATTRIB;
			ar >> userrec[k].name;
			ar >> userrec[k].description;
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 129 ) {
			ar >> datenbankschema_veraendert_local;
			ar >> datenbankschema_veraendert_remote;
		}
		// für alte Dateien nachtragen
		seiten[5].description =  _T("Titel");
		seiten[6].description =  _T("Icon");
		artikel[11].description = _T("Steuersatz");
		artikel[12].description = _T("Hauptartikel");
		artikel[13].description = _T("Ergaenzung1");
		artikel[14].description = _T("Ergaenzung2");
		artikel[15].description = _T("Ergaenzung3");
		artikel[16].description = _T("Ergaenzung4");
		artikel[17].description = _T("Staffelmenge 1");
		artikel[18].description = _T("Staffelpreis 1");
		artikel[19].description = _T("Staffelmenge 2");
		artikel[20].description = _T("Staffelpreis 2");
		artikel[21].description = _T("Staffelmenge 3");
		artikel[22].description = _T("Staffelpreis 3");
		artikel[23].description = _T("Staffelmenge 4");
		artikel[24].description = _T("Staffelpreis 4");
		userrec[18].description = _T("Subkatalog");
		userrec[19].description = _T("Benutzertyp");

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132 ) {
			iboshop.Serialize(ar);
			ibocart.Serialize(ar);
			ibodata.Serialize(ar);
			index2.Serialize(ar); // index2
			IndexName.Serialize(ar); //index
			jsm_html.Serialize(ar);
			jsm_js.Serialize(ar);
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 134 ) {
			ibouser.Serialize(ar);
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 136 ) {
			ar >> auto_download_lines;
			ar >> auto_download; 
			ar >> m_exp_xml;
			ar >> m_exp_xml_dir;
			ar >> m_exp_csv;
			ar >> m_exp_csv_file;
		}
        // Staffelpreis 4
   		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 139 ) {
			for ( k = MAX_ARTIKEL_ATTRIB_1512 + 1; k <= MAX_ARTIKEL_ATTRIB ; ++k) {
				ar >> artikel[k].name;
				ar >> artikel[k].description;
				ar >> seiten[k].name;
				ar >> seiten[k].description;
				ar >> listen[k].name;
				ar >> listen[k].description;
			}
        }
   		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 141 ) {
			ar >> artikel_bei_import_loeschen;
        }

   		if ((((CIstoolApp*) AfxGetApp())->DocVersion >= 142) && 
			(((CIstoolApp*) AfxGetApp())->DocVersion < 154)) {
			// Früher waren hier die Member-Vars gespeichert
			CString strTemp;
			BOOL bTemp;
			long lTemp;

			ar >> strTemp;	m_pStaticBuilder->setFolder(strTemp);
			ar >> bTemp;	m_pStaticBuilder->setAuto(bTemp);
			//ar >>  m_sb_folder; // 142
			//ar >>  m_sb_auto;
            if (((CIstoolApp*) AfxGetApp())->DocVersion >= 146) { 
				ar >> bTemp;	m_pStaticBuilder->setLinkliste(bTemp);
				ar >> lTemp;	m_pStaticBuilder->setIndexSeitenNr(lTemp);
				ar >> bTemp;	m_pStaticBuilder->setAutoindex2(bTemp);
				ar >> strTemp;	m_pStaticBuilder->setIndexFolder(strTemp);
                /*ar >>  m_sb_linkliste;
                ar >>  m_sb_index_seiten_nr;
                ar >>  m_sb_autoindex2;
                ar >>  m_sb_index_folder;*/
            }
        }

   		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 145) {
			ar >>  last_mail_subject;
			ar >>  last_mail_from;
			ar >>  last_mail_template;
			ar >>  m_cat_import_mode;
			ar >>  m_user_import_mode;
			ar >>  m_bwegdaten_naendern;
        } else {
			m_cat_import_mode = 1;
			m_user_import_mode = 1;
			m_bwegdaten_naendern = FALSE;
		}

        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 146) {
            ar >> lv_index_datei;
	        ar >> lv_logoff;
	        ar >> lv_haendler;
            ar >> m_catcss;
		}

        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 147) {
			ar >> m_zeilenumbruch;
		}

        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 149) {
//			Serialisierung der Tabs!
			m_fileTab_left.Serialize(ar); 
			m_fileTab_left_a.Serialize(ar); 
			m_fileTab_topleft.Serialize(ar);
			m_fileTab_topleft_a.Serialize(ar);
			m_fileTab_top.Serialize(ar);
			m_fileTab_top_a.Serialize(ar);
			m_fileTab_topright.Serialize(ar);
			m_fileTab_topright_a.Serialize(ar);
			m_fileTab_right.Serialize(ar);
			m_fileTab_right_a.Serialize(ar);
			ar >> m_strTabBgcolor;
			ar >> m_strTabBgcolor_a;
			ar >> m_strTabFontname;
			ar >> m_strTabFontname_a;
			ar >> m_strTabFontsize;
			ar >> m_strTabFontsize_a;
			ar >> m_strTabFontcolor;
			ar >> m_strTabFontcolor_a;
			ar >> m_strTabCurrentTemplateDir;
			ar >> m_strTabHeight,
			ar >> m_strTabWidthLeft,
			ar >> m_strTabWidthRight;
		}

		//neu 150 (2.10)
        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 150) {
			ar >> kundeauto ; // Kunden automatisch anlegen
			ar >> startkdnr;	// Startnummer für Kundennr
			ar >> startbstnr ; // Startnummer für Bestellnummer
			ar >> haendlerwechsel_erlauben ;
		}
		// 2.10 beta5
       if (((CIstoolApp*) AfxGetApp())->DocVersion >= 151) {
			ar >> m_wk_loeschen ; // Warenkorb auto loeschen
			for (int i = 0; i <= MAX_ORDERREC_ATTRIB; ++i) {
				ar >> orderrec[i].name;
				ar >> orderrec[i].description;
			}
			for (int i = 0; i <= MAX_OPOSREC_ATTRIB - 2; ++i) {
				ar >> oposrec[i].name;
				ar >> oposrec[i].description;
			}
			ar >> od_table_order; //2.10
			ar >> od_table_opos;  //2.10
	   }
       if (((CIstoolApp*) AfxGetApp())->DocVersion >= 152) {
			// 2.10 RC1 (152)
			ar >> dra_orders;
			ar >> dra_user;
			ar >> dra_items;
			ar >> dra_pages;

			ar >> m_exp_newonly;
	   }
		
		/*Variable wurde neu angelegt.
		Muss beim nächsten SCHEMA serialisiert werden.*/
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 153) {
				ar >> m_order_import_mode;
				ar >> m_exp_xmltoansi;
		} else {
				m_order_import_mode = 1;
				m_exp_xmltoansi = false;
		}
	
		// 2.20
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 154) {
			ar >> m_nopics;
			ar >> m_noerrmsg;
			m_waehrungen.Serialize(ar);
			ar >> m_bAutoUpdateCurrencys;
			m_pStaticBuilder->Serialize(ar);
			ar >> m_strSortName;
			ar >> m_bSortAscending;
		}

		if (!m_waehrungen.GetCount()) {
			/*	Standard aus alten Einträgen übernehmen,
				falls Liste noch leer */
			CWaehrung* pErstesWFormat = new CWaehrung;
			pErstesWFormat->id = 0;
			pErstesWFormat->aname = AltWaehrung;
			pErstesWFormat->faktor = wumrechnung;
			pErstesWFormat->formatid = wformat; // Standardformat id
			pErstesWFormat->format = wformatstr; // Formatstr
			pErstesWFormat->freiformat = wfformatstr; // Freiformat
			m_waehrungen.AddTail(pErstesWFormat);
		}

		// 2.20 - 155
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 155) {
			for (int i = MAX_OPOSREC_ATTRIB - 1; i <= MAX_OPOSREC_ATTRIB; ++i) {
				ar >> oposrec[i].name;
				ar >> oposrec[i].description;
			}
		}
		// 2.50 157
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 157) {
			ar >> staffel_prozent;
			ar >> staffel_varianten_prozent;
		}	

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 159) {
			ar >> m_sqlscript;
			ar >> m_strReserve2;
			ar >> m_strReserve3;

			ar >> m_nASNStart;
			ar >> m_nASNSubStart;
			ar >> m_nReserve3;

			ar >> m_bInlineMessages;
			ar >> m_lb_fetext;
			ar >> m_bSyncAutoGenImagesOnReplication;
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 160) {
			ar >> datenbankschema_veraendert_local_reason;
			ar >> datenbankschema_veraendert_remote_reason;

			ar >> m_bASN;
			ar >> m_bASNSub;
			ar >> m_bASNSortByCount;
			ar >> online_daten_einlesen;
			ar >> dra_lists;
			
			// Neu: 10.02.2011
			ar >> m_bMD5PWDOnline;
			ar >> m_bMD5PWDWorkcenter;
			m_bMD5PWDWorkcenter =false; //wird nicht mehr verwendet 3.8.2017
			ar >> m_bMD5PWDRewriteAllOnlinePasswords;
			ar >> m_bMD5PWDRewriteAllLiveviewPasswords;
			TRACE("m_bMD5PWDOnline=%d\n", m_bMD5PWDOnline);
			TRACE("m_bMD5PWDWorkcenter=%d\n", m_bMD5PWDWorkcenter);
			TRACE("m_bMD5PWDRewriteAllOnlinePasswords=%d\n", m_bMD5PWDRewriteAllOnlinePasswords);
			TRACE("m_bMD5PWDRewriteAllLiveviewPasswords=%d\n", m_bMD5PWDRewriteAllLiveviewPasswords);
			
			ar >> m_bReserve10;
		} else {
			if (SCHEMA >= 160) { // Update von Version < 160 auf Version >= 160: DB-Struktur geändert
				datenbankschema_veraendert_local = TRUE;
				datenbankschema_veraendert_remote = TRUE;
				datenbankschema_veraendert_local_reason = datenbankschema_veraendert_remote_reason = DB_STRUCT_CHANGE_NEWSCHEMA;
			}
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 162) {
			ar >> od_table_merch;
			ar >> m_merch_import_mode;
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion <= 160) {
			// Diese Reserve-Variablen werden noch nicht benutzt
			// -> alle initialisieren, damit später ein definierter Anfangszustand gewährleistet ist.
			dra_lists = FALSE;
			m_bMD5PWDOnline = FALSE;
			m_bMD5PWDWorkcenter = FALSE;
			m_bMD5PWDRewriteAllOnlinePasswords = FALSE;
			m_bMD5PWDRewriteAllLiveviewPasswords = FALSE;
			m_bReserve10 = FALSE;

			m_sqlscript = "";
			m_strReserve2 = "";
			m_strReserve3 = "";

			m_nReserve3 = 0;
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion <= 170) {
			// Diese Reserve-Variablen werden noch nicht benutzt
			// -> alle initialisieren, damit später ein definierter Anfangszustand gewährleistet ist.
			m_n171Reserve1=0;
			m_n171Reserve2=0;
			m_n171Reserve3=0;
			m_n171Reserve4=0;
			m_n171Reserve5=0;
			m_n171Reserve6=6;
			m_n171Reserve7=7;

			m_b171Reserve1 =FALSE;
			m_b171Reserve2 =FALSE;
			m_b171Reserve3 =FALSE;
			m_b171Reserve4 =FALSE; 
			m_b171Reserve5 =FALSE;
			m_b171Reserve6 =FALSE;
			m_b171Reserve7 =FALSE;
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion < 161) {
			if (SCHEMA >= 161) { // Update von Version < 161 auf Version >= 161: DB-Struktur geändert (Captchas)
				datenbankschema_veraendert_local = TRUE;
				datenbankschema_veraendert_remote = TRUE;
				datenbankschema_veraendert_local_reason = datenbankschema_veraendert_remote_reason = DB_STRUCT_CHANGE_NEWSCHEMA;
			}
		}

		CString pw = CUtil::GetConnectPwd(m_db_name,db_vend);
#ifndef _DEBUG
		if ((decrypt(m_password) == pw) && (pw.GetLength())){
			myMsgBox("Sicherheitswarnung:\n\
Ihre Passwörter für FTP und Datenbankzugriff sind identisch\n\
Dies erleichtert einem möglichen Angreifer den Zugang zu den Daten,\n\
der diese dann auslesen oder manipulieren könnte.\n\
Bitte ändern Sie deshalb eines der beiden Passwörter.\n\
Wählen Sie ein Passwort, das mindestens acht Stellen lang ist.\n\
Achten Sie darauf, dass Ihr Passwort Zahlen und Buchstaben\n\
in Groß- und Kleinschreibung enthält.",MB_ICONSTOP);
		}
#endif

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 164) {
			ar >> m_bNoMD5;
			ar >> m_nNoMD5Size;
			m_SynonymList.Serialize(ar);
			ar >> m_bTolSuche;
			ar >> m_bSynSuche;
			//Neues Datenbank-Schema --> Tabelle Synonyme	
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion < 164) {
			if (SCHEMA >= 164) { // Update von Version < 163 auf Version >= 164: DB-Struktur geändert (Synonyme)
				datenbankschema_veraendert_local = TRUE;
				datenbankschema_veraendert_remote = TRUE;
				datenbankschema_veraendert_local_reason = datenbankschema_veraendert_remote_reason = DB_STRUCT_CHANGE_NEWSCHEMA;
			}
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion < 165) {
			if (SCHEMA >= 165) { // Update von Version < 165 auf Version >= 165: DB-Struktur geändert (+CSubItemEx::Description)
				datenbankschema_veraendert_local = TRUE;
				datenbankschema_veraendert_remote = TRUE;
				datenbankschema_veraendert_local_reason = datenbankschema_veraendert_remote_reason = DB_STRUCT_CHANGE_NEWSCHEMA;
			}
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion <= 170) {
 		// Diese Reserve-Variablen werden noch nicht benutzt
			// -> alle initialisieren, damit später ein definierter Anfangszustand gewährleistet ist.
			m_n171Reserve1=0;
			m_n171Reserve2=0;
			m_n171Reserve3=0;
			m_n171Reserve4=0;
			m_n171Reserve5=0;
			m_n171Reserve6=6;
			m_n171Reserve7=7;

			m_b171Reserve1 =FALSE;
			m_b171Reserve2 =FALSE;
			m_b171Reserve3 =FALSE;
			m_b171Reserve4 =FALSE; 
			m_b171Reserve5 =FALSE;
			m_b171Reserve6 =FALSE;
			m_b171Reserve7 =FALSE;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion <= 170) {
			if (SCHEMA >= 171) { // Update von Version < 171 auf Version >= 171: DB-Struktur geändert  SHOPLOG
				datenbankschema_veraendert_local = TRUE;
				datenbankschema_veraendert_remote = TRUE;
				datenbankschema_veraendert_local_reason = datenbankschema_veraendert_remote_reason = DB_STRUCT_CHANGE_NEWSCHEMA;
			}
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion > 170) {
			CString temp;
			ar >> m_neueustdate;
			if (m_neueustdate.GetLength()  == 0) {
				m_neueustdate = "1593558001";
			}
			ar >> temp; if (atof(temp) == 0.0f) {
				m_UstSatz4 = m_UstSatz;
			} else {
				m_UstSatz4 = atof(temp);
			}
			ar >> temp; if (atof(temp) == 0.0f) {
				m_UstSatz5 = m_UstSatz2;
			} else {
				m_UstSatz5 = atof(temp);
			}
			ar >> temp; if (atof(temp) == 0.0f) {
				m_UstSatz6 = m_UstSatz3;
			} else {
				m_UstSatz6 = atof(temp);
			}
			ar >> m_str171Reserve5;
			ar >> m_str171Reserve6;
			ar >> m_str171Reserve7;

			ar >> m_kip_import_mode;
			ar >> m_n171Reserve2;
			ar >> m_n171Reserve3;
			ar >> m_n171Reserve4;
			ar >> m_n171Reserve5;
			ar >> m_n171Reserve6;
			ar >> m_n171Reserve7;

			ar >> dra_kip;
			ar >> m_usesftp;
			ar >> m_b171Reserve3;
			ar >> m_b171Reserve4; 
			ar >> m_b171Reserve5;
			ar >> m_b171Reserve6;
			ar >> m_b171Reserve7;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 173) {
			for (int i = 0; i <= MAX_ADDRESSREC_ATTRIB; ++i) {
				ar >> addressrec[i].name;
				ar >> addressrec[i].description;
			}
			ar >> od_table_addressrec;
			ar >> dra_address;
			ar >> m_address_import_mode;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 178) {
			for (int i = 0; i <= MAX_KIPREC_ATTRIB; ++i) {
				ar >> kiprec[i].name;
				ar >> kiprec[i].description;
			}
			ar >> od_table_kiprec;
			ar >> m_kip_import_mode;
		}
    }
}


CString CShop::ConstructLink(int e)
{
	CString lstr;
	int res = 0;
	BOOL neu_fenster = TRUE;

	if ((e == M_BESTELLEN) || (e == M_SBESTELLEN)) {
		POSITION p = pist->myframes.GetHeadPosition();
		CFrame *f;
		while (p) { 
			f = pist->myframes.GetAt(p);
			if (f->GetType() == CFrame::FT_ORDER) {
				neu_fenster = f->Get_Bestell_Neu_Fenster();
				break;
			}
			pist->myframes.GetNext(p);
		}
	}

	
	if (ShopLayout < LO_BOTH) {
		if (e == M_DETAIL)     res = IDS_HDETAIL_TEXT;
		if (e == M_INHALT)     res = IDS_HINHALT_TEXT;
		if (e == M_ZURUECK)	   res = IDS_HZURUECK_TEXT;
		if (neu_fenster) {  // Bestellformular in neuem Fenster öffnen
			if (e == M_BESTELLEN)  res = IDS_HBESTELLEN_TEXT;
			if (e == M_SBESTELLEN) res = IDS_HSBESTELLEN_TEXT; 
		} else {  // Bestellformular im selben Fenster öffnen
			if (e == M_BESTELLEN)  res = IDS_IBESTELLEN_TEXT;
			if (e == M_SBESTELLEN) res = IDS_ISBESTELLEN_TEXT; 
		}
		if (e == M_SHOWWK)	   res = IDS_HSHOWWK_TEXT; 
		if (e == M_DELWK)	   res = IDS_HDELWK_TEXT; 
		if (e == M_FAVHINZU)   res = IDS_FAVHINZU_TEXT;  
		if (e == M_FAVLOESCH)  res = IDS_FAVLOESCH_TEXT;  
		if (e == M_DELART)	   res = IDS_DELART_TEXT;  
		if (e == M_WARENKORB)  res = IDS_HWARENKORB_TEXT;
		if (e == M_WK_FORM)	   {
				res = IDS_HWKFORM_TEXT;
				e   = M_WARENKORB;
		}
	} else {
		if (e == M_DETAIL)     res = IDS_HDETAIL_TEXT;
		if (e == M_INHALT)     res = IDS_HINHALT_TEXT;
		if (e == M_ZURUECK)	   res = IDS_HZURUECK_TEXT;
		if (neu_fenster) {  // Bestellformular in neuem Fenster öffnen
			if (e == M_BESTELLEN)  res = IDS_HBESTELLEN_TEXT;
			if (e == M_SBESTELLEN) res = IDS_HSBESTELLEN_TEXT; 
		} else {  // Bestellformular im selben Fenster öffnen
			if (e == M_BESTELLEN)  res = IDS_IBESTELLEN_TEXT;
			if (e == M_SBESTELLEN) res = IDS_ISBESTELLEN_TEXT; 
		}
		if (e == M_SHOWWK)	   res = IDS_HSHOWWK_TEXT; 
		if (e == M_DELWK)	   res = IDS_HDELWK_TEXT; 
		if (e == M_FAVHINZU)   res = IDS_FAVHINZU_TEXT;  
		if (e == M_FAVLOESCH)  res = IDS_FAVLOESCH_TEXT;  
		if (e == M_DELART)	   res = IDS_DELART_TEXT;  
		if (e == M_WARENKORB)  res = IDS_HWARENKORB_TEXT2;  
		if (e == M_WK_FORM)	   {
			        res = IDS_HWKFORM_TEXT;
					e=M_WARENKORB;
		}
	}
	if (Makro[e].selected == 0) {
		lstr.LoadString(res);
		CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
//"$RES{\"$lng-TEXT100\"}";
//		CString temp = "$RES{\"$lng-" + Makro[e].standard + "\"}";
		CString temp = Makro[e].standard;
	    CUtil::ReplaceFirst(lstr,"__TEXT__",temp);
	}
	if (Makro[e].selected == 1) {
		if (Makro[e].miticon) {
			lstr.LoadString(res + 2);
  		    CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
			CUtil::ReplaceFirst(lstr,"__TEXT__",Makro[e].GetTextHTML(0));
			CUtil::ReplaceFirst(lstr,"__IMG__",Makro[e].GetTextHTML(1));
		} else {
			lstr.LoadString(res);
			CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
			CUtil::ReplaceFirst(lstr,"__TEXT__",Makro[e].GetTextHTML(0));
		}
	}
	if (Makro[e].selected == 2) {
		lstr.LoadString(res + 1);
		CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
		CUtil::ReplaceFirst(lstr,"__IMG__",Makro[e].GetTextHTML(1));
	}
	if (Makro[e].selected == 3) {
		lstr.LoadString(res + 3);
		CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
		CUtil::ReplaceFirst(lstr,"__TEXT__",Makro[e].GetText(2));
	}
	if (((e == M_BESTELLEN) || (e == M_SBESTELLEN)) && (neu_fenster)) {
	// Fenstergroesse einsetzen
		CString xstr,ystr;
		POSITION p = pist->myframes.GetHeadPosition();
		CFrame *f;
		while (p) { 
			f = pist->myframes.GetAt(p);
			if (f->GetType() == CFrame::FT_ORDER) {
				CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
				ystr.Format("%d",f->Get_b_breite());
				xstr.Format("%d",f->Get_f_hoehe());
				CUtil::ReplaceFirst(lstr,"xxx",xstr);
				CUtil::ReplaceFirst(lstr,"yyy",ystr);
				break;
			}
			pist->myframes.GetNext(p);
		}
	} 
	return lstr;
}

#define KEY 0x7E


CString CShop::crypt(CString pass)
{
	CString temp;
	for (int i = 0; i < pass.GetLength(); ++i) {
		temp += (CString)(char)(pass.GetAt(i) ^ KEY);
	}
	return temp;
}

CString CShop::decrypt(CString pass)
{
	CString temp;
	for (int i = 0; i < pass.GetLength(); ++i) {
		temp += (CString)(char)(pass.GetAt(i) ^ KEY);
	}
	return temp;
}

CString CShop::GetLinkZurueck2()
{
	CString lstr;
	if (ShopLayout < LO_BOTH) { // für Basic anders
		if (Makro[M_ZURUECK].selected == 0) {
			lstr.LoadString(IDS_HZURUECK_TEXT);
			CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
//"$RES{\"$lng-TEXT100\"}"; wg. Mehrsprachigkkeit
			CString temp = Makro[M_ZURUECK].standard;
			CUtil::ReplaceFirst(lstr,"__TEXT__",temp);
		}
		if (Makro[M_ZURUECK].selected == 1) {
			if (Makro[M_ZURUECK].miticon) {
				lstr.LoadString(IDS_HZURUECK_TEXT + 2);
				CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
				CUtil::ReplaceFirst(lstr,"__TEXT__",Makro[M_ZURUECK].GetTextHTML(0));
				CUtil::ReplaceFirst(lstr,"__IMG__",Makro[M_ZURUECK].GetTextHTML(1));
			} else {
				lstr.LoadString(IDS_HZURUECK_TEXT);
				CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
				CUtil::ReplaceFirst(lstr,"__TEXT__",Makro[M_ZURUECK].GetTextHTML(0));
			}
		}
		if (Makro[M_ZURUECK].selected == 2) {
			lstr.LoadString(IDS_HZURUECK_TEXT + 1);
			CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
			CUtil::ReplaceFirst(lstr,"__IMG__",Makro[M_ZURUECK].GetTextHTML(1));
		}
		if (Makro[M_ZURUECK].selected == 3) {
			lstr.LoadString(IDS_HZURUECK_TEXT + 3);
			CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
			CUtil::ReplaceFirst(lstr,"__TEXT__",Makro[M_ZURUECK].GetText(2));
		}
	} else {
		if (Makro[M_ZURUECK].selected == 0) {
			lstr.LoadString(IDS_HZ_TEXT2);
			CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
//"$RES{\"$lng-TEXT100\"}"; wg. Mehrsprachigkkeit
			CString temp = Makro[M_ZURUECK].standard;
			CUtil::ReplaceFirst(lstr,"__TEXT__",temp);
		}
		if (Makro[M_ZURUECK].selected == 1) {
			if (Makro[M_ZURUECK].miticon) {
				lstr.LoadString(IDS_HZ_TEXT2 + 2);
				CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
				CUtil::ReplaceFirst(lstr,"__TEXT__",Makro[M_ZURUECK].GetTextHTML(0));
				CUtil::ReplaceFirst(lstr,"__IMG__",Makro[M_ZURUECK].GetTextHTML(1));
			} else {
				lstr.LoadString(IDS_HZ_TEXT2);
				CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
				CUtil::ReplaceFirst(lstr,"__TEXT__",Makro[M_ZURUECK].GetTextHTML(0));
			}
		}
		if (Makro[M_ZURUECK].selected == 2) {
			lstr.LoadString(IDS_HZ_TEXT2 + 1);
			CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
			CUtil::ReplaceFirst(lstr,"__IMG__",Makro[M_ZURUECK].GetTextHTML(1));
		}
		if (Makro[M_ZURUECK].selected == 3) {
			lstr.LoadString(IDS_HZ_TEXT2 + 3);
			CUtil::ReplaceFirst(lstr,"iboshop.cgi",CC_iboshop);
			CUtil::ReplaceFirst(lstr,"__TEXT__",Makro[M_ZURUECK].GetText(2));
		}
	}
	return lstr;
}

float CShop::GetSteuersatzWert(int i)
{
	if (i==0) return m_UstSatz;
	if (i==1) return m_UstSatz2;
	if (i==2) return m_UstSatz3;
	return m_UstSatz;
}

#ifdef OL2
// MD5 Checksum der Haenlderid anhaengen
#include "md5checksum.h"
#endif

void  CShop::getLanglist(CString *lname ) {
	lname[0] = "deutsch,de";
	lname[1] = "english,en";
	lname[2] = "francais,fr";
	lname[3] = "italian,it";
	lname[4] = "spanish,es";
	lname[5] = "polish,pl";
	lname[6] = "portugese,pt";
	lname[7] = "turkish,tr";
	lname[8] = "russian,ru";
	lname[9] = "swedish,sv";
	lname[10] = "dutch,nl";
	lname[11] = "finish,fi";
	lname[12] = "unknown1,x1";
	lname[13] = "unknown2,x2";
	lname[MAXLANG] = "unknown3,x3"; //MAXLANG
}

// ermittelt die Starturl in Abhängigkeit von den LiveView Optionen
CString CShop::GetStartupString( BOOL lv_index_datei, BOOL lv_logoff, int ilv_haendler, CString pgid, CString itemid) {

	CString lv_haendler;
	lv_haendler.Format("%d",ilv_haendler);
	if (m_destin == 0) {// liveview
		CString port;
		int i = LocWebServer.Find(":",10);
		if (i >= 10) {
			port = LocWebServer.Right(LocWebServer.GetLength() - i - 1);
		} else port = "";
	
		CString localhost = "http://127.0.0.1";
		if (!port.IsEmpty()) localhost += ":" + port;
		localhost += "/";

		if (lv_index_datei && (!pgid.GetLength() && !itemid.GetLength())) {
			return localhost + IndexName.GetFilename();
		} else {
			CString id;

			if (atoi(lv_haendler) != -1) {
				id="ID" + lv_haendler;
#ifdef OL2
				// MD5 Checksum der Haenlderid anhaengen
				id +=  CMD5Checksum::GetMD5( (BYTE*) lv_haendler.GetBuffer(), lv_haendler.GetLength());
#endif
			}
			CString Cgi;
			if (!LocCgiOnSrvAlias.IsEmpty())
					Cgi = LocCgiOnSrvAlias;
			else
					Cgi = LocCgiOnServer;

			if (ShopLayout == CShop::LO_BOTH) { //Basiclayout 
				CString url,pre;
				if (lv_logoff) pre="logoff";
				if (!pgid.GetLength() && !itemid.GetLength()) { // Startseite
					url = localhost + Cgi + "/"
						+ CC_iboshop + "?" + pre + "show0," + id;
				}
				if (pgid.GetLength()) { // Artikel oder Verzeichnisseite
					url = localhost + Cgi + "/"
						+ CC_iboshop + "?" + pre + "show" + pgid + "," + id;
				}
				if (itemid.GetLength()) { // Detailseite
					url = localhost + Cgi + "/"
						+ CC_iboshop + "?" + pre + "showd" + pgid + "," + id + "," + itemid;
				}
				return url;
			} else {
				CString url;
				if (!pgid.GetLength() && !itemid.GetLength()) { // Startseite
					url = localhost + Cgi + "/"
						+ CC_iboshop + "?" + "index," + id;
				}
				if (pgid.GetLength()) { // Artikel oder Verzeichnisseite, 
					url = localhost + Cgi + "/"
						+ CC_iboshop + "?" +  "indexshow" + pgid + "," + id;
				}
				if (itemid.GetLength()) { // Detailseite
					url = localhost + Cgi + "/"
						+ CC_iboshop + "?" + "indexshowd" + pgid + "," + id + "," + itemid;
				}
				return url;
			}
		}
	} else { // m_desin = 1 -> remote
		CString host = WebServer;
		if (lv_index_datei && (!pgid.GetLength() && !itemid.GetLength())) {
			return host + "/" + CatalogOnServer + "/" + IndexName.GetFilename();
		} else {
			CString id;

			if (atoi(lv_haendler) != -1) {
				id="ID" + lv_haendler;
#ifdef OL2
				// MD5 Checksum der Haenlderid anhaengen
				id +=  CMD5Checksum::GetMD5( (BYTE*) lv_haendler.GetBuffer(), lv_haendler.GetLength());
#endif
			}
			CString Cgi;
			if (!CgiOnSrvAlias.IsEmpty())
					Cgi = CgiOnSrvAlias;
			else
					Cgi = CgiOnServer;

			if (ShopLayout == CShop::LO_BOTH) { //Basiclayout 
				CString url,pre;
				if (lv_logoff) pre="logoff";
				if (!pgid.GetLength() && !itemid.GetLength()) { // Startseite
					url = host + "/" + Cgi + "/"
							+ CC_iboshop + "?" + pre + "show0," + id;
				}
				if (pgid.GetLength()) { // Artikel oder Verzeichnisseite
					url = host + "/" + Cgi + "/"
							+ CC_iboshop + "?" + pre + "show" + pgid + "," + id;
				}
				if (itemid.GetLength()) { // Detailseite
					url = host + "/" + Cgi + "/"
							+ CC_iboshop + "?" + pre + "showd" + pgid + "," + id + "," + itemid;
				}
				return url;
			} else {
				CString url;
				if (!pgid.GetLength() && !itemid.GetLength()) { // Startseite
					url = host + "/" + Cgi + "/"
							+ CC_iboshop + "?" + "index," + id;
				}
				if (pgid.GetLength()) { // Artikel oder Verzeichnisseite, 
					url = host + "/" + Cgi + "/"
							+ CC_iboshop + "?" +  "indexshow" + pgid + "," + id;
				}
				if (itemid.GetLength()) { // Detailseite
					url = host + "/" + Cgi + "/"
							+ CC_iboshop + "?" + "indexshowd" + pgid + "," + id + "," + itemid;
				}
				return url;
			}
		}
	}
}

int CShop::myMsgBox(CString str, UINT para, int count) {
	int retvalue = IDOK;
	// Möglichkeit, Meldung zu verhindern falls sie mehr als dreimal angezeigt wird
	if (!(((CIstoolApp*) AfxGetApp())->AutoFlag) && (count < 3) ) {

		if (para) retvalue=AfxMessageBox(str,para);
		else retvalue=AfxMessageBox(str);
	
	}
	// Log schreiben max. 5 MB
#define MAXLOGFILELENGTH  5000000
//#define LOGFILE "\\pilotlog.txt"
//#define LOGFILEOLD "\\pilotlog.txt.old"

	if (m_pLogfile) {
		if (m_pLogfile->m_hFile != CFile::hFileNull) {
			try {
				m_pLogfile->SeekToEnd();
				CTime now = CTime::GetCurrentTime();

				CString Buffer = now.Format("M,%d.%m.%y %H:%M:%S") + " [--- \r\n" + str + "\r\n---]\r\n";
				m_pLogfile->Write(Buffer.GetBuffer(1024), Buffer.GetLength());
			} catch (CFileException *e) {
				TCHAR szError[1024];
				e->GetErrorMessage(szError, 1024);
				AfxMessageBox("Konnte nicht in die Log-Datei schreiben.\n" + CString(szError));
			}
		}
	}
	return retvalue;
}

// schreibt eine Logzeile
int CShop::myLogLine(CString at, CString data) {
	int retvalue = 0;

	if (m_pLogfile) {
		if (m_pLogfile->m_hFile != CFile::hFileNull) {
			try {
				m_pLogfile->SeekToEnd();
				CTime now = CTime::GetCurrentTime();

				CString Buffer = now.Format("D,%d.%m.%y %H:%M:%S,") + at + "," + data + "\r\n";
				m_pLogfile->Write(Buffer.GetBuffer(1024), Buffer.GetLength());
			} catch (CFileException *e) {
				TCHAR szError[1024];
				e->GetErrorMessage(szError, 1024);
				AfxMessageBox("Konnte nicht in die Log-Datei schreiben.\n" + CString(szError));
			}
		}
	}

	return retvalue;
}

void CShop::setDatenbankschema_veraendert(UINT nReason, UINT nTarget) {
	if ((nTarget == DBX_LOCAL) || (nTarget == DBX_BOTH)) {
		datenbankschema_veraendert_local = TRUE;
		datenbankschema_veraendert_local_reason |= nReason;
	}

	if ((nTarget == DBX_REMOTE) || (nTarget == DBX_BOTH)) {
		datenbankschema_veraendert_remote = TRUE;
		datenbankschema_veraendert_remote_reason |= nReason;
	}
}

void CShop::resetDatenbankschema_veraendert_local() { 
	datenbankschema_veraendert_local = FALSE;
	datenbankschema_veraendert_local_reason = DB_STRUCT_CHANGE_UNKNOWN;
}

void CShop::resetDatenbankschema_veraendert_remote() { 
	datenbankschema_veraendert_remote = FALSE;
	datenbankschema_veraendert_remote_reason = DB_STRUCT_CHANGE_UNKNOWN;
}

BOOL CShop::getDatenbankschema_veraendert_local() { return datenbankschema_veraendert_local; }
BOOL CShop::getDatenbankschema_veraendert_remote() { return datenbankschema_veraendert_remote; }
BOOL CShop::getDatenbankschema_veraendert_local_reason() { return datenbankschema_veraendert_local_reason; }
BOOL CShop::getDatenbankschema_veraendert_remote_reason() { return datenbankschema_veraendert_remote_reason; }

#ifdef _DEBUG
void CShop::Dump( CDumpContext& dc ) const
{
	CObject::Dump( dc );
	
	dc << "\nSchema!;!" << SCHEMA;					// SCHEMA
	dc << "\nod_database!;!" << od_database;				// ODBC-Datenquelle
	dc << "\nod_table_artikel!;!" << od_table_artikel;			// od_table_
	dc << "\nod_table_seiten!;!" << od_table_seiten;
	dc << "\nod_table_listen!;!" << od_table_listen;
	dc << "\nod_table_order!;!" << od_table_order;
	dc << "\nod_table_opos!;!" << od_table_opos;
	dc << "\nod_table_userrec!;!" << od_table_userrec;
	dc << "\nMAX_ARTIKEL_ATTRIB!;!" << MAX_ARTIKEL_ATTRIB + 1;	// artikel
	dc << "\nMAX_USERREC_ATTRIB!;!" << MAX_USERREC_ATTRIB + 1;	// userrec
	dc << "\nMAX_ORDERREC_ATTRIB!;!" << MAX_ORDERREC_ATTRIB + 1;	// orderrec
	dc << "\nMAX_OPOSREC_ATTRIB!;!" << MAX_OPOSREC_ATTRIB + 1;	// oposrec
	dc << "\nMAX_SUBARTIKEL_ATTRIB!;!" << MAX_SUBARTIKEL_ATTRIB + 1;// subcat
	dc << "\n_subcats!;!" << pist->mysubcatalogs.GetCount();

	for (int i = 0; i < MAX_ARTIKEL_ATTRIB + 1; i++) { 
		dc << "\nartikel[" << i << "].name!;!" << artikel[i].name; 
		dc << "\nartikel[" << i << "].description!;!" << artikel[i].description;
	}
	for (int i = 0; i < MAX_ARTIKEL_ATTRIB + 1; i++) { 
		dc << "\nseiten[" << i << "].name!;!" << seiten[i].name; 
		dc << "\nseiten[" << i << "].description!;!" << seiten[i].description;
	}
	for (int i = 0; i < MAX_ARTIKEL_ATTRIB + 1; i++) { 
		dc << "\nlisten[" << i << "].name!;!" << listen[i].name; 
		dc << "\nlisten[" << i << "].description!;!" << listen[i].description;
	}
	for (int i = 0; i < MAX_USERREC_ATTRIB + 1; i++) { 
		dc << "\nuserrec[" << i << "].name!;!" << userrec[i].name; 
		dc << "\nuserrec[" << i << "].description!;!" << userrec[i].description;
	}
	for (int i = 0; i < MAX_ORDERREC_ATTRIB + 1; i++) { 
		dc << "\norderrec[" << i << "].name!;!" << orderrec[i].name; 
		dc << "\norderrec[" << i << "].description!;!" << orderrec[i].description;
	}
	for (int i = 0; i < MAX_OPOSREC_ATTRIB + 1; i++) { 
		dc << "\noposrec[" << i << "].name!;!" << oposrec[i].name; 
		dc << "\noposrec[" << i << "].description!;!" << oposrec[i].description;
	}

	POSITION pos = pist->mysubcatalogs.GetHeadPosition();
	while (pos) {
		CSubCatalog* sc = pist->mysubcatalogs.GetAt(pos);
		
		dc << "\n_subcatid!;!" << sc->subcatid;
		dc << "\n_od_table_subcat!;!" << sc->od_table_subcat;
		for (int i = 0; i < MAX_SUBARTIKEL_ATTRIB + 1; i++) { 
			dc << "\n_subcat[" << i << "].name!;!" << sc->subcat[i].name; 
			dc << "\n_subcat[" << i << "].description!;!" << sc->subcat[i].description;
		}

		pist->mysubcatalogs.GetNext(pos);
	}
}
#endif

BOOL CShop::openLogFile() {
	closeLogFile();
	
	BOOL bRes = FALSE;
	CFileException e;

	bRes = m_pLogfile->Open(m_Catalog + "\\" + m_strLogfile,
		CFile::modeWrite |  CFile::modeNoTruncate | CFile::modeCreate | CFile::shareDenyWrite, &e);
	if (!bRes) {
		TCHAR szError[1024];
        e.GetErrorMessage(szError, 1024);
		AfxMessageBox("Konnte Log-Datei nicht öffnen.\n" + CString(szError));
	} else {
		// Länge begrenzen
		if (m_pLogfile->GetLength() > MAXLOGFILELENGTH) {
			m_pLogfile->Close();
			remove(m_Catalog + "\\" + m_strLogfileOld); // altes löschen
			rename(m_Catalog + "\\" + m_strLogfile,m_Catalog + "\\" + m_strLogfileOld); // umbenennen
			// neues öffnen
			bRes = m_pLogfile->Open(m_Catalog + "\\" + m_strLogfile,
				CFile::modeWrite |  CFile::modeNoTruncate | CFile::modeCreate | CFile::shareDenyWrite );
			if (!bRes) {
				TCHAR szError[1024];
				e.GetErrorMessage(szError, 1024);
				AfxMessageBox("Konnte Log-Datei nicht öffnen.\n" + CString(szError));
			}
		}

		if (m_pLogfile->m_hFile != CFile::hFileNull) m_pLogfile->SeekToEnd();
	}
	
	return bRes;
}

BOOL CShop::closeLogFile() {
	if (m_pLogfile->m_hFile != CFile::hFileNull) m_pLogfile->Close();
	return TRUE;
}