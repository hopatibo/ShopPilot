// Shop.h: Schnittstelle für die Klasse CShop.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SHOP_H__23FC8CFE_E280_11D1_AF40_444553540000__INCLUDED_)
#define AFX_SHOP_H__23FC8CFE_E280_11D1_AF40_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "CatObj.h"
#include "Waehrung.h"

class CStaticBuilder;
class HTMLMakro {

public:
	CString Text[3];   //inidv Text / Icon / Button
public:
	int ReplaceID;     //resource for replacment
	CFileObj Picture;
	int selected;  //types selected 
	// if indiv. Text and Icon then both are displayed
	BOOL miticon;
	CString standard;
	CString ident;      //identifier 
	void SetText(int index, CString str);
	CString GetText(int index);
	CString GetTextHTML(int index);
	HTMLMakro();
	virtual ~HTMLMakro();
};





class od_selected_attrib : public CObject {
protected:
	DECLARE_SERIAL( od_selected_attrib )
public:
	CString name;
	CString description;
	CString defaultcol;

	virtual void Serialize(CArchive& ar);

	CString GetFieldName() { return description; }
	CString GetAssignedField() { return name; }
};

#define MAX_SUBARTIKEL_ATTRIB_1512		8
#define MAX_SUBARTIKEL_ATTRIB			10
#define MAX_SUBPAGES_ATTRIB				3

class CSubCatalog : public CObject {
protected:
	DECLARE_SERIAL( CSubCatalog )
public:
	CSubCatalog();
	~CSubCatalog();
	CString name;
	int subcatid;
	CString langname;
	
	CString od_table_subcat;
	CString od_table_subcat_pages;
	
	int m_subcat_import_mode;
	int m_subcat_pages_import_mode;

	int m_zeilenumbruch;

	BOOL auto_hide_page;
	BOOL auto_active_newitem;
	BOOL auto_active_newpage;

	od_selected_attrib subcat[MAX_SUBARTIKEL_ATTRIB + 1];
	od_selected_attrib subcat_pages[MAX_SUBPAGES_ATTRIB + 1];

	// Beinhaltet die Import-Zuordnungen für Subkatalog-Artikel für diesen Subkatalog
	od_selected_attrib_list subcat_extra_attribs;

	// Beinhaltet die Import-Zuordnungen für Subkatalog-Seiten für diesen Subkatalog
	od_selected_attrib_list subcat_page_extra_attribs;

	virtual void Serialize( CArchive& ar );
};

// Beschreibung der Reaktionsseite
typedef struct RS {
	int CaptionID; //Resourcen ID
	CString nameofmail1;
	CString nameofmail2;
	CString nameofsubj;
} ReactionSheet;

// benutzerdefiniertes Kommando
typedef struct _udc {
	CString Name;
	CString Description;
	CArray<ReactionSheet*,ReactionSheet*> Reactions;
} udc;

#define PAYPALMUTIACCOUNT	233791 //für Zahlungssysteme
#define ZS_EASYKONTO		658462
#define ZS_EASYKONTO2		658463 // neue API V 2.5, 29.10.2012
#define ZS_SAFERPAY_HI		943462 // Saferpay Hosting Interface 
#define ZS_POSH				735884 // POSH-Service
#define ZS_APOSTO			421355
#define ZS_TELECASH_CC		792345 // Telecash CreditCard
#define ZS_TELECASH_DC		792346 // Telecash DebitCard
#define ZS_TELECASH_GP		792347 // Telecash Giropay
#define ZS_TELECASH2_CC		792355 // Telecash v2 CreditCard
#define ZS_TELECASH2_DC		792356 // Telecash v2 DebitCard
#define ZS_TELECASH2_GP		792357 // Telecash v2 Giropay
#define ZS_SOFORTUEBW		279128 // Sofortüberweisung
#define ZS_PAYMORROW	   3229129 // Paymorrow
#define ZS_CIC				546132 // CIC - paiement.cic-banques.fr
#define ZS_KLARNA			846231 // Klarna
#define ZS_MULTISAFEPAY		349337 // Multisafepay
#define ZS_SAFERPAY_HI2		943463 // Saferpay Hosting Interface - EPM - Mit Übergabe von Adressdaten + optionaler Erzeugung einer Kartenersatznummer (Saferpay Secure Card) 
#define ZS_DIBS_D2			657841 // RESERVIERT: Hosted DIBS Payment Window - http://tech.dibspayment.com/dibs_payment_window
#define ZS_PAYPAL_EXPRESS  9665784 // RESERVIERT: PayPal Express
#define ZS_PAYDIREKT	   2635281 // PayDirekt
#define ZS_PAYPALPLUS	   4789392 // RESERVIERT: PayPal Plus
#define ZS_PAYPALCHECKOUT  5711892 // RESERVIERT: PayPal Checkout

// Serialize Schema
//#define SCHEMA 14  //2.00 - 2.01
//#define SCHEMA 15  //2.02
//#define SCHEMA 16  //2.03b-a
//#define SCHEMA 17  //2.03b-b
//#define SCHEMA 18  //2.03
//#define SCHEMA 101 //Enterprise 1.01
//#define SCHEMA 102 //Enterprise 1.01
//#define SCHEMA 103 //Enterprise 1.02
//#define SCHEMA 104 //Enterprise 1.10
//#define SCHEMA 105 //Enterprise 1.10
//#define SCHEMA 106 //Enterprise 1.11
//#define SCHEMA 107 //Enterprise 1.12
//#define SCHEMA 108 //Enterprise 1.12

