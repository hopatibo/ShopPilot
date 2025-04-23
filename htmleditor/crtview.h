#ifndef CTRVIEW_H_
#define CTRVIEW_H_
//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// CEditView.h : interface of the CCEditView class
//
/////////////////////////////////////////////////////////////////////////////
#include <docobj.h>
#include <ocidl.h>
#include "colorlis.h"

#define UMSG_DOUPDATENOW 1

// forward declarations

class	CMainFrame;
class	CCEditView;
class   CIstoolApp;
struct	IHTMLTxtRange;
struct	IHTMLElement;
struct	IHTMLDocument2;
struct	IHTMLBodyElement;

typedef  BOOL (CCEditView::* getInputMethod)(LPVARIANT pVarIn);
typedef  void (CCEditView::* clearInputArgMethod)(LPVARIANT pVarIn);

typedef struct cmdMapTag {
	UINT			id;
	UINT			cmd;
	BOOL			hasInputArg;
	BOOL			promptUser;
	getInputMethod	getInputArg;
	clearInputArgMethod	clearInputArg;
} cmdMap;



class CIstoolDoc;

class CCEditView : public CView, public IOleInPlaceFrame, public IOleCommandTarget
{
protected: // create from serialization only
	CCEditView();

	DECLARE_DYNCREATE(CCEditView)

// Attributes
public:
	void enable(BOOL bEnable);

	BOOL m_bViewDisabled;
	BOOL m_bGlyphs;
	void ContextMenu(POINT* pPoint);
	CIstoolDoc* GetDocument();
	BOOL IsFilterIn() {
		return m_fFilterIn;
	};
	
