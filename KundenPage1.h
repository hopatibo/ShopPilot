#if !defined(AFX_KUNDENPAGE1_H__69C491C0_EAB1_11D3_8D42_004854639876__INCLUDED_)
#define AFX_KUNDENPAGE1_H__69C491C0_EAB1_11D3_8D42_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// KundenPage1.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CKundenPage1 
#include "PropertyPageExt.h"

class CKundenSheet;

class CKundenPage1 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CKundenPage1)

// Konstruktion
public:
	CKundenPage1();
	~CKundenPage1();
	void ResizeCtrls(int width,int height);
	void EnableDialog(BOOL show);
// Dialogfelddaten
	//{{AFX_DATA(CKundenPage1)
	enum { IDD = IDD_KUNDEN };
	CString	m_anmerkung;
	CString	m_anrede;
	CString	m_email;
	CString	m_fax;
	CString	m_firma;
	CString	m_land;
	CString	m_name;
	CString	m_ort;
	CString	m_plz;
	CString	m_strasse;
	CString	m_telefon;
	CString	m_vorname;
	//}}AFX_DATA

	CKundenSheet* m_ps;
// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CKundenPage1)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CKundenPage1)
		afx_msg void OnChange();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_KUNDENPAGE1_H__69C491C0_EAB1_11D3_8D42_004854639876__INCLUDED_
