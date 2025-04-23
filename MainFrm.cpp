// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "istool.h"
#include "TabView.h"
#include "IstoolMview.h"
#include "shop.h"
#include "VisualForms/VFView.h"

#include "HTMLView.h"
#include "IstoolAuftrListView_Std.h"
#include "IstoolKundenSView.h"
#include "IstoolKipListView.h"
#include "IstoolMVMerch.h"
#include "IstoolRVKip.h"
#include "MainFrm.h"
#include "Splash.h"
#include "istooldoc.h"
#include "pilotini.h"


// Neu seit: HTML-Editor
#include "HTMLEditor/crtview.h"
#include "istoolrightview.h"
#include "resource.h"
#include "artikeloptionenview.h"
#include "istoolrvsubkat.h"
#include "IstoolRVKunden.h"
#include "istoolrvorder.h"
#include "istoolrvmerch.h"
#include "viewtabelem.h"
#include "FilesMView.h"
#include ".\istoolrvkunden.h"


typedef HRESULT (CALLBACK *ULPSHOW)(HWND hwndParent,         
    IMoniker *  pMk,                     
    VARIANT *   pvarArgIn,               
    TCHAR *     pchOptions,              
    VARIANT *   pvarArgOut               
);
// Ende neu

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CmyDialogBar
void CMyDialogBar::initOnOffline(BOOL online) {
	CComboBox* co = (CComboBox*) GetDlgItem(IDC_ONOFFLINE);
	if (online) co->SetCurSel(1);
	else co->SetCurSel(0);
	co->UpdateData(false);
};

BOOL CMyDialogBar::getOnOffline() {
	CComboBox* co = (CComboBox*) GetDlgItem(IDC_ONOFFLINE);
	int index =	co->GetCurSel();
	if (index) return TRUE;
	return FALSE;
}

void* CMyDialogBar::GetSubCatPtr() {
	CComboBox* co = (CComboBox*) GetDlgItem(IDC_SUBKATALOG);
	int index = co->GetCurSel();
	if (index != CB_ERR) return co->GetItemDataPtr(index);
	else return NULL;
}

int CMyDialogBar::insertCombo(void *ptr,CString text) {
	CComboBox* co = (CComboBox*) GetDlgItem(IDC_SUBKATALOG);
	int index = co->InsertString(-1,text);
	co->SetItemDataPtr(index,ptr);
	return index;
}


void CMyDialogBar::RemoveAll() {
	CComboBox* co = (CComboBox*) GetDlgItem(IDC_SUBKATALOG);
	co->ResetContent();
	co->Clear();
	co->UpdateData(false);
}

void CMyDialogBar::SetSelect(int index) {
	CComboBox* co = (CComboBox*) GetDlgItem(IDC_SUBKATALOG);
	co->SetCurSel(index);
	co->UpdateData(false);
}


void CMyDialogBar::SetSelect(void* ptr) {
	CComboBox* co = (CComboBox*) GetDlgItem(IDC_SUBKATALOG);
	int c = co->GetCount();
	for (int i=0; i < c ; ++i) {
		if (ptr==co->GetItemDataPtr(i)) {
			co->SetCurSel(i);
			break;
		}
	}
	co->UpdateData(false);
}


void CMyDialogBar::RenameSubcat(void *ptr) {
	CComboBox* co = (CComboBox*) GetDlgItem(IDC_SUBKATALOG);

	int c = co->GetCount();
	// löschen
	int i;
	for ( i=0; i < c ; ++i) {
		if (ptr==co->GetItemDataPtr(i)) {
			co->DeleteString(i);
			break;
		}
	}
	CString nr;
	nr.Format("%2d - %s (%s)",((CSubCatalog*)ptr)->subcatid,((CSubCatalog*)ptr)->name,((CSubCatalog*)ptr)->langname);

	int index = co->InsertString(i,nr);
	co->SetItemDataPtr(index,ptr);
	co->SetCurSel(index);

	co->UpdateData(false);
}


void CMyDialogBar::RemoveSubcat(void *ptr) {
	CComboBox* co = (CComboBox*) GetDlgItem(IDC_SUBKATALOG);
	int c = co->GetCount();
	for (int i=0; i < c ; ++i) {
		if (ptr==co->GetItemDataPtr(i)) {
			co->DeleteString(i);
			break;
		}
	}
	co->Clear(); //Editfeld löschen
	co->UpdateData(false);
}



/////////////////////////////////////////////////////////////////////////////
// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_SIZING()
	ON_COMMAND(ID_TAB_KATALOG, OnShowKatalog)
	ON_COMMAND(ID_TAB_AUFTRAG, OnShowAuftrag)
	ON_COMMAND(ID_TAB_STATISTIK, OnShowStatistik)
	ON_COMMAND(ID_TAB_EXPLORER, OnShowExplorer)
	ON_COMMAND(ID_TAB_SUBKAT, OnShowSubkat)
	//}}AFX_MSG_MAP
	ON_UPDATE_COMMAND_UI (ID_INDICATOR_SCRL, OnUpdatePane )

