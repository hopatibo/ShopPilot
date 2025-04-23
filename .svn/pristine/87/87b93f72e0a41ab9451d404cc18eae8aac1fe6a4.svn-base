#pragma once
#include "afxwin.h"

class CIstoolDoc;
// CLanguageSelectionDlg-Dialogfeld

class CLanguageSelectionDlg : public CDialog
{
	DECLARE_DYNAMIC(CLanguageSelectionDlg)

public:
	CLanguageSelectionDlg(CIstoolDoc *doc, int preselectedLang = -1, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CLanguageSelectionDlg();
	CIstoolDoc *m_pDoc;
	int m_iLang;

// Dialogfelddaten
	enum { IDD = IDD_DLG_LANG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_ctrlCombo;
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
};