//#define SCHEMA 120 //Enterprise 1.11 released
//#define SCHEMA 121 //Enterprise 1.12 
//#define SCHEMA 122 //Enterprise 1.13 beta 1 
//#define SCHEMA 123 //Enterprise 1.13 beta 2 
//#define SCHEMA 124 //Enterprise 1.13 Sp-2

//#define SCHEMA 125 //Enterprise 1.14 beta1
//#define SCHEMA 126 //Enterprise 1.14 beta2
//#define SCHEMA 127 //Enterprise 1.14 beta3

//#define SCHEMA 128 //Enterprise 1.51 beta1
//#define SCHEMA 129 //Enterprise 1.5.2
//#define SCHEMA 130 //Enterprise 1.5.2n
//#define SCHEMA 131 //Enterprise 1.5.3beta1
//#define SCHEMA 132	 //Enterprise 1.5.3
//#define SCHEMA 133	 //Enterprise 1.5.5Puzzleshop
//#define SCHEMA 134	 //Enterprise 1.5.9 MGO
//#define SCHEMA 135	 //Enterprise 1.5.9 3 Impressum
//#define SCHEMA 136	 //Enterprise 1.5.9 3 auto_download
//#define SCHEMA 137		// Enterprise 1.5.12c VisualForms
//#define SCHEMA 138	// Enterprise 1.5.13a VF mit CVFText
//#define SCHEMA 139	// Enterprise 1.5.13b Staffelpreis 4
//#define SCHEMA 140	// Enterprise 1.5.13c Staffelpreis 4 Attribute hinzufügen
//#define SCHEMA 141	// Enterprise 1.5.14b artikel_bei_import_loeschen abspeichern
//#define SCHEMA 142	// StaticBuilder 1.5.15 
//#define SCHEMA 143   // Enterprise 1.5.15b JavaScript erweitert, LiveView automatisch neu starten

//#define SCHEMA 144     // Enterprise 1.5.16 Abspeichern von benutzerdefinierten Dateien mit Modified 


//#define SCHEMA 145     // beta 2 
//#define SCHEMA 146     // beta 2 Erweiterungen Static-Builder und FTP-Einstellungen
//#define SCHEMA 147       // beta 3a FIRMA, Import Zeilenuumbruch, catalog mit css
//#define SCHEMA 148       // CHaendlerData (Mail-Erweitert)
//#define SCHEMA 149       // Tab, Wk im selbe Fenster, Lieferzonen
//#define SCHEMA 150       // Benutzdef. Felder für Bestellungen, CPageEx erweitert
						 // CSubcatalog um Sprache erweitert, CHaendlerData um Subcatliste
						 // CDelOrderItem

//#define SCHEMA 151       // beta5 Csubkatalog um Einstellungen, Imnport von Bestellungen
//#define SCHEMA 152       // RC1 Module, und Replikation für Aufträge und Kunden abschalten

//#define SCHEMA 153       // CTypedPtrList für CatAttribData durch CCatAttribList ersetzt
//#define SCHEMA 154		// 2.20
//#define SCHEMA 155		// 2.20 Memo1/2 für Auftragspositionen

//#define SCHEMA 156		// 2.50 Zugriffssteuerung, CFormObj
//#define SCHEMA 157		// 2.50 Zugriffssteuerung, CFormObj
//#define SCHEMA 158		// 2.51.00 Positionsvariable für OITEMs, CStatSearch::sessionid hinzugefügt

//#define SCHEMA 159			// 2.80 Automatische Bildskalierung (nicht freigegeben)
//#define SCHEMA 160			// 2.80 Import von Subkatalog-Seiten
//#define SCHEMA 161		// Captchas für Formulare
//#define SCHEMA 162			// Benutzerdefinierte Felder für Händler

//#define SCHEMA 163			// 2.80.04 Geänderte Serialisierung von CStaticBuilder

//#define SCHEMA 164		// 3.00.00 neue Variablen in CPageEx (Template3) und in CShop (m_bNoMD5, m_nNoMD5Size) + Tolerante Suche
//#define SCHEMA 165		// CSubItemEx: Neue Variable Description
//#define SCHEMA 166		// Importzuordnungen von ben.def. Feldern für Subkatalogartikeln werden korrekt verwaltet / gespeichert
						    // 166: CLieferzone erweitert
//#define SCHEMA 167		// Neue Static-Builder Variante per Mod-Rewrite (SCHEMA 166 nicht veröffentlicht)
//#define SCHEMA 168		// CDelList für CAList-Objekte, Serialisierung vorbereitet.
							// Serialisierung wird beim Schamewechsel autom. aktiviert!
//#define SCHEMA 169	    // MIT WECHSEL DES SCHEMAS WIRD DIE HINTERGUND-FÜLLFARBE FÜR DIE BILDVERARBEITUNG SERIALISIERT!
//#define SCHEMA 170		// Import von Benutzertyp beim Kunden
//#define SCHEMA 171		// Wg. Neuer Tabelle SHOPLOG
//#define SCHEMA 172		    // Wg. SEOURL bei Artikeln und Seiten

//#define SCHEMA 173		// Wg. Tabelle ADR

//#define SCHEMA 174		    // Tabelle ADR StandardAttribNames wurden bei jedem Öffnen hinzugefügt
//#define SCHEMA 175		        // Benutzerdef. Felder für CPage
//#define SCHEMA 176		        // Benutzerdef. Felder für CPageEx
//#define SCHEMA 177		        // CKip, CDelKip
#define SCHEMA 178					// Kip Import Daten


