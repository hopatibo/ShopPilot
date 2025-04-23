#ifndef AFX_FtpOption1_H__E26B0C22_31DF_11D2_AF41_444553540000__INCLUDED_
#define AFX_FtpOption1_H__E26B0C22_31DF_11D2_AF41_444553540000__INCLUDED_

// FtpOption1.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CFtpOption1 

class CFtpOption1 : public CPropertyPage
{
// Konstruktion
public:
	CFtpOption1();   // Standardkonstruktor
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(CFtpOption1)
	enum { IDD = IDD_OPTIONEN };
	CComboBox	m_autoerstellen;
	int		m_destin;
	CString	m_ftpserver;
	CString	m_ftpwwwroot;
	CString	m_localweb;
	CString	m_password;
	CString	m_username;
	BOOL	m_passive;
	BOOL	m_usesftp;
	//}}AFX_DATA

    int m_afe;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CFtpOption1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CFtpOption1)
	afx_msg void OnTestftp();
	afx_msg void OnDestin();
	virtual BOOL OnInitDialog();
	afx_msg void OnRadio2();
	afx_msg void OnKillfocusLocalweb2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//-----------------------------------------------------------------
class CFtpOption2 : public CPropertyPage
{
// Konstruktion
public:
	CFtpOption2();   // Standardkonstruktor
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(CFtpOption2)
	enum { IDD = IDD_OPTIONEN2 };
	BOOL	m_incr_save;
	BOOL	m_nopics;
	BOOL	m_noerrmsg;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CFtpOption1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CFtpOption2)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	BOOL m_bNoMD5;
	UINT m_nNoMD5Size;
	afx_msg void OnBnClickedCheckNomd5();
	virtual BOOL OnInitDialog();
};


//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_FtpOption1_H__E26B0C22_31DF_11D2_AF41_444553540000__INCLUDED_
