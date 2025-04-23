#include "afxwin.h"
#if !defined(AFX_SENDMAILDLG_H__B2DA1FD6_4921_4DFC_81F4_D1AEDCE17E1C__INCLUDED_)
#define AFX_SENDMAILDLG_H__B2DA1FD6_4921_4DFC_81F4_D1AEDCE17E1C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SendMailDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSendMailDlg 
class CIstoolDoc;
class CSendMailDlg : public CDialog
{
// Konstruktion
public:
	CSendMailDlg(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CSendMailDlg)
	enum { IDD = IDD_SENDMAIL };
	int		m_anzahl_empf;
	CString m_template;
	CString	m_from;
	CString m_subject;
	BOOL    m_saveexit;

	//}}AFX_DATA

	CIstoolDoc* m_pdoc;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSendMailDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	CBitmap loesch;
	CBitmap zuord;

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CSendMailDlg)
	virtual void OnOK();
	afx_msg void OnVorlAusw();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:

	CString i_subject, i_template, i_from; // Schnittstelle

	CComboBox m_fromcombo;
	CComboBox m_subjectcombo;
	CComboBox m_templatecombo;

	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedAdd1();
	afx_msg void OnBnClickedAdd2();
	afx_msg void OnBnClickedAdd3();
	afx_msg void OnBnClickedDel1();
	afx_msg void OnBnClickedDel2();
	afx_msg void OnBnClickedDel3();
	afx_msg void OnBnClickedSaveexit();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_SENDMAILDLG_H__B2DA1FD6_4921_4DFC_81F4_D1AEDCE17E1C__INCLUDED_
