#ifndef AFX_CARTLAYOUTPG_H__2884BB43_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_CARTLAYOUTPG_H__2884BB43_65E1_11D2_AF41_442B08C10000__INCLUDED_

// CartLayoutPg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CCartLayoutPg 
class CFrame;



class CCartLayoutPg : public CPropertyPage
{
	DECLARE_DYNCREATE(CCartLayoutPg)

// Konstruktion
public:
	CCartLayoutPg(CFrame *myf = NULL);
	~CCartLayoutPg();
	CString m_VorlagenVerz;
	CFrame* frame;

// Dialogfelddaten
	//{{AFX_DATA(CCartLayoutPg)
	enum { IDD = IDD_CARTLAYOUT };
	int		m_b_breite;
	int		m_b_hoehe;
	int		m_f_hoehe;
	BOOL	m_scroll;
	CString	m_template;
	BOOL	m_border;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CCartLayoutPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CCartLayoutPg)
	virtual BOOL OnInitDialog();
	afx_msg void OnVorlAusw();
	afx_msg void OnEditvorlage();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};



class CNaviLayoutPg : public CPropertyPage
{
	DECLARE_DYNCREATE(CNaviLayoutPg)

// Konstruktion
public:
	CNaviLayoutPg(CFrame *myf = NULL);
	~CNaviLayoutPg();
	CString m_VorlagenVerz;
	CFrame* frame;

// Dialogfelddaten
	//{{AFX_DATA(CNaviLayoutPg)
	enum { IDD = IDD_NAVILAYOUT };
	int		m_b_breite;
	int		m_b_hoehe;
	int		m_f_hoehe;
	BOOL	m_scroll;
	CString	m_template;
	BOOL	m_border;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CNaviLayoutPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CNaviLayoutPg)
	virtual BOOL OnInitDialog();
	afx_msg void OnVorlAusw();
	afx_msg void OnEditvorlage();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};



class CCartShowWkPg : public CPropertyPage
{
	DECLARE_DYNCREATE(CCartShowWkPg)

// Konstruktion
public:
	CCartShowWkPg(CFrame *myf = NULL);
	~CCartShowWkPg();
	CString m_VorlagenVerz;
	CFrame* frame;

// Dialogfelddaten
	//{{AFX_DATA(CCartShowWkPg)
	enum { IDD = IDD_CARTSHOWWK };
	CString	m_template;
	BOOL	m_keinwarenkorb;
	BOOL	m_positionenzaehlen;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CCartShowWkPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CCartShowWkPg)
	virtual BOOL OnInitDialog();
	afx_msg void OnVorlAusw();
	afx_msg void OnEditvorlage();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	int m_radio;
	BOOL m_reloadsperre_deaktiv;
};


class CNaviJSMenu : public CPropertyPage
{

	DECLARE_DYNCREATE(CNaviJSMenu)
	
// Konstruktion
public:
	CNaviJSMenu(CFrame *myf = NULL);   // Standardkonstruktor
	~CNaviJSMenu();
	CString m_VorlagenVerz;
	CFrame* frame;

// Dialogfelddaten
	//{{AFX_DATA(CNaviJSMenu)
	enum { IDD = IDD_NAVIJSMENU };
	BOOL	m_enablejsmenue;
	BOOL	m_enablepm;
	BOOL    m_jsmenueoben;
	int		m_f_hoehe;
	CString m_ecke;
	CString m_eckeplus;
	CString m_eckeminus;
	CString m_t;
	CString m_tplus;
	CString m_tminus;
	CString m_vertikal;
	CString m_platzhalter;
	BOOL	m_autoclose;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CNaviJSMenu)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CNaviJSMenu)
	virtual BOOL OnInitDialog();
	afx_msg void OnEditicon1();
	afx_msg void OnEditicon2();
	afx_msg void OnEditicon3();
	afx_msg void OnEditicon4();
	afx_msg void OnEditicon5();
	afx_msg void OnEditicon6();
	afx_msg void OnEditicon7();
	afx_msg void OnEditicon8();
	afx_msg void OnIconAusw1();
	afx_msg void OnIconAusw2();
	afx_msg void OnIconAusw3();
	afx_msg void OnIconAusw4();
	afx_msg void OnIconAusw5();
	afx_msg void OnIconAusw6();
	afx_msg void OnIconAusw7();
	afx_msg void OnIconAusw8();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

class CNavJSMExt : public CPropertyPage
{

	DECLARE_DYNCREATE(CNavJSMExt)
	
// Konstruktion
public:
	CNavJSMExt(CFrame *myf = NULL);   // Standardkonstruktor
	~CNavJSMExt();
	CString m_VorlagenVerz;
	CFrame* frame;

// Dialogfelddaten
	//{{AFX_DATA(CNavJSMExt)
	enum { IDD = IDD_NAVIJSMENU2 };
	CString	m_bgcol;
	CString	m_bgimg;
	CString	m_fgcol;
	CString	m_selbgcol;
	CString	m_selfgcol;
	CString	m_font;
	int		m_fontsize;
	CString	m_morestyles;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CNavJSMExt)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CNavJSMExt)
	virtual BOOL OnInitDialog();
	afx_msg void OnCbgcol();
	afx_msg void OnCfgcol();
	afx_msg void OnCselbgcol();
	afx_msg void OnCselfgcol();
	afx_msg void OnEditbgimg();
	afx_msg void OnImgAusw();
	afx_msg void OnEditvorlage();
	afx_msg void OnVorlAusw();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif
