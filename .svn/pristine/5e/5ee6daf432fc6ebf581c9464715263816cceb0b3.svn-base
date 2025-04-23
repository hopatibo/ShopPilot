// ResetUserid.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "ResetUserid.h"
#include "catobj.h"
#include ".\resetuserid.h"

// CResetUserid-Dialogfeld

IMPLEMENT_DYNAMIC(CResetUserid, CDialog)
CResetUserid::CResetUserid(CString strOldUserid, CUserDataList *pUsers, 
						   CWnd* pParent /*=NULL*/)
	: CDialog(CResetUserid::IDD, pParent)
	, m_strOld(_T(""))
	, m_strNew(_T(""))
{
	m_pUsers = pUsers;
	m_strOld = strOldUserid;
}

CResetUserid::~CResetUserid()
{
}

void CResetUserid::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_USERID_OLD, m_strOld);
	DDX_Text(pDX, IDC_USERID_NEW, m_strNew);
}


BEGIN_MESSAGE_MAP(CResetUserid, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CResetUserid-Meldungshandler

void CResetUserid::OnBnClickedOk()
{
	if (!IsValidUserid()) {
		AfxMessageBox("Diese Kundennummer wird schon benutzt!");
		return;
	}

	OnOK();
}

bool CResetUserid::IsValidUserid(void)
{
	UpdateData();

	POSITION pos = m_pUsers->GetHeadPosition();
	while (pos) {
		CUserData* p = m_pUsers->GetAt(pos);
		if (CString(p->GetIdNr()) == m_strNew) return false;
		m_pUsers->GetNext(pos);
	}

	return true;
}

CString CResetUserid::GetNewUserid(void)
{
	return m_strNew;
}
