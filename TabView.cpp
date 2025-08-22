// TabView.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "FilterObj.h"
#include "KundenFilterDlg.h"

#include "Shop.h"
#include "SeiteSheet.h"
#include "PageDlgSub.h"
#include "PageDlgSub_wk.h"
#include "PageDlgSub_3p.h"
#include "FrameDlg.h"
#include "IstoolDoc.h"
#include "IstoolMView.h"
#include "OrderDlg.h"
#include "Schnellansicht.h"
#include "TabView.h"
#include "StatObj.h"
#include "OrderItemInfo.h"
#include "CartProp.h"
#include "OrderProp.h"
#include "SearchProp.h"
#include "LoginProp.h"
#include "PageNew.h"
#include "KundenSheet.h"
#include "StyleTempl.h"
#include "SonderSeite5Prop.h"
#include "MessageProp.h"
#include "PageInfo.h"
#include "HTMLView.h"
#include "MainFrm.h"
#include "SeiteSheet.h"
#include "SeiteSubSheet.h"
#include "SeiteFormularSheet.h"
#include "Util.h"
#include "VisualForms/VFView.h"
// Neu seit: HTMLEditor
#include "ViewTabElem.h"
#include "IstoolRightView.h"
#include "IstoolRVKunden.h"
#include "IstoolRVKip.h"

// Ende neu
#include "IstoolKipListView.h"
#include "IstoolKundenListView.h"
#include "IstoolKundenSView.h"
#include "istoolmvmerch.h"

#include "pilotini.h"
#include "selobcache.h"
#include "AlterOrderProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabView

IMPLEMENT_DYNCREATE(CTabView, CView)

CTabView::CTabView()
{
	m_nIDClipispage = RegisterClipboardFormat(_T("istool_page"));
	m_nIDClipisitem = RegisterClipboardFormat(_T("istool_item"));
	m_isVFactive = FALSE;
}

CTabView::~CTabView()
{
}


BEGIN_MESSAGE_MAP(CTabView, CView)
	//{{AFX_MSG_MAP(CTabView)
	ON_NOTIFY(NM_DBLCLK,IDS_TREE_KATALOG, OnDblclkCat)
	ON_NOTIFY(NM_RCLICK,IDS_TREE_KATALOG, OnRclickCat)
	ON_NOTIFY(NM_RCLICK,IDS_TREE_STATISTIK, OnRclickStat)
	ON_NOTIFY(NM_DBLCLK,IDS_TREE_SUBKATALOG, OnDblclkSubCat)
	ON_NOTIFY(NM_DBLCLK,IDS_TREE_AUFTRAG, OnDblclkAuftr)
	ON_NOTIFY(NM_RCLICK,IDS_TREE_AUFTRAG, OnRclickAuftr)
	ON_NOTIFY(NM_DBLCLK,IDS_TREE_KIP,OnSelchangeKip)
	ON_NOTIFY(NM_RCLICK,IDS_TREE_KIP, OnSelchangeKip)
	ON_NOTIFY(NM_DBLCLK,IDS_TREE_STATISTIK, OnDblclkStat)
	ON_NOTIFY(NM_CLICK,IDS_TREE_SUBKATALOG, OnCheckStateChanged)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_NOTIFY(TCN_SELCHANGE, IDS_TABVIEW_CTRL, OnSelchangeTab)
	ON_NOTIFY(TVN_SELCHANGED, IDS_TREE_KATALOG, OnSelchangeKatalog)
	ON_NOTIFY(TVN_SELCHANGED, IDS_TREE_SUBKATALOG, OnSelchangeSubKatalog)
	ON_NOTIFY(TVN_SELCHANGED, IDS_TREE_STATISTIK, OnSelchangeStatistik)
	ON_NOTIFY(TVN_SELCHANGED, IDS_TREE_AUFTRAG, OnSelchangeAuftrag)
	ON_NOTIFY(TVN_SELCHANGED, IDS_TREE_KIP, OnSelchangeKip)

	ON_COMMAND(ID_EIGENSCHAFTEN,OnEigenschaften)
	ON_COMMAND(ID_EIGENSCHAFTEN_KUNDE,OnEigenschaftenKunde)
	ON_COMMAND(ID_EDIT_DELETE, OnEditDelete)
	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_COMMAND(ID_SCHNELLANSICHT, OnSchnellansicht)
	ON_UPDATE_COMMAND_UI(ID_NEU, OnUpdateNeu)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DELETE, OnUpdateEditDelete)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
	ON_UPDATE_COMMAND_UI(ID_SCHNELLANSICHT, OnUpdateSchnellansicht)
	ON_NOTIFY(TVN_BEGINDRAG, IDS_TREE_KATALOG, OnBegindrag)
	ON_UPDATE_COMMAND_UI(ID_EIGENSCHAFTEN, OnUpdateEigenschaften)
	ON_COMMAND(IDM_TREE_NEU_KATALOGSEITE, OnTreeNeuKatalogseite)
	ON_UPDATE_COMMAND_UI(IDM_TREE_NEU_KATALOGSEITE, OnUpdateTreeNeuKatalogseite)
	ON_COMMAND(IDM_TREE_NEU_LOGIN_OK, OnTreeNeuLoginSeiten)
	ON_UPDATE_COMMAND_UI(IDM_TREE_NEU_LOGIN_OK, OnUpdateTreeNeuLoginSeiten)
	ON_COMMAND(IDN_TREE_NEU_CUSTOM, OnTreeNeuCustom)
	ON_UPDATE_COMMAND_UI(IDN_TREE_NEU_CUSTOM, OnUpdateTreeNeuCustom)
	ON_COMMAND(IDM_TREE_NEU_BESTELLLISTE_SEITE, OnTreeNeuBestelllisteSeite)
	ON_UPDATE_COMMAND_UI(IDM_TREE_NEU_BESTELLLISTE_SEITE, OnUpdateTreeNeuBestelllisteSeite)
	ON_COMMAND(IDM_TREE_NEU_BESTELLHINWEISE_SEITE, OnTreeNeuBestellhinweiseSeite)
	ON_UPDATE_COMMAND_UI(IDM_TREE_NEU_BESTELLHINWEISE_SEITE, OnUpdateTreeNeuBestellhinweiseSeite)
	ON_COMMAND(IDM_TREE_NEU_INFO_SEITE, OnTreeNeuInfoSeite)
	ON_UPDATE_COMMAND_UI(IDM_TREE_NEU_INFO_SEITE, OnUpdateTreeNeuInfoSeite)
	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, OnUpdateFilePrintPreview)
	ON_UPDATE_COMMAND_UI(IDM_BEARBEITEN_SUCHEN, OnUpdateBearbeitenSuchen)
	ON_COMMAND(IDM_BEARBEITEN_SUCHEN, OnBearbeitenSuchen)
	ON_COMMAND(ID_BEARBEITEN_ARTIKELSUCHENUNDERSETZEN, OnBearbeitenSuchenUndErsetzen)
	ON_UPDATE_COMMAND_UI(ID_BEARBEITEN_ARTIKELSUCHENUNDERSETZEN, OnUpdateBearbeitenSuchenUndErsetzen)
	ON_COMMAND(IDM_TREE_NEU_INFO_FORMULAR, OnTreeNeuFormular)
	ON_UPDATE_COMMAND_UI(IDM_TREE_NEU_INFO_FORMULAR, OnUpdateTreeNeuFormular)
	ON_COMMAND(IDM_AUFTR_NEU_FILTER,OnFilterKundeNeu)
	ON_COMMAND(IDM_ANZEIGE_FILTER,OnAnzeigeFilter)
	ON_UPDATE_COMMAND_UI(IDM_ANZEIGE_FILTER, OnUpdateAnzeigeFilter)
    ON_COMMAND(ID_EINFGEN_AUF, OnSeiteNachOben)
    ON_UPDATE_COMMAND_UI(ID_EINFGEN_AUF, OnUpdateSeiteNachOben)
    ON_COMMAND(ID_EINFGEN_AB, OnSeiteNachUnten)
    ON_UPDATE_COMMAND_UI(ID_EINFGEN_AB, OnUpdateSeiteNachUnten)
	ON_COMMAND(ID_REFRESH, OnRefresh)
	ON_UPDATE_COMMAND_UI(ID_REFRESH, OnUpdateRefresh)
	ON_COMMAND(IDM_TREE_NEU_DIR, OnTreeNeuOrdner)
	ON_UPDATE_COMMAND_UI(IDM_TREE_NEU_DIR, OnUpdateTreeNeuOrdner)
	//}}AFX_MSG_MAP
	ON_UPDATE_COMMAND_UI(IDM_BERABEITEN_DATEISUCHEN, OnUpdateBerabeitenDateisuchen)
	ON_COMMAND(IDM_BERABEITEN_DATEISUCHEN, OnBerabeitenDateisuchen)
	ON_UPDATE_COMMAND_UI(ID_BEARBEITEN_PREISANPASSUNG, OnUpdateBearbeitenPreisanpassung)
	ON_COMMAND(ID_BEARBEITEN_PREISANPASSUNG, OnBearbeitenPreisanpassung)
	ON_COMMAND(ID_BEARBEITEN_KUNDENSUCHEN, OnBearbeitenKundensuchen)
	ON_UPDATE_COMMAND_UI(ID_BEARBEITEN_KUNDENSUCHEN, OnUpdateBearbeitenKundensuchen)
	ON_COMMAND(ID_BEARBEITEN_AUFTRAGSUCHEN, OnBearbeitenAuftragsuchen)
	ON_UPDATE_COMMAND_UI(ID_BEARBEITEN_AUFTRAGSUCHEN, OnUpdateBearbeitenAuftragsuchen)
	ON_COMMAND(ID_NEU_ALTERNATIVERBESTELLABLAUF, OnNeuAlternativerbestellablauf)
	ON_UPDATE_COMMAND_UI(ID_NEU_ALTERNATIVERBESTELLABLAUF, OnUpdateNeuAlternativerbestellablauf)
	ON_COMMAND(ID_IDR_BERICHTERZEUGEN, OnIdrBerichterzeugen)
	ON_UPDATE_COMMAND_UI(ID_IDR_BERICHTERZEUGEN, OnUpdateIdrBerichterzeugen)
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Zeichnung CTabView 

void CTabView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// ZU ERLEDIGEN: Code zum Zeichnen hier einfügen
}

/////////////////////////////////////////////////////////////////////////////
// Diagnose CTabView

#ifdef _DEBUG
void CTabView::AssertValid() const
{
	CView::AssertValid();
}

void CTabView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG


CIstoolDoc* CTabView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CIstoolDoc)));
	return (CIstoolDoc*)m_pDocument;
}


/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CTabView 

#define TABSIZE 24

int CTabView::OnCreate(LPCREATESTRUCT CS) 
{
	if (CView::OnCreate(CS) == -1)
		return -1;
	{ 
		RECT r = {CS->x,CS->y,CS->cx,TABSIZE};
		if ( !m_tabctrl.Create(WS_CHILD | WS_VISIBLE | TCS_TABS | TCS_TOOLTIPS | TCS_FIXEDWIDTH,
			r,this, IDS_TABVIEW_CTRL) )
			return -1;

		CBitmap bm;
		bm.LoadBitmap(IDB_TABIMGLIST);
		img_list_tab.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
		img_list_tab.Add(&bm, RGB(255,255,255));
		m_tabctrl.SetImageList(&img_list_tab);


		m_font.CreateFont( -8, 0, 0, 0, 400, 0, 0, 0, 1, 
							0, 0, 0, 0, _T("MS Sans Serif") );
		m_tabctrl.SetFont( &m_font );
	}

	RECT r = {CS->x,CS->y + TABSIZE,CS->cx,CS->cy};

//	CRect rect; 
//	rect.DeflateRect(0,TABSIZE,0,0);
	// Give the document a pointer to this view
	GetDocument()->m_pTabView = this;

	DWORD dwExStyle = this->GetExStyle();
	DWORD dwStyle = (WS_CHILD|WS_VISIBLE|TVS_LINESATROOT|TVS_HASLINES|TVS_HASBUTTONS|TVS_SHOWSELALWAYS|
		       TVS_CHECKBOXES);
	DWORD dwStyle1 = (WS_CHILD|WS_VISIBLE|TVS_LINESATROOT|TVS_HASLINES|TVS_HASBUTTONS|TVS_SHOWSELALWAYS);
	if (!m_t_subcat.CreateEx(dwExStyle, (dwStyle & ~WS_VISIBLE),
		r, this, IDS_TREE_SUBKATALOG ))
		return -1;

	CBitmap bm2;
	bm2.LoadBitmap(IDB_IMAGELIST);
	img_list_subcat.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	img_list_subcat.Add(&bm2, RGB(255,255,255));
	img_list_subcat.SetBkColor(GetSysColor(COLOR_WINDOW) );
	m_t_subcat.SetImageList(&img_list_subcat,TVSIL_NORMAL);

	img_list_istate.Create(IDB_ITEMSTATE,13,0,RGB(255,0,255));
	img_list_istate.SetBkColor(GetSysColor(COLOR_WINDOW) );
	m_t_subcat.SetImageList(&img_list_istate,TVSIL_STATE);

	
	dwStyle = (WS_CHILD|WS_VISIBLE|TVS_LINESATROOT|TVS_HASLINES|TVS_HASBUTTONS|TVS_SHOWSELALWAYS);


	if (!m_t_cat.CreateEx(dwExStyle, dwStyle,
		r, this, IDS_TREE_KATALOG ))
		return -1;

	CBitmap bm;
	bm.LoadBitmap(IDB_IMAGELIST);
	img_list_cat.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	img_list_cat.Add(&bm, RGB(255,255,255));
	img_list_cat.SetBkColor(GetSysColor(COLOR_WINDOW) );
	m_t_cat.SetImageList(&img_list_cat,TVSIL_NORMAL);


	if (!m_t_auftr.CreateEx(dwExStyle, (dwStyle & ~WS_VISIBLE) | TVS_LINESATROOT,
		r, this, IDS_TREE_AUFTRAG ))
		return -1;

	CBitmap bm3;
	bm3.LoadBitmap(IDB_IMAGESTAT);
	img_list_auftr.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	img_list_auftr.Add(&bm3, RGB(255,255,255));
	img_list_auftr.SetBkColor(GetSysColor(COLOR_WINDOW) );
	m_t_auftr.SetImageList(&img_list_auftr,TVSIL_NORMAL);


	if (!m_t_stat.CreateEx(dwExStyle, (dwStyle & ~WS_VISIBLE) | TVS_LINESATROOT,
		r, this, IDS_TREE_STATISTIK ))
		return -1;

	CBitmap bm4;
	bm4.LoadBitmap(IDB_IMAGESTAT);
	img_list_stat.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	img_list_stat.Add(&bm4, RGB(255,255,255));
	img_list_stat.SetBkColor(GetSysColor(COLOR_WINDOW) );
	m_t_stat.SetImageList(&img_list_stat,TVSIL_NORMAL);

	// Files Tab 
	if (!m_t_files.CreateEx(dwExStyle, (dwStyle1 & ~WS_VISIBLE) | TVS_LINESATROOT,
		r, this, IDS_TREE_FILES))
		return -1;
	CBitmap bm5;
	bm5.LoadBitmap(IDB_FILETABIMAGES);
	img_list_files.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	img_list_files.Add(&bm5, RGB(255,255,255));
	img_list_files.SetBkColor(GetSysColor(COLOR_WINDOW) );
	m_t_files.SetImageList(&img_list_files,TVSIL_NORMAL);
	
   
	// KIP Tab 
	if (!m_t_kip.CreateEx(dwExStyle, (dwStyle1 & ~WS_VISIBLE) | TVS_LINESATROOT,
		r, this, IDS_TREE_KIP))
		return -1;
	CBitmap bm6;
	bm6.LoadBitmap(IDB_FILETABIMAGES);
	img_list_kip.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	img_list_kip.Add(&bm6, RGB(255,255,255));
	img_list_kip.SetBkColor(GetSysColor(COLOR_WINDOW) );
	m_t_kip.SetImageList(&img_list_kip,TVSIL_NORMAL);
	
    m_DropTarget.Register(this);

	AddTab(0,(&m_tabctrl),IDS_TREE_KATALOG );
	AddTab(1,(&m_tabctrl),IDS_TREE_SUBKATALOG);
	AddTab(2,(&m_tabctrl),IDS_TREE_AUFTRAG );
	AddTab(3,(&m_tabctrl),IDS_TREE_KIP);
	AddTab(4,(&m_tabctrl),IDS_TREE_STATISTIK );
	AddTab(5,(&m_tabctrl),IDS_TREE_FILES);
	//m_tabctrl.SetCurSel(0);
	m_active = IDS_TREE_KATALOG; 
//	GetDocument()->m_ActiveView = GetDocument()->KatalogView;
	return 0;
}


void CTabView::AddTab(int pos, CTabCtrl* pCtrl, int nID)
{
	CString str;
	if (str.LoadString(nID) == 0)
	{
		TRACE1("Error: Failed to load string: %d\n", nID);
		return;
	}
	TC_ITEM tabItem;
	tabItem.mask = TCIF_TEXT | TCIF_PARAM | TCIF_IMAGE;
	tabItem.pszText = (LPTSTR) (LPCTSTR) str;
	tabItem.lParam = nID;
	if (nID == IDS_TREE_KATALOG) 
		tabItem.iImage = 1;
	if (nID ==  IDS_TREE_STATISTIK)
		tabItem.iImage = 0;
	if (nID ==  IDS_TREE_AUFTRAG)
		tabItem.iImage = 2;
	if (nID == IDS_TREE_SUBKATALOG) 
		tabItem.iImage = 3;
	if (nID == IDS_TREE_FILES) 
		tabItem.iImage = 4;
	if (nID == IDS_TREE_KIP) 
		tabItem.iImage = 5;

	pCtrl->InsertItem(pos, &tabItem);
	return;
}


void CTabView::OnInitialUpdate() 
{
	m_t_files.m_pDoc = GetDocument();
	m_tabctrl.SetCurSel(0);

	m_tabctrl.UpdateToolTips();
	m_tabctrl.SetAutoRaising(false);

	CView::OnInitialUpdate();
}

// TreeView aktualisieren
void CTabView::UpdateCat() 
{
	neue_loginseiten_erlauben = true;
	walk_tree_check(0,m_t_cat,0);
}

