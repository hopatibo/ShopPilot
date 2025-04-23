//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// Implementation of the CCEditView class


#include "stdafx.h"
//#include "CEdit.h"

#include <AFXPRIV.H>
#include <afxdisp.h>

#include "CrtView.h"
#include "site.h"
#include <TRIEDIID.h>
#include <triedcid.h>
#include "../resource.h"
#include "insHTML.h"
#include "insScrpt.h"
#include "insTable.h"
#include "align.h"
#include "nudge.h"
#include "DocEvent.h"
#include "tagmenu.h"
#include "optfiltr.h"
#include "optglyph.h"
#include "optuiact.h"
#include "optmisc.h"
#include "../istool.h"
#include "../mainfrm.h"
#include "../istooldoc.h"
#include "../tabview.h"
#include <comdef.h>
#include "../istoolrightview.h"
#include "../artikeloptionenview.h"
#include "../itemsheet.h"
#include "../resource.h"
#include "../Util.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




/////////////////////////////////////////////////////////////////////////////
// CCEditView

IMPLEMENT_DYNCREATE(CCEditView, CView)

BEGIN_MESSAGE_MAP(CCEditView, CView)
	//{{AFX_MSG_MAP(CCEditView)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_SETFOCUS()
	ON_WM_ERASEBKGND()

	ON_COMMAND_RANGE(ID_TRIEDIT_CMD_START, ID_TRIEDIT_CMD_END, OnTriEditCommand)
	ON_UPDATE_COMMAND_UI_RANGE(ID_TRIEDIT_CMD_START, ID_TRIEDIT_CMD_END, OnUpdateTriEditUI)

	ON_COMMAND(ID_BGCOLOR, OnBgcolor)
	ON_COMMAND(ID_INSERT_HTML, OnEditInserthtml)
	ON_CBN_SELENDOK(ID_FMTBAR_FONTNAME, OnFontNameChange)
	ON_CBN_SELENDOK(ID_FMTBAR_FONTSIZE, OnFontSizeChange)
	ON_NOTIFY(TBN_DROPDOWN, AFX_IDW_TOOLBAR , OnFmtbarTBNotify)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_STYLE, OnUpdateFormatStyle)
	ON_UPDATE_COMMAND_UI(ID_FMTBAR_COLORMENU, OnUpdateFmtbarColormenu)
	ON_UPDATE_COMMAND_UI(ID_FMTBAR_TAGMENU, OnUpdateFmtbarTagmenu)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_BACKGROUND_COLOR, OnUpdateFormatBackgroundColor)
	ON_UPDATE_COMMAND_UI(ID_BGCOLOR0, OnUpdateBgColorMenu)
	ON_COMMAND(ID_VIEW_OPTIONS, OnViewOptions)
	ON_COMMAND(ID_FILE_SAVEASFILEWITHFILTER, OnFileSaveAsWithFilter)
	ON_COMMAND(ID_FILE_SAVEAS, OnFileSaveAs)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVEAS, OnUpdateFileSaveas)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVEASFILEWITHFILTER, OnUpdateFileSaveasFileWithFilter)
	ON_COMMAND(ID_VIEW_FORMATBAR, OnViewFormatbar)
	ON_UPDATE_COMMAND_UI(ID_VIEW_FORMATBAR, OnUpdateViewFormatbar)
	ON_COMMAND(ID_VIEW_OBJECTBAR, OnViewObjectbar)
	ON_UPDATE_COMMAND_UI(ID_VIEW_OBJECTBAR, OnUpdateViewObjectbar)
	ON_COMMAND(ID_INSERT_SCRIPT, OnInsertScript)
	ON_COMMAND(ID_FILE_SAVE, OnFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateFileSave)

	ON_UPDATE_COMMAND_UI(ID_FMTBAR_BOLD, OnUpdateFmtbarBold)
	ON_UPDATE_COMMAND_UI(ID_FMTBAR_ITALIC, OnUpdateFmtbarItalic)
	ON_UPDATE_COMMAND_UI(ID_FMTBAR_UNDERLINE, OnUpdateFmtbarBold)

	ON_UPDATE_COMMAND_UI(ID_FORMAT_NUMBER, OnUpdateFmtbarBold)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_BULLETS, OnUpdateFmtbarBold)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_DECREASEINDENT, OnUpdateFmtbarBold)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_INCREASEINDENT, OnUpdateFmtbarBold)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_ALIGN_LEFT, OnUpdateFmtbarBold)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_ALIGN_CENTER, OnUpdateFmtbarBold)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_ALIGN_RIGHT, OnUpdateFmtbarBold)
	ON_UPDATE_COMMAND_UI(ID_INSERT_PICTURE, OnUpdateFmtbarBold)
	ON_UPDATE_COMMAND_UI(ID_INSERT_ANCHOR, OnUpdateFmtbarBold)
	ON_UPDATE_COMMAND_UI(ID_INSERT_TABLE, OnUpdateFmtbarBold)

	ON_COMMAND(ID_FMTBAR_BOLD, OnFmtbarBold)
	ON_COMMAND(ID_FMTBAR_ITALIC, OnFmtbarItalic)
	ON_COMMAND(ID_FMTBAR_UNDERLINE, OnFmtbarUnderline)

	ON_COMMAND(ID_FORMAT_NUMBER, OnFormatNumber)
	ON_COMMAND(ID_FORMAT_BULLETS, OnFormatBullets)
	ON_COMMAND(ID_FORMAT_DECREASEINDENT, OnFormatDecreseIndent)
	ON_COMMAND(ID_FORMAT_INCREASEINDENT, OnFormatIncreaseIndent)
	ON_COMMAND(ID_FORMAT_ALIGN_LEFT, OnFormatAlignLeft)
	ON_COMMAND(ID_FORMAT_ALIGN_CENTER, OnFormstAlignCenter)
	ON_COMMAND(ID_FORMAT_ALIGN_RIGHT, OnFormatAlignRight)
	ON_COMMAND(ID_INSERT_PICTURE, OnInsertPicture)
	ON_COMMAND(ID_INSERT_ANCHOR, OnInsertAnchor)
	ON_COMMAND(ID_INSERT_TABLE, OnInsertTable)

	ON_COMMAND(ID_SHOWGLYPHS, OnShowGlyphs)
	ON_UPDATE_COMMAND_UI(ID_SHOWGLYPHS, OnUpdateShowGlyphs)

	ON_COMMAND_RANGE(IDM_TAGMENU_BASE, IDM_TAGMENU_END, OnTagMenu)
	ON_UPDATE_COMMAND_UI(IDM_TAGMENU_BASE, OnUpdateFormatStyleTagMenu)

	ON_COMMAND_RANGE(IDM_EDIT_CUT, IDM_EDIT_DELETE, OnSharedCommand)
	//ON_UPDATE_COMMAND_UI(ID_FORMAT_NUMBER, OnUpdateFmtbarBold)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCEditView construction/destruction

void CCEditView::OnFmtbarBold() {
	OnTriEditCommand(ID_FMTBAR_BOLD);	
}

void CCEditView::OnFmtbarItalic() {
	OnTriEditCommand(ID_FMTBAR_ITALIC);	
}

void CCEditView::OnFmtbarUnderline() {
	OnTriEditCommand(ID_FMTBAR_UNDERLINE);	
}

void CCEditView::OnFormatNumber() {
	OnTriEditCommand(ID_FORMAT_NUMBER);	
}
void CCEditView::OnFormatBullets() {
	OnTriEditCommand(ID_FORMAT_BULLETS);	
}
void CCEditView::OnFormatDecreseIndent() {
	OnTriEditCommand(ID_FORMAT_DECREASEINDENT);	
}
void CCEditView::OnFormatIncreaseIndent() {
	OnTriEditCommand(ID_FORMAT_INCREASEINDENT);	
}
void CCEditView::OnFormatAlignLeft() {
	OnTriEditCommand(ID_FORMAT_ALIGN_LEFT);	
}
void CCEditView::OnFormstAlignCenter() {
	OnTriEditCommand(ID_FORMAT_ALIGN_CENTER);	
}
void CCEditView::OnFormatAlignRight() {
	OnTriEditCommand(ID_FORMAT_ALIGN_RIGHT);	
}
void CCEditView::OnInsertPicture() {
	OnTriEditCommand(ID_INSERT_PICTURE);	
}
void CCEditView::OnInsertAnchor() {
	OnTriEditCommand(ID_INSERT_ANCHOR);	
}
void CCEditView::OnInsertTable() {
	OnTriEditCommand(ID_TABLE_INSERTTABLE);	
}

void CCEditView::OnUpdateFmtbarItalic(CCmdUI* pCmdUI) {
	DWORD dwStatus = GetCommandStatus(IDM_TRIED_BLOCKFMT);
	BOOL status = ((dwStatus & OLECMDF_ENABLED) == OLECMDF_ENABLED);
	pCmdUI->Enable( status );	
}

#include "../pilotini.h"
CCEditView::CCEditView()
{
	m_cRef = 0;

	m_hWndObj = NULL;
	    
    m_pSite = NULL;
    m_pIOleIPActiveObject = NULL;
	m_fCreated = FALSE;
	m_pDocEvents = NULL;

	m_tagCount = 0;

	m_pColorMenu = ((CIstoolApp *)AfxGetApp())->m_pColorMenu;
	m_fFilterIn = FALSE;
	m_fConstrain = FALSE;
	m_uiX = 0;
	m_uiY = 0;

	m_pInput = NULL;
	if (Cpilotini::GetSPilotProfileString("application","htmleditor") == "no")
		m_bViewDisabled = TRUE;
	else 
		m_bViewDisabled = FALSE;
}

