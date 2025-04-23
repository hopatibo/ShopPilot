// KundenSheet.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "KundenSheet.h"
#include "CatObj.h"
#include "IstoolRVKunden.h"
#include "IstoolDoc.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CKundenSheet

IMPLEMENT_DYNAMIC(CKundenSheet, CPropertySheetExt)



CKundenSheet::CKundenSheet(CUserData *u, CIstoolDoc *d, CWnd* pWndParent)
	 : CPropertySheetExt(IDS_PROPSHT_CAPTION1, pWndParent)
{
	m_pdoc=d;
	AddPage(&m_Page1);
	AddPage(&m_Page2);
	AddPage(&m_Page3);	
	AddPage(&m_Page4);
	user = u;
	m_Page3.m_pdoc =d;
	m_Page1.m_ps = this;
	m_Page2.m_ps = this;
	m_Page3.m_ps = this;
	m_Page4.m_ps = this;

}


CKundenSheet::~CKundenSheet()
{
}


BEGIN_MESSAGE_MAP(CKundenSheet, CPropertySheetExt)
	//{{AFX_MSG_MAP(CKundenSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CKundenSheet 

BOOL CKundenSheet::OnInitDialog() 
{
	BOOL bResult = CPropertySheetExt::OnInitDialog();
	
	CTabCtrl * pTab = GetTabControl();
	pTab->ModifyStyle(TCS_MULTILINE, 0);
	
	return bResult;
}

BOOL CKundenSheet::saveData() {
	BOOL retval;
	
	if (!user) return FALSE;

	if (retval = GetActivePage()->UpdateData(TRUE))
	{
		CString info;
		if (user->UIsUniqueLogin(m_Page3.m_login,info) 
			 && user->UIsUniqueUserId(m_Page3.m_kundennr,info))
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

//			user->SetSubcat(m_Page3.m_subcatid);

			user->SetSubcat(m_Page3.m_subcatids);

			CString t; t.Format("%d",m_Page3.m_haendlerid);
			user->SetCType(m_Page3.m_ctype);
			user->setHaendlerId(t);
			user->SetLogin(m_Page3.m_login);
			user->SetPasswd(m_Page3.m_password);
			user->setIdNr(m_Page3.m_kundennr);

			m_Page4.SaveData();
			m_pdoc->SetModifiedFlag();
		}
		else {
			AfxMessageBox("Kundennummer oder Loginname ist nicht eindeutig !\n" + info);
			retval = FALSE;
		}
	}
	return retval;	
}


void CKundenSheet::setData(BOOL update) {
	
	if (user) {
		m_Page1.m_anmerkung = user->Getanmerkung();
		m_Page1.m_anrede = user->Getanrede() ;
		m_Page1.m_email = user->Getemail() ;
		m_Page1.m_fax = user->Getfax() ;
		m_Page1.m_firma = user->Getfirma() ;
		m_Page1.m_land = user->GetLKZ() ;
		m_Page1.m_name = user->Getname() ;
		m_Page1.m_ort = user->Getort() ;
		m_Page1.m_plz = user->GetPLZ() ;
		m_Page1.m_strasse = user->Getstrasse() ;
		m_Page1.m_telefon = user->Gettel() ;
		m_Page1.m_vorname = user->Getvorname() ;

		m_Page2.m_generalrabatt= user->Getgeneralrabatt();
		m_Page2.m_preisfaktor = user->Getpreisfaktor();

		m_Page3.m_login    = user->GetLogin();
		m_Page3.m_password = user->GetPasswd();
		m_Page3.m_kundennr = user->GetIdNr();
//		m_Page3.m_subcatid = user->GetSubcat();

		m_Page3.m_subcatids.Copy(user->subcatids);

		m_Page3.m_haendlerid = atoi(user->GetHaendlerId());
		m_Page3.m_ctype = user->cttype;

		m_Page3.m_pdoc = m_pdoc;

		m_Page4.usr =user;
		m_Page4.m_pdoc = m_pdoc;
		m_Page4.SetInitialBuffer();
	}
	if (update) {
		CPropertyPageExt *p = (CPropertyPageExt*) GetActivePage();
		if (user) p->EnableDialog(TRUE);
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
//void CKundenSheet::Resize(CPropertyPage* sender, int iBorderLeft,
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


void CKundenSheet::SetTitle(CString tit) {
	CIstoolRVKunden* pView = (CIstoolRVKunden*) pMFRAME->GetRightPaneView();
	pView->SetTitle(tit);	
};

//void CKundenSheet::SetAllModified(BOOL bModified)
//{
//	AfxMessageBox("CKundenSheet::SetAllModified");
//	/*m_Page1.m_bModified = bModified;
//	m_Page2.m_bModified = bModified;
//	m_Page3.m_bModified = bModified;
//	m_Page4.m_bModified = bModified;*/
//}
//
BOOL CKundenSheet::IsModified()
{
	if (!user) return FALSE; //falls kein user selektiert ist user=NULL
	else return CPropertySheetExt::IsModified();
}

void CKundenSheet::SetUser(CUserData *pUser)
{
	//in CUserData markieren, dass der User editiert wird
	CUserData::isineditmode = pUser;
	user = pUser;
}
