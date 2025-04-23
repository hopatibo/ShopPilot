// OrderPayPal.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderPayPal.h"


// COrderPayPal-Dialogfeld

IMPLEMENT_DYNAMIC(COrderPayPal, CDialog)
COrderPayPal::COrderPayPal(CWnd* pParent /*=NULL*/)
	: CDialog(COrderPayPal::IDD, pParent)
	, m_business(_T(""))
	, m_description(_T(""))
	, m_return_pgnr(0)
	, m_cancle_return_pgnr(0)
	, m_currency(_T(""))
{
}

COrderPayPal::~COrderPayPal()
{
}

void COrderPayPal::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_BUSINESS, m_business);
	DDX_Text(pDX, IDC_DECRIPTION, m_description);
	DDX_Text(pDX, IDC_RETURN_PGNR, m_return_pgnr);
	DDX_Text(pDX, IDC_CANCEL_RETURN_PGNR, m_cancle_return_pgnr);
	DDX_Text(pDX, IDC_CURRENCY, m_currency);
}


BEGIN_MESSAGE_MAP(COrderPayPal, CDialog)
END_MESSAGE_MAP()


// COrderPayPal-Meldungshandler
