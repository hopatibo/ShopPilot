// OrderSUEW.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderSUEW.h"


// COrderSUEW-Dialogfeld

IMPLEMENT_DYNAMIC(COrderSUEW, CDialog)
COrderSUEW::COrderSUEW(CWnd* pParent /*=NULL*/)
	: CDialog(COrderSUEW::IDD, pParent)
	, m_user_id(_T(""))
	, m_project_id(_T(""))
	, m_password(_T(""))
	, m_hash(_T(""))
	, m_password_benach(_T(""))
{
}

COrderSUEW::~COrderSUEW()
{
}

void COrderSUEW::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_USER_ID, m_user_id);
	DDX_Text(pDX, IDC_PROJECT_ID, m_project_id);
	DDX_Text(pDX, IDC_PASSWORD, m_password);
	DDX_Text(pDX, IDC_HASH, m_hash);
	DDX_Text(pDX, IDC_PASSWORD_BENACH, m_password_benach);
}


BEGIN_MESSAGE_MAP(COrderSUEW, CDialog)
END_MESSAGE_MAP()


// COrderSUEW-Meldungshandler
