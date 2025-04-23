// pilotini.cpp: Implementierung der Klasse Cpilotini.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"

#include "istooldoc.h"
#include "istool.h"
#include "Util.h"

#include "pilotini.h"
#include "Shlobj.h"
#include <direct.h>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

Cpilotini::Cpilotini()
{
}

Cpilotini::~Cpilotini()
{
}


BOOL Cpilotini::projectIsOpen = false;
CString Cpilotini::spilot_inifile;
CString Cpilotini::project_inifile;
CString Cpilotini::progdir;

CString Cpilotini::aliases_DN_BESCHR;
CString Cpilotini::aliases_DN_ERGAENZ1;
CString Cpilotini::aliases_DN_ERGAENZ2;
CString Cpilotini::aliases_DN_LISTE1;
CString Cpilotini::aliases_DN_LISTE2;
CString Cpilotini::aliases_DN_ZUSATZT;
CString Cpilotini::aliases_DN_ERGAENZ3;
CString Cpilotini::aliases_DN_ERGAENZ4;

CString Cpilotini::multiuser_share;

void Cpilotini::InitializeINIFile(CIstoolDoc * pdoc) {
    if (pdoc == NULL) {
		projectIsOpen = false;
		progdir = CUtil::GetProgDir();      // Programmverzeichnis ermitteln


		const DWORD buffSize = 512;
		static char localAppData[buffSize];
		if (GetEnvironmentVariableA("APPDATA",localAppData, buffSize)) { //ab Vista
			spilot_inifile = localAppData + CString("\\..\\..\\shoppilot\\spilot.ini");
			if( _mkdir( localAppData + CString("\\..\\..\\shoppilot")) ) {
				int error = GetLastError();
				if (error != 0xb7) { // Datei existiert schon
					AfxMessageBox("Konnte keinen Shoppilot Ordner unter Eigene Dateien anlegen",MB_ICONEXCLAMATION);
				}
			}
		} else { // fuer XP
			spilot_inifile = progdir + "\\spilot.ini";
		}		
		project_inifile = spilot_inifile;
		SetSPilotINI();   // zuerste spilot.ini setzen
	} else {
		projectIsOpen = true;
		project_inifile = pdoc->m_shop.m_Catalog + "\\project.ini";
		read_project_inivalues();
	}
	CheckProfiles();  // Standardwerte prüfen / setzen
}


void Cpilotini::read_project_inivalues() {

	SetProjectINI();

	aliases_DN_BESCHR = AfxGetApp()->GetProfileString("aliases",DN_BESCHR,NULL);
	aliases_DN_ERGAENZ1 = AfxGetApp()->GetProfileString("aliases",DN_ERGAENZ1,NULL);
	aliases_DN_ERGAENZ2 = AfxGetApp()->GetProfileString("aliases",DN_ERGAENZ2,NULL);
	aliases_DN_LISTE1 = AfxGetApp()->GetProfileString("aliases",DN_LISTE1,NULL);
	aliases_DN_LISTE2 = AfxGetApp()->GetProfileString("aliases",DN_LISTE2,NULL);
	aliases_DN_ZUSATZT = AfxGetApp()->GetProfileString("aliases",DN_ZUSATZT,NULL);
	aliases_DN_ERGAENZ3 = AfxGetApp()->GetProfileString("aliases",DN_ERGAENZ3,NULL);
	aliases_DN_ERGAENZ4 = AfxGetApp()->GetProfileString("aliases",DN_ERGAENZ4,NULL);
	multiuser_share = AfxGetApp()->GetProfileString("multiuser","share",NULL);

	SetSPilotINI();  // für das Programm(Standardfunktionen) immer spilot.ini aktiv
}