// Die Konstanten VERSION und V_DATUM werden jetzt global in der stdafx.h deklariert und im Konstruktor von CShop definiert.
// Die einzutragenden Daten befinden sich jetzt in den Resourcen 
// "VERSION > VS_VERSION_INFO > FileVersion"	(VERSION)
// "VERSION > VS_VERSION_INFO > InternalName"	(V_DATUM)

//#define V_DATUM "build 161208"  // Aktuelles Datum

#define SCHEMA_SQLITE		1 // 3.00.01: Schema für die SQLite-DB

#define NICHT_ZUGEORDNET "Nicht zugeordnet!"


#define DN_ARTIKEL	"Artikel-Nr."
#define DN_PGID		"Seiten-Nr."
#define DN_BESCHR	"Beschreibung"
#define DN_PREIS	"Preis"
#define DN_BILD		"Bild-Datei"
#define DN_ZUSATZT "Zustatztext"
#define DN_DETAILV "Deltailvorlage"
#define DN_DETAILBILD "Detailbild"
#define DN_DETAILBESCHR "Detailbeschr."
#define DN_LISTE1 "Listenref1"
#define DN_LISTE2 "Listenref2"
#define DN_STEUERSATZ "Steuersatz"
#define DN_ERGAENZ1 "Ergaenzung1"
#define DN_ERGAENZ2 "Ergaenzung2"
#define DN_ERGAENZ3 "Ergaenzung3"
#define DN_ERGAENZ4 "Ergaenzung4"
#define DN_STAFFELMENGE1 "Staffelmenge 1"
#define DN_STAFFELPREIS1 "Staffelpreis 1"
#define DN_STAFFELMENGE2 "Staffelmenge 2"
#define DN_STAFFELPREIS2 "Staffelpreis 2"
#define DN_STAFFELMENGE3 "Staffelmenge 3"
#define DN_STAFFELPREIS3 "Staffelpreis 3"
#define DN_STAFFELMENGE4 "Staffelmenge 4"
#define DN_STAFFELPREIS4 "Staffelpreis 4"



// DB-Namen
#define CN_ARTIKEL	"ITEMID"
#define CN_PGID		"PGID"
#define CN_BESCHR	"DESCR"
#define CN_PREIS	"PRICE"
#define CN_BILD		"IMG"
#define CN_ZUSATZT "ZTEXT"
#define CN_DETAILV "TEMPL"
#define CN_DETAILBILD "DIMG"
#define CN_DETAILBESCHR "DETAIL"
#define CN_LISTE1 "LIST1"
#define CN_LISTE2 "LIST2"
#define CN_STEUERSATZ "UST"
#define CN_ERGAENZ1 "ERG1"
#define CN_ERGAENZ2 "ERG2"
#define CN_ERGAENZ3 "ERG3"
#define CN_ERGAENZ4 "ERG4"
#define CN_STAFFELMENGE1 "STAFM1"
#define CN_STAFFELPREIS1 "STAFP1"
#define CN_STAFFELMENGE2 "STAFM2"
#define CN_STAFFELPREIS2 "STAFP2"
#define CN_STAFFELMENGE3 "STAFM3"
#define CN_STAFFELPREIS3 "STAFP3"
#define CN_STAFFELMENGE4 "STAFM4"
#define CN_STAFFELPREIS4 "STAFP4"

#define CN_ITEMEX_MODI "MODI"
#define CN_ITEMEX_SCID "SCID"

// für CKip
#define DN_USERITEM "Kundenexclusiv"
#define CN_USERITEM "USERITEM"

//XXX SID Wert nicht benutzt?

#define DN_KUNDENID  "Kunden ID"
#define CN_KUNDENID  "KUNDENNR"
#define DN_ANMERKUNG "Anmerkung"
#define CN_ANMERKUNG "ANMERK"
#define DN_ANREDE "Anrede"
#define CN_ANREDE "ANREDE"
#define DN_BLZ "BLZ"
#define CN_BLZ "BLZ"
#define DN_CTTYPE "Type"
#define DN_EMAIL "email"
#define CN_EMAIL "EMAIL"
#define DN_FAX "Fax"
#define CN_FAX "FAX"
#define DN_FIRMA "Firma"
#define CN_FIRMA "FIRMA"
#define DN_GENERALRABATT "Rabatt"
#define CN_GENERALRABATT "RABATT"
#define DN_LASTMODI "modifiziert"
#define CN_LASTMODI "MODITIME"
#define DN_LASTORDER "bestellt"
#define DN_LASTMAIL  "gesendet"
#define DN_LKZ "Land"
#define CN_LKZ "LKZ"
#define DN_LOGIN "Login"
#define CN_LOGIN "LOGIN"
#define DN_KONTO "Konto"
#define CN_KONTO "Konto"
#define DN_HAENDLER "Händler"
#define CN_HAENDLER "MERCHID"
#define DN_NAME	"Name"
#define CN_NAME	"NAME"
#define DN_NOORDERS "Anzahl Best."
#define DN_ORT "Ort"
#define CN_ORT "ORT"
#define DN_PASSWD "Passwort"
#define CN_PASSWD "PASSWORD"
#define DN_PLZ "PLZ"
#define CN_PLZ "PLZ"
#define DN_PREISFAKTOR "Preisfaktor"
#define CN_PREISFAKTOR "PFAKTOR"
#define DN_CUSTTYPE "CTYPE"
#define CN_CUSTTYPE "Benutzertyp"
#define DN_STRASSE "Strasse"
#define CN_STRASSE "STRASSE"
#define DN_SUBCATID "Subcat"
#define CN_SUBCATID "SCID"
#define DN_TEL "Tel"
#define CN_TEL "TEL"
#define DN_VORNAME "Vorname"
#define CN_VORNAME "VORNAME"
#define DN_ZAHLUNG "Zahlung"
#define CN_ZAHLUNG "PAYMENT"

