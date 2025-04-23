#pragma once


// CChooseShopDesign-Dialogfeld

class CChooseShopDesign : public CDialog
{
	DECLARE_DYNAMIC(CChooseShopDesign)

public:
	CChooseShopDesign(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CChooseShopDesign();

// Dialogfelddaten
	enum { IDD = IDD_NEWSHOP_CHOOSEDESIGN };

public:
	CBitmap bitLayout1, bitLayout2, bitLayout3, bitLayout4, bitLayout5, bitLayout6;
	int selected_design; //Welche der 6 vorhandenen Vorlagen wurde gewählt?

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnStnClickedLay1();
	afx_msg void OnBnClickedRadio1();
	afx_msg void OnBnClickedRadio6();
	afx_msg void OnBnClickedRadio7();
	afx_msg void OnBnClickedRadio2();
	afx_msg void OnBnClickedRadio4();
	afx_msg void OnBnClickedRadio8();
	afx_msg void OnBnClickedOk();
};
