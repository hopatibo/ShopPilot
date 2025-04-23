#pragma once

// CShopAccessControlDlg-Dialogfeld

class CShopAccessControlDlg : public CDialog
{
	DECLARE_DYNAMIC(CShopAccessControlDlg)

public:
	CShopAccessControlDlg(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CShopAccessControlDlg();

private:
	CString m_strLockfile_dyn;		// lockfile.html
	CString m_strLockfile_stat;		// .htaccess.txt

	CString m_strRemoteLockfile_dyn;		// .../lockfile.lock
	CString m_strRemoteLockfile_stat;		// .../.htaccess
	CString m_strRemoteLockfile_stat_bak;	// .../.htaccess.lock
	
	BOOL Connect();
	void UpdateForm();

	BOOL IsLocked_Dyn();
	BOOL IsLocked_Stat();

public:
	BOOL SetLock_Dyn(BOOL bLock = TRUE);
	BOOL SetLock_Stat(BOOL bLock = TRUE);

private:

// Dialogfelddaten
	enum { IDD = IDD_SHOP_ACCESS_CONTROL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
protected:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnToggleDyn();
	afx_msg void OnBnClickedBtnToggleStat();
	afx_msg void OnBnClickedBtnEditLockfileDyn();
	afx_msg void OnBnClickedBtnEditLockfileStat();
};
