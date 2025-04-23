#pragma once
#include "afxwin.h"

class CItem;
class CIstoolDoc;
class CItemList;
// CFindReplacePrices-Dialogfeld
class CFindReplacePrices : public CDialog
{
	DECLARE_DYNAMIC(CFindReplacePrices)

public:
	CFindReplacePrices(CItemList* pItems, bool bAllItems, 
		CIstoolDoc* pDoc,	CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CFindReplacePrices();

// Dialogfelddaten
	enum { IDD = IDD_DLG_FINDREPLACE_PRICES };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
	CIstoolDoc *m_pDoc;
	CItemList* m_pItems;
	int m_iSelection;

	CComboBox m_ctrlSource;
	CComboBox m_ctrlTarget;
	double m_dExtraCharge;
	double m_dFactor;
	CComboBox m_ctrlSteuersatz;
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	int Replace(void);
};
