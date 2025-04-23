#pragma once
#include "afxcmn.h"


// CCDShop_OfflineUser-Dialogfeld

class CCDShop_OfflineUser : public CDialog
{
	DECLARE_DYNAMIC(CCDShop_OfflineUser)

public:
	CCDShop_OfflineUser(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CCDShop_OfflineUser();

// Dialogfelddaten
	enum { IDD = IDD_CDSHOP_OFFLINEUSER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	int m_pos;
	int m_erstekundennr;
	int m_letztekundennr;
	float m_generalrabatt;
	float m_preisfaktor;
	afx_msg void OnBnClickedOk();
	CProgressCtrl m_progessctl;
	CString m_pwprefix;
	BOOL NewUser(int start, int end);
	afx_msg void OnTimer(UINT nIDEvent);
};
