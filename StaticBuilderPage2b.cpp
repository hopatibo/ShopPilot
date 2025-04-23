// StaticBuilderPage2b.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "StaticBuilderPage2b.h"
#include "istooldoc.h"
#include "util.h"
#include "staticbuilder.h"

// CStaticBuilderPage2b-Dialogfeld

IMPLEMENT_DYNAMIC(CStaticBuilderPage2b, CPropertyPage)
CStaticBuilderPage2b::CStaticBuilderPage2b()
	: CPropertyPage(CStaticBuilderPage2b::IDD)
	, m_katpfad_seiten(FALSE)
	, m_hauptka_artikel(FALSE)
{
}

CStaticBuilderPage2b::~CStaticBuilderPage2b()
{
}

void CStaticBuilderPage2b::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_HAUPTKATEGORIE_ARTIKEL, m_hauptka_artikel);
	DDX_Check(pDX, IDC_KATEGORIEPFAD_SEITEN, m_katpfad_seiten);
}


BEGIN_MESSAGE_MAP(CStaticBuilderPage2b, CPropertyPage)
END_MESSAGE_MAP()

// CStaticBuilderPage2b-Meldungshandler

BOOL CStaticBuilderPage2b::OnKillActive()
{
	return CPropertyPage::OnKillActive();
}

BOOL CStaticBuilderPage2b::OnSetActive()
{
	return CPropertyPage::OnSetActive();
}

BOOL CStaticBuilderPage2b::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	
	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}



