// KundenPage1.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "KundenPage1.h"
#include "KundenSheet.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CKundenPage1 

IMPLEMENT_DYNCREATE(CKundenPage1, CPropertyPage)

CKundenPage1::CKundenPage1() : CPropertyPageExt(CKundenPage1::IDD)
{
	//{{AFX_DATA_INIT(CKundenPage1)
	m_anmerkung = _T("");
	m_anrede = _T("");
	m_email = _T("");
	m_fax = _T("");
	m_firma = _T("");
	m_land = _T("");
	m_name = _T("");
	m_ort = _T("");
	m_plz = _T("");
	m_strasse = _T("");
	m_telefon = _T("");
	m_vorname = _T("");
	//}}AFX_DATA_INIT
}

CKundenPage1::~CKundenPage1()
{
}

void CKundenPage1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CKundenPage1)
	DDX_Text(pDX, IDC_ANMERKUNG, m_anmerkung);
	DDX_Text(pDX, IDC_ANREDE, m_anrede);
	DDX_Text(pDX, IDC_EMAIL, m_email);
	DDX_Text(pDX, IDC_FAX, m_fax);
	DDX_Text(pDX, IDC_FIRMA, m_firma);
	DDX_Text(pDX, IDC_LAND, m_land);
	DDX_Text(pDX, IDC_NAME, m_name);
	DDX_Text(pDX, IDC_ORT, m_ort);
	DDX_Text(pDX, IDC_PLZ, m_plz);
	DDX_Text(pDX, IDC_STRASSE, m_strasse);
	DDX_Text(pDX, IDC_TELEFON, m_telefon);
	DDX_Text(pDX, IDC_VORNAME, m_vorname);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CKundenPage1, CPropertyPage)
	//{{AFX_MSG_MAP(CKundenPage1)
	ON_EN_CHANGE(IDC_ANMERKUNG, OnChange)
	ON_EN_CHANGE(IDC_ANREDE, OnChange)
	ON_EN_CHANGE(IDC_EMAIL, OnChange)
	ON_EN_CHANGE(IDC_FAX, OnChange)
	ON_EN_CHANGE(IDC_FIRMA, OnChange)
	ON_EN_CHANGE(IDC_LAND, OnChange)
	ON_EN_CHANGE(IDC_NAME, OnChange)
	ON_EN_CHANGE(IDC_ORT, OnChange)
	ON_EN_CHANGE(IDC_PLZ, OnChange)
	ON_EN_CHANGE(IDC_STRASSE, OnChange)
	ON_EN_CHANGE(IDC_TELEFON, OnChange)
	ON_EN_CHANGE(IDC_VORNAME, OnChange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CKundenPage1 

void CKundenPage1::ResizeCtrls(int width,int height)
{

	CRect pr;
	CWnd* d1 = GetDlgItem(IDC_FIRMA);
	ASSERT(d1);

	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_VORNAME);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_NAME);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_ORT);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_STRASSE);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_LAND);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_TELEFON);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_FAX);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_EMAIL);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);

	d1 = GetDlgItem(IDC_ANMERKUNG);
	ASSERT(d1);
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, width - 20, pr.bottom);
	d1->MoveWindow(&pr);
}

BOOL CKundenPage1::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	
	if (m_ps->user)
		EnableDialog(TRUE);
	else 
		EnableDialog(FALSE);	
	return status;
}

void CKundenPage1::OnChange() 
{
	UpdateData();
	SetModified();
}


void CKundenPage1::EnableDialog(BOOL show) {
	GetDlgItem(IDC_ANMERKUNG)->EnableWindow(show);
	GetDlgItem(IDC_ANREDE)->EnableWindow(show);
	GetDlgItem(IDC_EMAIL)->EnableWindow(show);
	GetDlgItem(IDC_FAX)->EnableWindow(show);
	GetDlgItem(IDC_FIRMA)->EnableWindow(show);
	GetDlgItem(IDC_LAND)->EnableWindow(show);
	GetDlgItem(IDC_NAME)->EnableWindow(show);
	GetDlgItem(IDC_ORT)->EnableWindow(show);
	GetDlgItem(IDC_PLZ)->EnableWindow(show);
	GetDlgItem(IDC_STRASSE)->EnableWindow(show);
	GetDlgItem(IDC_TELEFON)->EnableWindow(show);
	GetDlgItem(IDC_VORNAME)->EnableWindow(show);
}