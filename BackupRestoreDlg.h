#pragma once

// CBackupRestoreDlg-Dialogfeld

#include "Util.h"

class CBackupRestoreDlg : public CDialog
{
	DECLARE_DYNAMIC(CBackupRestoreDlg)

public:
	CBackupRestoreDlg(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CBackupRestoreDlg();

// Dialogfelddaten
	enum { IDD = IDD_BACKUP_RESTORE_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnOpenBackupDir();

protected:
	ThreadMakeBackupData *m_pBackupData;
};
