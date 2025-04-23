#if !defined(AFX_ORDERZKDLG_H__0B548452_219C_11D4_8D6A_004854639876__INCLUDED_)
#define AFX_ORDERZKDLG_H__0B548452_219C_11D4_8D6A_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OrderZKDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderZKDlg 

class COrderZKDlg : public CDialog
{
// Konstruktion
public:
	COrderZKDlg(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(COrderZKDlg)
	enum { IDD = IDD_ORDER_ZK_DLG };
	COleCurrency	m_kabsolut;
	double	m_kprozentual;
	CString	m_ktext;
	CString	m_template;
	CString	m_mailvorlage;
	int		m_zszuordnung;
	COleCurrency	m_kabsbis;
	//}}AFX_DATA

	CString m_VorlagenVerz;
	int m_anzahlparameter;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COrderZKDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COrderZKDlg)
	afx_msg void OnVorlage();
	afx_msg void OnVorlage2();
	virtual void OnOK();
	afx_msg void OnEdit();
	afx_msg void OnEdit4();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CString m_zakommentar;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ORDERZKDLG_H__0B548452_219C_11D4_8D6A_004854639876__INCLUDED_
