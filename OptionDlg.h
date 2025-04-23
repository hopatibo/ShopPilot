#ifndef AFX_OPTIONDLG_H__E26B0C22_31DF_11D2_AF41_444553540000__INCLUDED_
#define AFX_OPTIONDLG_H__E26B0C22_31DF_11D2_AF41_444553540000__INCLUDED_

// OptionDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COptionDlg 

class COptionDlg : public CDialog
{
// Konstruktion
public:
	COptionDlg(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(COptionDlg)
	enum { IDD = IDD_OPTIONEN };
	int		m_destin;
	CString	m_ftpserver;
	CString	m_ftpwwwroot;
	CString	m_localweb;
	CString	m_password;
	CString	m_username;
	BOOL	m_incr_save;
	BOOL	m_passive;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COptionDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionDlg)
	afx_msg void OnTestftp();
	afx_msg void OnDestin();
	virtual BOOL OnInitDialog();
	afx_msg void OnRadio2();
	afx_msg void OnKillfocusLocalweb2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_OPTIONDLG_H__E26B0C22_31DF_11D2_AF41_444553540000__INCLUDED_