END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
	0
};

/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{
	// Neu seit: HTMLEditor
	m_nXPos = 0;
	m_nYPos = 0;
	m_curRView = -1;
	m_nView1 = -1;
	m_nView2 = -1;
	m_nView3 = -1;
	m_nView4 = -1;
	m_nView5 = -1;
	m_nView6 = -1;
	m_nView7 = -1;
	m_nView8 = -1;
	m_nView10 = -1;
	m_nView11 = -1;
	m_nView12 = -1;
	m_nView13 = -1;
	m_nView14 = -1;
	// Ende neu
}

CMainFrame::~CMainFrame()
{
	return;
}

void CMainFrame::OnUpdatePane(CCmdUI *pCmdUI)  {
	pCmdUI->Enable(TRUE);
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE 
		| CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS 
		| CBRS_FLYBY /*| CBRS_SIZE_DYNAMIC*/) ||  
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME)) 
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	// buttons size: 16
	// bitmaps:
	// enabled - IDB_TOOLBAR_NORMAL
	// hovered - IDB_TOOLBAR_HOT
	// disabled - IDB_TOOLBAR_DISABLED
	// transparent color RGB(255, 0, 255)
	m_wndToolBar.LoadTCToolBar(20, IDB_TOOLBAR_MAIN,IDB_TOOLBAR_MAIN,
								IDB_TOOLBAR_MAIN_INACTIVE, RGB(255,255,255));

	m_wndToolBar.GetToolBarCtrl().SetStyle(TBSTYLE_TRANSPARENT);
	m_wndToolBar.GetToolBarCtrl().SetExtendedStyle(TBSTYLE_EX_DRAWDDARROWS);
	DWORD dwStyle = m_wndToolBar.GetButtonStyle(m_wndToolBar.CommandToIndex(ID_START_BROWSER));
	dwStyle |= TBSTYLE_DROPDOWN;
	m_wndToolBar.SetButtonStyle(m_wndToolBar.CommandToIndex(ID_START_BROWSER), dwStyle);

	if (!m_wndDlgBar.Create(this, IDR_MAINFRAME, 
		  WS_CHILD | WS_VISIBLE 
		| CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS 
		| CBRS_FLYBY , AFX_IDW_DIALOGBAR))
	{
		TRACE0("Dialogleiste konnte nicht erstellt werden\n");
		return -1;		// Fehler bei Erstellung
	}
	((CIstoolApp*)AfxGetApp())->m_wndDlgBar = &m_wndDlgBar;
	// | WS_VISIBLE

	if (!m_wndExtToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE 
		| CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS 
		| CBRS_FLYBY) ||
			!m_wndExtToolBar.LoadToolBar(IDR_EXTTOOLBAR))
	/*if (!m_wndExtToolBar.CreateEx(this) ||
		!m_wndExtToolBar.LoadToolBar(IDR_EXTTOOLBAR))*/
	{
		TRACE0("Symbolleiste konnte nicht erstellt werden\n");
		return -1;      // Fehler bei Erstellung
	}

	// Neu seit: HTMLEditor
	if (!m_wndObjToolBarHTML.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE 
		| CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS 
		| CBRS_FLYBY) ||
			!m_wndObjToolBarHTML.LoadToolBar(IDR_OBJTOOLBAR))
	{
		TRACE0("Symbolleiste konnte nicht erstellt werden\n");
		return -1;      // Fehler bei Erstellung
	}

	if (!CreateStyleBar())
	{
		TRACE0("Failed to create stylebar\n");
		return -1;      // fail to create
	}
	// Ende neu

	SetVFTBStatus(FALSE);

	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	m_wndExtToolBar.SetWindowText(_T("VisualForms"));
	
	EnableDocking(CBRS_ALIGN_ANY);

	m_wndExtToolBar.EnableDocking(CBRS_ALIGN_ANY);
	m_wndDlgBar.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	// Neu seit: HTMLEditor
	m_wndObjToolBarHTML.EnableDocking(CBRS_ALIGN_ANY);
	m_wndStyleBarHTML.EnableDocking(CBRS_ALIGN_ANY);
	// Ende neu
	
	DockControlBar(&m_wndToolBar);
	DockControlBarLeftOf((CToolBar*)&m_wndDlgBar, (CToolBar*)&m_wndToolBar);
	DockControlBarLeftOf((CToolBar*)&m_wndExtToolBar, (CToolBar*)&m_wndDlgBar);
	// Neu seit:HTMLEditor
	DockControlBar((CToolBar*)&m_wndStyleBarHTML);
	DockControlBarLeftOf((CToolBar*)&m_wndObjToolBarHTML, (CToolBar*)&m_wndStyleBarHTML);
	// Ende neu

	CString test = Cpilotini::GetSPilotProfileString("Toolbars", "HTML-Toolbars", "True");
	if (test.CompareNoCase("False") == 0) {
		EnableFormatToolbar(false);
	} else {
		((CIstoolApp*)AfxGetApp())->m_toolbarStates.HTMLToolbar = true;
	}

	test = Cpilotini::GetSPilotProfileString("Toolbars", "StatusBar", "True");
	if (test.CompareNoCase("False") == 0) {
		EnableStatusBar(false);
	} else {
		((CIstoolApp*)AfxGetApp())->m_toolbarStates.Statusleiste = true;
	}

	test = Cpilotini::GetSPilotProfileString("Toolbars", "MainToolbars", "True");
	if (test.CompareNoCase("False") == 0) {
		EnableMainToolbar(false);
	} else {
		((CIstoolApp*)AfxGetApp())->m_toolbarStates.MainToolbar = true;
	}

	// CG: Die folgende Zeile wurde von der Komponente "Begrüßungsbildschirm" hinzugefügt.
	CSplashWnd::ShowSplashScreen(this);
	return 0;

}

