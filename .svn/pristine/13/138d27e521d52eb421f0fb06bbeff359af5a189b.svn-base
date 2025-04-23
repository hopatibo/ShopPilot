#pragma once
#include "afxcmn.h"

class CTextEditorCtrl: public CRichEditCtrl
{
public:
	CTextEditorCtrl(void);
	~CTextEditorCtrl(void);
	void OnCopy();
	void OnPaste();
	void OnCut();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	DECLARE_MESSAGE_MAP()
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
};
