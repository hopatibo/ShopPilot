#ifndef AFX_HTMLVIEW_H__F49276E2_E0EF_11D1_AF40_444553540000__INCLUDED_
#define AFX_HTMLVIEW_H__F49276E2_E0EF_11D1_AF40_444553540000__INCLUDED_
//{{AFX_INCLUDES()
#include "webbrowser.h"
//}}AFX_INCLUDES

// HTMLView.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Formularansicht CHTMLView 

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#ifndef __AFXHTML_H__
#include "afxhtml.h"
#endif
/*
	// Create the Edit control that sits in the mainframe window.
	if (!m_explorer.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|ES_WANTRETURN|
		ES_MULTILINE|ES_AUTOVSCROLL,rectDefault,this,ID_TERMEDIT))
	{
		TRACE0("Failed to create edit control\n");
		return -1;      // fail to create
	}
*/

#include "staticbuildermdstatusdlg.h"

class CHTMLView : public CHtmlView
{
//protected:
public:
	CHTMLView();           // Dynamische Erstellung verwendet geschützten Konstruktor
	virtual ~CHTMLView();
	DECLARE_DYNCREATE(CHTMLView)

// Formulardaten
public:
	//CWebBrowser m_explorer;
	BOOL m_bForwardEnabled;
	BOOL m_bBackEnabled;
	BOOL bFullRefresh;

// Operationen
public:
	// Neu seit: HTMLEditor
	CIstoolDoc* GetDocument();
	// Ende neu
//	void Refresh();

	void navigate(CString url,CString PostData = (CString)"");
	//CString GetLocationURL();
	void Print();
	HRESULT GetPostData(LPVARIANT pvPostData,CString PostData);

public:
	virtual void OnInitialUpdate();
	
	CStaticBuilderMDStatusDlg* m_sbmd_dlg;
	void stack_process_start(BOOL bShowStatusDlg = TRUE);
	void stack_set(CStringList& urls);
	void stack_push(CString url);
	CString stack_pop();
	void stack_reset();
	int stack_getcount();

protected:
	CStringList m_stack;
	void stack_process();
	
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBrowseBack();
	afx_msg void OnBrowseForward();
	afx_msg void OnUpdateBrowseForward(CCmdUI* pCmdUI);
	afx_msg void OnUpdateBrowseBack(CCmdUI* pCmdUI);
	afx_msg void OnCommandStateChange(long Command, BOOL Enable);
	//afx_msg void OnFilePrint();
	//afx_msg void OnUpdateFilePrint(CCmdUI* pCmdUI);
	afx_msg void OnRefresh();
	afx_msg void OnUpdateRefresh(CCmdUI* pCmdUI);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnCheckW3C();
	afx_msg void OnUpdateCheckW3C(CCmdUI* pCmdUI);

	DECLARE_MESSAGE_MAP()
	virtual void OnNavigateComplete2(LPCTSTR strURL);
protected:
public:
	afx_msg void OnPaint();
	virtual void OnBeforeNavigate2(LPCTSTR lpszURL, DWORD nFlags, LPCTSTR lpszTargetFrameName, CByteArray& baPostedData, LPCTSTR lpszHeaders, BOOL* pbCancel);
	afx_msg void OnTimer(UINT nIDEvent);
	virtual void OnDocumentComplete(LPCTSTR lpszURL);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_HTMLVIEW_H__F49276E2_E0EF_11D1_AF40_444553540000__INCLUDED_
