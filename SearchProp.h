#ifndef AFX_SearchPROP_H__2884BB41_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_SearchPROP_H__2884BB41_65E1_11D2_AF41_442B08C10000__INCLUDED_

// SearchProp.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// CSearchProp

class CSearchLayoutPg;
class CSearchOptionPg;
class CSearchSortPg;
class CSearchASNPg;
class CSearchToleranzPg;
class CFrame;
class CShop;

class CSearchProp : public CPropertySheet
{
	DECLARE_DYNAMIC(CSearchProp)

// Konstruktion
public:
	CSearchProp(CFrame *f, CShop *s, UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CSearchProp(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attribute
public:
	CSearchLayoutPg *m_pPage1;
	CSearchOptionPg	*m_pPage2;
	CSearchSortPg *m_pPage3;
	CSearchASNPg* m_pPageASN;
	CSearchToleranzPg* m_pPageTol;
	CString m_VorlagenVerz;
	CFrame *myf;
	CShop	*m_pShop;

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSearchProp)
	public:
	virtual BOOL OnInitDialog();
	virtual int DoModal();
	//}}AFX_VIRTUAL

// Implementierung
public:
	virtual ~CSearchProp();

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CSearchProp)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein und entfernt diese.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
#endif