#define DN_VERSAND "Versand"
#define CN_VERSAND "SHIPPING"

#define DN_ZUSATZ "Zusatz"
#define CN_ZUSATZ "Zusatz"
#define DN_CTYPE "Typ"
#define CN_CTYPE "CTYPE"

#define DN_ADRTYPE "AdrType"
#define CN_ADRTYPE "ADRTYPE"

#define DN_ADRNR "Adrnr"
#define CN_ADRNR "ADRNR"
#define DN_KUNDENNR  "Kundennr"
#define CN_KUNDENNR  "KUNDENNR"

#define DN_STATUS "Status"
#define CN_STATUS "STATUS"
#define CN_ORDERNR "ORDERNR"
#define DN_ORDERNR "Auftragsnummer"
#define DN_ORDERDATE "Datum"
#define CN_ORDERDATE "OTIME"
#define DN_TRACKINGCODE "Trackincode"
#define CN_TRACKINGCODE "SHIPPINGINFO"
#define DN_NOTI_TYPE "Type"
#define CN_NOTI_TYPE "ATYPE"

#define DN_SESSIONID "SessionId"
#define CN_SESSIONID "SESSIONID"


#define DNBDD_LOESCHKZ "LOESCHKZ"

#define CN_PAGE_SID		"SID"
#define DN_PAGE_SID		"Sortierung"
#define CN_PAGE_PGID	"PGID"
#define DN_PAGE_PGID	"Seitennummer"
#define	CN_PAGE_PPGID	"PPGID"
#define DN_PAGE_PPGID	"Vaterseite"
#define CN_PAGE_DESCR	"DESCR"
#define DN_PAGE_DESCR	"Beschreibung"
#define CN_PAGE_TITLE	"TITLE"
#define DN_PAGE_TITLE	"Titel"
#define CN_PAGE_ICON	"ICON"
#define DN_PAGE_ICON	"Icon"
#define CN_PAGE_IMG		"IMG"
#define DN_PAGE_IMG		"Bild"
#define CN_PAGE_TEMPL	"TEMPL"
#define DN_PAGE_TEMPL	"Vorlage"

#define CN_PAGEEX_PGID		"PGID"
#define DN_PAGEEX_PGID		"Seitennummer"
#define CN_PAGEEX_SCID		"SCID"
#define DN_PAGEEX_SCID		"Subkatalog-ID"
#define	CN_PAGEEX_HIDDEN	"HIDDEN"
#define DN_PAGEEX_HIDDEN	"Versteckt"
#define CN_PAGEEX_DESCR		"DESCR"
#define DN_PAGEEX_DESCR		"Beschreibung"
#define CN_PAGEEX_TITLE		"TITLE"
#define DN_PAGEEX_TITLE		"Titel"
#define CN_PAGEEX_TEMPL		"TEMPL"
#define DN_PAGEEX_TEMPL		"Vorlage"
#define CN_PAGEEX_TEMPL2	"TEMPL2"
#define DN_PAGEEX_TEMPL2	"Vorlage2"
#define CN_PAGEEX_TEMPL3	"TEMPL3"
#define DN_PAGEEX_TEMPL3	"Vorlage3"

#define CN_UDFORM_FORMID		"FORMID"
#define CN_UDFORM_PGID			"PGID"
#define CN_UDFORM_TYPE			"TYPE"
#define CN_UDFORM_UDC			"UDC"
#define CN_UDFORM_MAIL_SUBJ		"MAIL_SUBJ"
#define CN_UDFORM_MERCH_MTEMPL	"MERCH_MTEMPL"
#define CN_UDFORM_CUST_MTEMPL	"CUST_MTEMPL"
#define CN_UDFORM_NEXTPGID		"NEXTPGID"
#define CN_UDFORM_CAPTCHA		"CAPTCHA"

