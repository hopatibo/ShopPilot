#pragma once
#include "afxcmn.h"
#include "afxwin.h"

class CFrame;
class CShop;


// CSearchToleranzPg-Dialogfeld

class CSearchToleranzPg : public CPropertyPage
{
	DECLARE_DYNAMIC(CSearchToleranzPg)

public:
	CSearchToleranzPg(CFrame *myf = NULL, CShop *pShop = NULL);
	virtual ~CSearchToleranzPg();

protected:
	CFrame* frame;
	CShop* m_pShop;

// Dialogfelddaten
	enum { IDD = IDD_SEARCHTOLERANZ };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	BOOL m_toleranz_akt;
	BOOL m_synonym_akt;
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnBnClickedButton1();
};
