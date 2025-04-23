// KipPage1.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "KipPage1.h"
#include "KipSheet.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CKipPage1 

IMPLEMENT_DYNCREATE(CKipPage1, CPropertyPage)

CKipPage1::CKipPage1() : CPropertyPageExt(CKipPage1::IDD)
{
	//{{AFX_DATA_INIT(CKipPage1)
	//}}AFX_DATA_INIT
}

CKipPage1::~CKipPage1()
{
}

void CKipPage1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CKipPage1)
	//	DDX_Text(pDX, IDC_VORNAME, m_vorname);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_ITEMID, m_itemid);
	DDX_Text(pDX, IDC_KUNDENNR, m_userid);
	DDX_Text(pDX, IDC_PREIS, m_preis);
	DDX_Check(pDX, IDC_USERITEM, m_useritem_int);
	DDX_Text(pDX, IDC_EDIT1, m_stafm1);
	DDX_Text(pDX, IDC_EDIT2, m_stafm2);
	DDX_Text(pDX, IDC_EDIT5, m_stafm3);
	DDX_Text(pDX, IDC_EDIT6, m_stafm4);
	DDX_Text(pDX, IDC_STAFP1, m_stafp1);
	DDX_Text(pDX, IDC_STAFP2, m_stafp2);
	DDX_Text(pDX, IDC_STAFP3, m_stafp3);
	DDX_Text(pDX, IDC_STAFP4, m_stafp4);
}


BEGIN_MESSAGE_MAP(CKipPage1, CPropertyPage)
	//{{AFX_MSG_MAP(CKipPage1)
	ON_EN_CHANGE(IDC_ITEMID, OnChange)
	ON_EN_CHANGE(IDC_KUNDENNR, OnChange)
	ON_EN_CHANGE(IDC_PREIS, OnChange)
	ON_EN_CHANGE(IDC_USERITEM, OnChange)
	ON_EN_SETFOCUS(IDC_KUNDENNR, OnSetfocusKundenNr)
	ON_EN_SETFOCUS(IDC_ITEMID, OnSetfocusItemid)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CKipPage1 

void CKipPage1::ResizeCtrls(int width,int height)
{
	CRect pr;

	CWnd* d1 = GetDlgItem(IDC_ITEMID);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_KUNDENNR);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_PREIS);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_USERITEM);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_STATICBOX);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);


}

BOOL CKipPage1::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	
	if (m_ps->kip)
		EnableDialog(TRUE);
	else 
		EnableDialog(FALSE);	
	return status;
}

void CKipPage1::OnChange() 
{
	UpdateData();
	SetModified();
}


void CKipPage1::EnableDialog(BOOL show) {
	GetDlgItem(IDC_ITEMID)->EnableWindow(show);
	GetDlgItem(IDC_KUNDENNR)->EnableWindow(show);
	GetDlgItem(IDC_PREIS)->EnableWindow(show);
	GetDlgItem(IDC_USERITEM)->EnableWindow(show);
}



void CKipPage1::OnSetfocusKundenNr () {
	m_editid = IDC_KUNDENNR;	

}


void CKipPage1::OnSetfocusItemid () {
	m_editid = IDC_ITEMID;
}
