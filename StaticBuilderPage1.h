#pragma once
#include "afxwin.h"


// CStaticBuilderPage1-Dialogfeld

class CStaticBuilderPage1 : public CPropertyPage
{
	DECLARE_DYNAMIC(CStaticBuilderPage1)

public:
	CStaticBuilderPage1();
	virtual ~CStaticBuilderPage1();

// Dialogfelddaten
	enum { IDD = IDD_SBUILDER_PG1 };
	CString	m_verzeichnis;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnKillActive();
	CString m_strSeparator;
	int m_iMaxLength;
	virtual BOOL OnSetActive();
	virtual BOOL OnInitDialog();
	BOOL m_bFilename_opt;

};
