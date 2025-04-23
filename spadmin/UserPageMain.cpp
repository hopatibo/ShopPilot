// UserPageMain.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "SPAdmin.h"
#include "UserPageMain.h"
#include "UserSheet.h"
#include "SPAdminView.h"
#include "SPAdminDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CUserPageMain 

IMPLEMENT_DYNCREATE(CUserPageMain, CPropertyPage)

CUserPageMain::CUserPageMain() : CPropertyPage(CUserPageMain::IDD)
{
	//{{AFX_DATA_INIT(CUserPageMain)
	m_Email = _T("");
	m_Name = _T("");
	m_Pass = _T("");
	m_PassValidate = _T("");
	//}}AFX_DATA_INIT
}

CUserPageMain::~CUserPageMain()
{
}

void CUserPageMain::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CUserPageMain)
	DDX_Text(pDX, IDC_EDITEMAIL, m_Email);
	DDX_Text(pDX, IDC_EDITNAME, m_Name);
	DDX_Text(pDX, IDC_EDITPASS, m_Pass);
	DDX_Text(pDX, IDC_EDITPASS2, m_PassValidate);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CUserPageMain, CPropertyPage)
	//{{AFX_MSG_MAP(CUserPageMain)
	ON_WM_SHOWWINDOW()
	ON_EN_CHANGE(IDC_EDITEMAIL, OnChangeEditemail)
	ON_EN_CHANGE(IDC_EDITNAME, OnChangeEditname)
	ON_EN_CHANGE(IDC_EDITPASS, OnChangeEditpass)
	ON_EN_CHANGE(IDC_EDITPASS2, OnChangeEditpass2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CUserPageMain 

void CUserPageMain::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CPropertyPage::OnShowWindow(bShow, nStatus);
}

BOOL CUserPageMain::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	

	CAdmUser* pu = m_pSheet->m_pUser;
	m_Name = pu->user;
	m_Pass = pu->password;
	m_PassValidate = pu->password;

	m_Email = pu->email;

	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

BOOL CUserPageMain::OnApply() 
{
	if (CheckInput()) {
		SaveData();
		return CPropertyPage::OnApply();
	} else 
		return FALSE;
}

bool CUserPageMain::CheckInput()
{
	bool ret = true;
	UpdateData();
	
	if (m_Name.IsEmpty()) {
		AfxMessageBox("Fehlende Eingabe: Name");
		ret = false;
	}
	if (m_Pass.Compare(m_PassValidate) != 0) {
		AfxMessageBox("Fehler: Passwörter stimmen nicht überein");
		ret = false;
	}
	if (m_pSheet->m_iMode == PS_MODE_NEW &&
		m_pSheet->m_pView->GetDocument()->m_UserList.FindUserByName(m_Name)) {
		AfxMessageBox("Fehler: Benutzer existiert schon");
		ret = false;
	}

	return ret;
}

BOOL CUserPageMain::OnKillActive() 
{
	SaveData();

	return CPropertyPage::OnKillActive();
}

void CUserPageMain::SaveData()
{
	CAdmUser* pu = m_pSheet->m_pUser;
	ASSERT(pu);

	pu->user		= m_Name;
	pu->password	= m_Pass;
	pu->email		= m_Email;
}

void CUserPageMain::OnChangeEditemail() 
{
	m_pSheet->SetModified();
}

void CUserPageMain::OnChangeEditname() 
{
	m_pSheet->SetModified();
}

void CUserPageMain::OnChangeEditpass() 
{
	m_pSheet->SetModified();
}



void CUserPageMain::OnChangeEditpass2() 
{
	m_pSheet->SetModified();
}
