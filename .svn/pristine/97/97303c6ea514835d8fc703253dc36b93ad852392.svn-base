#if !defined(AFX_DBOPTIONS_H__C995C440_137D_11D4_8D61_004854639876__INCLUDED_)
#define AFX_DBOPTIONS_H__C995C440_137D_11D4_8D61_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DbOptions.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CDbOptions 
class CIstoolDoc;

class CDbOptions : public CPropertyPage
{
// Konstruktion
public:
	CDbOptions();   // Standardkonstruktor
	void OnOk();

	int sel_dbvend;
	int sel_dbvend_loc;

	CIstoolDoc *pdoc;
	void DelCount();
// Dialogfelddaten
	//{{AFX_DATA(CDbOptions)
	enum { IDD = IDD_DATENBANK_OPTIONEN };
	CComboBox	m_dbvend_loc;
	CComboBox	m_dbvend;
	UINT	m_delcntloc;
	UINT	m_delcnt;
	BOOL	m_autoprefix;
	BOOL    m_bwegdaten_naendern;
	
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CDbOptions)
	public:
	virtual int DoModal();
	virtual BOOL OnKillActive() ;
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CDbOptions)
	virtual BOOL OnInitDialog();
	afx_msg void OnDodel();
	afx_msg void OnDodelloc();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedAutoprefix();
	void enablePrefixPreview(BOOL bEnable=TRUE);
};

class CDbOptions2 : public CPropertyPage
{
// Konstruktion
public:
	CDbOptions2();   // Standardkonstruktor
	void OnOk();

	CIstoolDoc *pdoc;

// Dialogfelddaten
	//{{AFX_DATA(CDbOptions)
	enum { IDD = IDD_DATENBANK_OPTIONEN4 };
	BOOL	m_e1lang;
	BOOL	m_e2lang;
	BOOL	m_e3lang;
	BOOL	m_e4lang;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CDbOptions)
	public:
	virtual int DoModal();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CDbOptions)
	virtual BOOL OnInitDialog();
public:
	virtual BOOL OnKillActive() ;

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	BOOL dra_orders;
	BOOL dra_user;
	BOOL dra_items;
	BOOL dra_pages;
	BOOL dra_lists;
	BOOL dra_address;
	BOOL dra_kip;
	BOOL m_online_daten_einlesen;
};


class CDbOptions3 : public CPropertyPage
{
// Konstruktion
public:
	CDbOptions3();   // Standardkonstruktor
	void OnOk();
	CIstoolDoc *pdoc;
	int selected;

// Dialogfelddaten
	//{{AFX_DATA(CDbOptions)
	enum { IDD = IDD_DATENBANK_OPTIONEN5 };
	CComboBox	m_verbose_ctrl;
	BOOL	m_protokoll;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CDbOptions3)
	public:
	virtual int DoModal();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CDbOptions3)
	virtual BOOL OnInitDialog();
public:
	virtual BOOL OnKillActive() ;

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};




#endif // AFX_DBOPTIONS_H__C995C440_137D_11D4_8D61_004854639876__INCLUDED_
