#pragma once
#include "afxcmn.h"
class CShop;

// CShowSynonyms-Dialogfeld

class CShowSynonyms : public CDialog
{
	DECLARE_DYNAMIC(CShowSynonyms)

public:
	CShowSynonyms(CShop *pShop = NULL, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CShowSynonyms();

// Dialogfelddaten
	enum { IDD = IDD_SHOWSYNONYMS };

private:
	bool ParseLine(CString line, CStringArray &columns);

protected:
	CShop* m_pShop;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_synListCtrl;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedSyndel();
	afx_msg void OnBnClickedSynedit();
	afx_msg void OnBnClickedSyndelall();
	afx_msg void OnBnClickedAddsyn();
	afx_msg void OnBnClickedImport();
};