CCEditView::~CCEditView()
{
	if (m_pDocEvents != NULL )
	{
		// We'll be polite and Unadvise the connectionpoint
		m_pConnectionPoint->Unadvise( m_dwConnectCookie );
		m_pConnectionPoint->Release();

		delete m_pDocEvents;
	}

	if (m_pColorMenu)
		m_pColorMenu = NULL;

	// Debug check that nobody is trying to hang onto us!
	ASSERT( m_cRef == 0 );
}


/////////////////////////////////////////////////////////////////////////////
// CCEditView drawing

void CCEditView::enable(BOOL bEnable) {
	if (!m_pSite) return;
	
	if (!m_bViewDisabled) {
		if (bEnable) {
			SetBgColor(RGB(255,255,255));
		} else {
			SetBgColor(RGB(212,208,200));
		}
	}

	m_bViewDisabled = !bEnable;
	
	HRESULT hr = S_OK;
	LPOLECOMMANDTARGET pCommandTarget = m_pSite->GetCommandTarget();

	if ( pCommandTarget != NULL )
	{
		hr = pCommandTarget->Exec(&GUID_TriEditCommandGroup,
				(bEnable ? IDM_TRIED_EDITMODE : IDM_TRIED_BROWSEMODE),
				OLECMDEXECOPT_DODEFAULT,
				NULL,
				NULL);
	}

	if (!m_bViewDisabled) {
		if (bEnable) {
			SetBgColor(RGB(255,255,255));
		} else {
			SetBgColor(RGB(212,208,200));
		}
	}
}

void CCEditView::OnDraw(CDC* /*pDC*/)
{
	// If this is the first time draw get's called then
	//  let's create the MSHTML Active Document
	if ( m_fCreated == FALSE )
	{
		m_fCreated = TRUE;

		CIstoolApp* pApp = (CIstoolApp*)AfxGetApp();

		TCHAR* pchPath = (TCHAR*)LPCTSTR(pApp->m_strPath);
		m_fFilterIn = pApp->m_fFilterIn;
		pApp->m_fFilterIn = FALSE;

		if ( !CreateDocObject( pchPath ) )
		{
			m_pSite= NULL;
			AfxMessageBox("Das Microsoft DHTML Edit Control wurde nicht gefunden.\nDer graphische HTML-Editor kann deshalb nicht verwendet werden.");
			//m_fCreated = FALSE;
			return;
			// Destroy this window
			//MessageBox( "Path Name Invalid", "Error", MB_ICONEXCLAMATION );
			//GetParent()->PostMessage( WM_CLOSE, 0, 0);
		}
		enable(!m_bViewDisabled);
	} 
}


/////////////////////////////////////////////////////////////////////////////
// CCEditView diagnostics

#ifdef _DEBUG
void CCEditView::AssertValid() const
{
	CView::AssertValid();
}

void CCEditView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

CIstoolDoc* CCEditView::GetDocument() 
{
	if (m_pDocument->IsKindOf(RUNTIME_CLASS(CIstoolDoc)))
		return (CIstoolDoc*)m_pDocument;
	else 
		return NULL;
}
// Helper Methods

CMainFrame*
CCEditView::GetMainFrame()
{
	CMainFrame* pFrame = ((CMainFrame*)AfxGetMainWnd());

	return pFrame;
}


/*
 * IUnknown implementation
 */
/*
 * CCEditView::QueryInterface
 * CCEditView::AddRef
 * CCEditView::Release
 */
STDMETHODIMP CCEditView::QueryInterface( REFIID riid, void **ppv )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
    /*
     * We provide IOleInPlaceFrame and IOleCommandTarget
	 *   interfaces here for the ActiveX Document hosting
	 */
    *ppv = NULL;

    if ( IID_IUnknown == riid || IID_IOleInPlaceUIWindow == riid
        || IID_IOleWindow == riid || IID_IOleInPlaceFrame == riid )
	{
        *ppv = (IOleInPlaceFrame *)this;
	}

	if ( IID_IOleCommandTarget == riid )
	{
        *ppv = (IOleCommandTarget *)this;
	}

    if ( NULL != *ppv )
    {
        ((LPUNKNOWN)*ppv)->AddRef();
        return NOERROR;
    }

    return E_NOINTERFACE;
}


STDMETHODIMP_(ULONG) CCEditView::AddRef( void )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
    return ++m_cRef;
}

STDMETHODIMP_(ULONG) CCEditView::Release( void )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
    //Nothing special happening here-- life if user-controlled.
	// Debug check to see we don't fall below 0
	ASSERT( m_cRef != 0 );
    return --m_cRef;
}


/*
 * IOleInPlaceFrame implementation
 */
/*
 * CCEditView::GetWindow
 *
 * Purpose:
 *  Retrieves the handle of the window associated with the object
 *  on which this interface is implemented.
 *
 * Parameters:
 *  phWnd           HWND * in which to store the window handle.
 *
 * Return Value:
 *  HRESULT         NOERROR if successful, E_FAIL if there is no
 *                  window.
 */
STDMETHODIMP CCEditView::GetWindow( HWND* phWnd )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
	CFrameWnd* pFrame = GetParentFrame();
	if ( pFrame != NULL )
	{
		*phWnd = pFrame->m_hWnd;
	}
	return NOERROR;
}



/*
 * CCEditView::ContextSensitiveHelp
 *
 * Purpose:
 *  Instructs the object on which this interface is implemented to
 *  enter or leave a context-sensitive help mode.
 *
 * Parameters:
 *  fEnterMode      BOOL TRUE to enter the mode, FALSE otherwise.
 *
 * Return Value:
 *  HRESULT         NOERROR
 */
STDMETHODIMP CCEditView::ContextSensitiveHelp( BOOL fEnterMode )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
    return NOERROR;
}



/*
 * CCEditView::GetBorder
 *
 * Purpose:
 *  Returns the rectangle in which the container is willing to
 *  negotiate about an object's adornments.
 *
 * Parameters:
 *  prcBorder       LPRECT in which to store the rectangle.
 *
 * Return Value:
 *  HRESULT         NOERROR if all is well, INPLACE_E_NOTOOLSPACE
 *                  if there is no negotiable space.
 */
STDMETHODIMP CCEditView::GetBorder( LPRECT prcBorder )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
    if ( NULL == prcBorder )
	{
        return E_INVALIDARG;
	}

    //We return all the client area space
    GetClientRect( prcBorder );
    return NOERROR;
}


/*
 * CCEditView::RequestBorderSpace
 *
 * Purpose:
 *  Asks the container if it can surrender the amount of space
 *  in pBW that the object would like for it's adornments.  The
 *  container does nothing but validate the spaces on this call.
 *
 * Parameters:
 *  pBW             LPCBORDERWIDTHS containing the requested space.
 *                  The values are the amount of space requested
 *                  from each side of the relevant window.
 *
 * Return Value:
 *  HRESULT         NOERROR if we can give up space,
 *                  INPLACE_E_NOTOOLSPACE otherwise.
 */
STDMETHODIMP CCEditView::RequestBorderSpace( LPCBORDERWIDTHS /*pBW*/ )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
    // We have no border space restrictions
    return NOERROR;
}


/*
 * CCEditView::SetBorderSpace
 *
 * Purpose:
 *  Called when the object now officially requests that the
 *  container surrender border space it previously allowed
 *  in RequestBorderSpace.  The container should resize windows
 *  appropriately to surrender this space.
 *
 * Parameters:
 *  pBW             LPCBORDERWIDTHS containing the amount of space
 *                  from each side of the relevant window that the
 *                  object is now reserving.
 *
 * Return Value:
 *  HRESULT         NOERROR
 */
STDMETHODIMP CCEditView::SetBorderSpace( LPCBORDERWIDTHS /*pBW*/ )
{
	AFX_MANAGE_STATE(this->m_pModuleState);

    return NOERROR;
}




/*
 * CCEditView::SetActiveObject
 *
 * Purpose:
 *  Provides the container with the object's IOleInPlaceActiveObject
 *  pointer
 *
 * Parameters:
 *  pIIPActiveObj   LPOLEINPLACEACTIVEOBJECT of interest.
 *  pszObj          LPCOLESTR naming the object.  Not used.
 *
 * Return Value:
 *  HRESULT         NOERROR
 */
STDMETHODIMP CCEditView::SetActiveObject( LPOLEINPLACEACTIVEOBJECT pIIPActiveObj,
											LPCOLESTR /*pszObj*/)
{
	AFX_MANAGE_STATE(this->m_pModuleState);
	// If we already have an active Object then release it.
    if ( NULL != m_pIOleIPActiveObject )
	{
        m_pIOleIPActiveObject->Release();
	}

    //NULLs m_pIOleIPActiveObject if pIIPActiveObj is NULL
    m_pIOleIPActiveObject = pIIPActiveObj;

    if ( NULL != m_pIOleIPActiveObject )
	{
        m_pIOleIPActiveObject->AddRef();
		m_pIOleIPActiveObject->GetWindow( &m_hWndObj );
	}
    return NOERROR;
}



/*
 * CCEditView::InsertMenus
 *
 * Purpose:
 *  Instructs the container to place its in-place menu items where
 *  necessary in the given menu and to fill in elements 0, 2, and 4
 *  of the OLEMENUGROUPWIDTHS array to indicate how many top-level
 *  items are in each group.
 *
 * Parameters:
 *  hMenu           HMENU in which to add popups.
 *  pMGW            LPOLEMENUGROUPWIDTHS in which to store the
 *                  width of each container menu group.
 *
 * Return Value:
 *  HRESULT         NOERROR
 */