#define CN_MERCH_EMAIL			"EMAIL"
#define DN_MERCH_EMAIL			"Email für Bestellungen"
#define CN_MERCH_EMAILREPLY		"EMAILREPLY"
#define DN_MERCH_EMAILREPLY		"Email Absender Antwort"
#define CN_MERCH_MERCH_ACK		"MERCH_ACK"
#define DN_MERCH_MERCH_ACK		"Mailvorlage an Händler"
#define CN_MERCH_EMAIL2			"EMAIL2"
#define DN_MERCH_EMAIL2			"Email für Bestellungen 2"
#define CN_MERCH_MERCH_ACK2		"MERCH_ACK2"
#define DN_MERCH_MERCH_ACK2		"Mailvorlage an Händler 2"
#define CN_MERCH_FORMEMAIL		"FORMEMAIL"
#define DN_MERCH_FORMEMAIL		"Email für Formulare"
#define CN_MERCH_ID				"ID"
#define DN_MERCH_ID				"Identifikation"
#define CN_MERCH_CUST_ACK		"CUST_ACK"
#define DN_MERCH_CUST_ACK		"Mailvorlage an Kunde"
#define CN_MERCH_LOGO			"LOGO"
#define DN_MERCH_LOGO			"Händlerlogo"
#define CN_MERCH_NAME			"NAME"
#define DN_MERCH_NAME			"Name"
#define CN_MERCH_URL			"URL"
#define DN_MERCH_URL			"Händlerhomepage"
#define CN_MERCH_ZUSATZ			"ZUSTATZ" // In DB wirklich so benannt ;)
#define DN_MERCH_ZUSATZ			"Zusatz"
#define CN_MERCH_CSUBJ			"CSUBJ"
#define DN_MERCH_CSUBJ			"Betreff Bestätigung"
#define CN_MERCH_MSUBJ			"MSUBJ"
#define DN_MERCH_MSUBJ			"Betreff Bestellung"
#define CN_MERCH_STANDARD		"STANDARD"
#define DN_MERCH_STANDARD		"Standard"
#define CN_MERCH_SUBC			"SUBC"
#define DN_MERCH_SUBC			"Subkatalog"
#define CN_MERCH_RIANZ			"RIANZ"
#define DN_MERCH_RIANZ			"Rabatt immer anzeigen"
#define CN_MERCH_RSATZ			"RSATZ"
#define DN_MERCH_RSATZ			"Rabattsatz"
#define CN_MERCH_RTEXT			"RTEXT"
#define DN_MERCH_RTEXT			"Rabatttext"
#define CN_MERCH_RAB			"RAB"
#define DN_MERCH_RAB			"Rabatt ab Betrag"
#define CN_MERCH_VKIANZ			"VKIANZ"
#define DN_MERCH_VKIANZ			"Versandkosten immer anzeigen"
#define CN_MERCH_VKBET			"VKBET"
#define DN_MERCH_VKBET			"Versandkosten"
#define CN_MERCH_VKTEXT			"VKTEXT"
#define DN_MERCH_VKTEXT			"Versandkostentext"
#define CN_MERCH_VKBIS			"VKBIS"
#define DN_MERCH_VKBIS			"Versandkosten bis Betrag"
#define CN_MERCH_MKIANZ			"MKIANZ"
#define DN_MERCH_MKIANZ			"Mindermengenzuschlag immer anzeigen"
#define CN_MERCH_MKBET			"MKBET"
#define DN_MERCH_MKBET			"Mindermengenzuschlag"
#define CN_MERCH_MKTEXT			"MKTEXT"
#define DN_MERCH_MKTEXT			"Mindermengentext"
#define CN_MERCH_MKBIS			"MKBIS"
#define DN_MERCH_MKBIS			"Mindermengenzuschlag bis Betrag"
#define CN_MERCH_DEFUSER		"DEFUSER"
#define DN_MERCH_DEFUSER		"Standardkunde"
#define CN_MERCH_ZKIANZ			"ZKIANZ"
#define DN_MERCH_ZKIANZ			"Zahlungskosten immer anzeigen"
#define CN_MERCH_BDVORL			"BDVORL"
#define DN_MERCH_BDVORL			"Bestelldatenvorlage"
#define CN_MERCH_USTIANZ		"USTINAZ" // In DB wirklich so benannt ;)
#define DN_MERCH_USTIANZ		"Umsatzsteuer immer anzeigen"
#define CN_MERCH_NETTO			"NETTO"
#define DN_MERCH_NETTO			"Preisangaben sind Netto"
#define CN_MERCH_IMPDATEI		"IMPDATEI"
#define DN_MERCH_IMPDATEI		"Impressumdatei"
#define CN_MERCH_IMPRESSUM		"IMPRESSUM"
#define DN_MERCH_IMPRESSUM		"Impressumtext"
#define CN_MERCH_PSEUDO_ZAHLARTEN		"Zahlungsarten"	// Pseudo-Feld nur für Datenimport
#define DN_MERCH_PSEUDO_ZAHLARTEN		"ZAHLARTEN"

#define DN_STATITEM_ADSCOURCE		"adsource"
#define DN_STATITEM_BROWSER			"Browser"
#define DN_STATITEM_CLIENT			"Client"
#define DN_STATITEM_HAENDLERID		"Haendler"
#define DN_STATITEM_KUNDENNR		"KundenNr"
#define DN_STATITEM_STATUS			"In Synonymliste" // Flag für Synonyme in SuchView
#define DN_STATITEM_PRODUCTID		"Artikel"
#define DN_STATITEM_REQUEST			"Aktion"
#define DN_STATITEM_RTIME			"Zeitpunkt"
#define DN_STATITEM_RTIME_INT		"Zeitpunkt"
#define DN_STATITEM_SESSIONID		"SessionID"
#define DN_STATITEM_TYPE			"type"
#define DN_STATITEM_WKPRODSUM		"WK-Summe"

#define DN_STATITEM_FOUNDCOUNT		"gefunden"
#define DN_STATITEM_INCARTCOUNT		"Warenkorb"
#define DN_STATITEM_ORDERCOUNT		"Bestellung"
#define DN_STATITEM_SEARCHWORD		"Suchwort"
#define DN_STATITEM_SESSIONLENGTH	"Dauer"
#define DN_STATITEM_ABBRUCH			"Abbruch"

#define CN_OITEM_ITEMID				"ITEMID"
#define DN_OITEM_ITEMID				"Artikelnummer"
#define CN_OITEM_ITEMLIST1			"ITEMLIST1"
#define DN_OITEM_ITEMLIST1			"Listenref1"
#define CN_OITEM_ITEMLIST2			"ITEMLIST2"
#define DN_OITEM_ITEMLIST2			"Listenref2"
#define CN_OITEM_POSITION			"POSITION"
#define DN_OITEM_POSITION			"Position"
#define CN_OITEM_ITEMMEMO1			"ITEMMEMO1"
#define DN_OITEM_ITEMMEMO1			"Itemmemo1"
#define CN_OITEM_ITEMMEMO2			"ITEMMEMO2"
#define DN_OITEM_ITEMMEMO2			"Itemmemo2"
#define CN_OITEM_COUNT				"COUNT"
#define DN_OITEM_COUNT				"Anzahl"
#define CN_OITEM_PRICE				"PRICE"
#define DN_OITEM_PRICE				"Preis"
#define CN_OITEM_OTIME				"OTIME"
#define DN_OITEM_OTIME				"Zeitpunkt"
#define CN_OITEM_SESSIONID			"SESSIONID"
#define DN_OITEM_SESSIONID			"Sessionid"
#define CN_OITEM_STATUS				"STATUS"
#define DN_OITEM_STATUS				"Status"
#define CN_OITEM_ORDERNR			"ORDERNR"
#define DN_OITEM_ORDERNR			"Bestell-Nr."

