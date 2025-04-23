// SearchASNPg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "SearchASNPg.h"
#include ".\searchasnpg.h"

#include "istooldoc.h"
#include "util.h"
#include "filedialogs.h"


// CSearchASNPg-Dialogfeld

IMPLEMENT_DYNAMIC(CSearchASNPg, CPropertyPage)
CSearchASNPg::CSearchASNPg(CFrame* myf, CShop *pShop)
	: CPropertyPage(CSearchASNPg::IDD)
	, m_template_grouped(_T(""))
	, m_bASN(FALSE)
	, m_nASNStart(0)
	, m_nASNSubStart(0)
	, m_bASNSub(FALSE)
{
	m_pShop = pShop;
	frame = myf;
}

CSearchASNPg::~CSearchASNPg()
{
}

void CSearchASNPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_TEMPLATE_GROUPED, m_template_grouped);
	DDX_Check(pDX, IDC_CHECK_ASN, m_bASN);
	DDX_Text(pDX, IDC_EDIT_ASN_START, m_nASNStart);
	DDV_MinMaxUInt(pDX, m_nASNStart, 2, 500);
	DDX_Text(pDX, IDC_EDIT_ASN_SUB_START, m_nASNSubStart);
	DDV_MinMaxUInt(pDX, m_nASNSubStart, 2, 100);
	DDX_Control(pDX, IDC_SPIN_ASN_START, m_spinASNStart);
	DDX_Control(pDX, IDC_SPIN_ASN_SUB_START, m_spinASNSubStart);
	DDX_Check(pDX, IDC_CHECK_ASN_SUB, m_bASNSub);
	DDX_Control(pDX, IDC_COMBO_SORT, m_comboSort);
}


BEGIN_MESSAGE_MAP(CSearchASNPg, CPropertyPage)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnBnClickedEditvorlage)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnBnClickedVorlAusw)
	ON_BN_CLICKED(IDC_CHECK_ASN, OnBnClickedCheckAsn)
	ON_BN_CLICKED(IDC_CHECK_ASN_SUB, OnBnClickedCheckAsnSub)
END_MESSAGE_MAP()


// CSearchASNPg-Meldungshandler
void CSearchASNPg::OnBnClickedEditvorlage()
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template_grouped);
}

void CSearchASNPg::OnBnClickedVorlAusw()
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template_grouped);
	UpdateData(FALSE);
}

BOOL CSearchASNPg::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	m_comboSort.InsertString(0, "Kategorienamen");
	m_comboSort.InsertString(1, "Anzahl Suchergebnisse");
	m_comboSort.SetCurSel((int)m_pShop->m_bASNSortByCount);

	m_template_grouped = frame->GetTemplMerchAck();
	m_bASN = m_pShop->m_bASN;
	m_bASNSub = m_pShop->m_bASNSub;
	m_nASNStart = m_pShop->m_nASNStart;
	m_nASNSubStart = m_pShop->m_nASNSubStart;

	// Grenzen für nicht korrekt gesetzte Werte initialisieren
	if (m_nASNStart < 2 || m_nASNStart > 500) m_nASNStart = 2;
	if (m_nASNSubStart < 2 || m_nASNSubStart > 100) m_nASNSubStart = 2;

	m_spinASNStart.SetRange(2, 500);
	m_spinASNSubStart.SetRange(2, 100);

	UpdateData(0);

	enableCtrls();

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CSearchASNPg::OnOK()
{
	frame->SetTemplMerchAck(m_template_grouped);

	if (m_pShop->m_bASN != m_bASN ||
		m_pShop->m_bASNSub != m_bASNSub ||
		m_pShop->m_nASNStart != m_nASNStart ||
		m_pShop->m_nASNSubStart != m_nASNSubStart ||
		m_pShop->m_bASNSortByCount != (BOOL)m_comboSort.GetCurSel()) pISTOOLDOC->SetModifiedFlag();

	m_pShop->m_bASN = m_bASN;
	m_pShop->m_bASNSub = m_bASNSub;
	m_pShop->m_nASNStart = m_nASNStart;
	m_pShop->m_nASNSubStart = m_nASNSubStart;
	m_pShop->m_bASNSortByCount = (BOOL)m_comboSort.GetCurSel();

	CPropertyPage::OnOK();
}

void CSearchASNPg::enableCtrls() {
	UpdateData();
	
	GetDlgItem(IDC_TEMPLATE_GROUPED)->EnableWindow(m_bASN);
	GetDlgItem(IDC_EDITVORLAGE)->EnableWindow(m_bASN);
	GetDlgItem(IDC_VORL_AUSW)->EnableWindow(m_bASN);
	GetDlgItem(IDC_EDIT_ASN_START)->EnableWindow(m_bASN);
	GetDlgItem(IDC_CHECK_ASN_SUB)->EnableWindow(m_bASN);
	GetDlgItem(IDC_COMBO_SORT)->EnableWindow(m_bASN);
	GetDlgItem(IDC_EDIT_ASN_SUB_START)->EnableWindow(m_bASN && m_bASNSub);
}

void CSearchASNPg::OnBnClickedCheckAsn()
{
	enableCtrls();
}

void CSearchASNPg::OnBnClickedCheckAsnSub()
{
	enableCtrls();
}