CString Cpilotini::GetProjectProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszDefault ) {
	CString profile_string;
	
	if (projectIsOpen) {
		// häufig benutzte Variablen cashen
		if ((CString) lpszSection == (CString) "aliases") {
			if ((CString) lpszEntry == (CString) DN_BESCHR) return aliases_DN_BESCHR;
			if ((CString) lpszEntry == (CString) DN_ERGAENZ1) return aliases_DN_ERGAENZ1;
			if ((CString) lpszEntry == (CString) DN_ERGAENZ2) return aliases_DN_ERGAENZ2;
			if ((CString) lpszEntry == (CString) DN_BESCHR) return aliases_DN_LISTE1;
			if ((CString) lpszEntry == (CString) DN_BESCHR) return aliases_DN_LISTE2;
			if ((CString) lpszEntry == (CString) DN_ERGAENZ1) return aliases_DN_ZUSATZT;
			if ((CString) lpszEntry == (CString) DN_ERGAENZ1) return aliases_DN_ERGAENZ3;
			if ((CString) lpszEntry == (CString) DN_ERGAENZ1) return aliases_DN_ERGAENZ4;
		}
		if ((CString) lpszSection == (CString) "multiuser") {
			if ((CString) lpszEntry == (CString) "share" ) return multiuser_share;
		}
	}

	SetProjectINI();
	profile_string = AfxGetApp()->GetProfileString(lpszSection,lpszEntry,lpszDefault);
	SetSPilotINI();  // für das Programm(Standardfunktionen) immer spilot.ini aktiv
	return profile_string;
}

BOOL Cpilotini::WriteProjectProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszValue ) {
	BOOL profile_success;
	SetProjectINI();
	profile_success = AfxGetApp()->WriteProfileString(lpszSection,lpszEntry,lpszValue);
	SetSPilotINI();  // für das Programm(Standardfunktionen) immer spilot.ini aktiv
	
	read_project_inivalues(); // cache aktualisieren
	return profile_success;
}

CString Cpilotini::GetSPilotProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszDefault ) {
	return AfxGetApp()->GetProfileString(lpszSection,lpszEntry,lpszDefault);
}

BOOL Cpilotini::WriteSPilotProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, int iValue ) {
	CString temp = "";
	temp.Format("%d", iValue);
	return WriteSPilotProfileString(lpszSection, lpszEntry, temp);
}

BOOL Cpilotini::WriteSPilotProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, UINT uValue ) {
	CString temp = "";
	temp.Format("%u", uValue);
	return WriteSPilotProfileString(lpszSection, lpszEntry, temp);
}

BOOL Cpilotini::WriteSPilotProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszValue ) {
	return AfxGetApp()->WriteProfileString(lpszSection,lpszEntry,lpszValue);
}



void Cpilotini::SetProjectINI() {

		free((void*)((CIstoolApp*) AfxGetApp())->m_pszProfileName);
		//Change the name of the .INI file.
		//The CWinApp destructor will free the memory.
		((CIstoolApp*) AfxGetApp())->m_pszProfileName=_tcsdup(project_inifile);
}


void Cpilotini::SetSPilotINI() {

		free((void*)((CIstoolApp*) AfxGetApp())->m_pszProfileName);
		//Change the name of the .INI file.
		//The CWinApp destructor will free the memory.
		((CIstoolApp*) AfxGetApp())->m_pszProfileName=_tcsdup(spilot_inifile);
}

