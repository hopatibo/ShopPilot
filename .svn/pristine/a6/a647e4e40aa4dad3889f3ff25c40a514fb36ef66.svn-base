#pragma once
#include "afxcmn.h"


// CStaticBuilderMDStatusDlg-Dialogfeld

class CStaticBuilderMDStatusDlg : public CDialog
{
	DECLARE_DYNAMIC(CStaticBuilderMDStatusDlg)

public:
	CStaticBuilderMDStatusDlg(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CStaticBuilderMDStatusDlg();

// Dialogfelddaten
	enum { IDD = IDD_STATICBUILDER_MD_STATUS };

	void setUrls(CStringList &urls);
	void setUrlActive(CString url);
	void setUrlDone(CString url);
	void show(CWnd* pParent);
	void hide();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	CImageList images;

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_ctrlUrls;
	virtual BOOL OnInitDialog();
	afx_msg void OnClose();
};
