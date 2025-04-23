#pragma once

#include "texteditorctrl.h"
#include "resize.h"
class CIstoolDoc;
class CTextEditorPopup : public CResizeDialog
{
	DECLARE_DYNAMIC(CTextEditorPopup)

public:
	CTextEditorPopup(CString *pText, CIstoolDoc* pDoc, CString strTitle, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CTextEditorPopup();

// Dialogfelddaten
	enum { IDD = IDD_TEXTEDITOR };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()

	CIstoolDoc* m_pDoc;
	CString *m_pText;
	CString m_strTitle;
	CString GetText();
	CMenu* m_pMenu;
	BOOL m_bModified;
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	CTextEditorCtrl m_text;
	virtual BOOL OnInitDialog();
	BOOL GetModify() { return m_bModified; }
	void SetModify(BOOL bModified = TRUE) { m_bModified = bModified; }
protected:
	virtual void OnOK();
public:
	virtual INT_PTR DoModal();
protected:
	virtual void OnCancel();
public:
	afx_msg void OnEinstellungenZeilenumbruch();
	afx_msg void OnBnClickedBtnPreview();
	afx_msg void OnCopy();
	afx_msg void OnCut();
	afx_msg void OnPaste();
};
