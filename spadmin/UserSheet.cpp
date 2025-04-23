// UserSheet.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "SPAdmin.h"
#include "UserSheet.h"

#include "UserPageMain.h"
#include "UserPageExt.h"
#include "SPAdminView.h"
#include "AdmUser.h"
#include "HelpClass.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CUserSheet

IMPLEMENT_DYNAMIC(CUserSheet, CPropertySheet)

CUserSheet::CUserSheet(LPCTSTR pszCaption, int mode, CAdmUser* pUser, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
	SetModified(false);

	AddPage(&m_PageMain);
	AddPage(&m_PageExt);

	m_pView = (CSPAdminView*) pParentWnd;

	m_PageMain.m_pSheet = this;
	m_PageExt.m_pSheet = this;

	m_iMode = mode;

	if (mode == PS_MODE_DUPLICATE) {
		m_pUser = new CAdmUser(pUser);
		m_pUser->user = "";
		m_pUser->password = "";
	} else if (mode == PS_MODE_NEW) {
		m_pUser = new CAdmUser();
	} else
		m_pUser = pUser;

	
}

CUserSheet::~CUserSheet()
{
}


BEGIN_MESSAGE_MAP(CUserSheet, CPropertySheet)
	//{{AFX_MSG_MAP(CUserSheet)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CUserSheet 



int CUserSheet::DoModal() 
{
	m_PageMain.m_Name = m_pUser->user;
	m_PageMain.m_Pass = m_pUser->password;
	m_PageMain.m_Email = m_pUser->email;

	m_PageExt.groups = m_pUser->groups; 

	int ok = CPropertySheet::DoModal();
	if (ok	== IDOK) {
		m_pUser->user = m_PageMain.m_Name;
		m_pUser->password = m_PageMain.m_Pass;
		m_pUser->email =  m_PageMain.m_Email;

		m_pUser->groups = m_PageExt.groups;
	}
	return ok;
}

void CUserSheet::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CPropertySheet::OnShowWindow(bShow, nStatus);

	// Übernehmen Btn löschen
	CWnd *pWnd = GetDlgItem(ID_APPLY_NOW);
	if (pWnd)
		if (IsWindow(pWnd->m_hWnd))
			pWnd->DestroyWindow();

	CWnd* pCancel = GetDlgItem(IDCANCEL);
	ASSERT(pCancel);
	CWnd* pOk = GetDlgItem(IDOK);
	ASSERT(pOk);

	// Ok und Abbrechen - Btns verschieben nach rechts
	CRect rok, rcancel, r;
	GetWindowRect(r);
	ScreenToClient(r);
	pCancel->GetWindowRect(rcancel);
	ScreenToClient(rcancel);
	rcancel = CRect(r.right - rcancel.Width() - 10,
					rcancel.top,
					r.right - 10,
					rcancel.bottom);
	rok = rcancel - CSize(10 + rcancel.Width(), 0);
	pCancel->MoveWindow(rcancel);
	pOk->MoveWindow(rok);
	
	// Tabs beschriften
	CTabCtrl *poTab = GetTabControl();

	TCITEM sTabValue;
	sTabValue.mask = TCIF_TEXT;
	sTabValue.pszText = "Allgemein";  // new title!
	poTab->SetItem(0, &sTabValue);		

	sTabValue.pszText = "Erweitert";  // new title!
	poTab->SetItem(1, &sTabValue);	

}

CAdmUser* CUserSheet::GetUser()
{
	return m_pUser;
}

void CUserSheet::SetModified(bool bModified)
{
	m_bModified = bModified;
}

bool CUserSheet::IsModified()
{
	return m_bModified;
}
