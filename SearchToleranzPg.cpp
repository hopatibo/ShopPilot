#pragma once
#include "afxcmn.h"
#include "afxwin.h"
#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "SearchToleranzPg.h"
#include ".\searchtoleranzpg.h"
#include "ShowSynonyms.h"


// CSearchToleranzPg-Dialogfeld

IMPLEMENT_DYNAMIC(CSearchToleranzPg, CPropertyPage)
CSearchToleranzPg::CSearchToleranzPg(CFrame *myf, CShop *pShop)
	: CPropertyPage(CSearchToleranzPg::IDD)
	, m_toleranz_akt(FALSE)
	, m_synonym_akt(FALSE)
{
	m_pShop = pShop;
	frame = myf;
}

CSearchToleranzPg::~CSearchToleranzPg()
{
}

void CSearchToleranzPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_TOLERANZAKT, m_toleranz_akt);
	DDX_Check(pDX, IDC_SYNONYMAKT, m_synonym_akt);
}



BEGIN_MESSAGE_MAP(CSearchToleranzPg, CPropertyPage)
	ON_BN_CLICKED(IDC_BUTTON1, OnBnClickedButton1)
END_MESSAGE_MAP()


// CSearchToleranzPg-Meldungshandler

BOOL CSearchToleranzPg::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	m_toleranz_akt = m_pShop->m_bTolSuche;
	m_synonym_akt = m_pShop->m_bSynSuche;

	UpdateData(0);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CSearchToleranzPg::OnOK()
{
	if (m_pShop->m_bTolSuche != m_toleranz_akt || m_pShop->m_bSynSuche != m_synonym_akt)
	{
		pISTOOLDOC->SetModifiedFlag();
		m_pShop->m_bTolSuche = m_toleranz_akt;
		m_pShop->m_bSynSuche = m_synonym_akt;
	}


	CPropertyPage::OnOK();
}

void CSearchToleranzPg::OnBnClickedButton1()
{
	//AfxMessageBox("Hier Synonyme anzeigen");
	CShowSynonyms showSyn(m_pShop);
	if (showSyn.DoModal()== IDOK)
	{

	}
}
