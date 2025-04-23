#pragma once


// COrderPayPal-Dialogfeld

class COrderPayPal : public CDialog
{
	DECLARE_DYNAMIC(COrderPayPal)

public:
	COrderPayPal(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~COrderPayPal();

// Dialogfelddaten
	enum { IDD = IDD_ORDER_PAYPAL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CString m_business;
	CString m_description;
	long m_return_pgnr;
	long m_cancle_return_pgnr;
	CString m_currency;
};
