#ifndef AFX_CARTPROP_H__2884BB41_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_CARTPROP_H__2884BB41_65E1_11D2_AF41_442B08C10000__INCLUDED_

// CartProp.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// CCartProp

class CCartLayoutPg;
class CNaviLayoutPg;
class CCartShowWkPg;
class CNaviJSMenu;
class CNavJSMExt;

class CFrame;
class CShop;

class CCartProp : public CPropertySheet
{
	DECLARE_DYNAMIC(CCartProp)

// Konstruktion
public:
	CCartProp(CFrame *f, CShop *s, UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CCartProp(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attribute
public:
	CCartLayoutPg *m_pPage1;
	CNaviLayoutPg *m_pPage1b;

	CCartShowWkPg *m_pPage2;

	CNaviJSMenu   *m_pPage2b;
	CNavJSMExt   *m_pPage3b;

	CString m_VorlagenVerz;
	CFrame *myf;

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CCartProp)
	public:
	virtual BOOL OnInitDialog();
	virtual int DoModal();
	//}}AFX_VIRTUAL

// Implementierung
public:
	virtual ~CCartProp();

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CCartProp)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein und entfernt diese.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif
