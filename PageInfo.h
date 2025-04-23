#if !defined(AFX_PageInfo_H__E56DE62C_0924_4E70_95B8_D756487F1698__INCLUDED_)
#define AFX_PageInfo_H__E56DE62C_0924_4E70_95B8_D756487F1698__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PageInfo.h : Header-Datei
//
#include "resize.h"

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CPageInfo 
class CPage;

class CPageInfo : public CResizeDialog
{
// Konstruktion
public:
	CPageInfo(CPage* p, CWnd* pParent = NULL);   // Standardkonstruktor

	CString m_VorlagenVerz;
	CPage* page;

// Dialogfelddaten
	//{{AFX_DATA(CPageInfo)
	enum { IDD = IDD_SEITEINFO };
	CString	m_description;
	CString	m_template;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CPageInfo)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CPageInfo)
	afx_msg void OnVorlAusw();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CString m_title;
	virtual BOOL OnInitDialog();
protected:
	virtual void OnCancel();
public:
	afx_msg void OnClose();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_PageInfo_H__E56DE62C_0924_4E70_95B8_D756487F1698__INCLUDED_
