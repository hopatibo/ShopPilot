#include "stdafx.h"
#include ".\texteditorctrl.h"
#include "resource.h"

CTextEditorCtrl::CTextEditorCtrl(void)
{
	
}

CTextEditorCtrl::~CTextEditorCtrl(void)
{
}

BOOL CTextEditorCtrl::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_TAB) {

			long nStart, nEnd;
			this->GetSel(nStart, nEnd);
			this->SetSel(nStart, nEnd);
			this->ReplaceSel("\t", TRUE);

			return TRUE;
		}
	}

	return CRichEditCtrl::PreTranslateMessage(pMsg);
}
BEGIN_MESSAGE_MAP(CTextEditorCtrl, CRichEditCtrl)
	ON_WM_RBUTTONDOWN()
	ON_COMMAND(ID_EDIT_TECOPY, OnCopy)
	ON_COMMAND(ID_EDIT_TECUT, OnCut)
	ON_COMMAND(ID_EDIT_TEPASTE, OnPaste)
END_MESSAGE_MAP()

void CTextEditorCtrl::OnRButtonDown(UINT nFlags, CPoint point)
{
	CMenu m;
	CPoint p = point;
	m.LoadMenu(IDR_CONTEXTMENU_TEXTEDITOR);

	CWnd* pParent = this->GetParent();
	CRect r;
	pParent->GetWindowRect(&r);

	p.x += r.left;
	p.y += r.top;

	m.GetSubMenu(0)->TrackPopupMenu(TPM_LEFTALIGN |TPM_RIGHTBUTTON, p.x, p.y, GetParent());

	CRichEditCtrl::OnRButtonDown(nFlags, point);
}

void CTextEditorCtrl::OnCopy()
{
	Copy();
}

void CTextEditorCtrl::OnCut()
{
	Cut();
}

void CTextEditorCtrl::OnPaste()
{
	Paste();
}