void CTabView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
	// Nach einem Subkatalogwechsel befinden sich in pHint die
	// zur Wiederherstellung benötigten Daten
 	CSelObCache* pCache = (CSelObCache*)pHint;
	CPageList &l = GetDocument()->mypages;
	CFrameList &fl = GetDocument()->myframes;
	CStatObjList &sl = GetDocument()->mystats;

	CStatObj *stat;
	
	m_t_stat.DeleteAllItems(); 

	POSITION p = sl.GetHeadPosition();
	if (p) {
		HTREEITEM t1;
		stat = sl.GetAt(p);
		t1 = m_t_stat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
		"Logfile " + sl.GetHead()->GetTimeSpan(),5,5,0,0,(long)0,0,TVI_ROOT);
		m_t_stat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
			"Artikel im Warenkorb",0,0,0,0,(long)0,0,TVI_LAST);
		m_t_stat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
			"Besucher",3,3,0,0,(long)0,0,TVI_LAST);
		HTREEITEM it = m_t_stat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
			"Suchbegriffe",9,9,0,0,(long)0,0,TVI_LAST); //cru: Synonyme ... Suchen ohne Treffer
		m_t_stat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
			"nicht gefunden",24,24,0,0,(long)0,it,TVI_LAST);
		m_t_stat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
			"Berichte",20,20,0,0,(long)0,0,TVI_LAST);
		m_t_stat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
			"Downloads",17,17,0,0,(long)0,0,TVI_LAST);
	}  

	m_t_auftr.DeleteAllItems(); 

	HTREEITEM t_best;

	t_best = m_t_auftr.InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
	"Auftrag",0,0,0,0,0,0,TVI_ROOT);

	t_userroot = m_t_auftr.InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
	"Kunden",3,3,0,0,0,0,TVI_ROOT);

	p =  GetDocument()->mykfilter.GetHeadPosition();
	while (p) {
		CKundenFilter *f;
		int img = 15;
		f = GetDocument()->mykfilter.GetAt(p);
		m_t_auftr.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
			f->name,img,img,0,0,(long)f,t_userroot,t_userroot);
		GetDocument()->mykfilter.GetNext(p);
	}  

	m_t_cat.DeleteAllItems(); 
	p = l.GetHeadPosition();
	if (p) {

		if (m_t_cat.GetRootItem() == NULL) { // neu anlegen
			walk_tree_install(m_t_cat, TVI_ROOT,"-1");
			walk_tree_install(m_t_cat, TVI_ROOT,"-2");
			POSITION p = fl.GetHeadPosition();
			CFrame* frame;
			while (p) { 
				frame = fl.GetAt(p);
				int img = (int) frame->GetType();
				// diese Frames sind jetzt als Seite realisiert
				if ((img != CFrame::FT_CART) && (img != CFrame::FT_SEARCH) &&
					(img != CFrame::FT_MESSAGE))
				{   
		 			HTREEITEM parent = m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
						frame->GetDescription(),img,img,0,0,(long)frame,0,TVI_LAST);
				}
				fl.GetNext(p);
			}
		}
		neue_loginseiten_erlauben = true;
		walk_tree_check(0,m_t_cat,0);
	} else {
		 m_t_cat.DeleteAllItems(); 
	}

	UpdateSubcat();

	if (pCache) {
		// Nachdem alles neu aufgebaut wurde, werden jetzt die alten Daten wiederhergestellt
		MakePageVisible(pCache->m_pPage);
		GetDocument()->m_pMListView->UpdateWindow();
	}

	CView::OnUpdate(pSender,lHint,pHint);
}

void CTabView::UpdateSubcat() {

	CPageList &l = GetDocument()->mypages;

	// subcat
	m_t_subcat.DeleteAllItems(); 
	POSITION p = l.GetHeadPosition();
	if (p) {
		if (m_t_subcat.GetRootItem() == NULL) { // neu anlegen
			walk_tree_install(m_t_subcat, TVI_ROOT,"-1",1);
		}
		walk_tree_check(0,m_t_subcat,0,1);
	} else {
		 m_t_subcat.DeleteAllItems(); 
	}
	SubCatDirtyFlag = FALSE;
}


int CTabView::walk_tree_install(CTreeCtrl& tree,HTREEITEM Parent,
			   char *ref, int sub)
{
	CWaitCursor cur;
	GetDocument()->init_walkObj_pages(); // hash aufbauen
	int x = walk_tree_install_work(tree,Parent,ref,sub);	
	return x;
}

//rekursive Funktion zur Abbildung der Liste auf den Baum 
int CTabView::walk_tree_install_work(CTreeCtrl& tree,HTREEITEM Parent,
			   char *ref, int sub) {
	HTREEITEM t1 = NULL; // Muss gesetzt werden, sonst RT-Fehlermeldung im Debug-Mode
	int i = 0;
	int start = 0;
	CPage* page;
	while( page = (CPage*) GetDocument()->ppagemap->Find(ref,start) ) {
			int img = page->GetType(); 
			HTREEITEM insertPos = TVI_LAST;
			if ((img == I_DIR) && (Parent != TVI_ROOT)) {
				// Ordner die unterhalb einer anderen Ordners stehen
				// dort als erstes darstellen
				insertPos = TVI_FIRST;	
			}

			if (sub && page->pageexroot) {  //Subelement vorhanden
				t1=tree.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
					page->GetTitleTextSub(),img,img,0,0,(long)page,Parent,insertPos);
				SetCheckState(&tree,t1,page->pageexroot->Gethidden(),page->pageexroot->page_modified);
			} else if (!sub) {
				t1=tree.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
					page->GetTitleText(),img,img,0,0,(long)page,Parent,insertPos);
			}
			walk_tree_install_work(tree,t1,page->GetIdNr(),sub);
			++i;
	}
	return i;
}



//rekursive Funktion zum Aktualisieren des Baumes
// return false falls kein Artikel aktiviert  
BOOL CTabView::walk_tree_check(int level,CTreeCtrl& tree,HTREEITEM Parent, int sub) {

	BOOL retartfound =false; // eine der Seiten hat Artikel
	CString TempVerzeichnis;

	HTREEITEM t1 = NULL;
	if (!(t1 = tree.GetChildItem(Parent))) return false;
	do  { 
		BOOL artfound;
  
		// untergeordnete Seite oder diese Seite hat Artikel
		artfound=walk_tree_check(level,tree,t1,sub);

		int img;
		CPage *x = (CPage*) tree.GetItemData(t1);

		//besondere Seiten nicht setzen
		int n;
		tree.GetItemImage(t1,n,n);
        // diese Seiten dürfen nur einmal existieren
		if (n == I_LOGIN_OK_ERR) {
			if ((CString) x->GetIdNr() == "1") neue_loginseiten_erlauben = false;
			if ((CString) x->GetIdNr() == "2") neue_loginseiten_erlauben = false;
		}
		if (n == (int)CPage::PT_LOGINEING)  neue_loginseiten_erlauben = false;
		
		if (!((n == I_FRAME_NAVI) ||//(int)CFrame::FT_NAVI)      ||
			(n == I_FRAME_CART) || (n == I_SC_FRAME_CART) ||//(int)CFrame::FT_CART)        ||
			(n == I_FRAME_ORDER) ||//(int)CFrame::FT_ORDER)       ||
			(n == I_FRAME_SEARCH) || (n == I_SC_FRAME_SEARCH) ||//(int)CFrame::FT_SEARCH)      ||
			(n == I_FRAME_MERCHANT) ||//(int)CFrame::FT_HAENDLER)	   ||
			(n == I_FRAME_MESSAGE) || (n == I_SC_FRAME_MESSAGE) ||//(int)CFrame::FT_MESSAGE)     ||
			(n == I_LOGIN_OK_ERR) ||//(int) CPage::PT_CUSTOMPAGE)  ||
			(n == I_LOGIN) ||//(int) CPage::PT_LOGINEING)   ||
			(n == I_STORE) ||//(int) CPage::PT_STORE)       ||  //Lager
			(n == I_INFO) ||//(int) CPage::PT_INFO)        ||  //Infoseite
			(n == I_FORM) || //(int) CPage::PT_FORM)        ||  //Formularseite
			(n == I_DIR) ||//(int) CPage::PT_DIR)		   ||
			((n >= I_SC_INDEX_PAGE) && (n <= I_SC_LOGIN))           ||  // geänderte Subkatalogseiten
			(n == I_SC_FORM) ||
			(n == I_ALTER_ORDER) || (n == I_SC_ALTER_ORDER) ||  // alternativer Bestellablauf
			(n == I_ROOT)))     //ROOT
		{
			CItem *it;
			if (it=((CPage*)tree.GetItemData(t1))->GetItem()) {

				img = I_ITEM_PAGE; //Produkte
				x->SetType(CPage::PT_PRODU);

				//mindestens einen not hidden Artikel finden
				if (it->itemexroot && sub) {
					do {
						if (!it->itemexroot->hidden) {artfound = true; break;}
						it=it->GetNext();
					} while (it);
				}

				if ((Parent != 0) && (tree.GetChildItem(t1) != NULL)) {
					//ist Verzeichnis
					img = I_INDEX_PAGE;
					x->SetType(CPage::PT_INDEX);
				} 

			} else { //Verzeichnis oder leer 
				if ((Parent != 0) && (tree.GetChildItem(t1) != NULL)) {
					//ist Verzeichnis
					img = I_INDEX_PAGE;
					x->SetType(CPage::PT_INDEX);
				} else {
					img = I_BLANK; //leere Seite
					x->SetType(CPage::PT_BLANK);
				}
			}

			if (img==I_ITEM_PAGE) { //Produkte und keine weiteren Seiten
				if (x->IsDefaultVerzTempl() && !tree.GetChildItem(t1) ) {
					if (IDYES == AfxMessageBox((CString) "Seite \"" + x->GetDescription() + "\" enthält die Standard-Vorlage für Verzeichnisseiten.\n" +
					                   (CString) "Soll sie gegen die Standard-Vorlage für Produktseiten getauscht werden \n" +
									   (CString) "da die Seite mindestens ein Produkt enthält ?\n\n\n" +
									   (CString) "Dieser Hinweis erscheint nicht mehr, sobald Sie eigene Vorlagen benutzen !",
									   MB_YESNO)) {
						x->SetDefaultProduTempl(); 		
					}
				}
				// leeres Template und keine Unterseiten
				if (x->IsTemplateEmpty()  && !tree.GetChildItem(t1) ) {
						x->SetDefaultProduTempl(); 
				}
			}
			tree.SetItemImage(t1,img,img);

			if (x->pageexroot && sub) {
				int y = x->pageexroot->subcatid;
				BOOL ah = GetDocument()->subcat_opt_auto_hide_page[x->pageexroot->subcatid];
				if (ah) {
					if (!artfound) {
						x->pageexroot->Sethidden(true,x->GetIdNr());
						SetCheckState(&tree,t1,true,false);
					} else {
						x->pageexroot->Sethidden(false,x->GetIdNr());
						SetCheckState(&tree,t1,false,false);
						retartfound = true; // merken ob irgendwo Artikel waren
					}
				} 
			}
		}
		if (n==I_ROOT) { // root kein Image setzen aber Status
			if (x->pageexroot && sub) {
				BOOL ah = GetDocument()->subcat_opt_auto_hide_page[x->pageexroot->subcatid];
				if (ah) {
					if (!artfound) {
						x->pageexroot->Sethidden(true,x->GetIdNr());
						SetCheckState(&tree,t1,true,false);
					} else {
						x->pageexroot->Sethidden(false,x->GetIdNr());
						SetCheckState(&tree,t1,false,false);
						retartfound = true; // merken ob irgendwo Artikel waren
					} 
				} 
			}
		}

		if (x->pageexroot && sub) { //prüfen ob Subkatalog Seite verändert ist anhand des Templates
			TempVerzeichnis = x->pageexroot->Template.GetFilename();
			if (TempVerzeichnis.GetLength()) {
				x->pageexroot->page_modified = TRUE; // eigentlich keine Bedeutung, nur wg. zeitweise Fehler beim Verschieben von Seiten
				img = -1;
				if (n == I_INFO) img = I_SC_INFO;//(int) CPage::PT_INFO)    img= 22;     //Infoseite
				if (n == I_INDEX_PAGE) img = I_SC_INDEX_PAGE;//(int) CPage::PT_INDEX)   img= 20;     //Indexseite	
				if (n == I_ITEM_PAGE) img = I_SC_ITEM_PAGE;//(int) CPage::PT_PRODU)	  img= 21;     //Artikelseite
				if (n == I_LOGIN_OK_ERR) img = I_SC_LOGIN_OK_ERR;//(int) CPage::PT_CUSTOMPAGE) img= 23;  //Loginseiten
				if (n == I_LOGIN) img = I_SC_LOGIN;//(int) CPage::PT_LOGINEING) img= 25;//Logineingang
				if (n == I_FORM) img = I_SC_FORM;//(int) CPage::PT_INFO) img= 28;		//Formularseite
				if (n == I_ROOT) img = I_SC_ROOT;//24;//Eingang
				if (n == I_ALTER_ORDER) img = I_SC_ALTER_ORDER;
				if (n == I_FRAME_CART) img = I_SC_FRAME_CART;
				if (n == I_FRAME_MESSAGE) img = I_SC_FRAME_MESSAGE;
				if (n == I_FRAME_SEARCH) img = I_SC_FRAME_SEARCH;
			} else {
				x->pageexroot->page_modified = FALSE; // eigentlich keine Bedeutung, nur wg. zeitweise Fehler beim Verschieben von Seiten
				img = -1;
				if (n == I_SC_INFO) img = I_INFO;//CPage::PT_INFO;     //Infoseite
				if (n == I_SC_FORM) img = I_FORM;//CPage::PT_FORM;     //Formularseite
				if (n == I_SC_INDEX_PAGE) img = I_INDEX_PAGE;//CPage::PT_INDEX;    //Indexseite	
				if (n == I_SC_ITEM_PAGE)	img = I_ITEM_PAGE;//CPage::PT_PRODU;     //Artikelseite
				if (n == I_SC_LOGIN_OK_ERR) img = I_LOGIN_OK_ERR;//CPage::PT_CUSTOMPAGE;  //Loginseiten
				if (n == I_SC_LOGIN) img = I_LOGIN;//CPage::PT_LOGINEING;//Logineingang
				//???if (n == 23) img=0;//Eingang
				if (n == I_SC_ROOT) img = I_ROOT;//Eingang
				if (n == I_SC_ALTER_ORDER) img = I_ALTER_ORDER;
				if (n == I_SC_FRAME_CART) img = I_FRAME_CART;
				if (n == I_SC_FRAME_MESSAGE) img = I_FRAME_MESSAGE;
				if (n == I_SC_FRAME_SEARCH) img = I_FRAME_SEARCH;
			}
			if (img > 0) tree.SetItemImage(t1,img,img);

		}
		if (n == I_DIR) {
			TVITEM tvItem;
			
			tvItem.mask = TVIF_HANDLE | TVIF_STATE;
			tvItem.hItem = t1;
			tvItem.stateMask = TVIS_STATEIMAGEMASK;

			m_t_subcat.GetItem(&tvItem);

			/*
			Since state images are one-based, 1 in this macro turns the check off, and 
			2 turns it on.
			*/
			//tvItem.state = INDEXTOSTATEIMAGEMASK((fCheck ? 2 : 1));
			tvItem.state = 0;

			m_t_subcat.SetItem(&tvItem);
		}
	} while (t1 = tree.GetNextSiblingItem(t1));
	// falls kein Artikel Checkbox dekativieren
	return retartfound;
}


void CTabView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	m_tabctrl.MoveWindow( 0, 0, cx, TABSIZE );

	int tWidth = (int) ((cx - 10) / 5.);
	if (tWidth > 80) tWidth = 80;
	CRect rect;
	m_tabctrl.GetItemRect(0, &rect);
	CSize s = CSize(tWidth, rect.Height());
	m_tabctrl.SetItemSize(s);
	m_tabctrl.SetMinTabWidth(20);

	m_tabctrl.UpdateWindow();

	m_tabctrl.UpdateToolTips();
	m_t_cat.MoveWindow( 0, TABSIZE, cx, cy - TABSIZE);
	m_t_subcat.MoveWindow( 0, TABSIZE, cx, cy - TABSIZE);
	m_t_stat.MoveWindow( 0, TABSIZE, cx, cy -TABSIZE);
	m_t_files.MoveWindow( 0, TABSIZE + 4, cx, cy -TABSIZE - 4);
	m_t_auftr.MoveWindow( 0, TABSIZE, cx, cy -TABSIZE);
	m_t_kip.MoveWindow( 0, TABSIZE, cx, cy -TABSIZE);
	if (m_active == IDS_TREE_KATALOG) {
		m_t_cat.UpdateWindow();	
	}
	if (m_active == IDS_TREE_SUBKATALOG) {
		m_t_subcat.UpdateWindow();	
	}
	if (m_active ==  IDS_TREE_STATISTIK) {
		m_t_stat.UpdateWindow();	
	}
	if (m_active ==  IDS_TREE_AUFTRAG) {
		m_t_auftr.UpdateWindow();	
	}
	if (m_active ==  IDS_TREE_FILES) {
		m_t_files.UpdateWindow();	
	}
	if (m_active ==  IDS_TREE_KIP) {
		m_t_kip.UpdateWindow();	
	}
}

// Wechsel zwischen den Einträgen im TreeCtrl
void CTabView::DoChangeKatalog(TVITEM selectedItem) {
	BOOL bFoundMatchingView = FALSE;
	CObject* pObj = (CObject*)selectedItem.lParam;
	if (pObj->IsKindOf( RUNTIME_CLASS(CPage)) ){
		bFoundMatchingView = TRUE;
		if (((CPage*)(selectedItem.lParam))->GetType() == CPage::PageType::PT_FORM) {				
			CVFView* pDiaView = (CVFView*)pMFRAME->m_wndSplitter.GetView(pMFRAME->m_nView4);
			CPage* pPage = (CPage*)selectedItem.lParam;
			// Fenster anzeigen
			pMFRAME->SwitchViews(MF_VIEW_VFVIEW);
			pDiaView->CenterPage(pPage);
			m_isVFactive = TRUE;
		} else if (((CPage*)(selectedItem.lParam))->GetType() == CPage::PageType::PT_INFO) {
			if (m_isVFactive == TRUE) {
				CVFView* pDiaView = (CVFView*)pMFRAME->m_wndSplitter.GetView(pMFRAME->m_nView4);
				CPage* pPage = (CPage*)selectedItem.lParam;
				// Fenster anzeigen
				((CMainFrame*)AfxGetMainWnd())->SwitchViews(MF_VIEW_VFVIEW);
				pDiaView->CenterPage(pPage);
				m_isVFactive = TRUE;
			} else { // Infoseite wird angezeigt und es war vorher kein Formular aktiv
				// Also hier den normalen View anzeigen und nicht den VFView!
				pMFRAME->SwitchViews(MF_VIEW_ISTOOLMVIEW);
				m_isVFactive = FALSE;
			}
		} else {
			pMFRAME->SwitchViews(MF_VIEW_ISTOOLMVIEW);
			m_isVFactive = FALSE;
		}
		//ahe//
		// Wenn links ein Ordner selektiert ist soll der mittlere View leer sein
		if (((CPage*)(selectedItem.lParam))->GetType() == CPage::PageType::PT_DIR) {
			GetDocument()->m_pMListView->showViewEmpty();
		} else {
			GetDocument()->m_pMListView->showViewCat((CPage*)(selectedItem.lParam));
		}
	} else if (pObj->IsKindOf( RUNTIME_CLASS(CFrame)) ){
		CFrame* pf = (CFrame*)pObj;
		// Bestellung / Händler angeklickt; Typ == FT_ORDER!
		if (pf->GetType() == CFrame::FT_ORDER) {
			bFoundMatchingView = TRUE;
			GetDocument()->m_pMVMerch->List_build();
			((CMainFrame*)AfxGetMainWnd())->SwitchViews(MF_VIEW_ISTOOLMVMERCH);
		}
		if (pf->GetType() == CFrame::FT_HAENDLER) {
			bFoundMatchingView = TRUE;
			GetDocument()->m_pMVMerch->List_build();
			((CMainFrame*)AfxGetMainWnd())->SwitchViews(MF_VIEW_ISTOOLMVMERCH);
		}

	}
	
	if (!bFoundMatchingView) {
		GetDocument()->m_pMListView->showViewEmpty();
		m_isVFactive = FALSE;
		((CMainFrame*)AfxGetMainWnd())->SwitchViews(MF_VIEW_ISTOOLMVIEW);
	}	
}

