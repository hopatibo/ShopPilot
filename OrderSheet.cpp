// OrderSheet.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderSheet.h"
#include "propertypageext.h"
#include "IstoolRVOrder.h"
#include "mainfrm.h"
#include "orderiteminfo.h"
#include "IstoolDoc.h"
#include "statobj.h"

// COrderSheet

IMPLEMENT_DYNAMIC(COrderSheet, CPropertySheetExt)

COrderSheet::COrderSheet(COrderItem *order, CIstoolDoc *d, CWnd* pWndParent) 
	:CPropertySheetExt(IDS_PROPSHT_CAPTION1, pWndParent)
{
	m_pOrder = order;
	m_pDoc=d;

	AddPage(&m_PageStatus);
	AddPage(&m_PageBD);
	
	m_PageStatus.m_ps = this;
	m_PageBD.m_ps = this;
}

COrderSheet::~COrderSheet()
{
}


BEGIN_MESSAGE_MAP(COrderSheet, CPropertySheetExt)
END_MESSAGE_MAP()


// COrderSheet-Meldungshandler
BOOL COrderSheet::OnInitDialog() 
{
	BOOL bResult = CPropertySheetExt::OnInitDialog();
	
	CTabCtrl * pTab = GetTabControl();
	pTab->ModifyStyle(TCS_MULTILINE, 0);
	
	return bResult;
}

BOOL COrderSheet::saveData() {
	BOOL retval = TRUE;
	
	if (!m_pOrder) return FALSE;

	if (retval = GetActivePage()->UpdateData(TRUE))
	{
		/*if (CUserData::IsUniqueLogin(m_Page3.m_login) 
			 && CUserData::IsUniqueUserId(m_Page3.m_kundennr))
		{
			user->Setanmerkung(m_Page1.m_anmerkung);
			user->Setanrede(m_Page1.m_anrede);
			user->Setemail(m_Page1.m_email);
			user->Setfax(m_Page1.m_fax);
			user->Setfirma(m_Page1.m_firma);
			user->SetLKZ(m_Page1.m_land);
			user->Setname(m_Page1.m_name);
			user->Setort(m_Page1.m_ort);
			user->SetPLZ(m_Page1.m_plz);
			user->Setstrasse(m_Page1.m_strasse);
			user->Settel(m_Page1.m_telefon);
			user->Setvorname(m_Page1.m_vorname);

			user->Setgeneralrabatt(m_Page2.m_generalrabatt);
			user->Setpreisfaktor(m_Page2.m_preisfaktor);

			if (GetActivePage() == (CPropertyPage*) &m_Page3) m_Page3.SaveData();

			user->SetSubcat(m_Page3.m_subcatid);
			CString t; t.Format("%d",m_Page3.m_haendlerid);
			user->setHaendlerId(t);
			user->SetLogin(m_Page3.m_login);
			user->SetPasswd(m_Page3.m_password);
			user->setIdNr(m_Page3.m_kundennr);

			m_Page4.SaveData();
			m_pdoc->SetModifiedFlag();
		}
		else {
			//XXXAfxMessageBox("Kundennummer oder Loginname ist nicht eindeutig !");
			//XXXretval = FALSE;
		}*/
		int s = m_PageStatus.m_comboStatus.GetCurSel();
		m_pOrder->SetStatus(s+1);
		m_pOrder->SetShippingInfo(m_PageStatus.m_strTrackingcode);
		if (m_pOrder->GetOrderNr() != m_PageStatus.m_iOrdernr) {
			if (IDOK ==AfxMessageBox("Sie haben den Primärschlüssel (Bestell-Nr.) verändert\n\
dies erfordert die Neuanlage der Datenbank\n\
Wollen Sie die Änderungen trotzdem übernehmen ?",
					MB_OKCANCEL | MB_ICONEXCLAMATION | MB_DEFBUTTON2 )) {

				CStatObjList &sl = m_pDoc->mystats;

				POSITION p = sl.GetHeadPosition();
				if (!sl.IsEmpty()) { 
					p = sl.GetHead()->myorders.GetHeadPosition();
				} else p = 0;

				COrderItem *o;
				int i = 0;
				while (p) {
					o = sl.GetHead()->myorders.GetAt(p);
					if (o->GetOrderNr() == m_PageStatus.m_iOrdernr) 
					{
						CString mess = "";
						mess.Format("Auftragsnummer \"%d\" wird mehrfach benutzt!\nDoppelte Auftragsnummern können zu unerwünschten Ergebnissen führen.", m_PageStatus.m_iOrdernr);
						AfxMessageBox(mess, MB_OK | MB_ICONEXCLAMATION);
					}
					sl.GetHead()->myorders.GetNext(p);
				}  
					//COrderItem*  x = m_pdoc-->myitems.GetAt(p); 
					// doppelte Artikelnummern finden
					//if ( (m_Page1.m_idnr == x->GetIdNr()) && (x != item) &&
					//	!(x->GetLink() || item->GetLink())) {
					//	AfxMessageBox("Artikel-Nr \"" +  m_Page1.m_idnr + "\" wird mehrfach benutzt.\nDoppelte Artikel-Nr können zu unerwünschten Ergebnissen führen.",MB_OK | MB_ICONEXCLAMATION);
					//}
					//if (((CString) item->GetIdNr() == (CString) x->GetIdNr()) && (x != item) && x->GetLink()) {
					//	x->setIdNr(m_Page1.m_idnr); // neue IdNr bei Links setzen
					//}
					//m_pdoc->myitems.GetNext(p);
			}
			else return FALSE;
		}
		m_pOrder->SetOrderNr(m_PageStatus.m_iOrdernr);
		m_PageBD.SaveData();
	}
	return retval;	
}