STDMETHODIMP CCEditView::InsertMenus( HMENU /*hMenu*/, LPOLEMENUGROUPWIDTHS /*pMGW*/ )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
	// We've turned off the MSHTML.DLL Menus so we don't expect any merging to go on!
	return E_NOTIMPL;
}


/*
 * CCEditView::SetMenu
 *
 * Purpose:
 *  Instructs the container to replace whatever menu it's currently
 *  using with the given menu and to call OleSetMenuDescritor so OLE
 *  knows to whom to dispatch messages.
 *
 * Parameters:
 *  hMenu           HMENU to show.
 *  hOLEMenu        HOLEMENU to the menu descriptor.
 *  hWndObj         HWND of the active object to which messages are
 *                  dispatched.
 *
 * Return Value:
 *  HRESULT         NOERROR
 */
STDMETHODIMP CCEditView::SetMenu( HMENU /*hMenu*/, HOLEMENU /*hOLEMenu*/, HWND /*hWndObj*/ )
{
	// We've turned off the MSHTML.DLL Menus so we don't expect any merging to go on!
	return E_NOTIMPL;
}



/*
 * CCEditView::RemoveMenus
 *
 * Purpose:
 *  Asks the container to remove any menus it put into hMenu in
 *  InsertMenus.
 *
 * Parameters:
 *  hMenu           HMENU from which to remove the container's
 *                  items.
 *
 * Return Value:
 *  HRESULT         NOERROR
 */
STDMETHODIMP CCEditView::RemoveMenus( HMENU /*hMenu*/ )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
	// We've turned off the MSHTML.DLL Menus so we don't expect any merging to go on!
	return E_NOTIMPL;
}




/*
 * CCEditView::SetStatusText
 *
 * Purpose:
 *  Asks the container to place some text in a status line, if one
 *  exists.  If the container does not have a status line it
 *  should return E_FAIL here in which case the object could
 *  display its own.
 *
 * Parameters:
 *  pszText         LPCOLESTR to display.
 *
 * Return Value:
 *  HRESULT         NOERROR if successful, S_TRUNCATED if not all
 *                  of the text could be displayed, or E_FAIL if
 *                  the container has no status line.
 */
STDMETHODIMP CCEditView::SetStatusText( LPCOLESTR pszText )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
	CFrameWnd* pFrame = GetTopLevelFrame();
	if ( pFrame != NULL )
	{
		USES_CONVERSION;
		pFrame->SetMessageText( OLE2T(pszText) );
	}
    return NOERROR;
}



/*
 * CCEditView::EnableModeless
 *
 * Purpose:
 *  Instructs the container to show or hide any modeless popup
 *  windows that it may be using.
 *
 * Parameters:
 *  fEnable         BOOL indicating to enable/show the windows
 *                  (TRUE) or to hide them (FALSE).
 *
 * Return Value:
 *  HRESULT         NOERROR
 */

STDMETHODIMP CCEditView::EnableModeless( BOOL /*fEnable*/ )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
    return NOERROR;
}


/*
 * CCEditView::TranslateAccelerator
 *
 * Purpose:
 *  When dealing with an in-place object from an EXE server, this
 *  is called to give the container a chance to process accelerators
 *  after the server has looked at the message.
 *
 * Parameters:
 *  pMSG            LPMSG for the container to examine.
 *  wID             WORD the identifier in the container's
 *                  accelerator table (from IOleInPlaceSite
 *                  ::GetWindowContext) for this message (OLE does
 *                  some translation before calling).
 *
 * Return Value:
 *  HRESULT         NOERROR if the keystroke was used,
 *                  S_FALSE otherwise.
 */
STDMETHODIMP CCEditView::TranslateAccelerator( LPMSG pMSG, WORD wID)
{
	AFX_MANAGE_STATE(this->m_pModuleState);
	//We should probably forward this to the top level frame!
    return S_FALSE;
}


/*
 * IOleCommandTarget methods.
 */
STDMETHODIMP CCEditView::QueryStatus( const GUID* pguidCmdGroup, ULONG cCmds,
				OLECMD* prgCmds, OLECMDTEXT* pCmdText )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
    if ( pguidCmdGroup != NULL )
	{
		// It's a nonstandard group!!
        return OLECMDERR_E_UNKNOWNGROUP;
	}

    MSOCMD*     pCmd;
    INT         c;
    HRESULT     hr = S_OK;

    // By default command text is NOT SUPPORTED.
    if ( pCmdText && ( pCmdText->cmdtextf != OLECMDTEXTF_NONE ) )
	{
        pCmdText->cwActual = 0;
	}

    // Loop through each command in the ary, setting the status of each.
    for ( pCmd = prgCmds, c = cCmds; --c >= 0; pCmd++ )
    {
        // By default command status is NOT SUPPORTED.
        pCmd->cmdf = 0;

        switch ( pCmd->cmdID )
        {
			case OLECMDID_SETPROGRESSTEXT:
			case OLECMDID_SETTITLE:
				pCmd->cmdf = OLECMDF_SUPPORTED;
				break;

			case OLECMDID_NEW:
			case OLECMDID_OPEN:
			case OLECMDID_SAVE:
				pCmd->cmdf = (MSOCMDF_SUPPORTED | MSOCMDF_ENABLED);
				break;
        }
    }

    return (hr);
}
        
STDMETHODIMP CCEditView::Exec( const GUID* pguidCmdGroup, DWORD nCmdID,
    DWORD /*nCmdexecopt*/, VARIANTARG* pvaIn, VARIANTARG* /*pvaOut*/ )
{
	AFX_MANAGE_STATE(this->m_pModuleState);
    HRESULT hr = S_OK;

    if ( pguidCmdGroup == NULL )
    {
		USES_CONVERSION;

        switch (nCmdID)
        {
			case OLECMDID_SAVE:
				// We don't support any save stuff!
				hr = OLECMDERR_E_NOTSUPPORTED;
				break;

			case OLECMDID_SETPROGRESSTEXT:
				if ( pvaIn && V_VT(pvaIn) == VT_BSTR )
				{
					CFrameWnd* pFrame = GetTopLevelFrame();
					if ( pFrame != NULL )
					{
						pFrame->SetMessageText( OLE2T(V_BSTR(pvaIn)) );
					}
				}
				else
				{
					hr = OLECMDERR_E_NOTSUPPORTED;
				}
				break;

			case OLECMDID_UPDATECOMMANDS:
				// MFC updates all other commands in it's idle so we don't bother forcing the update here
				{
					SetFontState();
				}


				break;

			case OLECMDID_SETTITLE:
				if (pvaIn && V_VT(pvaIn) == VT_BSTR)
				{
/*					CIstoolDoc* pDoc = GetDocument();
					ASSERT_VALID(pDoc);

					pDoc->SetTitle(OLE2T(V_BSTR(pvaIn)));*/
				}
				else
				{
					hr = OLECMDERR_E_NOTSUPPORTED;
				}
				break;

			default:
				hr = OLECMDERR_E_NOTSUPPORTED;
				break;
        }
    }
    else
    {
        hr = OLECMDERR_E_UNKNOWNGROUP;
    }
    return (hr);
}


BOOL CCEditView::CreateDocObject( TCHAR* pchPath )
{    

	//Create and initialize the site for the ActiveX Document
	m_pSite = new CSite( m_hWnd, this );

    if ( NULL == m_pSite )
	{
        return FALSE;
	}

    m_pSite->AddRef();  //So we can free with Release

    /*
     * Now tell the site to create an object in it using the filename
     * and the storage we opened.  The site will create a sub-storage
     * for the doc object's use.
     */

	// Ask the Site to Create the Activex Document
    if ( !m_pSite->Create(  pchPath ) )
	{
        return FALSE;
	}


    //We created the thing, now activate it with "Show"
    m_pSite->Activate( OLEIVERB_SHOW );

	// Now it is created and running let's connect up to a connection point
	m_pDocEvents = new CImpIDispatch( this, (IOleInPlaceFrame *)this );
	Connect();


    return TRUE;        
}


//////////////////////////////////////////////////////////////////////////
// Helper functions on IOleCommandTarget of the object

DWORD CCEditView::GetCommandStatus( ULONG ucmdID )
{
	DWORD dwReturn = 0;
	if ( m_pSite != NULL )
	{
		LPOLECOMMANDTARGET pCommandTarget = m_pSite->GetCommandTarget();
		if ( pCommandTarget != NULL )
		{
			HRESULT hr = S_OK;
			MSOCMD msocmd;
			msocmd.cmdID = ucmdID;
			msocmd.cmdf  = 0;

			hr = pCommandTarget->QueryStatus(&GUID_TriEditCommandGroup, 1, &msocmd, NULL);
			
			dwReturn = msocmd.cmdf;
		}
	}
	return dwReturn;
}

void CCEditView::ExecCommand( ULONG ucmdID )
{
	if ( m_pSite != NULL )
	{
		LPOLECOMMANDTARGET pCommandTarget = m_pSite->GetCommandTarget();

		if ( pCommandTarget != NULL )
		{
			HRESULT hr = S_OK;
		
			hr = pCommandTarget->Exec(&CMDSETID_Forms3,
						ucmdID,
						MSOCMDEXECOPT_DONTPROMPTUSER,
						NULL,
						NULL);
		}
	}

}


HRESULT CCEditView::HrExecCommand( ULONG ucmdID, VARIANT* pVarIn, VARIANT* pVarOut, BOOL bPromptUser )
{
	HRESULT hr = S_OK;

	if ( m_pSite != NULL )
	{
		LPOLECOMMANDTARGET pCommandTarget = m_pSite->GetCommandTarget();

		if ( pCommandTarget != NULL )
		{
			DWORD dwCmdOpt = 0;

			if (bPromptUser)
				dwCmdOpt = MSOCMDEXECOPT_PROMPTUSER;
			else
				dwCmdOpt = MSOCMDEXECOPT_DONTPROMPTUSER;

			hr = pCommandTarget->Exec(&GUID_TriEditCommandGroup,
						ucmdID,
						dwCmdOpt,
						pVarIn,
						pVarOut);
		}
	}

	return hr;
}


