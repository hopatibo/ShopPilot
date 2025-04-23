// ImportAssDlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "ImportAssDlg.h"
#include ".\importassdlg.h"


// CImportAssDlg-Dialogfeld

IMPLEMENT_DYNAMIC(CImportAssDlg, CDialog)
CImportAssDlg::CImportAssDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CImportAssDlg::IDD, pParent)
{
	m_strNeu = "Alle bestehenden Einträge werden gelöscht und die importierten Einträge werden neu angelegt.";
	m_strUpdate = "Neue Einträge werden angelegt und bestehende aktualisiert.";
}

CImportAssDlg::~CImportAssDlg()
{
}

void CImportAssDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CImportAssDlg, CDialog)
	ON_BN_CLICKED(IDC_RADIO1, OnBnClickedRadio1)
	ON_BN_CLICKED(IDC_RADIO2, OnBnClickedRadio2)
END_MESSAGE_MAP()


// CImportAssDlg-Meldungshandler

void CImportAssDlg::OnBnClickedRadio1()
{
	m_mode = 1;
	CWnd* pwnd = GetDlgItem(IDC_STATIC_DESCR);
	pwnd->SetWindowText(m_strUpdate);
}

void CImportAssDlg::OnBnClickedRadio2()
{
	m_mode = 0;
	CWnd* pwnd = GetDlgItem(IDC_STATIC_DESCR);
	pwnd->SetWindowText(m_strNeu);
}

BOOL CImportAssDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_mode = 1;
	CWnd* pwnd = GetDlgItem(IDC_STATIC_DESCR);
	pwnd->SetWindowText(m_strUpdate);
	((CButton*)GetDlgItem(IDC_RADIO1))->SetCheck(BST_CHECKED);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}
