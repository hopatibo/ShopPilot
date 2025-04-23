#pragma once
#include "afxcmn.h"
#include "afxwin.h"

class CFrame;
class CShop;

// CSearchASNPg-Dialogfeld

class CSearchASNPg : public CPropertyPage
{
	DECLARE_DYNAMIC(CSearchASNPg)

public:
	CSearchASNPg(CFrame *myf = NULL, CShop *pShop = NULL);
	virtual ~CSearchASNPg();

// Dialogfelddaten
	enum { IDD = IDD_SEARCHASN };

public:
	CString m_VorlagenVerz;

protected:
	CFrame* frame;
	CShop* m_pShop;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CString m_template_grouped;
	afx_msg void OnBnClickedEditvorlage();
	afx_msg void OnBnClickedVorlAusw();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	BOOL m_bASN;
	UINT m_nASNStart;
	UINT m_nASNSubStart;
	CSpinButtonCtrl m_spinASNStart;
	CSpinButtonCtrl m_spinASNSubStart;
	BOOL m_bASNSub;
	void enableCtrls();
	afx_msg void OnBnClickedCheckAsn();
	afx_msg void OnBnClickedCheckAsnSub();
	CComboBox m_comboSort;
};