void CCEditView::ErrorMessage(HRESULT hr)
{
	void* pMsgBuf = NULL;

	::FormatMessage(
		FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
		NULL,
		hr,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR) &pMsgBuf,
		0,
		NULL);

	MessageBox((LPCTSTR)pMsgBuf);
	LocalFree(pMsgBuf);
}


/////////////////////////////////////////////////////////////////////////////
// CCEditView message handlers

void CCEditView::OnDestroy() 
{
	
	if ( m_pSite != NULL )
	{
		CSite *pSite = m_pSite;			//Prevents reentry
		m_pSite = NULL;

        pSite->Close( FALSE );	// Cleans up the storage and closes object

		ReleaseInterface(pSite);
	}

	CView::OnDestroy();
}


void CCEditView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	
	//Tell the site to tell the object.
	if ( NULL != m_pSite )
	{
    	m_pSite->UpdateObjectRects();
	}
}


void CCEditView::OnSetFocus(CWnd* pOldWnd) 
{
	CView::OnSetFocus(pOldWnd);
	
	// Sobald Editor den Focus erhält, darf es im Sheet den Text aktualisieren
	m_setback = true;

	// Give the focus to the ActiveX Document window
    if ( m_hWndObj != NULL )
	{
		CWnd *pwnd = CWnd::FromHandle(m_hWndObj);
		::SetFocus( m_hWndObj );
	}
}



BOOL CCEditView::OnEraseBkgnd(CDC* pDC) 
{
	// Prevent MFC from annoyingly erasing the background when it thinks it should
	//  by blocking the call to CView::OnEraseBkgnd

	return TRUE;
}

BOOL CCEditView::PreTranslateMessage(MSG* pMsg) 
{
	if ((pMsg->message != WM_MOUSEMOVE) && 
		(pMsg->message != WM_SHOWWINDOW) &&
		(pMsg->message != WM_ACTIVATE) &&
		(pMsg->message != WM_TIMECHANGE) &&
		(m_pSite != NULL) && 
		(m_setback)) {				
		SetTextBack();		// Text im Sheet aktualisieren
	}

	if ( NULL != m_pIOleIPActiveObject )
    {
        HRESULT     hr;

        hr = m_pIOleIPActiveObject->TranslateAccelerator( pMsg );

        //If the object translated the accelerator, we're done
        if ( NOERROR == hr )
		{
            return TRUE;
		}
    }

	
	return CView::PreTranslateMessage(pMsg);
}

void CCEditView::OnBgcolor() 
{
	CColorDialog* pColorDlg = new CColorDialog;
	if ( pColorDlg->DoModal() == IDOK )
	{
		SetBgColor( pColorDlg->GetColor() );
	}
	delete pColorDlg;
}


void CCEditView::SetBgColor( COLORREF color )
{

	IUnknown* lpUnk = m_pSite->GetObjectUnknown();

	if ( lpUnk != NULL )
	{
	    HRESULT         hr;

		// Then, request the "document" object from the object
		IHTMLDocument2* pHTMLDocument2;
		hr = lpUnk->QueryInterface(IID_IHTMLDocument2, (void **)&pHTMLDocument2);
		if ( SUCCEEDED( hr ) )
		{

			// translate the hex color into a string without using the CRT
			int idx;
			WCHAR			buff[8]=L"#000000";
			WCHAR           HEX[17]=L"0123456789ABCDEF";

			for (int i=0;i<3;i++)
			{
				idx = color&0xF;
				buff[2*i+2] = HEX[idx];
				color >>= 4;
				idx = color&0xF;
				buff[2*i+1] = HEX[idx];
				color >>= 4;
			}

			BSTR bstrColor = SysAllocString( buff );

			// Now, set the background color of the body to be equal to something
			VARIANT varColor;
			varColor.vt = VT_BSTR;
			varColor.bstrVal = bstrColor;
			hr = pHTMLDocument2->put_bgColor( varColor );
			pHTMLDocument2->Release();
		}
	}
}


void CCEditView::OnEditInserthtml() 
{
	CInsertHTMLDlg* pDlg = new CInsertHTMLDlg();
	pDlg->m_strHTML = "<B> Here's some <I>HTML</I> text</B>";

	if ( pDlg->DoModal() == IDOK )
	{
		IHTMLTxtRange *pRange= NULL;
		if (SUCCEEDED(HrGetRangeFromSelection(&pRange)))
		{
			BSTR bstrContent = pDlg->m_strHTML.AllocSysString();
			pRange->pasteHTML( bstrContent );
			::SysFreeString(bstrContent);
			pRange->Release();
		}
	}
	delete pDlg;	
}


void CCEditView::Connect() 
{
    HRESULT         hr;

	IUnknown* lpUnk = m_pSite->GetObjectUnknown();

	if ( lpUnk != NULL )
	{

		IConnectionPointContainer* pCPC;
		hr = lpUnk->QueryInterface(IID_IConnectionPointContainer, (void **)&pCPC);
		if (hr == S_OK)
		{
			hr = pCPC->FindConnectionPoint( DIID_HTMLDocumentEvents, &m_pConnectionPoint );
			if (hr == S_OK)
			{
				// Now we can advise the connectionpoint
				hr = m_pConnectionPoint->Advise( m_pDocEvents, &m_dwConnectCookie );

			}
			pCPC->Release();
		}
	}	
	SetOptions();
}


// Document Object Model helper functions

HRESULT CCEditView::HrGetDoc(IHTMLDocument2 **ppDoc)
{
	HRESULT         hr = E_FAIL;
	IUnknown* lpUnk = m_pSite->GetObjectUnknown();

	if ( lpUnk != NULL )
	{
		// Request the "document" object from the MSHTML
		hr = lpUnk->QueryInterface(IID_IHTMLDocument2, (void **)ppDoc);
	}

	return hr;
}



HRESULT CCEditView::HrGetBody(IHTMLBodyElement** ppBody)
{
	HRESULT hr = E_FAIL;
	IHTMLDocument2* pDoc = NULL;

	*ppBody = NULL;

	if (SUCCEEDED(HrGetDoc(&pDoc)))
	{
		IHTMLElement* pElement = NULL;

		hr = pDoc->get_body(&pElement);

		if (SUCCEEDED(hr))
		{
			IHTMLBodyElement* pBody = NULL;
			hr = pElement->QueryInterface(IID_IHTMLBodyElement, (void **) &pBody);

			if (SUCCEEDED(hr))
			{
				*ppBody = pBody;

				// don't release body - we are returning it
			}
			
			pElement->Release();
		}

		pDoc->Release();
	}

	return hr;
}


HRESULT CCEditView::HrGetRangeFromSelection(IHTMLTxtRange **ppRange)
{
    IHTMLSelectionObject    *pSel=0;
    IHTMLTxtRange           *pTxtRange=0;
    IDispatch               *pID=0;
    HRESULT                 hr=E_FAIL;

    if (ppRange == NULL)
        return E_INVALIDARG;

    *ppRange = NULL;

	IHTMLDocument2* pDoc = NULL;

	if (SUCCEEDED(HrGetDoc(&pDoc)))
	{
 
		if(pDoc)
		{
			pDoc->get_selection(&pSel);
			if (pSel)
			{
				pSel->createRange(&pID);
				if (pID)
				{
					hr = pID->QueryInterface(IID_IHTMLTxtRange, (LPVOID *)ppRange);
					pID->Release();
				}
				pSel->Release();
			}

			pDoc->Release();
		}

	}
    
	return hr;
}


HRESULT CCEditView::HrGetElementFromSelection(IHTMLElement **ppElement)
{
    IHTMLTxtRange           *pRange=0;
	IHTMLElement			*pElement=0;
    IDispatch               *pID=0;
    HRESULT                 hr=E_FAIL;

    if (ppElement== NULL)
        return E_INVALIDARG;


	if (SUCCEEDED(HrGetRangeFromSelection(&pRange)))
	{
		hr = pRange->parentElement(ppElement);

		pRange->Release();
	}
    
	return hr;
}


HRESULT CCEditView::HrGetTags()
{
    HRESULT	hr = S_OK;
    VARIANTARG varRange;
    LONG lLBound, lUBound, lIndex;
    BSTR  bstr=0;
    SAFEARRAY * psa = NULL;
	int i = 0;

	VariantInit(&varRange);

    varRange.vt = VT_ARRAY;
    varRange.parray = NULL;

	hr = HrExecCommand(IDM_TRIED_GETBLOCKFMTS, NULL, &varRange, FALSE);

    if(FAILED(hr))
        goto error;

    psa = V_ARRAY(&varRange);
    SafeArrayGetLBound(psa, 1, &lLBound);
    SafeArrayGetUBound(psa, 1, &lUBound);

    for (i=0, lIndex=lLBound; lIndex<=lUBound; lIndex++, i++)
    {
        SafeArrayGetElement(psa, &lIndex, &bstr);

		CString str(bstr);
		m_tags[i] = str;

        if(bstr)
        {
            SysFreeString(bstr);
            bstr = NULL;
        }
    }
	
	m_tagCount = i;

error:
    if(bstr)
        SysFreeString(bstr);

	VariantClear(&varRange);

    if(psa)
        SafeArrayDestroy(psa);

    return hr;
}

