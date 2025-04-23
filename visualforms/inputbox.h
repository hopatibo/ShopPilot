#if !defined(AFX_INPUTBOX_H__B79D82EB_FA89_4911_ACE7_85AB033A2242__INCLUDED_)
#define AFX_INPUTBOX_H__B79D82EB_FA89_4911_ACE7_85AB033A2242__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// inputbox.h : Header-Datei
//
#ifndef VF_VFINPUTBOX_H_GELADEN
#define VF_VFINPUTBOX_H_GELADEN

#include "../resource.h"
/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CInputBox 

class CVFInputBox : public CDialog
{
// Konstruktion
public:
	CVFInputBox(CWnd* pParent = NULL, CString Beschriftung = "");   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CInputBox)
	enum { IDD = IDD_DIALOGINPUTBOX };
	CString	m_Eingabe;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CInputBox)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CInputBox)
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
#endif
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_INPUTBOX_H__B79D82EB_FA89_4911_ACE7_85AB033A2242__INCLUDED_
