#ifndef AFX_ORDERDLG_H__C0AA1322_055B_11D2_AF40_444553540000__INCLUDED_
#define AFX_ORDERDLG_H__C0AA1322_055B_11D2_AF40_444553540000__INCLUDED_

// OrderDlg.h : Header-Datei
//
/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderDlg 

class COrderDlg : public CDialog
{
// Konstruktion
public:
	CString m_VorlagenVerz;
	CFrame* frame;
	COrderDlg(CFrame* f, int myID = IDD, CWnd* pParent = NULL);
	int myIDD;
// Dialogfelddaten
	//{{AFX_DATA(COrderDlg)
	enum { IDD = IDD_FRAME_ORDER };
	CString	m_custack;
	CString	m_emailmerchant;
	CString	m_merchack;
	CString	m_template;
	CString	m_emailmerreply;
	CString	m_betreff_kunde;
	CString	m_betreff_haendler;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COrderDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COrderDlg)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnVorlAusw();
	afx_msg void OnText1Ausw();
	afx_msg void OnText2Ausw();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_ORDERDLG_H__C0AA1322_055B_11D2_AF40_444553540000__INCLUDED_
