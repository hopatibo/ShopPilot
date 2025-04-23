#pragma once

#include "propertypageext.h"
#include "afxwin.h"
// COrderPageStatus-Dialogfeld
class COrderSheet;
class COrderItemInfo;

class COrderPageStatus : public CPropertyPageExt
{
	DECLARE_DYNAMIC(COrderPageStatus)

public:
	COrderItemInfo *m_pInfoWnd;
	COrderPageStatus();
	virtual ~COrderPageStatus();

// Dialogfelddaten
	enum { IDD = IDD_ORDER_STATUS };

private:
	

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
	
public:
	void ResizeCtrls(int width,int height);
	CComboBoxExt m_comboStatus;
	CString m_strTrackingcode;
	void BuildComboBox(void);
	COrderSheet* m_ps;
	afx_msg void OnCbnSelchangeComboStatus();
	virtual BOOL OnSetActive();
	virtual BOOL Create(LPCTSTR lpszTemplateName, CWnd* pParentWnd = NULL);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnEnChangeEditTrackingcode();
	afx_msg void OnCbnSelendokComboStatus();
	int m_iOrdernr;
	afx_msg void OnEnChangeEditOrdernr();
};
