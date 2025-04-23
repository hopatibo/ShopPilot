#pragma once

class CClickableStatic: public CStatic
{
// Eigene CStatic-Klasse
// Mit Tooltipctrl (kann auch Cursor ueberschreiben)
protected:
	CToolTipCtrl m_tooltip;
public:
	BOOL ActivateTooltip(CString strToolTipText, UINT nDelay = 100, CString strTitle = "", int iTitleIcon = 0);

	DECLARE_MESSAGE_MAP()
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};