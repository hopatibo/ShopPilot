// IstoolMView.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolDoc.h"
#include "IstoolMView.h"
#include "TabView.h"
#include "Statobj.h"
#include "CatObj.h"
#include "CatAttrib.h"
#include "ItemDlg.h"
#include "Schnellansicht.h"
#include "ItemSheet.h"
#include "Util.h"
#include "ItemExSheet.h"
#include "Shop.h"
#include "SuchenDlg.h"
#include "OrderItemInfo.h"
#include "HtmlView.h"
#include "pilotini.h"
#include "ESD_Funct_dlg.h"

// Neu seit: HTMLEditor
#include "mainfrm.h"
#include "IstoolRightView.h"
#include "IstoolRVKip.h"
#include "IstoolRVSubkat.h"
#include "ArtikelOptionenView.h"
#include "ViewTab.h"
#include "ViewTabElem.h"

// Ende neu

//Neu: Synonyme
#include "AddSynonym.h"
#include "Synonym.h"
//Ende Neu

#include "selobcache.h"
#include ".\istoolmview.h"
#include "sqlite.h"
#include "ReportOptions.h"
#include "UPDialog.h"
#include "chartdlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIstoolMView

IMPLEMENT_DYNCREATE(CIstoolMView, CView)

CIstoolMView::CIstoolMView()
{
	m_nLastSelectedReport = -1;

	// Neu seit HTMLEditor
	DisableOnSelectionChange = FALSE;
	// Ende neu

	m_bIsChanging = FALSE;
	m_nIDClipisitem = RegisterClipboardFormat(_T("istool_item"));

	//Aktiven Header Kennzeichnen
/*	m_IstoolSubView.m_pistoolmview = NULL; //this;
	m_IstoolSearchView.m_pistoolmview = NULL; //this;
	m_IstoolView.m_pistoolmview = this;
	m_StatView.m_pistoolmview = NULL;
	m_StatViewOrder.m_pistoolmview = NULL;
	m_StatViewCustomer.m_pistoolmview = NULL;
	m_StatViewSearch.m_pistoolmview = NULL; */


	m_selectedPage = NULL;
	m_suchen_dlg = NULL;
	m_selectedItem = NULL;

	m_StatView.set_draw_type(DRAW_STATITEM);
	m_StatViewCustomer.set_draw_type(DRAW_STATITEMCUSTOMER);
	m_StatViewOrder.set_draw_type(DRAW_STATITEMORDER);
	m_StatViewSearch.set_draw_type(DRAW_STATITEMSEARCH);
	m_StatViewSearchNF.set_draw_type(DRAW_STATITEMSEARCHNF);
	
	m_StatViewReport.IgnoreFirst = TRUE;
}

CIstoolMView::~CIstoolMView()
{
}


BEGIN_MESSAGE_MAP(CIstoolMView, CView)
	//{{AFX_MSG_MAP(CIstoolMView)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_NOTIFY(NM_DBLCLK,IDS_ARTICLE_LV, OnDblclk)
	ON_NOTIFY(NM_DBLCLK,IDS_SUBARTICLE_LV, OnDblclkSub)
	ON_NOTIFY(NM_DBLCLK,IDS_SEARCHARTICLE_LV, OnDblclkSearchArticle)
	ON_NOTIFY(NM_RCLICK, IDS_ARTICLE_LV, OnRclick)
	ON_NOTIFY(NM_RCLICK, IDS_SEARCHARTICLE_LV, OnRclickSearchArticle)
	ON_NOTIFY(NM_RCLICK, IDS_SUBARTICLE_LV, OnRclickSub)
	ON_COMMAND(ID_EIGENSCHAFTEN, OnEigenschaften)
	ON_COMMAND(ID_EIGENSCHAFTEN_SUB, OnEigenschaftenEx)
	ON_COMMAND(IDM_SUB_SICHTBAR,OnToggleSubSichtbar)
	ON_COMMAND(IDM_SUB_ORIGINAL,OnToggleSubOriginal)
	ON_COMMAND(ID_NEU, OnNeu)
	ON_COMMAND(ID_EDIT_DELETE, OnEditDelete)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_NOTIFY(LVN_BEGINDRAG, IDS_ARTICLE_LV, OnBegindrag)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DELETE, OnUpdateEditDelete)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
	ON_COMMAND(ID_SCHNELLANSICHT, OnSchnellansicht)
	ON_UPDATE_COMMAND_UI(ID_SCHNELLANSICHT, OnUpdateSchnellansicht)
	ON_UPDATE_COMMAND_UI(ID_NEU, OnUpdateNeu)
	ON_UPDATE_COMMAND_UI(ID_EIGENSCHAFTEN, OnUpdateEigenschaften)
	ON_COMMAND(IDM_EDIT_RESTORE, OnEditRestore)
	ON_UPDATE_COMMAND_UI(IDM_EDIT_RESTORE, OnUpdateEditRestore)
	ON_COMMAND(IDM_EDIT_SAVESORTORDER, OnEditSavesortorder)
	ON_UPDATE_COMMAND_UI(IDM_EDIT_SAVESORTORDER, OnUpdateEditSavesortorder)
	ON_COMMAND(ID_VERKNKOPIE, OnVerknkopie)
	ON_UPDATE_COMMAND_UI(ID_VERKNKOPIE, OnUpdateVerknkopie)
	ON_COMMAND(IDM_BEARBEITEN_SUCHEN, OnBearbeitenSuchen)
	ON_COMMAND(ID_BEARBEITEN_ARTIKELSUCHENUNDERSETZEN, OnBearbeitenSuchenUndErsetzen)
	ON_COMMAND(ID_ORIGINAL, OnOriginal)
	ON_UPDATE_COMMAND_UI(ID_ORIGINAL, OnUpdateOriginal)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFilePrint)
	ON_COMMAND(IDM_SEITE_ANZEIGEN, OnSeiteAnzeigen)
	ON_UPDATE_COMMAND_UI(IDM_SEITE_ANZEIGEN, OnUpdateSeiteAnzeigen)
	ON_NOTIFY(LVN_ITEMCHANGED,IDS_SEARCHARTICLE_LV, OnItemchanged)
	ON_NOTIFY(LVN_ITEMCHANGED,IDS_SUBARTICLE_LV, OnSubItemchanged)
	ON_NOTIFY(LVN_ITEMCHANGED, IDS_ARTICLE_LV, OnItemchanged)
	ON_NOTIFY(LVN_ITEMCHANGED, IDS_STATISTIC_REPORT_LV, OnItemchanged)
	
	ON_NOTIFY(LVN_ITEMCHANGED, IDS_STATISTIC_LV, OnItemchanged)
	ON_NOTIFY(LVN_ITEMCHANGED, IDS_STATISTIC_ORDER_LV, OnItemchanged)
	ON_NOTIFY(LVN_ITEMCHANGED, IDS_STATISTIC_SEARCH_LV, OnItemchanged)
	ON_NOTIFY(LVN_ITEMCHANGED, IDS_STATISTIC_SEARCHNF_LV, OnItemchanged)
	ON_NOTIFY(LVN_ITEMCHANGED, IDS_STATISTIC_CUSTOMER_LV, OnItemchanged)
	ON_NOTIFY(LVN_ITEMCHANGED, IDS_STATISTIC_DOWNLOAD_LV, OnItemchanged)

	ON_NOTIFY(NM_RCLICK, IDS_STATISTIC_REPORT_LV, OnRclickReports)
	ON_NOTIFY(NM_RCLICK, IDS_STATISTIC_SEARCHNF_LV, OnRclickSearchNF)
	
	//}}AFX_MSG_MAP
	ON_COMMAND(ID_FILE_PRINT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CView::OnFilePrintPreview)
	ON_COMMAND(ID_EINF_SUCHENUNDERSETZEN, OnEinfSuchenundersetzen)
	ON_UPDATE_COMMAND_UI(ID_EINF_SUCHENUNDERSETZEN, OnUpdateEinfSuchenundersetzen)
	ON_COMMAND(ID_SELECT_ALL, OnSelectAll)
	ON_UPDATE_COMMAND_UI(ID_SELECT_ALL, OnUpdateSelectAll)
	ON_COMMAND(ID_BEARBEITEN_PREISANPASSUNG, OnBearbeitenPreisanpassung)
	ON_COMMAND(ID_EINFGEN_AUF, OnItemUp)
	ON_COMMAND(ID_EINFGEN_AB, OnItemDown)
	ON_UPDATE_COMMAND_UI(ID_EINFGEN_AUF, OnUpdateItemUp)
	ON_UPDATE_COMMAND_UI(ID_EINFGEN_AB, OnUpdateItemDown)
	ON_COMMAND(ID_ESD_DIALOG, OnEsdDialog)
	ON_UPDATE_COMMAND_UI(ID_ESD_DIALOG, OnUpdateEsdDialog)
	ON_COMMAND(IDM_SUB_SICHTBAR_VK, &CIstoolMView::OnSubSichtbarVk)
	ON_COMMAND(IDM_SUB_ORIGINAL_VK, &CIstoolMView::OnSubOriginalVk)
END_MESSAGE_MAP()

CIstoolDoc* CIstoolMView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CIstoolDoc)));
	return (CIstoolDoc*)m_pDocument;
}



/////////////////////////////////////////////////////////////////////////////
// Zeichnung CIstoolMView 

void CIstoolMView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// ZU ERLEDIGEN: Code zum Zeichnen hier einfügen
}

/////////////////////////////////////////////////////////////////////////////
// Diagnose CIstoolMView

#ifdef _DEBUG
void CIstoolMView::AssertValid() const
{
	CView::AssertValid();
}

void CIstoolMView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CIstoolMView 

int CIstoolMView::OnCreate(LPCREATESTRUCT CS) 
{
	if (CView::OnCreate(CS) == -1)
		return -1;

	RECT r = {CS->x,CS->y,CS->cx,CS->cy};

	// Give the document a pointer to this view
	GetDocument()->m_pMListView = this;

	CBitmap bm;
	bm.LoadBitmap(IDB_IMAGELIST);
	myImageList.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	myImageList.Add(&bm, RGB(255,255,255));

	CBitmap bm2;
	bm2.LoadBitmap(IDB_IMAGESTAT);
	myImageList_N.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	myImageList_N.Add(&bm2, RGB(255,255,255));
	
	CBitmap bm3;
	bm3.LoadBitmap(IDB_IMAGELISTSUB);
	myImageList_S.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	myImageList_S.Add(&bm3, RGB(255,255,255));

	DWORD dwExStyle = this->GetExStyle() | LVS_EX_INFOTIP;
	// nur ein Artikel selektierbar
	DWORD dwStyle = (WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SHOWSELALWAYS/*|LVS_SINGLESEL*/);
	if (!m_IstoolSearchView.CreateEx(dwExStyle, dwStyle,
		r, this, IDS_SEARCHARTICLE_LV))
		return -1;

	m_IstoolSearchView.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 
	m_IstoolSearchView.IgnoreFirst = TRUE; // erstes Element nicht sortieren

	if (!m_IstoolSubView.CreateEx(dwExStyle, dwStyle,
		r, this, IDS_SUBARTICLE_LV))
		return -1;
	m_IstoolSubView.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 

	dwStyle = (WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SHOWSELALWAYS);

	if (!m_IstoolView.CreateEx(dwExStyle, dwStyle  ,
		r, this, IDS_ARTICLE_LV))
		return -1;
	m_IstoolView.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 
	m_IstoolView.IgnoreFirst = TRUE; // erstes Element nicht sortieren

	{ // Statistik-Bereich
		DWORD dwStyle = (WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SHOWSELALWAYS|LVS_OWNERDATA);
		if (!m_StatView.CreateEx(dwExStyle, dwStyle  ,
			r, this, IDS_STATISTIC_LV ))
			return -1;
		m_StatView.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 
		m_StatView.InitToolTips(TT_KUNDEN, 4);

		if (!m_StatViewOrder.CreateEx(dwExStyle, dwStyle ,
			r, this, IDS_STATISTIC_ORDER_LV ))
			return -1;
		m_StatViewOrder.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 
		//m_StatViewOrder.InitToolTips(TT_KUNDEN, 3);

		if (!m_StatViewSearch.CreateEx(dwExStyle, dwStyle ,
			r, this, IDS_STATISTIC_SEARCH_LV ))
			return -1;
		m_StatViewSearch.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 
		//m_StatViewSearch.InitToolTips(TT_KUNDEN, 4);

		if (!m_StatViewSearchNF.CreateEx(dwExStyle, dwStyle ,
			r, this, IDS_STATISTIC_SEARCHNF_LV ))
			return -1;
		m_StatViewSearchNF.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 

		if (!m_StatViewCustomer.CreateEx(dwExStyle, dwStyle ,
			r, this, IDS_STATISTIC_CUSTOMER_LV ))
			return -1;
		m_StatViewCustomer.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 
		//m_StatViewCustomer.InitToolTips(TT_KUNDEN, 3);
	}

	if (!m_StatViewReport.CreateEx(dwExStyle, dwStyle | LVS_SHOWSELALWAYS ,
		r, this, IDS_STATISTIC_REPORT_LV ))
		return -1;
	m_StatViewReport.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT);  

	if (!m_StatViewDownload.CreateEx(dwExStyle, dwStyle ,
		r, this, IDS_STATISTIC_DOWNLOAD_LV ))
		return -1;
	m_StatViewDownload.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 

	m_active = IDS_ARTICLE_LV ;
	LV_COLUMN aColumn;

