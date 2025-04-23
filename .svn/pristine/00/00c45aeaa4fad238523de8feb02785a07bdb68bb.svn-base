// SeiteFormularCaptcha.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "SeiteFormularCaptcha.h"


// CSeiteFormularCaptcha-Dialogfeld

IMPLEMENT_DYNAMIC(CSeiteFormularCaptcha, CPropertyPage)
CSeiteFormularCaptcha::CSeiteFormularCaptcha()
	: CPropertyPage(CSeiteFormularCaptcha::IDD)
	, m_bUseCaptcha(FALSE)
{
}

CSeiteFormularCaptcha::~CSeiteFormularCaptcha()
{
}

void CSeiteFormularCaptcha::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_USE_CAPTCHA, m_bUseCaptcha);
}


BEGIN_MESSAGE_MAP(CSeiteFormularCaptcha, CPropertyPage)
END_MESSAGE_MAP()


// CSeiteFormularCaptcha-Meldungshandler
