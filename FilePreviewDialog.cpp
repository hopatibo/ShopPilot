// FilePreviewDialog.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "FilePreviewDialog.h"
#include "webbrowser.h"
#include ".\filepreviewdialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFilePreviewDialog

IMPLEMENT_DYNAMIC(CFilePreviewDialog, CFileDialog)

CFilePreviewDialog::CFilePreviewDialog(BOOL bOpenFileDialog, LPCTSTR lpszDefExt, LPCTSTR lpszFileName,
		DWORD dwFlags, LPCTSTR lpszFilter, CWnd* pParentWnd) :
		CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd)
{
	// Ohne das hier wird die OnInitDialog nicht aufgerufen und somit auch das WebBrowserCtrl nicht initialisiert.
	m_bVistaStyle = false;

	// benutze IDD_CUSTOM_TEMPLATE1
	bFirstResize = TRUE;			
	m_ofn.Flags |= OFN_ENABLETEMPLATE | OFN_ENABLESIZING | OFN_EXPLORER/* | OFN_ENABLEHOOK*/;

	m_ofn.hInstance = AfxGetResourceHandle();

	m_ofn.lpTemplateName = MAKEINTRESOURCE(IDD_FDPREVIEW_TEMPL);
	
	// Initialisierung der Daten
	wb2 = NULL;

}


BEGIN_MESSAGE_MAP(CFilePreviewDialog, CFileDialog)
	//{{AFX_MSG_MAP(CFilePreviewDialog)
	//}}AFX_MSG_MAP
	ON_WM_SIZE()
END_MESSAGE_MAP()

BOOL CFilePreviewDialog::OnInitDialog() 
{
	CFileDialog::OnInitDialog();

// Webbrowser-Control mit id IDC_EXPLORER aus Luft erzeugen

	wb2 = new CWebBrowser;
	CRect r;
	GetWindowRect(&r);
	ScreenToClient(&r);
	r.bottom -= 10;
	r.top = r.bottom - 300;
	r.left += 10;
	r.right -= 25;
	BOOL ret = wb2->Create(NULL, "IE_Control", WS_CHILD|WS_VISIBLE , r, this, IDC_EXPLORER);
	return TRUE;
}

void CFilePreviewDialog::OnFileNameChange()
{
// navigiere das Explorer-Control zur Datei

	CString fullPath;
	if (!initalfile.IsEmpty()) {
       fullPath = initalfile;
	   initalfile ="";
	}
	else fullPath = GetPathName();

	CFileStatus status;
	if( CFile::GetStatus( fullPath, status ) )   // static function
    {   // test if directory
		if (status.m_attribute & 0x10) fullPath = "about:blank";
	
    } else fullPath = "about:blank";

	long flags=
		navNoHistory       |
		navNoReadFromCache |
		navNoWriteToCache  ;
    
	wb2->Navigate( fullPath, COleVariant(flags), NULL, NULL, NULL);
}


BEGIN_EVENTSINK_MAP(CFilePreviewDialog, CFileDialog)
    //{{AFX_EVENTSINK_MAP(CFilePreviewDialog)
	ON_EVENT(CFilePreviewDialog, IDC_EXPLORER, 250 /* BeforeNavigate2 */, OnBeforeNavigate2Explorer2, VTS_DISPATCH VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PBOOL)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CFilePreviewDialog::OnBeforeNavigate2Explorer2(LPDISPATCH pDisp, VARIANT FAR* URL, VARIANT FAR* Flags, VARIANT FAR* TargetFrameName, VARIANT FAR* PostData, VARIANT FAR* Headers, BOOL FAR* Cancel) 
{
// haben wir ein gültiges Document ?	
	LPDISPATCH  wbdoc=wb2->GetDocument();
	if ( !wb2 ) 
		*Cancel = TRUE;
	else
		*Cancel = FALSE;
}


INT_PTR CFilePreviewDialog::DoModal()
{
	return CFileDialog::DoModal();
}

void CFilePreviewDialog::OnSize(UINT nType, int cx, int cy)
{
	ResizeBrowser();
	CFileDialog::OnSize(nType, cx, cy);
}

void CFilePreviewDialog::ResizeBrowser(void)
{
	if (bFirstResize) 
	{	// Beim ersten Mal nicht zeichnen, da gerade der richtige 
		// Wert in InitDialog gesetzt wurde
		bFirstResize = FALSE;
		return;
	}
	CRect r;
	GetWindowRect(&r);
	ScreenToClient(&r);
	r.bottom -= 40;
	r.top = r.bottom - 300;
	r.left += 10;
	r.right -= 25;
	wb2->MoveWindow(&r);
}