//--Tabellennamen ---------------------
#define TN_ORDERS "ORDERS"

#define SHOPLOG (CString)"SHOPLOG"

#define DBX_LOCAL	0
#define DBX_REMOTE	1
#define DBX_BOTH	2

#define DB_STRUCT_CHANGE_UNKNOWN		0
#define DB_STRUCT_CHANGE_NEWSCHEMA		1
#define DB_STRUCT_CHANGE_USERDEFFIELDS	2
#define DB_STRUCT_CHANGE_DELSTMTS		4
#define DB_STRUCT_CHANGE_SUBCATNR		8
#define DB_STRUCT_CHANGE_PGID		   16
#define DB_PASSWORD_ENCYPTION_CHANGED  32

// Zentrale Definition der verwendeten Logfiles
const CString LOGFILE_LIVEVIEW		= "liveview.txt";
const CString LOGFILE_ONLINEDATEN	= "onlinedaten.txt";
const CString LOGFILE_SERVER		= "shoplog.txt";
const CString LOGFILE_SERVER_TEMP	= "temp-shoplog.txt";

// Salt-String für die Erzeugung der MD5 Hashes der Passwörter
const CString MD5PWD_SALT = "s1/?_";

class CIstoolDoc;

class CShop  : public CObject
{
protected:
	DECLARE_SERIAL( CShop )

public:
#ifdef _DEBUG
    void Dump( CDumpContext& dc ) const;
#endif


	void SetDefaults();
	CIstoolDoc* pist;

	CString m_Catalog;
	CString lang_name; //Sprachbezeichnung

	CFileObj iboshop; // feste Objekte
	CFileObj ibocart; // feste Objekte
	CFileObj ibouser; // feste Objekte
	CFileObj ibodata; // feste Objekte
	CFileObj ibossp;  // feste Objekte
	CFileObj ibosb;   // feste Objekte
	CFileObj ibopay;   // feste Objekte
	CFileObj iboesd;   // feste Objekte
	CFileObj ibosicom;   // feste Objekte
	CFileObj ibolib;   // feste Objekte
	CFileObj ibostatic;   // feste Objekte
	CFileObj ibolang;   // feste Objekte
	CFileObj mytexts;   // feste Objekte
	CFileObj jsfunct;	// feste Objekte
	CFileObj catalog; // feste Objekte
	CFileObj detail;  // feste Objekte
	CFileObj index2;  // feste Objekte
	CFileObj user;  // feste Objekte

	CFileObj jsm_html;  // feste Objekte
	CFileObj jsm_js;    // feste Objekte

	CTime LastSaved;
	CTime LastSavedLoc;
	BOOL incr_save;
	CString decrypt(CString pass);
	CString crypt(CString pass);

	int m_destin;  //0 =lokal, 1 =internet
	CString m_LocalWeb;
	CString m_ftpserver;
	CString m_username;
	CString m_password;
	CString m_ftpwwwroot;

	int m_ust_immer_anz;
	int m_ust_netto_preise;
	int m_ust_imWK_anz; //alt
	float m_UstSatz;
	float m_UstSatz2;
	float m_UstSatz3;
	CString m_UstText;
	float m_UstSatz4;
	float m_UstSatz5;
	float m_UstSatz6;
	CString m_neueustdate;

	int m_rabatt_immer_anz;
	int m_rabatt_imWK_anz; //alt
	float m_RabattSatz;
	CString m_RabattText;
	COleCurrency m_RabattAb;

	int m_versandk_immer_anz;
	int m_versandk_imWK_anz; //alt
	COleCurrency m_VersandKBetrag;
	CString m_VersandKText;
	COleCurrency m_VersandKBis;

	int m_zahlk_immer_anz;

	typedef struct zs {
		char ZSName[30];
		int  ZSCode;
		int  NrZahlungsparameter;
	};
	
	static zs Zahlungssysteme[];

	
	CFileObj IndexName;

	CString CatalogOnServer;

	CString WebServer;
	CString SecureWebServer;
	CString CgiOnServer;
	CString CgiOnSrvAlias;

	CString LocWebServer;
	CString LocCgiOnServer;
	CString LocCgiOnSrvAlias;

	CString LicenseKey;
	
	enum Layouts
	{
      LO_LEFT=0,
      LO_RIGHT=1,
      LO_BOTH=2,
      LO_NONE=3
	} ShopLayout;

	enum eMakros
	{
      M_INHALT=0,
      M_ZURUECK=1,
      M_WARENKORB=2,
      M_BESTELLEN=3,
      M_DETAIL=4,
      M_SBESTELLEN=5,
	  M_SHOWWK	= 6,
	  M_DELWK	= 7,
	  M_FAVHINZU = 8,
	  M_FAVLOESCH = 9,
	  M_DELART = 10,
	  M_LAST = 11,
	  M_WK_FORM = 12 // kein eigener Dialog
	} LinkLayout;