#include "artikeloptionenview.h"
void CTabView::OnSelchangeKatalog(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// Neu seit: HTMLEditor
	*pResult = 0;
	ASSERT(GetDocument());
	if (GetDocument()->m_pRightView) {
		if (GetDocument()->m_pRightView->m_pArtikelView) {
			if (!GetDocument()->m_pRightView->m_pArtikelView->m_bPinned) {
				pMFRAME->m_rViewTab.SetElemStatus(MF_VIEW_RIGHTVIEW, VTE_DISABLED);
				SetFocus();
				pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
			} else {
				SetFocus();
				pMFRAME->SwitchViews(MF_VIEW_VFVIEW);
				m_isVFactive = FALSE;
			}
		}
	}
	// Ende neu
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	if (!GetDocument()->mypages.IsEmpty())
		if (pNMTreeView->action) //wg. import 
			DoChangeKatalog(pNMTreeView->itemNew);
}

void CTabView::OnSelchangeSubKatalog(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	if (!GetDocument()->mypages.IsEmpty())
		if (pNMTreeView->action) //wg. import
			if (((CObject*)(pNMTreeView->itemNew.lParam))->IsKindOf( RUNTIME_CLASS(CPage)) )
			{
				GetDocument()->m_pMListView->showViewSubCat((CPage*)(pNMTreeView->itemNew.lParam));
			} else
				GetDocument()->m_pMListView->showViewEmpty();
	*pResult = 0;
}

void CTabView::OnSelchangeKip(NMHDR* pNMHDR, LRESULT* pResult) 
{
	GetDocument()->m_pKipListView->showKipList();
	*pResult = 0;
}

void CTabView::OnSelchangeStatistik(NMHDR* pNMHDR, LRESULT* pResult) 
{
	HTREEITEM t = m_t_stat.GetSelectedItem();
	int i;
	m_t_stat.GetItemImage(t,i,i);
	if (i==0) 
		GetDocument()->m_pMListView->showViewStatOrders();
	else if (i==3) 
		GetDocument()->m_pMListView->showViewStatCustomer();
	else if (i==9)
		GetDocument()->m_pMListView->showViewStatSearch();
	else if (i==17)
		GetDocument()->m_pMListView->showViewDownload();
	else if (i==20)
		GetDocument()->m_pMListView->showViewReport();
	else if (i==24)
		GetDocument()->m_pMListView->showViewStatSearchNF(); // cru: Neuer View für nicht gefunden
	else
		GetDocument()->m_pMListView->showViewStat();
}

#include "IstoolRVOrder.h"
#include "FlatListCtrl.h"
#include "IstoolAuftrListView.h"
#include "IstoolAuftrSView.h"
void CTabView::OnSelchangeAuftrag(NMHDR* pNMHDR, LRESULT* pResult) 
{
	*pResult = 0;
	HTREEITEM t = m_t_auftr.GetSelectedItem();

	int i;
	m_t_auftr.GetItemImage(t,i,i);
	
	if (i==0) { // Aufträge
		CIstoolAuftrSView *view = (CIstoolAuftrSView*) pMFRAME->GetView(MF_VIEW_ISTOOLAUFTRSVIEW);
		//done TODO: switchviews
		SetFocus();
  		pMFRAME->SwitchViews(MF_VIEW_ISTOOLAUFTRSVIEW);
		CIstoolRVOrder* pView = (CIstoolRVOrder*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWORDER);
		pView->SaveSheet();
		if (view->m_bViewingSearchResults) {
			// Neu aufbauen, falls Suchergebnisse dargestellt werden,
			// andernfalls scheint das sonst niemals zu passieren
			view->showOrderList();	
		} else {
			CFlatVListCtrl* c = &view->m_AuftrList;
			int ind = c->GetSelIndex();
			if (ind > -1) {
				COrderItem* oi = (COrderItem*)c->GetItemData(ind);
				pView->UpdatePropSheet(oi, ind, EDIT_ITEM_OK, NULL, c);
			} else {
				pView->UpdatePropSheet(0, 0, 0, 0, c);
			}
		}
		return;
	}

	CIstoolKundenSView *view = (CIstoolKundenSView*) pMFRAME->GetView(MF_VIEW_ISTOOLKUNDENSVIEW);
	//done TODO: switchviews
	SetFocus();
	pMFRAME->SwitchViews(MF_VIEW_ISTOOLKUNDENSVIEW);


	if (i==3) { // Alle Kunden
		view->m_pIstoolKundenListView->showKundenList();
		CIstoolRVOrder* pView = (CIstoolRVOrder*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWORDER);
		pView->SaveSheet();
		CFlatVListCtrl* c = &view->m_pIstoolKundenListView->m_pKundenAuftrListView->m_AuftrList;
		int ind = c->GetSelIndex();
		if (ind > -1) {
			COrderItem* oi = (COrderItem*)c->GetItemData(ind);
			pView->UpdatePropSheet(oi, ind, EDIT_ITEM_OK, NULL, c);
		} else {
			pView->UpdatePropSheet(0, 0, 0, 0, c);
		} 
	} else { // Kundenfilter
		CKundenFilter *f = (CKundenFilter*) m_t_auftr.GetItemData(t);
		view->m_pIstoolKundenListView->showKundenList(f);
	} 
}

#include "itemsheet.h"
void CTabView::OnSelchangeTab(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// the user has clicked a different tab
	*pResult = 0;
	// Speichern wenn Artikel / Subkat geändert wurde
	CheckArticleSheetForChanges();
	CheckSubArticleSheetForChanges();

	// Neu seit: HTMLEditor
	// Immer rechts den HTMLView anzeigen
	if (GetDocument()) {
		//done TODO: switchviews
		SetFocus();
		if  ((pISTOOLDOC->m_rvkip) && (!pISTOOLDOC->m_rvkip->m_bPinned)) {
			pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
			pMFRAME->m_rViewTab.SetElemStatus(MF_VIEW_RIGHTVIEW, VTE_DISABLED);
			GetDocument()->m_pRightView->Redraw();
		}
	}
	// Ende neu

	CTabCtrl* pTabCtrl = (CTabCtrl*) GetDlgItem(IDS_TABVIEW_CTRL);

	// figure out what tab item is selected
	// and get the lParam from it

	int nItem = pTabCtrl->GetCurSel();
	TC_ITEM tci;
	tci.mask = TCIF_PARAM;
	pTabCtrl->GetItem(nItem, &tci);

	// hide the list control which was previously
	// active and show the newly activated control

	CWnd* pOldOne = GetDlgItem(m_active);
	int iOld = m_active;
	CWnd* pNewOne = GetDlgItem(tci.lParam);
	m_active = tci.lParam;

	MakePageVisible(NULL); //Beim Umschalten Seite beibehalten

	if (m_active == IDS_TREE_KATALOG) {
		HTREEITEM h = m_t_cat.GetSelectedItem();
		if (h) {
			TVITEM tvi;
			tvi.hItem = h;
			tvi.lParam = m_t_cat.GetItemData(h);
			tvi.mask = TVIF_HANDLE | TVIF_PARAM;
			// Hier werden die korrekten Views je nach Selektion angezeigt
			DoChangeKatalog(tvi);
		} else {
			// Nichts selektiert
			SetFocus();
			pMFRAME->SwitchViews(MF_VIEW_ISTOOLMVIEW);
			GetDocument()->m_pMListView->ShowView(IDS_ARTICLE_LV);
		}
    } else 
    if (m_active == IDS_TREE_SUBKATALOG) {
		//done TODO: switchviews
		SetFocus();
		pMFRAME->SwitchViews(MF_VIEW_ISTOOLMVIEW);
		if (SubCatDirtyFlag) UpdateSubcat();
	    GetDocument()->m_pMListView->ShowView(IDS_SUBARTICLE_LV);
		//GetDocument()->m_pMListView->showViewSubCat();

		HTREEITEM h = m_t_subcat.GetSelectedItem();
		if (h) {
			CPage *p = (CPage*)m_t_subcat.GetItemData(h);
			GetDocument()->m_pMListView->showViewSubCat(p);
		}
	} else
    if (m_active == IDS_TREE_KIP) {
		//done TODO: switchviews
		SetFocus();
		pMFRAME->SwitchViews(MF_VIEW_ISTOOLKIPVIEW);
	    GetDocument()->m_pMListView->ShowView(IDS_KIP_LV);

    } else if (m_active == IDS_TREE_FILES) {	// Explorer		
		m_t_files.ShowTree();
		//done TODO: switchviews
		SetFocus();
		pMFRAME->SwitchViews(MF_VIEW_FILESMVIEW);
		//done TODO: switchviews
		pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
	} else	{	
		if (m_active == IDS_TREE_AUFTRAG) {
			HTREEITEM t = m_t_auftr.GetSelectedItem();
			int i;
			m_t_auftr.GetItemImage(t,i,i);
			SetFocus();
			if (i==3) 
				//done TODO: switchviews
		  		pMFRAME->SwitchViews(MF_VIEW_ISTOOLKUNDENSVIEW);
			else 
				//done TODO: switchviews
		  		pMFRAME->SwitchViews(MF_VIEW_ISTOOLAUFTRSVIEW);

		} else { // Statistik
			//done TODO: switchviews
	  		pMFRAME->SwitchViews(MF_VIEW_ISTOOLMVIEW);
			HTREEITEM t = m_t_stat.GetSelectedItem();
			int i;
			m_t_stat.GetItemImage(t,i,i);
			if (i==0) 
				GetDocument()->m_pMListView->showViewStatOrders();
			else if (i==3) 
				GetDocument()->m_pMListView->showViewStatCustomer();
			else  
				GetDocument()->m_pMListView->showViewStat();
		}
	}
	pOldOne->ShowWindow(SW_HIDE);
	pNewOne->ShowWindow(SW_SHOW);
//  07.03.00
//	RECT r;
//	this->GetWindowRect(&r);
//	pNewOne->ScreenToClient(&r);
//	OnSize(0,r.right,r.bottom);
//	OnSize(0,r.right-r.top,r.bottom-r.left);
}

void CTabView::OnBegindrag(NMHDR* pNMHDR, LRESULT* pResult) 
{
 
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
   
	HTREEITEM t1 = pNMTreeView->itemNew.hItem;
 	if (!t1)   return;

	//  keine Frames
	if ( ((CObject*)(m_t_cat.GetItemData(t1)))->IsKindOf(RUNTIME_CLASS(CFrame)) ) return;

	// keine Händlerdaten
	if ( ((CObject*)(m_t_cat.GetItemData(t1)))->IsKindOf(RUNTIME_CLASS(CHaendlerData)) ) return;

	// keine Wurzeln
	if ( m_t_cat.GetParentItem(t1) == NULL) {
		CObject *pObj = (CObject*)m_t_cat.GetItemData(t1);
		if (!pObj) return;
		CPage* pPage = (CPage*) pObj;
		if ((pPage->GetType() == CPage::PT_FORM) || 
			(pPage->GetType() == CPage::PT_INFO) ||
			(pPage->GetType() == CPage::PT_DIR)) {
				// Verschieben erlaubt!	
			//m_iDragType = pPage->GetType();
		} else return;
	}

	// verhindern das Objekt auf sich selbst abgelegt wird
    CPage* pp = (CPage*) m_t_cat.GetItemData(t1);

	CSharedFile	sf(GMEM_MOVEABLE|GMEM_DDESHARE|GMEM_ZEROINIT);
	CArchive ar(&sf,CArchive::store);
	pp->Serialize(ar);
	ar.Close();

	HGLOBAL hMem = sf.Detach();
	if (!hMem) return;

	COleDataSource	pSource;
    pSource.CacheGlobalData( m_nIDClipispage,hMem);

    DROPEFFECT  de;
    de = pSource.DoDragDrop(DROPEFFECT_MOVE );
    // The drop is over - delete the drag item if
    // neccessary, and reset the drop target.
    if( de == DROPEFFECT_MOVE ) {
		m_t_cat.DeleteItem(t1);
		CPageList &l = GetDocument()->mypages;
	    POSITION p = l.GetHeadPosition();
		CPage* page;
		while (p) { 
			page = l.GetAt(p);
			if (page==pp) {
				l.RemoveAt(p);
				delete pp; // Deletion avoids memory leak.
				SubCatDirtyFlag = TRUE;
			}
			l.GetNext(p);
		}
		GetDocument()->SetModifiedFlag(TRUE);
	}
    m_t_cat.SelectDropTarget( NULL );
}

#include "catattrib.h"
BOOL CTabView::OnDrop(COleDataObject* pObj, DROPEFFECT dropEffect, CPoint pt) 
{
	FORMATETC ef;
	ef.cfFormat = m_nIDClipispage;
    ef.tymed = TYMED_HGLOBAL;
    ef.dwAspect = DVASPECT_CONTENT;
    ef.ptd =  NULL;
    ef.lindex = -1;

    STGMEDIUM   stg;
    if( pObj->GetData( m_nIDClipispage, &stg, &ef))  {

		HGLOBAL hmem = pObj->GetGlobalData(m_nIDClipispage);
		CMemFile sf((BYTE*) ::GlobalLock(hmem), ::GlobalSize(hmem));
		CArchive ar(&sf,CArchive::load);
		CPage* x = new CPage(); //TODO
		x->Serialize(ar);
		x->SetModified();
		ar.Close();
		::GlobalUnlock(hmem);


		// Damit Subkatalog Pagex repliziert werden
		CPageEx *pex = x->pageexroot;
		while (pex) {
			pex->SetModified();
			pex = pex->next;
		}

		if (!CPage::extra_attrib_name.IsEmpty()) {
				// Benutzerdefinierte Felder CPageEx, Namen sind bei CPage gespeichert
				CPageEx* pe = x->pageexroot;
				while (pe) { // für alle Subkataloge
					POSITION  pad = pe->extra_attrib_data.GetHeadPosition();
					while(pad) {
						CCatAttribData *ad = pe->extra_attrib_data.GetAt(pad);
						POSITION pan = CPage::extra_attrib_name.GetHeadPosition();
						while (pan) {
							CCatAttribName *an = CPage::extra_attrib_name.GetAt(pan);
							if (ad->name == an->name) {
								ad->Setup(an);
								break;
							}
							CPage::extra_attrib_name.GetNext(pan);
					}
					pe->extra_attrib_data.GetNext(pad);
				}	
				pe = pe->next;
			}
       		// Benutzerdefinierte Felder CPage
			POSITION pad = x->extra_attrib_data.GetHeadPosition();
			while (pad) {
				CCatAttribData *ad = x->extra_attrib_data.GetAt(pad);
				POSITION pan = CPage::extra_attrib_name.GetHeadPosition();
				while (pan) {
					CCatAttribName *an = CPage::extra_attrib_name.GetAt(pan);
					if (ad->name == an->name) {
						ad->Setup(an);
						break;
					}
					CPage::extra_attrib_name.GetNext(pan);
				}
				x->extra_attrib_data.GetNext(pad);
			}	
		}


		HTREEITEM t1 = m_t_cat.GetDropHilightItem();
	//	if( tree.ItemHasChildren(t1) ) {
	//		return FALSE;
	//		delete x;
	//	}

		// zunächst nur Move
		CItem*  first = GetDocument()->GetFirstPageItem(x->GetIdNr());
		if (dropEffect == DROPEFFECT_MOVE) {
			x->SetItem(first);

//			int pic =4;
//			if (x->GetItem())
//				pic=2;
//			else
//				pic=4;

			CPage* y = (CPage*)m_t_cat.GetItemData(t1);

			x->SetParent(y);
			x->setPageRef(y->GetIdNr());

			GetDocument()->mypages.AddTail(x);

			POSITION p = GetDocument()->mypages.GetHeadPosition();
			CPage* page;
			while (p) { 
				page = GetDocument()->mypages.GetAt(p);
				if (strcmp(page->GetPageRef(),x->GetIdNr()) == 0){
						page->SetParent(x);
				}
				GetDocument()->mypages.GetNext(p);
			}
			int pic = x->GetType(); 
			t1 = m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
				x->GetTitleText(),pic,pic,0,0,(long)x,t1,TVI_LAST);
			walk_tree_install(m_t_cat,t1,x->GetIdNr());

			//TODO			Alle Seiten als Modi setzen
			//			x->PositionModified();

            // Bei den zur Seite gehörigen Artikeln nun noch 
            // den Parent korrigieren
            CString ref_idnr = x->GetIdNr();
			POSITION pi = GetDocument()->myitems.GetHeadPosition();
            CItem* item;
			while (pi) { 
                item = GetDocument()->myitems.GetAt(pi);
                if (strcmp(item->GetPageRef(),ref_idnr)==0) {
                    item->SetParent(x);
                }
                GetDocument()->myitems.GetNext(pi);
            }

			/*if ((x->GetType() == CPage::PT_INFO) || (x->GetType() == CPage::PT_FORM)) {
				if (x->GetParent()) {
					if (x->GetParent()->GetType() == CPage::PT_DIR) {
						if (x->pageexroot) {
							x->pageexroot->next->modified = TRUE;
						}
					}
				}
			}*/

			GetDocument()->SetModifiedFlag(TRUE);
			m_t_cat.Expand(t1,TVE_EXPAND);
            m_t_cat.Select(t1,TVGN_CARET);
		}
		return TRUE;	
	} else {
		FORMATETC ef;
		ef.cfFormat = m_nIDClipisitem;
		ef.tymed = TYMED_HGLOBAL;
		ef.dwAspect = DVASPECT_CONTENT;
		ef.ptd =  NULL;
		ef.lindex = -1;

		if( pObj->GetData( m_nIDClipisitem, &stg, &ef)) {


			HTREEITEM t1 = m_t_cat.GetDropHilightItem();
			CPage * pp = (CPage*)m_t_cat.GetItemData(t1);

			if (dropEffect == DROPEFFECT_MOVE) {
				HGLOBAL hmem = pObj->GetGlobalData(m_nIDClipisitem);
				CMemFile sf((BYTE*) ::GlobalLock(hmem), ::GlobalSize(hmem));
				CArchive ar(&sf,CArchive::load);
				//SCHEMA aktualisieren
				ar.SetObjectSchema(SCHEMA);

				GetDocument()->m_pMListView->showViewCat(pp);

				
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
						if (old) old->SetNext(s);
						else x->SetSubItem(s);
						old =s;
						s->SetModified(); // Damit Variante auch wieder in DB eingetragen wird

						// Damit Varianten auch in die Subkataloge eingetragen werden
						CSubItemEx* pSubcatVariant = s->subitemexroot;
						while (pSubcatVariant) {
							pSubcatVariant->Modified = CUtil::GetModiTime();
							pSubcatVariant = pSubcatVariant->GetNext();
						}

 						GetDocument()->mysubitems.AddTail(s);
						--cntsub;
					}
					if (s) s->SetNext(NULL);
				}
	
				POSITION p = li.GetHeadPosition();
				CItem* item;
				while (p) { 
					item = li.GetAt(p);
					GetDocument()->m_pMListView->insert_newCat(item,1);
					li.GetNext(p);
				}
		
				ar.Close();
				::GlobalUnlock(hmem);

				m_t_cat.SelectDropTarget(NULL);
				m_t_cat.Select(t1,TVGN_CARET);

				GetDocument()->SetModifiedFlag(TRUE);
			}
			return TRUE;
		}
	}
	return FALSE;
}

DROPEFFECT CTabView::OnDragEnter(COleDataObject* pObj, DWORD dwKeyState, CPoint pt) 
{
    return OnDragOver( pObj, dwKeyState, pt );
}

