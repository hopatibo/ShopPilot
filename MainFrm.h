// MainFrm.h : interface of the CMainFrame class
//
/////////////////////////////////////////////////////////////////////////////
#ifndef MAINFRM_H_
#define MAINFRM_H_

#include "MultiViewSplitter.h"
#include "VisualForms/ExtToolbar.h"
#include "TCToolBar.h"
// Neu seit: HTMLEditor
#include "ViewTab.h"
// Ende neu

#define MF_VIEW_ISTOOLMVIEW				1
#define MF_VIEW_ISTOOLAUFTRSVIEW		2
#define MF_VIEW_ISTOOLKUNDENSVIEW		3
#define MF_VIEW_VFVIEW					4
#define MF_VIEW_FILESMVIEW				5
#define MF_VIEW_RIGHTVIEW				6
#define MF_VIEW_HTMLVIEW				7
#define MF_VIEW_RIGHTVIEWSUBKAT			8
#define MF_VIEW_RIGHTVIEWKUNDEN			9
#define MF_VIEW_RIGHTVIEWORDER			10
#define MF_VIEW_RIGHTVIEWMERCH			11
#define MF_VIEW_ISTOOLMVMERCH			12
#define MF_VIEW_RIGHTVIEWKIP		    13
#define MF_VIEW_ISTOOLKIPVIEW			14

class CMyDialogBar : public CDialogBar
{
public:
	void initOnOffline(BOOL online);
	BOOL getOnOffline();
	int insertCombo(void *ptr,CString text);
	void* GetSubCatPtr();
	void RemoveAll();
	void SetSelect(int index);
	void SetSelect(void *ptr);
	void RemoveSubcat(void *ptr);
	void RenameSubcat(void *ptr);
};

// Neu seit: HTMLEditor
class CCEditToolBar : public CToolBar
{
protected:

	virtual	LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);

};

class CStyleBar : public CCEditToolBar
{
public:
	CComboBox   m_fontNameCombo;
	CComboBox   m_fontSizeCombo;
	CFont       m_font;

protected:

	void		OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHdnler);
};
// Ende neu

class CMainFrame : public CFrameWnd
{
protected: // create from serialization only
	CMainFrame();
	DECLARE_DYNCREATE(CMainFrame)

// Attributes
protected:
	

public:
	void EnableFormatToolbar(BOOL enable);
	int m_nView1,m_nView2,m_nView3,m_nView4,m_nView5,m_nView6,m_nView7;
	// Neu seit: HTMLEditor
	int m_nView8,m_nView9,m_nView10,m_nView11,m_nView12,m_nView13,m_nView14;
	// Ende neu
	CMultiViewSplitter m_wndSplitter;
	CStatusBar  m_wndStatusBar;
	CTCToolBar    m_wndToolBar;
	CReBar      m_wndReBar;
	CMyDialogBar m_wndDlgBar;
	CToolBar    m_wndHlpBar;
	CVFExtToolBar	m_wndExtToolBar;

	// Neu seit: HTMLEditor
	CViewTab	m_rViewTab;
	UINT m_nXPos;
	UINT m_nYPos;
	BOOL CreateStyleBar();
	CCEditToolBar	*GetObjToolBar() { return &m_wndObjToolBarHTML;}
	CCEditToolBar	*GetFrmtToolBar() { return &m_wndStyleBarHTML;}
	CCEditToolBar	*GetObjectToolBar() { return &m_wndObjToolBarHTML;}
	CCEditToolBar	m_wndObjToolBarHTML; 
	CStyleBar		m_wndStyleBarHTML;
	int GetCurRightView();
	int m_curRView;
	// Ende neu

public:
	void DockControlBarLeftOf(CToolBar* Bar, CToolBar* LeftOf);
	void SwitchViews(int viewNumber);
	void inactivate_sheet_views();
	CView* GetRightPaneView();
	CView* GetView(int id);


// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
	public:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo); 
	virtual void RecalcLayout(BOOL bNotify = TRUE);
	
	afx_msg void OnShowKatalog();
	afx_msg void OnShowAuftrag();
	afx_msg void OnShowStatistik();
	afx_msg void OnShowExplorer();
	afx_msg void OnShowSubkat();
	afx_msg void OnUpdatePane(CCmdUI *pCmdUI); 

	//}}AFX_VIRTUAL

// Implementation
public:
	void inactivate_ps_views();
	void EnableMainToolbar(BOOL enable);
	void EnableStatusBar(BOOL enable);
	void SetVFTBStatus(BOOL enabled);
	void OnWizard();
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // control bar embedded members
	
	

// Generated message map functions
protected:
	//{{AFX_MSG(CMainFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSizing(UINT fwSide, LPRECT pRect);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
#endif