#if !defined(AFX_DLGMESSAGEEX_H__1AC1DA4E_89A9_4A4A_81E8_C008A7C55CA5__INCLUDED_)
#define AFX_DLGMESSAGEEX_H__1AC1DA4E_89A9_4A4A_81E8_C008A7C55CA5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgMessageEx.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CDlgMessageEx 

class CDlgMessageEx : public CDialog
{
// Konstruktion
public:
	CDlgMessageEx(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CDlgMessageEx)
	enum { IDD = IDD_MESSAGEBOX_EX };
	int		m_radio1;
	BOOL	m_check;
	//}}AFX_DATA

	CString m_titel;
	CString m_descr;
	CString m_text1;
	CString m_text2;
	CString m_text3;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CDlgMessageEx)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CDlgMessageEx)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_DLGMESSAGEEX_H__1AC1DA4E_89A9_4A4A_81E8_C008A7C55CA5__INCLUDED_