void CCEditView::MapTriEditCmd(UINT ID, cmdMap& cmd)
{
	static cmdMap cmdIdMap[] = {
		{ID_INSERT_PICTURE,					IDM_TRIED_IMAGE,		FALSE, TRUE, NULL, NULL},
		{ID_INSERT_ANCHOR,					IDM_TRIED_HYPERLINK,	FALSE, TRUE, NULL, NULL},
		{IDM_FORMAT_FONT,					IDM_TRIED_FONT,			FALSE, TRUE, NULL, NULL},
		{ID_FORMAT_ALIGN_LEFT,				IDM_TRIED_JUSTIFYLEFT,	FALSE, FALSE, NULL, NULL},
		{ID_FORMAT_ALIGN_RIGHT,				IDM_TRIED_JUSTIFYRIGHT,	FALSE, FALSE, NULL, NULL},
		{ID_FORMAT_ALIGN_CENTER,			IDM_TRIED_JUSTIFYCENTER,FALSE, FALSE, NULL, NULL},
		{ID_FORMAT_NUMBER,					IDM_TRIED_ORDERLIST,	FALSE, FALSE, NULL, NULL},
		{ID_FORMAT_BULLETS,					IDM_TRIED_UNORDERLIST,	FALSE, FALSE, NULL, NULL},
		{ID_FORMAT_INCREASEINDENT,			IDM_TRIED_INDENT,		FALSE, FALSE, NULL, NULL},
		{ID_FORMAT_DECREASEINDENT,			IDM_TRIED_OUTDENT,		FALSE, FALSE, NULL, NULL},
		{IDM_EDIT_UNDO,						IDM_TRIED_UNDO,			FALSE, FALSE, NULL, NULL},
		{IDM_EDIT_REDO,						IDM_TRIED_REDO,			FALSE, FALSE, NULL, NULL},
		{IDM_EDIT_DELETE,					IDM_TRIED_DELETE,		FALSE, FALSE, NULL, NULL},
		{IDM_EDIT_SELECTALL,				IDM_TRIED_SELECTALL,	FALSE, FALSE, NULL, NULL},
		{IDM_EDIT_FIND,						IDM_TRIED_FIND,			FALSE, TRUE, NULL, NULL},
		{IDM_EDIT_CUT,						IDM_TRIED_CUT,			FALSE, FALSE, NULL, NULL},
		{IDM_EDIT_COPY,						IDM_TRIED_COPY,			FALSE, FALSE, NULL, NULL},
		{IDM_EDIT_PASTE,					IDM_TRIED_PASTE,		FALSE, FALSE, NULL, NULL},
		{IDM_EDIT_SELECTALL,				IDM_TRIED_SELECTALL,	FALSE, FALSE, NULL, NULL},
		{ID_FMTBAR_BOLD,					IDM_TRIED_BOLD,			FALSE, FALSE, NULL, NULL},
		{ID_FMTBAR_ITALIC,					IDM_TRIED_ITALIC,		FALSE, FALSE, NULL, NULL},
		{ID_FMTBAR_UNDERLINE,				IDM_TRIED_UNDERLINE,	FALSE, FALSE, NULL, NULL},
		{IDM_FILE_PRINT,					IDM_TRIED_PRINT,		FALSE, FALSE, NULL, NULL},
		{IDM_FILE_PRINTPROMPTUSER,			IDM_TRIED_PRINT,		FALSE, TRUE, NULL, NULL},
		{ID_TABLE_INSERTTABLE,				IDM_TRIED_INSERTTABLE,	TRUE, FALSE, &CCEditView::GetTableArg, NULL},
		{ID_TABLE_INSERTROW,				IDM_TRIED_INSERTROW,	FALSE, FALSE, NULL, NULL},
		{ID_TABLE_INSERTCOL,				IDM_TRIED_INSERTCOL,	FALSE, FALSE, NULL, NULL},
		{ID_TABLE_DELETEROWS,				IDM_TRIED_DELETEROWS,	FALSE, FALSE, NULL, NULL},
		{ID_TABLE_DELETECOLS,				IDM_TRIED_DELETECOLS,	FALSE, FALSE, NULL, NULL},
		{ID_TABLE_MERGECELLS,				IDM_TRIED_MERGECELLS,	FALSE, FALSE, NULL, NULL},
		{ID_TABLE_SPLITCELL,				IDM_TRIED_SPLITCELL,	FALSE, FALSE, NULL, NULL},
		{ID_TABLE_INSERTCELL,				IDM_TRIED_INSERTCELL,	FALSE, FALSE, NULL, NULL},
		{ID_TABLE_DELETECELLS,				IDM_TRIED_DELETECELLS,	FALSE, FALSE, NULL, NULL},
		{ID_2D_MAKE_ABSOLUTE,				IDM_TRIED_MAKE_ABSOLUTE,FALSE, FALSE, NULL, NULL},
		{ID_2D_LOCK_ELEMENT,				IDM_TRIED_LOCK_ELEMENT,	FALSE, FALSE, NULL, NULL},
		{ID_2D_SEND_TO_BACK,				IDM_TRIED_SEND_TO_BACK,	FALSE, FALSE, NULL, NULL},
		{ID_2D_SEND_TO_FRONT,				IDM_TRIED_SEND_TO_FRONT,FALSE, FALSE, NULL, NULL},
		{ID_2D_SEND_BACKWARD,				IDM_TRIED_SEND_BACKWARD,FALSE, FALSE, NULL, NULL},
		{ID_2D_SEND_FORWARD,				IDM_TRIED_SEND_FORWARD,	FALSE, FALSE, NULL, NULL},
		{ID_2D_SEND_BEHIND_1D,				IDM_TRIED_SEND_BEHIND_1D, FALSE, FALSE, NULL, NULL},
		{ID_2D_SEND_FRONT_1D,				IDM_TRIED_SEND_FRONT_1D,FALSE, FALSE, NULL, NULL},
		{ID_2D_CONSTRAIN,					IDM_TRIED_CONSTRAIN,	TRUE, FALSE, &CCEditView::GetConstrainArg, NULL},
		{ID_2D_NUDGE_ELEMENT,				IDM_TRIED_NUDGE_ELEMENT,TRUE, FALSE, &CCEditView::GetNudgeArg, &CCEditView::ClearVariantLPPOINT},
		{ID_2D_SET_ALIGNMENT,				IDM_TRIED_SET_ALIGNMENT,TRUE, FALSE, &CCEditView::GetAlignmentArg, &CCEditView::ClearVariantLPPOINT},
	};

	cmd.id = ID;
	cmd.cmd = -1;

	for (int i=0; i < sizeof(cmdIdMap)/sizeof(cmdMap); ++i)
	{
		if (ID == cmdIdMap[i].id)
		{
			cmd = cmdIdMap[i];
			return;
		}
	}

}

void CCEditView::OnTriEditCommand(UINT nID)
{
	HRESULT hr = S_OK;
	cmdMap cmd;
	VARIANT varIn;
	LPVARIANT pVarIn = NULL;
	BOOL bContinue = FALSE;

	if ((nID >= ID_TRIEDIT_CMD_START && nID <= ID_TRIEDIT_CMD_END) || 
		((nID >= IDM_EDIT_CUT) && (nID <= IDM_EDIT_DELETE)))
	{

		MapTriEditCmd(nID, cmd);

		if (-1 != cmd.cmd)
		{
			if (cmd.hasInputArg)
			{
				pVarIn = &varIn;
				VariantInit(pVarIn);
				bContinue = (this->*(cmd.getInputArg))(pVarIn);

				if (!bContinue) // operation was canceled
					return;
			}

			if (FAILED(hr = HrExecCommand(cmd.cmd, pVarIn, NULL, cmd.promptUser)) 
				&& cmd.cmd != IDM_TRIED_PRINT && cmd.promptUser)	// We need this because MSHTML returns error if Print dialog is canceled 
			{
				ErrorMessage(hr);
			}

			if (cmd.hasInputArg && cmd.clearInputArg != NULL)
			{
				pVarIn = &varIn;
				(this->*(cmd.clearInputArg))(pVarIn);
			}
		}
	}
}


void CCEditView::OnUpdateTriEditUI(CCmdUI* pCmdUI)
{
	DWORD dwStatus = 0;
	cmdMap cmd;

	MapTriEditCmd(pCmdUI->m_nID, cmd);

	// Get UI state from TriEdit if message ID maps to TriEdit command and
	if (-1 != cmd.cmd )
		dwStatus = GetCommandStatus(cmd.cmd);


	// Handle any IDs not mapped in MapIdToCommand that
	// we want to set UI state on

	if (-1 == cmd.cmd)
	{
	}
	else // let TriEdit tell us UI state
	{
		switch(pCmdUI->m_nID)
		{
		
		case ID_FORMAT_ALIGN_LEFT:
			// This enables/disables the Format->Alignment popup menu 
			// this requires special case because popups don't have IDs.
			// Use the following test to determine if its the pop CmdUI handler
			// or the first item in the popup.
			if (pCmdUI->m_pSubMenu != NULL && pCmdUI->m_pMenu != NULL)
			{
				// its the popup menu CmdUI handler
				BOOL bEnable = ((dwStatus & OLECMDF_ENABLED) == OLECMDF_ENABLED );

				pCmdUI->m_pMenu->EnableMenuItem(pCmdUI->m_nIndex,
					MF_BYPOSITION | (bEnable ? MF_ENABLED : (MF_DISABLED | MF_GRAYED)));
				return;
			
			}
			break;

		default:
			break;
		}

		pCmdUI->SetCheck( (dwStatus & OLECMDF_LATCHED) == OLECMDF_LATCHED );
		pCmdUI->Enable( (dwStatus & OLECMDF_ENABLED) == OLECMDF_ENABLED );	
	}
}