BOOL CMainFrame::OnCreateClient( LPCREATESTRUCT /*lpcs*/,
	CCreateContext* pContext)
{
	// create a splitter with 1 row, 3 columns
	if (!m_wndSplitter.CreateStatic(this, 1, 3))
	{
		TRACE0("Failed to CreateStaticSplitter\n");
		return FALSE;
	}

	int x_left = atoi(Cpilotini::GetSPilotProfileString("windowpos","catx"));
	int x_mid = atoi(Cpilotini::GetSPilotProfileString("windowpos","articlex"));
	int x_right = atoi(Cpilotini::GetSPilotProfileString("windowpos","htmlx"));

	int y = 0;

	m_wndSplitter.SetColumnInfo( 0, 200, 0 );    // Set ideal and minimum size to 100
	m_wndSplitter.SetColumnInfo( 1, 300, 0 );    // Set ideal and minimum size to 100
	m_wndSplitter.SetColumnInfo( 2, 300, 0 );    // Set ideal and minimum size to 100
	// add the first splitter pane - the default view in column 0

	if (!m_wndSplitter.CreateView(0, 0,
		pContext->m_pNewViewClass,
		CSize(x_left,y),pContext))

	{
error:
		TRACE0("Failed to create first pane\n");
		AfxMessageBox("Fehler beim Anlegen der Views"); 
		return FALSE;
	}

	// add the second splitter pane - an input view in column 1
	m_nView1 = m_wndSplitter.AddView(0, 1, CSize(x_mid,y), RUNTIME_CLASS(CIstoolMView), pContext);
	if (m_nView1 != MF_VIEW_ISTOOLMVIEW) goto error;
	m_nView2 = m_wndSplitter.AddView(0, 1, CSize(x_mid,y), RUNTIME_CLASS(CIstoolAuftrListView_Std), pContext);
	if (m_nView2 != MF_VIEW_ISTOOLAUFTRSVIEW) goto error;
	m_nView3 = m_wndSplitter.AddView(0, 1, CSize(x_mid,y), RUNTIME_CLASS(CIstoolKundenSView), pContext);
	if (m_nView3 != MF_VIEW_ISTOOLKUNDENSVIEW) goto error;
	m_nView4 = m_wndSplitter.AddView(0, 1, CSize(x_mid,y), RUNTIME_CLASS(CVFView), pContext);
	if (m_nView4 != MF_VIEW_VFVIEW) goto error;
	m_nView9 = m_wndSplitter.AddView(0, 1, CSize(x_mid,y), RUNTIME_CLASS(CFilesMView), pContext);
	if (m_nView9 != MF_VIEW_FILESMVIEW) goto error;

	// CDiagrammView* pView = (CDiagrammView*)m_wndSplitter.GetView(m_nView4);
	// pView->m_pIstoolDoc = 
	// HTML-Ansicht Spalte 3
	// Neu seit: HTMLEditor
	m_nView5 = m_wndSplitter.AddView(0, 2, CSize(x_right,y), RUNTIME_CLASS(CIstoolRightView), pContext);
	if (m_nView5 != MF_VIEW_RIGHTVIEW) goto error;
	m_nView6 = m_wndSplitter.AddView(0, 2, CSize(x_right,y), RUNTIME_CLASS(CHTMLView), pContext);
	if (m_nView6 != MF_VIEW_HTMLVIEW) goto error;
	m_nView7 = m_wndSplitter.AddView(0, 2, CSize(x_right,y), RUNTIME_CLASS(CIstoolRVSubkat), pContext);
	if (m_nView7 != MF_VIEW_RIGHTVIEWSUBKAT) goto error;
	m_nView8 = m_wndSplitter.AddView(0, 2, CSize(x_right,y), RUNTIME_CLASS(CIstoolRVKunden), pContext);
	if (m_nView8 != MF_VIEW_RIGHTVIEWKUNDEN) goto error;
	m_nView10 = m_wndSplitter.AddView(0, 2, CSize(x_right,y), RUNTIME_CLASS(CIstoolRVOrder), pContext);
	if (m_nView10 != MF_VIEW_RIGHTVIEWORDER) goto error;
	// Ende neu

	m_nView11 = m_wndSplitter.AddView(0, 2, CSize(x_right,y), RUNTIME_CLASS(CIstoolRVMerch), pContext);
	if (m_nView11 != MF_VIEW_RIGHTVIEWMERCH) goto error;

	m_nView12 = m_wndSplitter.AddView(0, 1, CSize(x_mid,y), RUNTIME_CLASS(CIstoolMVMerch), pContext);
	if (m_nView12 != MF_VIEW_ISTOOLMVMERCH) goto error;

	m_nView13 = m_wndSplitter.AddView(0, 2, CSize(x_right,y), RUNTIME_CLASS(CIstoolRVKip), pContext);
	if (m_nView13 !=MF_VIEW_RIGHTVIEWKIP) goto error;

	m_nView14 = m_wndSplitter.AddView(0, 1, CSize(x_mid,y), RUNTIME_CLASS(CIstoolKipListView), pContext);
	if (m_nView14 != MF_VIEW_ISTOOLKIPVIEW) goto error;

	CTabView* pLeftPaneView     = (CTabView*)   m_wndSplitter.GetPane(0,0);

	// activate the left view
	SetActiveView((CView*)m_wndSplitter.GetPane(0,0));
	SwitchViews(MF_VIEW_ISTOOLMVIEW); //default Mid View
	// Neu seit: HTMLEditor
	SwitchViews(MF_VIEW_HTMLVIEW);    // default RightView;
	// Ende neu

	// Neu seit: HTMLEditor
	// Hier die Tabs einfügen, zum Umschalten des rechten Views
	// (HTML-View / Artikelansicht)
	pMFRAME->m_rViewTab.DelAllTabs();
	pMFRAME->m_rViewTab.AddElem("Artikel", pMFRAME->GetView(MF_VIEW_RIGHTVIEW), MF_VIEW_RIGHTVIEW);
	pMFRAME->m_rViewTab.AddElem("Subkatalog-Artikel", pMFRAME->GetView(MF_VIEW_RIGHTVIEWSUBKAT), MF_VIEW_RIGHTVIEWSUBKAT);
	pMFRAME->m_rViewTab.AddElem("Kunden", pMFRAME->GetView(MF_VIEW_RIGHTVIEWKUNDEN), MF_VIEW_RIGHTVIEWKUNDEN);
	pMFRAME->m_rViewTab.AddElem("Auftrag", pMFRAME->GetView(MF_VIEW_RIGHTVIEWORDER), MF_VIEW_RIGHTVIEWORDER);
	pMFRAME->m_rViewTab.AddElem("Händler", pMFRAME->GetView(MF_VIEW_RIGHTVIEWMERCH), MF_VIEW_RIGHTVIEWMERCH);
	pMFRAME->m_rViewTab.AddElem("KIP", pMFRAME->GetView(MF_VIEW_RIGHTVIEWKIP), MF_VIEW_RIGHTVIEWKIP);
	pMFRAME->m_rViewTab.AddElem("LiveView", pMFRAME->GetView(MF_VIEW_HTMLVIEW), MF_VIEW_HTMLVIEW);

	pMFRAME->m_rViewTab.SetElemStatus(MF_VIEW_HTMLVIEW, VTE_ACTIVE);
	pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
	// Ende neu


	return TRUE;
}


BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	int cx = atoi(Cpilotini::GetSPilotProfileString("windowpos","main_dx")); 
	int cy = atoi(Cpilotini::GetSPilotProfileString("windowpos","main_dy"));

	cs.cx = (cx ? cx : 800);
	cs.cy = (cy ? cy : 600);

	cs.x = atoi(Cpilotini::GetSPilotProfileString("windowpos","main_x"));
	cs.y = atoi(Cpilotini::GetSPilotProfileString("windowpos","main_y"));

	DWORD dwStyles = atoi(Cpilotini::GetSPilotProfileString("windowpos","main_styles"));
	if (dwStyles) {
		cs.style = dwStyles;
	}
	
	return CFrameWnd::PreCreateWindow(cs);
}

#include "itemsheet.h"
void CMainFrame::SwitchViews(int viewNumber)
{
	int test = MF_VIEW_HTMLVIEW;
	CTabView* pLeftPaneView     = (CTabView*)   m_wndSplitter.GetPane(0,0);
	ASSERT(pLeftPaneView);
	// Speichern beim Verlassen der Artikelansicht? (ahe)
	if (m_curRView == MF_VIEW_RIGHTVIEW) {
		if (pLeftPaneView->GetDocument()) {
			if (pLeftPaneView->GetDocument()->m_pRightView) {
				if (pLeftPaneView->GetDocument()->m_pRightView->m_pArtikelView) {
					if (pLeftPaneView->GetDocument()->m_pRightView->m_pArtikelView->m_pSheet) {
						CArtikelOptionenView* pView = pLeftPaneView->GetDocument()->m_pRightView->m_pArtikelView;
						// Test ob letzte Aktion vom Explorer ausging
						if (pView->m_iCalledBy == pView->calledBy::ExplorerView) {
							
						} else {
							CItem * pItem = pLeftPaneView->GetDocument()->m_pRightView->m_pArtikelView->m_pSheet->GetItem();
							int index = pLeftPaneView->GetDocument()->m_pRightView->m_pArtikelView->m_index;
							int action = pLeftPaneView->GetDocument()->m_pRightView->m_pArtikelView->m_action;
							CPage* editpage = pLeftPaneView->GetDocument()->m_pRightView->m_pArtikelView->m_editpage;
							CItem *save = pLeftPaneView->GetDocument()->m_pRightView->m_pArtikelView->m_save;

							pLeftPaneView->GetDocument()->m_pRightView->m_pArtikelView->UpdatePropSheet(pItem, index, action, editpage, save);
						}
					}
				}
			}
		}
	}

	CVFView* pDiaView = NULL;
	switch (viewNumber)
	{
		case MF_VIEW_ISTOOLMVIEW:
			m_wndSplitter.ShowView(MF_VIEW_ISTOOLMVIEW);
			SetVFTBStatus(FALSE);
			break;
		case MF_VIEW_ISTOOLAUFTRSVIEW:
			m_wndSplitter.ShowView(MF_VIEW_ISTOOLAUFTRSVIEW);
			SetVFTBStatus(FALSE);
			break;
		case MF_VIEW_ISTOOLKIPVIEW:
			m_wndSplitter.ShowView(MF_VIEW_ISTOOLKIPVIEW);
			SetVFTBStatus(FALSE);
			break;
		case MF_VIEW_ISTOOLKUNDENSVIEW:
			m_wndSplitter.ShowView(MF_VIEW_ISTOOLKUNDENSVIEW);
			SetVFTBStatus(FALSE);
			break;
		case MF_VIEW_ISTOOLMVMERCH:
			m_wndSplitter.ShowView(MF_VIEW_ISTOOLMVMERCH);
			SetVFTBStatus(FALSE);
			break;
		case MF_VIEW_VFVIEW:
			SetVFTBStatus(TRUE);
			pDiaView = (CVFView*)m_wndSplitter.GetView(MF_VIEW_VFVIEW);
			pLeftPaneView     = (CTabView*)   m_wndSplitter.GetPane(0,0);
			pDiaView->m_pForms = &pLeftPaneView->GetDocument()->myforms;
			pDiaView->m_pPages = &pLeftPaneView->GetDocument()->mypages;
			pDiaView->m_pLines = &pLeftPaneView->GetDocument()->m_VisualFormsLinien;
			pDiaView->m_pSeiten = &pLeftPaneView->GetDocument()->m_VisualFormsSeiten;
			pDiaView->m_pTexts = &pLeftPaneView->GetDocument()->m_VisualFormsTexte;
			pDiaView->m_pIstoolDoc = (CIstoolDoc*)pLeftPaneView->GetDocument();
			pDiaView->ReloadAll();
			m_wndSplitter.ShowView(MF_VIEW_VFVIEW);
			break;
		case MF_VIEW_RIGHTVIEW:	if (m_curRView == MF_VIEW_RIGHTVIEW) return;
			m_wndSplitter.ShowView(MF_VIEW_RIGHTVIEW);
			m_curRView = MF_VIEW_RIGHTVIEW;
			break;
		case MF_VIEW_HTMLVIEW:	if (m_curRView == MF_VIEW_HTMLVIEW) return;
			m_wndSplitter.ShowView(MF_VIEW_HTMLVIEW);
			m_curRView = MF_VIEW_HTMLVIEW;
			break;
		case MF_VIEW_RIGHTVIEWSUBKAT:	if (m_curRView == MF_VIEW_RIGHTVIEWSUBKAT) return;
			m_wndSplitter.ShowView(MF_VIEW_RIGHTVIEWSUBKAT);
			m_curRView = MF_VIEW_RIGHTVIEWSUBKAT;
			break;
		case MF_VIEW_RIGHTVIEWKUNDEN:	if (m_curRView == MF_VIEW_RIGHTVIEWKUNDEN) return;
			m_wndSplitter.ShowView(MF_VIEW_RIGHTVIEWKUNDEN);
			m_curRView = MF_VIEW_RIGHTVIEWKUNDEN;
			break;
		case  MF_VIEW_RIGHTVIEWKIP: if (m_curRView == MF_VIEW_RIGHTVIEWKIP) return;
			m_wndSplitter.ShowView(MF_VIEW_RIGHTVIEWKIP);
			m_curRView = MF_VIEW_RIGHTVIEWKIP;
			break;
		case MF_VIEW_FILESMVIEW:		if (m_curRView == MF_VIEW_FILESMVIEW) return;
			m_wndSplitter.ShowView(MF_VIEW_FILESMVIEW);
			//m_curRView = MF_VIEW_FILESMVIEW;
			break;
		case MF_VIEW_RIGHTVIEWORDER:	if (m_curRView == MF_VIEW_RIGHTVIEWORDER) return;
			m_wndSplitter.ShowView(MF_VIEW_RIGHTVIEWORDER);
			m_curRView = MF_VIEW_RIGHTVIEWORDER;
			break;
		case MF_VIEW_RIGHTVIEWMERCH:	if (m_curRView == MF_VIEW_RIGHTVIEWMERCH) return;
			m_wndSplitter.ShowView(MF_VIEW_RIGHTVIEWMERCH);
			m_curRView = MF_VIEW_RIGHTVIEWMERCH;
			break;
	}
	if (m_curRView >= MF_VIEW_RIGHTVIEW)
		m_rViewTab.SwitchedTo(m_curRView);
}

