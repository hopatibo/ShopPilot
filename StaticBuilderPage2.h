#pragma once
#include "afxwin.h"


// CStaticBuilderPage2-Dialogfeld

class CStaticBuilderPage2 : public CPropertyPage
{
	DECLARE_DYNAMIC(CStaticBuilderPage2)

public:
	CStaticBuilderPage2();
	virtual ~CStaticBuilderPage2();

// Dialogfelddaten
	enum { IDD = IDD_SBUILDER_PG2 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnSetActive();

	DECLARE_MESSAGE_MAP()
public:
	long m_seiten_nr;
	BOOL m_autoindex2;
	CString	m_index_folder;
	BOOL m_nodetailpages;
	virtual BOOL OnKillActive();
	virtual BOOL OnInitDialog();
	BOOL m_bLinkStartPage2HTMLRoot;
	CComboBox m_delete_time_combo;
	int m_delete_time;

	BOOL m_unique_detail;
	BOOL m_bmaxDetail;

	virtual void OnOK();
	afx_msg void OnBnClickedChkNodetailpages();
};
