#ifndef AFX_SonderSeite5Prop_H__2884BB41_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_SonderSeite5Prop_H__2884BB41_65E1_11D2_AF41_442B08C10000__INCLUDED_

// SonderSeite5Prop.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// CSonderSeite5Prop

class CSonderSeite5LayoutPg;
class CSonderSeite4LayoutPg;
class CPage;
class CShop;

class CSonderSeite5Prop : public CPropertySheet
{
	DECLARE_DYNAMIC(CSonderSeite5Prop)

// Konstruktion
public:
	CSonderSeite5Prop(CPage *f, CShop *s, UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CSonderSeite5Prop(CPage *f, CShop *s, LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attribute
public:
	CSonderSeite5LayoutPg *m_pPage1;
	CString m_VorlagenVerz;
	CPage *myp;

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSonderSeite5Prop)
	public:
	virtual BOOL OnInitDialog();
	virtual int DoModal();
	//}}AFX_VIRTUAL

// Implementierung
public:
	virtual ~CSonderSeite5Prop();

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CSonderSeite5Prop)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein und entfernt diese.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

class CSonderSeite4Prop : public CPropertySheet
{
	DECLARE_DYNAMIC(CSonderSeite4Prop)

// Konstruktion
public:
	CSonderSeite4Prop(CPage *f, CShop *s, UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CSonderSeite4Prop(CPage *f, CShop *s, LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attribute
public:
	CSonderSeite4LayoutPg *m_pPage1;
	CString m_VorlagenVerz;
	CPage *myp;

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSonderSeite4Prop)
	public:
	virtual BOOL OnInitDialog();
	virtual int DoModal();
	//}}AFX_VIRTUAL

// Implementierung
public:
	virtual ~CSonderSeite4Prop();

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CSonderSeite4Prop)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein und entfernt diese.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
#endif