	// Wird ersetzt in 2.20
	CString HauptWaehrung; // Wird weiterhin benutzt
	CString AltWaehrung;
	double wumrechnung;
	int wformat;
	CString wformatstr;
	CString wfformatstr;

	CString m_strHauptwaehrung;
	CWaehrungList m_waehrungen;

	int crypt_on;


// die Grösse der ARRAY muss der Max-Wert + 1 sein ! 
#define MAX_ARTIKEL_ATTRIB	   24
#define MAX_ARTIKEL_ATTRIB_1512	   22

#define HAUPTARTIKEL		   12
#define MAX_ARTIKEL_ATTRIB_203 14
	od_selected_attrib artikel[MAX_ARTIKEL_ATTRIB + 1];
#define MAX_SEITEN_ATTRIB 6
	od_selected_attrib seiten[MAX_ARTIKEL_ATTRIB + 1];
#define MAX_LISTEN_ATTRIB 1
	od_selected_attrib listen[MAX_ARTIKEL_ATTRIB + 1];

	CString od_table_artikel;
	CString od_table_seiten;
	CString od_table_listen;

	CString od_database;
	int autoindex;
	int autoindex2;

	CString logotext;
	CString logotext3;
	BOOL    ftp_passive;
	CString CatalogOnServerAsym;

	CString  def_templ_verz;
	CString  def_templ_produ;
	CString  def_templ_detail; // e2.50

	int	zusatzinmail; // soll Zusatztext in Mails verwendet werden.
	int index_keywords; // metatags mit keywords in Index füllen
	
	CString m_SelStyleName;
	
	CString m_db_name;      // Arbeits-Datenbank
	CString m_loc_db_name;  // Arbeits-Datenbank lokal
	BOOL	m_db_protokoll; // Sollen Dialoge mit Protokollausgabe angezeigt werden 
	int     m_db_verbose;   // 0 knapp; 1 mittel; 2 ausführlich; 3 = kurz + doppelte

	int m_minderk_immer_anz;
	COleCurrency m_MinderKBetrag;
	CString m_MinderKText;
	COleCurrency m_MinderKBis;

	enum db_vendor {
		ACCESS = 0,
		MySQL  = 1,
		SQLSRV = 2,
		ACCE97 = 3,
		MariaDB= 4,
		MAX_DB
	};
	static CString db_vend_name[];
	static CString db_vend_driver[];
	static CString dbi_connect_str[];
	// Maximallänge eines Statments
	static int db_stmt_length[];
	// Wieviel Inserts in einem Statment
	static int db_multi_insert[];

	static CString db_sql_pricerange[];
	static CString db_sql_pricerange_variants[];


	db_vendor  db_loc_vend;
	db_vendor  db_vend;

	#define MAX_USERREC_ATTRIB	   19
	od_selected_attrib userrec[MAX_USERREC_ATTRIB + 1];
	CString od_table_userrec;

	#define MAX_ADDRESSREC_ATTRIB	   15
	od_selected_attrib addressrec[MAX_ADDRESSREC_ATTRIB + 1];
	CString od_table_addressrec;


	#define MAX_KIPREC_ATTRIB	   15
	od_selected_attrib kiprec[MAX_KIPREC_ATTRIB + 1];
	CString od_table_kiprec;


	CString lb_default; //listbox mit default text
	CString auto_hide;  //tree checkbox automatsich einstellen 
	CString auto_active;
	CString xhtmltagend;
	int bool_prefixenable;

	BOOL artikel_bei_import_loeschen;
private:
	CFile* m_pLogfile;
	CString m_strLogfile;
	CString m_strLogfileOld;
	BOOL datenbankschema_veraendert_local;
	BOOL datenbankschema_veraendert_remote;
	UINT datenbankschema_veraendert_local_reason;
	UINT datenbankschema_veraendert_remote_reason;
public:
	// liveview optionen
	BOOL lv_index_datei; //mit index Datei
	BOOL lv_logoff;
	CString lv_haendler;
	CString GetStartupString( BOOL lv_index_datei, BOOL  lv_logoff, int ilv_haendler,CString pgid="", CString itemid="");		
	void  getLanglist(CString *lname );

	//Automatisierung
	BOOL auto_download;
	int auto_download_lines;
	int myMsgBox(CString str,UINT para=0,int count=0);
	int myLogLine(CString at, CString data);

	BOOL	m_exp_xml;
	CString m_exp_xml_dir;
	BOOL	m_exp_csv;
	CString m_exp_csv_file;
	BOOL    m_exp_newonly; // nur neue Auftragsdaten
	BOOL	m_exp_xmltoansi; //UTF8 Umlaute nach Ansi wandeln

#define MAXUDC 12
	udc all_udcs[MAXUDC];

	enum EAutoFtpErstellen {afeNurDateien=0,afeVerzeichnisse=1,afeiboshop=2,afecgidir=3} m_afe;

    // Static Builder
	/* ALT */
    /*CString m_sb_folder;
	BOOL    m_sb_auto;
    BOOL    m_sb_linkliste;
    long    m_sb_index_seiten_nr;
    BOOL    m_sb_autoindex2;
    CString m_sb_index_folder;*/
	/* NEU */
	CStaticBuilder *m_pStaticBuilder;


	CString last_mail_subject;
	CString last_mail_from;
	CString last_mail_template;
	

	int m_cat_import_mode;
	int m_user_import_mode;
	int m_address_import_mode;
	int m_kip_import_mode;
	int m_order_import_mode;
	BOOL m_bwegdaten_naendern;	

