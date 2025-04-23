#if !defined(AFX_SUBCATALOGNEUDLG_H__B1A94E59_5D56_11D4_8D95_004854639876__INCLUDED_)
#define AFX_SUBCATALOGNEUDLG_H__B1A94E59_5D56_11D4_8D95_004854639876__INCLUDED_
#include "afxwin.h"
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SubCatalogNeuDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSubCatalogNeuDlg 

class CIstoolDoc;
class CSubCatalog;

class CSubCatalogNeuDlg : public CDialog
{
// Konstruktion
public:
	CSubCatalogNeuDlg(CIstoolDoc *p, CSubCatalog *s, CString Titel, CWnd* pParent = NULL);   // Standardkonstruktor
	CString m_strSprache;
	CString lname[MAXLANG + 1];
	int act_lang; // aktuelle Sprache	
	CIstoolDoc *m_pdoc;
	CSubCatalog *m_pscat;
// Dialogfelddaten
	//{{AFX_DATA(CSubCatalogNeuDlg)
	enum { IDD = IDD_SUBCATALOG_NEU };
	CString	m_name;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSubCatalogNeuDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

	CString  m_titel;

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CSubCatalogNeuDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnCancelMode();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_sprache;
	BOOL m_auto_active_newitem;
	BOOL m_auto_hide_page;
	BOOL m_auto_active_newpage;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_SUBCATALOGNEUDLG_H__B1A94E59_5D56_11D4_8D95_004854639876__INCLUDED_
