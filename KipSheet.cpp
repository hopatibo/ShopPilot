// KundenSheet.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "KipSheet.h"
#include "CatObj.h"
#include "IstoolRVkip.h"
#include "IstoolDoc.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CKipSheet

IMPLEMENT_DYNAMIC(CKipSheet, CPropertySheetExt)



CKipSheet::CKipSheet(CKip *ko, CIstoolDoc *d, CWnd* pWndParent)
	 : CPropertySheetExt(IDS_PROPSHT_CAPTION1, pWndParent)
{
	m_pdoc=d;
	AddPage(&m_Page1);
	kip = ko;
	m_Page1.m_ps = this;

}


CKipSheet::~CKipSheet()
{
}


BEGIN_MESSAGE_MAP(CKipSheet, CPropertySheetExt)
	//{{AFX_MSG_MAP(CKipSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CKipSheet 

BOOL CKipSheet::OnInitDialog() 
{
	BOOL bResult = CPropertySheetExt::OnInitDialog();
	
	CTabCtrl * pTab = GetTabControl();
	pTab->ModifyStyle(TCS_MULTILINE, 0);
	
	return bResult;
}

BOOL CKipSheet::saveData() {
	BOOL retval;
	
	if (!kip) return FALSE;

	if (retval = GetActivePage()->UpdateData(TRUE))
	{
		BOOL foundi=FALSE;
		POSITION pos = pISTOOLDOC->myitems.GetHeadPosition();
		while(pos) {
			CItem* it = pISTOOLDOC->myitems.GetAt(pos);
			if ((CString)it->GetIdNr() == m_Page1.m_itemid) {
				foundi =  TRUE; break;
			}
			pISTOOLDOC->myitems.GetNext(pos);
		}
		if (!foundi) { //Varianten durchsuchen
			POSITION pos = pISTOOLDOC->mysubitems.GetHeadPosition();
			while(pos) {
				CSubItem* it = pISTOOLDOC->mysubitems.GetAt(pos);
				if ((CString)it->GetIdNr() == m_Page1.m_itemid) {
					foundi =  TRUE; break;
				}
				pISTOOLDOC->mysubitems.GetNext(pos);
			}
		}
		if (!foundi) {
			AfxMessageBox("Die eingegeben Artikelnummer ist nicht gültig!\n");
			return FALSE;
		}
		BOOL foundu=FALSE;
		pos = pISTOOLDOC->myuserlist.GetHeadPosition();
		while(pos) {
			CUserData* ud = pISTOOLDOC->myuserlist.GetAt(pos);
			if ((CString)ud->GetIdNr() == m_Page1.m_userid) {
				foundu =  TRUE; break;
			}
			pISTOOLDOC->myuserlist.GetNext(pos);
		}
		if (!foundu) {
			AfxMessageBox("Die eingegeben Kundennummer ist nicht gültig!\n");
			return FALSE;
		}
		kip->setIdNr(m_Page1.m_itemid);
		kip->setUserId(m_Page1.m_userid);
		kip->setPrice(m_Page1.m_preis);
		kip->setUserItem(m_Page1.m_useritem_int);


		kip->setStafm1(m_Page1.m_stafm1);
		kip->setStafm2(m_Page1.m_stafm2);
		kip->setStafm3(m_Page1.m_stafm3);
		kip->setStafm4(m_Page1.m_stafm4);
		kip->setStafp1(m_Page1.m_stafp1);
		kip->setStafp2(m_Page1.m_stafp2);
		kip->setStafp3(m_Page1.m_stafp3);
		kip->setStafp4(m_Page1.m_stafp4);

	}
	else {
		AfxMessageBox("Kundennummer oder Loginname ist nicht eindeutig !\n");
		retval = FALSE;
	}
	return retval;	
}


void CKipSheet::setData(BOOL update) {
	
	if (kip) {
		m_Page1.m_itemid = kip->GetIdNr();
		m_Page1.m_userid = kip->getUserId();
		m_Page1.m_preis= kip->GetPrice();
		m_Page1.m_useritem_int = kip->getUserItem();

		m_Page1.m_stafm1 = kip->getStafm1();
		m_Page1.m_stafm2 = kip->getStafm2();
		m_Page1.m_stafm3 = kip->getStafm3();
		m_Page1.m_stafm4 = kip->getStafm4();
		m_Page1.m_stafp1 = kip->getStafp1();
		m_Page1.m_stafp2 = kip->getStafp2();
		m_Page1.m_stafp3 = kip->getStafp3();
		m_Page1.m_stafp4 = kip->getStafp4();
	}
	if (update) {
		CPropertyPageExt *p = (CPropertyPageExt*) GetActivePage();
		if (kip) p->EnableDialog(TRUE);
		else p->EnableDialog(FALSE);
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
//void CKipSheet::Resize(CPropertyPage* sender, int iBorderLeft,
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


void CKipSheet::SetTitle(CString tit) {
	CIstoolRVKip* pView = (CIstoolRVKip*) pMFRAME->GetRightPaneView();
	pView->SetTitle(tit);	
};

//void CKipSheet::SetAllModified(BOOL bModified)
//{
//	AfxMessageBox("CKipSheet::SetAllModified");
//	/*m_Page1.m_bModified = bModified;
//	m_Page2.m_bModified = bModified;
//	m_Page3.m_bModified = bModified;
//	m_Page4.m_bModified = bModified;*/
//}
//
BOOL CKipSheet::IsModified()
{
	if (!kip) return FALSE; //falls kein user selektiert ist user=NULL
	else return CPropertySheetExt::IsModified();
}

void CKipSheet::SetKip(CKip *pKip)
{
	kip = pKip;
}


CKip* CKipSheet::getItem()
{
	return kip;
}