void CCEditView::OnFontNameChange() 
{
	INT nIndex = 0;
	CString fontName;
	VARIANT va;

	nIndex = GetMainFrame()->m_wndStyleBarHTML.m_fontNameCombo.GetCurSel();
	GetMainFrame()->m_wndStyleBarHTML.m_fontNameCombo.GetLBText(nIndex, fontName);

	VariantInit(&va);

	va.vt = VT_BSTR;
	va.bstrVal = fontName.AllocSysString();

	HrExecCommand(IDM_TRIED_FONTNAME, &va, NULL, FALSE);
}


void CCEditView::OnFontSizeChange() 
{
	VARIANT va;
	CString fontSizeStr;
	int selIndex = 0;
	
	selIndex = GetMainFrame()->m_wndStyleBarHTML.m_fontSizeCombo.GetCurSel();

	if (selIndex != CB_ERR)
	{
		VariantInit(&va);

		va.vt = VT_I4;
		va.lVal = selIndex+1;  // -2 through +4

		HrExecCommand(IDM_TRIED_FONTSIZE, &va, NULL, FALSE);	
	}
}


void CCEditView::SetFontState()
{
	VARIANT va;
	DWORD dwFontNameStatus = 0;
	DWORD dwFontSizeStatus = 0;
	CComboBox* pFontNameBox = &(GetMainFrame()->m_wndStyleBarHTML.m_fontNameCombo);
	CComboBox* pFontSizeBox = &(GetMainFrame()->m_wndStyleBarHTML.m_fontSizeCombo);

	ASSERT(pFontNameBox);
	ASSERT(pFontSizeBox);

	dwFontNameStatus = GetCommandStatus( IDM_TRIED_FONTNAME );
	dwFontSizeStatus = GetCommandStatus( IDM_TRIED_FONTSIZE );

	pFontNameBox->EnableWindow(dwFontNameStatus & OLECMDF_ENABLED);
	pFontSizeBox->EnableWindow(dwFontSizeStatus & OLECMDF_ENABLED);

	if (dwFontNameStatus & OLECMDF_NINCHED)
	{
		pFontNameBox->SetCurSel(-1);
	}
	else if (dwFontNameStatus & OLECMDF_ENABLED)
	{

		VariantInit(&va);
		CString fontName;

		HrExecCommand(IDM_TRIED_FONTNAME, NULL, &va, FALSE);
		fontName = va.bstrVal;

		for (int i=0; i < pFontNameBox->GetCount(); ++i)
		{
			CString itemStr;

			pFontNameBox->GetLBText(i, itemStr);

			if (itemStr && itemStr == fontName)
			{
				pFontNameBox->SetCurSel(i);
				break;
			}
		}
	}
	else
	{
		pFontNameBox->SetCurSel(-1);
	}

	if (dwFontSizeStatus & OLECMDF_NINCHED)
	{
		pFontSizeBox->SetCurSel(-1);
	}
	else if (dwFontSizeStatus & OLECMDF_ENABLED)
	{

		VariantInit(&va);

		HrExecCommand(IDM_TRIED_FONTSIZE, NULL, &va, FALSE);

		if (va.vt == VT_I4 && va.lVal >= 1)
		{
			pFontSizeBox->SetCurSel(va.lVal-1);
		}
	}
	else
	{
		pFontSizeBox->SetCurSel(-1);
	}

}


void CCEditView::UpdateTagMenuState(CMenu* pMenu)
{
	VARIANT va;

	VariantInit(&va);
    va.vt = VT_BSTR;
    va.bstrVal = NULL;
    
    HrExecCommand(IDM_TRIED_BLOCKFMT, NULL, &va, FALSE);

    if(va.bstrVal)
    {
		CString currentFormat(va.bstrVal);
	
        if(va.vt == VT_BSTR)
           SysFreeString(va.bstrVal);

		for (UINT i=0; i < m_tagCount; ++i)
		{
			if (currentFormat == m_tags[i])
			{
				pMenu->CheckMenuRadioItem(0, m_tagCount, i, MF_BYPOSITION);
				break;
			}
		}
    }

}


void CCEditView::OnFmtbarTBNotify(NMHDR* pNMHDR, LRESULT* pResult)
{
	TBNOTIFY* pTBNotify = (TBNOTIFY*) pNMHDR;

	switch(pTBNotify->iItem)
	{
	case ID_FMTBAR_TAGMENU:
		ShowFmtbarTagMenu();
		break;

	case ID_FMTBAR_COLORMENU:
		ShowFmtbarColorMenu();
		break;

	default:
		break;
	}
}

void CCEditView::ShowFmtbarTagMenu()
{
	if (!m_tagCount)
		HrGetTags();

	CTagMenu tagMenu(m_tags, m_tagCount);
	
	UpdateTagMenuState(&tagMenu);
	
	CRect rect;
	GetMainFrame()->m_wndStyleBarHTML.GetItemRect(3, &rect);
	GetMainFrame()->m_wndStyleBarHTML.ClientToScreen(&rect);


	tagMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON, rect.left, rect.bottom, this);
}


void CCEditView::ShowFmtbarColorMenu()
{
	/*CColorMenu colorMenu(ID_COLOR0);
	CRect rect;

	GetMainFrame()->m_wndStyleBarHTML.GetItemRect(8, &rect);
	GetMainFrame()->m_wndStyleBarHTML.ClientToScreen(&rect);

	UpdateColorMenuState(&colorMenu);

	colorMenu.TrackPopupMenu(TPM_LEFTALIGN|TPM_LEFTBUTTON,rect.left,rect.bottom, this);
	*/
	OnColorMenu(0);
}



void CCEditView::OnTagMenu(UINT nID)
{
	if (nID >= IDM_TAGMENU_BASE && nID <= IDM_TAGMENU_BASE + m_tagCount)
	{
		VARIANT va;
		UINT	i = nID - IDM_TAGMENU_BASE;

		if (!m_tagCount)
			HrGetTags();

		VariantInit(&va);

		va.vt = VT_BSTR;
		va.bstrVal = m_tags[i].AllocSysString();
		
		HrExecCommand(IDM_TRIED_BLOCKFMT, &va, NULL, FALSE);
	}
}


void CCEditView::OnColorMenu(UINT nID)
{
	//if (nID >= ID_COLOR0 && nID <= ID_COLOR16)
	//{
		VARIANT va;
		VariantInit(&va);
		//CColorMenu colorMenu(ID_COLOR0);
		CColorDialog cd;
		if (cd.DoModal() == IDOK) {

			va.vt = VT_I4;
			va.lVal= cd.GetColor();//::GetColor(&colorMenu, nID);
		
			HrExecCommand(IDM_TRIED_FORECOLOR, &va, NULL, FALSE);
		}
	//}
	/*
	if (nID >= ID_COLOR0 && nID <= ID_COLOR16)
	{
		VARIANT va;
		VariantInit(&va);
		CColorMenu colorMenu(ID_COLOR0);

		va.vt = VT_I4;
		va.lVal= CColorMenu::GetColor(&colorMenu, nID);
		
		HrExecCommand(IDM_TRIED_FORECOLOR, &va, NULL, FALSE);
	}*/
}


void CCEditView::OnBgColorMenu(UINT nID)
{
	if (nID >= ID_BGCOLOR0 && nID <= ID_BGCOLOR16)
	{
		CColorMenu colorMenu(ID_BGCOLOR0);

		SetBgColor(CColorMenu::GetColor(&colorMenu, nID));	
		m_pColorMenu->m_idCurent = nID;
	}
}


void CCEditView::UpdateColorMenuState(CMenu* pMenu)
{
	VARIANT va;
	
	VariantInit(&va);
    va.vt = VT_I4;
    va.lVal= -1;
    
    if (FAILED(HrExecCommand(IDM_TRIED_FORECOLOR, NULL, &va, FALSE)))
		return;

    if(VT_I4 == va.vt && -1 != va.lVal)
    {
		for (UINT i=0; i < 16; ++i)
		{
			COLORREF cref = CColorMenu::GetColor((CColorMenu*) pMenu, i+ID_COLOR0);

			if((va.lVal &0x00ffffff) == (LONG) cref)
			{
				pMenu->CheckMenuRadioItem(0, 16, i, MF_BYPOSITION);
				break;
			}
		}

    }
}


void CCEditView::OnUpdateFormatStyle(CCmdUI* pCmdUI) 
{
	DWORD dwStatus = 0;
	BOOL bEnable = FALSE;
	CTagMenu* pTagMenu = NULL;

	dwStatus = GetCommandStatus(IDM_TRIED_BLOCKFMT);
	bEnable = ((dwStatus & OLECMDF_ENABLED) == OLECMDF_ENABLED);

	if (!m_tagCount)
		HrGetTags();

	pTagMenu = new CTagMenu(m_tags, m_tagCount);

	ASSERT(pTagMenu);

	if (pCmdUI->m_pMenu)
	{
		pCmdUI->m_pMenu->ModifyMenu(pCmdUI->m_nID, MF_BYCOMMAND | MF_POPUP, (UINT) pTagMenu->m_hMenu, _T("Style"));
		pTagMenu->Detach();
	}
	delete pTagMenu;
	pCmdUI->Enable(bEnable);
}


void CCEditView::OnUpdateFormatStyleTagMenu(CCmdUI* pCmdUI) 
{
	DWORD dwStatus = 0;
	BOOL bEnable = FALSE;

	if (FALSE == pCmdUI->m_pMenu)
		return;

	dwStatus = GetCommandStatus(IDM_TRIED_BLOCKFMT);
	bEnable = ((dwStatus & OLECMDF_ENABLED) == OLECMDF_ENABLED);

	// Test if its the popup menu
    if (pCmdUI->m_pSubMenu != NULL)
	{
        pCmdUI->m_pMenu->EnableMenuItem(pCmdUI->m_nIndex,
            MF_BYPOSITION | 
                (bEnable ? MF_ENABLED : (MF_DISABLED | MF_GRAYED)));
	}
	else
	{
		if (bEnable)
		{
			if (!m_tagCount)
				HrGetTags();

			UpdateTagMenuState(pCmdUI->m_pMenu);
		}

	}
}


