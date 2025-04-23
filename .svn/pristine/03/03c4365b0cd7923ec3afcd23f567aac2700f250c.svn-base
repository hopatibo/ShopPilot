// OptionPage1.h : Header-Datei
//

#ifndef __OptionPAGE1_H__
#define __OptionPAGE1_H__

class CIstoolDoc;

/////////////////////////////////////////////////////////////////////////////
// COptionPage1 Dialogfeld

class COptionPage1 : public CPropertyPage
{
	DECLARE_DYNCREATE(COptionPage1)

// Konstruktion
public:
	COptionPage1();
	~COptionPage1();
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(COptionPage1)
	enum { IDD = IDD_OPTION_PAGE1 };
	BOOL	m_lb_default_check;
	BOOL	m_catcss;
	//}}AFX_DATA

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(COptionPage1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionPage1)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	BOOL m_lb_fetext;
	int m_nItemsperpageDefault;
	CString m_strItemsperpageSelectable;
};


/////////////////////////////////////////////////////////////////////////////
// COptionPage2 Dialogfeld

class COptionPage2 : public CPropertyPage
{
	DECLARE_DYNCREATE(COptionPage2)

// Konstruktion
public:
	COptionPage2();
	~COptionPage2();
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(COptionPage2)
	enum { IDD = IDD_OPTION_PAGE2 };
	BOOL	m_auto_hide_check;
	BOOL    m_auto_active;
	//}}AFX_DATA

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(COptionPage2)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionPage2)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


class CIstoolDoc;

class COptionPage3 : public CPropertyPage
{
// Konstruktion
public:
	COptionPage3();   // Standardkonstruktor
	CIstoolDoc *m_pdoc;

	DECLARE_DYNCREATE(COptionPage3)

	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(COptionPage3)
	enum { IDD = IDD_OPTION_LIVEVIEW };
	CString	m_lv_haendler;
	BOOL	m_lv_index_datei;
	BOOL	m_lv_logoff;
	CString m_starturl;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COptionPage3)
	public:
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionPage3)
	virtual BOOL OnInitDialog();
	afx_msg void OnLvIndexDatei();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


class COptionPage4 : public CPropertyPage
{
	DECLARE_DYNCREATE(COptionPage4)

// Konstruktion
public:
	COptionPage4();
	~COptionPage4();

	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(COptionPage4)
	enum { IDD = IDD_OPTION_PAGE4 };
	BOOL m_auto_download;
	int m_auto_download_lines;
	BOOL m_exp_xml;
	CString m_exp_xml_dir;
	BOOL m_exp_csv;
	CString m_exp_csv_file;
	BOOL m_exp_newonly;
	//}}AFX_DATA

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(COptionPage4)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionPage4)
	afx_msg void OnXmlExpDirAusw();
	afx_msg void OnCsvFileAusw();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	BOOL m_exp_xmltoansi;
};


/////////////////////////////////////////////////////////////////////////////
// COptionPage5 Dialogfeld

#include "db.h"
#include "afxwin.h"

class COptionPage5 : public CPropertyPage
{
	DECLARE_DYNCREATE(COptionPage5)

// Konstruktion
public:
	COptionPage5();
	~COptionPage5();
	void OnOk();
	BOOL OpenDB();
	CIstoolDoc *m_pdoc;

	CDb m_Database;

/*	void WriteUser();*/
	BOOL ExistsTable(CString name);

// Dialogfelddaten
	//{{AFX_DATA(COptionPage5)
	enum { IDD = IDD_OPTION_PAGE5 };
	CString m_ConnectStr;
	int m_maxentries;
	BOOL m_usedatabase;
	
	//}}AFX_DATA

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(COptionPage2)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnInitDialog();
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionPage2)
	afx_msg void OnSelect();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	CString m_ignorebrowser;
	CString m_ignorehosts;
};


// COptionPage6 Dialogfeld

class COptionPage6 : public CPropertyPage
{
	DECLARE_DYNCREATE(COptionPage6)

// Konstruktion
public:
	COptionPage6();
	~COptionPage6();
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(COptionPage6)
	enum { IDD = IDD_OPTION_PAGE6 };
	//}}AFX_DATA
	
// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(COptionPage6)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionPage6)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	CIstoolDoc *m_pdoc;
	CString m_detail;
	CString m_artikel;
	CString m_verz;
	afx_msg void OnBnClickedEditvorlage();
	afx_msg void OnBnClickedVorlAusw2();
	afx_msg void OnBnClickedEditvorlage2();
	afx_msg void OnBnClickedVorlAusw();
	afx_msg void OnBnClickedEditvorlage3();
	afx_msg void OnBnClickedVorlAusw3();
};


// COptionPage7 Dialogfeld

class COptionPage7 : public CPropertyPage
{
	DECLARE_DYNCREATE(COptionPage7)

// Konstruktion
public:
	COptionPage7();
	~COptionPage7();
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(COptionPage7)
	enum { IDD = IDD_OPTION_PAGE7 };
	//}}AFX_DATA
	
// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(COptionPage7)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionPage7)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	CIstoolDoc *m_pdoc;
	BOOL m_inlinemessages;
};



class COptionPage8 : public CPropertyPage
{
	DECLARE_DYNCREATE(COptionPage8)

// Konstruktion
public:
	COptionPage8();
	~COptionPage8();
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(COptionPage8)
	enum { IDD = IDD_OPTION_PAGE8 };
	CString	m_logo;
	BOOL	m_zusatz_in_mail;
	BOOL	m_index_keywords;
	//}}AFX_DATA

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(COptionPage8)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionPage8)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


class COptionPage9 : public CPropertyPage
{
	DECLARE_DYNCREATE(COptionPage9)

// Konstruktion
public:
	COptionPage9();
	~COptionPage9();
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(COptionPage9)
	enum { IDD = IDD_OPTION_PAGE9 };
	CString	m_xhtml;
	//}}AFX_DATA

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(COptionPage9)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionPage9)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_htmlcombo;
	virtual BOOL OnInitDialog();
	CString m_docttypetext;
	afx_msg void OnCbnSelchangeHtml();
};


class COptionPage10 : public CPropertyPage
{
	DECLARE_DYNCREATE(COptionPage10)

// Konstruktion
public:
	COptionPage10();
	~COptionPage10();
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(COptionPage10)
	enum { IDD = IDD_OPTION_PAGE10 };
	BOOL m_bMD5PWDOnline;
	BOOL m_bMD5PWDAll;
	//}}AFX_DATA

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(COptionPage10)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionPage10)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	/*CComboBox m_htmlcombo;
	virtual BOOL OnInitDialog();
	CString m_docttypetext;
	afx_msg void OnCbnSelchangeHtml();*/
	afx_msg void OnBnClickedCheckMd5pwdAll();
};


class COptionPageBackups : public CPropertyPage
{
	DECLARE_DYNCREATE(COptionPageBackups)

// Konstruktion
public:
	COptionPageBackups();
	~COptionPageBackups();
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(COptionPageBackups)
	enum { IDD = IDD_OPTION_PAGE_BACKUPS };
	//}}AFX_DATA

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(COptionPageBackups)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionPageBackups)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	
	CString m_strBackupDir;
	int m_nBackupCount;
	afx_msg void OnBnClickedBtnSelectDir();
	afx_msg void OnBnClickedBtnOpenBackupdir();
};


#endif // __OptionPAGE1_H__




