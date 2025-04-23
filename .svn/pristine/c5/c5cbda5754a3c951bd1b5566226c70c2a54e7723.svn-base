#pragma once
#include "afxcmn.h"

class CAutoGenImages_ExternalImages_Sheet;
// CAutoGenImages_ExternalImages_Page3-Dialogfeld

class CAutoGenImages_ExternalImages_Page3 : public CPropertyPage
{
	DECLARE_DYNAMIC(CAutoGenImages_ExternalImages_Page3)

public:
	CAutoGenImages_ExternalImages_Page3();
	virtual ~CAutoGenImages_ExternalImages_Page3();

// Dialogfelddaten
	enum { IDD = IDD_AUTOGENIMAGES_EXTERNALIMAGES_PAGE3 };

protected:
	CWinThread* m_pThreadProcess;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()

public:
	BOOL* m_pCancelThread;
	CAutoGenImages_ExternalImages_Sheet* m_pSheet;
	CRichEditCtrl m_ctrlLog;
	CProgressCtrl m_ctrlProcess;
	afx_msg void OnBnClickedBtnStartProcessing();
	virtual BOOL OnInitDialog();
	virtual BOOL OnSetActive();
	virtual BOOL OnQueryCancel();
	BOOL CancelThread();

protected:
	virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};
