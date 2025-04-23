#include "stdafx.h"
#include ".\flatlistctrlbase.h"

CListCtrl* CFlatListCtrlBase::m_pActiveList = NULL;

CFlatListCtrlBase::CFlatListCtrlBase(void)
{
	m_StatusBarInfo.pBar = NULL;
	m_StatusBarInfo.bIgnoreFirstItem = FALSE;
	m_StatusBarInfo.nPaneIndex = -1;
}

CFlatListCtrlBase::~CFlatListCtrlBase(void)
{
}

BEGIN_MESSAGE_MAP(CFlatListCtrlBase, CListCtrl)
	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
END_MESSAGE_MAP()

void CFlatListCtrlBase::ConnectToStatusBar(CStatusBar* pBarForItemCount, int nPaneIndex, BOOL bIgnoreFirstItem) {
	m_StatusBarInfo.pBar = pBarForItemCount;
	m_StatusBarInfo.nPaneIndex = nPaneIndex;
	m_StatusBarInfo.bIgnoreFirstItem = bIgnoreFirstItem;
}

void CFlatListCtrlBase::printItemCount() {
	if (this != CFlatListCtrlBase::m_pActiveList) return;
	if (m_StatusBarInfo.pBar && (m_StatusBarInfo.nPaneIndex > -1)) {
		int nCount = GetItemCount();
		if (m_StatusBarInfo.bIgnoreFirstItem) {
			nCount--;
		}
		CString test = "";
		//test.Format("%i Elemente (%p %i)", nCount, this, m_draw_type);
		test.Format("%i %s", nCount, (nCount==1?"Element":"Elemente"));
		m_StatusBarInfo.pBar->SetPaneText(m_StatusBarInfo.nPaneIndex, test);
	}
}

void CFlatListCtrlBase::OnSetFocus(CWnd* pOldWnd)
{
	CListCtrl::OnSetFocus(pOldWnd);

	CFlatListCtrlBase::m_pActiveList = this;
	printItemCount();
}

void CFlatListCtrlBase::OnKillFocus(CWnd* pNewWnd)
{
	CListCtrl::OnKillFocus(pNewWnd);

	if (m_StatusBarInfo.pBar && (m_StatusBarInfo.nPaneIndex > -1)) {
		CString test = "";
		m_StatusBarInfo.pBar->SetPaneText(m_StatusBarInfo.nPaneIndex, test);
	}
}