CView* CMainFrame::GetRightPaneView() {
	return (CView*) m_wndSplitter.GetPane(0,2);
}

CView* CMainFrame::GetView(int id) {
	return (CView*) m_wndSplitter.GetView(id);
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers


BOOL CMainFrame::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) 
{
	return CFrameWnd::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}

void CMainFrame::OnSize(UINT nType, int cx, int cy) 
{
	CFrameWnd::OnSize(nType, cx, cy);
}

// Toolbar für VisualForms (nicht)anzeigen
void CMainFrame::SetVFTBStatus(BOOL enabled)
{
	if (m_wndExtToolBar.m_hWnd == 0) return;
	ShowControlBar(&m_wndExtToolBar, enabled, FALSE);
}

// Neu seit: HTMLEditor
// Toolbar für HTMLEditor (nicht)anzeigen
//DEL void CMainFrame::SetHTML_TB(BOOL enabled)
//DEL {
//DEL 	/*if (m_wndObjToolBarHTML.m_hWnd && ((CIstoolApp*)AfxGetApp())->m_bFormatToolbarVisible) 
//DEL 		ShowControlBar(&m_wndObjToolBarHTML, enabled, FALSE);
//DEL 	if (m_wndStyleBarHTML.m_hWnd && ((CIstoolApp*)AfxGetApp())->m_bFormatToolbarVisible) 
//DEL 		ShowControlBar(&m_wndStyleBarHTML, enabled, FALSE);*/
//DEL }
// Ende neu

