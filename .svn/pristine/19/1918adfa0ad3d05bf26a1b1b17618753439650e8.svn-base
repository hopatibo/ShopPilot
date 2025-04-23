#pragma once
#include "afxdlgs.h"
#include "stdafx.h"
#include "resource.h"
#include "istool.h"

class CStaticBuilderPage0 : public CPropertyPage
{
public:
	CStaticBuilderPage0(void);
	virtual ~CStaticBuilderPage0(void);
	DECLARE_DYNAMIC(CStaticBuilderPage0)

// Dialogfelddaten
	enum { IDD = IDD_SBUILDER_PG0 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnKillActive();
	virtual BOOL OnSetActive();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnBnClickedModeStatic();
	afx_msg void OnBnClickedUrlRewrite();
	BOOL m_url_rewrite;
	BOOL m_mode_static;
	CString m_htaccess_text;
	BOOL m_autosbuild;
	BOOL m_convert_not_to_lc;
	BOOL m_linkliste;
	BOOL m_split_linklist;
	int m_split_linklist_value;
	CString m_split_linklist_string;

	afx_msg void OnBnClickedSplitLinklist();
	afx_msg void OnBnClickedSbuildLinkliste();

	CComboBox m_cSplitLinkListCombo;
	afx_msg void OnCbnSelchangeSplitLinklistCombo();
};
