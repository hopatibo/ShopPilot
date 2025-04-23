// WaehrungIDDlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "WaehrungIDDlg.h"
#include "waehrung.h"
#include ".\waehrungiddlg.h"
#include "mylists.h"


// CWaehrungIDDlg-Dialogfeld

IMPLEMENT_DYNAMIC(CWaehrungIDDlg, CDialog)
CWaehrungIDDlg::CWaehrungIDDlg(int curID, CWaehrungList* pList, CWnd* pParent /*=NULL*/)
	: CDialog(CWaehrungIDDlg::IDD, pParent)
	, m_id(curID)
{
	VERIFY(pList);
	m_pList = pList;
	m_startid = curID;
}

CWaehrungIDDlg::~CWaehrungIDDlg()
{
}

void CWaehrungIDDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_KTEXT, m_id);
	DDV_MinMaxInt(pDX, m_id, 1, 9999999);
}


BEGIN_MESSAGE_MAP(CWaehrungIDDlg, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CWaehrungIDDlg-Meldungshandler

void CWaehrungIDDlg::OnBnClickedOk()
{
	UpdateData();
	if (m_id == m_startid) OnCancel();
	else {
		bool bFound = false;
		POSITION pos = m_pList->GetHeadPosition();
		while (pos) {
			CWaehrung* pw = m_pList->GetAt(pos);
			if (pw->id == m_id) { bFound = true; break; }
			m_pList->GetNext(pos);
		}
		if (!bFound) {
			OnOK();
		} else {
			AfxMessageBox("Die gewählte ID wird schon verwendet.");
			return;
		}
	}
}

BOOL CWaehrungIDDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}