void CMainFrame::DockControlBarLeftOf(CToolBar* Bar, CToolBar* LeftOf)
{
	CRect rect;
	DWORD dw;
	UINT n;
	
	// get MFC to adjust the dimensions of all docked ToolBars
	// so that GetWindowRect will be accurate
	RecalcLayout(TRUE);
	
	LeftOf->GetWindowRect(&rect);
	rect.OffsetRect(1,0);
	dw=LeftOf->GetBarStyle();
	n = 0;
	n = (dw&CBRS_ALIGN_TOP) ? AFX_IDW_DOCKBAR_TOP : n;
	n = (dw&CBRS_ALIGN_BOTTOM && n==0) ? AFX_IDW_DOCKBAR_BOTTOM : n;
	n = (dw&CBRS_ALIGN_LEFT && n==0) ? AFX_IDW_DOCKBAR_LEFT : n;
	n = (dw&CBRS_ALIGN_RIGHT && n==0) ? AFX_IDW_DOCKBAR_RIGHT : n;
	
	// When we take the default parameters on rect, DockControlBar will dock
	// each Toolbar on a seperate line. By calculating a rectangle, we
	// are simulating a Toolbar being dragged to that location and docked.
	DockControlBar(Bar,n,&rect);
}

// Neu seit: HTMLEditor
// AB HIER FUNCS VON HTMLEDITOR
INT CALLBACK NEnumFontNameProc(LOGFONT *plf, TEXTMETRIC *ptm, INT nFontType, LPARAM lParam)
{
	CComboBox* comboBox = (CComboBox*) lParam;

	comboBox->AddString(plf->lfFaceName);

	return TRUE;
}