void CTabView::OnDragLeave() 
{
	CView::OnDragLeave();
}

DROPEFFECT CTabView::OnDragOver(COleDataObject* pObj, DWORD dwKeyState, CPoint pt) 
{
	//TRACE( "x = %d, y = %d\n",pt.x , pt.y );
	CPage* pDragPage = NULL;

	UINT uHitTest = TVHT_ONITEM;
	pt.y = pt.y - TABSIZE;
    HTREEITEM hTarget = m_t_cat.HitTest( pt, &uHitTest );
	if (!hTarget) return DROPEFFECT_NONE;
    int img;
	m_t_cat.GetItemImage(hTarget,img,img);
    DROPEFFECT deResult = DROPEFFECT_NONE;
    if ((pObj->IsDataAvailable(m_nIDClipispage))
		)///
    {
		//TRACE("***** 1\n");
		HGLOBAL hmem = pObj->GetGlobalData(m_nIDClipispage);
		CMemFile sf((BYTE*) ::GlobalLock(hmem), ::GlobalSize(hmem));
		CArchive ar(&sf,CArchive::load);
		CPage* pDragPage = new CPage();
		pDragPage->Serialize(ar);
		ar.Close();
		::GlobalUnlock(hmem);




		CPage* droppage = (CPage*) m_t_cat.GetItemData(hTarget);
		ASSERT(droppage);

		if (!IsInsertElem(pDragPage->GetType(), img)) { // Auch wenn kein Ordner -> kein D&D möglich
			return DROPEFFECT_NONE;
		}
		
		// nicht auf alter Position ablegen
		if (droppage->GetIdNr() != pDragPage->GetIdNr()) {
//			if (pDragPage->GetType() != CPage::PT_DIR) {
				
				// Durchlaufe alle Vaterseiten von droppage um sicherzustellen, dass dragpage
				// kein Vaterelement von droppage ist!
				CPage* pTest = droppage;
				while (pTest) {
					if (((CString)pTest->GetIdNr()) == ((CString)pDragPage->GetIdNr())) {
						return DROPEFFECT_NONE;
					}
					pTest = pTest->GetParent();
				}
				

				m_t_cat.SelectDropTarget(hTarget);
				deResult = DROPEFFECT_MOVE;
//			}
		}
    }
    if ((pObj->IsDataAvailable(m_nIDClipisitem))  // sre  17.02.03
		&& (IsInsertElem(I_ITEM, img)) )  //nur Seiten mit Artikel
    {
		//TRACE("***** 2\n");
		m_t_cat.SelectDropTarget(hTarget);
		deResult = DROPEFFECT_MOVE;

//			if( dwKeyState & MK_CONTROL )
//				deResult = DROPEFFECT_COPY;
//			else
    }

    return deResult;	
}

BOOL CTabView::isInsertTarget()
{
	int img;
	if (m_active == IDS_TREE_KATALOG) {
		HTREEITEM t = m_t_cat.GetSelectedItem();
		if (t== NULL) return FALSE;
		m_t_cat.GetItemImage(t,img,img); //keine Produktseite
		if ((img == I_ROOT) || 
			(img == I_INDEX_PAGE) || 
			(img == I_STORE) || 
			(img == I_BLANK))
			return TRUE;
	}
	return FALSE;
}

BOOL CTabView::isEditable()
{
	if (m_active == IDS_TREE_KATALOG) {
		HTREEITEM t = m_t_cat.GetSelectedItem();
		if (t== NULL) return FALSE;
		if (isPage()) {
			CPage* p = (CPage*) m_t_cat.GetItemData(t);
	//		if ((p->GetType() != CPage::PT_ROOT)  && !m_t_cat.ItemHasChildren(t))
			if ((p->GetType() != CPage::PT_ROOT) && 
				(p->GetType() != CPage::PT_DIR) &&		// Ordner,
				(p->GetType() != CPage::PT_FORM) &&		// Formulare,
				(p->GetType() != CPage::PT_INFO))		// Infoseiten dürfen nicht ausgeschnitten werden

				return TRUE;
		}
	}
	return FALSE;   
}

BOOL CTabView::isDeletable() {
	if (m_active == IDS_TREE_KATALOG) {
		HTREEITEM t = m_t_cat.GetSelectedItem();
		if (t== NULL) return FALSE;
		if (isPage()) {
			CPage* p = (CPage*) m_t_cat.GetItemData(t);
			switch (p->GetType()) {
			case CPage::PT_UNDEF: return FALSE;
			case CPage::PT_ROOT: return FALSE;
			case CPage::PT_INDEX: return TRUE;
			case CPage::PT_PRODU: return TRUE;
			case CPage::PT_BLANK: return TRUE;
			case CPage::PT_STORE: return TRUE;
			case CPage::PT_CART: return FALSE;
			case CPage::PT_SEARCH: return FALSE;
			case CPage::PT_LOGINEING: return TRUE;
			case CPage::PT_MESSAGE: return FALSE;
			case CPage::PT_CUSTOMPAGE: return TRUE;
			case CPage::PT_INFO: return TRUE;
			case CPage::PT_FORM: return TRUE;
			case CPage::PT_DIR: return TRUE;
			case CPage::PT_ALTER_ORDER: return TRUE;
			}
		}
		return FALSE;
	} else if (m_active == IDS_TREE_STATISTIK) {
		// Hier kann nichts gelöscht werden
		return FALSE;
	} else if (m_active == IDS_TREE_AUFTRAG) {
		if (isFilterObj()) return TRUE;
		return FALSE;
	//} else if (m_active == IDS_TREE_FILES) {
	// Wird nicht hier behandelt, sondern in CFileTreeCtrl
	//}
	} else if (m_active == IDS_TREE_SUBKATALOG) {
		return FALSE;
	}
	return FALSE;
}



BOOL CTabView::isPage()
{
	HTREEITEM t = m_t_cat.GetSelectedItem();
	if (t== NULL) return FALSE;
	if ( ((CObject*)(m_t_cat.GetItemData(t)))->IsKindOf(RUNTIME_CLASS(CPage)) )
		return TRUE;
	else return FALSE;   
}

BOOL CTabView::isPage(HTREEITEM t)
{
	if (t== NULL) return FALSE;
	if ( ((CObject*)(m_t_cat.GetItemData(t)))->IsKindOf(RUNTIME_CLASS(CPage)) )
		return TRUE;
	else return FALSE;   
}

CKundenFilter* CTabView::isFilterObj()
{
	HTREEITEM t = m_t_auftr.GetSelectedItem();
	if (t== NULL) return FALSE;
	if (m_t_auftr.GetItemData(t) == NULL) return NULL;
	if ( ((CObject*)(m_t_auftr.GetItemData(t)))->IsKindOf(RUNTIME_CLASS(CKundenFilter)) )
		return ((CKundenFilter*) m_t_auftr.GetItemData(t));
	else return NULL;   
}

BOOL CTabView::isUserDataorRoot()
{
	HTREEITEM t = m_t_auftr.GetSelectedItem();
	if (t== NULL) return FALSE;
	if (t == t_userroot) return  TRUE; 
	if (m_t_auftr.GetItemData(t) == NULL) return FALSE;
	if ( ((CObject*)(m_t_auftr.GetItemData(t)))->IsKindOf(RUNTIME_CLASS(CUserData)) )
		return TRUE;
	else return FALSE;   
}

// Frame or Page
BOOL CTabView::isFrame(CFrame::FrameType type)
{
	HTREEITEM t = m_t_cat.GetSelectedItem();
	if (t== NULL) return FALSE;
	if ( ((CObject*)(m_t_cat.GetItemData(t)))->IsKindOf(RUNTIME_CLASS(CFrame)) ) {
	
		// alle Frames sind erlaubt
		if (type == CFrame::FT_UNDEF) return TRUE;

		CFrame* f; 
		f = (CFrame*) m_t_cat.GetItemData(t);
		if (type == f->type) return TRUE;
	}
	return FALSE;   
}

void CTabView::OnDblclkCat(NMHDR* pNMHDR, LRESULT* pResult) 
{
	HTREEITEM t = m_t_cat.GetSelectedItem();
	
	CPoint posMouse;
	GetCursorPos(&posMouse);
	m_t_cat.ScreenToClient(&posMouse);
	TVHITTESTINFO info;	// Benötigt um Klickpunkt zu bestimmen
	info.pt = (POINT) posMouse;
	m_t_cat.HitTest(&info);
	if ( (t != NULL) &&				// Gültiges Item?
		 (info.flags & TVHT_ONITEM) // Nur DblClcks auf den Text oder das Icon davor werden akzeptiert
		)  {
		OnEigenschaften();
		*pResult = 1;
	}
}

void CTabView::OnRclickStat(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CMenu popMenu;
	popMenu.LoadMenu(IDR_CONTEXTMENU_STAT);
	
	CPoint posMouse,posMouseClient;
	GetCursorPos(&posMouse);
	posMouseClient = posMouse;
	m_t_stat.ScreenToClient(&posMouseClient);

	// Select the item that is at the point myPoint.
	UINT uFlags;
	HTREEITEM hItem = m_t_stat.HitTest(posMouseClient, &uFlags);

	if ((hItem != NULL) && (TVHT_ONITEM & uFlags))
	{
	   m_t_stat.Select(hItem, TVGN_CARET);
	}

	popMenu.GetSubMenu(0)->TrackPopupMenu(TPM_RIGHTBUTTON| TPM_LEFTBUTTON ,posMouse.x,posMouse.y,AfxGetMainWnd());
	
	*pResult = 0;
}


void CTabView::OnDblclkSubCat(NMHDR* pNMHDR, LRESULT* pResult) 
{
	HTREEITEM t = m_t_subcat.GetSelectedItem();
	
	CPoint posMouse;
	GetCursorPos(&posMouse);
	m_t_subcat.ScreenToClient(&posMouse);
	TVHITTESTINFO info; // Benötigt um Klickpunkt zu bestimmen
	info.pt = (POINT) posMouse;
	m_t_subcat.HitTest(&info);
	if ( (t != NULL) &&				// Gültiges Item?
		 (info.flags & TVHT_ONITEM) // Nur DblClcks auf den Text oder das Icon davor werden akzeptiert
		)  {
		OnEigenschaftenSub();
		*pResult = 1;
	}
}


void CTabView::OnDblclkStat(NMHDR* pNMHDR, LRESULT* pResult) 
{
	HTREEITEM t = m_t_stat.GetSelectedItem();
	int i;
	m_t_stat.GetItemImage(t,i,i);
	if (i==0) 
		GetDocument()->m_pMListView->showViewStatOrders();
	else if (i==3) 
		GetDocument()->m_pMListView->showViewStatCustomer();
	else if (i==9)
		GetDocument()->m_pMListView->showViewStatSearch();
	else if (i==17)
		GetDocument()->m_pMListView->showViewDownload();
	else if (i==20)
		GetDocument()->m_pMListView->showViewReport();
	else if (i==24)
		GetDocument()->m_pMListView->showViewStatSearchNF();
	else  
		GetDocument()->m_pMListView->showViewStat();
	*pResult = 0;
}

void CTabView::OnDblclkAuftr(NMHDR* pNMHDR, LRESULT* pResult) 
{
	*pResult = 0;
	CKundenFilter *f;
	if (f = isFilterObj()) AnzeigeFilter(f);
	else return;
}



void CTabView::OnRclickCat(NMHDR* pNMHDR, LRESULT* pResult) 
{

	CMenu popMenu;
	popMenu.LoadMenu(IDR_TREEMENU);
	
	CPoint posMouse,posMouseClient;
	GetCursorPos(&posMouse);
	posMouseClient = posMouse;
	m_t_cat.ScreenToClient(&posMouseClient);

	// Select the item that is at the point myPoint.
	UINT uFlags;
	HTREEITEM hItem = m_t_cat.HitTest(posMouseClient, &uFlags);

	if ((hItem != NULL) && (TVHT_ONITEM & uFlags))
	{
	   m_t_cat.Select(hItem, TVGN_CARET);
	}

	popMenu.GetSubMenu(0)->TrackPopupMenu(TPM_RIGHTBUTTON| TPM_LEFTBUTTON ,posMouse.x,posMouse.y,AfxGetMainWnd());
	
	*pResult = 0;

}

void CTabView::OnEigenschaftenKunde() 
{
}


void CTabView::OnFilterKundeNeu() 
{
	CKundenFilter *f = new CKundenFilter();
	CKundenFilterDlg kfdlg(f);

	if (IDOK == kfdlg.DoModal()) {

		GetDocument()->mykfilter.AddHead(f);
		int img = 15;
		m_t_auftr.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
			f->name,img,img,0,0,(long)f,t_userroot,TVI_FIRST);
		GetDocument()->SetModifiedFlag(TRUE);
		LRESULT result;
		OnSelchangeAuftrag(NULL,&result);
		m_t_auftr.RedrawWindow();
	} else
		delete f;

}



#include "DynDialogEx.h"

void CTabView::ShowDlgAlterOrder(CPage* p) {
	CAlterOrderProp AlterOrderProp;
	AlterOrderProp.v_schritt1 = p->GetTemplate();
	AlterOrderProp.v_schritt2 = p->GetIcon();
	AlterOrderProp.v_schritt4 = p->GetPicture();
	CString descr = p->GetDescription();

	int pos = 0;
	int next = 0;
	next = descr.Find("|",pos);

	AlterOrderProp.m_mailhaendler = descr.Mid(pos,next-pos);
	CString mailhaendler = AlterOrderProp.m_mailhaendler; //für Vergleich

	pos = ++next;
	next = descr.Find("|",pos);
	AlterOrderProp.m_mailkunde = descr.Mid(pos,next-pos);
	CString mailkunde = AlterOrderProp.m_mailkunde;  //für Vergleich

	pos = ++next;
	next = descr.Find("|",pos);
	AlterOrderProp.m_betreff = descr.Mid(pos,next-pos);
	pos = ++next;
	next = descr.Find("|",pos);

	AlterOrderProp.m_actiontempl =descr.Mid(pos,next-pos);
	CString actiontempl = AlterOrderProp.m_actiontempl;

 	if (AlterOrderProp.DoModal() == IDOK) {

		p->setTemplate(AlterOrderProp.v_schritt1);
		p->SetIcon(AlterOrderProp.v_schritt2);
		p->setPicture(AlterOrderProp.v_schritt4); //missbraucht für zweites Template

		p->setDescription(AlterOrderProp.m_mailhaendler + "|" + 
		AlterOrderProp.m_mailkunde +  "|" +
		AlterOrderProp.m_betreff +  "|" +
		AlterOrderProp.m_actiontempl  +  "|"); 

		if ((AlterOrderProp.m_mailhaendler != mailhaendler)  ||
				!CExtFileObj::FindFile(mailhaendler)) { //hat sich die Datei geändert ?
			CExtFileObj::RemoveExtFile(mailhaendler);
			CExtFileObj *ef = new CExtFileObj();
			ef->SetFile(AlterOrderProp.m_mailhaendler);
			pISTOOLDOC->myextfiles.AddTail(ef);
		}

		if ((AlterOrderProp.m_mailkunde != mailkunde)  ||
				!CExtFileObj::FindFile(mailkunde)) { //hat sich die Datei geändert ?
			CExtFileObj::RemoveExtFile(mailkunde);
			CExtFileObj *ef = new CExtFileObj();
			ef->SetFile(AlterOrderProp.m_mailkunde);
			pISTOOLDOC->myextfiles.AddTail(ef);
		}

		if ((AlterOrderProp.m_actiontempl != actiontempl) ||
				!CExtFileObj::FindFile(actiontempl)) { //hat sich die Datei geändert ?
			CExtFileObj::RemoveExtFile(actiontempl);
			CExtFileObj *ef = new CExtFileObj();
			ef->SetFile(AlterOrderProp.m_actiontempl);
			pISTOOLDOC->myextfiles.AddTail(ef);
		}

		pISTOOLDOC->SetModifiedFlag(TRUE);
	}
}

