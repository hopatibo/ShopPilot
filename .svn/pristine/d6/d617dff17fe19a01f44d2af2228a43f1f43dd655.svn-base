// LongTermStatDlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "LongTermStatDlg.h"
#include ".\longtermstatdlg.h"


// CLongTermStatDlg-Dialogfeld

IMPLEMENT_DYNAMIC(CLongTermStatDlg, CDialog)
CLongTermStatDlg::CLongTermStatDlg(int *pLimit, CWnd* pParent /*=NULL*/)
	: CDialog(CLongTermStatDlg::IDD, pParent)
	, m_bActivated(FALSE)
{
	m_pLimit = pLimit;
}

CLongTermStatDlg::~CLongTermStatDlg()
{
}

void CLongTermStatDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_ACTIVATE, m_bActivated);
	DDX_Control(pDX, IDC_LIMIT, m_ctrlLimit);
}


BEGIN_MESSAGE_MAP(CLongTermStatDlg, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_ACTIVATE, OnBnClickedActivate)
END_MESSAGE_MAP()


// CLongTermStatDlg-Meldungshandler

BOOL CLongTermStatDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	int nIndex = m_ctrlLimit.InsertString(0, "(unbegrenzt)"); m_ctrlLimit.SetItemData(nIndex, -1);
	nIndex = m_ctrlLimit.InsertString(1, "1 Monat"); m_ctrlLimit.SetItemData(nIndex, 30);
	nIndex = m_ctrlLimit.InsertString(2, "3 Monate"); m_ctrlLimit.SetItemData(nIndex, 90);
	nIndex = m_ctrlLimit.InsertString(3, "6 Monate"); m_ctrlLimit.SetItemData(nIndex, 180);
	nIndex = m_ctrlLimit.InsertString(4, "1 Jahr"); m_ctrlLimit.SetItemData(nIndex, 360);
	nIndex = m_ctrlLimit.InsertString(5, "2 Jahre"); m_ctrlLimit.SetItemData(nIndex, 720);

	if (*m_pLimit) {
		m_bActivated = TRUE;

		if (*m_pLimit == -1) {
			m_ctrlLimit.SetCurSel(0);
		} else if (*m_pLimit > 0) {
			for (int i = 0; i < m_ctrlLimit.GetCount(); i++) {
				if (m_ctrlLimit.GetItemData(i) == *m_pLimit) {
					m_ctrlLimit.SetCurSel(i);
					break;
				}
			}
		}
	}

	UpdateData(0);

	OnBnClickedActivate();

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CLongTermStatDlg::OnBnClickedOk()
{
	UpdateData();

	if (!m_bActivated) {
		*m_pLimit = 0;
	} else {
		*m_pLimit = m_ctrlLimit.GetItemData(m_ctrlLimit.GetCurSel());
	}

	OnOK();
}

void CLongTermStatDlg::OnBnClickedActivate()
{
	UpdateData();

	GetDlgItem(IDC_LIMIT)->EnableWindow(m_bActivated);
}
