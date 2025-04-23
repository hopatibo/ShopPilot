// ItemPage1.h : Header-Datei
//

#ifndef __EinstAnwend_H__
#define __EinstAnwend_H__
#include "afxcmn.h"
#include "vpelistctrl.h"
#include "afxdisp.h"

class CItem;
class CIstoolDoc;

/////////////////////////////////////////////////////////////////////////////
// CEinstAnwend Dialogfeld

void AFXAPI DDX_Preisangabe(CDataExchange* pDX, int nIDC, CString &str);

class CEinstAnwend : public CPropertyPage
{
	DECLARE_DYNCREATE(CEinstAnwend)

// Konstruktion
public:
	CEinstAnwend();
	~CEinstAnwend();
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(CEinstAnwend)
	enum { IDD = IDD_EINST_ANWEND };
	CString	m_edit_gif;
	CString	m_edit_html;
	CString	m_edit_text;
	BOOL	m_vedit;
	//}}AFX_DATA

// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CEinstAnwend)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CEinstAnwend)
	afx_msg void OnBEditGif();
	afx_msg void OnBEditHtml();
	afx_msg void OnBEditText();
	virtual BOOL OnInitDialog();
	afx_msg void OnVedit();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CEinstSonst Dialogfeld

class CEinstSonst : public CPropertyPage
{
	DECLARE_DYNCREATE(CEinstSonst)

// Konstruktion
public:
	CEinstSonst();
	~CEinstSonst();
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(CEinstSonst)
	enum { IDD = IDD_EINST_SONST };
	BOOL	m_endungpl;
	BOOL	m_noliveview;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CEinstSonst)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CEinstSonst)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	DWORD m_ipstart;
	DWORD m_ipend;
	virtual BOOL OnInitDialog();
};

/////////////////////////////////////////////////////////////////////////////
// CEinstAliases Dialogfeld

class CEinstAliases : public CPropertyPage
{
	DECLARE_DYNCREATE(CEinstAliases)

// Konstruktion
public:
	CEinstAliases();
	~CEinstAliases();
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(CEinstAliases)
	enum { IDD = IDD_EINST_ALIASES };
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CEinstAliases)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CEinstAliases)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	void SaveData();
	CVpeListCtrl m_aliaslist;
	CString produktbeschreibung;
	CString ergaenzung1;
	CString ergaenzung2;
	CString ergaenzung3;
	CString ergaenzung4;
	CString zusatztext;
	CString listbox1;
	CString listbox2;
};

/////////////////////////////////////////////////////////////////////////////
// CEinstGutschein Dialogfeld

class CEinstGutschein : public CPropertyPage
{
	DECLARE_DYNCREATE(CEinstGutschein)

// Konstruktion
public:
	CEinstGutschein();
	~CEinstGutschein();
	void OnOk();

// Dialogfelddaten
	//{{AFX_DATA(CEinstGutschein)
	enum { IDD = IDD_EINST_GUTSCHEIN };
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert Überschreibungen virtueller Funktion
	//{{AFX_VIRTUAL(CEinstGutschein)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnKillActive();
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CEinstGutschein)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	void SaveData();
	CVpeListCtrl m_aliaslist;
	CString m_gutschein_prefix;
	COleCurrency m_gutschein_minwert;
};
#endif // __EinstAnwend_H__
