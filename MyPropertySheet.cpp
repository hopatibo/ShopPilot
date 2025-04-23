// MyPropertySheet.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "resource.h"
#include "MyPropertyPage1.h"
#include "MyPropertySheet.h"


#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNewShop

IMPLEMENT_DYNAMIC(CNewShop, CPropertySheet)

CNewShop::CNewShop(ShopWizzard* sw, CWnd* pWndParent)
	 : CPropertySheet(IDS_PROPSHT_CAPTION, pWndParent)
{
	mysw = sw;
	if (sw == NULL) {
		m_pPage2 = new CNewShopP2(sw,IDS_CAPT_P2);
		m_pPage3 = new CNewShopP3(sw,IDS_CAPT_P3);
		m_pPage3b = new CNewShopP3b(sw,IDS_CAPT_P3b);
		AddPage(m_pPage2);
		AddPage(m_pPage3);
		AddPage(m_pPage3b);
	} else {
		m_pPage1 = new CNewShopP1(sw);
		m_pPage2 = new CNewShopP2(sw);
		m_pPage3 = new CNewShopP3(sw);
		m_pPage3b = new CNewShopP3b(sw);
		m_pPage5 = new CNewShopP5(sw);//cru: Neue Wizzard-Seite, Händlerdaten festlegen
		m_pPage6 = new CNewShopP6(sw);//cru: Neue Wizzard-Seite, Zusammenfassung der Einstellungen
		AddPage(m_pPage1);
		AddPage(m_pPage2);
		AddPage(m_pPage3);
		AddPage(m_pPage3b);
		AddPage(m_pPage5); //cru: Neue Wizzard-Seite, Händlerdaten festlegen
		AddPage(m_pPage6); //cru: Neue Wizzard-Seite, Zusammenfassung der Einstellungen
		SetWizardMode();
	}
}

CNewShop::~CNewShop()
{
}


BEGIN_MESSAGE_MAP(CNewShop, CPropertySheet)
	//{{AFX_MSG_MAP(CNewShop)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein oder entfernt sie.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CNewShop -Behandlungsroutinen



BOOL CNewShop::OnInitDialog() 
{
	BOOL bResult = CPropertySheet::OnInitDialog();
	
	if (!mysw) 
		SetTitle("Web-Einstellungen");
		
	return bResult;
}
