#if !defined(AFX_FILEPREVIEWDIALOG_H__F8C91221_066B_11D4_84DE_9CB9FCD19827__INCLUDED_)
#define AFX_FILEPREVIEWDIALOG_H__F8C91221_066B_11D4_84DE_9CB9FCD19827__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FilePreviewDialog.h : header file
//
#include "webbrowser.h"

/////////////////////////////////////////////////////////////////////////////
// CFilePreviewDialog dialog

class CFilePreviewDialog : public CFileDialog
{
	DECLARE_DYNAMIC(CFilePreviewDialog)

public:
	CFilePreviewDialog(BOOL bOpenFileDialog, // TRUE for FileOpen, FALSE for FileSaveAs
		LPCTSTR lpszDefExt = NULL,
		LPCTSTR lpszFileName = NULL,
		DWORD dwFlags = OFN_OVERWRITEPROMPT |OFN_ENABLESIZING ,
		LPCTSTR lpszFilter = NULL,
		CWnd* pParentWnd = NULL);
	
	~CFilePreviewDialog() { if( wb2 ) delete wb2;}
	
	CString initalfile;

	void OnFileNameChange();

protected:
	// Daten
	BOOL bFirstResize;
	CWebBrowser *wb2;
	//UINT_PTR CALLBACK OFNHookProcOldStyle(HWND hdlg, UINT uiMsg, WPARAM wParam, LPARAM lParam);

protected:
	//{{AFX_MSG(CFilePreviewDialog)
	virtual BOOL OnInitDialog();
	afx_msg void OnBeforeNavigate2Explorer2(LPDISPATCH pDisp, VARIANT FAR* URL, VARIANT FAR* Flags, VARIANT FAR* TargetFrameName, VARIANT FAR* PostData, VARIANT FAR* Headers, BOOL FAR* Cancel);
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	virtual INT_PTR DoModal();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	void ResizeBrowser(void);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FILEPREVIEWDIALOG_H__F8C91221_066B_11D4_84DE_9CB9FCD19827__INCLUDED_)
