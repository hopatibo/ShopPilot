#pragma once
#include "afxwin.h"

class CAutoGenImages_ExternalImages_Sheet;
// CAutoGenImages_ExternalImages_Page1-Dialogfeld

class CAutoGenImages_ExternalImages_Page1 : public CPropertyPage
{
	DECLARE_DYNAMIC(CAutoGenImages_ExternalImages_Page1)

public:
	CAutoGenImages_ExternalImages_Page1();
	virtual ~CAutoGenImages_ExternalImages_Page1();

// Dialogfelddaten
	enum { IDD = IDD_AUTOGENIMAGES_EXTERNALIMAGES_PAGE1 };

protected:
	void FindMatchingFiles(CString strDir, CString strRegex, BOOL bRecursive, CStringArray& arrFilesOut);

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CAutoGenImages_ExternalImages_Sheet* m_pSheet;

	afx_msg void OnBnClickedFilterRegexPreview();
	virtual BOOL OnInitDialog();
	virtual BOOL OnSetActive();
	CString m_strSourceDir;
	CString m_strTargetDir;
	CString m_strRegex;
	int m_nSelectedFilter;
	int m_nSelectedRecOption;
	BOOL m_bRecursive;
	afx_msg void OnBnClickedRecursive();
	afx_msg void OnBnClickedSourceDirSelect();
	afx_msg void OnBnClickedTargetDirSelect();

	BOOL CheckUserInput();
	virtual LRESULT OnWizardNext();
};
