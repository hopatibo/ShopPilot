// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions

#include <afxtempl.h>		// Templates
#include <afxcview.h>		// Views
#include <afxole.h>
#include <afxadv.h>			// Shared Files
#include <afxdisp.h>        // MFC OLE-Automatisierungsklassen
#include <afxinet.h>		// Internet

#ifndef _AFX_NO_DB_SUPPORT
#include <afxdb.h>			// MFC ODBC database classes
#endif // _AFX_NO_DB_SUPPORT

#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows 95 Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT
#include <afx.h>
#include <afxdlgs.h>
#include <afxdhtml.h>
#include "afxcontrolbars-modi.h"

// globale Zeichenkonstanten
extern CString CC_iboshop;
extern const CString CC_jsfunct;
extern const CString CC_ibocart;
extern const CString CC_ibouser;
extern const CString CC_ibodata;
extern const CString CC_ibolang;
extern const CString CC_mytexts;
extern const CString CC_ibossp;
extern const CString CC_ibosb;
extern const CString CC_ibopay;
extern const CString CC_iboesd;
extern const CString CC_ibosicom;
extern const CString CC_ibolib;
extern const CString CC_ibostatic;
extern const CString SEP;

extern CString VERSION;
extern CString V_DATUM;

// Neu seit: HTMLEditor
#ifndef _CDISPLAYDC_
#define _CDISPLAYDC_
class CDisplayIC : public CDC
{
public:
	CDisplayIC() { CreateIC(_T("DISPLAY"), NULL, NULL, NULL); }
};
#endif
// Ende neu

#define MAXLANG 14 // 15 Sprachen

#define pMFRAME ((CMainFrame*)AfxGetMainWnd())
#define DOCVER ((CIstoolApp*) AfxGetApp())->DocVersion
#define pISTOOLDOC (((CIstoolApp*) AfxGetApp())->GetDocument())
#define HAS_ACCESS_TO_CMD(a) CUtil::HasAccessToCmd(a)

#ifndef __EDataType__ 

// Sortiertypen
enum EDataType {dtNULL=0, dtINT=1, dtSTRING=2, dtDATETIME=3, dtDEC=4, dtDATE=5};

#define __EDataType__ 
#endif

#define IDIMPORT_DONE 3

#define MAXDELITEMOBJS 250000 // Max. Anzahl der glöschten Objekte

#define STRDBHINWEIS "\n\n\
Häufige Fehlermeldungen:\n\
Die Fehlermeldung: \"1 Parameter wurden erwartet, aber es wurden zu wenig Parameter übergeben.\"\n\
bedeutet, dass 1 Spaltenname verwendet wurde, der in der Abfrage oder Tabelle nicht existiert oder\n\
vom Datenbanktreiber fälschlicherweise als Schlüsselwort interpretiert wurde.\n\
Ursache: Die angegebnen Spalten sind in der Tabelle nicht vorhanden. Überprüfen Sie, ob alle zugeordneten\n\
Spalten wirklich in der Importtabelle vorhanden sind.\n\n\
Die Fehlermeldung: \"Es wurde versucht, hinter das Ende oder vor den Anfang der Daten zu gelangen.\"\n\
bedeutete, dass die Importtabelle nicht geöffnet werden konnte.\n\
Ursache: Die Tabelle existeiert nicht mehr, ist umbenannt oder Sie benutzen die falsche Datenbank.\n\
Überprüfen Sie ob die zugewiesene Importtabelle tatsächlich in der Datenbank vorhanden ist.\n"

//Steuer für Lieferzonen
#define LZ_STEUERFREI "steuerfrei"
#define LZ_USTID "UStID"
#define LZ_INLAND "Inland"

#define WINVER 0x0501  // soll auch bis Windows XP funktionieren

#if _MSC_VER > 1500
#define COMPILE_MULTIMON_STUBS
#endif