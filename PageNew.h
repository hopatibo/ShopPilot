#ifndef AFX_PAGENEW_H__5EC00D02_DA02_11D2_BE5F_DE7A01349458__INCLUDED_
#define AFX_PAGENEW_H__5EC00D02_DA02_11D2_BE5F_DE7A01349458__INCLUDED_

// PageNew.h : Header-Datei
//
#pragma once
#include "resize.h"
/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CPageNew 
class CPage;

class CPageNew : public CResizeDialog
{
// Konstruktion
public:
	CPageNew(CPage* p,int myID, CWnd* pParent=NULL);
	CString m_VorlagenVerz;
	int myIDD;
	CPage* page;
	BOOL m_bCreateCatOnProdPage;
	BOOL m_bCreateCatOnProdPage_SetDefaultTemplForParent;

// Dialogfelddaten
	//{{AFX_DATA(CPageNew)
	enum { IDD = IDD_SEITENEU };
	CString	m_description;
	CString	m_picture;
	CString	m_template;
	CString	m_idnr;
	int		m_anordnung;
		// HINWEIS: Der Klassen-Assistent fügt hier Datenelemente ein
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CPageNew)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CPageNew)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnBildAusw();
	afx_msg void OnVorlAusw();
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	//afx_msg void OnCancelMode();
public:
	CString m_title;
protected:
	virtual void OnCancel();
public:
	afx_msg void OnClose();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_PAGENEW_H__5EC00D02_DA02_11D2_BE5F_DE7A01349458__INCLUDED_
