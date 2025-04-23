// UserPageExt.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "SPAdmin.h"
#include "UserPageExt.h"

#include "Admin.h"
#include "AdmUser.h"
#include "UserSheet.h"
#include "HelpClass.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CUserPageExt 

IMPLEMENT_DYNCREATE(CUserPageExt, CPropertyPage)

CUserPageExt::CUserPageExt() : CPropertyPage(CUserPageExt::IDD)
{
	//{{AFX_DATA_INIT(CUserPageExt)
	//}}AFX_DATA_INIT
}

CUserPageExt::~CUserPageExt()
{
}

void CUserPageExt::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CUserPageExt)
	DDX_Check(pDX, IDC_CHK_AD, m_b_ad);
	DDX_Check(pDX, IDC_CHK_CM, m_b_cm);
	DDX_Check(pDX, IDC_CHK_OM, m_b_om);
	DDX_Check(pDX, IDC_CHK_GM, m_b_gm);
	DDX_Check(pDX, IDC_CHK_OP, m_b_op);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CUserPageExt, CPropertyPage)
	//{{AFX_MSG_MAP(CUserPageExt)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_CHK_AD, OnClickSomething)
	ON_BN_CLICKED(IDC_CHK_CM, OnClickSomething)
	ON_BN_CLICKED(IDC_CHK_OM, OnClickSomething)
	ON_BN_CLICKED(IDC_CHK_GM, OnClickSomething)
	ON_BN_CLICKED(IDC_CHK_OP, OnClickSomething)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CUserPageExt 

void CUserPageExt::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CPropertyPage::OnShowWindow(bShow, nStatus);
}

BOOL CUserPageExt::OnSetActive() 
{
	SetGroups();
	return CPropertyPage::OnSetActive();
}

void CUserPageExt::SetGroups()
{

	m_b_ad = FALSE;
	m_b_cm = FALSE;
	m_b_om = FALSE;
	m_b_gm = FALSE;
	m_b_op = FALSE;


	if ((groups &  CLASS_admin) > 0)           m_b_ad = TRUE;
	if ((groups &  CLASS_catalog_manager) > 0) m_b_cm = TRUE;
	if ((groups &  CLASS_order_manager) > 0)   m_b_om = TRUE;
	if ((groups &  CLASS_general_manager) > 0) m_b_gm = TRUE;
	if ((groups &  CLASS_soperator_user) > 0)  m_b_op = TRUE;

	UpdateData(FALSE);
}


BOOL CUserPageExt::OnKillActive() 
{
	GetGroups();
	return CPropertyPage::OnKillActive();
}

void CUserPageExt::GetGroups()
{
	UpdateData(TRUE);

	groups =		m_b_ad * CLASS_admin +
					m_b_cm * CLASS_catalog_manager +
					m_b_om * CLASS_order_manager +
					m_b_gm * CLASS_general_manager +
					m_b_op * CLASS_soperator_user;
}

void CUserPageExt::OnClickSomething() 
{
	GetGroups();
	m_pSheet->SetModified();	
}

BOOL CUserPageExt::PreTranslateMessage(MSG* pMsg) 
{
	if(m_tooltips)
		m_tooltips.RelayEvent(pMsg);	
	return CPropertyPage::PreTranslateMessage(pMsg);
}

BOOL CUserPageExt::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}
