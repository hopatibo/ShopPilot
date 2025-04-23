#if !defined(AFX_COPYFILESCONTINUE_H__798D5898_FF6D_4559_96A9_667B80442528__INCLUDED_)
#define AFX_COPYFILESCONTINUE_H__798D5898_FF6D_4559_96A9_667B80442528__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CopyFilesContinue.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CCopyFilesContinue 

class CCopyFilesContinue : public CDialog
{
// Konstruktion
public:
	CCopyFilesContinue(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CCopyFilesContinue)
	enum { IDD = IDD_COPYFILESCONTINUE };
	BOOL	m_nopics;
	BOOL	m_incrsave;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CCopyFilesContinue)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CCopyFilesContinue)
	virtual BOOL OnInitDialog();
	afx_msg void OnIncrsave();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	BOOL m_noerrmsg;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_COPYFILESCONTINUE_H__798D5898_FF6D_4559_96A9_667B80442528__INCLUDED_
