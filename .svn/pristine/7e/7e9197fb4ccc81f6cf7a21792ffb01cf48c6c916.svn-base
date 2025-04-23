// CDShop_OfflineUser.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CDShop_OfflineUser.h"
#include "IstoolDoc.h"
#include "catobj.h"
#include ".\cdshop_offlineuser.h"

// CCDShop_OfflineUser-Dialogfeld

IMPLEMENT_DYNAMIC(CCDShop_OfflineUser, CDialog)
CCDShop_OfflineUser::CCDShop_OfflineUser(CWnd* pParent /*=NULL*/)
	: CDialog(CCDShop_OfflineUser::IDD, pParent)
	, m_erstekundennr(0)
	, m_letztekundennr(0)
	, m_generalrabatt(0)
	, m_preisfaktor(0)
	, m_pwprefix(_T(""))
{
}

CCDShop_OfflineUser::~CCDShop_OfflineUser()
{
}

void CCDShop_OfflineUser::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_ERSTEKUNDNR, m_erstekundennr);
	DDX_Text(pDX, IDC_LETZTEKUNDNR, m_letztekundennr);
	DDX_Text(pDX, IDC_GENERALRABATT, m_generalrabatt);
	DDX_Text(pDX, IDC_PREISFAKTOR, m_preisfaktor);
	DDX_Control(pDX, IDC_PROGRESS1, m_progessctl);
	DDX_Text(pDX, IDC_PWPEFIX, m_pwprefix);
	DDV_MaxChars(pDX, m_pwprefix, 3);
}


BEGIN_MESSAGE_MAP(CCDShop_OfflineUser, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CCDShop_OfflineUser-Meldungshandler

void CCDShop_OfflineUser::OnBnClickedOk()
{
	UpdateData();
	if (m_erstekundennr >= m_letztekundennr) {
		AfxMessageBox("Letzte Kundennuumer muss grösser als erste Kundennummer sein\n"); 
		return;
	}
	m_pos = m_erstekundennr;
	m_progessctl.SetRange32(0,100);
	m_progessctl.SetPos(0);
	SetTimer(4711, 1, NULL);
	(CButton*) GetDlgItem(IDOK)->EnableWindow(FALSE);
}

BOOL CCDShop_OfflineUser::NewUser(int start, int end) {
	for (int i = start; i < end; ++i) {
		m_pos = i;
		CUserData *u = new CUserData();
		CString istr;
		istr.Format("%d",i);
		u->setIdNr(istr);  //Kundennummer
		u->SetLogin(istr); // Login

		CString pw;
		pw.Format(m_pwprefix + "%d",(i*1347)%8791 + 1207);
		u->SetPasswd(pw);
		u->Setgeneralrabatt(m_generalrabatt);
		u->Setpreisfaktor(m_preisfaktor);
		BOOL unique = TRUE;
		CIstoolDoc *pdoc = (CIstoolDoc*) pISTOOLDOC;
		POSITION pos = pdoc->myuserlist.GetHeadPosition();
		while (pos) {
			CUserData *pu = pdoc->myuserlist.GetAt(pos);
			if ((CString) u->GetIdNr() == (CString) pu->GetIdNr()) {
				unique = FALSE;
				break;
			}
			if (u->GetLogin() == (CString)pu->GetLogin()) {
				unique = FALSE;
				break;
			}
			pdoc->myuserlist.GetNext(pos);
		}
		if (!unique) {
			return FALSE;
		}

		pdoc->myuserlist.AddTail(u);
	}
	++m_pos;
	return TRUE;
}

void CCDShop_OfflineUser::OnTimer(UINT nIDEvent)
{
	KillTimer(4711);
	CString str;
	str.Format("%d",m_pos);
	if (m_pos <= m_letztekundennr) {
		if (m_letztekundennr > (m_pos + 26)) {
			if (!NewUser(m_pos,m_pos + 25)) {
				AfxMessageBox("Abbruch bei Kundennr " + str + ", da Kundennummer oder Loginname doppelt vorhanden.\n"); 
				goto KillTimer;
			}
		} else {
			if (!NewUser(m_pos,m_letztekundennr+1)) {
				AfxMessageBox("Abbruch bei Kundennr " + str + ", da Kundennummer oder Loginname doppelt vorhanden.\n"); 
				goto KillTimer;
			}
		}
		CDialog::OnTimer(nIDEvent);
		SetTimer(4711,20, NULL);
		m_progessctl.SetPos( (int) ((m_pos- m_erstekundennr)/(float)(m_letztekundennr - m_erstekundennr)*100));
		UpdateData(FALSE);
		return;
	}

KillTimer:
	(CButton*) GetDlgItem(IDOK)->EnableWindow(TRUE);
	UpdateData();
}
