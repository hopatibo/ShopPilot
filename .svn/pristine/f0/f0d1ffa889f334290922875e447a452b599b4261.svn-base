#ifndef AFX_OrderProp_H__2884BB41_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_OrderProp_H__2884BB41_65E1_11D2_AF41_442B08C10000__INCLUDED_

// OrderProp.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// COrderProp
#include "resize.h"

class COrderMailPg;
class COrderUstPg;
class COrderStaffel;
class COrderZahlungskPg;
class COrderLieferzonePg;

class CFrame;
class CShop;
class CIstoolDoc;

class COrderProp : public CResizePropertySheet
{
	DECLARE_DYNAMIC(COrderProp)

// Konstruktion
public:
	COrderProp(CFrame *f, CIstoolDoc *d, UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	COrderProp(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	
// Attribute
public:
	COrderMailPg *m_pPage1;
	COrderUstPg *m_pPage4;
	COrderStaffel *m_pPage5;
	COrderZahlungskPg *m_pPage7;
	COrderLieferzonePg *m_pPage8;
	CString m_VorlagenVerz;
	CFrame *myf;
	CIstoolDoc *mydoc;

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COrderProp)
	public:
	virtual BOOL OnInitDialog();
	virtual int DoModal();
	//}}AFX_VIRTUAL

// Implementierung
public:
	virtual ~COrderProp();

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(COrderProp)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein und entfernt diese.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDestroy();
};
#endif
