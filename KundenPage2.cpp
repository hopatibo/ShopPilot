// KundenPage2.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "KundenPage2.h"
#include "KundenSheet.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CKundenPage2 

IMPLEMENT_DYNCREATE(CKundenPage2, CPropertyPage)

CKundenPage2::CKundenPage2() : CPropertyPageExt(CKundenPage2::IDD)
{
	//{{AFX_DATA_INIT(CKundenPage2)
	m_preisfaktor = 1.0f;
	m_generalrabatt = 0.0f;
	//}}AFX_DATA_INIT
}

CKundenPage2::~CKundenPage2()
{
}

void CKundenPage2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CKundenPage2)
	DDX_Text(pDX, IDC_PREISFAKTOR, m_preisfaktor);
	DDV_MinMaxFloat(pDX, m_preisfaktor, 0.0f, 8.9999f);
	DDX_Text(pDX, IDC_GENERALRABATT, m_generalrabatt);
	DDV_MinMaxFloat(pDX, m_generalrabatt, 0.f, 90.f);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CKundenPage2, CPropertyPage)
	//{{AFX_MSG_MAP(CKundenPage2)
	ON_EN_CHANGE(IDC_PREISFAKTOR, OnChange)
	ON_EN_CHANGE(IDC_GENERALRABATT, OnChange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CKundenPage2 

void CKundenPage2::OnChange() 
{
	UpdateData();
	SetModified();
}


void CKundenPage2::EnableDialog(BOOL show) {
	 GetDlgItem(IDC_PREISFAKTOR)->EnableWindow(show);
	 GetDlgItem(IDC_GENERALRABATT)->EnableWindow(show);
}

BOOL CKundenPage2::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	
	if (m_ps->user)
		EnableDialog(TRUE);
	else 
		EnableDialog(FALSE);	
	return status;
}

void CKundenPage2::ResizeCtrls(int width,int height) {

}