void CTabView::OnEigenschaften() 
{
	HTREEITEM t1;
	t1 = m_t_cat.GetSelectedItem();
	if (isPage()) {
		CPage *p = (CPage*) m_t_cat.GetItemData(t1);
		if (p->GetType() == CPage::PT_DIR) {
			p->setTemplate(""); //Template
			CString strEditBuf(_T(p->GetTitleText()));
			CDynDialogEx dlg(this);		//create the dynamic dialog, using this as parent window
			dlg.SetWindowTitle(_T("Ordner umbenennen"));
			//dlg.SetDlgRectangle(CRect(100,100,200,260));
			CRect rect = CRect(5,5,165,17);
			//dlg.InitInputBox((void*)&strEditBuf, true /*einzeilig*/);
			dlg.AddDlgControl(_T("EDIT"), _T(""), 
				STYLE_EDIT, 
				EXSTYLE_EDIT, 
				&rect, 
				(void*)&strEditBuf);
			if (dlg.DoModal() == IDOK) {
				p->SetTitel(strEditBuf);
				m_t_cat.SetItemText(t1, strEditBuf);
				GetDocument()->SetModifiedFlag();
			}
			return;
			
		}
		if ((p->GetIntIdNr()==CPage::DPT_LOGINOK) || (p->GetIntIdNr()==CPage::DPT_LOGINERR)) {
			// login ok, Login Fehler
			CLoginProp LoginProp(p,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
			LoginProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
			if (LoginProp.DoModal() == IDOK) {
					GetDocument()->SetModifiedFlag(TRUE);
			}
		} else if (p->GetIntIdNr()==CPage::DPT_LOGINEING) { //Login Eingang
			CLoginProp LoginProp(p,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
			LoginProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
			if (LoginProp.DoModal() == IDOK) {
					GetDocument()->SetModifiedFlag(TRUE);
			}
		} else if (p->GetIntIdNr()==CPage::DPT_AGB) { //Bestellhinweise
			CSonderSeite4Prop Seite4(p,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
			Seite4.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
			if (Seite4.DoModal() == IDOK) {
					GetDocument()->SetModifiedFlag(TRUE);
			}
		} else if (p->GetIntIdNr()==CPage::DPT_BESTELLLISTE) { //Bestellliste
			CSonderSeite5Prop Seite5(p,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
			Seite5.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
			if (Seite5.DoModal() == IDOK) {
					GetDocument()->SetModifiedFlag(TRUE);
			}
		} else if (p->GetIntIdNr()==CPage::DPT_CART) { //Warenkorb
			CFrame *f = CUtil::GetFrame(CPage::PageType::PT_CART);
			CCartProp CartProp(f,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
			CartProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
			if (CartProp.DoModal()== IDOK) {
	 			m_t_cat.SetItemText(t1,f->GetDescription());
				p->setTemplate(f->GetTemplate());
				p->setPicture(f->GetAltCartTempl()); //missbraucht für zweites Template
				GetDocument()->SetModifiedFlag(TRUE);
			}
		} else if (p->GetIntIdNr()==CPage::DPT_SEARCH) { //Suche
			CFrame *f = CUtil::GetFrame(CPage::PageType::PT_SEARCH);
			CSearchProp SearchProp(f,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
			SearchProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
			if (SearchProp.DoModal() == IDOK) {
	 			m_t_cat.SetItemText(t1,f->GetDescription());
				p->setTemplate(f->GetTemplate());
				p->SetIcon(f->GetTemplMerchAck());
				p->setPicture(f->GetTemplCustAck()); //missbraucht für zweites Template
				GetDocument()->SetModifiedFlag(TRUE);
			}
		} else if (p->GetType()==CPage::PageType::PT_MESSAGE) { // Message
			CFrame *f = CUtil::GetFrame(CPage::PageType::PT_MESSAGE);
			CMessageProp MessageProp(f,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
			MessageProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
 			if (MessageProp.DoModal() == IDOK) {
 				m_t_cat.SetItemText(t1,f->GetDescription());
				p->setTemplate(f->GetTemplate());
				p->setPicture(f->GetTemplCustAck()); //missbraucht für zweites Template
				GetDocument()->SetModifiedFlag(TRUE);
			}
		} else if (p->GetType()==CPage::PageType::PT_FORM) { //Message
			CSeiteFormularSheet ps(IDS_SEITE_FORMULAR_CAPTION);
			ps.form_page = p;
			POSITION pos = (GetDocument()->myforms).GetHeadPosition();
			while (pos) {
				CFormObj* pf = (GetDocument()->myforms).GetAt(pos);
				if ((CString)p->GetIdNr() == (CString) pf->GetPageRef()) {
					if (pf->rtype == CFormObj::CResultState::CR_POSITIVE)
						ps.positive_form = pf;
					else 
						ps.negative_form = pf;
				}
				(GetDocument()->myforms).GetNext(pos);
			}

			ps.m_pdoc = (CIstoolDoc*) GetDocument();
			ps.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
			if (ps.DoModal() == IDOK) {
					m_t_cat.SetItemText(t1,ps.m_fpage1->m_name);
					GetDocument()->SetModifiedFlag(TRUE);
			}
		} else if (p->GetIntIdNr()==CPage::DPT_ALTER_ORDER) { // Alternatives Check Out
			CTabView::ShowDlgAlterOrder(p);
		} else { //normale Seite
			CSeiteSheet PageDlg(p); 
			PageDlg.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
			if (PageDlg.DoModal() == IDOK) {
				m_t_cat.SetItemText(t1,p->GetTitleText());
				GetDocument()->SetModifiedFlag(TRUE);
			}
		}
    }
	else 
		if (isFrame() ) {
			t1 = m_t_cat.GetSelectedItem();
			CFrame* f= (CFrame*) m_t_cat.GetItemData(t1);
			if (f->type == CFrame::FT_ORDER) {
				COrderProp OrderProp(f,GetDocument(),IDS_PROPSHT_CAPTION);
				OrderProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
				if (OrderProp.DoModal() == IDOK) {
	 				m_t_cat.SetItemText(t1,f->GetDescription());
					GetDocument()->SetModifiedFlag(TRUE);
				}
			} else if (f->type == CFrame::FT_HAENDLER) {
				// do nothing 	
				
				/* } else if (f->type == CFrame::FT_SEARCH) {
				CSearchProp SearchProp(f,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
				SearchProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
				if (SearchProp.DoModal() == IDOK) {
	 				m_t_cat.SetItemText(t1,f->GetDescription());
					GetDocument()->SetModifiedFlag(TRUE);
				}
			} else if (f->type == CFrame::FT_MESSAGE) {
				CMessageProp MessageProp(f,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
				MessageProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
				if (MessageProp.DoModal() == IDOK) {
	 				m_t_cat.SetItemText(t1,f->GetDescription());
					GetDocument()->SetModifiedFlag(TRUE);
				} */

			} else { // Navigation
				CCartProp CartProp(f,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
				CartProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
				if (CartProp.DoModal()== IDOK) {
	 				m_t_cat.SetItemText(t1,f->GetDescription());
					GetDocument()->SetModifiedFlag(TRUE);
				}
			}
		}
}


void CTabView::OnEigenschaftenSub() 
{
	HTREEITEM t1;
	t1 = m_t_subcat.GetSelectedItem();
	CPage *p = (CPage*) m_t_subcat.GetItemData(t1);
    int i = p->GetIntIdNr();
	if ((i == CPage::DPT_CART) ||
		(i == CPage::DPT_MESSAGE) ||
		(i == CPage::DPT_BESTELLLISTE))
	{
		CPageDlgSub_wk PageDlg(p,GetDocument()); 
		PageDlg.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
		if (PageDlg.DoModal() == IDOK) {
			GetDocument()->SetModifiedFlag(TRUE);
			walk_tree_check(0,m_t_subcat,0,1);
		}
	} else if (i == CPage::DPT_SEARCH) {
		CPageDlgSub_3P PageDlg(p,GetDocument()); 
		PageDlg.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
		if (PageDlg.DoModal() == IDOK) {
			GetDocument()->SetModifiedFlag(TRUE);
			walk_tree_check(0,m_t_subcat,0,1);
		}
	} else if (i == CPage::DPT_ALTER_ORDER) {
		CPageDlgSub_3P PageDlg(p,GetDocument()); 
		PageDlg.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
		if (PageDlg.DoModal() == IDOK) {
			GetDocument()->SetModifiedFlag(TRUE);
			walk_tree_check(0,m_t_subcat,0,1);
		}
	} else {
		CSeiteSubSheet PageDlgSub(p); 
		PageDlgSub.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
		if (PageDlgSub.DoModal() == IDOK) {
			m_t_subcat.SetItemText(t1,p->GetTitleTextSub());
			GetDocument()->SetModifiedFlag(TRUE);
			walk_tree_check(0,m_t_subcat,0,1);
		}
	}
}

void CTabView::DeleteItemsFromPage(CPage* pPage, int &nOutDeletedItems) {
	/*  Hier werden die Adressen gelöschte Verknüpfungen gespeichert.
		Dadurch kann verhindert werden, dass auf schon gelöschte Objekte
		zugegriffen wird.
		Dieser Fehler kann auftreten, wenn Artikel und ihre Verknüpfungen 
		auf derselben Seite liegen. */
	CMap<int, int, BOOL, BOOL> deletedObjs;
	while (CItem *pItem = pPage->GetItem()) {
		BOOL btemp;
		if (!deletedObjs.Lookup((int)pItem,btemp)) { /* Objekt noch nicht gelöscht? */
			if(pItem->GetPrev()) (pItem->GetPrev())->SetNext(pItem->GetNext());
			if(pItem->GetNext()) (pItem->GetNext())->SetPrev(pItem->GetPrev());
			//Falls Anfang der Liste Verweis auf nächste Artikel in Seite eintragen
			if (!pItem->GetPrev()) {
				pPage->SetItem(pItem->GetNext());
			}
		
			// do deletion
			CIstoolDoc* d = GetDocument();
			CItemList &l = GetDocument()->myitems;
			POSITION p = l.Find(pItem);

			if (!pItem->linkobj)  pItem->DeleteLinks(d,&deletedObjs); //evtl. Verknüpfungen löschen
	
			delete pItem; // Deletion avoids memory leak.
			nOutDeletedItems++;
			l.RemoveAt(p);
		}
	}
}

// Löscht eine Seite inkl. aller Unterseiten und Artikel
void CTabView::DeletePageRecursive(int nPageID, int &nOutDeletedPages, int &nOutDeletedItems, int &nOutDeletedFormObjs) {
	CPageList &pages = GetDocument()->mypages;
	
	POSITION delpos = NULL;
	CPage* delpage = NULL;
	POSITION pos = pages.GetHeadPosition();
	// Unterseiten löschen
	while (pos) {
		BOOL bRestart = FALSE;
		CPage* cp = pages.GetAt(pos);
		if (cp->GetIntIdNr() == nPageID) {
			delpos = pos;
			delpage = cp;
		} else if (atoi(cp->GetPageRef()) == nPageID) {
			DeletePageRecursive(cp->GetIntIdNr(), nOutDeletedPages, nOutDeletedItems, nOutDeletedFormObjs);
			// Falls was gelöscht wurde: nochmal von vorne anfangen.
			bRestart = TRUE;
		} 
		
		if (bRestart) {
			pos = pages.GetHeadPosition();
		}else {
			pages.GetNext(pos);
		}
	}

	ASSERT(delpos && delpage);

	// Artikel löschen
	DeleteItemsFromPage(delpage, nOutDeletedItems);
	
	// FormObjs löschen
	{
		//zugehörige Formdefinitionen löschen
		// weil pos sich ändern kann 2 mal durchlaufen
		if (!((CString)delpage->GetIdNr()).IsEmpty()) {
			if (delpage->GetIntIdNr() >= START_FORM_PAGE) {
				CFormObjList &f = GetDocument()->myforms;
				//erste
				POSITION pos = f.GetHeadPosition();
				while(pos) {
					CFormObj *fo =  f.GetAt(pos);
					if (strcmp(fo->GetPageRef(),delpage->GetIdNr()) == 0) {
						f.RemoveAt(pos);
						delete fo;
						break;
					}
					f.GetNext(pos);
				}
				//zweite
				pos = f.GetHeadPosition();
				while(pos) {
					CFormObj *fo =  f.GetAt(pos);
					if (strcmp(fo->GetPageRef(),delpage->GetIdNr()) == 0) {
						f.RemoveAt(pos);
						delete fo;
						break;
					}
					f.GetNext(pos);
				}
			}
		}
	}

	// Seite löschen
	delete delpage;
	pages.RemoveAt(delpos);
	nOutDeletedPages++;
}

#include "istoolrvsubkat.h"

BOOL CTabView::DeletePage(CPage *pPage) {
	if (!pPage) return FALSE;

	BOOL bNotEmpty = FALSE;
			
	if (pPage->GetItem()) bNotEmpty |= TRUE;
	
	if (!bNotEmpty) { 
		POSITION pos = pISTOOLDOC->mypages.GetHeadPosition();
		while (pos) {
			CPage* p = pISTOOLDOC->mypages.GetAt(pos);
			if (p->GetParent() == pPage) {
				bNotEmpty |= TRUE;
				break;
			}
			pISTOOLDOC->mypages.GetNext(pos);
		}
	}

	int nPageID = pPage->GetIntIdNr();

	if (bNotEmpty && !nPageID) {
		AfxMessageBox("Die Startseite ist nicht leer.\nLöschen nicht möglich.");
		return FALSE;
	}
	
	CString strMsg = "Diese Seite ist nicht leer!\nMöchten Sie diese Seite inklusive der enthalten Seiten und Artikel löschen?";
	if (bNotEmpty) {
		// Seite nicht leer, also nachfragen, ob rekursiv gelöscht werden soll.
		if (AfxMessageBox(strMsg, MB_YESNO) != IDYES) return FALSE;
	}

	// Sheeet deaktivieren
	CItemSheet *propSheet;
	CArtikelOptionenView* pView = GetDocument()->m_pRightView->m_pArtikelView;
	if (pView) {
		propSheet = pView->UpdatePropSheet(0,0,EDIT_NO_OPERATION,NULL);
		if (propSheet) {
			propSheet->SetTitle("Kein Artikel selektiert");		
			// Auch beim Subitem NULL als CItem eintragen, da sonst ungültiger Pointer!
			CIstoolRVSubkat* pViewSubkat = (CIstoolRVSubkat*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWSUBKAT);
			if (pViewSubkat) ((CIstoolRVSubkat*) pViewSubkat)->UpdatePropSheet(0, 0, 0, NULL, NULL);
		}
	}

	// Löschen erfolgt in DeletePageRecursive
	int nDeletedPages = 0, nDeletedItems = 0, nDeletedFormObjs = 0;
	DeletePageRecursive(nPageID, nDeletedPages, nDeletedItems, nDeletedFormObjs);

	return TRUE;
}

void CTabView::OnEditDelete() 
{
	CWaitCursor w;
	if (m_active == IDS_TREE_KATALOG) {
		if (AfxMessageBox("Möchten Sie die ausgewählte Seite wirklich löschen?", MB_YESNO) != IDYES) return; 
		HTREEITEM t1 = m_t_cat.GetSelectedItem();

		if ( ((CObject*)(m_t_cat.GetItemData(t1)))->IsKindOf(RUNTIME_CLASS(CPage)) ) {
			CPage* pp = (CPage*) m_t_cat.GetItemData(t1);
			if (pp) {
				if (DeletePage(pp)) {
					SubCatDirtyFlag = TRUE;
					neue_loginseiten_erlauben = true;
					
					// Kompletten Treeview neu aufbauen
					m_t_cat.DeleteAllItems();
					pISTOOLDOC->UpdateAllViews(NULL, 0, NULL);

					// Es ist eine neues Element selektiert (oder auch nicht)
					t1 = m_t_cat.GetSelectedItem();
					if (t1) {
						pp = (CPage*) m_t_cat.GetItemData(t1);
						if (pp->IsKindOf( RUNTIME_CLASS(CPage))) 
							// Es wird eine neue Seite angezeigt
							GetDocument()->m_pMListView->showViewCat(pp);
						else 
							GetDocument()->m_pMListView->showViewEmpty();
					} else {
						GetDocument()->m_pMListView->showViewEmpty();
					}
					GetDocument()->SetModifiedFlag(TRUE);
				}
			}
		}
	} else if (m_active == IDS_TREE_AUFTRAG) {		
		HTREEITEM t1 = m_t_auftr.GetSelectedItem();
		if ( ((CObject*)(m_t_cat.GetItemData(t1)))->IsKindOf(RUNTIME_CLASS(CKundenFilter)) ) {
			if (AfxMessageBox("Möchten Sie den ausgewählten Filter wirklich löschen?", MB_YESNO) != IDYES) return; 
			CKundenFilter *f = isFilterObj();
			m_t_auftr.DeleteItem(t1);
			// Filter aus Liste entfernen
			POSITION p = GetDocument()->mykfilter.Find(f);
			GetDocument()->mykfilter.RemoveAt(p);
			delete f;
			GetDocument()->SetModifiedFlag(TRUE);
		}
	} else if (m_active == IDS_TREE_FILES) {
		m_t_files.OnEditDelete();
	}
}



void CTabView::OnEditCut() 
{
	// nur Blätter
	HTREEITEM t1 = m_t_cat.GetSelectedItem();
//    if( m_t_cat.ItemHasChildren(t1) ) return;

    CPage* pp = (CPage*) m_t_cat.GetItemData(t1);

	COleDataSource*	pSource = new COleDataSource();
	CSharedFile	sf(GMEM_MOVEABLE|GMEM_DDESHARE|GMEM_ZEROINIT);
	CArchive ar(&sf,CArchive::store);
	pp->Serialize(ar);
	ar.Close();

	HGLOBAL hMem = sf.Detach();
	if (!hMem) return;
	pSource->CacheGlobalData(m_nIDClipispage, hMem);
	pSource->SetClipboard();
	
	m_t_cat.DeleteItem(t1);
	CPageList &l = GetDocument()->mypages;

	POSITION p = l.Find(pp);
	l.RemoveAt(p);
	delete pp; // Deletion avoids memory leak.
	SubCatDirtyFlag = TRUE;

	neue_loginseiten_erlauben = true;
	walk_tree_check(0,m_t_cat,0);

	// Es ist eine neues Element selektiert
	t1 = m_t_cat.GetSelectedItem();
	pp = (CPage*) m_t_cat.GetItemData(t1);
	if (pp->IsKindOf( RUNTIME_CLASS(CPage))) 
		// Es wird eine neue Seite angezeigt
		GetDocument()->m_pMListView->showViewCat(pp);
	else 
		GetDocument()->m_pMListView->showViewEmpty();

//	GetDocument()->UpdateAllViews(NULL);
	GetDocument()->SetModifiedFlag(TRUE);
}

void CTabView::OnEditPaste() 
{
   	COleDataObject	obj;

	if (!obj.AttachClipboard()) return;

	if (!obj.IsDataAvailable(m_nIDClipispage)) return;

	HGLOBAL hmem = obj.GetGlobalData(m_nIDClipispage);
	CMemFile sf((BYTE*) ::GlobalLock(hmem), ::GlobalSize(hmem));
	CArchive ar(&sf,CArchive::load);
	CPage* x = new CPage; //TODO
	x->Serialize(ar);
	x->SetModified();
	ar.Close();
	::GlobalUnlock(hmem);

	if (!CPage::extra_attrib_name.IsEmpty()) {
			// Benutzerdefinierte Felder CPageEx, Namen sind bei CPage gespeichert
			CPageEx* pe = x->pageexroot;
			while (pe) { // für alle Subkataloge
				POSITION  pad = pe->extra_attrib_data.GetHeadPosition();
				while(pad) {
					CCatAttribData *ad = pe->extra_attrib_data.GetAt(pad);
					POSITION pan = CPage::extra_attrib_name.GetHeadPosition();
					while (pan) {
						CCatAttribName *an = CPage::extra_attrib_name.GetAt(pan);
						if (ad->name == an->name) {
							ad->Setup(an);
							break;
						}
						CPage::extra_attrib_name.GetNext(pan);
				}
				pe->extra_attrib_data.GetNext(pad);
			}	
			pe = pe->next;
		}
       	// Benutzerdefinierte Felder CPage
		POSITION pad = x->extra_attrib_data.GetHeadPosition();
		while (pad) {
			CCatAttribData *ad = x->extra_attrib_data.GetAt(pad);
			POSITION pan = CPage::extra_attrib_name.GetHeadPosition();
			while (pan) {
				CCatAttribName *an = CPage::extra_attrib_name.GetAt(pan);
				if (ad->name == an->name) {
					ad->Setup(an);
					break;
				}
				CPage::extra_attrib_name.GetNext(pan);
			}
			x->extra_attrib_data.GetNext(pad);
		}	
	}


	HTREEITEM t1 = m_t_cat.GetSelectedItem();
    int img;
	m_t_cat.GetItemImage(t1,img,img);
	if (!IsInsertElem(x->GetType(), img)) { //keine Produktseite oder Ordner
		return;
	}

	CItem*  first = GetDocument()->GetFirstPageItem(x->GetIdNr());
	x->SetItem(first);


	CPage* y = (CPage*)m_t_cat.GetItemData(t1);

	x->SetParent(y);
	x->setPageRef(y->GetIdNr());
    // neue ID vergeben, falls ID schon vorhanden !
	CString IdStr;
	GetDocument()->GetPageId(x);

	GetDocument()->mypages.AddTail(x);

    POSITION p = GetDocument()->mypages.GetHeadPosition();
	CPage* page;
	while (p) { 
		page = GetDocument()->mypages.GetAt(p);
		if (strcmp(page->GetPageRef(),x->GetIdNr()) == 0){
				page->SetParent(x);
		}
		GetDocument()->mypages.GetNext(p);
	}
	int pic = x->GetType(); 
	t1 = m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
		x->GetTitleText(),pic,pic,0,0,(long)x,t1,TVI_LAST);
	walk_tree_install(m_t_cat,t1,x->GetIdNr());

	GetDocument()->SetModifiedFlag(TRUE);
	m_t_cat.Expand(t1,TVE_EXPAND);
    return;
}

void CTabView::OnUpdateEditCopy(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(FALSE); //kopieren vorerst nicht möglich
}

void CTabView::OnUpdateEditCut(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(isEditable());
}

void CTabView::OnUpdateEditDelete(CCmdUI* pCmdUI) 
{
	if (m_active == IDS_TREE_FILES) {
		m_t_files.OnUpdateEditDelete(pCmdUI);
	} else {
		pCmdUI->Enable(isDeletable());
	}
}

void CTabView::OnUpdateEditPaste(CCmdUI* pCmdUI) 
{
   	COleDataObject	obj;
	pCmdUI->Enable(isInsertTarget() && obj.AttachClipboard()
				    && obj.IsDataAvailable(m_nIDClipispage));
}

/*
    Verschieben der ausgewählten Katalogseite im Baum um eine Position nach oben
    Informationsseiten werden besonders behandelt
*/
void CTabView::OnSeiteNachOben()
{
	HTREEITEM t1 = m_t_cat.GetSelectedItem();

    if (isPage()) {   // nur für Page-Objekte

   	    CPage* p_akt = (CPage*) m_t_cat.GetItemData(t1);  // aktuelle Seite

        if ( HTREEITEM t3 = m_t_cat.GetPrevSiblingItem( t1) ) {  // Nur wenn Vorgänger vorhanden


            CPage* p_vor = (CPage*) m_t_cat.GetItemData(t3);  // Vorgänger Page für mypages und Page Prev/Next im Katalog
			p_vor->SetModified();
			p_akt->SetModified();

            // Ebene im Tree ermitteln
            HTREEITEM t2 = m_t_cat.GetParentItem(t1);         // Ebene ermitteln

            if (t2) {   // irgendwo in den Weiten des Kataloges....
                // Seiten im Katalog verschieben

                CPage* p_vor2;

                p_vor2 = p_vor->GetPrev();         // der Vorgänger hat auch einen Vorgänger?

                CPage* p_nach = p_akt->GetNext();  // Nachfolger (falls vorhanden)

                p_vor->SetNext(p_akt->GetNext());  // Vorgängerseite bekommt den Nachfolger der aktuellen Seite die nach oben geschoben wird
                p_akt->SetPrev(p_vor->GetPrev());  // aktuelle Seite bekommt den Vorgänger des Vorgängers
                p_vor->SetPrev(p_akt);             // Vorgängerseite bekommt aktuelle Seite als Vorgänger
                p_akt->SetNext(p_vor);             // aktuelle Seite bekommt ehemaligen Vorgänger als Nachfolger

                if (p_vor2) {
                    p_vor2->SetNext(p_akt);        // aktuelle Seite beim Vorgänger des Vorgängers eintragen
                }

                if (p_nach) {  // es gibt einen Nachfolger?
                    p_nach->SetPrev(p_vor);        // der Nachfolger bekommt den Vorgänger der aktuellen Seite als Vorgänger
                }
            }

            // Aktualisierung in mypages nur, wenn der Vorgänger im Baum eine Page ist, 
            // sonst nur den Baum aktualisieren
            if (isPage(t3)) {  // Wieder ein CPage-Objekt
                // Reihenfolge in mypages aendern
                POSITION akt =  ((CIstoolDoc *)GetDocument())->mypages.Find(p_akt);
                ((CIstoolDoc *)GetDocument())->mypages.RemoveAt(akt);               // aktuelle Seite in Mypages gelöscht
                POSITION vor = ((CIstoolDoc *)GetDocument())->mypages.Find(p_vor);
                ((CIstoolDoc *)GetDocument())->mypages.InsertBefore(vor,p_akt);     // aktuelle Seite in Mypages neu eingefügt
            }

            // Anzeige in der Oberfläche aktualisieren
            m_t_cat.DeleteItem(t1);                 // zu verschiebende Seite aus Tree löschen

            // zu verschiebende Seite neu einfügen
            if ((t3 = m_t_cat.GetPrevSiblingItem(t3)) == 0) { // evtl. 2. Vorgänger?
                // InsertItem fügt ein an erster Stelle (kein 2. Vorgänger)
                int pic = p_akt->GetType(); 
                t1 = m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
                        p_akt->GetTitleText(),pic,pic,0,0,(long)p_akt,t2,TVI_FIRST);
            }
            else
            {
                // InsertItem fügt hinter dem zweiten Vorgänger ein!
                int pic = p_akt->GetType(); 
    		    t1 = m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
	    			    p_akt->GetTitleText(),pic,pic,0,0,(long)p_akt,t2,t3);
            }

            // Baum (falls notwendig) neu aufbauen
            walk_tree_install(m_t_cat,t1,p_akt->GetIdNr());

            // eingefügtes Element wieder selektieren
            m_t_cat.SelectItem(t1);  
            GetDocument()->SetModifiedFlag(TRUE);

        }   // Ende Vorgänger vorhanden
    }   // Ende if isPage()
}

void CTabView::OnUpdateSeiteNachOben(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(isPage());
}


/*
    Verschieben der ausgewählten Katalogseite im Baum um eine Position nach unten
    Informationsseiten werden besonders behandelt
*/
void CTabView::OnSeiteNachUnten()
{
	HTREEITEM t1 = m_t_cat.GetSelectedItem();

    if (isPage()) {   // nur für Page-Objekte

   	    CPage* p_akt = (CPage*) m_t_cat.GetItemData(t1);  // aktuelle Seite

        if ( HTREEITEM t3 = m_t_cat.GetNextSiblingItem( t1) ) {   // Nur wenn Nachfolger vorhanden

            CPage* p_nach = (CPage*) m_t_cat.GetItemData(t3); // Nachfolgerseite für mypages und Page Prev/Next im Katalog
			p_nach->SetModified();
			p_akt->SetModified();

            // Ebene im Tree ermitteln
            HTREEITEM t2 = m_t_cat.GetParentItem(t1);         // Ebene ermitteln

            if (t2) {
                // Seiten im Katalog verschieben

                CPage* p_nach2;

                p_nach2 = p_nach->GetNext();              // der Nachfolger hat auch einen Nachfolger?

                CPage* p_vor = p_akt->GetPrev();              // Vorgänger (falls vorhanden)

                p_nach->SetPrev(p_akt->GetPrev());  // Nachfolgeseite bekommt den Vorgänger der aktuellen Seite die nach unten geschoben wird
                p_akt->SetNext(p_nach->GetNext());  // aktuelle Seite bekommt den Nachfolger des Nachfolger
                p_nach->SetNext(p_akt);             // Nachfolger bekommt aktuelle Seite als Nachfolger
                p_akt->SetPrev(p_nach);             // aktuelle Seite bekommt ehemaligen Nachfolger als Vorgänger

                if (p_nach2) {
                    p_nach2->SetPrev(p_akt);         // aktuelle Seite beim Nachfolger des Nachfolger eintragen
                }

                if (p_vor) {  // es gibt einen Vorgänger?
                    p_vor->SetNext(p_nach);          // der Vorgänger bekommt den Nachfolger der aktuellen Seite als Nachfolger
                }

            }

            // Verschieben in mypages nur, wenn der Nachfolger im Baum eine Page ist, 
            // sonst nur den Baum aktualisieren
            if (isPage(t3)) {  // Wieder ein CPage-Objekt
                // Reihenfolge in mypages aendern
                POSITION akt =  ((CIstoolDoc *)GetDocument())->mypages.Find(p_akt);
                ((CIstoolDoc *)GetDocument())->mypages.RemoveAt(akt);               // aktuelle Seite in Mypages gelöscht
                POSITION nach = ((CIstoolDoc *)GetDocument())->mypages.Find(p_nach);
                ((CIstoolDoc *)GetDocument())->mypages.InsertAfter(nach,p_akt);     // aktuelle Seite in Mypages neu eingefügt
            }

            // Anzeige in der Oberfläche aktualisieren
            m_t_cat.DeleteItem(t1);                 // zu verschiebende Seite aus Tree löschen

            // InsertItem fügt hinter dem Nachfolger wieder ein!
            int pic = p_akt->GetType(); 
    	    t1 = m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
	    		    p_akt->GetTitleText(),pic,pic,0,0,(long)p_akt,t2,t3);

            // Baum (falls notwendig) neu aufbauen
            walk_tree_install(m_t_cat,t1,p_akt->GetIdNr());

            // eingefügtes Element wieder selektieren
            m_t_cat.SelectItem(t1);  
            GetDocument()->SetModifiedFlag(TRUE);

        }  // Ende  Nachfolger?
    }   // Ende if isPage()
}

void CTabView::OnUpdateSeiteNachUnten(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(isPage());
}

void CTabView::OnSchnellansicht() 
{
	HTREEITEM t1 = m_t_cat.GetSelectedItem();
	if (!t1) return;

	// Neu seit: HTMLEditor
	pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
	// Ende neu

	CPage* pp = (CPage*) m_t_cat.GetItemData(t1);
	CString IdNr = pp->GetIdNr();

	CSchnellansicht sa(GetDocument());
	sa.Seite(IdNr);
}

void CTabView::OnUpdateSchnellansicht(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(isPage());
}

void CTabView::OnUpdateNeu(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(isPage());
}

void CTabView::OnUpdateEigenschaften(CCmdUI* pCmdUI) 
{
	BOOL x = GetDocument()->m_DocIsOpen;
	pCmdUI->Enable(GetDocument()->m_DocIsOpen);
}

void CTabView::OnRclickAuftr(NMHDR* pNMHDR, LRESULT* pResult) 
{

	CMenu popMenu;
	popMenu.LoadMenu(IDR_AUFTRMENU2);
	
	CPoint posMouse,posMouseClient;
	GetCursorPos(&posMouse);
	posMouseClient = posMouse;
	m_t_auftr.ScreenToClient(&posMouseClient);

	// Select the item that is at the point myPoint.
	UINT uFlags;
	HTREEITEM hItem = m_t_auftr.HitTest(posMouseClient, &uFlags);

	if ((hItem != NULL) && (TVHT_ONITEM & uFlags))
	{
	   m_t_auftr.Select(hItem, TVGN_CARET);
	}
	HTREEITEM t = m_t_auftr.GetSelectedItem();
	int i;
	m_t_auftr.GetItemImage(t,i,i);
	
	if (i==0) { // Aufträge
//		popMenu.GetSubMenu(1)->TrackPopupMenu(TPM_RIGHTBUTTON| TPM_LEFTBUTTON ,posMouse.x,posMouse.y,AfxGetMainWnd());
	} else { //Kunden und Filter
		popMenu.GetSubMenu(0)->TrackPopupMenu(TPM_RIGHTBUTTON| TPM_LEFTBUTTON ,posMouse.x,posMouse.y,AfxGetMainWnd());
	}
	*pResult = 0;

}	

void CTabView::OnAuftrEditDelete()
{}



void CTabView::AnzeigeFilter(CKundenFilter *f)
{
	CKundenFilterDlg kfdlg(f);

	if (IDOK == kfdlg.DoModal()) {
		LRESULT result;
		OnSelchangeAuftrag(NULL,&result);
		GetDocument()->SetModifiedFlag(TRUE);
		HTREEITEM t = m_t_auftr.GetSelectedItem();
		m_t_auftr.SetItemText(t,f->name);
	}
}


void CTabView::OnTreeNeuKatalogseite() 
{
	int n,n1;
	CString IdStr;

	// Eingangsseite
	if ((GetDocument()->mypages).IsEmpty()) {
		// NewTree();  //OnRoot();
		return;
	}
	
	// Status des selektierten Eintrags
	HTREEITEM t1 = m_t_cat.GetSelectedItem();
	if (!t1) return;
	HTREEITEM n2; //neuer Eintrag
	 
    CPage* x = new CPage(&(GetDocument()->mysubcatalogs));
	SubCatDirtyFlag = TRUE;

	m_t_cat.GetItemImage(t1,n,n1);
	if (((CPage*) m_t_cat.GetItemData(t1))->GetType() == CPage::PT_PRODU) 
       x->SetType(CPage::PT_PRODU);  // Artikelseite = 2
	else 
       x->SetType(CPage::PT_BLANK);  // Leere Seite

	CPageNew PageDlgNeu(x,IDD_SEITENEU);
	PageDlgNeu.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
	if (PageDlgNeu.DoModal() == IDOK) {
		HTREEITEM t1 = m_t_cat.GetSelectedItem();
		GetDocument()->GetPageId(x);
		if (x->GetParent() == 0) { // in Liste
	  		x->setPageRef(((CPage*) m_t_cat.GetItemData(t1))->GetPageRef());
	  		x->SetParent(((CPage*) m_t_cat.GetItemData(t1))->GetParent());
            int img;
			if (m_t_cat.GetParentItem(t1) == NULL) {
				x->SetType(CPage::PT_STORE);
				img = I_STORE; //Lager
				x->setPageRef("-2"); // KENNZEICHEN LAGER !!!
			} else {
				x->SetType(CPage::PT_BLANK);
				img = I_BLANK; //leere Seite
			}
 		   	n2= m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
				x->GetTitleText(),img,img,0,0,(long)x,m_t_cat.GetParentItem(t1),TVI_LAST);
			x->SetItem(0);
		} else { // als child
	  		x->setPageRef(((CPage*) m_t_cat.GetItemData(t1))->GetIdNr());
			x->SetParent((CPage*) m_t_cat.GetItemData(t1));
			if (PageDlgNeu.m_bCreateCatOnProdPage && 
				PageDlgNeu.m_bCreateCatOnProdPage_SetDefaultTemplForParent) {
				// Seite wird in einer Produkseite eingefügt und Vorlage soll autom.
				// auf die Standardvorlage für Verzeichnisseiten geändert werden.
				CPage* parent = x->GetParent();
				if (parent) {
					parent->SetDefaultVerzTempl();
					parent->SetModified();
				}
			}
			x->SetType(CPage::PT_BLANK);
			n2 = m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
				x->GetTitleText(),4,4,0,0,(long)x,t1,TVI_LAST);
			x->SetItem(0);
        }			
		GetDocument()->mypages.AddTail(x);
		GetDocument()->SetModifiedFlag(TRUE);
		m_t_cat.Expand(t1,TVE_EXPAND);
		neue_loginseiten_erlauben = true;
		walk_tree_check(0,m_t_cat,0);
    } else {
		delete x;
    }
}

void CTabView::OnUpdateTreeNeuKatalogseite(CCmdUI* pCmdUI) 
{
	CPage* p = GetSelectedPage();
	BOOL res = isPage();
	if (p) 
		res = (res && !(p->GetType() == CPage::PT_DIR));
	pCmdUI->Enable(res);
}

void CTabView::OnTreeNeuLoginSeiten() 
{
	int iImage = I_LOGIN_OK_ERR;
	CPage *p = (CPage*) new CPage(&(GetDocument()->mysubcatalogs));
	p->setIdNr("1");
	p->setPageRef("-1");
	p->SetTitel("Login Ok");
	p->setDescription("Diese Seite wird aufgerufen, wenn ein Login erfolgreich ist. \
Hier können Sie den Kunden persönlich ansprechen und ihm z.B. seinen aktuellen \
Rabatt mitteilen. Auch lassen sich Artikel auf dieser Seite anzeigen.");
	p->setTemplate("");
	p->SetType(CPage::PT_CUSTOMPAGE);
	p->SetOType(CCatObj::CO_FIXED);
	GetDocument()->mypages.AddTail(p);
	m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
				p->GetTitleText(),iImage,iImage,0,0,(long)p,TVI_ROOT,TVI_FIRST);
	
	p = (CPage*) new CPage(&(GetDocument()->mysubcatalogs));
	p->setIdNr("2");
	p->setPageRef("-1");
	p->SetTitel("Login Fehler");
	p->setDescription("Diese Seite wird bei Misserfolg einer Anmeldung aufgerufen. \
Durch den __login__ Identifier können Sie hier eine erneute Login-Möglichkeit vorsehen. \
Geben Sie dem Kunden auch die Möglichkeit sich per Mail zu melden, wenn er sein Password \
vergessen hat oder noch nicht als Kunde registriert ist. Es lassen sich Artikel auf dieser \
Seite anzeigen (wenn nicht der Login Eingang benutzt wird).");
	p->setTemplate("");
	p->SetType(CPage::PT_CUSTOMPAGE);
	p->SetOType(CCatObj::CO_FIXED);
	GetDocument()->mypages.AddTail(p);

	m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
				p->GetTitleText(),iImage,iImage,0,0,(long)p,TVI_ROOT,TVI_FIRST);

	p = (CPage*) new CPage(&(GetDocument()->mysubcatalogs));
	p->setIdNr("3");
	p->setPageRef("-1");
	p->SetTitel("Login Eingang");
	p->setDescription("Der Login-Eingang stellt ein Tor für den Zugang zum Shop dar. \
Der Shop ist nur einsehbar, wenn eine korrekte Anmeldung erfolgt ist. Falls Sie \
bevorzugen eine Login-Möglichkeit bei offenem Shop anzubieten, sollten Sie diese Seite löschen, \
um die Funktion zu deaktivieren.");
	p->setTemplate("");
	p->SetType(CPage::PT_LOGINEING);
	p->SetOType(CCatObj::CO_FIXED);
	GetDocument()->mypages.AddTail(p);

	m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
		p->GetTitleText(),I_LOGIN,I_LOGIN,0,0,(long)p,TVI_ROOT,TVI_FIRST);

	neue_loginseiten_erlauben = true;
	walk_tree_check(0,m_t_cat,0);
	SubCatDirtyFlag = TRUE;

}