    BOOL m_catcss;
	int m_zeilenumbruch; //imnport

	CShop();
	virtual ~CShop();

public:
	void setDatenbankschema_veraendert(UINT nReason, UINT nTarget = DBX_BOTH);
	void resetDatenbankschema_veraendert_local();
	void resetDatenbankschema_veraendert_remote();
	BOOL getDatenbankschema_veraendert_local();
	BOOL getDatenbankschema_veraendert_remote();
	BOOL getDatenbankschema_veraendert_local_reason();
	BOOL getDatenbankschema_veraendert_remote_reason();
	float GetSteuersatzWert(int i);
	CString GetLinkZurueck2();
	CString ConstructLink(int e);
	HTMLMakro Makro[M_LAST]; //LinkLayout
	virtual void Serialize( CArchive& ar );

	// Tabdarstellung 
	CFileObj	m_fileTab_left, 
				m_fileTab_left_a, 
				m_fileTab_topleft,
				m_fileTab_topleft_a,
				m_fileTab_top,
				m_fileTab_top_a,
				m_fileTab_topright,
				m_fileTab_topright_a,
				m_fileTab_right,
				m_fileTab_right_a;
	CString		m_strTabBgcolor,
				m_strTabBgcolor_a,
				m_strTabFontname,
				m_strTabFontname_a,
				m_strTabFontsize,
				m_strTabFontsize_a,
				m_strTabFontcolor,
				m_strTabFontcolor_a;
	CString		m_strTabCurrentTemplateDir;
	CString		m_strTabHeight,
				m_strTabWidthLeft,
				m_strTabWidthRight;

	BOOL kundeauto; // Kuden automatisch anlegen
	int startkdnr;	// Startnummer für Kundennr
	int startbstnr; // Startnummer für Bestellnummer

	BOOL haendlerwechsel_erlauben; //durch login kann der Haendler gwechselt werden
	BOOL m_wk_loeschen;  //Warenkorb nach Bestellung loeschen

	CString od_table_order; //2.10
	CString od_table_opos;  //2.10

#define MAX_ORDERREC_ATTRIB	   7
	od_selected_attrib orderrec[MAX_ORDERREC_ATTRIB + 1];

#define MAX_OPOSREC_ATTRIB	   8
	od_selected_attrib oposrec[MAX_OPOSREC_ATTRIB + 1];

	// Datenreplikation abschalten
	BOOL dra_orders;
	BOOL dra_address;
	BOOL dra_user;
	BOOL dra_items;
	BOOL dra_pages;

	BOOL dra_kip;
	BOOL dra_lists; // nicht reliziert

	CString Voucher_Prefix; // nicht reliziert, wird über ini Datei gesetzt
	
	// Optionen für Übertragung
	BOOL m_nopics;
	BOOL m_noerrmsg;
	BOOL m_bNoMD5;
	UINT m_nNoMD5Size;

	BOOL m_bAutoUpdateCurrencys;
	
	CString m_strSortName;
	BOOL	m_bSortAscending;

	// Optionen für Staffelpreise
	int staffel_prozent;
	int staffel_varianten_prozent;

	CString m_strReserve2, m_strReserve3;
	int m_nReserve3;
	BOOL m_bReserve10;
	// jeweils 7* Reserve
	CString m_str171Reserve1,m_str171Reserve2,m_str171Reserve3,m_str171Reserve4,m_str171Reserve5,m_str171Reserve6,m_str171Reserve7;
	int m_n171Reserve1, m_n171Reserve2, m_n171Reserve3, m_n171Reserve4, m_n171Reserve5, m_n171Reserve6, m_n171Reserve7;
	BOOL m_b171Reserve1,m_b171Reserve2,m_b171Reserve3,m_b171Reserve4,m_b171Reserve5,m_b171Reserve6,m_b171Reserve7;
	
	BOOL m_usesftp; /*m_b171Reserve2*/

	BOOL m_bMD5PWDOnline; /*m_bReserve6*/
	BOOL m_bMD5PWDWorkcenter; /*m_bReserve7*/
	BOOL m_bMD5PWDRewriteAllOnlinePasswords; /*m_bReserve8*/
	BOOL m_bMD5PWDRewriteAllLiveviewPasswords; /*m_bReserve9*/
		// Wenn von "plain" zu "md5" gewechselt wird, müssen alle Passwörter neu übertragen werden!
		// ebenso wenn von "md5" zu "plain" gewechselt wird und wenn "offline-md5" aktiviert wird.
	// Salt: siehe oben (MD5PWD_SALT)

	// Fehlermeldungen im Formular anzeigen
	BOOL m_bInlineMessages;
	// erster Eintrag für Listboxen aus Sprachdatei
	BOOL m_lb_fetext; 
	BOOL m_bSyncAutoGenImagesOnReplication;

	BOOL m_bASN;
	BOOL m_bASNSub;
	int m_nASNStart;
	int m_nASNSubStart;
	BOOL m_bASNSortByCount;

	//Tolerante Suche
	BOOL m_bTolSuche;
	BOOL m_bSynSuche;

	CObList m_SynonymList;

	CFileObj m_fileCaptcha;

	CString od_table_merch;
	int m_merch_import_mode;

	CString m_sqlscript; // zus. SQL File bei DB anlegen

	BOOL online_daten_einlesen; // Vor Neuanlage der DB Onlinedaten einlesen

	BOOL openLogFile();
	BOOL closeLogFile();
};

#endif // !defined(AFX_SHOP_H__23FC8CFE_E280_11D1_AF40_444553540000__INCLUDED_)
