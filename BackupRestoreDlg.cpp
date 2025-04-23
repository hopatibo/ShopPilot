// CBackupRestoreDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "BackupRestoreDlg.h"
#include "afxdialogex.h"
#include "Util.h"


// CBackupRestoreDlg-Dialogfeld

IMPLEMENT_DYNAMIC(CBackupRestoreDlg, CDialog)

CBackupRestoreDlg::CBackupRestoreDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CBackupRestoreDlg::IDD, pParent)
{
	m_pBackupData = new ThreadMakeBackupData;
	CUtil::GetThreadMakeBackupData(m_pBackupData);
}

CBackupRestoreDlg::~CBackupRestoreDlg()
{
	delete m_pBackupData;
	m_pBackupData = NULL;
}

void CBackupRestoreDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CBackupRestoreDlg, CDialog)
	
	ON_BN_CLICKED(IDC_BTN_OPEN_BACKUP_DIR, &CBackupRestoreDlg::OnBnClickedBtnOpenBackupDir)
END_MESSAGE_MAP()


// CBackupRestoreDlg-Meldungshandler





BOOL CBackupRestoreDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_EDIT_BACKUP_DIR)->SetWindowText(m_pBackupData->strBackupSubdir);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}


void CBackupRestoreDlg::OnBnClickedBtnOpenBackupDir()
{
	ShellExecute(0, 0, "explorer.exe", CString(m_pBackupData->strBackupSubdir), 0, SW_SHOW);
}
