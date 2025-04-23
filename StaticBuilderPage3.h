#pragma once
#include "afxwin.h"
#include "afxcmn.h"


// CStaticBuilderPage3-Dialogfeld

class CStaticBuilderPage3 : public CPropertyPage
{
	DECLARE_DYNAMIC(CStaticBuilderPage3)

public:
	CStaticBuilderPage3();
	virtual ~CStaticBuilderPage3();

	int m_nSelectedMerch;

// Dialogfelddaten
	enum { IDD = IDD_SBUILDER_PG3_MD };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnOK();
	CComboBox m_comboHaendler;
	virtual BOOL OnInitDialog();
	CListCtrl m_ctrlOverview;
	afx_msg void OnNMRclickListOverview(NMHDR *pNMHDR, LRESULT *pResult);
};
