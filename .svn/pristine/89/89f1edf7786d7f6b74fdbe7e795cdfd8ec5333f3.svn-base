#ifndef AFX_MessagePROP_H__2884BB41_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_MessagePROP_H__2884BB41_65E1_11D2_AF41_442B08C10000__INCLUDED_

// MessageProp.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// CMessageProp

class CMessageLayoutPg;
class CMessageOptionPg;
class CFrame;
class CShop;

class CMessageProp : public CPropertySheet
{
	DECLARE_DYNAMIC(CMessageProp)

// Konstruktion
public:
	CMessageProp(CFrame *f, CShop *s, UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CMessageProp(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attribute
public:
	CMessageLayoutPg *m_pPage1;
	CMessageOptionPg	*m_pPage2;
	CString m_VorlagenVerz;
	CFrame *myf;

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CMessageProp)
	public:
	virtual BOOL OnInitDialog();
	virtual int DoModal();
	//}}AFX_VIRTUAL

// Implementierung
public:
	virtual ~CMessageProp();

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CMessageProp)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein und entfernt diese.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
#endif
