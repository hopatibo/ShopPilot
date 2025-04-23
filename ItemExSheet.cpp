// ItemExSheet.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "resource.h"
#include "ItemExSheet.h"
#include "CatObj.h"
#include "vpelistctrl.h"
#include "IStoolDoc.h"
#include "IstoolRVSubkat.h"


#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CItemExSheet

IMPLEMENT_DYNAMIC(CItemExSheet, CPropertySheetExt)

CItemExSheet::CItemExSheet(CIstoolDoc *d, CWnd* pWndParent)
	 : CPropertySheetExt(IDS_PROPSHT_CAPTION1, pWndParent)
{
	m_pdoc  =d;
	AddPage(&m_Page1);
	AddPage(&m_Page3);
	AddPage(&m_Page2);

	m_Page1.m_ps = this;
	m_Page2.m_ps = this;
	m_Page3.m_ps = this;

}

CItemExSheet::~CItemExSheet()
{
}


void CItemExSheet::SetItem(CItem *pItem)
{
	m_pitem = pItem;
}


BEGIN_MESSAGE_MAP(CItemExSheet, CPropertySheetExt)
	//{{AFX_MSG_MAP(CItemExSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein oder entfernt sie.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CItemExSheet -Behandlungsroutinen

BOOL CItemExSheet::OnInitDialog() 
{
	BOOL bResult = CPropertySheetExt::OnInitDialog();
	
	CTabCtrl * pTab = GetTabControl();
	
	if (pTab == NULL)
		return TRUE;	
	pTab->ModifyStyle(TCS_MULTILINE, 0);
	
	return bResult;
}

void CItemExSheet::saveData() {
	if (m_pitem) {
		// Nur bei Änderungen neu übertragen / Modified Flag setzen!
        if (m_Page1.IsModified() || m_Page2.IsModified() || m_Page3.IsModified()) m_pitem->SetModified();

		// geänderte Werte holen
		GetActivePage()->UpdateData(TRUE);
		m_pitem->itemexroot->Sethidden(!m_Page1.m_nichtanzeigen,m_pitem->GetIdNr(),m_pitem->GetPageRef());
		m_pitem->itemexroot->Setmodified(!m_Page1.m_orginalbenutzen);
//		m_pitem->itemexroot->modified = !m_Page1.m_orginalbenutzen; // Original benutzen?
		m_pitem->setStafm1Ex(m_Page1.m_stafm1);
		m_pitem->setStafm2Ex(m_Page1.m_stafm2);
		m_pitem->setStafm3Ex(m_Page1.m_stafm3);
		m_pitem->setStafm4Ex(m_Page1.m_stafm4);
		m_pitem->setStafp1Ex(m_Page1.m_stafp1);
		m_pitem->setStafp2Ex(m_Page1.m_stafp2);
		m_pitem->setStafp3Ex(m_Page1.m_stafp3);
		m_pitem->setStafp4Ex(m_Page1.m_stafp4);
		m_pitem->setPriceEx(m_Page1.m_preis);
		m_pitem->SetBestellNrEx(m_Page1.m_bestellnr);
		m_Page2.SaveData();
	}
}


void CItemExSheet::setData(BOOL update) {
	if (!m_pitem) 
	{
		m_Page2.m_bLoaded = FALSE;
		return;
	}

	if (!m_pdoc) return;
	GetActivePage()->UpdateData(TRUE);
	m_VorlagenVerz = m_pdoc->m_shop.m_Catalog;
	m_Page1.m_nichtanzeigen = !m_pitem->itemexroot->hidden;
	m_Page1.m_orginalbenutzen = !m_pitem->itemexroot->modified;
	m_Page1.m_stafm1 = m_pitem->getStafm1Ex();
	m_Page1.m_stafm2 = m_pitem->getStafm2Ex();
	m_Page1.m_stafm3 = m_pitem->getStafm3Ex();
	m_Page1.m_stafm4 = m_pitem->getStafm4Ex();
	m_Page1.m_stafp1 = m_pitem->getStafp1Ex();
	m_Page1.m_stafp2 = m_pitem->getStafp2Ex();
	m_Page1.m_stafp3 = m_pitem->getStafp3Ex();
	m_Page1.m_stafp4 = m_pitem->getStafp4Ex();
	m_Page1.m_preis =  m_pitem->GetPriceEx();
	m_Page1.m_bestellnr = m_pitem->GetBestellNrEx();
	m_Page1.item = m_pitem;
	m_Page3.item = m_pitem;
	m_Page2.item = m_pitem;
	m_Page2.SetInitialBuffer();

	if (update) {
		CPropertyPageExt *p = (CPropertyPageExt*) GetActivePage();
		//Refresh nur für sichtbare Seite
		p->EnableDialog(!m_pitem->GetLink());
		p->UpdateData(FALSE);
	}
	SetAllModified(false);
}