BOOL CMainFrame::CreateStyleBar()
{
	CRect rect;
	const int nDropHeight = 200;

static int nFontSizes[] = 
	{8, 10, 12, 14, 18, 24, 36};


	if (!m_wndStyleBarHTML.Create(this) ||
		!m_wndStyleBarHTML.LoadToolBar(IDR_STYLES))
	{
		TRACE0("Failed to create stylebar\n");
		return FALSE;       // fail to create
	}

	CToolBarCtrl& tbCtrl = m_wndStyleBarHTML.GetToolBarCtrl();
	tbCtrl.ModifyStyle(0, TBSTYLE_FLAT);

	m_wndStyleBarHTML.SetBarStyle(m_wndStyleBarHTML.GetBarStyle()
		| CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS 
		| CBRS_FLYBY);

	// Create the font name combo box
	m_wndStyleBarHTML.SetButtonInfo(0, ID_FMTBAR_FONTNAME, TBBS_SEPARATOR, 150);

	// Design guide advises 12 pixel gap between combos and buttons
	m_wndStyleBarHTML.GetItemRect(0, &rect);
	rect.top = 0;
	rect.bottom = rect.top + nDropHeight;
	if (!m_wndStyleBarHTML.m_fontNameCombo.Create(
			CBS_DROPDOWN|WS_VSCROLL|CBS_SORT |WS_VISIBLE|WS_TABSTOP,
			rect, &m_wndStyleBarHTML, ID_FMTBAR_FONTNAME))
	{
		TRACE0("Failed to create combo-box\n");
		return FALSE;
	}

	//  Fill the combo box
	::EnumFontFamilies(GetDC()->m_hDC, (LPTSTR) NULL, (FONTENUMPROC)NEnumFontNameProc, (LPARAM)&(m_wndStyleBarHTML.m_fontNameCombo));

	// Create the fontsize combo box
	m_wndStyleBarHTML.SetButtonInfo(1, ID_FMTBAR_FONTSIZE, TBBS_SEPARATOR, 50);

	m_wndStyleBarHTML.GetItemRect(1, &rect);
	rect.top = 0;
	rect.bottom = rect.top + nDropHeight;
	rect.left += 5;
	if (!m_wndStyleBarHTML.m_fontSizeCombo.Create(
			CBS_DROPDOWNLIST|WS_VISIBLE|WS_TABSTOP,
			rect, &m_wndStyleBarHTML, ID_FMTBAR_FONTSIZE))
	{
		TRACE0("Failed to create combo-box\n");
		return FALSE;
	}

	CString str;
	for (int i = 0; i < sizeof(nFontSizes)/sizeof(int); i++)
	{
		str.Format(_T("%d"), nFontSizes[i]);
		m_wndStyleBarHTML.m_fontSizeCombo.AddString(str);
	}

	// set dropdown style on tag format button and font color button
	m_wndStyleBarHTML.SetButtonStyle(3, TBSTYLE_DROPDOWN);
	m_wndStyleBarHTML.SetButtonStyle(8, TBSTYLE_DROPDOWN);

	m_wndStyleBarHTML.m_font.Attach(GetStockObject(DEFAULT_GUI_FONT));
	m_wndStyleBarHTML.m_fontNameCombo.SetFont(&m_wndStyleBarHTML.m_font);
	m_wndStyleBarHTML.m_fontSizeCombo.SetFont(&m_wndStyleBarHTML.m_font);

	m_wndStyleBarHTML.m_fontNameCombo.SetCurSel(-1);
	m_wndStyleBarHTML.m_fontSizeCombo.SetCurSel(-1);

	return TRUE;
}


void CStyleBar::OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHdnler)
{
	CMainFrame* pFrame = (CMainFrame*) pTarget;

	CToolBar::OnUpdateCmdUI(pTarget, bDisableIfNoHdnler);
	
	if (pFrame->GetParentFrame())
	{
		CView* pView = pFrame->GetActiveView();

		if (!pView)
		{
			m_fontNameCombo.SetCurSel(-1);
			m_fontSizeCombo.SetCurSel(-1);

			m_fontNameCombo.EnableWindow(FALSE);
			m_fontSizeCombo.EnableWindow(FALSE);
		}
	}
}

LRESULT CCEditToolBar::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
      // the toolbar common control does not handle these messages well
      // if the WS_VISIBLE style is not turned on under Windows 95

      DWORD style = GetStyle();

		if (message == TB_DELETEBUTTON || message == TB_INSERTBUTTON)
		{
			if (!(style & WS_VISIBLE))
			{
				ModifyStyle(0,WS_VISIBLE);
			}
		}

		LRESULT lresult = CToolBar::DefWindowProc(message, wParam, lParam);
		if (message == TB_DELETEBUTTON || message ==TB_INSERTBUTTON)
		{
			if (!(style & WS_VISIBLE))
			{
				ModifyStyle(WS_VISIBLE,0);
			}
		}

	  return lresult;
}

int CMainFrame::GetCurRightView()
{
	return m_curRView;
}
// Ende neu

void CMainFrame::RecalcLayout(BOOL bNotify) 
{
	// TODO: Speziellen Code hier einfügen und/oder Basisklasse aufrufen
	
	CFrameWnd::RecalcLayout(bNotify);
}


void CMainFrame::OnSizing(UINT fwSide, LPRECT pRect) 
{
	CFrameWnd::OnSizing(fwSide, pRect);

		
}

