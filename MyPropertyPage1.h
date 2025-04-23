// MyPropertyPage1.h : Header-Datei
//

#ifndef __MYPROPERTYPAGE1_H__
#define __MYPROPERTYPAGE1_H__

/////////////////////////////////////////////////////////////////////////////
// CNewShopP1 Dialogfeld
#include "MyPropertySheet.h"
#include "ShopWizzard.h"
#include <direct.h>
#include <process.h>
#include "afxfontcombobox.h"
#include "afxcolorbutton.h"

class CNewShopP1 : public CPropertyPage
{
	DECLARE_DYNCREATE(CNewShopP1)

// Konstruktion
public:
	CNewShopP1(ShopWizzard* sw  = NULL, int IDCaption = 0);
	~CNewShopP1();

	int selected_layout;
	ShopWizzard *shopwizzard;
	CStyleTempl *SelectedStyle;

	CBitmap bitBOTH, bitLEFT, bitRIGHT, bitNONE;

// Dialogfelddaten
	//{{AFX_DATA(CNewShopP1)
	enum { IDD = IDD_NEWSHOP1 };
	CString	m_VorlagenVerz;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CNewShopP1)
	public:
	virtual BOOL OnSetActive();
	virtual LRESULT OnWizardNext();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CNewShopP1)
	afx_msg void OnDirbutton();
	virtual BOOL OnInitDialog();
	afx_msg void OnCheck1();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedRadio1();
	afx_msg void OnBnClickedRadio2();
	afx_msg void OnBnClickedRadio3();
	afx_msg void OnBnClickedRadio4();
	afx_msg void OnBnClickedBtnHinweise();
	afx_msg void OnBnClickedButton1();
};


/////////////////////////////////////////////////////////////////////////////
// CNewShopP2 Dialogfeld

void AFXAPI DDX_SERVER_CGIBIN(CDataExchange* pDX, int nIDC, CString &str);
void AFXAPI DDX_SERVER_KATALOGVERZ(CDataExchange* pDX, int nIDC, CString &str);

class CNewShopP2 : public CPropertyPage
{
	DECLARE_DYNCREATE(CNewShopP2)

// Konstruktion
public:
	CNewShopP2(ShopWizzard* sw  = NULL, int IDCaption = 0);
	~CNewShopP2();
	ShopWizzard *shopwizzard;

// Dialogfelddaten
	//{{AFX_DATA(CNewShopP2)
	enum { IDD = IDD_NEWSHOP2 };
	CString	m_server_cgibin;
	CString	m_server_katalogverz;
	CString	m_startseite;
	CString	m_webserver;
	CString	m_server_cgibin_alias;
	CString	m_serverkatalogverz_asym;
	//}}AFX_DATA

	int my_auto;
	int my_auto2;	

//	CMFCFontComboBox m_pfontcombo;

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CNewShopP2)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CNewShopP2)
	virtual BOOL OnInitDialog();
	afx_msg void OnErweitert();
	afx_msg void OnChangeServerKatSonder();
	afx_msg void OnErweitert2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

/*public:
	CMFCFontComboBox m_fontcombobox;
	CMFCColorButton m_color_button;*/
};


/////////////////////////////////////////////////////////////////////////////
// CNewShopP3 Dialogfeld

class CNewShopP3 : public CPropertyPage
{
	DECLARE_DYNCREATE(CNewShopP3)

// Konstruktion
public:
	CNewShopP3(ShopWizzard* sw  = NULL, int IDCaption = 0);
	~CNewShopP3();
	ShopWizzard *shopwizzard;


// Dialogfelddaten
	//{{AFX_DATA(CNewShopP3)
	enum { IDD = IDD_NEWSHOP3 };
	CString	m_server_cgibin;
	CString	m_server_cgibin_alias;
	CString	m_webserver;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CNewShopP3)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CNewShopP3)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


/////////////////////////////////////////////////////////////////////////////
// CNewShopP3b Dialogfeld

class CNewShopP3b : public CPropertyPage
{
	DECLARE_DYNCREATE(CNewShopP3b)

// Konstruktion
public:
	CNewShopP3b(ShopWizzard* sw  = NULL, int IDCaption = 0);
	~CNewShopP3b();
	ShopWizzard *shopwizzard;


// Dialogfelddaten
	//{{AFX_DATA(CNewShopP3b)
	enum { IDD = IDD_NEWSHOP3b};
	CString	m_secure_webserver;
	int	m_crypt_on;
	BOOL m_bMD5PWDOnline;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CNewShopP3b)
	public:
	virtual BOOL OnSetActive();
	protected:
	afx_msg void OnChange();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CNewShopP3b)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};




#endif // __MYPROPERTYPAGE1_H__
#pragma once


// CNewShopP5-Dialogfeld

class CNewShopP5 : public CPropertyPage
{
	DECLARE_DYNCREATE(CNewShopP5)

public:
	CNewShopP5(ShopWizzard* sw = NULL, int IDCaption = 0);
	~CNewShopP5();

// Dialogfelddaten
	//enum { IDD = IDD_NEWSHOP5 };

public:
	ShopWizzard *shopwizzard;


protected:
	//virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung


	//{{AFX_DATA(CPageDlg)
	enum { IDD = IDD_NEWSHOP5 };
	CString	m_description;
	CString	m_template;
	CString	m_idnr;
	//}}AFX_DATA
	DECLARE_MESSAGE_MAP()

	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CNewShopP5)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL
public:
	CString m_haendler_name;
	CString m_haendl_email;
	CString m_haendl_hp;
	CString m_haendl_betreff_bestell;
	CString m_haendl_betreff_best;
//	virtual BOOL OnWizardFinish();
	virtual LRESULT OnWizardNext();
	CString m_haendler_adresse;
	afx_msg void OnBnClickedButton1();
	CString m_haendler_logo;
};
#pragma once


// CNewShopP6-Dialogfeld

class CNewShopP6 : public CPropertyPage
{
	DECLARE_DYNCREATE(CNewShopP6)

public:
	CNewShopP6(ShopWizzard* sw  = NULL, int IDCaption = 0);
	~CNewShopP6();

// Dialogfelddaten
	//{{AFX_DATA(CPageDlg)
	enum { IDD = IDD_NEWSHOP6 };
	//}}AFX_DATA

public:
	ShopWizzard *shopwizzard;

	//{{AFX_VIRTUAL(CNewShopP5)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	public:
	virtual BOOL OnSetActive();
	//}}AFX_VIRTUAL

	DECLARE_MESSAGE_MAP()

	
//	virtual BOOL OnInitDialog();

	//Händlerdaten für Zusammenfassung
	CString m_sum_hname;
	CString m_sum_path;
	CString m_sum_hHP;
	CString m_sum_hEmail;
	CString m_sum_hBetr_Bestell;
	CString m_sum_hBetr_Bestaet;
	CString m_sum_srv_online;
	CString m_sum_srv_offline;
	CString m_sum_online_kat;
	CString m_sum_online_cgi;
	CString m_sum_online_secure;
	CString m_sum_offline_cgi;
	CString m_sum_online_katAsym;
	CString m_sum_firstpage_templ;
	CString m_sum_firstpage_descr;
	CString m_sum_online_httpAlias;
	CString m_sum_online_indexpage;
	CString m_sum_offline_httpAlias;
	CString m_sum_haendler_adresse;
	CString m_sum_haendler_logo;
};
