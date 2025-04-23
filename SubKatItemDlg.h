#if !defined(AFX_SUBKATITEMDLG_H__B5D1F6E6_5EE3_11D4_8D97_004854639876__INCLUDED_)
#define AFX_SUBKATITEMDLG_H__B5D1F6E6_5EE3_11D4_8D97_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SubKatItemDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSubKatItemDlg 

class CSubKatItemDlg : public CDialog
{
// Konstruktion
public:
	CSubKatItemDlg(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CSubKatItemDlg)
	enum { IDD = IDD_SUBITEM };
	BOOL	m_nichtanzeigen;
	BOOL	m_orginalbenutzen;
	CString	m_preis;
	CString	m_stafp1;
	CString	m_stafp2;
	CString	m_stafp3;
	CString	m_stafp4;
	CString	m_stafm1;
	CString	m_stafm2;
	CString	m_stafm3;
	CString	m_stafm4;
	CString	m_bestellnr;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSubKatItemDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CSubKatItemDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_SUBKATITEMDLG_H__B5D1F6E6_5EE3_11D4_8D97_004854639876__INCLUDED_