void Cpilotini::CheckProfiles() {


	CString profile_text;
	CString profile_text2;

	/*----- 1. allgemeine Einstellungen (nur in spilot.ini) --------------------*/
	if (!projectIsOpen) {  // nur beim Öffnen des Programms

		WriteSPilotProfileString("directories","program",progdir);

		//------------------------------------------------------------------------------------------
		//liveview
		profile_text = GetSPilotProfileString("liveview","status");
		if ((profile_text != "on") && (profile_text != "off")) WriteSPilotProfileString("liveview","status","on");

		//------------------------------------------------------------------------------------------
		//Bildschirmposition
		profile_text = GetSPilotProfileString("windowpos","main_x");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","main_x","1");
		profile_text = GetSPilotProfileString("windowpos","main_y");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","main_y","1");

		//------------------------------------------------------------------------------------------
		// Fenster Positionen
		profile_text = GetSPilotProfileString("windowpos","main_styles");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","main_styles","");
		
		profile_text = GetSPilotProfileString("windowpos","main_dx");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","main_dx","1000");
		profile_text = GetSPilotProfileString("windowpos","main_dy");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","main_dy","700");

		profile_text = GetSPilotProfileString("windowpos","catx");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","catx","200");
		profile_text = GetSPilotProfileString("windowpos","caty");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","caty","520");

		profile_text = GetSPilotProfileString("windowpos","articlex");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","articlex","200");
		profile_text = GetSPilotProfileString("windowpos","articley");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","articley","520");

		profile_text = GetSPilotProfileString("windowpos","htmlx");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","htmlx","300");
		profile_text = GetSPilotProfileString("windowpos","htmly");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","htmly","520");

		profile_text = GetSPilotProfileString("windowpos","auftrsplitv_y1");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","auftrsplitv_y1","100");
		profile_text = GetSPilotProfileString("windowpos","auftrsplitv_y2");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","auftrsplitv_y2","100");

		profile_text = GetSPilotProfileString("windowpos","kundensplitv_y1");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","kundensplitv_y1","100");
		profile_text = GetSPilotProfileString("windowpos","kundensplitv_y2");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","kundensplitv_y2","100");

		profile_text = GetSPilotProfileString("windowpos","artikel_htmledit_y1");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("windowpos","artikel_htmledit_y1","400");

		profile_text = GetSPilotProfileString("application","vedit");
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("application","vedit","no");

	}

	/*----- 2. Projekt Einstellungen (spilot.ini und project.ini)   -------------
	  -----    Jeweils spilot.ini prüfen und evtl. Wert nachtragen  -------------
	  -----    sowie project.ini Wert prüfen, falls nicht vorhanden -------------
	  -----    Wert aus spilot.ini nachtragen                       -------------
	*/
	//------------------------------------------------------------------------------------------
	// cgi
	profile_text = GetSPilotProfileString("cgi","perl");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","perl","/usr/bin/perl");
	} else {
		profile_text2 = GetProjectProfileString("cgi","perl");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","perl",profile_text);
	}

	if (projectIsOpen) {
		profile_text = GetProjectProfileString("admin","ipstart");
		if (profile_text.GetLength() == 0) WriteProjectProfileString("admin","ipstart","0");

		profile_text = GetProjectProfileString("admin","ipend");
		if (profile_text.GetLength() == 0) WriteProjectProfileString("admin","ipend","4294967295");
	}

	profile_text = GetSPilotProfileString("cgi","sendmail");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","sendmail","/usr/lib/sendmail");
	} else {
		profile_text2 = GetProjectProfileString("cgi","sendmail");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","sendmail",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","cart");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","cart","./cart");
	} else {
		profile_text2 = GetProjectProfileString("cgi","cart");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","cart",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","logdir");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","logdir",".");
	} else {
		profile_text2 = GetProjectProfileString("cgi","logdir");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","logdir",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","logflock");
	if (!projectIsOpen) {
		if ((profile_text != "on") && (profile_text != "off")) WriteSPilotProfileString("cgi","logflock","on");
	} else {
		profile_text2 = GetProjectProfileString("cgi","logflock");
		if ((profile_text2 != "on") && (profile_text2 != "off")) WriteProjectProfileString("cgi","logflock",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","lifedays");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","lifedays","14");
	} else {
		profile_text2 = GetProjectProfileString("cgi","lifedays");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","lifedays",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","user_cookie_expires");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","user_cookie_expires","+712d");
	} else {
		profile_text2 = GetProjectProfileString("cgi","user_cookie_expires");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","user_cookie_expires",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","session-time-extension");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","session-time-extension","0");
	} else {
		profile_text2 = GetProjectProfileString("cgi","session-time-extension");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","session-time-extension",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","adsource-timeout");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","adsource-timeout","0");
	} else {
		profile_text2 = GetProjectProfileString("cgi","adsource-timeout");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","adsource-timeout",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","session-timeout");
	if (!projectIsOpen) { // 4 h
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","session-timeout","4");
	} else {
		profile_text2 = GetProjectProfileString("cgi","session-timeout");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","session-timeout",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","extension");
	if (!projectIsOpen) {
		if ((profile_text != "cgi") && (profile_text != "pl")) WriteSPilotProfileString("cgi","extension","cgi");
	} else {
		profile_text2  = GetProjectProfileString("cgi","extension");
		if ((profile_text2 != "cgi") && (profile_text2 != "pl")) WriteProjectProfileString("cgi","extension",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","cart-detail-page");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","cart-detail-page","0");
	} else {
		profile_text2  = GetProjectProfileString("cgi","cart-detail-page");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","cart-detail-page",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","httpsproxy");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","httpsproxy","no-proxy");
	} else {
		profile_text2 = GetProjectProfileString("cgi","httpsproxy");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","httpsproxy",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","check-ip");
	if (!projectIsOpen) { // off/on
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","check-ip","off");
	} else {
		profile_text2 = GetProjectProfileString("cgi","check-ip");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","check-ip",profile_text);
	}
	profile_text = GetSPilotProfileString("cgi","check-ip-except-dnames");
	if (!projectIsOpen) { // list of domanin names sperated with ","
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","check-ip-except-dnames","aol.com");
	} else {
		profile_text2 = GetProjectProfileString("cgi","check-ip-except-dnames");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","check-ip-except-dnames",profile_text);
	}
	profile_text = GetSPilotProfileString("cgi","merch-is-allways-envelop-sender");
	if (!projectIsOpen) { // yes/no is merch allways envnelop sender
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","merch-is-allways-envelop-sender","no");
	} else {
		profile_text2 = GetProjectProfileString("cgi","merch-is-allways-envelop-sender");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","merch-is-allways-envelop-sender",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","merch-is-allways-sender");
	if (!projectIsOpen) { // yes/no is merch allways sender
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","merch-is-allways-sender","no");
	} else {
		profile_text2 = GetProjectProfileString("cgi","merch-is-allways-sender");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","merch-is-allways-sender",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","sslproxyoption");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","sslproxyoption","");
	} else {
		profile_text2 = GetProjectProfileString("cgi","sslproxyoption");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","sslproxyoption",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","itemsperpage_default");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","itemsperpage_default","0"); // Alle Artikel anzeigen
	} else {
		profile_text2 = GetProjectProfileString("cgi","itemsperpage_default");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","itemsperpage_default",profile_text);
	}
	profile_text = GetSPilotProfileString("cgi","itemsperpage_selectable");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","itemsperpage_selectable","1,10,50,100"); // Alle Artikel anzeigen
	} else {
		profile_text2 = GetProjectProfileString("cgi","itemsperpage_selectable");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","itemsperpage_selectable",profile_text);
	}

	profile_text = GetSPilotProfileString("cgi","fuzzy-server");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","fuzzy-server","fuzzy.shoppilot.de"); // Alle Artikel anzeigen
	} else {
		profile_text2 = GetProjectProfileString("cgi","fuzzy-server");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","fuzzy-server",profile_text);
	}

	// Option ermöglicht den https-Betrieb für alle Seiten
	profile_text = GetSPilotProfileString("cgi","allow-https-everywhere");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","allow-https-everywhere","0");
	} else {
		profile_text2  = GetProjectProfileString("cgi","allow-https-everywhere");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","allow-https-everywhere",profile_text);
	}
	
	InitProfile("content","enable_jsfunct","on"); // on on_login off 

	//------------------------------------------------------------------------------------------
	// default Sprachen
	/*
	profile_text = GetSPilotProfileString("language","lang1");
	if (profile_text == "deutsch") {
		profile_text = "deutsch,de";
		WriteSPilotProfileString("language","lang1",profile_text);
	}
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("language","lang1","deutsch,de");
	} else {
		profile_text2 = GetProjectProfileString("language","lang1");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("language","lang1",profile_text);
	}


	profile_text = GetSPilotProfileString("language","lang2");
	if (profile_text == "english") {
		profile_text = "english,en";
		WriteSPilotProfileString("language","lang2",profile_text);
	}
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("language","lang2","english,en");
	} else {
		profile_text2 = GetProjectProfileString("language","lang2");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("language","lang2",profile_text);
	}

	profile_text = GetSPilotProfileString("language","lang3");
	if (profile_text == "francais") {
		profile_text = "francais,fr";
		WriteSPilotProfileString("language","lang3",profile_text);
	}
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("language","lang3","francais,fr");
	} else {
		profile_text2 = GetProjectProfileString("language","lang3");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("language","lang3",profile_text);
	}

	*/
	//------------------------------------------------------------------------------------------
	//zahlungssysteme
	//paysafecard
	profile_text = GetSPilotProfileString("paysafecard","merchantid");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paysafecard","merchantid","0");
	} else {
		profile_text2  = GetProjectProfileString("paysafecard","merchantid");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paysafecard","merchantid",profile_text);
	}
	profile_text = GetSPilotProfileString("paysafecard","config");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paysafecard","config","/etc/merchant.properties");
	} else {
		profile_text2  = GetProjectProfileString("paysafecard","config");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paysafecard","config",profile_text);
	}

	//iclear
	profile_text = GetSPilotProfileString("iclear","shopid");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("iclear","shopid","000000");
	} else {
		profile_text2  = GetProjectProfileString("iclear","shopid");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("iclear","shopid",profile_text);
	}

	//saferpay
	profile_text = GetSPilotProfileString("saferpay","accountid");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteProfileString("saferpay","accountid","000000");
	} else {
		profile_text2  = GetProjectProfileString("saferpay","accountid");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("saferpay","accountid",profile_text);
	}
	profile_text = GetSPilotProfileString("saferpay","description");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteProfileString("saferpay","description","Ihr Einkauf in unserem Online Shop");
	} else {
		profile_text2  = GetProjectProfileString("saferpay","description");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("saferpay","description",profile_text);
	}
	profile_text = GetSPilotProfileString("saferpay","autoclose");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteProfileString("saferpay","autoclose","-1");
	} else {
		profile_text2  = GetProjectProfileString("saferpay","autoclose");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("saferpay","autoclose","-1");
	}
	profile_text = GetSPilotProfileString("saferpay","styling");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteProfileString("saferpay","styling","");
	} else {
		profile_text2  = GetProjectProfileString("saferpay","styling");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("saferpay","styling","");
	}
	profile_text = GetSPilotProfileString("saferpay","ccname");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteProfileString("saferpay","ccname","");
	} else {
		profile_text2  = GetProjectProfileString("saferpay","ccname");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("saferpay","ccname","");
	}


	//easykonto
	profile_text = GetSPilotProfileString("easykonto","url");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteProfileString("easykonto","url","www.easykonto.de/services/kontocheck");
	} else {
		profile_text2  = GetProjectProfileString("easykonto","url");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("easykonto","url","www.easykonto.de/services/kontocheck");
	}
	profile_text = GetSPilotProfileString("easykonto","user");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteProfileString("easykonto","user","");
	} else {
		profile_text2  = GetProjectProfileString("easykonto","user");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("easykonto","user","");
	}
	profile_text = GetSPilotProfileString("easykonto","pass");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteProfileString("easykonto","pass","");
	} else {
		profile_text2  = GetProjectProfileString("easykonto","pass");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("easykonto","pass","");
	}

	//POSH
	profile_text = GetSPilotProfileString("posh","user");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteProfileString("posh","user","");
	} else {
		profile_text2  = GetProjectProfileString("posh","user");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("posh","user","");
	}
	profile_text = GetSPilotProfileString("posh","pass");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteProfileString("posh","pass","");
	} else {
		profile_text2  = GetProjectProfileString("posh","pass");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("posh","pass","");
	}
	profile_text = GetSPilotProfileString("posh","log_cardnumber");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteProfileString("posh","log_cardnumber","no");
	} else {
		profile_text2  = GetProjectProfileString("posh","log_cardnumber");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("posh","log_cardnumber","no");
	}

	//worldpay
	profile_text = GetSPilotProfileString("worldpay","instid");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("worldpay","instid","000000");
	} else {
		profile_text2  = GetProjectProfileString("worldpay","instid");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("worldpay","instid",profile_text);
	}
	profile_text = GetSPilotProfileString("worldpay","description");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("worldpay","description","Ihr Einkauf in unserem Online Shop");
	} else {
		profile_text2  = GetProjectProfileString("worldpay","description");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("worldpay","description",profile_text);
	}
	profile_text = GetSPilotProfileString("worldpay","posturl");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("worldpay","posturl","");
	} else {
		profile_text2  = GetProjectProfileString("worldpay","posturl");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("worldpay","posturl",profile_text);
	}
	profile_text = GetSPilotProfileString("worldpay","mode");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("worldpay","mode","100");
	} else {
		profile_text2  = GetProjectProfileString("worldpay","mode");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("worldpay","mode",profile_text);
	}

	//paypal
	profile_text = GetSPilotProfileString("paypal","business");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paypal","business","xmypapal\\@mysite.dom");
	} else {
		profile_text2  = GetProjectProfileString("paypal","business");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paypal","business",profile_text);
	}

	profile_text = GetSPilotProfileString("paypal","description");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paypal","description","Ihr Einkauf bei mysite.dom");
	} else {
		profile_text2  = GetProjectProfileString("paypal","description");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paypal","description",profile_text);
	}

	profile_text = GetSPilotProfileString("paypal","sandbox");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paypal","sandbox","off");
	} else {
		profile_text2  = GetProjectProfileString("paypal","sandbox");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paypal","sandbox",profile_text);
	}

	profile_text = GetSPilotProfileString("paypal","return_pgnr");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paypal","return_pgnr","0");
	} else {
		profile_text2  = GetProjectProfileString("paypal","return_pgnr");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paypal","return_pgnr",profile_text);
	}

	profile_text = GetSPilotProfileString("paypal","cancel_return_pgnr");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paypal","cancel_return_pgnr","0");
	} else {
		profile_text2  = GetProjectProfileString("paypal","cancel_return_pgnr");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paypal","cancel_return_pgnr",profile_text);
	}

	profile_text = GetSPilotProfileString("paypal","currency");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paypal","currency","EUR");
	} else {
		profile_text2  = GetProjectProfileString("paypal","currency");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paypal","currency",profile_text);
	}

	//Paypal Express
	InitProfile("paypal express","version","109.0");
	InitProfile("paypal express","user","");
	InitProfile("paypal express","pwd","");
	InitProfile("paypal express","signature","");
	InitProfile("paypal express","return_pgid","");
	InitProfile("paypal express","cancel_pgid","");
	InitProfile("paypal express","sandbox","on");
	InitProfile("paypal express","currency","EUR");

	
	//------------------------------------------------------------------------------------------
	//Content-Types für ESD
	profile_text = GetSPilotProfileString("content-type","ext1");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("content-type","ext1","application/x-msdos-program exe");
	} else {
		profile_text2  = GetProjectProfileString("content-type","ext1");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("content-type","ext1",profile_text);
	}

	profile_text = GetSPilotProfileString("content-type","ext2");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("content-type","ext2","application/zip zip");
	} else {
		profile_text2  = GetProjectProfileString("content-type","ext2");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("content-type","ext2",profile_text);
	}

	profile_text = GetSPilotProfileString("content-type","ext3");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("content-type","ext3","application/pdf pdf");
	} else {
		profile_text2  = GetProjectProfileString("content-type","ext3");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("content-type","ext3",profile_text);
	}

	profile_text = GetSPilotProfileString("content-type","ext4");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("content-type","ext4","application/mac-binhex40 hqx");
	} else {
		profile_text2  = GetProjectProfileString("content-type","ext4");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("content-type","ext4",profile_text);
	}

	profile_text = GetSPilotProfileString("content-type","ext5");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("content-type","ext5","application/octet-stream bin");
	} else {
		profile_text2  = GetProjectProfileString("content-type","ext5");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("content-type","ext5",profile_text);
	}

	profile_text = GetSPilotProfileString("content-type","ext6");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("content-type","ext6","application/x-msdos-program com");
	} else {
		profile_text2  = GetProjectProfileString("content-type","ext6");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("content-type","ext6",profile_text);
	}

	//sofortueberweisung