void COrderSheet::EnableAllCtrls(BOOL bEnable) {
	CWnd* pwnd = NULL;

	if (pwnd = m_PageStatus.GetDlgItem(IDC_COMBO_STATUS)) pwnd->EnableWindow(bEnable); 
	if (pwnd = m_PageStatus.GetDlgItem(IDC_EDIT_TRACKINGCODE)) pwnd->EnableWindow(bEnable); 
	if (pwnd = m_PageStatus.m_pInfoWnd) pwnd->EnableWindow(bEnable); 
}

void COrderSheet::setData(BOOL update) {
	
	if (m_pOrder) {
		m_PageStatus.BuildComboBox();
		m_PageStatus.m_strTrackingcode = m_pOrder->trackingcode;
		m_PageStatus.m_iOrdernr = m_pOrder->GetOrderNr();
		if (m_PageStatus.m_pInfoWnd) {
			m_PageStatus.m_pInfoWnd->UpdateFormData(m_pOrder);
		}

		m_PageBD.order =m_pOrder;
		m_PageBD.m_pdoc = m_pDoc;
		m_PageBD.SetInitialBuffer();
	} else {
		m_PageStatus.BuildComboBox();
		m_PageStatus.m_strTrackingcode = "";
		m_PageStatus.m_iOrdernr = 0;
		if (m_PageStatus.m_pInfoWnd) {
			m_PageStatus.m_pInfoWnd->SetWindowText("");
		}
		m_PageBD.order = m_pOrder;
		m_PageBD.m_pdoc = m_pDoc;
		//m_PageBD.SetInitialBuffer();
	}
	m_pOrder ? EnableAllCtrls(TRUE) : EnableAllCtrls(FALSE);
	if (update) {
		CPropertyPageExt *p = (CPropertyPageExt*) GetActivePage();
		if (m_pOrder) p->EnableDialog(TRUE);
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
//void COrderSheet::Resize(CPropertyPage* sender, int iBorderLeft,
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
//	if (pPage) {
//		pPage->MoveWindow(&prect);
//
//	// Ctrls der aktiven Page anpassen
//		pPage->GetWindowRect(&prect);
//		pTab->ScreenToClient(&prect);
//		((CPropertyPageExt*) pPage)->ResizeCtrls(prect.Width());
//	}
//}


void COrderSheet::SetTitle(CString tit) {
	CIstoolRVOrder* pView = (CIstoolRVOrder*) pMFRAME->GetRightPaneView();
	pView->SetTitle(tit);	
};

void COrderSheet::SetAllModified(BOOL bModified)
{
	m_PageStatus.SetModified(bModified);
	m_PageBD.SetModified(bModified);
}

BOOL COrderSheet::IsModified()
{
	if (m_pOrder)
		return (m_PageStatus.IsModified() || m_PageBD.IsModified());
	else return FALSE; //falls kein user selektiert ist user=NULL*/
}

void COrderSheet::SetOrder(COrderItem *pOrder)
{
	//in CUserData markieren, dass der User editiert wird
	//XXXCUserData::isineditmode = pUser;
	m_pOrder = pOrder;
}