//-----------------------------------------------------------------------
	m_IstoolSearchView.SetImageList( &myImageList_S, LVSIL_SMALL );

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Artikel-Nr.";
	aColumn.iSubItem = -1;
	m_IstoolSearchView.InsertColumn(0,&aColumn);
	m_IstoolSearchView.SetColumnType(0,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 70;
	aColumn.pszText="Preis";
	aColumn.iSubItem = 1;
	m_IstoolSearchView.InsertColumn(1,&aColumn);
	m_IstoolSearchView.SetColumnType(1,dtDEC);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 140;
	aColumn.pszText="Beschreibung";
	aColumn.iSubItem = 2;
	m_IstoolSearchView.InsertColumn(2,&aColumn);
	m_IstoolSearchView.SetColumnType(2,dtSTRING);


//-----------------------------------------------------------------------
	m_IstoolSubView.SetImageList( &myImageList_S, LVSIL_SMALL );

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Artikel-Nr.";
	aColumn.iSubItem = -1;
	m_IstoolSubView.InsertColumn(0,&aColumn);
	m_IstoolSubView.SetColumnType(0,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="Bestell-Nr";
	aColumn.iSubItem = 1;
	m_IstoolSubView.InsertColumn(1,&aColumn);
	m_IstoolSubView.SetColumnType(1,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Beschreibung";
	aColumn.iSubItem = 2;
	m_IstoolSubView.InsertColumn(2,&aColumn);
	m_IstoolSubView.SetColumnType(2,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="Preis";
	aColumn.iSubItem = 3;
	m_IstoolSubView.InsertColumn(3,&aColumn);
	m_IstoolSubView.SetColumnType(3,dtDEC);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="P1";
	aColumn.iSubItem = 4;
	m_IstoolSubView.InsertColumn(4,&aColumn);
	m_IstoolSubView.SetColumnType(4,dtDEC);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="M1";
	aColumn.iSubItem = 5;
	m_IstoolSubView.InsertColumn(5,&aColumn);
	m_IstoolSubView.SetColumnType(5,dtDEC);

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
	
	m_StatView.SetImageList( &myImageList_N, LVSIL_SMALL );
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Zeitpunkt";
	aColumn.iSubItem = -1;
	m_StatView.InsertColumn(0,&aColumn);
	m_StatView.SetColumnType(0,dtDATETIME);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="Aktion";
	aColumn.iSubItem = 1;
	m_StatView.InsertColumn(1,&aColumn);
	m_StatView.SetColumnType(1,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Client";
	aColumn.iSubItem = 2;
	m_StatView.InsertColumn(2,&aColumn);
	m_StatView.SetColumnType(2,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Artikel";
	aColumn.iSubItem = 3;
	m_StatView.InsertColumn(3,&aColumn);
	m_StatView.SetColumnType(3,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="KundenNr";
	aColumn.iSubItem = 4;
	m_StatView.InsertColumn(4,&aColumn);
	m_StatView.SetColumnType(4,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="Haendler";
	aColumn.iSubItem = 5;
	m_StatView.InsertColumn(5,&aColumn);
	m_StatView.SetColumnType(5,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="Browser";
	aColumn.iSubItem = 6;
	m_StatView.InsertColumn(6,&aColumn);
	m_StatView.SetColumnType(6,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="WK-Summe";
	aColumn.iSubItem = 7;
	m_StatView.InsertColumn(7,&aColumn);
	m_StatView.SetColumnType(7,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="adsource";
	aColumn.iSubItem = 8;
	m_StatView.InsertColumn(8,&aColumn);
	m_StatView.SetColumnType(8,dtSTRING);



//----------------------------------------------------------

	m_StatViewCustomer.SetImageList( &myImageList_N, LVSIL_SMALL );
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Zeitpunkt";
	aColumn.iSubItem = -1;
	m_StatViewCustomer.InsertColumn(0,&aColumn);
	m_StatViewCustomer.SetColumnType(0,dtDATETIME);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="Dauer";
	aColumn.iSubItem = 1;
	m_StatViewCustomer.InsertColumn(1,&aColumn);
	m_StatViewCustomer.SetColumnType(1,dtINT);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Client";
	aColumn.iSubItem = 2;
	m_StatViewCustomer.InsertColumn(2,&aColumn);
	m_StatViewCustomer.SetColumnType(2,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="KundenNr";
	aColumn.iSubItem = 3;
	m_StatViewCustomer.InsertColumn(3,&aColumn);
	m_StatViewCustomer.SetColumnType(3,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="Haendler";
	aColumn.iSubItem = 4;
	m_StatViewCustomer.InsertColumn(4,&aColumn);
	m_StatViewCustomer.SetColumnType(4,dtDEC);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 70;
	aColumn.pszText="Warenkorb";
	aColumn.iSubItem = 5;
	m_StatViewCustomer.InsertColumn(5,&aColumn);
	m_StatViewCustomer.SetColumnType(5,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 70;
	aColumn.pszText="Bestellung";
	aColumn.iSubItem = 6;
	m_StatViewCustomer.InsertColumn(6,&aColumn);
	m_StatViewCustomer.SetColumnType(6,dtDEC);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Browser";
	aColumn.iSubItem = 7;
	m_StatViewCustomer.InsertColumn(7,&aColumn);
	m_StatViewCustomer.SetColumnType(7,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="Abbruch";
	aColumn.iSubItem = 8;
	m_StatViewCustomer.InsertColumn(8,&aColumn);
	m_StatViewCustomer.SetColumnType(8,dtSTRING);

//----------------------------------------------------------

	m_StatViewOrder.SetImageList( &myImageList_N, LVSIL_SMALL );
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Zeitpunkt";
	aColumn.iSubItem = -1;
	m_StatViewOrder.InsertColumn(0,&aColumn);
	m_StatViewOrder.SetColumnType(0,dtDATETIME);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="Artikel";
	aColumn.iSubItem = 1;
	m_StatViewOrder.InsertColumn(1,&aColumn);
	m_StatViewOrder.SetColumnType(1,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Client";
	aColumn.iSubItem = 2;
	m_StatViewOrder.InsertColumn(2,&aColumn);
	m_StatViewOrder.SetColumnType(2,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="KundenNr";
	aColumn.iSubItem = 3;
	m_StatViewOrder.InsertColumn(3,&aColumn);
	m_StatViewOrder.SetColumnType(3,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="Haendler";
	aColumn.iSubItem = 4;
	m_StatViewOrder.InsertColumn(4,&aColumn);
	m_StatViewOrder.SetColumnType(4,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Browser";
	aColumn.iSubItem = 5;
	m_StatViewOrder.InsertColumn(5,&aColumn);
	m_StatViewOrder.SetColumnType(5,dtSTRING);

	
//----------------------------------------------------------
	//cru: StatViewSearch NF

	m_StatViewSearchNF.SetImageList( &myImageList_N, LVSIL_SMALL );
	aColumn.mask= LVCF_TEXT|LVCF_TEXT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Zeitpunkt";
	aColumn.iSubItem = -1;
	m_StatViewSearchNF.InsertColumn(0,&aColumn);
	m_StatViewSearchNF.SetColumnType(0,dtDATETIME);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Suchwort";
	aColumn.iSubItem = 1;
	m_StatViewSearchNF.InsertColumn(1,&aColumn);
	m_StatViewSearchNF.SetColumnType(1,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="gefunden";
	aColumn.iSubItem = 2;
	m_StatViewSearchNF.InsertColumn(2,&aColumn);
	m_StatViewSearchNF.SetColumnType(2,dtINT);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Client";
	aColumn.iSubItem = 3;
	m_StatViewSearchNF.InsertColumn(3,&aColumn);
	m_StatViewSearchNF.SetColumnType(3,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="KundenNr";
	aColumn.iSubItem = 4;
	m_StatViewSearchNF.InsertColumn(4,&aColumn);
	m_StatViewSearchNF.SetColumnType(4,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="Haendler";
	aColumn.iSubItem = 5;
	m_StatViewSearchNF.InsertColumn(5,&aColumn);
	m_StatViewSearchNF.SetColumnType(5,dtSTRING);

	/*aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="In Synonymliste";
	aColumn.iSubItem = 6;
	m_StatViewSearchNF.InsertColumn(6,&aColumn);
	m_StatViewSearchNF.SetColumnType(6,dtSTRING);*/

	

	//-------

	m_StatViewSearch.SetImageList( &myImageList_N, LVSIL_SMALL );
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Zeitpunkt";
	aColumn.iSubItem = -1;
	m_StatViewSearch.InsertColumn(0,&aColumn);
	m_StatViewSearch.SetColumnType(0,dtDATETIME);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Suchwort";
	aColumn.iSubItem = 1;
	m_StatViewSearch.InsertColumn(1,&aColumn);
	m_StatViewSearch.SetColumnType(1,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="gefunden";
	aColumn.iSubItem = 2;
	m_StatViewSearch.InsertColumn(2,&aColumn);
	m_StatViewSearch.SetColumnType(2,dtINT);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Client";
	aColumn.iSubItem = 3;
	m_StatViewSearch.InsertColumn(3,&aColumn);
	m_StatViewSearch.SetColumnType(3,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="KundenNr";
	aColumn.iSubItem = 4;
	m_StatViewSearch.InsertColumn(4,&aColumn);
	m_StatViewSearch.SetColumnType(4,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="Haendler";
	aColumn.iSubItem = 5;
	m_StatViewSearch.InsertColumn(5,&aColumn);
	m_StatViewSearch.SetColumnType(5,dtSTRING);


	m_StatViewDownload.SetImageList( &myImageList_N, LVSIL_SMALL );
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Zeitpunkt";
	aColumn.iSubItem = -1;
	m_StatViewDownload.InsertColumn(0,&aColumn);
	m_StatViewDownload.SetColumnType(0,dtDATETIME);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="SessionId";
	aColumn.iSubItem = 1;
	m_StatViewDownload.InsertColumn(1,&aColumn);
	m_StatViewDownload.SetColumnType(1,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="Artikel";
	aColumn.iSubItem = 2;
	m_StatViewDownload.InsertColumn(2,&aColumn);
	m_StatViewDownload.SetColumnType(2,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Bestelldatum";
	aColumn.iSubItem = 3;
	m_StatViewDownload.InsertColumn(3,&aColumn);
	m_StatViewDownload.SetColumnType(3,dtDATETIME);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="Name";
	aColumn.iSubItem = 4;
	m_StatViewDownload.InsertColumn(4,&aColumn);
	m_StatViewDownload.SetColumnType(4,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="Firma";
	aColumn.iSubItem = 5;
	m_StatViewDownload.InsertColumn(5,&aColumn);
	m_StatViewDownload.SetColumnType(5,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="eMail";
	aColumn.iSubItem = 6;
	m_StatViewDownload.InsertColumn(6,&aColumn);
	m_StatViewDownload.SetColumnType(6,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 40;
	aColumn.pszText="Telefon";
	aColumn.iSubItem = 7;
	m_StatViewDownload.InsertColumn(7,&aColumn);
	m_StatViewDownload.SetColumnType(7,dtSTRING);

	m_StatViewReport.SetImageList( &myImageList_N, LVSIL_SMALL );
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 180;
	aColumn.pszText="Name";
	aColumn.iSubItem = -1;
	m_StatViewReport.InsertColumn(0,&aColumn);
	m_StatViewReport.SetColumnType(0,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 70;
	aColumn.pszText="Start";
	aColumn.iSubItem = 1;
	m_StatViewReport.InsertColumn(1,&aColumn);
	m_StatViewReport.SetColumnType(1,dtDATE);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 70;
	aColumn.pszText="Ende";
	aColumn.iSubItem = 2;
	m_StatViewReport.InsertColumn(2,&aColumn);
	m_StatViewReport.SetColumnType(2,dtDATE);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 70;
	aColumn.pszText="Händler";
	aColumn.iSubItem = 3;
	m_StatViewReport.InsertColumn(3,&aColumn);
	m_StatViewReport.SetColumnType(3,dtSTRING);

	m_DropTarget.Register(this);
	return 0;
}

void CIstoolMView::SetupDynColumns() {
//-----------------------------------------------------------------------
// CItem
	// zuerst alle entfernen
	RemoveDynColumns();

	LV_COLUMN aColumn;

	m_IstoolView.SetImageList( &myImageList, LVSIL_SMALL );

	//Spalteneigenschaften bekannt machen
	((CFlatHeaderCtrl*) m_IstoolView.GetHeaderCtrl())->m_pColumNames = &CItem::extra_attrib_name;

	int i = 0;
	POSITION pan = CItem::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = CItem::extra_attrib_name.GetAt(pan);
		if (an->visible) {
			aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
			aColumn.fmt = LVCFMT_LEFT;
			aColumn.cx  = an->size;
			aColumn.pszText=an->name.GetBuffer(256);
			if (i==0) {
				aColumn.iSubItem = -1;
				m_IstoolView.InsertColumn(0,&aColumn);
			} else {
				aColumn.iSubItem =  an->order;
				m_IstoolView.InsertColumn(an->order,&aColumn);
			}
			m_IstoolView.SetColumnType(an->order,an->sorttype);
			++i;
		}
		CItem::extra_attrib_name.GetNext(pan);
	}
}


void CIstoolMView::RemoveDynColumns() {
//-----------------------------------------------------------------------
// CItem

	int nColumnCount = m_IstoolView.GetHeaderCtrl()->GetItemCount();

	// Delete all of the columns.
	for (int i=0;i < nColumnCount;i++)
	{
	   m_IstoolView.DeleteColumn(0);
	}
}


// Aktuelle Einstellung der Listenheader für Serialisierung sichern
void CIstoolMView::saveListHeader() {
	int cnt = m_IstoolView.m_wndFlatHeader.GetItemCount();
	CString Name;
	HDITEM aHeaderItem;

	POSITION pan = CItem::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = CItem::extra_attrib_name.GetAt(pan);
		an->visible = FALSE;
		for(int i=0; i < cnt; ++i) {
			aHeaderItem.mask = HDI_TEXT|HDI_WIDTH|HDI_ORDER;
			aHeaderItem.cchTextMax = 256;
		 	aHeaderItem.pszText = Name.GetBuffer(256);
			m_IstoolView.m_wndFlatHeader.GetItem(i,&aHeaderItem);
			if (an->name == Name) {
				an->visible = TRUE;
				an->size = aHeaderItem.cxy;
				an->order = aHeaderItem.iOrder;
			}	 
		}
		CItem::extra_attrib_name.GetNext(pan);
	}
}

void CIstoolMView::OnInitialUpdate() 
{
	CView::OnInitialUpdate();

	m_IstoolSubView.ConnectToStatusBar(&(pMFRAME->m_wndStatusBar), 4, FALSE);
	m_IstoolView.ConnectToStatusBar(&(pMFRAME->m_wndStatusBar), 4, TRUE);
	m_IstoolSearchView.ConnectToStatusBar(&(pMFRAME->m_wndStatusBar), 4, FALSE);
	m_StatView.ConnectToStatusBar(&(pMFRAME->m_wndStatusBar), 4, FALSE);
	m_StatViewOrder.ConnectToStatusBar(&(pMFRAME->m_wndStatusBar), 4, FALSE);
	m_StatViewCustomer.ConnectToStatusBar(&(pMFRAME->m_wndStatusBar), 4, FALSE);
	m_StatViewSearch.ConnectToStatusBar(&(pMFRAME->m_wndStatusBar), 4, FALSE);
	m_StatViewSearchNF.ConnectToStatusBar(&(pMFRAME->m_wndStatusBar), 4, FALSE); // cru: für Suche NF
	m_StatViewDownload.ConnectToStatusBar(&(pMFRAME->m_wndStatusBar), 4, FALSE);
	m_StatViewReport.ConnectToStatusBar(&(pMFRAME->m_wndStatusBar), 4, TRUE);

	showViewEmpty();
}

void CIstoolMView::showViewEmpty() {
	ShowView(IDS_EMPTY_VIEW);
}

int CIstoolMView::SelectSearchArticle(int i,CItem* it, CSuchenDlg * param) {
	if (param->m_kattyp != KATTYP_SUB) {
		if (param->m_arttyp == ARTTYP_MODIFIED && it->itemexroot->modified) { 
			insertSearchCat(it,i,false);
			++i;
		}
		if (param->m_arttyp == ARTTYP_HIDDEN && it->itemexroot->hidden) { 
			insertSearchCat(it,i,false);
			++i;
		}
		if (param->m_arttyp == ARTTYP_NOTMODIFIED && !it->itemexroot->modified) { 
			insertSearchCat(it,i,false);
			++i;
		}
		if (param->m_arttyp == ARTTYP_ALL) { 
			insertSearchCat(it,i,false);
			++i;
		}
	}
	if (param->m_kattyp != KATTYP_HAUPT) {
		if (param->m_arttyp == ARTTYP_MODIFIED && it->itemexroot->modified) { 
			insertSearchCat(it,i,true);
			++i;
		}
		if (param->m_arttyp == ARTTYP_HIDDEN && it->itemexroot->hidden) { 
			insertSearchCat(it,i,true);
			++i;
		}
		if (param->m_arttyp == ARTTYP_NOTMODIFIED && !it->itemexroot->modified) { 
			insertSearchCat(it,i,true);
			++i;
		}
		if (param->m_arttyp == ARTTYP_ALL) { 
			insertSearchCat(it,i,true);
			++i;
		}
	}
	return i;
}

void CIstoolMView::showViewSearchResults(CSuchenDlg* param) {

	if (!param) return;
	m_selectedPage = 0;
    m_IstoolSearchView.DeleteAllItems();

	// neu Icon
	LV_ITEM aListItem;
	aListItem.iImage = 14;
	aListItem.cchTextMax = 40;
	aListItem.mask =(LVIF_PARAM|LVIF_TEXT|LVIF_IMAGE);
	aListItem.pszText = "neue Suche";
	aListItem.iItem = 0;
	aListItem.iSubItem= 0;
	aListItem.lParam= (long) 0;
	m_IstoolSearchView.InsertItem(&aListItem);

	POSITION p = (GetDocument()->myitems).GetHeadPosition();
	CItem* it;
	int i = 1;
	CString suchwort1,suchwort2;
	
	int pos = param->m_suchbegriff.Find(" ");
	if (pos >= 1) {
		suchwort1 = param->m_suchbegriff.Left(pos);
		suchwort2 = param->m_suchbegriff.Right(param->m_suchbegriff.GetLength() - pos);
	} else
		suchwort1 = param->m_suchbegriff;

	// Leerzeichen entfernen
	suchwort1.Replace(" ",NULL);
	suchwort2.Replace(" ",NULL);

	if(!param->m_grossklein) {suchwort1.MakeUpper(); suchwort2.MakeUpper();}
	
	while (p) {
		it = (CItem*) (GetDocument()->myitems).GetAt(p);

		CString itemline;
		
		// Verknüpfungen überspringen falls gewünscht
		if (it->GetLink() && param->m_bHideLinkItems) {
			goto NeuerZeiger;
		}
		
		if (param->m_itemid) {
			itemline += it->GetIdNr();
		}
		if (param->m_descr) {
			itemline += it->GetDescription();
		}
		if (param->m_detail) {
			itemline += it->GetDetailText();
		}
		if (param->m_ergaenz1) {
			itemline += it->GetErgaenz1();
		}
		if (param->m_ergaenz2) {
			itemline +=  it->GetErgaenz2();
		}
		if (param->m_ergaenz3) {
			itemline +=  it->GetErgaenz3();
		}
		if (param->m_ergaenz4) {
			itemline += it->GetErgaenz4();
		}
		if (param->m_zusatz) {
			itemline += it->GetZText();
		}

		// Suche in benutzerdefiniertem Feld
		if (param->m_strBenutzerdef != "") {
			POSITION pos = it->extra_attrib_data.GetHeadPosition();
			while (pos) {
				CCatAttribData* ad = it->extra_attrib_data.GetAt(pos);
				if (ad->name == param->m_strBenutzerdef) {
					itemline += ad->GetValue();
					break;
				}
				it->extra_attrib_data.GetNext(pos);
			}
		}

		if (param->m_suche_typ == SUCHE_EXACT) {
			if (suchwort1 == itemline) { //exakte Suche
					i = SelectSearchArticle(i,it,param);
					goto NeuerZeiger;
			}
			goto NeuerZeiger;
		}

		if (param->m_preisvon && !param->m_preisbis) {
			CString t = it->GetPrice();
			if (param->m_von < atof(t)) {
				i = SelectSearchArticle(i,it,param);
				goto NeuerZeiger;
			}
		}
		if (param->m_preisbis && !param->m_preisvon ) {
			CString t = it->GetPrice();
			if (param->m_bis > atof(t)) {
				i = SelectSearchArticle(i,it,param);
				goto NeuerZeiger;
			}
		}
		if (param->m_preisbis && param->m_preisvon ) {
			CString t = it->GetPrice();
			if (param->m_bis > atof(t) && param->m_von < atof(t) ) {
				i = SelectSearchArticle(i,it,param);
				goto NeuerZeiger;
			}
		}
		if (param->m_dateien) {
			itemline += it->GetPicture() +  it->GetDetailPicture() + it->GetTemplate();
		}
		if (param->m_lists) {
			itemline += it->GetListbox1() + it->GetListbox2();
		}

		if (!param->m_preisvon && !param->m_preisbis) {

			if(!param->m_grossklein) itemline.MakeUpper();
			if (suchwort2.GetLength() > 0) {
				if ((itemline.Find(suchwort1) >= 0) && (itemline.Find(suchwort2) >= 0)) {
					i = SelectSearchArticle(i,it,param);
				}
			} else { // nur suchwort 1
				if ((itemline.Find(suchwort1) >= 0) || (suchwort1.GetLength() == 0)) {
					i = SelectSearchArticle(i,it,param);
				}
			}
		}

NeuerZeiger:
		(GetDocument()->myitems).GetNext(p);

	}

	// Falls in Artikelnummer gesucht wird und auch Varianten durchsucht werden sollen
	if (param->m_varianten && param->m_itemid) {
		POSITION pos = GetDocument()->mysubitems.GetHeadPosition();
		while (pos) {
			CSubItem *pSubItem = GetDocument()->mysubitems.GetAt(pos);
			if (CString(pSubItem->GetIdNr()).Find(param->m_suchbegriff) > -1) {
				// Variante mit Artikelnummer gefunden...
				pos = GetDocument()->myitems.GetHeadPosition();
				// ... jetzt den entsprechenden Hauptartikel suchen und ausgeben
				while (pos) {
					CItem* pItem = GetDocument()->myitems.GetAt(pos);
					if (CString(pItem->GetIdNr()) == pSubItem->GetItemRef()) {
						i = SelectSearchArticle(i, pItem, param);
						break;
					}
					GetDocument()->myitems.GetNext(pos);
				}
				break;
			}
			GetDocument()->mysubitems.GetNext(pos);
		}
	}

	if (m_active != IDS_SEARCHARTICLE_LV)
		ShowView(IDS_SEARCHARTICLE_LV);

}





void CIstoolMView::refreshView() {
	SetupDynColumns();

//	if (m_active == IDS_SUBARTICLE_LV);

	if ((m_active == IDS_ARTICLE_LV) && (m_selectedPage))	
		showViewCat();
}




void CIstoolMView::showViewCat(CPage* page)
{ 
	CItem* first;

	if (!page) return;
	CWaitCursor _w;
	m_selectedPage = page;
    m_IstoolView.DeleteAllItems();
	// neu Icon
	LV_ITEM aListItem;
	aListItem.iImage = 14;
	aListItem.cchTextMax = 40;
	aListItem.mask =(LVIF_PARAM|LVIF_TEXT|LVIF_IMAGE);
	aListItem.pszText = "Artikel neu";
	aListItem.iItem = 0;
	aListItem.iSubItem= 0;
	aListItem.lParam= (long) 0;
	m_IstoolView.InsertItem(&aListItem);

    first = page->GetItem();
    int i  = 1;
    CItem* item=first;
	while (item) 
	{
		insertCat(item,i);
		if (item == m_selectedItem) { //gleiches Item slektieren
			m_IstoolView.SetItemState(i,LVIS_SELECTED,LVIS_SELECTED);
			m_IstoolView.Update(i);
		}
		++i;
		item=item->GetNext();
	}

	ShowView(IDS_ARTICLE_LV);
}

void CIstoolMView::showViewSubCat(CPage* page)
{ 
	CItem* first;

	if (!page) return;
	CWaitCursor _w;
	m_selectedPage = page;
    m_IstoolSubView.DeleteAllItems();

    first = page->GetItem();
    int i  = 0;
    CItem* item=first;
	while (item) 
	{
		insertSubCat(item,i,&m_IstoolSubView);
		if (item == m_selectedItem) { //gleiches Item slektieren
//			DisableOnSelectionChange = TRUE;
			m_IstoolSubView.SetItemState(i,LVIS_SELECTED,LVIS_SELECTED);
			m_IstoolSubView.Update(i);
//			DisableOnSelectionChange = TRUE;
		}

		++i;
		item=item->GetNext();
	}
	ShowView(IDS_SUBARTICLE_LV);
	CIstoolRVSubkat* pRV = (CIstoolRVSubkat*) pMFRAME->GetRightPaneView();
	if (pRV) {
		
		CWnd *b1, *b2;
		b1 = pRV->GetDlgItem(IDC_NEXT);
		b2 = pRV->GetDlgItem(IDC_PREV);
		if (b1 && b2) {
			b1->EnableWindow(TRUE);
			b2->EnableWindow(TRUE);
		}
	}
}


void CIstoolMView::showViewStat()
{ 
	if (m_StatView.GetItemCount() == 0) {
		if (!GetDocument()->mystats.IsEmpty()) {
			CWaitCursor _w;
			CStatObj *stat = (GetDocument()->mystats).GetHead();
			POSITION p = (stat->mysitems).GetHeadPosition();
			//vorallokiern
			m_StatView.SetItemCount(stat->mysitems.GetCount());
			m_StatView.SetRedraw(FALSE); 
			CStatItem* si;
			int i = 0;
			while (p) {
				si = (CStatItem*) stat->mysitems.GetAt(p);
				insertStatItem(si,i);
				stat->mysitems.GetNext(p);
				++i ;
			}
			m_StatView.SetRedraw(TRUE); // turn drawing back on and update the window
			m_StatView.Invalidate();
			m_StatView.UpdateWindow();
		}
		//m_StatView.EnableToolTips();
	}
	m_StatView.redraw();
	ShowView(IDS_STATISTIC_LV);
	m_StatView.ReSortItems();
}

void CIstoolMView::showViewStatCustomer()
{ 
	if (m_StatViewCustomer.GetItemCount() == 0) {
		if (!GetDocument()->mystats.IsEmpty()) {
			CWaitCursor _w;
			CStatObj *stat = (GetDocument()->mystats).GetHead();
			POSITION p = (stat->myuser).GetHeadPosition();
			CStatUser* si;
			int i = 0;
			while (p) {
				// ist client nicht in Liste oder ist dieser Eintrag älter als 8 Stunden ?
				// client eintragen
				// falls schon eingetragen Dauer aktualisieren
				// ist es eine Bestellung Bestellflag
				// ist es Warenkorb Warenkorb erhöhen
				si = (CStatUser*) (stat->myuser).GetAt(p);
				insertStatItemCustomer(si,i);
				stat->myuser.GetNext(p);
				++i ;
			}
		}
		//m_StatViewCustomer.EnableToolTips();
	}
	m_StatViewCustomer.redraw();
	ShowView(IDS_STATISTIC_CUSTOMER_LV);
	m_StatViewCustomer.ReSortItems();
}


void CIstoolMView::showViewStatOrders()
{ 
	if (m_StatViewOrder.GetItemCount() == 0) {
		if (!GetDocument()->mystats.IsEmpty()) {
			CWaitCursor _w;
			CStatObj *stat = (GetDocument()->mystats).GetHead();
			POSITION p = (stat->mysitems).GetHeadPosition();
			CStatItem* si;
			int i = 0;
			while (p) {
				si = (CStatItem*) stat->mysitems.GetAt(p);
				// placecartxx
				if ((si->request).Left(strlen("placecart")) == CString("placecart")) {
					insertStatItemOrder(si,i);
					++i;
				}
				(stat->mysitems).GetNext(p);
			}
		}
		//m_StatViewOrder.EnableToolTips();
	}
	m_StatViewOrder.redraw();
	ShowView(IDS_STATISTIC_ORDER_LV);
	m_StatViewOrder.ReSortItems();
}

void CIstoolMView::showViewStatSearch()
{ 
	if (m_StatViewSearch.GetItemCount() == 0) {
		if (!GetDocument()->mystats.IsEmpty()) {
			CWaitCursor _w;
			CStatObj *stat = (GetDocument()->mystats).GetHead();
			POSITION p = (stat->mysearch).GetHeadPosition();
			CStatSearch* si;
			int i = 0;
			while (p) {
				si = stat->mysearch.GetAt(p);
				insertStatItemSearch(si,i);
				++i;
				(stat->mysearch).GetNext(p);
			}
		}
		//m_StatViewSearch.EnableToolTips();
	}
	m_StatViewSearch.redraw();
	ShowView(IDS_STATISTIC_SEARCH_LV);
	m_StatViewSearch.ReSortItems();
}

void CIstoolMView::showViewStatSearchNF()
{
	m_isin_list.RemoveAll();
	m_StatViewSearchNF.deleteAllItems();
	//if (m_StatViewSearchNF.GetItemCount() == 0) {
		if (!GetDocument()->mystats.IsEmpty()) {
			CWaitCursor _w;
			CStatObj *stat = (GetDocument()->mystats).GetHead();
			POSITION p = (stat->mysearch).GetHeadPosition();
			CStatSearch* si;
			int i = 0;
			while (p) {
				si = stat->mysearch.GetAt(p);
				if (si->status == "") {
					insertStatItemSearchNF(si,i);
				}
				
				++i;
				(stat->mysearch).GetNext(p);
			}
		}
		m_StatViewSearchNF.redraw();
	//}
	ShowView(IDS_STATISTIC_SEARCHNF_LV);
}

void CIstoolMView::showViewDownload()
{ 
	if (m_StatViewDownload.GetItemCount() == 0) {
		if (!GetDocument()->mystats.IsEmpty()) {
			CWaitCursor _w;
			CStatObj *stat = (GetDocument()->mystats).GetHead();

			POSITION p = (stat->mysitems).GetHeadPosition();
			CStatItem* si;
			int i = 0;
			while (p) {
				si = (CStatItem*) stat->mysitems.GetAt(p);
				if (si->request == "esdget") {
					insertStatItemDownload(si,i);
					++i ;
				}
				stat->mysitems.GetNext(p);
			}
		}
		m_StatViewDownload.EnableToolTips();
	}
	ShowView(IDS_STATISTIC_DOWNLOAD_LV);
	m_StatViewDownload.ReSortItems();
}

#include "statdetailinfo.h"
void CIstoolMView::ShowStatinfo(CStatItem* pStatItem, CStatUser* pStatUser, CStatSearch* pStatSearch) {
	CStatDetailInfo* pInfo = NULL;
	CWaitCursor _w;
	if (pStatItem) pInfo = new CStatDetailInfo(pStatItem, GetDocument());
	else if (pStatUser) pInfo = new CStatDetailInfo(pStatUser, GetDocument());
	else if (pStatSearch) pInfo = new CStatDetailInfo(pStatSearch, GetDocument());
	else {
		// Alle Pointer NULL
		// Kann uU bei Downloads auftreten
		CString path = GetDocument()->m_shop.m_Catalog + "\\_statinfotmp.html";
		CStdioFile html;
		if (html.Open(path, CFile::modeCreate | CFile::modeWrite)) {
			html.WriteString("<html><head></head><body></body></html>");
			html.Close();
			GetDocument()->m_pHTMLView->navigate(path);
		} 
		return;
	}

	CString path = pInfo->generateInfoHtml();
	if (path.GetLength()) GetDocument()->m_pHTMLView->navigate(path);
}

#define REPORTDIR (CString) "reports"
#define REPORTNAME (CString) "report-"
void CIstoolMView::showViewReport()
{
	CFileFind ff;
	CString dir = GetDocument()->m_shop.m_Catalog + "\\" + REPORTDIR;
	int i =0;
	m_StatViewReport.DeleteAllItems();


	LV_ITEM aListItem;
	aListItem.cchTextMax = 200;
	aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
	aListItem.iImage = 14;
	CString tmp = "Neuer Bericht";
	aListItem.pszText = tmp.GetBuffer(128);
	aListItem.iItem = i;
	aListItem.iSubItem= 0;
	m_StatViewReport.InsertItem(&aListItem);
	++i;


	if (ff.FindFile(dir + "\\*.html")) {
		BOOL notlast;
		do {
			notlast = ff.FindNextFile();
			if (!ff.IsDots()) {
				if (!ff.IsDirectory()) {

					CString name = ff.GetFileName();
					name.Replace(REPORTNAME,"");
					name.Replace(".html","");
					
					/*
					int pos = name.Find("-");
					CString start = name.Left(pos);
					CString stop  = name.Right(name.GetLength() - pos -1);
					*/

					CStringArray substrs;
					if (!CUtil::split("-", name, &substrs)) {
						AfxMessageBox("ungültiger Dateiname des Berichts: " + name);
					} else {
						CString start = substrs[0];
						CString stop  = substrs[1];
						CString merch = "alle";
						if (substrs.GetCount() >= 3) {
							merch = substrs[2];
						}

						LV_ITEM aListItem;
						aListItem.cchTextMax = 200;
						aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
						aListItem.iImage = 20;
						CString tmp = ff.GetFileName();
						aListItem.pszText = tmp.GetBuffer(128);
						aListItem.iItem = i;
						aListItem.iSubItem= 0;
						m_StatViewReport.InsertItem(&aListItem);

						aListItem.mask =(LVIF_TEXT);

						aListItem.pszText = start.GetBuffer(128);
						aListItem.iItem = i;
						aListItem.iSubItem= 1;
						m_StatViewReport.SetItem(&aListItem);

						aListItem.pszText =	stop.GetBuffer(128);
						aListItem.iItem = i;
						aListItem.iSubItem= 2;
						m_StatViewReport.SetItem(&aListItem);

						aListItem.pszText =	merch.GetBuffer(128);
						aListItem.iItem = i;
						aListItem.iSubItem= 3;
						m_StatViewReport.SetItem(&aListItem);

						++i;
					}
				}
			}
		} while (notlast);
	}


	ff.Close();
	ShowView(IDS_STATISTIC_REPORT_LV);
}

#include "UPDialog.h"

bool GetReportMinMaxProc(const CUPDUPDATA* pCUPDUPData)
{
	void** pData = (void**)pCUPDUPData->GetAppData();
	CString *strPath		= (CString*)		pData[0];
	CIstoolDoc *pDoc		= (CIstoolDoc*)		pData[1];
	CTime* pTMin			= (CTime*)			pData[2];
	CTime* pTMax			= (CTime*)			pData[3];

	*pTMin = 0;
	*pTMax = 0;

	pCUPDUPData->SetProgress(_T("Berichtserstellung wird vorbereitet..."),0);

	try {
		CSQLite sql(pISTOOLDOC->GetSQLiteDBFile());
		CSQLite::dt_resultset rs;
		if (!sql.Select("SELECT MIN(RTIME) FROM STATITEMS", &rs)) {
			AfxMessageBox(sql.GetLastSQLError());
			return false;
		}
		pCUPDUPData->SetProgress(_T("Berichtserstellung wird vorbereitet..."),33);
		if (!rs.rows.GetCount()) {
			AfxMessageBox("Es sind keine Statistikdaten verfügbar.\nDas Erstellen eines Berichtes ist nicht möglich.");
			return false;
		}
		*pTMin = (__time64_t) _atoi64(rs.rows[0]->GetAt(0));

		if (!sql.Select("SELECT MAX(RTIME) FROM STATITEMS", &rs)) {
			AfxMessageBox(sql.GetLastSQLError());
			return false;
		}
		pCUPDUPData->SetProgress(_T("Berichtserstellung wird vorbereitet..."),66);
		if (!rs.rows.GetCount()) {
			AfxMessageBox("Es sind keine Statistikdaten verfügbar.\nDas Erstellen eines Berichtes ist nicht möglich.");
			return false;
		}
		*pTMax = (__time64_t) _atoi64(rs.rows[0]->GetAt(0));

		pCUPDUPData->SetProgress(_T("Berichtserstellung wird vorbereitet..."),100);
	} catch (CString err) {
		AfxMessageBox(err);
		return false;
	}

	return true;
}

bool CreateReportProc(const CUPDUPDATA* pCUPDUPData)
{
	void** pData = (void**)pCUPDUPData->GetAppData();
	CString *strPath		= (CString*)		pData[0];
	CIstoolDoc *pDoc		= (CIstoolDoc*)		pData[1];
	CString* pStrStart		= (CString*)		pData[2];
	CString* pStrEnd		= (CString*)		pData[3];
	CTime* pTStart			= (CTime*)			pData[4];
	CTime* pTEnd			= (CTime*)			pData[5];
	int* pMerchID			= (int*)			pData[6];
	
	pCUPDUPData->SetProgress(_T("Erstelle Bericht..."),0);
	
	int nTODO = 9;
	int nDONE = 0;

	CString strStart = *pStrStart;
	CString strEnd = *pStrEnd;

	// Für Dateinamen des Berichtes
	CString merch = "-alle";
	if (*pMerchID) {
		merch.Format("-%d", *pMerchID);
	}

   

			int user = 0;//stat->myuser.GetCount();
			int show = 0;
			int showd = 0;
			int placecart = 0;
			int delcart = 0;
			int chgzone = 0;
			int chgzahl = 0;
			int showidfr = 0;
			int showidfrpre = 0;
			int order = 0;
			int odersum = 0;
			int placecartsum = 0;
			int orderstep2 = 0;
			int orderstep3 = 0;
			int orderstep4 = 0;
			int formsubmit = 0;
			int search	   = 0; // suche

			float ordersum = 0.0;

			CString strImgVisitors = "";
			CString strImgSales = "";

			CObList adconvlist;

			int nAdsources = 0;
			CMapStringToOb hashAdsources;
			CStringArray arrAdsources; 
			
			CMap<int, int, int, int> hashSubmittedForms;

			CString filtermerch = "";
			if (*pMerchID) { // Falls != 0 nach entsprechender Händler ID filtern
				filtermerch.Format(" AND HAENDLERID=%d ", *pMerchID);
			}


pCUPDUPData->SetProgress("Erstelle Bericht...", (int)((float)1 / (float)nTODO * 100.));
			int page = CStatItemList::Analyse(adconvlist,show,showd,placecart,delcart,chgzone,chgzahl,
				showidfr,showidfrpre,order,odersum,placecartsum,orderstep2,orderstep3,orderstep4,ordersum,formsubmit,hashSubmittedForms,search,strStart,strEnd,*pMerchID);

			// Eindeutige Besucher
			// SELECT SESSIONID,KUNDENNR,COUNT(*) AS cnt FROM STATITEMS GROUP BY SESSIONID,KUNDENNR HAVING cnt > 1
			//user = ; 

			try {
				CSQLite sql(pDoc->GetSQLiteDBFile());
				CSQLite::dt_resultset rs;

				if (!(sql.Select("SELECT SESSIONID,COUNT(*) AS cnt FROM STATITEMS WHERE RTIME>=" + strStart + " AND RTIME<="+ strEnd + filtermerch +" GROUP BY SESSIONID HAVING cnt > 1", &rs))) {
					AfxMessageBox(sql.GetLastSQLError());
					return false;
				}

				user = rs.rows.GetCount();

pCUPDUPData->SetProgress("Erstelle Bericht...", (int)((float)2 / (float)nTODO * 100.));
				

				// Anzahl der Adsources
				if (!sql.Select("SELECT DISTINCT ADSOURCE FROM STATITEMS WHERE (RTIME>=" + strStart + " AND RTIME<="+ strEnd + filtermerch + ") ORDER BY ADSOURCE ASC;", &rs)) {
					AfxMessageBox(sql.GetLastSQLError());
					return false;
				}

pCUPDUPData->SetProgress("Erstelle Bericht...", (int)((float)3 / (float)nTODO * 100.));
				nAdsources = rs.rows.GetCount();

				if (nAdsources) { // Sind Infos in diesem Zeitraum geloggt?
				
					// Füllen des Hashes
					hashAdsources.InitHashTable((UINT)(nAdsources*1.2)); // 20% grösser soll am schnellsten sein...
					for (int i = 0; i < rs.rows.GetCount(); i++) {
						CString strAdsourceName = rs.rows[i]->GetAt(0);
						ASConversionSum* p = new ASConversionSum(); // TODO: delete
						p->Name = strAdsourceName;
						hashAdsources.SetAt(strAdsourceName, (CObject*)p);
						arrAdsources.Add(strAdsourceName);
					}

					// Jetzt werden die Daten für die Adsources abgefragt...
					if (!sql.Select("SELECT ADSOURCE, COUNT(*) AS cnt FROM STATITEMS WHERE (RTIME>=" + strStart + " AND RTIME<="+ strEnd + filtermerch + ") GROUP BY SESSIONID,ADSOURCE HAVING cnt>1;", &rs)) {
						AfxMessageBox(sql.GetLastSQLError());
						return false;
					}

					for (int i = 0; i < rs.rows.GetCount(); i++) {
						CString strAdsource	= rs.rows[i]->GetAt(0);
						int nPageViews		= atoi(rs.rows[i]->GetAt(1));
						ASConversionSum* p	= 0;
						
						if (hashAdsources.Lookup(strAdsource, (CObject*&)p)) {
							++p->LeadCount;
							p->PageCount += nPageViews;
						} else {
	#ifdef _DEBUG
							AfxMessageBox("Interner Fehler: Element für adsource " + strAdsource + " nicht im Hash gefunden!\nAbbruch!");
							return false;
	#endif
						}
					}

pCUPDUPData->SetProgress("Erstelle Bericht...", (int)((float)4 / (float)nTODO * 100.));
					if (!sql.Select("SELECT ADSOURCE, COUNT(*), SUM(WKPRODSUM) FROM STATITEMS WHERE REQUEST = 'order' AND (RTIME>=" + strStart + " AND RTIME<="+ strEnd + filtermerch + ") GROUP BY ADSOURCE;", &rs)) {
						AfxMessageBox(sql.GetLastSQLError());
						return false;
					}
					
					for (int i = 0; i < rs.rows.GetCount(); i++) {
						CString strAdsource = rs.rows[i]->GetAt(0);
						int nOrders			= atoi(rs.rows[i]->GetAt(1));
						CString strOrdersum	= rs.rows[i]->GetAt(2);
						strOrdersum.Replace(".", ",");
						double nOrdersum	= atof(strOrdersum);
						//nOrdersum /= 100.; // Sind in Cent gespeichert  

						TRACE("ORDERSUM %s - %f\n", strOrdersum, nOrdersum);

						ASConversionSum* p		= 0;
						
						if (hashAdsources.Lookup(strAdsource, (CObject*&)p)) {
							p->OrderCount = nOrders;
							p->Amount = (float)nOrdersum;
						}
					}
				}

pCUPDUPData->SetProgress("Erstelle Verlaufsgraphik (Umsatz)...", (int)((float)5 / (float)nTODO * 100.));
				// Graph (Umsatz) einfügen
				{
					__time64_t nStart = pTStart->GetTime();
					__time64_t nEnd = pTEnd->GetTime();

					nsChart::CDataSeriesArray series;
					nsChart::CDataSeries serie;
					nsChart::CDataPoint point;
					
					while (nStart < nEnd) {
						__time64_t d1 = nStart;
						__time64_t d2 = nStart + 24*60*60;
						nStart = d2; // Ein Tag weiter
						
						CString query = "";
						query.Format("SELECT SUM(WKPRODSUM) FROM STATITEMS WHERE REQUEST='order' AND RTIME >= %I64d AND RTIME < %I64d "+ filtermerch, d1, d2);
						
						if (!sql.Select(query, &rs)) {
							AfxMessageBox(sql.GetLastSQLError()); 
							return false;
						}

						point.m_dX = (double)d1;
						point.m_dY = atof(rs.rows[0]->GetAt(0));
						serie.AddDataPoint(&point);
					}
					
					//CString rep_period = stat->GetTimeSpan();
					CString dir = pDoc->m_shop.m_Catalog + "\\" + REPORTDIR;
					CString rep_period = "";
					rep_period.Format("%02d.%02d.%02d-%02d.%02d.%02d",
						pTStart->GetDay(), pTStart->GetMonth(), pTStart->GetYear()-2000,
						pTEnd->GetDay(), pTEnd->GetMonth(), pTEnd->GetYear()-2000);
					CString name = dir + "\\" + REPORTNAME + rep_period + merch + "_sales.png";
					CChartDlg dlg(CChartDlg::MY_CHART_TYPE::Umsatz ,&serie, "Verlaufsübersicht: Umsatz", "", "Umsatz in €");
					dlg.ExportToImage(pDoc, name, 500, 400);

					strImgSales = REPORTNAME + rep_period + merch + "_sales.png";
				}

pCUPDUPData->SetProgress("Erstelle Verlaufsgraphik (Besucher)...", (int)((float)6 / (float)nTODO * 100.));
				// Graph (Besucher) einfügen
				{
					__time64_t nStart = pTStart->GetTime();
					__time64_t nEnd = pTEnd->GetTime();

					nsChart::CDataSeriesArray series;
					nsChart::CDataSeries serie;
					nsChart::CDataPoint point;
					
					while (nStart < nEnd) {
						__time64_t d1 = nStart;
						__time64_t d2 = nStart + 24*60*60;
						nStart = d2; // Ein Tag weiter
						
						CString query = "";
						query.Format("SELECT SESSIONID,COUNT(*) AS cnt FROM STATITEMS WHERE RTIME >= %I64d AND RTIME < %I64d " +filtermerch+ " GROUP BY SESSIONID", d1, d2);
						
						if (!sql.Select(query, &rs)) {
							AfxMessageBox(sql.GetLastSQLError()); 
							return false;
						}

						point.m_dX = (double)d1;
						point.m_dY = rs.rows.GetCount();
						serie.AddDataPoint(&point);
					}
					
					//CString rep_period = stat->GetTimeSpan();
					CString dir = pDoc->m_shop.m_Catalog + "\\" + REPORTDIR;
					CString rep_period = "";
					rep_period.Format("%02d.%02d.%02d-%02d.%02d.%02d",
						pTStart->GetDay(), pTStart->GetMonth(), pTStart->GetYear()-2000,
						pTEnd->GetDay(), pTEnd->GetMonth(), pTEnd->GetYear()-2000);
					CString name = dir + "\\" + REPORTNAME + rep_period + merch + "_visitors.png";
					CChartDlg dlg(CChartDlg::MY_CHART_TYPE::Besucher ,&serie, "Verlaufsübersicht: Besucher", "", "Besucher");
					dlg.ExportToImage(pDoc, name, 500, 400);

					strImgVisitors = REPORTNAME + rep_period + merch + "_visitors.png";
				}

				sql.FreeResultset(&rs);
			} catch (CString error) {
				AfxMessageBox(error);
				return false;
			}

pCUPDUPData->SetProgress("Erstelle Bericht...", (int)((float)7 / (float)nTODO * 100.));
			CString content = "";
			CString line = "";
			CStdioFile f;
			CString rep_templ =	((CIstoolApp*) AfxGetApp())->m_ProgDir + "\\..\\template\\report.html";

			if (f.Open(rep_templ,CFile::modeRead)) {
		
				while (f.ReadString(line)) content += line;
	
				f.Close();
			}

pCUPDUPData->SetProgress("Erstelle Bericht...", (int)((float)8 / (float)nTODO * 100.));
			pDoc->m_pMListView->SetIdentifier(content,"rbeginn",pTStart->Format("%d.%m.%y"));
			pDoc->m_pMListView->SetIdentifier(content,"rende",pTEnd->Format("%d.%m.%y"));


			pDoc->m_pMListView->SetIdentifier(content,"rpage",page);
			pDoc->m_pMListView->SetIdentifier(content,"ruser",user);
			pDoc->m_pMListView->SetIdentifier(content,"rshow",show);
			pDoc->m_pMListView->SetIdentifier(content,"rshowd",showd);
			pDoc->m_pMListView->SetIdentifier(content,"rsearch",search);
			pDoc->m_pMListView->SetIdentifier(content,"rdelcart",delcart);
			pDoc->m_pMListView->SetIdentifier(content,"rplacecart",placecart);
			pDoc->m_pMListView->SetIdentifier(content,"rchgzone",chgzone);
			pDoc->m_pMListView->SetIdentifier(content,"rchgzahl",chgzahl);
			pDoc->m_pMListView->SetIdentifier(content,"rshowidfrpre",showidfrpre);
			pDoc->m_pMListView->SetIdentifier(content,"rshowidfr",showidfr);
			pDoc->m_pMListView->SetIdentifier(content,"rorderstep2",orderstep2);
			pDoc->m_pMListView->SetIdentifier(content,"rorderstep3",orderstep3);
			pDoc->m_pMListView->SetIdentifier(content,"rorderstep4",orderstep4);
			pDoc->m_pMListView->SetIdentifier(content,"rorder",order);
			pDoc->m_pMListView->SetIdentifier(content,"rordersum",ordersum);
			pDoc->m_pMListView->SetIdentifier(content,"rformsubmittotal",formsubmit);

			pDoc->m_pMListView->SetIdentifier_peruser(content,"page",page,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"user",user,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"show",show,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"showd",showd,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"search",search,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"delcart",delcart,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"placecart",placecart,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"chgzone",chgzone,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"chgzahl",chgzahl,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"showidfrpre",showidfrpre,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"showidfr",showidfr,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"orderstep2",orderstep2,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"orderstep3",orderstep3,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"orderstep4",orderstep4,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"order",order,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"ordersum",ordersum,user);
			pDoc->m_pMListView->SetIdentifier_peruser(content,"formsubmittotal",formsubmit,user);

			pDoc->m_pMListView->SetIdentifier_perpage(content,"page",page,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"user",user,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"show",show,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"showd",showd,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"search",search,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"delcart",delcart,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"placecart",placecart,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"chgzone",chgzone,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"chgzahl",chgzahl,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"showidfrpre",showidfrpre,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"showidfr",showidfr,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"orderstep2",orderstep2,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"orderstep3",orderstep3,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"orderstep4",orderstep4,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"order",order,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"ordersum",ordersum,page);
			pDoc->m_pMListView->SetIdentifier_perpage(content,"formsubmittotal",formsubmit,page);

			// Ausgabe der Übersicht der aufgerufenen Formulare, gruppiert nach Form-ID
			{
				POSITION pos = hashSubmittedForms.GetStartPosition();
				int key = 0, val = 0;
				while (pos) {
					hashSubmittedForms.GetNextAssoc(pos, key, val);
					//TRACE("D, %d, %d\n", key, val);

					CString formname = "";
					formname.Format("%d", key);

					POSITION posForm = pISTOOLDOC->mypages.GetHeadPosition();
					while (posForm) {
						CPage* pObj = pISTOOLDOC->mypages.GetAt(posForm);
						if (pObj->GetIntIdNr() == key) {
							formname += " - " + pObj->GetTitel();
							break;
						}
						pISTOOLDOC->mypages.GetNext(posForm);
					}
					
					pDoc->m_pMListView->SetIdentifier(content,"formsubmitname",formname);
					pDoc->m_pMListView->SetIdentifier(content,"rformsubmit",val);
					pDoc->m_pMListView->SetIdentifier_peruser(content,"formsubmit",val,user);
					pDoc->m_pMListView->SetIdentifier_perpage(content,"formsubmit",val,page);
				}
			}
			
			for (int i = 0; i < arrAdsources.GetCount(); i++) {
				ASConversionSum *ass = NULL;
				hashAdsources.Lookup(arrAdsources[i], (CObject*&)ass);
				pDoc->m_pMListView->SetIdentifier(content,"asname",(ass->Name != "" ? ass->Name : "(ohne)") );
				pDoc->m_pMListView->SetIdentifier(content,"aspagecount",ass->PageCount);
				pDoc->m_pMListView->SetIdentifier(content,"asleadcount",ass->LeadCount);
				pDoc->m_pMListView->SetIdentifier(content,"asordercount",ass->OrderCount);
				pDoc->m_pMListView->SetIdentifier(content,"asamount",ass->Amount);
				pDoc->m_pMListView->SetIdentifier(content,"plasordercount",(float)((float)ass->OrderCount/((float)ass->LeadCount + 0.001)));
				pDoc->m_pMListView->SetIdentifier(content,"plasamount",(float)((float)ass->Amount/((float)ass->LeadCount + 0.001)));
			}


			pDoc->m_pMListView->SetIdentifier(content,"rimgvisitors","<img border=\"0\" src=\"" + strImgVisitors + "\">");
			pDoc->m_pMListView->SetIdentifier(content,"rimgsales","<img border=\"0\" src=\"" + strImgSales + "\">");
			
pCUPDUPData->SetProgress("Erstelle Bericht...", (int)((float)9 / (float)nTODO * 100.));

			// remove unused Identifieres
			CUtil::RemoveIdent(content);

			CString rep_period = "";
			rep_period.Format("%02d.%02d.%02d-%02d.%02d.%02d",
				pTStart->GetDay(), pTStart->GetMonth(), pTStart->GetYear()-2000,
				pTEnd->GetDay(), pTEnd->GetMonth(), pTEnd->GetYear()-2000);
			CString name = REPORTNAME + rep_period + merch + ".html";
			CString path = pDoc->m_pMListView->SaveReport(content,name);

			pDoc->m_pHTMLView->navigate(path);

		



	pCUPDUPData->SetProgress(_T("Fertig!"),100);	//Set Both Progress Text and Bar*/
	
	return true;	// Return true to indicate everything has completed successfully
}

void CIstoolMView::CreateReport() {
	CTime tStart;
	CTime tEnd;
	
	CTime tMin;
	CTime tMax;

	int nMerchID = 0; // Händler-ID (0: alle, sonst ID)

	CWaitCursor w;

	{
		CString strPath = pISTOOLDOC->GetSQLiteDBFile();
		void* CUPParams[4] = { &strPath, pISTOOLDOC, &tMin, &tMax };
		CUPDialog dlg(AfxGetMainWnd()->GetSafeHwnd(), GetReportMinMaxProc, &CUPParams, "Bitte warten...", TRUE /* Abbruch erlaubt? */);
		dlg.DoModal();

		// Keine Daten verfügbar
		if (tMin == 0 || tMax == 0) return;
	}

	CReportOptions optiondlg(&tStart, &tEnd, &tMin, &tMax, &nMerchID);
	if (optiondlg.DoModal() != IDOK) {
		return;
	}

	__time64_t dStart = tStart.GetTime();
	__time64_t dEnd = tEnd.GetTime();

	CString strStart = "";
	CString strEnd = "";

    strStart.Format("%u", dStart);	
	strEnd.Format("%u", dEnd);

	CArray<int, int> merchids;

	if (nMerchID == 0) {			// für alle Händler zusammen
		merchids.Add(0);
	} else if (nMerchID == 1) {		// für jeden Händler einzeln
		POSITION pos = pISTOOLDOC->myhaendlerlist.GetHeadPosition();
		while (pos) {
			CHaendlerData* pMerch = pISTOOLDOC->myhaendlerlist.GetAt(pos);
			if (pMerch) {
				int merchid = atoi(pMerch->Gethid());
				merchids.Add(merchid);	
			} 
			pISTOOLDOC->myhaendlerlist.GetNext(pos);
		}
	} else {						// für den ausgewählten Händler
		merchids.Add(nMerchID);
	}

	for (int i = 0; i < merchids.GetCount(); i++) {
		int nCurMerchID = merchids[i];
		CString strPath = pISTOOLDOC->GetSQLiteDBFile();
		CString strTitle = "Bitte warten...";
		if (nCurMerchID) {
			strTitle.Format("Händler: %d...", nCurMerchID);
		}
		void* CUPParams[7] = { &strPath, pISTOOLDOC, &strStart, &strEnd, &tStart, &tEnd, &nCurMerchID };
		CUPDialog dlg(AfxGetMainWnd()->GetSafeHwnd(), CreateReportProc, &CUPParams, strTitle, TRUE /* Abbruch erlaubt? */);
		dlg.DoModal();
	}
	
}

void CIstoolMView::ShowReport() {
	// Problembehebung: Falls "neuer Report" angeklickt wurde geht ein modaler Dlg auf.
	// Wenn dieser wieder geschlossen wird, bekommt das Listctrl den Focus und
	// erhält die itemchanged-MSG erneut.
	int index = m_StatViewReport.GetNextItem(-1,LVNI_SELECTED);
	if (m_nLastSelectedReport == index) return;

	m_nLastSelectedReport = index;
	if (index>= 0) {
		if (index == 0) { // Klick auf Neu Icon
			CreateReport();
			showViewReport();
		} else {	// Gültiger Report markiert
			CString path = GetDocument()->m_shop.m_Catalog + "\\" + REPORTDIR 
							+ "\\" + m_StatViewReport.GetItemText(index,0);
			GetDocument()->m_pHTMLView->navigate(path);
		}
	}
}

void CIstoolMView::SetIdentifier(CString &buffer,CString identifier, int value) {
	CString val;
	val.Format("%d",value);
	CString ident = "__" + identifier + "__";
	CUtil::ReplaceFirst2(buffer,ident,val);
}

void CIstoolMView::SetIdentifier(CString &buffer,CString identifier, float value) {
	CString val;
	val.Format("%6.2f",value);
	CString ident = "__" + identifier + "__";
	CUtil::ReplaceFirst2(buffer,ident,val);
}

void CIstoolMView::SetIdentifier(CString &buffer,CString identifier, CString val) {
	CString ident = "__" + identifier + "__";
	CUtil::ReplaceFirst2(buffer,ident,val);
}

void CIstoolMView::SetIdentifier_peruser(CString &buffer,CString identifier, int value, int user) {
	SetIdentifier_peruser(buffer, identifier, (float)value, user);
}

void CIstoolMView::SetIdentifier_peruser(CString &buffer,CString identifier, float value, int user) {
	CString val;
	if (user)	val.Format("%4.1f",(float)1000*value/(float)user);
	else		val = "-";

	CString ident = "__pu" + identifier + "__";
	CUtil::ReplaceFirst2(buffer,ident,val);
}

void CIstoolMView::SetIdentifier_perpage(CString &buffer,CString identifier, int value, int page) {
	SetIdentifier_perpage(buffer, identifier, (float)value, page);
}

void CIstoolMView::SetIdentifier_perpage(CString &buffer,CString identifier, float value, int page) {
	CString val;
	if (page)	val.Format("%4.1f",(float)1000*value/(float)page);
	else		val = "-";
	CString ident = "__pp" + identifier + "__";
	CUtil::ReplaceFirst2(buffer,ident,val);
}

CString CIstoolMView::SaveReport(CString buffer, CString name) {

	CString dir = GetDocument()->m_shop.m_Catalog + "\\" + REPORTDIR;
	// Datei speichern
	CUtil::SaveFile(name,buffer,dir);
	// Pfad zurückgeben
	return dir + "\\" + name;
}





void CIstoolMView::insertList(COrderList* item, int i)
{
	LV_ITEM aListItem;
	aListItem.cchTextMax = 40;

	aListItem.mask =(LVIF_PARAM|LVIF_TEXT|LVIF_IMAGE);
	aListItem.pszText = item->productid.GetBuffer(256);
	aListItem.iItem = i;
	aListItem.iSubItem= 0;
	aListItem.lParam= (long) item;
//	int c =m_AuftrView.InsertItem(&aListItem);

	aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
	aListItem.pszText = item->price.GetBuffer(256);
	aListItem.iItem = i;
	aListItem.iSubItem= 1;
//	m_AuftrView.SetItem(&aListItem);

	aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
	aListItem.pszText = item->count.GetBuffer(256);
	aListItem.iItem = i;
	aListItem.iSubItem= 2;
//	m_AuftrView.SetItem(&aListItem);

//	CString Descr = SearchItemDesc(item->productid);
	aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
//	aListItem.pszText = Descr.GetBuffer(1024); 
	aListItem.iItem = i;
	aListItem.iSubItem= 3;
//	m_AuftrView.SetItem(&aListItem);
}



void CIstoolMView::insertCat(CItem *item,int nr)
{
	LV_ITEM aListItem;
	HDITEM  aHeaderItem; 
	aListItem.cchTextMax = 40;
	CString Name;

	if (!item)
		return;

	int cnt = m_IstoolView.m_wndFlatHeader.GetItemCount();

	for(int i=0; i < cnt; ++i) {
		aHeaderItem.mask = HDI_TEXT;
		aHeaderItem.cchTextMax = 256;
		aHeaderItem.pszText = Name.GetBuffer(256);
		m_IstoolView.m_wndFlatHeader.GetItem(i,&aHeaderItem);
		if (i==0) {	 // Artikelnummer mit Icon
			// Ist es ein Gutschein
			if (item->IsVoucher()) {
				aListItem.iImage = 31;
			}
			else
			{

				if (!item->GetLink())
					if (item->GetSubItem()) 
						aListItem.iImage = 15;
					else
						if ( item->GetDetailAvaliable() ) 
							aListItem.iImage = 9;
						else
							aListItem.iImage = 3;
				else			
					if (item->GetSubItem()) 
						aListItem.iImage = 26;
					else
						if ( item->GetDetailAvaliable() ) 
							aListItem.iImage = 13;
						else
							aListItem.iImage = 12;
			}				

			aListItem.mask =(LVIF_PARAM|LVIF_TEXT|LVIF_IMAGE);
			CString  val = item->GetDatabyName(Name);
 			aListItem.pszText = val.GetBuffer(256);
			aListItem.iItem = nr;
			aListItem.iSubItem= 0;
			aListItem.lParam= (long) item;
			m_IstoolView.InsertItem(&aListItem);

		} else {
			aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
			CString  val = item->GetDatabyName(Name);
			aListItem.pszText = val.GetBuffer(256);
			aListItem.iItem = nr;
			aListItem.iSubItem= i;
			m_IstoolView.SetItem(&aListItem);
		}
	}
}

void CIstoolMView::insertSubCat(CItem *item,int i, CFlatListCtrl* view, BOOL update)
{
	LV_ITEM aListItem;
	aListItem.cchTextMax = 40;
	if (item && item->itemexroot) { //gülig ?
		if (item->itemexroot->hidden) {
			aListItem.iImage = 0;
		//unverändert
		} else if (!item->itemexroot->modified) {
			// Ist es ein Gutschein
			if (item->IsVoucher()) {
				aListItem.iImage = 29;
			} 
			else
			if (!item->GetLink())
				if (item->GetSubItem()) 
					aListItem.iImage = 15;
				else
					if ( item->GetDetailAvaliable() ) 
						aListItem.iImage = 9;
					else
						aListItem.iImage = 3;
			else			
				if (item->GetSubItem()) 
					aListItem.iImage = 21;
				else
					if ( item->GetDetailAvaliable() ) 
						aListItem.iImage = 13;
					else
						aListItem.iImage = 12;

		} else { //verändert
			// Ist es ein Gutschein
			if (item->IsVoucher()) {
				aListItem.iImage = 30;
			} 
			else
			if (!item->GetLink())
				if (item->GetSubItem()) 
					aListItem.iImage = 16;
				else
					if ( item->GetDetailAvaliable() ) 
						aListItem.iImage = 10;
					else
						aListItem.iImage = 4;
			else			
				if (item->GetSubItem()) 
					aListItem.iImage = 20;
				else
					if ( item->GetDetailAvaliable() ) 
						aListItem.iImage = 19;
					else
						aListItem.iImage = 22;
		}
		

		aListItem.mask =(LVIF_PARAM|LVIF_TEXT|LVIF_IMAGE);
		aListItem.pszText = item->GetIdNr();
		aListItem.iItem = i;
		aListItem.iSubItem= 0;
		aListItem.lParam= (long) item;
		if (update) {
			view->SetItem(&aListItem);
		} else {
			view->InsertItem(&aListItem);
		}
		aListItem.mask =(LVIF_TEXT);
		aListItem.pszText = item->GetBestellNrEx();
		aListItem.iItem = i;
		aListItem.iSubItem= 1;
		view->SetItem(&aListItem);

		aListItem.pszText = item->GetDescription();
		aListItem.iItem = i;
		aListItem.iSubItem= 2;
		view->SetItem(&aListItem);

		aListItem.pszText = item->GetPriceEx();
		aListItem.iItem = i;
		aListItem.iSubItem= 3;
		view->SetItem(&aListItem);

		aListItem.pszText = item->getStafp1Ex();
		aListItem.iItem = i;
		aListItem.iSubItem= 4;
		view->SetItem(&aListItem);

		aListItem.pszText = item->getStafm1Ex();
		aListItem.iItem = i;
		aListItem.iSubItem= 5;
		view->SetItem(&aListItem);
	}
}

//listet die Artikel und Subkatalog-Artikel als Ergebnis 
//der Suche
void CIstoolMView::insertSearchCat(CItem *item,int i, BOOL subcat)
{
	LV_ITEM aListItem;
	aListItem.cchTextMax = 40;
	if (!item) return; // Fehler
	if (item->itemexroot && subcat) { //gülig und Subkatalog ?
		if (item->itemexroot->hidden) {
			aListItem.iImage = 0;
		//unverändert
		} else if (!item->itemexroot->modified) {
			// Ist es ein Gutschein
			if (item->IsVoucher()) {
				aListItem.iImage = 29;
			} 
			else
			if (!item->GetLink())
				if (item->GetSubItem()) 
					aListItem.iImage = 27;
				else
					if ( item->GetDetailAvaliable() ) 
						aListItem.iImage = 23;
					else
						aListItem.iImage = 24;
			else			
				if (item->GetSubItem()) 
					aListItem.iImage = 28;
				else
					if ( item->GetDetailAvaliable() ) 
						aListItem.iImage = 26;
					else
						aListItem.iImage = 25;

		} else { //verändert
			// Ist es ein Gutschein
			if (item->IsVoucher()) {
				aListItem.iImage = 30;
			}
			else
			if (!item->GetLink())
				if (item->GetSubItem()) 
					aListItem.iImage = 16;
				else
					if ( item->GetDetailAvaliable() ) 
						aListItem.iImage = 10;
					else
						aListItem.iImage = 4;
			else			
				if (item->GetSubItem()) 
					aListItem.iImage = 20;
				else
					if ( item->GetDetailAvaliable() ) 
						aListItem.iImage = 19;
					else
						aListItem.iImage = 22;
		}
	} else { //Hauptkatalog
		// Ist es ein Gutschein
		if (item->IsVoucher()) {
			aListItem.iImage = 29;
		}
		else
		if (!item->GetLink())
			if (item->GetSubItem()) 
				aListItem.iImage = 15;
			else
				if ( item->GetDetailAvaliable() ) 
					aListItem.iImage = 9;
				else
					aListItem.iImage = 3;
		else			
			if (item->GetSubItem()) 
				aListItem.iImage = 21;
			else
				if ( item->GetDetailAvaliable() ) 
					aListItem.iImage = 13;
				else
					aListItem.iImage = 12;
	}

	aListItem.mask =(LVIF_PARAM|LVIF_TEXT|LVIF_IMAGE);
	aListItem.pszText = item->GetIdNr();
	aListItem.iItem = i;
	aListItem.iSubItem= 0;
	aListItem.lParam= (long) item;
	m_IstoolSearchView.InsertItem(&aListItem);

	aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
	aListItem.iItem = i;
	aListItem.iSubItem= 1;
	if (subcat) {
		aListItem.pszText = item->GetPriceEx();
	} else {
		aListItem.pszText = item->GetPrice();
	}
	m_IstoolSearchView.SetItem(&aListItem);

	aListItem.pszText = item->GetDescription();
	aListItem.iItem = i;
	aListItem.iSubItem= 2;
	m_IstoolSearchView.SetItem(&aListItem);
}



void CIstoolMView::insert_newCat(CItem *x,int index)
{
	ASSERT(x);
	ASSERT(m_selectedPage);
	x->setPageRef(m_selectedPage->GetIdNr ());
	x->SetParent(m_selectedPage);

	if (m_selectedPage->GetItem() == 0) {  // Seite leer
		m_selectedPage->SetItem(x);
		x->SetPrev(0);
		x->SetNext(0);
		index = 1;
		GetDocument()->myitems.AddHead(x);
	} else {	// an Position vor dem existierndem Item einfügen
		CItem* f = (CItem*) m_IstoolView.GetItemData(index);
		x->SetNext(f);
		x->SetPrev(f->GetPrev());
		if (f->GetPrev()) (f->GetPrev())->SetNext(x);
		f->SetPrev(x);
		POSITION p = GetDocument()->myitems.Find(f);
		GetDocument()->myitems.InsertBefore(p,x);
	} 
	// Reihenfolgeänderung
	x->PositionModified();

	if (!x->GetLink()) { //nicht fü Links
		if (!x->GetSubItem()) 
		{// find subitems
			CSubItemList &l = GetDocument()->mysubitems;
			POSITION p = l.GetHeadPosition();
			CSubItem* sit;
			while (p) { 
	 			sit = l.GetAt(p);
				if ((sit->GetPrev() == NULL) && (sit->GetItemRef()== x->GetIdNr()) ) {
					x->SetSubItem(sit); break;
				}
				l.GetNext(p);
			}
		}
	}    
	insertCat(x,index); // in aktuelle Seite

	x->SetParent(m_selectedPage);
	if (!x->GetLink()) { //if original object
		// find linked objs, set new itemadr.
		CItemList &l = GetDocument()->myitems;
		POSITION p = l.GetHeadPosition();
		CItem* it;
		while (p) { 
	 		it = l.GetAt(p);
			if (it->GetLink() && ((CString) x->GetIdNr() == (CString)it->GetIdNr())) {
				it->linkobj = x;
			}
			l.GetNext(p);
		}
	} else { // new Link
		//Verknüpfung mit neuem Link setzen
		CItemList &l = GetDocument()->myitems;
		POSITION p = l.GetHeadPosition();
		CItem* it;
		while (p) { 
	 		it = l.GetAt(p);
			if (!it->GetLink() && ((CString) x->GetIdNr() == (CString)it->GetIdNr())) {
				x->linkobj = it;
			}
			l.GetNext(p);
		}
	}

	//Falls Anfang der Liste Verweis in die Seite eintragen
	if (index==1) {
		m_selectedPage->SetItem(x);
	}
	GetDocument()->SetModifiedFlag(TRUE);
	GetDocument()->m_pTabView->UpdateCat();
//	GetDocument()->UpdateAllViews(NULL);
}



void CIstoolMView::insertStatItem(CStatItem *si,int i)
{
			/*LV_ITEM aListItem;
			aListItem.cchTextMax = 40;
			aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
			aListItem.iImage = 6;
			CString TimeStr=si->rtime.Format("%d.%m.%y %X");
			aListItem.pszText = TimeStr.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 0;
			m_StatView.InsertItem(&aListItem);

			aListItem.pszText = si->request.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 1;
			m_StatView.SetItem(&aListItem);

			aListItem.pszText = si->client.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 2;
			m_StatView.SetItem(&aListItem);

			aListItem.pszText = si->productid.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 3;
			m_StatView.SetItem(&aListItem);

			aListItem.pszText = si->kundennr.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 4;
			m_StatView.SetItem(&aListItem);

			aListItem.pszText = si->haendlerid.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 5;
			m_StatView.SetItem(&aListItem);

			aListItem.pszText = si->browser.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 6;
			m_StatView.SetItem(&aListItem);

			aListItem.pszText = si->wkprodsum.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 7;
			m_StatView.SetItem(&aListItem);

			aListItem.pszText = si->adsource.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 8;
			m_StatView.SetItem(&aListItem);

			*/ //m_StatView.SetItemData(i, (DWORD) si);
			m_StatView.addItem(si, i);
}

void CIstoolMView::insertStatItemDownload(CStatItem *si,int i)
{
	LV_ITEM aListItem;
	aListItem.cchTextMax = 40;
	aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
	aListItem.iImage = 6;
	CString TimeStr=si->rtime.Format("%d.%m.%y %X");
	aListItem.pszText = TimeStr.GetBuffer(128);
	aListItem.iItem = i;
	aListItem.iSubItem= 0;
	m_StatViewDownload.InsertItem(&aListItem);

	aListItem.pszText = si->sessionid.GetBuffer(128);
	aListItem.iItem = i;
	aListItem.iSubItem= 1;
	m_StatViewDownload.SetItem(&aListItem);

	aListItem.pszText = si->productid.GetBuffer(128);
	aListItem.iItem = i;
	aListItem.iSubItem= 2;
	m_StatViewDownload.SetItem(&aListItem);

	CStatObj *stat = (GetDocument()->mystats).GetHead();
	POSITION p = (stat->myorders).GetHeadPosition();
	while (p) {
		COrderItem *oi = (stat->myorders).GetAt(p);
		if (oi->sessionid == si->sessionid) {

			aListItem.iItem = i;
			aListItem.iSubItem= 3;
			CString TimeStr=oi->rtime.Format("%d.%m.%y %X");
			aListItem.pszText = TimeStr.GetBuffer(128);
			m_StatViewDownload.SetItem(&aListItem);

			CString tmp = oi->name + (CString)", " +  oi->vorname;
			aListItem.pszText = tmp.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 4;
			m_StatViewDownload.SetItem(&aListItem);

			aListItem.pszText = oi->firma.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 5;
			m_StatViewDownload.SetItem(&aListItem);

			aListItem.pszText = oi->email.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 6;
			m_StatViewDownload.SetItem(&aListItem);

			aListItem.pszText = oi->tel.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 7;
			m_StatViewDownload.SetItem(&aListItem);


			m_StatViewDownload.SetItem(&aListItem);
			m_StatViewDownload.SetItemData(i, (DWORD) si);
			break;
		}
		(stat->myorders).GetNext(p);
	}
}


void CIstoolMView::insertStatItemCustomer(CStatUser *si,int i)
{
			/*LV_ITEM aListItem;
			aListItem.cchTextMax = 40;
			aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
			aListItem.iImage = 6;
			CString TimeStr=si->rtime.Format("%d.%m.%y %X");
			aListItem.pszText = TimeStr.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 0;
			m_StatViewCustomer.InsertItem(&aListItem);

			CString sestime;
			sestime.Format("%d min",si->sessionlength);
			aListItem.pszText = sestime.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 1;
			m_StatViewCustomer.SetItem(&aListItem);

			aListItem.pszText = si->client.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 2;
			m_StatViewCustomer.SetItem(&aListItem);

			aListItem.pszText = si->kundennr.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 3;
			m_StatViewCustomer.SetItem(&aListItem);

			aListItem.pszText = si->haendlerid.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 4;
			m_StatViewCustomer.SetItem(&aListItem);

			CString tmp;
			tmp.Format("%d",si->incartcnt);
			aListItem.pszText = tmp.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 5;
			m_StatViewCustomer.SetItem(&aListItem);

			tmp.Format("%d",si->ordercnt);
			aListItem.pszText = tmp.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 6;
			m_StatViewCustomer.SetItem(&aListItem);

			aListItem.pszText = si->browser.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 7;
			m_StatViewCustomer.SetItem(&aListItem);

			if ((si->ordercnt == 0) && (si->incartcnt)) 
				aListItem.pszText = "Abbruch";
			else
				if (si->ordercnt > 0)
					aListItem.pszText = "Kauf";
				else 
					aListItem.pszText = "n.a.";

			aListItem.iItem = i;
			aListItem.iSubItem= 8;
			m_StatViewCustomer.SetItem(&aListItem);

			m_StatViewCustomer.SetItemData(i, (DWORD) si);*/
			m_StatViewCustomer.addItem(si, i);
}


void CIstoolMView::insertStatItemOrder(CStatItem *si,int i)
{
			/*LV_ITEM aListItem;
			aListItem.cchTextMax = 40;
			aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
			aListItem.iImage = 6;
			CString TimeStr=si->rtime.Format("%d.%m.%y %X");
			aListItem.pszText = TimeStr.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 0;
			m_StatViewOrder.InsertItem(&aListItem);

			aListItem.pszText = si->productid.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 1;
			m_StatViewOrder.SetItem(&aListItem);

			aListItem.pszText = si->client.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 2;
			m_StatViewOrder.SetItem(&aListItem);

			aListItem.pszText = si->kundennr.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 3;
			m_StatViewOrder.SetItem(&aListItem);

			aListItem.pszText = si->haendlerid.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 4;
			m_StatViewOrder.SetItem(&aListItem);

			aListItem.pszText = si->browser.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 5;

			m_StatViewOrder.SetItem(&aListItem);
			m_StatViewOrder.SetItemData(i, (DWORD) si);*/
			m_StatViewOrder.addItem(si, i);
}

void CIstoolMView::insertStatItemSearch(CStatSearch *si,int i)
{
			/*LV_ITEM aListItem;
			aListItem.cchTextMax = 40;
			aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
			aListItem.iImage = 6;
			CString TimeStr=si->rtime.Format("%d.%m.%y %X");
			aListItem.pszText = TimeStr.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 0;
			m_StatViewSearch.InsertItem(&aListItem);

			aListItem.pszText = si->searchword.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 1;
			m_StatViewSearch.SetItem(&aListItem);

			aListItem.pszText = si->foundcnt.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 2;
			m_StatViewSearch.SetItem(&aListItem);

			aListItem.pszText = si->client.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 3;
			m_StatViewSearch.SetItem(&aListItem);

			aListItem.pszText = si->kundennr.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 4;
			m_StatViewSearch.SetItem(&aListItem);

			aListItem.pszText = si->haendlerid.GetBuffer(128);
			aListItem.iItem = i;
			aListItem.iSubItem= 5;
			m_StatViewSearch.SetItem(&aListItem);
			m_StatViewSearch.SetItemData(i, (DWORD) si);*/
			m_StatViewSearch.addItem(si, i);
}

void CIstoolMView::insertStatItemSearchNF(CStatSearch *si, int i)
{
	
	if (si->foundcnt == "0")
	{
		CString sw = si->searchword;
		if (m_isin_list.Find(sw)) return;
		m_isin_list.AddHead(sw);
		m_StatViewSearchNF.addItem(si);
	}
}


void CIstoolMView::OnEditCopy() 
{
	int index;
	if ((index = m_IstoolView.GetNextItem(-1,LVNI_FOCUSED))>= 1) {
		COleDataSource*	pSource = new COleDataSource();
		CSharedFile	sf(GMEM_MOVEABLE|GMEM_DDESHARE|GMEM_ZEROINIT);
		CArchive ar(&sf,CArchive::store);

        // Anzahl zu kopierender Artikel ermitteln (ohne den 0., falls mit markiert)
	    POSITION pos = m_IstoolView.GetFirstSelectedItemPosition();
	    int count=0;
	    while (pos)
	    {
	      if(0==(index = m_IstoolView.GetNextSelectedItem(pos))) continue;  // index 0 überspringen
          count++;
        }

		// Definition der Benutzerdef. Felder speichern
		CItem::extra_attrib_name.Serialize(ar);

		// Artikelanzahl und danach die Artikel speichern
	    ar << count;

		pos = m_IstoolView.GetFirstSelectedItemPosition();
		while (pos)
		{
    	  if(0==(index = m_IstoolView.GetNextSelectedItem(pos))) continue;  // index 0 überspringen
 		  CItem* pi = (CItem*) m_IstoolView.GetItemData(index);
	      pi->Serialize(ar);
		  // suche Varianten
		  int count = 0; 
		  if (!pi->GetLink()) {// bei Verknüpfung keine Subitems kopieren
			  POSITION subpos = GetDocument()->mysubitems.GetHeadPosition();
			  while (subpos) { //Anzahl ermitteln
				  CSubItem* s = GetDocument()->mysubitems.GetAt(subpos);
				  if (s->GetItemRef() == pi->GetIdNr()) {
					 ++count;		
				  }
				  GetDocument()->mysubitems.GetNext(subpos);
			  }
		  }
		  ar << count;
		  POSITION subpos = GetDocument()->mysubitems.GetHeadPosition();
		  while (subpos && count) {
			  CSubItem* s = GetDocument()->mysubitems.GetAt(subpos);
			  if (s->GetItemRef() == pi->GetIdNr()) {
				 s->Serialize(ar);		
			  }
			  GetDocument()->mysubitems.GetNext(subpos);
		  }
		}
		ar.Close();
		HGLOBAL hMem = sf.Detach();
		if (!hMem) return;
		pSource->CacheGlobalData(m_nIDClipisitem, hMem);
		pSource->SetClipboard();
	}
}


void CIstoolMView::OnEditCut() 
{
	OnEditCopy();
	OnEditDelete();
   	GetDocument()->m_pTabView->UpdateCat();    // Aktualisierung der Ansicht
}

#include "autogenimage.h"
void CIstoolMView::OnEditPaste() 
{
	COleDataObject	obj;
    CTypedPtrList< CObList, CItem* > stack;

	if (!m_selectedPage) return;

	if (!obj.AttachClipboard()) return;

	if (!obj.IsDataAvailable(m_nIDClipisitem)) return;
	
	HGLOBAL hmem = obj.GetGlobalData(m_nIDClipisitem);
	CMemFile sf((BYTE*) ::GlobalLock(hmem), ::GlobalSize(hmem));
	CArchive ar(&sf,CArchive::load);
	//SCHEMA aktualisieren
	ar.SetObjectSchema(SCHEMA);
	int index;
	CItem* x;
	if ((index = m_IstoolView.GetNextItem(-1,LVNI_FOCUSED))>= 1) ;
	else index = 1;
	int count;

	// Definition der Benutzerdef. Felder auslesen und mit der
	// hier gültigen Definition vergleichen
	CCatAttribNameList srcattribs;
	srcattribs.Serialize(ar);
	ar >> count;

	if (!CItem::extra_attrib_name.compareLists(&srcattribs)) {
		CString msg = _T("Der Artikel kann nicht eingefügt werden.\n");
		if (count > 1) msg = _T("Die Artikel können nicht eingefügt werden.\n");
		msg += _T("Die benutzerdefinierten Felder dieses Shops entsprechen nicht denen des einzufügenden Artikels.");
		AfxMessageBox(msg);
		ar.Close();
		::GlobalUnlock(hmem);
		return;
	}

	while (count) {
		x = new CItem(ar);
		
		BOOL bInsert = TRUE;
		
		x->Created = CTime::GetCurrentTime();
		x->SetModified();
		if (!x->GetLink()) {
			UniqeItem(x);
			// Benutzerdefinierte Felder Item
			// Pointer einrichten, da bei Serialisierung
			// die Pointer zu den Namen noch nicht vorliegt
			if (!CItem::extra_attrib_name.IsEmpty()) {
					POSITION pad = x->extra_attrib_data.GetHeadPosition();
					while (pad) {
						CCatAttribData *ad = x->extra_attrib_data.GetAt(pad);
						POSITION pan = CItem::extra_attrib_name.GetHeadPosition();
						while (pan) {
							CCatAttribName *an = CItem::extra_attrib_name.GetAt(pan);
							if ((ad->name == an->name) && 
								(an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) {
								ad->Setup(an);
								break;
							}
							CItem::extra_attrib_name.GetNext(pan);
						}
						x->extra_attrib_data.GetNext(pad);
				}	
			}

			{ // Wenn Bilder autom. generiert werden: Neuerstellung erzwingen! (Artikelnr ändert sich)
				POSITION pos = pISTOOLDOC->myautogenimages.GetHeadPosition();
				while (pos) {
					CAutoGenImage* pAutoGen = pISTOOLDOC->myautogenimages.GetAt(pos);
					// Feld kann generiert werden?
					if (pAutoGen->getSrc() != "") {
						// FileObj gültig?
						CFileObj* pFile = x->getFileObjByName(pAutoGen->getField());
						if (pFile) {
							// Wird Bild generiert?
							if (pFile->getAutoGenImg()) {
								pFile->setAutoGenImgSrcFile("");
							}
						}
					}
					pISTOOLDOC->myautogenimages.GetNext(pos);
				}
			}
		} else {
			// Prüfen, ob Verknüpfung / Artikel mit selber Artikelnummer 
			// schon in dieser Kategorie vorhanden ist.
			// Falls ja: Einfügen nicht durchführen!
			CItem* testitem = m_selectedPage->GetItem();
			while (testitem) {
				if (!strcmp(testitem->GetIdNr(), x->GetIdNr())) {
					bInsert = FALSE;
					AfxMessageBox("Verknüpfung wird nicht eingefügt da sich in der gewählten Kategorie schon ein Artikel mit der gleichen Artikelnummer befindet.");
					return;
				}
				testitem = testitem->GetNext();
			}

			if (bInsert) {
				// Prüfen, ob Originalartikel im Shop wegen
				// a) Verkn. Copy und Paste aus 2 verschiedenen Projekten oder
				// b) Verkn. Copy, Original löschen, Paste
				// In beiden Fällen ist später Link==1 und Linkobj==NULL, was heisst,
				// dass die Verknüpfung ohne Originalartikel übernommen wird.
				bInsert = FALSE;
				POSITION pos = pISTOOLDOC->myitems.GetHeadPosition();
				while (pos) {
					CItem* it = pISTOOLDOC->myitems.GetAt(pos);
					if (!it->GetLink() && !it->linkobj) {
						if (!strcmp(it->GetIdNr(), x->GetIdNr())) {
							bInsert = TRUE; // OK, Originalartikel gefunden...
							break;
						}
					}
					pISTOOLDOC->myitems.GetNext(pos);
				}
			}
			if (!bInsert) {
				AfxMessageBox("Verknüpfung wird nicht eingefügt da der Originalartikel nicht im Shop gefunden wurde.");
				return;
			}
			
		}

		
		CItemEx *p = x->itemexroot; //subcat items neu übertragen
		while (p) {
			p->Modified = CUtil::GetModiTime();
			p=p->next;
		}

		int cntsub;
		ar >> cntsub;
		CSubItem *s =NULL,*old=NULL;
		while (cntsub) { // Anzahl subartikel
			s = new CSubItem(ar);
			if (!x->GetLink())	UniqeSitem(s);
			s->SetItemRef(x->GetIdNr());
			s->SetPrev(old);
			if (old) old->SetNext(s); else x->SetSubItem(s);
			old =s;
			s->SetModified();

			// Damit Varianten auch in die Subkataloge eingetragen werden
			CSubItemEx* pSubcatVariant = s->subitemexroot;
			while (pSubcatVariant) {
				pSubcatVariant->Modified = CUtil::GetModiTime();
				pSubcatVariant = pSubcatVariant->GetNext();
			}

 			if (bInsert) GetDocument()->mysubitems.AddTail(s);
			else delete s;
			--cntsub;
		}
		if (s) s->SetNext(NULL);
		// Reihenfolge vertauschen push
		if (bInsert) { stack.AddHead(x); x->notstored = TRUE; }
		else { delete x; x = NULL; }

		--count;	
	};
	// pop und einfügen
	BOOL bModified = stack.GetCount();
	POSITION p = stack.GetHeadPosition();
	while(p) {
		CItem *x = stack.GetAt(p);
		//this->DumpItemList("[+] pasting item %d (%p)\n", index, x);
		insert_newCat(x,index);
		stack.GetNext(p);
	}
	ar.Close();
	::GlobalUnlock(hmem);
	
	if (bModified) GetDocument()->SetModifiedFlag(TRUE);

	// Den eingefügten Artikel selektieren!
	// ___
	// Anmerkung: Es werden alle Artikel selektiert, deren Artikelnummer gleich anfängt.
	// Vermutlich aufgrund von GetIntIdNr()!
	for (int icount = 1; icount < m_IstoolView.GetItemCount(); icount++) {
		CString curId = (CString) ((CItem*)m_IstoolView.GetItemData(icount))->GetIdNr();
		CString strSelectedItem = "";		
		BOOL bInList = FALSE;
		POSITION pos = stack.GetHeadPosition();
		
		// Aktueller Artikel in der Liste der eingefügten?
		while (pos) {
			CItem* pItem = stack.GetAt(pos);
			strSelectedItem = (CString) pItem->GetIdNr();
			if (curId.CompareNoCase(strSelectedItem) == 0) {
				bInList = TRUE;
				stack.RemoveAt(pos);	// Laufzeitverbesserung?!
				break;
			}
			stack.GetNext(pos);
		}

		if (bInList) {
			m_IstoolView.SetItemState(icount, LVIS_SELECTED, LVIS_SELECTED);
			m_IstoolView.SetItemState(icount, LVIS_FOCUSED , LVIS_FOCUSED );
		} else {
			m_IstoolView.SetItemState(icount, 0, LVIS_SELECTED);
			m_IstoolView.SetItemState(icount, 0, LVIS_FOCUSED );
		}
	}
}



DROPEFFECT CIstoolMView::OnDragEnter(COleDataObject* pObj, DWORD dwKeyState, CPoint pt) 
{
	return OnDragOver( pObj, dwKeyState, pt );
}

BOOL CIstoolMView::OnDrop(COleDataObject* pObj, DROPEFFECT dropEffect, CPoint pt) 
{
	if (m_active != IDS_ARTICLE_LV) return FALSE;
	LV_HITTESTINFO t1;
	t1.pt = pt;
	if (m_IstoolView.HitTest(&t1) == -1) return FALSE;
	int index = t1.iItem;
	if (index == 0) return FALSE;

	FORMATETC ef;
	ef.cfFormat = m_nIDClipisitem;
    ef.tymed = TYMED_HGLOBAL;
    ef.dwAspect = DVASPECT_CONTENT;
    ef.ptd =  NULL;
    ef.lindex = -1;

    STGMEDIUM   stg;
    if( !pObj->GetData( m_nIDClipisitem, &stg, &ef)) return FALSE;

	HGLOBAL hmem = pObj->GetGlobalData(m_nIDClipisitem);
	CMemFile sf((BYTE*) ::GlobalLock(hmem), ::GlobalSize(hmem));
	CArchive ar(&sf,CArchive::load);

	CTypedPtrList <CObList, CItem*> li;
	CItem* x;
	int count;

	// Definition der Benutzerdef. Felder auslesen und mit der
	// hier gültigen Definition vergleichen
	CCatAttribNameList srcattribs;
	srcattribs.Serialize(ar);
	ar >> count;

	if (!CItem::extra_attrib_name.compareLists(&srcattribs)) {
		CString msg = _T("Der Artikel kann nicht eingefügt werden.\n");
		if (count > 1) msg = _T("Die Artikel können nicht eingefügt werden.\n");
		msg += _T("Die benutzerdefinierten Felder dieses Shops entsprechen nicht denen des einzufügenden Artikels.");
		AfxMessageBox(msg);
		ar.Close();
		::GlobalUnlock(hmem);
		return FALSE;
	}

	while (count) {
		x = new CItem(ar);
		x->SetModified();

		// Benutzerdefinierte Felder Item
		// Pointer einrichten, da bei Serialisierung
		// die Pointer zu den Namen noch nicht vorliegt
		if (!CItem::extra_attrib_name.IsEmpty()) {
			POSITION pad = x->extra_attrib_data.GetHeadPosition();
			while (pad) {
				CCatAttribData *ad = x->extra_attrib_data.GetAt(pad);
				POSITION pan = CItem::extra_attrib_name.GetHeadPosition();
				while (pan) {
					CCatAttribName *an = CItem::extra_attrib_name.GetAt(pan);
					if ((ad->name == an->name) && 
						(an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) {
						ad->Setup(an);
						break;
					}
					CItem::extra_attrib_name.GetNext(pan);
				}
				x->extra_attrib_data.GetNext(pad);
			}	
		}

		CItemEx *p = x->itemexroot; //subcat items neu übertragen
		while (p) {
			p->Modified = CUtil::GetModiTime();
			p=p->next;
		}
		x->notstored = TRUE;
		li.AddTail(x);
		--count;
		int cntsub;
		ar >> cntsub;
		CSubItem *s =NULL,*old=NULL;
		while (cntsub) { // Anzahl subartikel
			s = new CSubItem(ar);
			s->SetItemRef(x->GetIdNr());
			s->SetPrev(old);
			s->SetModified(); // Damit Varianten beim DB-Replizieren auch wieder eingefügt werden und nicht nur gelöscht.
			if (old) old->SetNext(s);
			else x->SetSubItem(s);
			old =s;
 		    GetDocument()->mysubitems.AddTail(s);
			--cntsub;
		}
		if (s) s->SetNext(NULL);
	}
	ar.Close();
	::GlobalUnlock(hmem);

	POSITION p = li.GetTailPosition();//li.GetHeadPosition(); => Rückwärts einfügen, sonst Reihenfolge verkehrt
	CItem* item;
	while (p) { 
		item = li.GetAt(p);
		insert_newCat(item,index);
		li.GetPrev(p);//li.GetNext(p);
	}
    return TRUE;	
}

DROPEFFECT CIstoolMView::OnDragOver(COleDataObject* pObj, DWORD dwKeyState, CPoint pt) 
{
	if (m_active != IDS_ARTICLE_LV) return DROPEFFECT_NONE;
	LV_HITTESTINFO t1;
	t1.pt = pt;
	/* Nicht im Listview? */
	if (m_IstoolView.HitTest(&t1) == -1) return DROPEFFECT_NONE;
	/* Über Index 0 (neuer Artikel)? */
	int index = t1.iItem;
	if (index == 0) return DROPEFFECT_NONE;

	/* Test ob in bestehende Selektion verschoben werden soll */
	int i;
	int iStart = -1;
	int iEnde = -1;
	/* Selektierten Bereich feststellen */
	if ((i = m_IstoolView.GetNextItem(-1,LVNI_SELECTED))> 0) {
		iStart = i;
		while ((i = m_IstoolView.GetNextItem(i, LVNI_SELECTED)) > 0) iEnde = i;
	}
	if ((iStart > -1) && (iEnde > -1) && ((index >= iStart) && (index <= iEnde))) {
		// Drop-Position im selektierten Bereich: Abbruch!
		return DROPEFFECT_NONE;
	}

	DROPEFFECT deResult = DROPEFFECT_NONE;
    if( pObj->IsDataAvailable(m_nIDClipisitem) )
    {
     // sre: if auskommentiert, da der Copy-Fall im weiteren Programm nicht behandelt wird
     //   if( dwKeyState & MK_CONTROL )
     //       deResult = DROPEFFECT_COPY;
     //   else
            deResult = DROPEFFECT_MOVE;
    }

    return deResult;	
}


void CIstoolMView::OnBegindrag(NMHDR* pNMHDR, LRESULT* pResult)    // sre verändert
{
	if ((GetKeyState(VK_LBUTTON) >= 0)) {
		*pResult = 0;
		return;
	}
	
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	CStringList selItems;

	int index = pNMListView->iItem;
	if (index == -1 || index == 0)  return;
	// Neu seit: HTMLEditor

	// Sheeet deaktivieren (Änderung können nicht mehr gespeichert werden) 
	CItemSheet *propSheet;
	CArtikelOptionenView* pView = GetDocument()->m_pRightView->m_pArtikelView;

	// Speichern, falls Änderungen durchgeführt wurden
	pView->SaveSheet();
	propSheet = pView->UpdatePropSheet(0,0,EDIT_NO_OPERATION,0);

	DisableOnSelectionChange = TRUE; // Select-Callback deaktivieren

	// Auch beim Subitem NULL als CItem eintragen, da sonst ungültiger Pointer!
	CIstoolRVSubkat* pViewSubkat = (CIstoolRVSubkat*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWSUBKAT);
	if (pViewSubkat) 
		((CIstoolRVSubkat*) pViewSubkat)->UpdatePropSheet(0, 0, 0, NULL, NULL);

	if (!(pView->m_bPinned	|| pISTOOLDOC->m_rvkip->m_bPinned))
		propSheet->SetTitle("Kein Artikel selektiert");		
	
	
	// Ende neu

	CItem* ip = (CItem*) m_IstoolView.GetItemData(index);
	CString strSelectedItem = (CString)ip->GetIdNr();
	ASSERT(ip);
	CSharedFile	sf(GMEM_MOVEABLE|GMEM_DDESHARE|GMEM_ZEROINIT);
	CArchive ar(&sf,CArchive::store);

	CList <int, int> idxl;
	CTypedPtrList <CObList, CItem*> li;
	
	// Definition der Benutzerdef. Felder speichern
	CItem::extra_attrib_name.Serialize(ar);

    // Sonderbehandlung für 0. Element (neuer Artikel)
    // aktuellen Schleifendurchlauf abbrechen
	POSITION pos = m_IstoolView.GetFirstSelectedItemPosition();
	int count=0;
	while (pos)
	{
	  if(0==(index = m_IstoolView.GetNextSelectedItem(pos))) continue;  // index 0 überspringen 
      count++;
    }
	ar << count;

    pos = m_IstoolView.GetFirstSelectedItemPosition();
	while (pos)
	{
	  if(0==(index = m_IstoolView.GetNextSelectedItem(pos))) continue;  // index 0 überspringen
	  idxl.AddTail(index);
	  CItem* pi = (CItem*) m_IstoolView.GetItemData(index);

			//m_IstoolView.SetItemData(index, NULL);

	  li.AddTail(pi);
	  selItems.AddTail((CString) pi->GetIdNr());
	  pi->Serialize(ar);
  	  // suche Varianten
	  int count = 0; 
	  POSITION subpos = GetDocument()->mysubitems.GetHeadPosition();
	  while (subpos) { //Anzahl ermitteln
		  CSubItem* s = GetDocument()->mysubitems.GetAt(subpos);
		  if (s->GetItemRef() == pi->GetIdNr()) {
			 ++count;		
		  }
		  GetDocument()->mysubitems.GetNext(subpos);
	  }
	  ar << count;
	  subpos = GetDocument()->mysubitems.GetHeadPosition();
	  while (subpos && count) {
		  CSubItem* s = GetDocument()->mysubitems.GetAt(subpos);
		  if (s->GetItemRef() == pi->GetIdNr()) {
			 s->Serialize(ar);		
		  }
		  GetDocument()->mysubitems.GetNext(subpos);
	  }
	}
	ar.Close();

	HGLOBAL hMem = sf.Detach();
	if (!hMem) return;

	COleDataSource	pSource;
    pSource.CacheGlobalData( m_nIDClipisitem,hMem);

	DROPEFFECT  de;
	/*
		Aus DoDragDrop wird erst zurückgesprungen wenn die Maustaste wieder losgelassen wird.
		Bis dahin werden zum Beispiel die Funktionen OnDragEnter und OnDrop aufgerufen.
	*/
    de = pSource.DoDragDrop( DROPEFFECT_COPY| DROPEFFECT_MOVE );
	
	// The drop is over - delete the drag item if
    // neccessary, and reset the drop target.
 
	DisableOnSelectionChange = FALSE;

	if( de == DROPEFFECT_MOVE ) {
		// Maustaste losgelassen und Artikel wurde verschoben
		POSITION pos = li.GetHeadPosition();
		POSITION p   = idxl.GetHeadPosition();

		int i = 0;  //Schleifenzähler
		while (pos)
		{

			CItem* ip = li.GetAt(pos);
    		index = idxl.GetAt(p); 

			// Varianten löschen
			/*
				Normalerweise würde das später im Destruktor von CItem gemacht.
				Die Abläufe beim Drag&Drop führen allerdings dazu, dass das nicht 
				automatisch geschieht. Grund:
				Der Artikel wird zunächst ein zweites Mal eingefügt und 
				erst danach wird die alte Version gelöscht. Wenn der Artikel jedoch 
				zwei Mal eingetragen ist, werden die Varianten im Konstruktor NICHT
				gelöscht!
			*/
			if (!ip->GetLink()) { 
				// Artikelverknüpfungen mit Varianten: Varianten NICHT! löschen. 
				// Wenn die hier gelöscht werden, werden die Varianten aus dem Shop entfernt aber nicht wieder eingefügt!
				// Es ist dann eine Datenbankneuanlage nötig damit die Varianten wieder im Shop erscheinen.
				ip->DeleteVariants();
			}
			
			// ausketten
			ip->unchainFromLinkedList();

			// -i korrigiert jeweils die Verschiebungen im Stapel
            // index enthält den Wert aus der ursprünglichen Liste der markierten Artikel
            // Wichtig für nicht zusammenhängend markierte Artikel
            if (m_selectedPage == ip->GetParent()) { // auf gleicher Seite
				if (ip == (CItem*) m_IstoolView.GetItemData(index-i)) 
					m_IstoolView.DeleteItem(index-i);
				else {
					// vorher eingefügt ? 
					if (ip == (CItem*) m_IstoolView.GetItemData(index+count-i)) 
						m_IstoolView.DeleteItem(index+count-i);
					else {ASSERT(0);}
				}
			}
			li.GetNext(pos);
            idxl.GetNext(p);
            i++;

			// do deletion
			CItemList &l = GetDocument()->myitems;
			POSITION p = l.GetHeadPosition();
			CItem* item;
			while (p) { 
				item = l.GetAt(p);
				if (item==ip ){
					l.RemoveAt(p);
					delete ip; // Deletion avoids memory leak.
                    break;     // Artikel gefunden, also Schleife abbrechen
				}
				l.GetNext(p);
			}
		}
		GetDocument()->SetModifiedFlag(TRUE);
	}
	*pResult = 0;
   	GetDocument()->m_pTabView->UpdateCat();                 // Aktualisierung   sre

	for (int icount = 1; icount < m_IstoolView.GetItemCount(); icount++) {
		CString curId = (CString) ((CItem*)m_IstoolView.GetItemData(icount))->GetIdNr();
		BOOL bInList = FALSE;
		
		POSITION pos = selItems.Find(curId);
		
		// Aktueller Artikel in der Liste der markierten?
		if (pos) {		
			bInList = TRUE;
			selItems.RemoveAt(pos);	// Laufzeitverbesserung?!
		}

		// Den verschobenen Artikel wieder selektieren!
		if (bInList) {
			m_IstoolView.SetItemState(icount, LVIS_SELECTED, LVIS_SELECTED);
			m_IstoolView.SetItemState(icount, LVIS_FOCUSED , LVIS_FOCUSED );
		} else {
			m_IstoolView.SetItemState(icount, 0, LVIS_SELECTED);
			m_IstoolView.SetItemState(icount, 0, LVIS_FOCUSED );
		}
	}
}


void CIstoolMView::ShowView( int i)
{
	if (i==IDS_SUBARTICLE_LV) {
		m_IstoolSearchView.ShowWindow(SW_HIDE);
		m_IstoolView.ShowWindow(SW_HIDE);
		m_StatView.ShowWindow(SW_HIDE);
		m_StatViewOrder.ShowWindow(SW_HIDE);
		m_StatViewCustomer.ShowWindow(SW_HIDE);
		m_StatViewSearch.ShowWindow(SW_HIDE);
		m_StatViewSearchNF.ShowWindow(SW_HIDE); //cru: für Suche
		m_StatViewDownload.ShowWindow(SW_HIDE);
		m_StatViewReport.ShowWindow(SW_HIDE);

		m_active = IDS_SUBARTICLE_LV;
		m_IstoolSubView.ShowWindow(SW_SHOW);
	} else if (i==IDS_ARTICLE_LV) {
		m_IstoolSearchView.ShowWindow(SW_HIDE);
		m_IstoolSubView.ShowWindow(SW_HIDE);
		m_StatView.ShowWindow(SW_HIDE);
		m_StatViewOrder.ShowWindow(SW_HIDE);
		m_StatViewCustomer.ShowWindow(SW_HIDE);
		m_StatViewSearch.ShowWindow(SW_HIDE);
		m_StatViewSearchNF.ShowWindow(SW_HIDE); //cru: für Suche
		m_StatViewDownload.ShowWindow(SW_HIDE);
		m_StatViewReport.ShowWindow(SW_HIDE);

		m_active = IDS_ARTICLE_LV;
		m_IstoolView.ShowWindow(SW_SHOW);
	} else  if (i==IDS_STATISTIC_LV)
	{
		m_IstoolSearchView.ShowWindow(SW_HIDE);
		m_IstoolSubView.ShowWindow(SW_HIDE);
		m_IstoolView.ShowWindow(SW_HIDE);
		m_StatViewOrder.ShowWindow(SW_HIDE);
		m_StatViewCustomer.ShowWindow(SW_HIDE);
		m_StatViewSearch.ShowWindow(SW_HIDE);
		m_StatViewSearchNF.ShowWindow(SW_HIDE); //cru: für Suche
		m_StatViewDownload.ShowWindow(SW_HIDE);
		m_StatViewReport.ShowWindow(SW_HIDE);

		m_active = IDS_STATISTIC_LV;
		m_StatView.ShowWindow(SW_SHOW);
	} else if (i==IDS_STATISTIC_ORDER_LV)
	{
		m_IstoolSearchView.ShowWindow(SW_HIDE);
		m_IstoolSubView.ShowWindow(SW_HIDE);
		m_StatView.ShowWindow(SW_HIDE);
		m_IstoolView.ShowWindow(SW_HIDE);
		m_StatViewCustomer.ShowWindow(SW_HIDE);
		m_StatViewSearch.ShowWindow(SW_HIDE);
		m_StatViewSearchNF.ShowWindow(SW_HIDE); //cru: für Suche
		m_StatViewDownload.ShowWindow(SW_HIDE);
		m_StatViewReport.ShowWindow(SW_HIDE);

		m_active = IDS_STATISTIC_ORDER_LV;
		m_StatViewOrder.ShowWindow(SW_SHOW);

	} else if (i==IDS_STATISTIC_SEARCH_LV)
	{
		m_IstoolSearchView.ShowWindow(SW_HIDE);
		m_IstoolSubView.ShowWindow(SW_HIDE);
		m_StatView.ShowWindow(SW_HIDE);
		m_IstoolView.ShowWindow(SW_HIDE);
		m_StatViewOrder.ShowWindow(SW_HIDE);
		m_StatViewCustomer.ShowWindow(SW_HIDE);
		m_StatViewSearchNF.ShowWindow(SW_HIDE); //cru: für Suche
		m_StatViewDownload.ShowWindow(SW_HIDE);
		m_StatViewReport.ShowWindow(SW_HIDE);

		m_active = IDS_STATISTIC_SEARCH_LV;
		m_StatViewSearch.ShowWindow(SW_SHOW);

	} else if (i==IDS_STATISTIC_CUSTOMER_LV)
	{
		m_IstoolSearchView.ShowWindow(SW_HIDE);
		m_IstoolSubView.ShowWindow(SW_HIDE);
		m_StatView.ShowWindow(SW_HIDE);
		m_IstoolView.ShowWindow(SW_HIDE);
		m_StatViewOrder.ShowWindow(SW_HIDE);
		m_StatViewSearch.ShowWindow(SW_HIDE);
		m_StatViewSearchNF.ShowWindow(SW_HIDE); //cru: für Suche
		m_StatViewDownload.ShowWindow(SW_HIDE);
		m_StatViewReport.ShowWindow(SW_HIDE);

		m_active = IDS_STATISTIC_CUSTOMER_LV;
		m_StatViewCustomer.ShowWindow(SW_SHOW);

	} else if (i==IDS_STATISTIC_SEARCHNF_LV) //cru: 
	{
		m_IstoolSearchView.ShowWindow(SW_HIDE);
		m_IstoolSubView.ShowWindow(SW_HIDE);
		m_StatView.ShowWindow(SW_HIDE);
		m_IstoolView.ShowWindow(SW_HIDE);
		m_StatViewOrder.ShowWindow(SW_HIDE);
		m_StatViewCustomer.ShowWindow(SW_HIDE);
		m_StatViewSearch.ShowWindow(SW_HIDE);
		m_StatViewDownload.ShowWindow(SW_HIDE);
		m_StatViewReport.ShowWindow(SW_HIDE);

		m_active = IDS_STATISTIC_SEARCHNF_LV;//cru:
		m_StatViewSearchNF.ShowWindow(SW_SHOW); //cru: für Suche


	} else if (i==IDS_SEARCHARTICLE_LV)
	{
		m_IstoolSearchView.ShowWindow(SW_HIDE);
		m_IstoolSubView.ShowWindow(SW_HIDE);
		m_StatView.ShowWindow(SW_HIDE);
		m_IstoolView.ShowWindow(SW_HIDE);
		m_StatViewOrder.ShowWindow(SW_HIDE);
		m_StatViewSearch.ShowWindow(SW_HIDE);
		m_StatViewSearchNF.ShowWindow(SW_HIDE); //cru: für Suche
		m_StatViewDownload.ShowWindow(SW_HIDE);
		m_StatViewReport.ShowWindow(SW_HIDE);

		m_active = IDS_SEARCHARTICLE_LV;
		m_IstoolSearchView.ShowWindow(SW_SHOW);

	} else if (i==IDS_STATISTIC_DOWNLOAD_LV)
	{
		m_IstoolSearchView.ShowWindow(SW_HIDE);
		m_IstoolSubView.ShowWindow(SW_HIDE);
		m_StatView.ShowWindow(SW_HIDE);
		m_IstoolView.ShowWindow(SW_HIDE);
		m_StatViewOrder.ShowWindow(SW_HIDE);
		m_StatViewSearch.ShowWindow(SW_HIDE);
		m_StatViewSearchNF.ShowWindow(SW_HIDE); //cru: für Suche
		m_StatViewCustomer.ShowWindow(SW_HIDE);
		m_StatViewReport.ShowWindow(SW_HIDE);

		m_active = IDS_STATISTIC_DOWNLOAD_LV;
		m_StatViewDownload.ShowWindow(SW_SHOW);

	} else if (i==IDS_STATISTIC_REPORT_LV)
	{
		m_IstoolSearchView.ShowWindow(SW_HIDE);
		m_IstoolSubView.ShowWindow(SW_HIDE);
		m_StatView.ShowWindow(SW_HIDE);
		m_IstoolView.ShowWindow(SW_HIDE);
		m_StatViewOrder.ShowWindow(SW_HIDE);
		m_StatViewSearch.ShowWindow(SW_HIDE);
		m_StatViewSearchNF.ShowWindow(SW_HIDE); //cru: für Suche
		m_StatViewCustomer.ShowWindow(SW_HIDE);
		m_StatViewDownload.ShowWindow(SW_HIDE);
		
		m_active = IDS_STATISTIC_REPORT_LV;
		m_StatViewReport.ShowWindow(SW_SHOW);

	} else if (i==IDS_EMPTY_VIEW)
	{
		m_IstoolSearchView.ShowWindow(SW_HIDE);
		m_IstoolSubView.ShowWindow(SW_HIDE);
		m_StatView.ShowWindow(SW_HIDE);
		m_IstoolView.ShowWindow(SW_HIDE);
		m_StatViewOrder.ShowWindow(SW_HIDE);
		m_StatViewSearch.ShowWindow(SW_HIDE);
		m_StatViewSearchNF.ShowWindow(SW_HIDE); //cru: für Suche
		m_StatViewCustomer.ShowWindow(SW_HIDE);
		m_StatViewDownload.ShowWindow(SW_HIDE);
		m_StatViewReport.ShowWindow(SW_HIDE);
		m_active = IDS_EMPTY_VIEW;
	}


}

void CIstoolMView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	m_IstoolSearchView.MoveWindow( 0, 0, cx, cy );
	m_IstoolView.MoveWindow( 0, 0, cx, cy );
	m_IstoolSubView.MoveWindow( 0, 0, cx, cy );
	m_StatView.MoveWindow( 0, 0, cx, cy );
	m_StatViewOrder.MoveWindow( 0, 0, cx, cy );
	m_StatViewSearch.MoveWindow( 0, 0, cx, cy );
	m_StatViewSearchNF.MoveWindow( 0, 0, cx, cy ); //cru: für Suche
	m_StatViewCustomer.MoveWindow( 0, 0, cx, cy );
	m_StatViewDownload.MoveWindow( 0, 0, cx, cy );
	m_StatViewReport.MoveWindow( 0, 0, cx, cy );
}

void CIstoolMView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
	DisableOnSelectionChange = TRUE;
	m_IstoolSubView.DeleteAllItems();
	m_IstoolView.DeleteAllItems();
	SetupDynColumns();
	
	if (pHint) {
		// Wenn Subkatalog gewechselt wurde, die Listen so lassen
		// wie sie waren und die Selektion neu herstellen, damit
		// auch der rechte View wieder neu aufgebaut wird
		CSelObCache* c = (CSelObCache*)pHint;
		if (c->m_iSelTab == IDS_TREE_SUBKATALOG) 
		{
			showViewSubCat(c->m_pPage);
		}
		c->RestoreMView();
	}

	//	m_StatView.DeleteAllItems(); zu langsam 
	m_StatView.SetRedraw(FALSE); 
	int count = m_StatView.GetItemCount();
    m_StatView.deleteAllItems();
	m_StatView.SetRedraw(TRUE); // turn drawing back on and update the window
    m_StatView.Invalidate();
    m_StatView.UpdateWindow();

	m_StatViewCustomer.deleteAllItems();
	m_StatViewOrder.deleteAllItems();
	m_StatViewSearch.deleteAllItems();
	m_StatViewSearchNF.deleteAllItems();//cru: für Suche
//	m_AuftrView.DeleteAllItems();
	DisableOnSelectionChange = FALSE;
}


void CIstoolMView::OnDblclk(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// Neu seit: HTMLEditor
	CFlatListCtrl *view;
	int index;
	if (m_active == IDS_SEARCHARTICLE_LV)
	     view = &m_IstoolSearchView;
	else view = &m_IstoolView;

	if ((index = view->GetNextItem(-1,LVNI_FOCUSED)) == 0) {
		// Neuer Artikel
		OnNeu();
	}
	// Ende neu
	*pResult = 0;
}

void CIstoolMView::OnDblclkSearchArticle(NMHDR* pNMHDR, LRESULT* pResult) 
{
	int index;
	if ((index = m_IstoolSearchView.GetNextItem(-1,LVNI_FOCUSED)) == 0) {
		OnBearbeitenSuchen();
	}
	*pResult = 0;
}

BOOL CIstoolMView::IsHauptKatArtikel(int index, CFlatListCtrl* ctrl) {
		LV_ITEM aListItem;
		aListItem.mask =(LVIF_IMAGE);
		aListItem.iItem =index;
		aListItem.iSubItem	= 0;

		m_IstoolSearchView.GetItem(&aListItem);

		// stammt Artikel aus Hauptkatalog ?
		if ((aListItem.iImage == 15) || (aListItem.iImage == 9) ||
		   (aListItem.iImage == 3)  || (aListItem.iImage == 21) ||
		   (aListItem.iImage == 13) || (aListItem.iImage == 12) ||
		   (aListItem.iImage == 14) || (aListItem.iImage == 29)
		   ) return true;
		else return false;
}

// sub und search
void CIstoolMView::OnEigenschaftenEx()
{
	int index;
	// kann auch aus den Suchergebnissen aufgerufen werden
	CFlatListCtrl *view;
	if (m_active == IDS_SEARCHARTICLE_LV)
	    view = &m_IstoolSearchView;
	else
		view = &m_IstoolSubView;

	if ((index = view->GetNextItem(-1,LVNI_SELECTED))>=0) {
		CItem* x = (CItem*) view->GetItemData(index);

		m_selectedItem = x; //wg Umsch nach Hauptk. merken

		pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEWSUBKAT);

		CIstoolRVSubkat* pView =
				(CIstoolRVSubkat*) pMFRAME->GetRightPaneView();

		CItemExSheet *ppropSheet;

 		ppropSheet = pView->UpdatePropSheet(x,index,EDIT_SUBKATITEM_OK,m_selectedPage,NULL);

		if (!x->GetLink())  
			ppropSheet->SetTitle((CString)"Subkat-Artikel [" + x->GetIdNr() + "]");
		else 
			ppropSheet->SetTitle((CString)"Subkat-Artikel [" + x->GetIdNr() + "] (Verküpfung)");
		
		pView->ResizeNow();
	}
}


void CIstoolMView::OnDblclkSub(NMHDR* pNMHDR, LRESULT* pResult) 
{
	OnEigenschaftenEx();
	*pResult = 0;
}


void CIstoolMView::OnRclick(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint curPoint;
	GetCursorPos(&curPoint);
	ScreenToClient(&curPoint);

	CMenu popMenu;
	popMenu.LoadMenu(IDR_LISTMENU);
	
	CPoint posMouse;
	GetCursorPos(&posMouse);

	popMenu.GetSubMenu(0)->TrackPopupMenu(0,posMouse.x,posMouse.y,AfxGetMainWnd());
	
	*pResult = 0;
}

void CIstoolMView::OnRclickSearchArticle(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint curPoint;
	GetCursorPos(&curPoint);
	ScreenToClient(&curPoint);

	CMenu popMenu;
	popMenu.LoadMenu(IDR_ARTICLESEARCHMENU);
	
	CPoint posMouse;
	GetCursorPos(&posMouse);

	popMenu.GetSubMenu(0)->TrackPopupMenu(0,posMouse.x,posMouse.y,AfxGetMainWnd());
	
	*pResult = 0;
}

void CIstoolMView::OnRclickSub(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint curPoint;
	GetCursorPos(&curPoint);
	ScreenToClient(&curPoint);

	CMenu popMenu;
	popMenu.LoadMenu(IDR_ARTICLESUBMENU);
	
	CPoint posMouse;
	GetCursorPos(&posMouse);

	popMenu.GetSubMenu(0)->TrackPopupMenu(0,posMouse.x,posMouse.y,AfxGetMainWnd());
	
	*pResult = 0;
}

void CIstoolMView::OnRclickReports(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	if (pNMLV->iItem <= 0) return;

	CPoint curPoint;
	GetCursorPos(&curPoint);
	ScreenToClient(&curPoint);

	CMenu popMenu;
	popMenu.LoadMenu(IDR_MENU_REPORTS_LV);
	
	CPoint posMouse;
	GetCursorPos(&posMouse);

	DWORD dwSel = popMenu.GetSubMenu(0)->TrackPopupMenuEx(TPM_LEFTALIGN | TPM_LEFTBUTTON | TPM_NONOTIFY | TPM_RETURNCMD, posMouse.x,posMouse.y,this, NULL);

	switch (dwSel) {
		case ID_REPORTLIST_DELETE: {
			CString dir = GetDocument()->m_shop.m_Catalog + "\\" + REPORTDIR;
			CString report = dir + "\\" + m_StatViewReport.GetItemText(pNMLV->iItem, 0);
			DeleteFile(report);
			showViewReport();
			break;
		}
		case ID_REPORT_VERLAUF_BESUCHER: {
			CString dir = GetDocument()->m_shop.m_Catalog + "\\" + REPORTDIR;
			CString report = dir + "\\" + m_StatViewReport.GetItemText(pNMLV->iItem, 0);
			ReportVerlaufBesucher(report);
			break;
		}
		case ID_REPORT_VERLAUF_UMSATZ: {
			CString dir = GetDocument()->m_shop.m_Catalog + "\\" + REPORTDIR;
			CString report = dir + "\\" + m_StatViewReport.GetItemText(pNMLV->iItem, 0);
			ReportVerlaufUmsatz(report);
			break;
		}
		default: ;
	}
	
	*pResult = 0;
}

void CIstoolMView::OnRclickSearchNF(NMHDR* pNMHDR, LRESULT* pResult)
{
	// Um zu verhindern, dass ein neues Schema entsteht, wird das bestehende Flag "status"
	// für nicht gefundene Suchworte verwendet, umd diese zu kennzeichnen.
	//	"Ja"		--> befindet sich in Synonymliste
	//	"discarded" --> Suchwort wurde verworfen

	// Bezeichnung "Ja" ist unglücklich gewählt, aber da diese in früherer Version zu Anzeige galt
	// und schon verwendet wird, kann Sie leider nicht geändert werden.
	// Würde zu Problemen führen, wenn Kunden schon Synonymlisten angelegt haben.
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	CPoint curPoint;
	GetCursorPos(&curPoint);
	ScreenToClient(&curPoint);

	CMenu popMenu;
	popMenu.LoadMenu(IDR_CONTEXTMENU_SYNONYM);
	
	CPoint posMouse;
	GetCursorPos(&posMouse);
	
	bool bMultiplesel = false;
	//Mehrere selektiert?
	if (m_StatViewSearchNF.GetSelectedCount() > 1 ){
		bMultiplesel = true;
	}
	
	
	CString text = this->m_StatViewSearchNF.GetItemText(pNMLV->iItem, 1);
	text.Trim(" "); 
	//Schon vorhanden?
	BOOL found = false;
	POSITION p = GetDocument()->m_shop.m_SynonymList.GetHeadPosition();
	while (p)
	{
		CSynonym* s = (CSynonym*) GetDocument()->m_shop.m_SynonymList.GetAt(p);
		// Groß und Kleinschreibung nicht beachten, da "Golf" für die Suche das gleiche ist wie "golf"
		if (s->GetSynKey().MakeLower() == text.MakeLower())  
		{
			found = true;
		}
		GetDocument()->m_shop.m_SynonymList.GetNext(p);
	}
	// schon ein Synonym hinterlegt oder mehrere selektiert?
	//--> "Synonym hinzufügen" deaktivieren!
	if (found || bMultiplesel)
	{
		popMenu.GetSubMenu(0)->EnableMenuItem(ID_SYNONYM_HINZU, MF_DISABLED | MF_GRAYED);
		
	}
	DWORD dwSel = popMenu.GetSubMenu(0)->TrackPopupMenuEx(TPM_LEFTALIGN | TPM_LEFTBUTTON | TPM_NONOTIFY | TPM_RETURNCMD, posMouse.x,posMouse.y,this, NULL);
	//AfxMessageBox(text);

	switch (dwSel) {
		// Synonym hinzufügen
		case ID_SYNONYM_HINZU: {
			CAddSynonym addsyn(text, 1);
			if (addsyn.DoModal() == IDOK)
			{
				CString synonym = addsyn.m_synonym;
				CString synkey = addsyn.m_synKey;
				
//				synonym.MakeLower();
				synkey.MakeLower();
				synkey.Trim(" ");
				synonym.Trim(" ");

				CSynonym* syn = new CSynonym;
				syn->SetSynKey(synkey);
				syn->SetSynonym(synonym);
				GetDocument()->m_shop.m_SynonymList.AddHead(syn);

			CStatObj *stat = (GetDocument()->mystats).GetHead();
			POSITION pos = stat->mysearch.GetHeadPosition();
			

			while (pos)
			{
				CStatSearch* ss = stat->mysearch.GetAt(pos);
				CString word = ss->searchword;
				word = word.MakeLower();
				if ((word.Trim(" ")) == text.MakeLower())
				{
					// Muss leider "Ja" lauten, da in älteren Versionen schon Synonymlisten 
					// angelegt worden sein können und sonst Probleme auftreten können!
					ss->status = "Ja";   
				}
				stat->mysearch.GetNext(pos);
			}
			this->UpdateData(0);
			GetDocument()->SetModifiedFlag();
			}
			showViewStatSearchNF();
			break;
		}
	   // Aus der Liste der nicht gefundenen Suchworte entfernen
		case ID_SYN_AUSLISTEENTFERNEN: {
			POSITION pos_test = m_StatViewSearchNF.GetFirstSelectedItemPosition();
			bool ok = false;
			while(pos_test)
			{
				int a = m_StatViewSearchNF.GetNextSelectedItem(pos_test);
				CString text = this->m_StatViewSearchNF.GetItemText(a, 1);
				text.Trim(" ");
				
				//Wenn mehrere selektiert sind, die MessageBox zur Abfrage ob entfernt werden soll
				//nur einmal anzeigen
				if (!ok){
					ok = true;
					if (m_StatViewSearchNF.GetSelectedCount() > 1 ){
						if (AfxMessageBox("Alle markierten Elemente aus Liste entfernen?", MB_YESNO) != IDYES) return; 
					}
					else
					{
						if (AfxMessageBox(text + " aus Liste entfernen?", MB_YESNO) != IDYES) return; 
					}
				}
				CStatObj *stat = (GetDocument()->mystats).GetHead();
				POSITION pos = stat->mysearch.GetHeadPosition();
				
				while (pos)
				{
					CStatSearch* ss = stat->mysearch.GetAt(pos);
					CString word = ss->searchword;
					word.MakeLower();
					if ((word.Trim(" ")) == text.MakeLower())
					{
						ss->status = "discarded";
					}
					stat->mysearch.GetNext(pos);
				}
			}
			this->UpdateData(0);
			GetDocument()->SetModifiedFlag();
			showViewStatSearchNF();
			break;
		}
	   //Die gesamte Liste wiederherstellen
		case ID_SYN_LISTEWIEDERHERSTELLEN: {
				//Soll Liste wirklich wiederhergestellt werden?
				if (AfxMessageBox("Gesamte Liste wiederherstellen?", MB_YESNO) != IDYES) return;
				CStatObj *stat = (GetDocument()->mystats).GetHead();
				POSITION pos = stat->mysearch.GetHeadPosition();
				
				//Alle Suchworte suchen die ausgeblendet wurden.
				//Worte in Synonymliste nicht wiederherstellen!
				//Werden erst wiederhergestellt, wenn diese aus der Synonymliste entfernt werden.
				while (pos)
				{
					CStatSearch* ss = stat->mysearch.GetAt(pos);
					if (ss->status != "Ja")  
					{
						ss->status = "";
					}
					stat->mysearch.GetNext(pos);
				}
				this->UpdateData(0);
				GetDocument()->SetModifiedFlag();
				showViewStatSearchNF();
				break;
			}
		default: ;
	}

	*pResult = 0;
}

void CIstoolMView::OnEigenschaften() 
{
	OnEigenschaftenView(false);
}

// Neu seit: HTMLEditor

/////////////////////////////////////////////////////////////////////////////
//	Darstellung des CArtikelOptionenViews
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		org				Originaldaten?
/////////////////////////////////////////////////////////////////////////////
// bei verknüpfung Original aufrufen
void CIstoolMView::OnEigenschaftenView(BOOL org) 
{
	int index;
	
	// kann auch aus den Suchergebnissen aufegrufen werden
	CFlatListCtrl *view;
	if (m_active == IDS_SEARCHARTICLE_LV)
	     view = &m_IstoolSearchView;
	else view = &m_IstoolView;

	if ((index = view->GetNextItem(-1,LVNI_SELECTED))>= 0) {
		if (index == 0) { // Klick auf Icon

		} else {	// Gültiger Artikel markiert
			pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEW);

			CArtikelOptionenView* pView = GetDocument()->m_pRightView->m_pArtikelView;

			CItem* x = (CItem*) view->GetItemData(index);
			m_selectedItem = x; //wg Umsch nach Subkat. merken

			CItem* save = x;
			CItemSheet *propSheet;

			
			CString titel;
			CString category;
			if (x->IsVoucher())
				category = "Gutschein";
			else
				category = "Artikel";
            
			if (x->GetLink()) 
				titel = (CString)" [" + x->GetIdNr() + "] (Verknüpfung)";
			else 
				titel = (CString)" [" + x->GetIdNr() + "]";
			if (x->notstored)
			titel += " - nicht übertragen";
			
			if (!(pView->m_bPinned || pISTOOLDOC->m_rvkip->m_bPinned)) {
				if (org || (m_active == IDS_SEARCHARTICLE_LV)) {
					if (org) {
						x = (CItem*) x->linkobj; // Original bearbeiten
						propSheet = pView->UpdatePropSheet(x,index,EDIT_ITEM_OKORIGINAL,m_selectedPage,save);
						propSheet->SetTitle("Original " + titel);
					} else {
						propSheet = pView->UpdatePropSheet(x,index,EDIT_ITEM_OKSEARCH,m_selectedPage);
						propSheet->SetTitle(category  + " " + titel);
					}
				} else { // nur hier prev | next Button
					propSheet = pView->UpdatePropSheet(x,index,EDIT_ITEM_OK,m_selectedPage);
					propSheet->SetTitle(category  + " " + titel);
				}
			}
		}
	} else 
		pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
}

void CIstoolMView::QuitEditSubkatItem(CItem *i, int action, int index, CPage* editpage)
{
	DisableOnSelectionChange = TRUE;

	switch(action) {
	case EDIT_SUBKATITEM_OK:
		if (m_selectedPage == editpage) {
			m_IstoolSubView.DeleteItem(index);
			insertSubCat(i,index,&m_IstoolSubView);		 // update
			m_IstoolSubView.SetItemState(index,LVIS_SELECTED,LVIS_SELECTED); 
			m_IstoolSubView.Update(index);
			GetDocument()->SetModifiedFlag(TRUE);
		}
	}
	DisableOnSelectionChange = FALSE;
}

/*
	Update item with delete and reinsert.
	Returns index of pItem in pListToUpdate or -1 if not found.	
*/
int CIstoolMView::UpdateItemInList(CItem* pItemToUpdate, CListCtrl* pListToUpdate) {
	VERIFY(pListToUpdate);
	int nIndex = -1;
	
	if (pItemToUpdate) {
		for (int pos = 0; pos < pListToUpdate->GetItemCount(); pos++) {
			if ((CItem*)pListToUpdate->GetItemData(pos) == pItemToUpdate) {
				nIndex = pos;

				pListToUpdate->DeleteItem(nIndex);

				if (pListToUpdate == &m_IstoolView) {
					insertCat(pItemToUpdate,nIndex);
				} else if (pListToUpdate == &m_IstoolSearchView) {
					insertSearchCat(pItemToUpdate,nIndex,false);
				}

				break;
			}
		}
	}

	return nIndex;
}

void CIstoolMView::QuitEditItem(CItem *i, int action, int index, CPage* editpage, CItem *save, BOOL bAfterSwitching)
{
	DisableOnSelectionChange = TRUE;

	switch(action) {
	case EDIT_NO_OPERATION: break;

	case EDIT_ITEM_NEW_ABORT:
			delete i;
			i = NULL;
			break;
	case EDIT_ITEM_NEW:
			insert_newCat(i,index);	
			GetDocument()->ReadjustSubkatalog(); //richtige Reihenfolge erzwingen
			DisableOnSelectionChange = FALSE;
			m_IstoolView.SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);
			GetDocument()->SetModifiedFlag(TRUE);
			break;
	case EDIT_ITEM_OK:
			if (m_selectedPage == editpage) {
				int chkIndex = UpdateItemInList(i, &m_IstoolView);
				if (index != chkIndex) {
					TRACE("[+] QuitEditItem(EDIT_ITEM_OK): corrected index from %d to %d\n", index, chkIndex);
					index = chkIndex;
				}
				if (!bAfterSwitching)
					m_IstoolView.SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);
				m_IstoolView.Update(index);
			}
			GetDocument()->SetModifiedFlag(TRUE);
			break;
	case EDIT_ITEM_OKORIGINAL:
			if (m_selectedPage == editpage) {
				int chkIndex = UpdateItemInList(save, &m_IstoolView);
				if (index != chkIndex) {
					TRACE("[+] QuitEditItem(EDIT_ITEM_OKORIGINAL): corrected index from %d to %d\n", index, chkIndex);
					index = chkIndex;
				}

				if (!bAfterSwitching)
					m_IstoolView.SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);
				m_IstoolView.Update(index);
			}
			GetDocument()->SetModifiedFlag(TRUE);
			break;
	case EDIT_ITEM_OKSEARCH:
			if (m_selectedPage == editpage) {
				int chkIndex = UpdateItemInList(i, &m_IstoolSearchView);
				if (index != chkIndex) {
					TRACE("[+] QuitEditItem(EDIT_ITEM_OKSEARCH): corrected index from %d to %d\n", index, chkIndex);
					index = chkIndex;
				}

				if (!bAfterSwitching)
					m_IstoolSearchView.SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);
				m_IstoolSearchView.Update(index);
			}
			GetDocument()->SetModifiedFlag(TRUE);
			break;
	}
	DisableOnSelectionChange = FALSE;
}
// Ende neu

#include "autogenimage.h"
void CIstoolMView::OnNeu() 
{
    CItem* x = new CItem(&(GetDocument()->mysubcatalogs));
	x->notstored = TRUE;

	// Bei Neuanlage eines Artikels werden die vorhandenen Bildverarbeitungseinstellungen übernommen.
	// Sollte andere der Bilder ausgewählt werden, wird das Flag wieder gelöscht. 
	POSITION pos = pISTOOLDOC->myautogenimages.GetHeadPosition();
	while (pos) {
		CAutoGenImage* pScale = pISTOOLDOC->myautogenimages.GetAt(pos);
		CFileObj* pFile = x->getFileObjByName(pScale->getField());
		if (pFile) {
			pFile->setAutoGenImg(TRUE);
			pISTOOLDOC->myautogenimages.GetNext(pos);
		} else {
			POSITION delpos = pos;
			pISTOOLDOC->myautogenimages.GetNext(pos);
			pISTOOLDOC->myautogenimages.RemoveAt(delpos);
			TRACE("userdefined field '%s' not found. removed from myautogenimages!\n", pScale->getField());
		}
	}

	// Neu seit: HTMLEditor
	CItemSheet *propSheet;
	pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEW);
	int index; 
	//vor dem selektierten Artikel
	if ((index = m_IstoolView.GetNextItem(-1,LVNI_FOCUSED)) > 0)
		m_IstoolView.SetItemState(index,0,LVIS_SELECTED);
	else {
		index = 1; // oder bei 1
		m_IstoolView.SetItemState(0,0,LVIS_SELECTED);
	}
	CArtikelOptionenView* pView = GetDocument()->m_pRightView->m_pArtikelView;
	if (!pView->m_bPinned) {
		propSheet = pView->UpdatePropSheet(x,index,EDIT_ITEM_NEW,m_selectedPage);
		propSheet->SetTitle("Neuen Artikel anlegen");
	}
	// Ende neu
}

void CIstoolMView::OnEditDelete()     // sre verändert
{
	CWaitCursor w;
	if (AfxMessageBox("Möchten Sie die ausgewählten Artikel wirklich löschen?", MB_YESNO) != IDYES) return; 
    int index;
	CItem* x;

   	CArray<int, int> myArray;

	if ((index = GetActiveListCtrl()->GetNextItem(-1,LVNI_SELECTED))>= 1) {
		POSITION pos = GetActiveListCtrl()->GetFirstSelectedItemPosition();

        while (pos) {
            if(0==(index = GetActiveListCtrl()->GetNextSelectedItem(pos))) continue;  // index 0 überspringen
	 		x = (CItem*) GetActiveListCtrl()->GetItemData(index);
			if (GetDocument()->isLinkToItem(x)) {
				int ret = AfxMessageBox("Mindestens ein Artikel hat Verknüpfungnen,\n\
die auf anderen Seiten angezeigt werden. \n\n\
Möchten Sie auch alle Verknüpfungen löschen ?",MB_YESNO);
				if (ret == IDYES) break;
                else  return;
			}
        }
		// Sheeet deaktivieren
		CItemSheet *propSheet;
		CArtikelOptionenView* pView = GetDocument()->m_pRightView->m_pArtikelView;
		
		if (!pView->m_bPinned) {
			propSheet = pView->UpdatePropSheet(0,0,EDIT_NO_OPERATION,NULL);
			propSheet->SetTitle("Kein Artikel selektiert");		
		}
		
		// Auch beim Subitem NULL als CItem eintragen, da sonst ungültiger Pointer!
		CIstoolRVSubkat* pViewSubkat = (CIstoolRVSubkat*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWSUBKAT);
		if (pViewSubkat) 
			((CIstoolRVSubkat*) pViewSubkat)->UpdatePropSheet(0, 0, 0, NULL, NULL);
		
		/* Hier werden die Adressen gelöschte Verknüpfungen gespeichert.
		   Dadurch kann verhindert werden, dass auf schon gelöschte Objekte
		   zugegriffen wird.
		   Dieser Fehler kann auftreten, wenn Artikel und ihre Verknüpfungen 
		   auf derselben Seite liegen. */
		CMap<int, int, BOOL, BOOL> deletedObjs;

		// Löschen durchführen
		pos = GetActiveListCtrl()->GetFirstSelectedItemPosition();
		while (pos)
		{
			if(0==(index = GetActiveListCtrl()->GetNextSelectedItem(pos))) continue;  // index 0 überspringen
	 		myArray.InsertAt(0,index); //merken und Reihenfolge drehen
	 		x = (CItem*) GetActiveListCtrl()->GetItemData(index);
			BOOL btemp;
			if (!deletedObjs.Lookup((int)x,btemp)) { /* Objekt noch nicht gelöscht? */
				// entfällt da Löschen in den Suchergebnissen nicht möglich
				// stammt Artikel aus Hauptkatalog ?

				//this->DumpItemList("[+] deleting item %d (%p)\n", index, x);
				// ausketten
				x->unchainFromLinkedList();				

				// do deletion
				CIstoolDoc* d = GetDocument();
				CItemList &l = GetDocument()->myitems;
				POSITION p = l.Find(x);

				if ((!x->linkobj) && (!x->GetLink()) )  x->DeleteLinks(d,&deletedObjs); //evtl. Verknüpfungen löschen



				delete x; // Deletion avoids memory leak.
				l.RemoveAt(p);

				// gelöschkte Links in der gleichen Seite auch im ListCtrl löschen 	
				for (index=0; index < GetActiveListCtrl()->GetItemCount(); ++index) {
					CItem *lo = (CItem*) GetActiveListCtrl()->GetItemData(index);
					BOOL btemp;
					if (deletedObjs.Lookup((int)lo,btemp)) {
						myArray.InsertAt(0,index); //merken und Reihenfolge drehen
					}
				}
	        }
		}
        // Anzeige aktualisieren
		// Der index verändert sich durch das Löschen, deshalb erfolgt das Löschen
        // von oben nach unten!!

		DisableOnSelectionChange = TRUE;
		for(int i=0; i <= myArray.GetUpperBound(); ++i) 
		{
		  //this->DumpItemList("[+] removing item %d (%p)\n", myArray[i], (CItem*)GetActiveListCtrl()->GetItemData(myArray[i]));	
		  GetActiveListCtrl()->DeleteItem(myArray[i]);
		}
		DisableOnSelectionChange = FALSE;
		GetDocument()->m_pTabView->UpdateCat();    // Aktualisierung der Ansicht
 	    GetDocument()->SetModifiedFlag(TRUE);
	}
}

void CIstoolMView::OnUpdateSchnellansicht(CCmdUI* pCmdUI) 
{
	int index;
	if ((index = m_IstoolView.GetNextItem(-1,LVNI_FOCUSED))>= 1) {
		CItem* x = (CItem*) m_IstoolView.GetItemData(index);
		if (x) {
			if (x->GetDetailAvaliable()) {
			    pCmdUI->Enable(HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
				return;
			}
		}
	}
    pCmdUI->Enable(false);
}

void CIstoolMView::OnUpdateEditCopy(CCmdUI* pCmdUI) 
{
   	COleDataObject	obj;
	BOOL sel = FALSE;
	if ((m_active == IDS_ARTICLE_LV)/* ||
		(m_active == IDS_SEARCHARTICLE_LV) ||
		(m_active == IDS_SUBARTICLE_LV)*/) {
		if (GetActiveListCtrl()->GetNextItem(-1,LVNI_SELECTED)>= 1) 
			sel=TRUE;
	}
	pCmdUI->Enable(sel);
	
}

void CIstoolMView::OnUpdateEditCut(CCmdUI* pCmdUI) 
{
	OnUpdateEditDelete(pCmdUI);
}

void CIstoolMView::OnUpdateEditDelete(CCmdUI* pCmdUI) 
{
	int index;
	if (m_active == IDS_ARTICLE_LV) {
		if ((index = m_IstoolView.GetNextItem(-1,LVNI_FOCUSED))>= 1) {
			pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
			return;
		}
	}
	pCmdUI->Enable(false);
}

CFlatListCtrl* CIstoolMView::GetActiveListCtrl() {
	if (m_active == IDS_SEARCHARTICLE_LV)
	    return  &m_IstoolSearchView;
	else {
		if (m_active == IDS_SUBARTICLE_LV) 
			return &m_IstoolSubView;
		else
			return &m_IstoolView;
		}
}


void CIstoolMView::OnUpdateEditPaste(CCmdUI* pCmdUI) 
{
   	COleDataObject	obj;
	BOOL sel;
	// einfügen falls Liste leer
//	if ((m_IstoolView.GetNextItem(-1,LVNI_FOCUSED)>= 1) ||(m_IstoolView.GetItemCount()==1)) 
		sel=TRUE;
//	else 
//		sel=FALSE;
	pCmdUI->Enable(sel && obj.AttachClipboard()
				    && obj.IsDataAvailable(m_nIDClipisitem));
	
}


void CIstoolMView::OnSchnellansicht() 
{
	// Neu seit: HTMLEditor
	pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
	// Ende neu
	int index;
	if ((index = m_IstoolView.GetNextItem(-1,LVNI_FOCUSED))>= 1) {
		CItem* x = (CItem*) m_IstoolView.GetItemData(index);
		CSchnellansicht sa(GetDocument());
		sa.Produkt(x->GetIdNr());
	}
}


void CIstoolMView::OnUpdateNeu(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(GetDocument()->m_DocIsOpen);
}

void CIstoolMView::OnUpdateEigenschaften(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(GetDocument()->m_DocIsOpen && (m_IstoolView.GetNextItem(-1,LVNI_FOCUSED)>= 1));
}

void CIstoolMView::OnVerknkopie() 
{
	int index;
	if ((index = m_IstoolView.GetNextItem(-1,LVNI_FOCUSED))>= 1) {
		COleDataSource*	pSource = new COleDataSource();
		CSharedFile	sf(GMEM_MOVEABLE|GMEM_DDESHARE|GMEM_ZEROINIT);
		CArchive ar(&sf,CArchive::store);
		POSITION pos = m_IstoolView.GetFirstSelectedItemPosition();

		// Definition der Benutzerdef. Felder speichern
		CItem::extra_attrib_name.Serialize(ar);

		ar << m_IstoolView.GetSelectedCount();
		while (pos)
		{
		  index = m_IstoolView.GetNextSelectedItem(pos);
		  CItem* pi = (CItem*) m_IstoolView.GetItemData(index);

		  if (pi->linkobj) pi = (CItem*)pi->linkobj; // Artikel ist schon eine Verknüpfung

	      pi->setLink(true); // zum Kopieren temporär setzen
		  pi->Serialize(ar);
	   	  pi->setLink(false);

		  // suche Varianten
//TODO
		  int count = 0; 
/*		  POSITION subpos = GetDocument()->mysubitems.GetHeadPosition();
		  while (subpos) { //Anzahl ermitteln
			  CSubItem* s = GetDocument()->mysubitems.GetAt(subpos);
			  if (s->GetItemRef() == pi->GetIdNr()) {
				 ++count;		
			  }
			  GetDocument()->mysubitems.GetNext(subpos);
		  } */
		  ar << count;
/*		  subpos = GetDocument()->mysubitems.GetHeadPosition();
		  while (subpos && count) {
			  CSubItem* s = GetDocument()->mysubitems.GetAt(subpos);
			  if (s->GetItemRef() == pi->GetIdNr()) {
				 s->Serialize(ar);		
			  }
			  GetDocument()->mysubitems.GetNext(subpos);
		  }*/
		}
		ar.Close();
	
		HGLOBAL hMem = sf.Detach();
		if (!hMem) return;
		pSource->CacheGlobalData(m_nIDClipisitem, hMem);
		pSource->SetClipboard();
	}

}

void CIstoolMView::OnUpdateVerknkopie(CCmdUI* pCmdUI) 
{
	int index;
	if ((index = m_IstoolView.GetNextItem(-1,LVNI_FOCUSED))> 0) {
			CItem* x = (CItem*) m_IstoolView.GetItemData(index);
			if (!x->linkobj) {
			    pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
				return;
			}
	}
    pCmdUI->Enable(false);
}

void CIstoolMView::OnEditRestore() 
{
	showViewCat(m_selectedPage);	
}

void CIstoolMView::OnUpdateEditRestore(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_active == IDS_ARTICLE_LV && m_selectedPage); //Suchergebnisse
}

void CIstoolMView::OnEditSavesortorder() 
{
	if (!m_selectedPage) return; //Suchergebnisse
	int cnt = m_IstoolView.GetItemCount(); // Item 0 ist "new"
	CItem* head;
	for (int i = 1; i < cnt; ++i) {
		CItem* it= (CItem*) m_IstoolView.GetItemData(i);

		//Reihenfolge permanent speichern
		CItemList &l = GetDocument()->myitems;

		POSITION p = l.Find(it);
		l.RemoveAt(p);
		l.AddTail(it);

		if (!it->GetPrev()) // Anfang  der Liste
				 head = it;
		if (i==1) 
			it->SetPrevModi(0);
		else 
			it->SetPrevModi((CItem*) m_IstoolView.GetItemData(i-1));

		if (cnt == i + 1) 
			it->SetNextModi(0);
		else 
			it->SetNextModi((CItem*) m_IstoolView.GetItemData(i+1));
	}
	head->GetParent()->SetItem((CItem*) m_IstoolView.GetItemData(1));
	((CItem*) m_IstoolView.GetItemData(1))->SetParent(head->GetParent());
	
	GetDocument()->SetModifiedFlag();
}

void CIstoolMView::OnUpdateEditSavesortorder(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_active == IDS_ARTICLE_LV && m_selectedPage); //Suchergebnisse
}

void CIstoolMView::OnBearbeitenSuchen() 
{
	DisableOnSelectionChange = TRUE;
	if (!m_suchen_dlg) {
		m_suchen_dlg = (CSuchenDlg*) new CSuchenDlg;
	}
	if (m_suchen_dlg->DoModal()==IDOK) {
		showViewSearchResults(m_suchen_dlg);
	}
	DisableOnSelectionChange = FALSE;
}

void CIstoolMView::OnBearbeitenSuchenUndErsetzen() 
{
	DisableOnSelectionChange = TRUE;
	this->OnEinfSuchenundersetzen();
	DisableOnSelectionChange = FALSE;
}


void CIstoolMView::OnOriginal() 
{
	// Neu seit: HTMLEditor
	OnEigenschaftenView(true);
	// Ende neu
}

void CIstoolMView::OnUpdateOriginal(CCmdUI* pCmdUI) 
{
	int index;
	if ((index = m_IstoolView.GetNextItem(-1,LVNI_FOCUSED))> 0) {
			CItem* x = (CItem*) m_IstoolView.GetItemData(index);
			if (x->linkobj) {
			    pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
				return;
			}
	}
    pCmdUI->Enable(false);
}


void CIstoolMView::ExFilePrint() 
{
	CView::OnFilePrint();
}


void CIstoolMView::ExFilePrintPreview() 
{
	CView::OnFilePrintPreview();
}


void CIstoolMView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
	/*CFlatListCtrl* lv;
	switch (m_active) {
	case IDS_EMPTY_VIEW: 
		lv = NULL;
		break;
	case IDS_SEARCHARTICLE_LV:
		lv = &m_IstoolSearchView;
		break;
	case IDS_STATISTIC_CUSTOMER_LV:
		lv = &m_StatViewCustomer;
		break;
	case IDS_STATISTIC_SEARCH_LV:
		lv = &m_StatViewSearch;
		break;
	case IDS_STATISTIC_ORDER_LV:
		lv = &m_StatViewOrder;
		break;
	case IDS_STATISTIC_LV:
		lv = &m_StatView;
		break;
	case IDS_ARTICLE_LV:			// Artikelansicht
		lv = &m_IstoolView;
		break;
	case IDS_SUBARTICLE_LV:
		lv = &m_IstoolSubView;
		break;
	}

	// Spaltenbreiten holen
	LVCOLUMN column;
	column.mask = LVCF_WIDTH;
	CList <int, int> widthlist;
	int i = 0, spalten = 0;
	for (;;) {
		if (lv->GetColumn(i, &column) == NULL) break;
		int width = column.cx;
		widthlist.AddTail(width);
		i++;
	}

	spalten = i;
	CStringList str_zeilen;
	CStringList* str_spalten;
	
	int az = lv->GetItemCount();
	for (;;) {
		if (lv->GetItemText(az, 0) == 0) {
			break;
		}

		str_spalten = new CStringList;
		for (i = 0; i < spalten; i++) {
			str_spalten->AddTail(lv->GetItemText(az, i));
		}
		str_zeilen.AddTail(str_spalten);
	}


	CRect strRect(0,0,0,0);
	CFont m_BodyFont, m_HeadingFont;
 
	nPrintPos = NULL;
 	//endeflag = FALSE;

 	pDC->SetMapMode(MM_TEXT);

	// Umrechnungskonstanten
	double PixelProMm_H =  pDC->GetDeviceCaps(LOGPIXELSX) / (25.4);
 	double PixelProMm_V =  pDC->GetDeviceCaps(LOGPIXELSY) / (25.4);
 	double SeiteMm_V =     pDC->GetDeviceCaps(VERTSIZE);
 
	// Randbreiten in Pixel
 	int LinkerRand = (int) (10.0 * PixelProMm_H);
 	int ObererRand = (int) (10.0 * PixelProMm_V);
	
	// Seitenhöhe in Pixel
	int ysize = (int) (pDC->GetDeviceCaps(VERTSIZE) * PixelProMm_V);

	// Schrift für Überschrift
 	LOGFONT lf;
 	memset(&lf,0,sizeof LOGFONT);
 	int PointSize = 10;
 	lf.lfHeight = -MulDiv(PointSize-2, pDC->GetDeviceCaps(LOGPIXELSY), 72);
 	lf.lfWeight = FW_NORMAL;	   
 	strcpy(lf.lfFaceName,"Courier New");	
 	m_HeadingFont.CreateFontIndirect(&lf);
	
	// Normale Schrift
	// Muss hier und in OnPrint nochmals erzeugt werden (Unterschiedliche
	//													 Schrifthöhen)
	//                          10 Pkt. 
 	m_BodyFont.CreatePointFont(100, "Courier New", pDC);

	// Schrift auswählen
	pDC->SelectObject(&m_BodyFont); 

	int iY = ObererRand;
	BOOL startnewpage = TRUE;
	int pcount = 1;
	int linecount = 0;
	printpage* ppage = NULL;

	POSITION p = m_PrintStrings.GetHeadPosition();
	while(p) {

		strRect.left  = LinkerRand;
 		strRect.right = (long) PixelProMm_H *(pDC->GetDeviceCaps(HORZSIZE) - 10);

		// Neue Seite anlegen
		if (startnewpage) {
			ppage = new printpage;
			ppage->pagenr=pcount;
			startnewpage = FALSE;
			m_printpage_list.AddTail(ppage);
		}
		CString str = m_PrintStrings.GetAt(p); 

		strRect.top = iY;
		// Höhe der Ausgabe berechnen (Pixel)
		int n = pDC->DrawText( str, &strRect, DT_CALCRECT | DT_EXPANDTABS | DT_WORDBREAK | DT_NOCLIP  );

		// Ausgabebereich verschieben
		iY += n;

		// Seitenende erreicht ?
		if (iY < ysize ) {
			ppage->lines.AddTail(str);
			++linecount;
			m_PrintStrings.GetNext(p);
		}
		else {
			startnewpage = TRUE;
			linecount = 0;
			++pcount;
			iY = ObererRand;
		}
	}
	pInfo->SetMaxPage(pcount);
	m_BodyFont.DeleteObject();
	*/
}

void CIstoolMView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
	// Clean up StringBuffer, fonts etc.
	//m_HeadingFont.DeleteObject();
	//m_BodyFont2.DeleteObject();
}

void CIstoolMView::OnPrint(CDC* pDC, CPrintInfo* pInfo) 
{	
	/*CRect strRect(0,0,0,0);
	CFont m_BodyFont, m_HeadingFont;

 	pDC->SetMapMode(MM_TEXT); // Sets the mapping mode
	
	// Umrechnungskonstanten
	double PixelProMm_H =  pDC->GetDeviceCaps(LOGPIXELSX) / (25.4);
 	double PixelProMm_V =  pDC->GetDeviceCaps(LOGPIXELSY) / (25.4);
 	double SeiteMm_V =     pDC->GetDeviceCaps(VERTSIZE);
 
 	int LinkerRand = (int) (10.0 * PixelProMm_H);
 	int ObererRand = (int) (10.0 * PixelProMm_V);

	// Seitenhöhe
	int ysize = (int) (pDC->GetDeviceCaps(VERTRES));

	// Schrift für Drucker nochmals erzeugen (sonst Höhendifferenz!)
	m_BodyFont.CreatePointFont(100, "Courier New",pDC);
 	
	// Oben positionieren
 	int iY = ObererRand;
	int nCurPage = (pInfo->m_nCurPage);
	POSITION p = m_printpage_list.GetHeadPosition();
	while(p) {
		
		// Ausgabebereich berechnen
		strRect.left  = LinkerRand;
 		strRect.right = (long) PixelProMm_H *(pDC->GetDeviceCaps(HORZSIZE) - 10);
		
		// Seiten holen
		printpage *pp = (printpage*) m_printpage_list.GetAt(p);
		m_printpage_list.GetNext(p);

		if (pp->pagenr == nCurPage) {
			// Überschrift
 			pDC->SelectObject(&m_HeadingFont);	
 			PrintPageHeader(pDC,pInfo);
			POSITION lp = pp->lines.GetHeadPosition();
 			
			// Normale Schrift benutzen
 			pDC->SelectObject(&m_BodyFont); 
 			while (lp) {
 				CString str = pp->lines.GetAt(lp);
				pp->lines.GetNext(lp);
				strRect.top = iY;
				strRect.bottom = iY + 10;
				iY += pDC->DrawText( str, &strRect, DT_EXPANDTABS | DT_WORDBREAK | DT_NOCLIP );
 			}
		}
 	}
	m_BodyFont.DeleteObject();
	*/
}

void CIstoolMView::PrintPageHeader(CDC *pDC, CPrintInfo* pInfo)
{
	CTime now = CTime::GetCurrentTime();
	CString m_strApplName = ((CString) AfxGetAppName()  + " - " 
		+  GetDocument()->GetTitle() + " - " + now.Format("%a, %b %d, %y %X") );
	CPoint point(0,0);

	// Print Product Name
	pDC->TextOut(point.x, point.y, m_strApplName);

	CString strTemp;
	strTemp.Format("Seite %d",pInfo->m_nCurPage);

	// Place the page number as far as possible at the right side of the paper.
	int Right = pInfo->m_rectDraw.right;
	CSize size = pDC->GetTextExtent(strTemp);
	point.x += Right-size.cx;

	// Print page Number
	pDC->TextOut(point.x, point.y, strTemp);

	CRect rcCalcText(0,0,0,0);
	pDC->DrawText(strTemp, rcCalcText, DT_CALCRECT);
	int nStringheight = rcCalcText.bottom;
	pDC->MoveTo(0 ,nStringheight);
	pDC->LineTo(Right,nStringheight);
}


void CIstoolMView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo) 
{
	if ( !pDC->IsPrinting() )
		CView::OnPrepareDC(pDC, pInfo);
	else {
		if ((endeflag) && (pInfo != NULL)) {
			pInfo->m_bContinuePrinting = FALSE;
			endeflag = FALSE;
		}
	}
}


BOOL CIstoolMView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}


void CIstoolMView::OnSeiteAnzeigen() 
{
	int index;
	CFlatListCtrl *view;

	if (m_active == IDS_ARTICLE_LV)
		view = &m_IstoolView;
	if (m_active == IDS_SEARCHARTICLE_LV)  
   		view = &m_IstoolSearchView;

	index = view->GetNextItem(-1,LVNI_FOCUSED); 
	if (index > 0) { // 0=Klick auf Icon
			CItem* x = (CItem*) view->GetItemData(index);
			if (x->GetParent()) GetDocument()->m_pTabView->MakePageVisible(x->GetParent());
	}
}


void CIstoolMView::OnUpdateSeiteAnzeigen(CCmdUI* pCmdUI) 
{
}



// Eindeutigen Namen finden und eintragen
void CIstoolMView::UniqeSitem(CSubItem *u) {
    CString testid = u->GetIdNr();
	int tlen = testid.GetLength();
	POSITION subpos = GetDocument()->mysubitems.GetHeadPosition();
	int max = -1;
	while (subpos) { //Anzahl ermitteln
		CSubItem* s = GetDocument()->mysubitems.GetAt(subpos);
		CString id = s->GetIdNr();
		if (id.Left(tlen) == testid) {
			int num = atoi(id.Right(id.GetLength() - tlen -1));
			if (num > max) {
			     max = num;
			}
		}
		GetDocument()->mysubitems.GetNext(subpos);
	}
	CString snum;
	if (max >= 0)
	snum.Format("_%d",max+1);
	u->setIdNr(testid + snum); 
}
	
// Eindeutigen Namen finden und eintragen
void CIstoolMView::UniqeItem(CItem *u) {
    CString testid = u->GetIdNr();
	int tlen = testid.GetLength();
	POSITION pos = GetDocument()->myitems.GetHeadPosition();
	int max = -1;
	while (pos) { //Anzahl ermitteln
		CItem* i = GetDocument()->myitems.GetAt(pos);
		CString id = i->GetIdNr();
		if (id.Left(tlen) == testid) {
			int num = atoi(id.Right(id.GetLength() - tlen -1));
			if (num > max) {
			     max = num;
			}
		}
		GetDocument()->myitems.GetNext(pos);
	}
	CString snum;
	if (max >= 0)
	snum.Format("_%d",max+1);
	u->setIdNr(testid + snum); 
}

void CIstoolMView::DoToggleSubSichtbar(bool mit_verknuepfungen) {
	int index;	
	if ((index = GetActiveListCtrl()->GetNextItem(-1,LVNI_SELECTED))>= 0) {
		// Update durchführen
		POSITION pos = GetActiveListCtrl()->GetFirstSelectedItemPosition();
		while (pos)
		{ 
			index = GetActiveListCtrl()->GetNextSelectedItem(pos);
	 		CItem* x = (CItem*) GetActiveListCtrl()->GetItemData(index);
			CString selid = x->GetIdNr();
			if (mit_verknuepfungen) {
				POSITION pos2 = GetDocument()->myitems.GetHeadPosition();
				while (pos2) { //alle Artikel inkl. Verknüpfungen
					CItem* i = GetDocument()->myitems.GetAt(pos2);
					CString id = i->GetIdNr();
					if (selid == id) {
						i->itemexroot->Sethidden(!(i->itemexroot->hidden),selid,i->GetPageRef());
						insertSubCat(i,index,GetActiveListCtrl(),TRUE);		// update
						OnEigenschaftenEx(); // Eigenschaften Updaten

					}
					GetDocument()->myitems.GetNext(pos2);
				}
			} else {
					x->itemexroot->Sethidden(!(x->itemexroot->hidden),selid,x->GetPageRef());
					insertSubCat(x,index,GetActiveListCtrl(),TRUE);		// update
					OnEigenschaftenEx(); // Eigenschaften Updaten
			}
        }
	    GetDocument()->SetModifiedFlag(TRUE);
	}

}

void CIstoolMView::OnToggleSubSichtbar() {
	DoToggleSubSichtbar(false); // nur markierte
}

void CIstoolMView::DoToggleSubOriginal(bool mit_verknuepfungen) {
	int index;	
	if ((index = GetActiveListCtrl()->GetNextItem(-1,LVNI_SELECTED))>= 0) {
		// Update durchführen
		POSITION pos = GetActiveListCtrl()->GetFirstSelectedItemPosition();
		while (pos)
		{ 
			index = GetActiveListCtrl()->GetNextSelectedItem(pos);
	 		CItem* x = (CItem*) GetActiveListCtrl()->GetItemData(index);
			CString selid = x->GetIdNr();
			if (mit_verknuepfungen) {
				POSITION pos2 = GetDocument()->myitems.GetHeadPosition();
				while (pos2) { //alle Artikel inkl. Verknüpfungen
					CItem* i = GetDocument()->myitems.GetAt(pos2);
					CString id = i->GetIdNr();
					if (selid == id) {
						i->itemexroot->Setmodified(!(i->itemexroot->modified));
						insertSubCat(i,index,GetActiveListCtrl(),TRUE);		// update
						OnEigenschaftenEx(); // Eigenschaften Updaten

					}
					GetDocument()->myitems.GetNext(pos2);
				}
			} else {
				x->itemexroot->Setmodified(!(x->itemexroot->modified));
				insertSubCat(x,index,GetActiveListCtrl(),TRUE);		// update
				OnEigenschaftenEx(); // Eigenschaften Updaten
			}
		}
		CIstoolRVSubkat* pView =
					(CIstoolRVSubkat*) pMFRAME->GetRightPaneView();
		if (pView) pView->RedrawWindow();
		GetDocument()->SetModifiedFlag(TRUE);
	}

}

void CIstoolMView::OnToggleSubOriginal() {
	DoToggleSubOriginal(false); // nur markierte
}

void CIstoolMView::OnUpdateFilePrint(CCmdUI* pCmdUI) {
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolMView::DumpItemList(CString msg, int nIndex, CObject* pObj) {
	TRACE(msg, nIndex, pObj);

	TRACE("[***] Dumping item list\n");
	// Dumping list
	for (int i = 0; i < this->m_IstoolView.GetItemCount(); i++) {
		CItem* pItem = (CItem*)this->m_IstoolView.GetItemData(i);
		TRACE("[%3d] %p\n", i, pItem);
	}
	TRACE("[***] End dumping item list\n\n");
}

// Neu seit: HTMLEditor
/////////////////////////////////////////////////////////////////////////////
//	Artikel gewechselt 
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		...		
/////////////////////////////////////////////////////////////////////////////
void CIstoolMView::OnItemchanged(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (pNMHDR == NULL) return;

	m_bIsChanging = TRUE;

	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	*pResult = 0;

	if(DisableOnSelectionChange) return;	

	if ((pNMListView->uNewState == 3) ||	// Neues Item Selektiert
		(pNMListView->uOldState == 0) ||
		(m_active == IDS_STATISTIC_REPORT_LV)) { // Sonderbehandlung: Keine Auswahl wird in ShowReport abgefangen
		if ((pNMListView->uChanged != 4)) {		/* Hierdurch wird Fehler abgefangen, wenn 
												   Spaltenköpfe gedrückt werden */
			if (m_active == IDS_STATISTIC_REPORT_LV) {
				ShowReport();
			} else if (m_active == IDS_STATISTIC_LV) {
				CStatItem* p = (CStatItem*)m_StatView.GetItemData(pNMListView->iItem);
				ShowStatinfo(p, NULL, NULL);
			} else if (m_active == IDS_STATISTIC_ORDER_LV) {
				CStatItem* p = (CStatItem*)m_StatViewOrder.GetItemData(pNMListView->iItem);
				ShowStatinfo(p, NULL, NULL);
			} else if (m_active == IDS_STATISTIC_SEARCH_LV) {
				CStatSearch* p = (CStatSearch*)m_StatViewSearch.GetItemData(pNMListView->iItem);
				ShowStatinfo(NULL, NULL, p);
			} else if (m_active == IDS_STATISTIC_SEARCHNF_LV) {
				CStatSearch* p = (CStatSearch*)m_StatViewSearchNF.GetItemData(pNMListView->iItem);
				ShowStatinfo(NULL, NULL, p);
			} else if (m_active == IDS_STATISTIC_CUSTOMER_LV) {
				CStatUser* p = (CStatUser*)m_StatViewCustomer.GetItemData(pNMListView->iItem);
				ShowStatinfo(NULL, p, NULL);
			} else if (m_active == IDS_STATISTIC_DOWNLOAD_LV) {
				CStatItem* p = (CStatItem*)m_StatViewDownload.GetItemData(pNMListView->iItem);
				ShowStatinfo(p, NULL, NULL);
			} else {
				//this->DumpItemList("[+] selchange to item %d (%p)\n", pNMListView->iItem, (CItem*)this->m_IstoolView.GetItemData(pNMListView->iItem));
				ShowRightView();
			}			
		}
	} else {
		int i = 0;
	}

	m_bIsChanging = FALSE;
}
// Ende neu

/////////////////////////////////////////////////////////////////////////////
//	Subkatalog Artikel gewechselt 
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		...		
/////////////////////////////////////////////////////////////////////////////
void CIstoolMView::OnSubItemchanged(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (pNMHDR == NULL) return;
	if (DisableOnSelectionChange) return;

	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	CFlatListCtrl *view = &m_IstoolSubView;
	ASSERT(view);
	
	int index;
	if ((pNMListView->uNewState == 3) ||	// Neues Item Selektiert
		(pNMListView->uOldState == 0)) {
		CWnd* pwnd = GetFocus();			// Wie oben
		if (((index = view->GetNextItem(-1,LVNI_SELECTED)) >= 0) && 
			(pNMListView->uChanged != 4)) {	/* Hierdurch wird Fehler abgefangen, wenn 
											 Spaltenköpfe gedrückt werden */
			OnEigenschaftenEx();			// Eigenschaften-View darstellen
		}
		pwnd->SetFocus();


	}

	*pResult = 0;
}


BOOL CIstoolMView::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->hwnd == this->m_StatViewReport.m_hWnd) {
		if (pMsg->message == WM_KEYDOWN) {
			if (pMsg->wParam == VK_UP) {
				if (1 == m_StatViewReport.GetSelectionMark()) {
					return 1;
				}
			}
		}
	}
	return CView::PreTranslateMessage(pMsg);
}
void CIstoolMView::ShowRightView(void)
{
	// Welcher View ist aktiv?
	CFlatListCtrl *view;
	if (m_active == IDS_SEARCHARTICLE_LV) {
		view = &m_IstoolSearchView;
	} else {
		view = &m_IstoolView;
	}
	if(pISTOOLDOC->m_rvkip->m_bPinned) return;
	int index;
	if (((index = view->GetNextItem(-1,LVNI_SELECTED)) > 0)) {	
		// Eigenschaften-View darstellen
		if (m_active != IDS_SEARCHARTICLE_LV) OnEigenschaftenView(false);
		else {
			if (IsHauptKatArtikel(index,&m_IstoolSearchView)) 
				OnEigenschaftenView(false);
			else
				OnEigenschaftenEx();
		}
	} else // ungültiger Index -1 keine Aktion
		if (index == 0) { // Sonderfunktion Item 0 (Neu oder Suchen)
			if (m_active != IDS_SEARCHARTICLE_LV) OnNeu();
	}
}

#include "findreplaceitems.h"
void CIstoolMView::OnEinfSuchenundersetzen()
{
	/* Rechten View deaktivieren, da sonst Probleme mit dem angezeigten Artikel auftreten */
	if (pMFRAME->GetCurRightView() == MF_VIEW_RIGHTVIEW) {
		CArtikelOptionenView* pView = GetDocument()->m_pRightView->m_pArtikelView;
		pView->ResetSheet();
	}

	CFlatListCtrl* pListCtrl = GetActiveListCtrl();

	CItemList items;
	POSITION pos = pListCtrl->GetFirstSelectedItemPosition();
	while (pos) {
		int index = pListCtrl->GetNextSelectedItem(pos);
		CItem* pItem = (CItem*) pListCtrl->GetItemData(index);
		items.AddTail(pItem);
	}
	bool bEditAll;
	pListCtrl->GetSelectedCount() ? bEditAll = false : bEditAll = true;
	CFindReplaceItems dlg(&items, bEditAll, GetDocument());
	if (dlg.DoModal() == IDOK) {
		GetDocument()->SetModifiedFlag(1);
		
		for (int index = 1 /*(neue Suche)-Item:0*/; index < pListCtrl->GetItemCount(); index++) {
			CItem* pItem = (CItem*) pListCtrl->GetItemData(index);
			UINT state = pListCtrl->GetItemState(index, LVIS_SELECTED);
			pListCtrl->DeleteItem(index);
			switch (m_active) {
			case IDS_ARTICLE_LV:
				insertCat(pItem, index);
				break;
			case IDS_SEARCHARTICLE_LV:
				insertSearchCat(pItem,index,false);
				break;
			}
			pListCtrl->Update(index);
			pListCtrl->SetItemState(index,state,LVIS_SELECTED);
		}
	}
}

void CIstoolMView::OnUpdateEinfSuchenundersetzen(CCmdUI *pCmdUI)
{
	pCmdUI->Enable();
}

void CIstoolMView::OnSelectAll()
{
	int index = 1;
	if (m_active == IDS_SUBARTICLE_LV) index = 0; /* in Subkatliste erstes Element auch schon ein Item */
	for (int i = index /*(neue Suche)-Item:0*/; i < this->GetActiveListCtrl()->GetItemCount(); i++) {
		this->GetActiveListCtrl()->SetItemState(i,LVIS_SELECTED,LVIS_SELECTED);
	}
}

void CIstoolMView::OnUpdateSelectAll(CCmdUI *pCmdUI)
{
	bool act = ((m_active == IDS_SEARCHARTICLE_LV) || (m_active == IDS_SUBARTICLE_LV) || (m_active == IDS_ARTICLE_LV));
	pCmdUI->Enable(act);
}

#include "findreplaceprices.h"
void CIstoolMView::OnBearbeitenPreisanpassung()
{
	/* Rechten View deaktivieren, da sonst Probleme mit dem angezeigten Artikel auftreten */
	if (pMFRAME->GetCurRightView() == MF_VIEW_RIGHTVIEW) {
		CArtikelOptionenView* pView = GetDocument()->m_pRightView->m_pArtikelView;
		pView->ResetSheet();
	}

	CFlatListCtrl* pListCtrl = GetActiveListCtrl();

	CItemList items;
	POSITION pos = pListCtrl->GetFirstSelectedItemPosition();
	while (pos) {
		int index = pListCtrl->GetNextSelectedItem(pos);
		CItem* pItem = (CItem*) pListCtrl->GetItemData(index);
		items.AddTail(pItem);
	}
	bool bEditAll;
	pListCtrl->GetSelectedCount() ? bEditAll = false : bEditAll = true;
	CFindReplacePrices dlg(&items, bEditAll, GetDocument());
	if (dlg.DoModal() == IDOK) {
		GetDocument()->SetModifiedFlag(1);
		
		for (int index = 1 /*(neue Suche)-Item:0*/; index < pListCtrl->GetItemCount(); index++) {
			CItem* pItem = (CItem*) pListCtrl->GetItemData(index);
			UINT state = pListCtrl->GetItemState(index, LVIS_SELECTED);
			pListCtrl->DeleteItem(index);
			switch (m_active) {
			case IDS_ARTICLE_LV:
				insertCat(pItem, index);
				break;
			case IDS_SEARCHARTICLE_LV:
				insertSearchCat(pItem,index,false);
				break;
			}
			pListCtrl->Update(index);
			pListCtrl->SetItemState(index,state,LVIS_SELECTED);
		}
	}
}

void CIstoolMView::OnItemUp()
{
	CFlatListCtrl* pListCtrl = GetActiveListCtrl();

	CItemList items;
	POSITION pos = pListCtrl->GetFirstSelectedItemPosition();
	while (pos) {
		int index = pListCtrl->GetNextSelectedItem(pos);
		CItem* pItem = (CItem*) pListCtrl->GetItemData(index);
		items.AddTail(pItem);
		break; // NUR DAS ERSTE ELEMENT VERSCHIEBEN
	}

	pos = items.GetHeadPosition();		
	while (pos) {
		CItem* pi = (CItem*) items.GetAt(pos);
		items.GetNext(pos);
	
		for (int index = 2 /*(neue Suche)-Item:0*/; index < pListCtrl->GetItemCount(); index++) {
			CItem* pItem = (CItem*) pListCtrl->GetItemData(index);
			if (pItem == pi) {
				UINT state = pListCtrl->GetItemState(index, LVIS_SELECTED);
				pListCtrl->DeleteItem(index);

				CItem* next = pi->GetNext();
				CItem* prev = pi->GetPrev();

				// Ausketten
				if (prev) {
					prev->SetNext(pi->GetNext());
				} else {
					break;
					// Ist schon ganz oben
				}
				if (next) {
					next->SetPrev(prev);
				}

				if (prev) {
					pi->SetPrev(prev->GetPrev());
				}

				// Nun erstes Element
				if (prev->GetPrev()) {
					prev->GetPrev()->SetNext(pi);					
				} else {
					prev->GetParent()->SetItem(pi);
				}

				if (prev) {
					prev->SetPrev(pi);
				}
				pi->SetNext(prev);
				
				// Und weils so schön war: noch eine Liste anpassen :D
				{
					POSITION pos = GetDocument()->myitems.Find(pi);
					POSITION posnext = GetDocument()->myitems.Find(pi->GetNext());
					GetDocument()->myitems.RemoveAt(pos);
					GetDocument()->myitems.InsertBefore(posnext, pi);
					pi->PositionModified();
				}

				GetDocument()->SetModifiedFlag(TRUE);
				
				insertCat(pi, index-1);
				m_IstoolView.SetItemState(index-1, LVIS_SELECTED, LVIS_SELECTED);
				m_IstoolView.SetItemState(index-1, LVIS_FOCUSED , LVIS_FOCUSED );

				break;
			}
		}
	}
}

void CIstoolMView::OnItemDown()
{
	CFlatListCtrl* pListCtrl = GetActiveListCtrl();

	CItemList items;
	POSITION pos = pListCtrl->GetFirstSelectedItemPosition();
	while (pos) {
		int index = pListCtrl->GetNextSelectedItem(pos);
		CItem* pItem = (CItem*) pListCtrl->GetItemData(index);
		items.AddTail(pItem);
		break; // NUR DAS ERSTE ELEMENT VERSCHIEBEN
	}

	pos = items.GetHeadPosition();		
	while (pos) {
		CItem* pi = (CItem*) items.GetAt(pos);
		items.GetNext(pos);
	
		for (int index = 1 /*(neue Suche)-Item:0*/; index < pListCtrl->GetItemCount()-1; index++) {
			CItem* pItem = (CItem*) pListCtrl->GetItemData(index);
			if (pItem == pi) {
				UINT state = pListCtrl->GetItemState(index, LVIS_SELECTED);
				pListCtrl->DeleteItem(index);

				CItem* next = pi->GetNext();
				CItem* prev = pi->GetPrev();

				if (next) {
					next->SetPrev(pi->GetPrev());
				} else {
					break;
					// Ist schon ganz unten
				}
				if (prev) {
					prev->SetNext(next);
				}

				if (next) {
					pi->SetNext(next->GetNext());
				}

				if (next->GetNext()) {
					next->GetNext()->SetPrev(pi);
				} 
				
				if (!prev) {
					// ehemaligen Nachfolger als "root" eintragen
					pi->GetParent()->SetItem(next);
				}
				
				if (next) {
					next->SetNext(pi);
				}
				pi->SetPrev(next);

				// Und weils so schön war: noch eine Liste anpassen :D
				{
					POSITION pos = GetDocument()->myitems.Find(pi);
					POSITION posafter = GetDocument()->myitems.Find(pi->GetNext());
					GetDocument()->myitems.RemoveAt(pos);
					GetDocument()->myitems.InsertAfter(posafter, pi);
					pi->PositionModified();
				}

				GetDocument()->SetModifiedFlag(TRUE);
				
				insertCat(pi, index+1);
				m_IstoolView.SetItemState(index+1, LVIS_SELECTED, LVIS_SELECTED);
				m_IstoolView.SetItemState(index+1, LVIS_FOCUSED , LVIS_FOCUSED );
				
				break;
			}
		}
	}
}

void CIstoolMView::OnUpdateItemUp(CCmdUI *pCmdUI)
{
	// TODO: Fügen Sie hier Ihren Befehlsaktualisierungs-UI-Behandlungscode ein.
}

void CIstoolMView::OnUpdateItemDown(CCmdUI *pCmdUI)
{
	// TODO: Fügen Sie hier Ihren Befehlsaktualisierungs-UI-Behandlungscode ein.
}

bool query_verlauf_besucher(const CUPDUPDATA* pCUPDUPData)
{
	void** pData = (void**)pCUPDUPData->GetAppData();
	CString strPath					= *(CString*)				pData[0];
	CString strStart				= *(CString*)				pData[1];
	CString strEnd					= *(CString*)				pData[2];
	nsChart::CDataSeries* pSeries	= (nsChart::CDataSeries*)	pData[3];
	
	nsChart::CDataPoint point;

	pCUPDUPData->SetProgress(_T("Erstelle Diagramm... "),0);
	
	CTime tStart(atoi(strStart.Mid(6,2))+2000, atoi(strStart.Mid(3, 2)), atoi(strStart.Mid(0, 2)), 0, 0, 0);
	CTime tEnd(atoi(strEnd.Mid(6,2))+2000, atoi(strEnd.Mid(3, 2)), atoi(strEnd.Mid(0, 2)), 23, 59, 59);
	__time64_t nStart = tStart.GetTime();
	__time64_t nEnd = tEnd.GetTime();
	CTimeSpan diff(nEnd-nStart);

	int nTODO = (int)diff.GetDays();
	int nDONE = 0;
	int nLastProcess = 0;
	
	

	try {
		CSQLite sql(pISTOOLDOC->GetSQLiteDBFile());
		CSQLite::dt_resultset rs;

		while (nStart < nEnd) {
			__time64_t d1 = nStart;
			__time64_t d2 = nStart + 24*60*60;
			nStart = d2; // Ein Tag weiter
			
			CString query = "";
			query.Format("SELECT SESSIONID,COUNT(*) AS cnt FROM STATITEMS WHERE RTIME >= %I64d AND RTIME < %I64d GROUP BY SESSIONID", d1, d2);
			
			if (!sql.Select(query, &rs)) {
				AfxMessageBox(sql.GetLastSQLError()); 
				return false;
			}

			point.m_dX = (double)d1;
			point.m_dY = rs.rows.GetCount();
			pSeries->AddDataPoint(&point);

			nDONE++;
			//nDONE, nTODO
			int nProcess = (int)((float)nDONE / (float)nTODO * 100.);
			if (nProcess > nLastProcess) {
				CString strProcess = "";
				strProcess.Format("Erstelle Diagramm...... (%d %%)", nProcess);
				pCUPDUPData->SetProgress(strProcess, nProcess);
			}
			nLastProcess = nProcess;
		}
		
		sql.FreeResultset(&rs);
	} catch (CString err) {
		AfxMessageBox(err);
	}

	pCUPDUPData->SetProgress(_T("Fertig!"),100);	//Set Both Progress Text and Bar*/
	
	return true;	// Return true to indicate everything has completed successfully
}

void CIstoolMView::ReportVerlaufBesucher(CString reportname)
{
	// "d:\_test\testshop\reports\report-01.07.08-31.07.08.html"}	ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char> > >
	
	int pos = reportname.ReverseFind('\\');
	reportname.Delete(0, pos);

	// "\report-01.07.08-31.07.08.html"}	ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char> > >

	pos = reportname.Find("-");
	reportname.Delete(0, pos+1);
	CString strStart = reportname.Left(8);

	reportname.Delete(0, 9);
	CString strEnd = reportname.Left(8);

	/*CTime(
		int nYear,
		int nMonth,
		int nDay,
		int nHour,
		int nMin,
		int nSec,
		int nDST = -1 
	);*/

	nsChart::CDataSeriesArray series;
	nsChart::CDataSeries serie;
	

	{
		CString strPath = pISTOOLDOC->GetSQLiteDBFile();
		void* CUPParams[4] = { &strPath, &strStart, &strEnd, &serie };
		CUPDialog dlg(AfxGetMainWnd()->GetSafeHwnd(), query_verlauf_besucher, &CUPParams, "Bitte warten...", TRUE /* Abbruch erlaubt? */);
		dlg.DoModal();
	}
	
	CChartDlg dlg(CChartDlg::MY_CHART_TYPE::Besucher ,&serie, "Verlaufsübersicht: Besucher", "", "Besucher");
	dlg.DoModal();
	return;
}

bool query_verlauf_umsatz(const CUPDUPDATA* pCUPDUPData)
{
	void** pData = (void**)pCUPDUPData->GetAppData();
	CString strPath					= *(CString*)				pData[0];
	CString strStart				= *(CString*)				pData[1];
	CString strEnd					= *(CString*)				pData[2];
	nsChart::CDataSeries* pSeries	= (nsChart::CDataSeries*)	pData[3];
	
	nsChart::CDataPoint point;

	pCUPDUPData->SetProgress(_T("Erstelle Diagramm... "),0);
	
	CTime tStart(atoi(strStart.Mid(6,2))+2000, atoi(strStart.Mid(3, 2)), atoi(strStart.Mid(0, 2)), 0, 0, 0);
	CTime tEnd(atoi(strEnd.Mid(6,2))+2000, atoi(strEnd.Mid(3, 2)), atoi(strEnd.Mid(0, 2)), 23, 59, 59);
	__time64_t nStart = tStart.GetTime();
	__time64_t nEnd = tEnd.GetTime();
	CTimeSpan diff(nEnd-nStart);

	int nTODO = (int)diff.GetDays();
	int nDONE = 0;
	int nLastProcess = 0;
	
	

	try {
		CSQLite sql(pISTOOLDOC->GetSQLiteDBFile());
		CSQLite::dt_resultset rs;

		while (nStart < nEnd) {
			__time64_t d1 = nStart;
			__time64_t d2 = nStart + 24*60*60;
			nStart = d2; // Ein Tag weiter
			
			CString query = "";
			query.Format("SELECT SUM(WKPRODSUM) FROM STATITEMS WHERE REQUEST='order' AND RTIME >= %I64d AND RTIME < %I64d", d1, d2);
			
			if (!sql.Select(query, &rs)) {
				AfxMessageBox(sql.GetLastSQLError()); 
				return false;
			}

			point.m_dX = (double)d1;
			point.m_dY = atof(rs.rows[0]->GetAt(0));
			pSeries->AddDataPoint(&point);

			nDONE++;
			int nProcess = (int)((float)nDONE / (float)nTODO * 100.);
			if (nProcess > nLastProcess) {
				CString strProcess = "";
				strProcess.Format("Erstelle Diagramm...... (%d %%)", nProcess);
				pCUPDUPData->SetProgress(strProcess, nProcess);
			}
			nLastProcess = nProcess;
		}
		
		sql.FreeResultset(&rs);
	} catch (CString err) {
		AfxMessageBox(err);
	}

	pCUPDUPData->SetProgress(_T("Fertig!"),100);	//Set Both Progress Text and Bar*/
	
	return true;	// Return true to indicate everything has completed successfully
}

void CIstoolMView::ReportVerlaufUmsatz(CString reportname)
{
	int pos = reportname.ReverseFind('\\');
	reportname.Delete(0, pos);

	pos = reportname.Find("-");
	reportname.Delete(0, pos+1);
	CString strStart = reportname.Left(8);

	reportname.Delete(0, 9);
	CString strEnd = reportname.Left(8);

	nsChart::CDataSeriesArray series;
	nsChart::CDataSeries serie;
	

	{
		CString strPath = pISTOOLDOC->GetSQLiteDBFile();
		void* CUPParams[4] = { &strPath, &strStart, &strEnd, &serie };
		CUPDialog dlg(AfxGetMainWnd()->GetSafeHwnd(), query_verlauf_umsatz, &CUPParams, "Bitte warten...", TRUE /* Abbruch erlaubt? */);
		dlg.DoModal();
	}
	
	CChartDlg dlg(CChartDlg::MY_CHART_TYPE::Umsatz ,&serie, "Verlaufsübersicht: Umsatz", "", "Umsatz in €");
	dlg.DoModal();
	return;
}
void CIstoolMView::OnEsdDialog()
{
	CESD_Funct_dlg dlg;
	dlg.pdoc = GetDocument();
	int index = m_IstoolView.GetNextItem(-1,LVNI_FOCUSED);
	if (index >= 1) {
		dlg.pitem = (CItem*) m_IstoolView.GetItemData(index);
		dlg.DoModal();
	}
}

void CIstoolMView::OnUpdateEsdDialog(CCmdUI *pCmdUI)
{
	CItem* x;
	BOOL enable = FALSE;
	int index = m_IstoolView.GetNextItem(-1,LVNI_FOCUSED);
	if (index >= 1) {
		x = (CItem*) m_IstoolView.GetItemData(index);
		POSITION pos = x->extra_attrib_name.GetHeadPosition();
		while (pos) {
			CCatAttribName* can = x->extra_attrib_name.GetAt(pos);
			if (can->name == "LKEYFILE") { // für Lizenzschlüsseldatei
				if (!x->GetDatabyName("LKEYFILE").IsEmpty()) {
					enable = TRUE;
					break;
				}
			}
			x->extra_attrib_name.GetNext(pos);
		}
		enable = enable && CUtil::LicenseGetESD(GetDocument()->m_shop.WebServer,GetDocument()->m_shop.LicenseKey);
	}
	else enable = FALSE;
	pCmdUI->Enable(enable);
}


void CIstoolMView::OnSubSichtbarVk()
{
	DoToggleSubSichtbar(true); //Mit Verknüpfungen
}


void CIstoolMView::OnSubOriginalVk()
{
	DoToggleSubOriginal(true); //Mit Verknüpfungen
}
