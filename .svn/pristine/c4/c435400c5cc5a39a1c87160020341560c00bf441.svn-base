#pragma once
#include "afxwin.h"


// CLongTermStatDlg-Dialogfeld

class CLongTermStatDlg : public CDialog
{
	DECLARE_DYNAMIC(CLongTermStatDlg)

public:
	CLongTermStatDlg(int *pLimit, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CLongTermStatDlg();

// Dialogfelddaten
	enum { IDD = IDD_LONGTERMSTATDLG };

	int* m_pLimit;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	BOOL m_bActivated;
	CComboBox m_ctrlLimit;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedActivate();
};
