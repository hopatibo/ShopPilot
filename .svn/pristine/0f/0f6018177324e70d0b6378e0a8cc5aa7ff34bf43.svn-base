// MyPropertySheet.h : Header-Datei
//
// Diese Klasse definiert ein benutzerdefiniertes modales Eigenschaftsblatt 
// CNewShop.
 
#ifndef __MYPROPERTYSHEET_H__
#define __MYPROPERTYSHEET_H__


/////////////////////////////////////////////////////////////////////////////
// CNewShop

class CNewShopP1;
class CNewShopP2;
class CNewShopP3;
class CNewShopP3b;
class CNewShopP5;
class CNewShopP6;
class ShopWizzard;

class CNewShop : public CPropertySheet
{
	DECLARE_DYNAMIC(CNewShop)

// Konstruktion
public:
	CNewShop(ShopWizzard* sw = NULL, CWnd* pWndParent = NULL);
	ShopWizzard* mysw;
// Attribute
public:
	CNewShopP1 *m_pPage1;
	CNewShopP2 *m_pPage2;
	CNewShopP3 *m_pPage3;
	CNewShopP3b *m_pPage3b;
	CNewShopP5 *m_pPage5;
	CNewShopP6 *m_pPage6;

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte Überschreibungen virtueller Funktionen
	//{{AFX_VIRTUAL(CNewShop)
	public:
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementierung
public:
	virtual ~CNewShop();

// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CNewShop)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein oder entfernt sie.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif	// __MYPROPERTYSHEET_H__
