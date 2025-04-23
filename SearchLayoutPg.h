#ifndef AFX_SearchLAYOUTPG_H__2884BB43_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_SearchLAYOUTPG_H__2884BB43_65E1_11D2_AF41_442B08C10000__INCLUDED_
#include "afxwin.h"

// SearchLayoutPg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSearchLayoutPg 
class CFrame;
class CShop;

class CSearchLayoutPg : public CPropertyPage
{
	DECLARE_DYNCREATE(CSearchLayoutPg)

// Konstruktion
public:
	CSearchLayoutPg(CFrame *myf = NULL, CShop *pShop = NULL);
	~CSearchLayoutPg();
	CString m_VorlagenVerz;
	CFrame* frame;
	CShop* m_pShop;

// Dialogfelddaten
	//{{AFX_DATA(CSearchLayoutPg)
	enum { IDD = IDD_SEARCHLAYOUT };
	CString	m_template;
	CString	m_notfound;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSearchLayoutPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CSearchLayoutPg)
	virtual BOOL OnInitDialog();
	afx_msg void OnVorlAusw();
	afx_msg void OnVorlAusw2();
	afx_msg void OnEditvorlage();
	afx_msg void OnEditvorlage2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	
};


class CSearchOptionPg : public CPropertyPage
{
	DECLARE_DYNCREATE(CSearchOptionPg)

// Konstruktion
public:
	CSearchOptionPg(CFrame *myf = NULL);
	~CSearchOptionPg();
	CFrame* frame;

// Dialogfelddaten
	//{{AFX_DATA(CSearchOptionPg)
	enum { IDD = IDD_SEARCHOPTION };
	BOOL	m_detail;
	BOOL	m_descr;
	BOOL	m_ergaenz1;
	BOOL	m_ergaenz2;
	BOOL	m_itemid;
	BOOL	m_zusatz;
	BOOL	m_ergaenz3;
	BOOL	m_ergaenz4;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSearchLayoutPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CSearchOptionPg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};






#endif
