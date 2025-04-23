#pragma once
#include "afxcmn.h"


// CManageBrowsers-Dialogfeld

class CManageBrowsers : public CDialog
{
	DECLARE_DYNAMIC(CManageBrowsers)

public:
	CManageBrowsers(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CManageBrowsers();

// Dialogfelddaten
	enum { IDD = IDD_MANAGE_BROWSERS };

protected:
	static const int m_nMaxBrowsers = 10;
	CStringArray m_browsers;
	int m_nSel;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	void ListBrowsers();
	void EnableButtons();

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_ctrlList;
	afx_msg void OnBnClickedBtnAdd();
	afx_msg void OnBnClickedBtnDel();
	afx_msg void OnBnClickedBtnUp();
	afx_msg void OnBnClickedBtnDown();
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	afx_msg void OnLvnItemchangedList(NMHDR *pNMHDR, LRESULT *pResult);
};
