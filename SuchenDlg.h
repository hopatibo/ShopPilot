#include "afxwin.h"
#if !defined(AFX_SUCHENDLG_H__2FB303D7_7EE2_44AB_9169_DB9541D2BAD3__INCLUDED_)
#define AFX_SUCHENDLG_H__2FB303D7_7EE2_44AB_9169_DB9541D2BAD3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SuchenDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSuchenDlg 

#define ARTTYP_ALL         0
#define ARTTYP_MODIFIED    1
#define ARTTYP_NOTMODIFIED 2
#define ARTTYP_HIDDEN      3

#define KATTYP_HAUPT 0
#define KATTYP_SUB	 1
#define KATTYP_BEIDE 2

#define SUCHE_TEILWORT  0
#define SUCHE_EXACT     1 

class CSuchenDlg : public CDialog
{
// Konstruktion
public:
	CSuchenDlg(CWnd* pParent = NULL);   // Standardkonstruktor

	int		m_kattyp;
	int		m_arttyp;
	int     m_suche_typ;

	CString m_strBenutzerdef;

	BOOL m_bHideLinkItems;

// Dialogfelddaten
	//{{AFX_DATA(CSuchenDlg)
	enum { IDD = IDD_SUCHEN };
	CComboBox	m_artikeleigenschaft;
	CComboBox	m_katalog;
	double	m_bis;
	BOOL	m_detail;
	BOOL	m_descr;
	BOOL	m_ergaenz1;
	BOOL	m_ergaenz2;
	BOOL	m_itemid;
	BOOL	m_preisbis;
	BOOL	m_preisvon;
	CString	m_suchbegriff;
	double	m_von;
	BOOL	m_zusatz;
	BOOL	m_dateien;
	BOOL	m_ergaenz4;
	BOOL	m_ergaenz3;
	BOOL	m_grossklein;
	BOOL	m_varianten;
	BOOL	m_lists;
	//}}AFX_DATA

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSuchenDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CSuchenDlg)
	afx_msg void OnSuchbegriffSelect();
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeKatalog();
	virtual void OnOK();
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_ctrlBenutzerdef;
	CComboBox m_typsuche;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_SUCHENDLG_H__2FB303D7_7EE2_44AB_9169_DB9541D2BAD3__INCLUDED_
