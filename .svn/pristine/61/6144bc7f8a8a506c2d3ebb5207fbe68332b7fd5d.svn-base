#pragma once
#include "afxwin.h"


// CAddSynonym-Dialogfeld

class CAddSynonym : public CDialog
{
	DECLARE_DYNAMIC(CAddSynonym)

public:
	CAddSynonym(CString synKey, bool bSynkeyEDIT_disabled, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CAddSynonym();

// Dialogfelddaten
	enum { IDD = IDD_ADDSYNONYM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CString m_synonym;
	CString m_synKey;
	bool m_bKeyEditDisabled;
	virtual BOOL OnInitDialog();
	CEdit m_cSynkey;
protected:
	virtual void OnOK();
};