void CTabView::OnUpdateTreeNeuLoginSeiten(CCmdUI* pCmdUI) 
{
	BOOL bRes = true;
	if (!GetDocument()->m_DocIsOpen) bRes = false;
	
	bRes &= neue_loginseiten_erlauben;
	pCmdUI->Enable(bRes);
}

void CTabView::OnTreeNeuCustom() 
{

}

void CTabView::OnUpdateTreeNeuCustom(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(false);
}


void CTabView::OnCheckStateChanged(NMHDR* pNMHDR, LRESULT* pResult) 
{
    UINT uFlags=0;
	
    DWORD pos = GetMessagePos();
    CPoint pt(LOWORD(pos), HIWORD(pos));
    m_t_subcat.ScreenToClient(&pt);

	HTREEITEM hItem = m_t_subcat.HitTest(pt,&uFlags);

	if( (uFlags & TVHT_ONITEMSTATEICON) && (hItem != NULL))
	{
		BOOL h,m;
		GetCheckState( &m_t_subcat,hItem,h,m);
		CPage *pg = (CPage*) m_t_subcat.GetItemData(hItem);
		pg->pageexroot->Sethidden(!h, pg->GetIdNr()); //toggle kommt noch in Windows		
	}

	*pResult = 0;
}


void CTabView::GetCheckState(CTreeCtrl *tc, HTREEITEM hItem, BOOL &hidden, BOOL &modified)
{
    TVITEM tvItem;

    // Prepare to receive the desired information.
    tvItem.mask = TVIF_HANDLE | TVIF_STATE;
    tvItem.hItem = hItem;
    tvItem.stateMask = TVIS_STATEIMAGEMASK;

    // Request the information.
    tc->GetItem(&tvItem);

    // Return zero if it's not checked, or nonzero otherwise.
	int state = (tvItem.state >> 12);
	if (state==1) {hidden=false;modified=false;}
	if (state==2) {hidden=true;modified=false;}
	if (state==3) {hidden=false;modified=true;}
	if (state==4) {hidden=true;modified=true;}
}

void CTabView::SetCheckState(CTreeCtrl *tc, HTREEITEM hItem, BOOL hidden, BOOL modified)
{

	if (isPage(hItem)) {
		CPage* pp = (CPage*)tc->GetItemData(hItem);
		CString test = "impressum";
		if (test.CompareNoCase(pp->GetDescription()) == 0) {
			int i = 0;
		}
	}

    TVITEM tvItem;

    tvItem.mask = TVIF_HANDLE | TVIF_STATE;
    tvItem.hItem = hItem;
    tvItem.stateMask = TVIS_STATEIMAGEMASK;

    /*
    Since state images are one-based, 1 in this macro turns the check off, and 
    2 turns it on.
    */
	int index = 0;
	if (hidden)   index  = 1;
//	if (modified) index  += 2;
	tvItem.state = INDEXTOSTATEIMAGEMASK(index +1);

	tc->SetItem(&tvItem);
	tc->UpdateWindow();
}

