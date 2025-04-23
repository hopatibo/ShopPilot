// StaticBuilderPage1.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "StaticBuilderPage1.h"
#include "istooldoc.h"
#include "util.h"
#include "staticbuilder.h"

// CStaticBuilderPage1-Dialogfeld

IMPLEMENT_DYNAMIC(CStaticBuilderPage1, CPropertyPage)
CStaticBuilderPage1::CStaticBuilderPage1()
	: CPropertyPage(CStaticBuilderPage1::IDD)
	, m_verzeichnis("")
	, m_strSeparator(_T(""))
	, m_iMaxLength(0)
	, m_bFilename_opt(FALSE)
{
}

CStaticBuilderPage1::~CStaticBuilderPage1()
{
}

void CStaticBuilderPage1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_VERZEICHNS, m_verzeichnis);
	DDX_Text(pDX, IDC_EDIT_SEPARATOR, m_strSeparator);
	DDX_Text(pDX, IDC_EDIT_MAXLENGTH, m_iMaxLength);
	DDV_MinMaxInt(pDX, m_iMaxLength, 40, 999);
	DDX_Check(pDX, IDC_SBFILENAME_OPT, m_bFilename_opt);
}


BEGIN_MESSAGE_MAP(CStaticBuilderPage1, CPropertyPage)
END_MESSAGE_MAP()

// CStaticBuilderPage1-Meldungshandler

BOOL CStaticBuilderPage1::OnKillActive()
{
	CString test;
	GetDlgItem(IDC_VERZEICHNS)->GetWindowText(test);
	if (test.IsEmpty()) {
		AfxMessageBox("Es muss ein Verzeichnis angegeben werden!");
		return 0;
	}

	return CPropertyPage::OnKillActive();
}

BOOL CStaticBuilderPage1::OnSetActive()
{
	if (pISTOOLDOC->m_shop.CatalogOnServerAsym.GetLength() && !CUtil::IsStaticBuilderMDRegistered()) {

		m_verzeichnis = pISTOOLDOC->m_shop.CatalogOnServer + "_s";
		UpdateData(false);
		GetDlgItem(IDC_VERZEICHNS)->EnableWindow(false);
	}

	if (CUtil::IsStaticBuilderMDRegistered()) {
		GetDlgItem(IDC_VERZEICHNS)->EnableWindow(FALSE);
		GetDlgItem(IDC_VERZEICHNS)->SetWindowText("Verzeichnisse müssen bei den Händlern eintragen werden.");
	}

	return CPropertyPage::OnSetActive();
}

BOOL CStaticBuilderPage1::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	CString url = pISTOOLDOC->m_shop.m_pStaticBuilder->DoCmd();
	GetDlgItem(IDC_EDIT_URL)->SetWindowText(url);

	
	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}



