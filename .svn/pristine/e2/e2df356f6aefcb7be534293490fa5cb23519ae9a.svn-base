#pragma once
#include "afxcmn.h"

class CStatusBarInfo {
public:
	CStatusBar	*pBar;
	int			nPaneIndex;
	BOOL		bIgnoreFirstItem;
};

class CFlatListCtrlBase :
	public CListCtrl
{
public:
	CFlatListCtrlBase(void);
	~CFlatListCtrlBase(void);
	void ConnectToStatusBar(CStatusBar* pBarForItemCount, int nPaneIndex, BOOL bIgnoreFirstItem);
	void printItemCount();
protected:
	static CListCtrl *m_pActiveList;
	CStatusBarInfo m_StatusBarInfo;
public:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
};
