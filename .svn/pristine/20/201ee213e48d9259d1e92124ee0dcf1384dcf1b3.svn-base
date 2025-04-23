#ifndef AFX_MessageLAYOUTPG_H__2884BB43_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_MessageLAYOUTPG_H__2884BB43_65E1_11D2_AF41_442B08C10000__INCLUDED_

// MessageLayoutPg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CMessageLayoutPg 
class CFrame;

class CMessageLayoutPg : public CPropertyPage
{
	DECLARE_DYNCREATE(CMessageLayoutPg)

// Konstruktion
public:
	CMessageLayoutPg(CFrame *myf = NULL);
	~CMessageLayoutPg();
	CString m_VorlagenVerz;
	CFrame* frame;

// Dialogfelddaten
	//{{AFX_DATA(CMessageLayoutPg)
	enum { IDD = IDD_MESSAGELAYOUT };
	CString	m_template;
	CString	m_notfound;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CMessageLayoutPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CMessageLayoutPg)
	virtual BOOL OnInitDialog();
	afx_msg void OnVorlAusw();
	afx_msg void OnVorlAusw2();
	afx_msg void OnEditvorlage();
	afx_msg void OnEditvorlage2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


class CMessageOptionPg : public CPropertyPage
{
	DECLARE_DYNCREATE(CMessageOptionPg)

// Konstruktion
public:
	CMessageOptionPg(CFrame *myf = NULL);
	~CMessageOptionPg();
	CFrame* frame;

// Dialogfelddaten
	//{{AFX_DATA(CMessageOptionPg)
	enum { IDD = IDD_MESSAGEOPTION };
	BOOL	m_detail;
	BOOL	m_descr;
	BOOL	m_ergaenz1;
	BOOL	m_ergaenz2;
	BOOL	m_itemid;
	BOOL	m_zusatz;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CMessageLayoutPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CMessageOptionPg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};






#endif