/*	profile_text = GetSPilotProfileString("sofortueberweisung","user_id");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("sofortueberweisung","user_id","0");
	} else {
		profile_text2  = GetProjectProfileString("sofortueberweisung","user_id");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("sofortueberweisung","user_id",profile_text);
	}

	profile_text = GetSPilotProfileString("sofortueberweisung","project_id");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("sofortueberweisung","project_id","0");
	} else {
		profile_text2  = GetProjectProfileString("sofortueberweisung","project_id");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("sofortueberweisung","project_id",profile_text);
	}

	profile_text = GetSPilotProfileString("sofortueberweisung","password");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("sofortueberweisung","password","0");
	} else {
		profile_text2  = GetProjectProfileString("sofortueberweisung","password");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("sofortueberweisung","password",profile_text);
	}
*/
	profile_text = GetSPilotProfileString("sofortueberweisung","reasontype");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("sofortueberweisung","reasontype","0");
	} else {
		profile_text2  = GetProjectProfileString("sofortueberweisung","reasontype");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("sofortueberweisung","reasontype",profile_text);
	}


	//paymorrow 
	profile_text = GetSPilotProfileString("paymorrow","merchantid");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","merchantid","haendlernr.");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","merchantid");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","merchantid",profile_text);
	}
	profile_text = GetSPilotProfileString("paymorrow","password");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","password","geheim");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","password");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","password",profile_text);
	}
	profile_text = GetSPilotProfileString("paymorrow","serverURL");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","serverURL","https://");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","serverURL");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","serverURL",profile_text);
	}
	profile_text = GetSPilotProfileString("paymorrow","path");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","path","");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","path");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","path",profile_text);
	}
	profile_text = GetSPilotProfileString("paymorrow","port");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","port","");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","port");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","port",profile_text);
	}

	profile_text = GetSPilotProfileString("paymorrow","stdcategory");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","stdcategory","MISC");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","stdcategory");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","stdcategory",profile_text);
	}
	profile_text = GetSPilotProfileString("paymorrow","varcategory");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","varcategory","");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","varcategory");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","varcategory",profile_text);
	}
	profile_text = GetSPilotProfileString("paymorrow","shipping");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","shipping","DHL STANDARD");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","shipping");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","shipping",profile_text);
	}

	profile_text = GetSPilotProfileString("paymorrow","shipping_time");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","shipping_time","3");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","shipping_time");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","shipping_time",profile_text);
	}

	profile_text = GetSPilotProfileString("paymorrow","successPage");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","successPage","");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","successPage");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","successPage",profile_text);
	}
	profile_text = GetSPilotProfileString("paymorrow","errorPage");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","errorPage","");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","errorPage");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","errorPage",profile_text);
	}
	profile_text = GetSPilotProfileString("paymorrow","PMChangePage");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","PMChangePage","");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","PMChangePage");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","PMChangePage",profile_text);
	}
	profile_text = GetSPilotProfileString("paymorrow","IFramePage");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("paymorrow","IFramePage","");
	} else {
		profile_text2  = GetProjectProfileString("paymorrow","IFramePage");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("paymorrow","IFramePage",profile_text);
	}
	//------------------------------------------------------------------------------------------
	//externer Datenbankserver
	profile_text = GetSPilotProfileString("database","external-server");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("database","external-server","");
	} else {
		profile_text2  = GetProjectProfileString("database","external-server");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("database","external-server",profile_text);
	}

	//------------------------------------------------------------------------------------------
	//Default Charset für DB
	profile_text = GetSPilotProfileString("database","default-charset");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("database","default-charset","DEFAULT CHARACTER SET=latin1");
	} else {
		profile_text2  = GetProjectProfileString("database","default-charset");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("database","default-charset",profile_text);
	}
	
	//------------------------------------------------------------------------------------------
	//max. Artikelanzahl in Suchergebnis, 0=unbegrenzt
	profile_text = GetSPilotProfileString("database","max-search-items");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("database","max-search-items","0");
	} else {
		profile_text2  = GetProjectProfileString("database","max-search-items");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("database","max-search-items",profile_text);
	}
	//------------------------------------------------------------------------------------------
	//max. Artikelanzahl in einer Seite, 0=unbegrenzt
	profile_text = GetSPilotProfileString("database","max-page-items");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("database","max-page-items","0");
	} else {
		profile_text2  = GetProjectProfileString("database","max-page-items");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("database","max-page-items",profile_text);
	}
	//------------------------------------------------------------------------------------------
	//max. Anzahl von Einträgen in der SHOPLOG-Tabelle
	profile_text = GetSPilotProfileString("database","max-shoplog-length");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("database","max-shoplog-length","50000");
	} else {
		profile_text2  = GetProjectProfileString("database","max-shoplog-length");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("database","max-shoplog-length",profile_text);
	}
	//------------------------------------------------------------------------------------------
	//multiuser share= (default,exclusive,multiuser)
	profile_text = GetSPilotProfileString("multiuser","share");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("multiuser","share","default");
	} else {
		profile_text2  = GetProjectProfileString("multiuser","share");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("multiuser","share",profile_text);
	}

	//------------------------------------------------------------------------------------------
	//Artikelnummer prefix für Gutschein
	profile_text = GetSPilotProfileString("voucher","prefix");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("voucher","prefix","_GS_");
	} else {
		profile_text2  = GetProjectProfileString("voucher","prefix");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("voucher","prefix",profile_text);
	}
	//Mindestbestellwert für Gutschein
	profile_text = GetSPilotProfileString("voucher","min-order-value");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("voucher","min-order-value","0");
	} else {
		profile_text2  = GetProjectProfileString("voucher","min-order-value");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("voucher","min-order-value",profile_text);
	}

	//------------------------------------------------------------------------------------------
	//Rabatte bei Versandkostengrenze berücksichtigen
	profile_text = GetSPilotProfileString("shipping","discount_calc");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("shipping","discount_calc","0");
	} else {
		profile_text2  = GetProjectProfileString("shipping","discount_calc");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("shipping","discount_calc",profile_text);
	}


	//------------------------------------------------------------------------------------------
	// Soll die Session über URL oder Cookie gehalten werden
	profile_text = GetSPilotProfileString("cgi","cookie_based_session");
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString("cgi","cookie_based_session","0");
	} else {
		profile_text2  = GetProjectProfileString("cgi","cookie_based_session");
		if (profile_text2.GetLength() == 0) WriteProjectProfileString("cgi","cookie_based_session",profile_text);
	}

	//------------------------------------------------------------------------------------------
	// Steuert, ob beim Einlesen die Zeitpunkte der Aufträge berücksichtigt werden sollen.
	// Im Normalfall werden nur neue Aufträge eingelesen.
	// Falls dieses Flag gesetzt wird, werden alle Aufträge eingelesen und gespeichert.
	// Auch, wenn 2 Aufträge "verkehrt herum" reinkommen (kann bei Abfragen eines externen Dienstes auftreten).
	InitProfile("cgi","disable_order_verification","0");

	// Aliase für Beschriftung
	InitProfile("aliases",DN_BESCHR,"Beschreibung");
	InitProfile("aliases",DN_ERGAENZ1,"Ergaenzung1");
	InitProfile("aliases",DN_ERGAENZ2,"Ergaenzung2");
	InitProfile("aliases",DN_ERGAENZ3,"Ergaenzung3");
	InitProfile("aliases",DN_ERGAENZ4,"Ergaenzung4");
	InitProfile("aliases",DN_ZUSATZT,"Zusatztext");
	InitProfile("aliases",DN_LISTE1,"Listbox1");
	InitProfile("aliases",DN_LISTE2,"Listbox2");
}

void Cpilotini::InitProfile(CString group,CString name, CString value) {
	CString profile_text = GetSPilotProfileString(group,name);
	if (!projectIsOpen) {
		if (profile_text.GetLength() == 0) WriteSPilotProfileString(group,name,value);
	} else {
		CString profile_text2  = GetProjectProfileString(group,name);
		if (profile_text2.GetLength() == 0) WriteProjectProfileString(group,name,value);
	}
}