	void SetOptions();
	BOOL GetTableArg(LPVARIANT pVarIn);
	BOOL GetNudgeArg(LPVARIANT pVarIn);
	BOOL GetAlignmentArg(LPVARIANT pVarIn);
	BOOL GetConstrainArg(LPVARIANT pVarIn);
	void  ClearVariantLPPOINT(LPVARIANT pVarIn);
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCEditView)
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CCEditView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CCEditView)
	afx_msg void OnTriEditCommand(UINT nID);
	afx_msg void OnUpdateTriEditUI(CCmdUI* pCmdUI);
	afx_msg void OnTagMenu(UINT nID);
	afx_msg void OnColorMenu(UINT nID);
	afx_msg void OnBgColorMenu(UINT nID);
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnBgcolor();
	afx_msg void OnEditInserthtml();
	afx_msg void OnFontNameChange();
	afx_msg void OnFontSizeChange();
	afx_msg void OnFmtbarTBNotify(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnUpdateFormatStyle(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFormatStyleTagMenu(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFmtbarColormenu(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFmtbarTagmenu(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFormatBackgroundColor(CCmdUI* pCmdUI);
	afx_msg void OnUpdateBgColorMenu(CCmdUI* pCmdUI);
	afx_msg void OnViewOptions();
	afx_msg void OnFileSaveAsWithFilter();
	afx_msg void OnFileSaveAs();
	afx_msg void OnUpdateFileSaveas(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFileSaveasFileWithFilter(CCmdUI* pCmdUI);
	afx_msg void OnViewFormatbar();
	afx_msg void OnUpdateViewFormatbar(CCmdUI* pCmdUI);
	afx_msg void OnViewObjectbar();
	afx_msg void OnUpdateViewObjectbar(CCmdUI* pCmdUI);
	afx_msg void OnInsertScript();
	afx_msg void OnFileSave();
	afx_msg void OnUpdateFileSave(CCmdUI* pCmdUI);

	afx_msg void OnUpdateFmtbarBold(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFmtbarItalic(CCmdUI* pCmdUI);

	afx_msg void OnFmtbarBold();
	afx_msg void OnFmtbarItalic();
	afx_msg void OnFmtbarUnderline();
	afx_msg void OnFormatNumber();
	afx_msg void OnFormatBullets();
	afx_msg void OnFormatDecreseIndent();
	afx_msg void OnFormatIncreaseIndent();
	afx_msg void OnFormatAlignLeft();
	afx_msg void OnFormstAlignCenter();
	afx_msg void OnFormatAlignRight();
	afx_msg void OnInsertPicture();
	afx_msg void OnInsertAnchor();
	afx_msg void OnInsertTable();

	afx_msg void OnShowGlyphs();
	afx_msg void OnUpdateShowGlyphs(CCmdUI* pCmdUI);

	afx_msg void OnSharedCommand(UINT nID);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()


// Interface support
private:
        ULONG           m_cRef;

        //Other object needs
		BOOL			m_fCreated;
		TCHAR*			m_pchPath;
		HWND			m_hWndObj;			// The object's window

		class CImpIDispatch*  m_pDocEvents; // Document Events IDispatch
		DWORD			m_dwConnectCookie;
		IConnectionPoint* m_pConnectionPoint;
        IOleInPlaceActiveObject *m_pIOleIPActiveObject;

		CString			m_tags[32];
		ULONG			m_tagCount;
		CColorMenu*			m_pColorMenu;
		BOOL			m_fFilterIn;
		BOOL			m_fConstrain;
		UINT	m_uiX;
		UINT	m_uiY;

private:

		CMainFrame* GetMainFrame();

		BOOL CreateDocObject( TCHAR* pchPath );
		DWORD GetCommandStatus( ULONG ucmdID );

		void ExecCommand( ULONG );
		HRESULT HrExecCommand( ULONG ucmdID, VARIANT* pVarIn, VARIANT* pVarOut, BOOL bPromptUser );

		void ErrorMessage(HRESULT hr);

		HRESULT HrGetDoc(IHTMLDocument2 **ppDoc);
		HRESULT HrGetBody(IHTMLBodyElement **ppBody);
		HRESULT HrGetRangeFromSelection(IHTMLTxtRange **ppRange);
		HRESULT HrGetElementFromSelection(IHTMLElement **ppElement);
		HRESULT HrGetTags();

		void SetBgColor( COLORREF color );
		void Connect( void );

		void MapTriEditCmd(UINT ID, cmdMap& cmd);
		void SetFontState();
		void ShowFmtbarTagMenu();
		void ShowFmtbarColorMenu();
		void UpdateTagMenuState(CMenu* pMenu);
		void UpdateColorMenuState(CMenu* pMenu);
		LPTSTR SaveAsDialog(TCHAR *tcpath, size_t size) ;

public:
		void SetTextBack();
		BOOL m_setback;
		CWnd* m_pInput;
		void SetSource(CString str);

        class CSite*	m_pSite;            //Site holding object        


		//Shared IUnknown implementation
        STDMETHODIMP         QueryInterface(REFIID, void **);
        STDMETHODIMP_(ULONG) AddRef(void);
        STDMETHODIMP_(ULONG) Release(void);

		//IOleInPlaceFrame implementation
        STDMETHODIMP         GetWindow(HWND *);
        STDMETHODIMP         ContextSensitiveHelp(BOOL);
        STDMETHODIMP         GetBorder(LPRECT);
        STDMETHODIMP         RequestBorderSpace(LPCBORDERWIDTHS);
        STDMETHODIMP         SetBorderSpace(LPCBORDERWIDTHS);
        STDMETHODIMP         SetActiveObject(LPOLEINPLACEACTIVEOBJECT
                                 , LPCOLESTR);
        STDMETHODIMP         InsertMenus(HMENU, LPOLEMENUGROUPWIDTHS);
        STDMETHODIMP         SetMenu(HMENU, HOLEMENU, HWND);
        STDMETHODIMP         RemoveMenus(HMENU);
        STDMETHODIMP         SetStatusText(LPCOLESTR);
        STDMETHODIMP         EnableModeless(BOOL);
        STDMETHODIMP         TranslateAccelerator(LPMSG pMSG, WORD wID);

		//IOleCommandTarget
        STDMETHODIMP QueryStatus(const GUID *pguidCmdGroup, ULONG cCmds
            , OLECMD prgCmds[], OLECMDTEXT *pCmdText);
        
        STDMETHODIMP Exec(const GUID *pguidCmdGroup, DWORD nCmdID
            , DWORD nCmdexecopt, VARIANTARG *pvaIn, VARIANTARG *pvaOut);


};



/*#ifndef _DEBUG  // debug version in CCEditView.cpp
inline CIstoolDoc* CCEditView::GetDocument()
   { return (CCEditDoc*)m_pDocument; }
#endif
*/
/////////////////////////////////////////////////////////////////////////////
#endif