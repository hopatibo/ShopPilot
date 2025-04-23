#include "stdafx.h"
#include ".\clickablestatic.h"

BEGIN_MESSAGE_MAP(CClickableStatic, CStatic)
	ON_WM_SETCURSOR()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

BOOL CClickableStatic::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	return TRUE;
}

void CClickableStatic::OnMouseMove(UINT nFlags, CPoint point)
{
	//::SetCursor(::LoadCursor(NULL, MAKEINTRESOURCE(IDC_HAND)));

	CStatic::OnMouseMove(nFlags, point);
}

BOOL CClickableStatic::ActivateTooltip(CString strToolTipText, UINT nDelay, CString strTitle, int iTitleIcon) {
	if (!m_tooltip.m_hWnd)
		m_tooltip.Create(this);
	m_tooltip.AddTool(this, strToolTipText);
	m_tooltip.SetDelayTime(nDelay);
	if (strTitle.GetLength()) 
		m_tooltip.SetTitle(iTitleIcon, strTitle);
	m_tooltip.Activate(TRUE);
	return TRUE;
}
BOOL CClickableStatic::PreTranslateMessage(MSG* pMsg)
{
	if (m_tooltip.m_hWnd)
		m_tooltip.RelayEvent(pMsg);

	return CStatic::PreTranslateMessage(pMsg);
}