void CTabView::OnTreeNeuBestelllisteSeite() 
{
	if (DoesPageExist(CPage::PageDef::DPT_BESTELLLISTE)) return;

	class CPage *p = (CPage*) new CPage(&(GetDocument()->mysubcatalogs));
	p->setIdNr(CPage::PageDef::DPT_BESTELLLISTE);
	p->setPageRef("-1");
	p->SetTitel("Bestellliste");
	p->setDescription("Hier werden die vorgemerkten Bestellungen eines Kunden aufgeführt.\
Benutzen Sie die Vorlage für \"Bestelliste leer\", um dem Kunden mitzuteilen, wie er Artikel in \
die Bestellliste einfügen kann.");
	p->setTemplate("");
	p->setPicture("");  //missbraucht für 2. Template
	p->SetType(CPage::PT_CUSTOMPAGE);
	p->SetOType(CCatObj::CO_FIXED);
	GetDocument()->mypages.AddTail(p);

	int iImage = I_LOGIN_OK_ERR;
	m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
		p->GetTitleText(),iImage,iImage,0,0,(long)p,TVI_ROOT,TVI_FIRST);

	neue_loginseiten_erlauben = true;
	walk_tree_check(0,m_t_cat,0);
	SubCatDirtyFlag = TRUE;
}

void CTabView::OnUpdateTreeNeuBestelllisteSeite(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(!DoesPageExist(CPage::PageDef::DPT_BESTELLLISTE) && isPage());
}

BOOL CTabView::DoesPageExist(int PgNr) {
    POSITION p = GetDocument()->mypages.GetHeadPosition();
	CPage* page;
	while (p) { 
		page = GetDocument()->mypages.GetAt(p);
		if (!((CString)page->GetIdNr()).IsEmpty())
			if (page->GetIntIdNr() == PgNr)
				return TRUE;
		GetDocument()->mypages.GetNext(p);
	}
	return FALSE;
}

void CTabView::OnTreeNeuBestellhinweiseSeite() 
{
	if (DoesPageExist(CPage::PageDef::DPT_AGB)) return;

	class CPage *p = (CPage*) new CPage(&(GetDocument()->mysubcatalogs));
	p->setIdNr(CPage::PageDef::DPT_AGB);
	p->setPageRef("-1");
	p->SetTitel("Bestellhinweise/AGB");
	p->setDescription("Diese Seite wird vor dem Bestellformular aufgerufen. \
Geben Sie hier die notwendigen Hinweise und Vertragsbedingungen, um dem Fern\
absatzgesetz zu genügen (z.B. Belehrung über das Widerrufsrecht).\nHinweis: Benutzen Sie hier __xbestellen__ um \
das Bestellformular aufzurufen.");
	p->setTemplate("");
	p->SetType(CPage::PT_CUSTOMPAGE);
	p->SetOType(CCatObj::CO_FIXED);
	GetDocument()->mypages.AddTail(p);

	int iImage = I_LOGIN_OK_ERR;
	m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
		p->GetTitleText(),iImage,iImage,0,0,(long)p,TVI_ROOT,TVI_FIRST);

	neue_loginseiten_erlauben = true;
	walk_tree_check(0,m_t_cat,0);
	SubCatDirtyFlag = TRUE;
}

void CTabView::OnUpdateTreeNeuBestellhinweiseSeite(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(!DoesPageExist(CPage::PageDef::DPT_AGB) && isPage());
}

void CTabView::OnUpdateTreeNeuInfoSeite(CCmdUI* pCmdUI) {
	BOOL bRes = true;
	if (!GetDocument()->m_DocIsOpen) bRes = false;
	pCmdUI->Enable(bRes);
}	

CPage* CTabView::TreeNeuInfoSeite() {
	
	class CPage *x = (CPage*) new CPage(&(GetDocument()->mysubcatalogs));
    x->SetType(CPage::PT_INFO);  // INFO_Seite

	CPageInfo PageDlgNeu(x);
	PageDlgNeu.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
	if (PageDlgNeu.DoModal() == IDOK) {
		x->SetType(CPage::PT_INFO);
		int img = I_INFO; //Info Seite

		x->setPageRef("-1"); // KENNZEICHEN LAGER !!!
		x->otype = CCatObj::CO_FIXED;
		x->SetParent(0);

		HTREEITEM t1 = m_t_cat.GetSelectedItem();
		HTREEITEM hParent = NULL;
		if (t1) {	// Etwas selektiert?
			CObject* pObj = (CObject*) m_t_cat.GetItemData(t1);
			if (pObj) {	// Daten hinterlegt?
				if (pObj->IsKindOf(RUNTIME_CLASS(CPage))) {
					// Daten sind vom Typ CPage
					CPage* pParent = (CPage*) pObj;
					if (pParent->GetType() == CPage::PT_DIR) {
						x->setPageRef(pParent->GetIdNr()); // KENNZEICHEN LAGER !!!
						x->SetParent(pParent);
						hParent = t1;
					}
				}
			}
		}

		m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
			x->GetTitleText(),img,img,0,0,(long)x,hParent,TVI_LAST);

		if (hParent) 
			m_t_cat.Expand(hParent,TVE_EXPAND);
		
		// Bereich für fixed Seiten
		GetDocument()->GetPageId(x);
		x->setIdNr(x->GetIntIdNr() + START_INFO_PAGE);
	   	//m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
		//		x->GetTitleText(),img,img,0,0,(long)x,NULL,TVI_LAST);
		x->SetItem(0);
	    
		GetDocument()->mypages.AddTail(x);
		GetDocument()->SetModifiedFlag(TRUE);
		walk_tree_check(0,m_t_cat,0);
		SubCatDirtyFlag = TRUE;

		return x;
    } else {
		delete x;
		return NULL;
    }	
}

void CTabView::OnTreeNeuInfoSeite() 
{
	TreeNeuInfoSeite();
}

void CTabView::OnFilePrint() 
{
	GetDocument()->m_pMListView->ExFilePrint();	
}

void CTabView::OnUpdateFilePrint(CCmdUI* pCmdUI) 
{
	HTREEITEM t = m_t_auftr.GetSelectedItem();
	if (t== NULL) {pCmdUI->Enable(FALSE);return; }	
	if (m_t_auftr.GetItemData(t) == NULL) {pCmdUI->Enable(FALSE);return;}	
	if ( ((CObject*)(m_t_auftr.GetItemData(t)))->IsKindOf(RUNTIME_CLASS(CUserData)) )
		{pCmdUI->Enable(FALSE);return; }	
	else if ( !((CObject*)(m_t_auftr.GetItemData(t)))->IsKindOf(RUNTIME_CLASS(COrderItem)) )
		{ 	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID)); return; }	
}

void CTabView::OnFilePrintPreview() 
{
	GetDocument()->m_pMListView->ExFilePrintPreview();	
}

void CTabView::OnUpdateFilePrintPreview(CCmdUI* pCmdUI) 
{
	OnUpdateFilePrint(pCmdUI);
}

// selektiert die Seite und macht sie sichtbar.
// ist p = NULL wird die Seite selektiert die
// im jeweisls anderen TreeCtrl selektierist.
void CTabView::MakePageVisible(CPage *p) {

	HTREEITEM parents[20];
	int count = 0;
	BOOL search = (p != NULL);
	// Initialisierung
	for(int i=0; i <20; ++i) parents[i] = NULL;

	CTreeCtrl* p_treectrl = (CTreeCtrl*) GetDlgItem(m_active);	
	if (!p_treectrl) return;

	if (!p) { // Seite bestimmen, die angezeigt werden soll
		if (m_active == IDS_TREE_KATALOG) {
			CTreeCtrl* temp = (CTreeCtrl*) GetDlgItem(IDS_TREE_SUBKATALOG);	
			HTREEITEM t1 = temp->GetSelectedItem();
			//if (t1) p = (CPage*) temp->GetItemData(t1);
			if (t1) {
				CObject* o = (CObject*)temp->GetItemData(t1);
				CString s = o->GetRuntimeClass()->m_lpszClassName;
				// Nur CPage's gültig
				if (o->IsKindOf(RUNTIME_CLASS(CPage))) {
					p = (CPage*) o;
				}
			}
		}
		if (m_active == IDS_TREE_SUBKATALOG) {
			CTreeCtrl* temp = (CTreeCtrl*) GetDlgItem(IDS_TREE_KATALOG);	
			HTREEITEM t1 = temp->GetSelectedItem();
			if (t1) {
				CObject* o = (CObject*)temp->GetItemData(t1);
				CString s = o->GetRuntimeClass()->m_lpszClassName;
				// Nur CPage's gültig
				if (o->IsKindOf(RUNTIME_CLASS(CPage))) {
					p = (CPage*) o;
				}
			}
		}
	}

	if (!p) return;

	HTREEITEM  r;
	r = p_treectrl->GetRootItem();

	// Sonderbehandlungen für Pages die nicht unter PgId 0 liegen!
	if ((atoi(p->GetIdNr()) >= START_INFO_PAGE) || (atoi(p->GetIdNr()) < 10) || (atoi(p->GetPageRef()) == -2 /*Lager*/)) {
		while (r) { 
			CObject* o = (CObject *) p_treectrl->GetItemData(r);
			// CPage oder CFrame
			if (o->IsKindOf( RUNTIME_CLASS(CPage))) {
				CPage* pCur = (CPage*) o;
				BOOL bFound = FALSE;
				// Seite in oberster Ebene schon gefunden?
				if (atoi(pCur->GetIdNr()) == atoi(p->GetIdNr())) {
					bFound = TRUE;
				}
				// Bei Ordnern muss rek. gesucht werden
				if (pCur->GetType() == CPage::PT_DIR) {	
					if (searchPage(p_treectrl,r,p,&count,&parents[0]) && count) {
						bFound = TRUE;
					}
				}
				if (bFound) {	// Gefunden -> Selektiere den gefundenen Eintrag
					// Elternseiten einblenden
					--count;
					if (count == -1) p_treectrl->Select(r,TVGN_CARET);
					while(count > 0) 
					{
						p_treectrl->Expand(parents[count],TVE_EXPAND);
						--count;
					}
					if ((m_active == IDS_TREE_KATALOG) /*&& !search*/)
						GetDocument()->m_pMListView->showViewCat(p);
					if ((m_active == IDS_TREE_SUBKATALOG) && !search)
						GetDocument()->m_pMListView->showViewSubCat(p);
					return;
				}
			}
			r = p_treectrl->GetNextSiblingItem(r);
		}
		return;
	}
	
	
	// Sonderbehandlung für Seiten die nicht unterhalb vom Shop liegen!
	while (r) { //Finde Eingangsseite (id==0)
		CObject* o = (CObject *) p_treectrl->GetItemData(r);
		// CPage oder CFrame
		if (o->IsKindOf( RUNTIME_CLASS(CPage))) {
			CPage* p = (CPage*) o;
			if (atoi(p->GetIdNr()) == 0) break;
		}
		r = p_treectrl->GetNextSiblingItem(r);
	}
	if (!r) return;
		
	p_treectrl->Expand(r,TVE_EXPAND);
	if (searchPage(p_treectrl,r,p,&count,&parents[0]) && count) {
	
		// Elternseiten einblenden
		--count;
		while(count) 
		{
			CPage* x = (CPage*) p_treectrl->GetItemData(parents[count]); 
			p_treectrl->Expand(parents[count],TVE_EXPAND);
	//		AfxMessageBox("test");
			--count;
		}
		if ((m_active == IDS_TREE_KATALOG) /*&& !search*/)
			GetDocument()->m_pMListView->showViewCat(p);
		if ((m_active == IDS_TREE_SUBKATALOG) && !search)
			GetDocument()->m_pMListView->showViewSubCat(p);
	}
//	m_t_cat.RedrawWindow();
	
}


void CTabView::KundeAusAuftrag(COrderItem* oi) 
{
	CUserData *u =  (CUserData *) new CUserData;
	GetDocument()->myuserlist.AddHead(u);
	oi->createUser(u);
//	HTREEITEM user = m_t_auftr.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
//		u->name + ", " + u->firma + "," + u->GetIdNr(),10,10,0,0,(long)u,t_userroot,TVI_FIRST);
//	m_t_auftr.EnsureVisible(user);
//	m_t_auftr.SelectItem(user);
}


// rekursive Funktion zum Suchen einer Seite spage
BOOL CTabView::searchPage(CTreeCtrl* p_tree, HTREEITEM h, CPage *spage, int *count,HTREEITEM parents[]) {
	CPage* p = (CPage*) p_tree->GetItemData(h);
	if (p==spage) {
		p_tree->Select(h,TVGN_CARET);
		return TRUE;
	}
	HTREEITEM n;
	if ( ! (n = p_tree->GetChildItem(h)) ) return FALSE;
	while(n) {
		if (searchPage(p_tree,n,spage,count,parents)) {
			parents[(*count)++] = n; //merken;
			return TRUE;
		}
		n= p_tree->GetNextSiblingItem(n);
	}
	return FALSE;
}

void CTabView::OnUpdateBearbeitenSuchen(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(((m_active == IDS_TREE_KATALOG) || (m_active == IDS_TREE_SUBKATALOG))
					&& GetDocument()->m_DocIsOpen);
}

void CTabView::OnBearbeitenSuchen() 
{
	GetDocument()->m_pMListView->OnBearbeitenSuchen();
}

void CTabView::OnBearbeitenSuchenUndErsetzen() 
{
	GetDocument()->m_pMListView->OnBearbeitenSuchenUndErsetzen();
}

void CTabView::OnUpdateBearbeitenSuchenUndErsetzen(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(((m_active == IDS_TREE_KATALOG) || (m_active == IDS_TREE_SUBKATALOG))
					&& GetDocument()->m_DocIsOpen);
}

CPage* CTabView::TreeNeuFormular() {
	class CPage *x = (CPage*) new CPage(&(GetDocument()->mysubcatalogs));

   	class CFormObj *pf = (CFormObj*) new CFormObj();
	pf->rtype = CFormObj::CResultState::CR_POSITIVE;
	pf->SetNextPage("");

   	class CFormObj *nf = (CFormObj*) new CFormObj();
	nf->rtype = CFormObj::CResultState::CR_NEGATIVE;
	nf->SetNextPage("");

	pf->SetParent(x);
	nf->SetParent(x);

	x->SetType(CPage::PT_FORM);  // Formular Seite

	CSeiteFormularSheet ps(IDS_SEITE_FORMULAR_CAPTION);

	ps.form_page = x;
	ps.negative_form = nf;
	ps.positive_form = pf;
	ps.m_pdoc = (CIstoolDoc*) GetDocument();
	ps.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
	ps.m_new_form = TRUE;

	if(IDOK == ps.DoModal()) {
		int img = I_FORM; 
		x->setPageRef("-1"); // KENNZEICHEN LAGER !!!
		x->otype = CCatObj::CO_FIXED;
		// Bereich für fixed Seiten
		x->SetParent(0);

		HTREEITEM t1 = m_t_cat.GetSelectedItem();
		HTREEITEM hParent = NULL;
		if (t1) {	// Etwas selektiert?
			CObject* pObj = (CObject*) m_t_cat.GetItemData(t1);
			if (pObj) {	// Daten hinterlegt?
				if (pObj->IsKindOf(RUNTIME_CLASS(CPage))) {
					// Daten sind vom Typ CPage
					CPage* pParent = (CPage*) pObj;
					if (pParent->GetType() == CPage::PT_DIR) {
						x->setPageRef(pParent->GetIdNr()); // KENNZEICHEN LAGER !!!
						x->SetParent(pParent);
						hParent = t1;
					}
				}
			}
		}

		m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
			x->GetTitleText(),img,img,0,0,(long)x,hParent,TVI_LAST);

		if (hParent) 
			m_t_cat.Expand(hParent,TVE_EXPAND);



		GetDocument()->GetPageId(x);
		x->setIdNr(x->GetIntIdNr() + START_FORM_PAGE);
	   	//m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
		//		x->GetTitleText(),img,img,0,0,(long)x,NULL,TVI_LAST);
		x->SetItem(0);
	    
		GetDocument()->mypages.AddTail(x);

		GetDocument()->myforms.AddTail(pf);
		pf->setIdNr(x->GetIdNr());
		pf->setPageRef(x->GetIdNr());

		GetDocument()->myforms.AddTail(nf);
		nf->setIdNr(x->GetIntIdNr() + 1);
		nf->setPageRef(x->GetIdNr());

		GetDocument()->SetModifiedFlag(TRUE);

		walk_tree_check(0,m_t_cat,0);
		SubCatDirtyFlag = TRUE;
		
		return x;
    } else {
		delete x;
		delete pf;
		delete nf;
		return NULL;
    }	
}

void CTabView::OnTreeNeuFormular() 
{
	TreeNeuFormular();
}

void CTabView::OnUpdateTreeNeuFormular(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(GetDocument()->m_DocIsOpen);	
}

void CTabView::OnAnzeigeFilter() 
{
	CKundenFilter *f = isFilterObj();
	AnzeigeFilter(f);
}

void CTabView::OnUpdateAnzeigeFilter(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(isFilterObj()!=0);	
}
void CTabView::OnRefresh() {
	if (this->m_active == IDS_TREE_FILES) {
		m_t_files.m_bFirstStart = true;
		m_t_files.Refresh();
	} else {
		// Nix tun
	}
}
void CTabView::OnUpdateRefresh(CCmdUI* pCmdUI) 
{
	if (this->m_active == IDS_TREE_FILES) {
		pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
	} else {
		pCmdUI->Enable(FALSE);
	}
}

void CTabView::SwitchTo(UINT page)
{
	CTabCtrl* pTabCtrl = (CTabCtrl*) GetDlgItem(IDS_TABVIEW_CTRL);
	ASSERT(pTabCtrl);
	pTabCtrl->SetCurSel(page);
	LRESULT result;
	OnSelchangeTab(NULL, &result);
}

void CTabView::CheckArticleSheetForChanges()
{
	if (GetDocument()->m_pRightView) {
		if (GetDocument()->m_pRightView->m_pArtikelView) {
			if (GetDocument()->m_pRightView->m_pArtikelView->m_pSheet) {
				if (GetDocument()->m_pRightView->m_pArtikelView->m_pSheet->IsModified()) {
					GetDocument()->m_pRightView->m_pArtikelView->UpdatePropSheet(NULL);		
				}
			}
		}
	}
}

#include "IstoolRVSubkat.h"
#include "itemexsheet.h"
#include ".\tabview.h"
void CTabView::CheckSubArticleSheetForChanges()
{
	if (pMFRAME->GetRightPaneView()) {
		if (pMFRAME->GetRightPaneView()->IsKindOf(RUNTIME_CLASS(CIstoolRVSubkat))) {
			CIstoolRVSubkat* pView = (CIstoolRVSubkat*)pMFRAME->GetRightPaneView();	
			if (pView->m_pSheet) {
				if (pView->m_pSheet->IsModified()) {
					pView->UpdatePropSheet(NULL);		
				}
			}
		}
	}
}

