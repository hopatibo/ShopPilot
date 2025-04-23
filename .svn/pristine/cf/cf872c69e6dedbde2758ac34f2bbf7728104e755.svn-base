#pragma once

class CShop;
// COrderStaffel-Dialogfeld

class COrderStaffel : public CPropertyPage
{
	DECLARE_DYNAMIC(COrderStaffel)

public:
	COrderStaffel(CShop *s = NULL);
	virtual ~COrderStaffel();

// Dialogfelddaten
	enum { IDD = IDD_ORDER_STAFFEL };
	CShop *mys;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	BOOL m_prozent;
	BOOL m_vprozent;
	virtual BOOL OnInitDialog();
	virtual void OnOK();
};
