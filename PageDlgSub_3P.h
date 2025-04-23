#if !defined(AFX_PAGEDLGSUB_3P_H__CDF66F82_5D3B_4072_B858_14FA63417BAC__INCLUDED_)
#define AFX_PAGEDLGSUB_3P_H__CDF66F82_5D3B_4072_B858_14FA63417BAC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PageDlgSub_wk.h : Header-Datei
//
#include "resize.h"
class CPage;
class CIstoolDoc;

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CPageDlgSub_wk 

class CPageDlgSub_3P : public CResizeDialog
{
// Konstruktion
public:
	CPageDlgSub_3P(CPage* p, CIstoolDoc* d, int subcatid = -1, int myID = IDD, CWnd* pParent = NULL);   // standard constructor
	
	CString m_VorlagenVerz;
	int myIDD;
	CIstoolDoc* mydoc;
	CPage* page;
	int m_iSubcatid;
	
	// Dialogfelddaten
	//{{AFX_DATA(CPageDlgSub_3P)
	enum { IDD = IDD_SEITESUB3 };
	CString	m_template;
	CString	m_template2;
	CString	m_template3;
	CString	m_idnr;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CPageDlgSub_3P)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CPageDlgSub_3P)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnVorlAusw();
	afx_msg void OnVorlAusw2();
	afx_msg void OnVorlAusw3();
	afx_msg void OnEditvorlage();
	afx_msg void OnEditvorlage2();
	afx_msg void OnEditvorlage3();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
protected:
	virtual void OnCancel();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_PAGEDLGSUB_3P_H__CDF66F82_5D3B_4072_B858_14FA63417BAC__INCLUDED_