void CTabView::DeleteDir()
{
	ASSERT(0);
	/*HTREEITEM hti = m_t_cat.GetSelectedItem();
	CPage *pPage = GetSelectedPage();

	if (!m_t_cat.ItemHasChildren(hti)) {
		m_t_cat.DeleteItem(hti);
		CTypedPtrList <CObList, CPage*> &l = GetDocument()->mypages;

		//zugehörige Formdefinitionen löschen
		// weil pos sich ändern kann 2 mal durchlaufen
		/*if (pPage->GetIntIdNr() >= START_FORM_PAGE) {
			CTypedPtrList <CObList, CFormObj*> &f = GetDocument()->myforms;
			//erste
			POSITION pos = f.GetHeadPosition();
			while(pos) {
				CFormObj *fo =  f.GetAt(pos);
				if (strcmp(fo->GetPageRef(),pPage->GetIdNr()) == 0) {
					f.RemoveAt(pos);
					delete fo;
					break;
				}
				f.GetNext(pos);
			}
			//zweite
			pos = f.GetHeadPosition();
			while(pos) {
				CFormObj *fo =  f.GetAt(pos);
				if (strcmp(fo->GetPageRef(),pPage->GetIdNr()) == 0) {
					f.RemoveAt(pos);
					delete fo;
					break;
				}
				f.GetNext(pos);
			}
		}*/
		// Page aus Liste entfernen
/*		POSITION p = l.Find(pPage);
		l.RemoveAt(p);
		delete pPage; // Deletion avoids memory leak.
		SubCatDirtyFlag = TRUE;


		neue_loginseiten_erlauben = true;
		walk_tree_check(0,m_t_cat,0);

		// Es ist eine neues Element selektiert
		hti = m_t_cat.GetSelectedItem();
		pPage = (CPage*) m_t_cat.GetItemData(hti);
		if (pPage->IsKindOf( RUNTIME_CLASS(CPage))) 
			// Es wird eine neue Seite angezeigt
			GetDocument()->m_pMListView->showViewCat(pPage);
		else 
			GetDocument()->m_pMListView->showViewEmpty();
		GetDocument()->SetModifiedFlag(TRUE);
	} else {	// Children vorhanden
		AfxMessageBox("Der gewählte Ordner ist nicht leer!\nBitte vor dem Löschen alle untergeordneten Elemente löschen.");
	}	*/
}

CPage* CTabView::GetSelectedPage(HTREEITEM hti)
{
	// Nur für Katalog
	if (m_active != IDS_TREE_KATALOG) return NULL;
	CObject *pObj = NULL;
	
	// Wenn nichts angegeben -> selektiertes Item
	if (hti == (HTREEITEM)0xFFFFFF) { 
		hti = m_t_cat.GetSelectedItem();
		if (!hti) return NULL;	
	}
	
	pObj = (CObject*) m_t_cat.GetItemData(hti);
	if (!pObj) return NULL;
	if (!(pObj->IsKindOf(RUNTIME_CLASS(CPage)))) return NULL;
	
	return (CPage*) pObj;
}

CPage* CTabView::GetSelectedSubPage(HTREEITEM hti)
{
	// Nur für Katalog
	if (m_active != IDS_TREE_SUBKATALOG) return NULL;
	CObject *pObj = NULL;
	
	// Wenn nichts angegeben -> selektiertes Item
	if (hti == (HTREEITEM)0xFFFFFF) { 
		hti = m_t_subcat.GetSelectedItem();
		if (!hti) return NULL;	
	}
	
	pObj = (CObject*) m_t_subcat.GetItemData(hti);
	if (!pObj) return NULL;
	if (!(pObj->IsKindOf(RUNTIME_CLASS(CPage)))) return NULL;
	
	return (CPage*) pObj;
}

BOOL CTabView::CopyItem(HTREEITEM hti)
{
	/*CObject* pData = NULL;
	CPage* pPage = NULL;
	
	// Wenn nichts angegeben -> selektiertes Item
	if (hti == (HTREEITEM)0xFFFFFF) {
		hti = m_t_cat.GetSelectedItem();
		if (!hti) return false;
	}
	
	pData = (CObject*)m_t_cat.GetItemData(hti);
	if (!pData) return false;

	// keine Frames
	if (((CObject*)(m_t_cat.GetItemData(t1)))->IsKindOf(RUNTIME_CLASS(CFrame)) ) return false;

	// keine Wurzeln
	if ( m_t_cat.GetParentItem(hti) == NULL) {
		// ausser wenn es Formulare, Infoseiten oder Dirs sind!
		if ((pPage->GetType() == CPage::PT_FORM) || 
			(pPage->GetType() == CPage::PT_INFO) ||
			(pPage->GetType() == CPage::PT_DIR)) {
				// Verschieben erlaubt!	
		} else return false;
	}

	// verhindern das Objekt auf sich selbst abgelegt wird
    m_iDragType = pPage->GetType();

	CSharedFile	sf(GMEM_MOVEABLE|GMEM_DDESHARE|GMEM_ZEROINIT);
	CArchive ar(&sf,CArchive::store);
	pp->Serialize(ar);
	ar.Close();

	HGLOBAL hMem = sf.Detach();
	if (!hMem) return;

	COleDataSource	pSource;
    pSource.CacheGlobalData( m_nIDClipispage,hMem);

    DROPEFFECT  de;
    de = pSource.DoDragDrop(DROPEFFECT_MOVE );
    // The drop is over - delete the drag item if
    // neccessary, and reset the drop target.
    if( de == DROPEFFECT_MOVE ) {
		m_t_cat.DeleteItem(t1);
		CTypedPtrList <CObList, CPage*> &l = GetDocument()->mypages;
	    POSITION p = l.GetHeadPosition();
		CPage* page;
		while (p) { 
			page = l.GetAt(p);
			if (page==pp) {
				l.RemoveAt(p);
				delete pp; // Deletion avoids memory leak.
				SubCatDirtyFlag = TRUE;
			}
			l.GetNext(p);
		}
		GetDocument()->SetModifiedFlag(TRUE);
	}*/
	return 0;
}

BOOL CTabView::PasteItem(HTREEITEM hParent)
{
	return 0;
}

BOOL CTabView::DeleteItem(HTREEITEM hti)
{
	return 0;
}	

// Durchläuft alle Elemente (PT_INFO, PT_FORM, PT_DIR) und setzt 
// den Check-Status aller Elemente im Subkatalog
void CTabView::SetDirCheckRec(HTREEITEM hParent, BOOL bCheck)
{
	/*static int iCount = 0;
	if (m_active != IDS_TREE_SUBKATALOG) return;
	ASSERT(hParent);
	CPage* pParent = (CPage*)m_t_subcat.GetItemData(hParent);	
	ASSERT(pParent);
	if (pParent->pageexroot) {
		pParent->pageexroot->Sethidden(bCheck, pParent->GetIdNr());
		if (iCount != 0) // Fürs erste Element nicht, da dieses das geklickte
						 // ist und nicht wieder geändert werden muss
			m_t_subcat.SetCheck(hParent, bCheck);
	}

	HTREEITEM hCur = m_t_subcat.GetNextItem(hParent, TVGN_CHILD);
	while (hCur) {	// Durchlaufe alle Child-Elemente
		CPage* pCur = (CPage*)m_t_subcat.GetItemData(hCur);	
		ASSERT(pCur);
		iCount++;
		SetDirCheckRec(hCur, bCheck); // Starte mit akt. Child-Element als Parent neu
		iCount--;
		if (iCount > 100) {
			ASSERT(0);
			return;
		}
		hCur = m_t_subcat.GetNextItem(hCur, TVGN_NEXT);
	}*/
}

BOOL CTabView::IsInsertElem(int insertElem, int parentElem)
{
	/////////////////////////// I_SC_FORM
	BOOL res = false;
	BOOL m[31][31] =	
	{
/*		 I_ROOT
		 | I_INDEX_PAGE
		 | | I_ITEM_PAGE
		 | | | I_ITEM
		 | | | | I_BLANK
		 | | | | | I_STORE	(Darf nirgends drunter)
		 | | | | | | I_FRAME_CART (Darf nirgends drunter)
		 | | | | | | | I_FRAME_ORDER (Darf nirgends drunter)
		 | | | | | | | | I_FRAME_NAVI (Darf nirgends drunter)
		 | | | | | | | | | I_ITEM_DET 
		 | | | | | | | | | | xxx
		 | | | | | | | | | | | I_FRAME_SEARCH (Darf nirgends drunter)
		 | | | | | | | | | | | | I_L_ITEM
		 | | | | | | | | | | | | | I_L_ITEM_DET
		 | | | | | | | | | | | | | | I_ITEM_NEW (Darf nirgends drunter)
		 | | | | | | | | | | | | | | | I_ITEM_VAR
		 | | | | | | | | | | | | | | | | I_LOGIN (Darf nirgends drunter)
		 | | | | | | | | | | | | | | | | | I_FRAME_MESSAGE (Darf nirgends drunter)
		 | | | | | | | | | | | | | | | | | | I_LOGIN_OK_ERR (Darf nirgends drunter)
		 | | | | | | | | | | | | | | | | | | | I_INFO 
		 | | | | | | | | | | | | | | | | | | | | I_SC_INDEX_PAGE
		 | | | | | | | | | | | | | | | | | | | | | I_SC_ITEM_PAGE
		 | | | | | | | | | | | | | | | | | | | | | | I_SC_INFO
		 | | | | | | | | | | | | | | | | | | | | | | | I_SC_LOGIN_OK_ERR
		 | | | | | | | | | | | | | | | | | | | | | | | | I_SC_ROOT
		 | | | | | | | | | | | | | | | | | | | | | | | | | I_SC_LOGIN (Darf nirgends drunter)
		 | | | | | | | | | | | | | | | | | | | | | | | | | | I_L_ITEM_VAR_DET
		 | | | | | | | | | | | | | | | | | | | | | | | | | | | I_FRAME_MERCHANT
		 | | | | | | | | | | | | | | | | | | | | | | | | | | | | I_FORM
		 | | | | | | | | | | | | | | | | | | | | | | | | | | | | | I_DIR
		 | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | I_SC_FORM
		 | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | |
*/		{0,1,1,1,1,0,0,0,0,1,0,0,1,1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0},//I_ROOT 
		{0,1,1,1,1,0,0,0,0,1,0,0,1,1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0},//I_INDEX_PAGE
		{0,0,0,1,0,0,0,0,0,1,0,0,1,1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0},//I_ITEM_PAGE
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_ITEM
		{0,1,1,1,0,0,0,0,0,1,0,0,1,1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0},//I_BLANK
		{0,1,1,1,1,0,0,0,0,1,0,0,1,1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0},//I_STORE
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_FRAME_CART
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_FRAME_ORDER
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_FRAME_NAVI
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_ITEM_DET
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//xxx
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_FRAME_SEARCH
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_L_ITEM
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_L_ITEM_DET
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_ITEM_NEW
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_ITEM_VAR
		{0,0,0,1,0,0,0,0,0,1,0,0,1,1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0},//I_LOGIN
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_FRAME_MESSAGE
		{0,0,0,1,0,0,0,0,0,1,0,0,1,1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0},//I_LOGIN_OK_ERR
		{0,0,0,1,0,0,0,0,0,1,0,0,1,1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0},//I_INFO
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_SC_INDEX_PAGE
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_SC_ITEM_PAGE
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_SC_INFO
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_SC_LOGIN_OK_ERR
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_SC_ROOT
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_SC_LOGIN
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_L_ITEM_VAR_DET
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_FRAME_MERCHANT
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//I_FORM
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,1,0},//I_DIR
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0} //I_SC_FORM
	};
	
	// Standardrechte
	res = m[parentElem][insertElem];

	// Wenn noch kein Projekt geöffnet wurde immer false zurückgeben
	if (!GetDocument()) return false;
	
	// Zusatzprüfungen
	//switch (insertElem) {
	
	//}

	return res;
}

void CTabView::OnTreeNeuOrdner() 
{
	CDynDialogEx dlg(this);
	dlg.SetWindowTitle("Name des neuen Ordners:");
	CString strEditBuf = "";
	//dlg.InitInputBox((void*)&strEditBuf, true /*einzeilig*/);
	CRect rect = CRect(5,5,165,17);
	dlg.AddDlgControl(_T("EDIT"), _T(""), 
		STYLE_EDIT, 
		EXSTYLE_EDIT, 
		&rect, 
		(void*)&strEditBuf);
	if (dlg.DoModal() == IDOK) {
		
		CPage *x = (CPage*) new CPage(&(GetDocument()->mysubcatalogs));

		x->setPageRef("-1"); // KENNZEICHEN LAGER !!!
		x->SetParent(0);
		x->SetType(CPage::PT_DIR);
		x->SetTitel(strEditBuf);
		x->setTemplate("");
		int img = I_DIR;
		x->otype = CCatObj::CO_FIXED;
		// Bereich für fixed Seiten
		GetDocument()->GetPageId(x);
		x->setIdNr(x->GetIntIdNr() + START_DIR_PAGE);
		
		//x->pageexroot = NULL;
		//x->deftype = CPage::PageDef; // Kein Wert für 0 vorhanden...
		x->OnlineSeite = false;
		x->setDescription("");
		x->setLink(false);
		x->notimported = false;
		x->notstored = false;
		
		HTREEITEM t1 = m_t_cat.GetSelectedItem();
		HTREEITEM hParent = NULL;
		if (t1) {	// Etwas selektiert?
			CObject* pObj = (CObject*) m_t_cat.GetItemData(t1);
			if (pObj) {	// Daten hinterlegt?
				if (pObj->IsKindOf(RUNTIME_CLASS(CPage))) {
					// Daten sind vom Typ CPage
					CPage* pParent = (CPage*) pObj;
					if (pParent->GetType() == CPage::PT_DIR) {
						x->setPageRef(pParent->GetIdNr()); // KENNZEICHEN LAGER !!!
						x->SetParent(pParent);
						hParent = t1;
					}
				}
			}
		}

		HTREEITEM insertPos = TVI_LAST;
		if ((hParent != TVI_ROOT) && (hParent)) {
			// Ordner als erstes darstellen
			insertPos = TVI_FIRST ;	
		}

		HTREEITEM hti = m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
			x->GetTitleText(),img,img,0,0,(long)x,hParent,insertPos);

		if (hParent) 
			m_t_cat.Expand(hParent,TVE_EXPAND);
		
		x->SetItem(0);
		GetDocument()->mypages.AddTail(x);
		GetDocument()->SetModifiedFlag(TRUE);
	
		walk_tree_check(0,m_t_cat,0);
		SubCatDirtyFlag = TRUE;
	}
	
}

void CTabView::OnUpdateTreeNeuOrdner(CCmdUI* pCmdUI) {
	BOOL bRes = true;
	if (!GetDocument()->m_DocIsOpen) bRes = false;
	pCmdUI->Enable(bRes);//MayInsertPage(CPage::PT_DIR));
	// Immer aktiviert lassen
	// Wenn kein PT_DIR oder PT_ROOT sel. wird der Ordner 
	// automatisch unter ROOT eingefügt.
}	
void CTabView::OnUpdateBerabeitenDateisuchen(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_active == IDS_TREE_FILES);
}

#include "Suchen_Datei.h"
void CTabView::OnBerabeitenDateisuchen()
{
	CSuchen_Datei dlg;
	if (dlg.DoModal() == IDOK)
	{
		m_t_files.FindObjWithFile(dlg.m_dateiname);
	}
}



void CTabView::OnUpdateBearbeitenPreisanpassung(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(((m_active == IDS_TREE_KATALOG) || (m_active == IDS_TREE_SUBKATALOG))
					&& GetDocument()->m_DocIsOpen);
}

void CTabView::OnBearbeitenPreisanpassung()
{
	GetDocument()->m_pMListView->OnBearbeitenPreisanpassung();
}

void CTabView::OnBearbeitenKundensuchen()
{
	GetDocument()->m_pKListView->OnBearbeitenKundensuchen();
}

void CTabView::OnUpdateBearbeitenKundensuchen(CCmdUI *pCmdUI)
{
	BOOL bKundenSelected = FALSE;
	if (m_active == IDS_TREE_AUFTRAG) {
		HTREEITEM hti = m_t_auftr.GetSelectedItem();
		if (hti) {
			if (m_t_auftr.GetItemText(hti) == "Kunden") {
				bKundenSelected = TRUE;
			}
		}
	}
	pCmdUI->Enable(bKundenSelected && GetDocument()->m_DocIsOpen);
}

void CTabView::OnBearbeitenAuftragsuchen()
{
	GetDocument()->m_pAListView->OnBearbeitenAuftragsuchen();
}

void CTabView::OnUpdateBearbeitenAuftragsuchen(CCmdUI *pCmdUI)
{
	BOOL bAuftragSelected = FALSE;
	if (m_active == IDS_TREE_AUFTRAG) {
		HTREEITEM hti = m_t_auftr.GetSelectedItem();
		if (hti) {
			if (m_t_auftr.GetItemText(hti) == "Auftrag") {
				bAuftragSelected = TRUE;
			}
		}
	}
	pCmdUI->Enable(bAuftragSelected && GetDocument()->m_DocIsOpen);
}

void CTabView::OnNeuAlternativerbestellablauf()
{
	if (DoesPageExist(CPage::PageDef::DPT_ALTER_ORDER)) return;

	class CPage *p = (CPage*) new CPage(&(GetDocument()->mysubcatalogs));
	p->setIdNr(CPage::PageDef::DPT_ALTER_ORDER);
	p->setPageRef("-1");
	p->SetTitel("Alternativer Bestellablauf");
	p->setDescription("");
	p->SetType(CPage::PT_CUSTOMPAGE);
	p->SetOType(CCatObj::CO_FIXED);
	GetDocument()->mypages.AddTail(p);

	int iImage = I_ALTER_ORDER;
	m_t_cat.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
		p->GetTitleText(),iImage,iImage,0,0,(long)p,TVI_ROOT,TVI_FIRST);

//	neue_loginseiten_erlauben = true;
	walk_tree_check(0,m_t_cat,0);
	SubCatDirtyFlag = TRUE;

	// TODO: Fügen Sie hier Ihren Befehlsbehandlungscode ein.
}

void CTabView::OnUpdateNeuAlternativerbestellablauf(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(!DoesPageExist(CPage::PageDef::DPT_ALTER_ORDER) && isPage());
}

void CTabView::OnIdrBerichterzeugen()
{
	HTREEITEM hti = m_t_stat.GetFirstVisibleItem();
	while (hti) {
		if (m_t_stat.GetItemText(hti) == "Berichte") {
			m_t_stat.SelectItem(hti);
			break;
		}
		hti = m_t_stat.GetNextSiblingItem(hti);
	}
	GetDocument()->m_pMListView->CreateReport();
}

void CTabView::OnUpdateIdrBerichterzeugen(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetDocument()->m_DocIsOpen);
}

BOOL CTabView::PreTranslateMessage(MSG* pMsg) 
{
	// prüfen, ob Leertaste in m_t_subcat gedrückt wurde 
	// weil damit die Checkbox getogglet wird
    if(pMsg->message==WM_KEYDOWN)
    {
		 if(pMsg->wParam==VK_SPACE) {
			if (m_active == IDS_TREE_SUBKATALOG) {
				DWORD pos = GetMessagePos();
				CPoint pt(LOWORD(pos), HIWORD(pos));
				m_t_subcat.ScreenToClient(&pt);

				UINT uFlags;
				HTREEITEM hItem = m_t_subcat.HitTest(pt,&uFlags);
				BOOL h,m;
				GetCheckState( &m_t_subcat,hItem,h,m);
				CPage *pg = (CPage*) m_t_subcat.GetItemData(hItem);
				pg->pageexroot->Sethidden(!h, pg->GetIdNr()); //toggle kommt noch in Windows		
			}
		 }
	}	
    return CView::PreTranslateMessage(pMsg);
}

