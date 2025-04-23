#pragma once

class CIstoolDoc;

// CCDShop_Dlg-Dialogfeld
class CCDShop_Dlg : public CDialog
{
	DECLARE_DYNAMIC(CCDShop_Dlg)

public:
	CCDShop_Dlg(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CCDShop_Dlg();

// Dialogfelddaten
	enum { IDD = IDD_CDSHOP_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CString m_cdimagepath;
	CString m_password_mdb;
	CIstoolDoc *pdoc;
	afx_msg void OnBnClickedOfflineuser();
	afx_msg void OnBnClickedOk();
	afx_msg void OnTimer(UINT nIDEvent);
	CString m_fortschritt;
};