// Toolbars bzgl. HTML-Editor ein-/ausblenden
void CMainFrame::EnableFormatToolbar(BOOL enable) {
	if (!enable) {
		m_wndStyleBarHTML.ShowWindow(SW_HIDE);
		m_wndObjToolBarHTML.ShowWindow(SW_HIDE);
		Cpilotini::WriteSPilotProfileString("Toolbars", "HTML-Toolbars", "False");
	} else {
		m_wndStyleBarHTML.ShowWindow(SW_SHOW);
		m_wndObjToolBarHTML.ShowWindow(SW_SHOW);
		Cpilotini::WriteSPilotProfileString("Toolbars", "HTML-Toolbars", "True");
	}
	((CIstoolApp*)AfxGetApp())->m_toolbarStates.HTMLToolbar = enable;
	this->RecalcLayout();
}

void CMainFrame::EnableStatusBar(BOOL enable)
{
	if (!enable) {
		m_wndStatusBar.ShowWindow(SW_HIDE);
		Cpilotini::WriteSPilotProfileString("Toolbars", "StatusBar", "False");
	} else {
		m_wndStatusBar.ShowWindow(SW_SHOW);
		Cpilotini::WriteSPilotProfileString("Toolbars", "StatusBar", "True");
	}
	((CIstoolApp*)AfxGetApp())->m_toolbarStates.Statusleiste = enable;
	this->RecalcLayout();
}

void CMainFrame::EnableMainToolbar(BOOL enable)
{
	if (!enable) {
		m_wndToolBar.ShowWindow(SW_HIDE);
		m_wndDlgBar.ShowWindow(SW_HIDE);
		m_wndExtToolBar.ShowWindow(SW_HIDE);
		Cpilotini::WriteSPilotProfileString("Toolbars", "MainToolbars", "False");
	} else {
		m_wndToolBar.ShowWindow(SW_SHOW);
		m_wndDlgBar.ShowWindow(SW_SHOW);
		m_wndExtToolBar.ShowWindow(SW_SHOW);
		Cpilotini::WriteSPilotProfileString("Toolbars", "MainToolbars", "True");
	}
	((CIstoolApp*)AfxGetApp())->m_toolbarStates.MainToolbar = enable;
	this->RecalcLayout();
}

#include "ItemSheet.h"
#include "ItemExSheet.h"
#include "KundenSheet.h"
#include "HaendlerProp.h"

// beim Schliessen alle Views deaktivieren
void CMainFrame::inactivate_sheet_views()
{
	if ((m_curRView >= 0) && (m_nView5 >= 0) && (m_nView6 >= 0) && (m_nView7 >= 0) && (m_nView8 >= 0))
	{ //initialisiert ?

		CIstoolRightView* p_v5 = (CIstoolRightView*) m_wndSplitter.GetView(m_nView5);
		if (p_v5) {
			CArtikelOptionenView* pArtikelView = p_v5->m_pArtikelView;
			if (pArtikelView->m_pSheet)
				pArtikelView->m_pSheet->SetItem(NULL);
		}

		CIstoolRVSubkat* p_v7 = (CIstoolRVSubkat*) m_wndSplitter.GetView(m_nView7);
		if (p_v7)
			if (p_v7->m_pSheet)
				p_v7->m_pSheet->SetItem(NULL);

		CIstoolRVKunden* p_v8 = (CIstoolRVKunden*) m_wndSplitter.GetView(m_nView8);
		if (p_v8)
			if (p_v8->m_pSheet)
				p_v8->m_pSheet->SetUser(NULL);

		CIstoolRVMerch* p_merch = (CIstoolRVMerch*) m_wndSplitter.GetView(m_nView11);
		if (p_merch)
			if (p_merch->m_pSheet)
				p_merch->m_pSheet->SetHaendler(NULL);
	
	}
}

//AddTab(0,(&m_tabctrl),IDS_TREE_KATALOG );
//AddTab(1,(&m_tabctrl),IDS_TREE_SUBKATALOG);
//AddTab(2,(&m_tabctrl),IDS_TREE_AUFTRAG );
//AddTab(3,(&m_tabctrl),IDS_TREE_STATISTIK );
//AddTab(4,(&m_tabctrl),IDS_TREE_FILES);

void CMainFrame::OnShowKatalog() {
	CWnd* pwnd = m_wndSplitter.GetPane(0,0);
	CTabView* tv = (CTabView*) pwnd;
	tv->SwitchTo(0);
}

void CMainFrame::OnShowAuftrag() {
	CWnd* pwnd = m_wndSplitter.GetPane(0,0);
	CTabView* tv = (CTabView*) pwnd;
	tv->SwitchTo(2);
}

void CMainFrame::OnShowStatistik() {
	CWnd* pwnd = m_wndSplitter.GetPane(0,0);
	CTabView* tv = (CTabView*) pwnd;
	tv->SwitchTo(3);
}

void CMainFrame::OnShowExplorer() {
	CWnd* pwnd = m_wndSplitter.GetPane(0,0);
	CTabView* tv = (CTabView*) pwnd;
	tv->SwitchTo(4);
}

void CMainFrame::OnShowSubkat() {
	CWnd* pwnd = m_wndSplitter.GetPane(0,0);
	CTabView* tv = (CTabView*) pwnd;
	tv->SwitchTo(1);
}


