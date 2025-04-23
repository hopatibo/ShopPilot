#include "afxwin.h"
#if !defined(AFX_PAGEDLGSUB_H__CDF66F82_5D3B_4072_B858_14FA63417BAC__INCLUDED_)
#define AFX_PAGEDLGSUB_H__CDF66F82_5D3B_4072_B858_14FA63417BAC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PageDlgSub.h : Header-Datei
//

class CPage;
class CIstoolDoc;

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CPageDlgSub 

class CPageDlgSub : public CPropertyPage
{
// Konstruktion
public:
	CPageDlgSub(CPage* p, CIstoolDoc* d, int subcatid = -1, int myID = IDD, CWnd* pParent = NULL);   // standard constructor
	
	CString m_VorlagenVerz;
	int myIDD;
	CIstoolDoc* mydoc;
	CPage* page;
	int m_iSubcatid;
	
	// Dialogfelddaten
	//{{AFX_DATA(CPageDlgSub)
	enum { IDD = IDD_SEITESUB };
	CString	m_template;
	CString	m_idnr;
	CString	m_descr;
	CString	m_title;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CPageDlgSub)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CPageDlgSub)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnVorlAusw();
	afx_msg void OnEditvorlage();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_PAGEDLGSUB_H__CDF66F82_5D3B_4072_B858_14FA63417BAC__INCLUDED_
