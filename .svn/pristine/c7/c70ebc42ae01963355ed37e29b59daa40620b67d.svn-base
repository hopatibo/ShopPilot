#ifndef AFX_DATENLADENDLG_H__A513A464_B82E_11D2_BE5F_8A6E9AC93F54__INCLUDED_
#define AFX_DATENLADENDLG_H__A513A464_B82E_11D2_BE5F_8A6E9AC93F54__INCLUDED_

// DatenLadenDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld DatenLadenDlg 

class DatenLadenDlg : public CDialog
{
// Konstruktion
public:
	DatenLadenDlg(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(DatenLadenDlg)
	enum { IDD = IDD_DATENLADEN };
	CButton	m_load_zwie;
	CButton	m_load_log;
	CButton	m_cp_and_load_zwie;
	CString	m_zeilen;
	//}}AFX_DATA

	CBitmap b_load_zwie;
	CBitmap b_load_log;
	CBitmap b_cp_and_load_zwie;
	int result;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(DatenLadenDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(DatenLadenDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnCpAndLoadZwie();
	afx_msg void OnLoadLog();
	afx_msg void OnLoadZwie();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CString m_logfile;
	CString m_logfiletemp;
	CString m_localfile;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_DATENLADENDLG_H__A513A464_B82E_11D2_BE5F_8A6E9AC93F54__INCLUDED_