void CCEditView::OnUpdateFmtbarColormenu(CCmdUI* pCmdUI) 
{
	DWORD dwStatus = GetCommandStatus(IDM_TRIED_FORECOLOR);
	pCmdUI->Enable( (dwStatus & OLECMDF_ENABLED) == OLECMDF_ENABLED );	
}


void CCEditView::OnUpdateFmtbarTagmenu(CCmdUI* pCmdUI) 
{
	DWORD dwStatus = GetCommandStatus(IDM_TRIED_BLOCKFMT);
	pCmdUI->Enable( (dwStatus & OLECMDF_ENABLED) == OLECMDF_ENABLED );	
}

void CCEditView::OnUpdateFmtbarBold(CCmdUI* pCmdUI) 
{
	DWORD dwStatus = GetCommandStatus(IDM_TRIED_BLOCKFMT);
	pCmdUI->Enable( (dwStatus & OLECMDF_ENABLED) == OLECMDF_ENABLED );	
}

void CCEditView::OnUpdateFormatBackgroundColor(CCmdUI* pCmdUI) 
{
	CColorMenu* pColorMenu = NULL;

	if (FALSE == pCmdUI->m_pMenu)
		return;

	pCmdUI->m_pMenu->ModifyMenu(pCmdUI->m_nID, MF_BYCOMMAND | MF_POPUP, (UINT) m_pColorMenu->m_hMenu, _T("Color"));

	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
	
}


void CCEditView::OnUpdateBgColorMenu(CCmdUI* pCmdUI) 
{
	if (FALSE == pCmdUI->m_pMenu)
		return;

	// Test if its the popup menu
    if (pCmdUI->m_pSubMenu != NULL)
	{
        pCmdUI->m_pMenu->EnableMenuItem(pCmdUI->m_nIndex, MF_BYPOSITION | MF_ENABLED);
	}
}


void CCEditView::OnViewOptions() 
{
	CPropertySheet dlgPropertySheet(AFX_IDS_APP_TITLE);
	COptFilterPage filterPage;
	COptGlyphPage glyphPage;
	COptMiscPage miscPage;
	COptUIActivationPage uiActPage;

	dlgPropertySheet.AddPage(&glyphPage);
	dlgPropertySheet.AddPage(&uiActPage);
	dlgPropertySheet.AddPage(&filterPage);
	dlgPropertySheet.AddPage(&miscPage);

	if (dlgPropertySheet.DoModal() == IDOK)
	{
		SetOptions();
		//GetDocument()->SetModifiedFlag();
		//GetDocument()->UpdateAllViews(NULL);
	}	
}


void CCEditView::SetOptions()
{
	/*
	// Mit Standardwerten vorbesetzen, da Optionen-Pages entfernt
	*/

	HRESULT hr = S_OK;
	VARIANT varIn;

	VariantInit(&varIn);
	
	// ui activation options
	V_VT(&varIn) = VT_BOOL;
	V_BOOL(&varIn) = false;
	hr = HrExecCommand(IDM_TRIED_ACTIVATEDTCS, &varIn, NULL, FALSE);

	V_VT(&varIn) = VT_BOOL;
	V_BOOL(&varIn) = false;
	hr = HrExecCommand(IDM_TRIED_ACTIVATEACTIVEXCONTROLS, &varIn, NULL, FALSE);

	V_VT(&varIn) = VT_BOOL;
	V_BOOL(&varIn) = false;
	hr = HrExecCommand(IDM_TRIED_ACTIVATEAPPLETS, &varIn, NULL, FALSE);

	// Filter-Options
	/*((CHTMLEditApp*) AfxGetApp())->GetOptions().m_filterDTCs = true;
	((CHTMLEditApp*) AfxGetApp())->GetOptions().m_filterASP = true;
	((CHTMLEditApp*) AfxGetApp())->GetOptions().m_filterRetainFormatting = true;
	*/
	// glyph display options

	VariantInit(&varIn);

	V_VT(&varIn) = VT_BOOL;
	V_BOOL(&varIn) = false;
	hr = HrExecCommand(IDM_TRIED_SHOWDETAILS, &varIn, NULL, FALSE);
	m_bGlyphs = FALSE;

	// misc options
	VariantInit(&varIn);

	V_VT(&varIn) = VT_BOOL;
	V_BOOL(&varIn) = true;
	hr = HrExecCommand(IDM_TRIED_SHOWBORDERS, &varIn, NULL, FALSE);

}

LPTSTR CCEditView::SaveAsDialog(TCHAR *tcpath, size_t size) 
{
	OPENFILENAME ofn;   // structure with initialization data
	TCHAR tcFilter[] = TEXT("HTML files (*.htm)\0*.HTM\0All Files (*.*)\0*.*\0\0" );

	CIstoolApp* pApp = (CIstoolApp*)AfxGetApp();
	LPTSTR tspath = _tcsrchr((TCHAR*)LPCTSTR(pApp->m_strPath), (TCHAR)'\\');
	if (tspath)
		_tcsncpy(tcpath, tspath + 1, size);

	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner  = m_hWnd;
	ofn.lpstrFilter  = tcFilter;
	ofn.lpstrCustomFilter  = NULL;
	ofn.nFilterIndex  = 0;
	ofn.lpstrFile = tcpath;
	ofn.nMaxFile  = size;
	ofn.lpstrFileTitle = NULL;
	ofn.lpstrInitialDir = NULL;
	ofn.lpstrDefExt    = LPCTSTR(".HTM");
	ofn.lpstrTitle  = NULL;
	ofn.Flags   = OFN_CREATEPROMPT|OFN_HIDEREADONLY|OFN_OVERWRITEPROMPT|OFN_PATHMUSTEXIST;
	if (GetSaveFileName(&ofn))
	{
		pApp->m_strPath = ofn.lpstrFile;
		return ofn.lpstrFile;
	}
	else
		return NULL;
}

void CCEditView::OnFileSaveAsWithFilter() 
{
	TCHAR tcpath[256] = TEXT("Test.htm");

	SaveAsDialog(tcpath, sizeof(tcpath)/sizeof(tcpath[0]));
	if (tcpath)
		m_pSite->SaveWithFilter(tcpath);	
}

void CCEditView::OnFileSaveAs() 
{
	TCHAR tcpath[256] = TEXT("Test.htm");

	SaveAsDialog(tcpath, sizeof(tcpath)/sizeof(tcpath[0]));
	if (tcpath)
	{
		m_pSite->Save(tcpath);
		CIstoolDoc* pDoc = GetDocument();
		ASSERT_VALID(pDoc);

		pDoc->SetTitle(tcpath);
	}
}

void CCEditView::OnUpdateFileSaveas(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CCEditView::OnUpdateFileSaveasFileWithFilter(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_fFilterIn);
}


BOOL CCEditView::GetTableArg(LPVARIANT pVarIn)
{
	BOOL result					= FALSE;
	HRESULT hr					= S_OK;
	UINT i						= 0;
	SAFEARRAY FAR* psa			= NULL;
	SAFEARRAYBOUND rgsabound[1] = {0};
	LONG ix[1]					= {0};
	VARIANT varElem;

	CInsertTableDlg* pDlg = new CInsertTableDlg();
	pDlg->m_strCaption = _T("Here's A Table");
	pDlg->m_strTableTagAttrs = _T("BORDER=1 BGCOLOR=black");
	pDlg->m_strCellTagAttrs = _T("BGCOLOR=white");
	pDlg->m_uiRows = 2;
	pDlg->m_uiCols = 2;

	if ( pDlg->DoModal() == IDOK )
	{
		result = TRUE;

		rgsabound[0].lLbound = 0;
		rgsabound[0].cElements = 5;

		psa = SafeArrayCreate(VT_VARIANT, 1, rgsabound);	
		ASSERT(psa);

		if(NULL == psa)
			return FALSE;

		VariantInit(pVarIn);
		V_VT(pVarIn) = VT_ARRAY;
		V_ARRAY(pVarIn) = psa;

		i=0;

		// elmement 1: number of rows
		ix[0] = i;
		VariantInit(&varElem);
		V_VT(&varElem) = VT_I4;
		V_I4(&varElem) = pDlg->m_uiRows;
		hr = SafeArrayPutElement(psa, ix, &varElem);
		VariantClear(&varElem);
		++i;

		// elmement 2: number of columns
		ix[0] = i;
		VariantInit(&varElem);
		V_VT(&varElem) = VT_I4;
		V_I4(&varElem) = pDlg->m_uiCols;
		hr = SafeArrayPutElement(psa, ix, &varElem);
		VariantClear(&varElem);
		++i;

		// elmement 3: table tag attributes
		ix[0] = i;
		VariantInit(&varElem);
		V_VT(&varElem) = VT_BSTR;
		if (pDlg->m_strTableTagAttrs.IsEmpty())
			V_BSTR(&varElem) = NULL;
		else
			V_BSTR(&varElem) = pDlg->m_strTableTagAttrs.AllocSysString();
		hr = SafeArrayPutElement(psa, ix, &varElem);
		VariantClear(&varElem);
		++i;

		// elmement 4: cell attributes
		ix[0] = i;
		VariantInit(&varElem);
		V_VT(&varElem) = VT_BSTR;
		if (pDlg->m_strCellTagAttrs.IsEmpty())
			V_BSTR(&varElem) = NULL;
		else
			V_BSTR(&varElem) = pDlg->m_strCellTagAttrs.AllocSysString();
		hr = SafeArrayPutElement(psa, ix, &varElem);
		VariantClear(&varElem);
		++i;

		// elmement 5: table caption
		if (!pDlg->m_strCaption.IsEmpty())
		{
			ix[0] = i;
			VariantInit(&varElem);
			V_VT(&varElem) = VT_BSTR;
			V_BSTR(&varElem) = pDlg->m_strCaption.AllocSysString();
			hr = SafeArrayPutElement(psa, ix, &varElem);
			VariantClear(&varElem);
			++i;
		}
	}

	delete pDlg;

	return result;
}