///////////////////////////////////////////////////////////////////////////////
////	Sheet und Pages an Grösse des Parent-Views anpassen
///////////////////////////////////////////////////////////////////////////////
//// Parameter:
////		sender				Wenn direkt von Page aufgerufen, die Page, sonst NULL
////		iBorderLeft			Linker Rand des Sheets (bzgl. CArtikelOptionenView)
////		...					...
///////////////////////////////////////////////////////////////////////////////
//void CItemExSheet::Resize(CPropertyPage* sender, int iBorderLeft,
//						int iBorderTop, int iBorderRight, int iBorderBottom)
//{
//
//	CRect parentrect;		// Rect von CArtikelOptionenView
//	((GetParent())->GetParent())->GetWindowRect(&parentrect);
//	
//	CRect prect;			// TabRect
//	CTabCtrl* pTab = GetTabControl();
//
//	CFormView* pView = (CFormView*) ((GetParent())->GetParent());
//	CWnd* pPlatzhalter = pView->GetDlgItem(IDC_PLATZHALTER);
//	if (!pPlatzhalter) return;
//	// In den Platzhalter kommt dieses Sheet
//
//
//	CPropertyPage* pPage;
//	
//	if (!sender) // GetActive liefert bei Umschaltung die alte Page 
//		pPage = GetActivePage();
//	else
//		pPage = sender;
//
//	// Max Grösse des Sheets festlegen
//	parentrect = CRect(	parentrect.left + iBorderLeft, 
//						parentrect.top + iBorderTop, 
//						parentrect.right - iBorderRight, 
//						parentrect.bottom - iBorderBottom);
//
//	prect = parentrect;
//	pView->ScreenToClient(&prect);
//	
//	// Erst den Paltzhalter (Image) maximieren
//	pPlatzhalter->MoveWindow(&prect);
//		
//	// Danach dieses Sheet
//	pPlatzhalter->GetWindowRect(&prect);
//	pPlatzhalter->ScreenToClient(&prect);
//	MoveWindow(&prect);
//
//	// TabControl maximieren
//	pTab->MoveWindow(&prect);
//	
//	// Aktive Page maximieren
//	pTab->GetWindowRect(&prect);
//	pTab->ScreenToClient(&prect);
//	prect = CRect(prect.left + 10, prect.top+30, prect.right - 10, prect.bottom - 10);
//	pPage->MoveWindow(&prect);
//
//	// Ctrls der aktiven Page anpassen
//	pPage->GetWindowRect(&prect);
//	pTab->ScreenToClient(&prect);
//	((CPropertyPageExt*) pPage)->ResizeCtrls(prect.Width());
//}


void CItemExSheet::SetTitle(CString tit) {
//	CArtikelOptionenView* pView = m_pdoc->m_pRightView->m_pArtikelView;
	CIstoolRVSubkat* pView = (CIstoolRVSubkat*)GetParent();
	pView->SetTitle(tit);	
};

//void CItemExSheet::SetAllModified(BOOL bModified)
//{
//	m_Page1.SetModified(bModified);
//	m_Page2.SetModified(bModified);
//	m_Page3.SetModified(bModified);
//}
//
BOOL CItemExSheet::IsModified()
{
	if (!m_pitem) return FALSE;
	else return CPropertySheetExt::IsModified();
}