BOOL CCEditView::GetNudgeArg(LPVARIANT pVarIn)
{
	BOOL result					= FALSE;
	HRESULT hr					= S_OK;

	CNudgeDlg* pDlg = new CNudgeDlg();
	pDlg->m_uiX = 0;
	pDlg->m_uiY = 0;

	if ( pDlg->DoModal() == IDOK )
	{
		result = TRUE;
		LPPOINT lpPoint = new POINT;
		lpPoint->x = pDlg->m_uiX;
		lpPoint->y = pDlg->m_uiY;

		VariantInit(pVarIn);
		V_VT(pVarIn) = VT_BYREF;
		V_BYREF(pVarIn) = lpPoint;
	}

	delete pDlg;

	return result;
}

BOOL CCEditView::GetAlignmentArg(LPVARIANT pVarIn)
{
	BOOL result					= FALSE;
	HRESULT hr					= S_OK;

	CAlignDlg* pDlg = new CAlignDlg();
	pDlg->m_uiX = m_uiX;
	pDlg->m_uiY = m_uiY;

	if ( pDlg->DoModal() == IDOK )
	{
		result = TRUE;
		LPPOINT lpPoint = new POINT;
		m_uiX = lpPoint->x = pDlg->m_uiX;
		m_uiY = lpPoint->y = pDlg->m_uiY;

		VariantInit(pVarIn);
		V_VT(pVarIn) = VT_BYREF;
		V_BYREF(pVarIn) = lpPoint;
	}

	delete pDlg;

	return result;
}


BOOL
CCEditView::GetConstrainArg(LPVARIANT pVarIn)
{
	HRESULT hr					= S_OK;

	VariantInit(pVarIn);
	V_VT(pVarIn) = VT_BOOL;

	m_fConstrain = !m_fConstrain;

	if (m_fConstrain)
		V_BOOL(pVarIn) = VARIANT_TRUE;
	else
		V_BOOL(pVarIn) = VARIANT_FALSE;

	return TRUE;
}


void 
CCEditView::ClearVariantLPPOINT(LPVARIANT pVarIn)
{
	ASSERT(V_VT(pVarIn) == VT_BYREF);
	ASSERT(V_BYREF(pVarIn) != NULL);

	if (V_VT(pVarIn) == VT_BYREF && V_BYREF(pVarIn) != NULL)
		delete V_BYREF(pVarIn);
}

void CCEditView::OnViewFormatbar() 
{
	CMainFrame* pFrame = (CMainFrame *)GetTopLevelFrame();	
	CControlBar* pBar = pFrame->GetFrmtToolBar();
	if (pBar)
		pFrame->ShowControlBar(pBar, (pBar->GetStyle() & WS_VISIBLE) == 0, FALSE);
}

void CCEditView::OnUpdateViewFormatbar(CCmdUI* pCmdUI) 
{
	CMainFrame* pFrame = (CMainFrame *)GetTopLevelFrame();	
	CControlBar* pBar = pFrame->GetFrmtToolBar();
	if (pBar != NULL)
	{
		pCmdUI->SetCheck((pBar->GetStyle() & WS_VISIBLE) != 0);
		return;
	}
	pCmdUI->ContinueRouting();	
}

void CCEditView::OnViewObjectbar() 
{
	CMainFrame* pFrame = (CMainFrame *)GetTopLevelFrame();	
	CControlBar* pBar = pFrame->GetObjectToolBar();
	if (pBar)
		pFrame->ShowControlBar(pBar, (pBar->GetStyle() & WS_VISIBLE) == 0, FALSE);	
}

void CCEditView::OnUpdateViewObjectbar(CCmdUI* pCmdUI) 
{
	CMainFrame* pFrame = (CMainFrame *)GetTopLevelFrame();	
	CControlBar* pBar = pFrame->GetObjectToolBar();
	if (pBar != NULL)
	{
		pCmdUI->SetCheck((pBar->GetStyle() & WS_VISIBLE) != 0);
		return;
	}
	pCmdUI->ContinueRouting();	
}

void CCEditView::OnInsertScript() 
{
	CInsertScriptDlg* pDlg = new CInsertScriptDlg();
	CString strPos = "BeforeEnd";
	pDlg->m_strScript = "Insert your script here:";

	if ( pDlg->DoModal() == IDOK )
	{
		IHTMLElement *pElement= NULL;
		if (SUCCEEDED(HrGetElementFromSelection(&pElement)))
		{
			CString strScript = (!pDlg->m_bVB) ? 
				("&nbsp<script Language=JScript>\n<!-- \n" + pDlg->m_strScript + "\n//  -->\n</script>")
				: ("&nbsp<script Language=VBScript>\n<!-- \n" + pDlg->m_strScript + "\n'  -->\n</script>");
			BSTR bstrPos = strPos.AllocSysString();
			BSTR bstrContent = strScript.AllocSysString();
			pElement->insertAdjacentHTML( bstrPos, bstrContent );
			::SysFreeString(bstrPos);
			::SysFreeString(bstrContent);
			pElement->Release();
		}
	}
	delete pDlg;	
}


void CCEditView::OnFileSave() 
{
	m_pSite->Save(NULL);
}


void CCEditView::OnUpdateFileSave(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

/////////////////////////////////////////////////////////////////////////////
//	Setzen des Quellcodes der HTML-Ansicht (wird vom Sheet aufgerufen)
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		str			Neuer HTML-Code
/////////////////////////////////////////////////////////////////////////////
void CCEditView::SetSource(CString str)
{
	if (!m_pSite) return;

	IHTMLDocument2 *pDoc = NULL;
	IHTMLElement *p = NULL;

	HRESULT hr;
	BSTR pstr = str.AllocSysString();

	hr = HrGetDoc(&pDoc);
 	if (SUCCEEDED(hr)) {
		hr = pDoc->get_body(&p);
		if (SUCCEEDED(hr)) {
			hr = p->put_innerHTML(pstr);
			p->Release();
		}
		pDoc->Release();
	}
	::SysFreeString(pstr);
}


/////////////////////////////////////////////////////////////////////////////
//	Text zurück in das Sheet schreiben
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		---
/////////////////////////////////////////////////////////////////////////////
void CCEditView::SetTextBack()
{
	if (m_bViewDisabled) return;
	CItemSheet*	pSheet;

	// Überprüfung, ob alle Pointer gültig
	CIstoolDoc  *pIstoolDoc = GetDocument();
	pSheet = pIstoolDoc->m_pRightView->m_pArtikelView->m_pSheet;
	if (!pSheet) return;


	IHTMLDocument2 *pDoc = NULL;
	IHTMLElement *p = NULL;

	HRESULT hr;

	hr = HrGetDoc(&pDoc);
 	if (SUCCEEDED(hr)) {
		hr = pDoc->get_body(&p);
		if (SUCCEEDED(hr)) {
			BSTR pstr;

			hr = p->get_innerHTML(&pstr);
			p->Release();

			_bstr_t textneu(pstr, false); //typ wandeln

			CString sheettext = pSheet->GetText();
			BSTR bstr_sheettext = sheettext.AllocSysString();
	
			_bstr_t textalt(bstr_sheettext, false); //typ wandeln
			if (textneu != textalt)  //Bei Unterschied updaten 
				pSheet->SetText(pstr);

			::SysFreeString(pstr);
			::SysFreeString(bstr_sheettext);

		}
		pDoc->Release();
	}



}

void CCEditView::ContextMenu(POINT *pPoint)
{
	// Aufrufreihenfolge: 
	// ------------------
	// CImpIDocHostUIHandler::ShowContextMenu 
	// CSite::ContextMenu
	// CHTMLEditView::ContextMenu
	CMenu m;
	CPoint p = (CPoint)*pPoint;
	m.LoadMenu(IDR_CONTEXTMENU);

	//if (!m_bShowEigenschaften)
	m.EnableMenuItem(IDM_EIGENSCHAFTEN, MF_DISABLED | MF_GRAYED | MF_BYCOMMAND);

	m.GetSubMenu(0)->TrackPopupMenu(0, p.x, p.y, this);
}

void CCEditView::OnSharedCommand(UINT nID) {
	OnTriEditCommand(nID);
}

void CCEditView::OnShowGlyphs() {
	VARIANTARG varIn;

	m_bGlyphs = !m_bGlyphs;
	
	// misc options
	VariantInit(&varIn);

	V_VT(&varIn) = VT_BOOL;
	V_BOOL(&varIn) = m_bGlyphs;
	HRESULT hr = HrExecCommand(IDM_TRIED_SHOWDETAILS, &varIn, NULL, FALSE);
}

void CCEditView::OnUpdateShowGlyphs(CCmdUI* pCmdUI) {
	DWORD dwStatus = GetCommandStatus(IDM_TRIED_SHOWDETAILS);
	if ( (dwStatus & OLECMDF_ENABLED) == OLECMDF_ENABLED ) {
		pCmdUI->Enable(1);
		pCmdUI->SetCheck(m_bGlyphs);
	}
}