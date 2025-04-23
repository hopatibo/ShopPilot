// IstoolKipListView.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolKipListView.h"
#include "IstoolDoc.h"
#include "HTMLView.h"
#include "statobj.h"
#include "filterobj.h"
#include "catattrib.h"
#include "IstoolRVKip.h"
#include "mainfrm.h"

#include "TabView.h"
#include "FileDialogs.h"
#include "ViewTabElem.h"
#include "util.h"
#include "pilotini.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIstoolKipListView

IMPLEMENT_DYNCREATE(CIstoolKipListView, CView)

CIstoolKipListView::CIstoolKipListView()
{
//	 m_KipListCtrl.m_pistoolmview = NULL; //(CIstoolMView *) this;
	 DisableOnSelectionChange = FALSE;
 	 m_KipListCtrl.set_draw_type(DRAW_KIP);
}

CIstoolKipListView::~CIstoolKipListView()
{

}


BEGIN_MESSAGE_MAP(CIstoolKipListView, CView)
	//{{AFX_MSG_MAP(CIstoolKipListView)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_NOTIFY(LVN_ITEMCHANGED, IDS_KIP_LV, OnSelchangeKip)
	ON_COMMAND(ID_EDIT_DELETE, OnEditDelete)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DELETE, OnUpdateEditDelete)
	ON_NOTIFY(NM_RCLICK, IDS_KIP_LV, OnRclickKip)
	ON_NOTIFY(NM_DBLCLK, IDS_KIP_LV, OnDblclickKip)

	ON_COMMAND(IDM_NEU_KIP,OnNeuerkip)
	ON_UPDATE_COMMAND_UI(IDM_NEU_KIP, OnUpdateNeuerkip)

	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Zeichnung CIstoolKipListView 

void CIstoolKipListView::OnDraw(CDC* pDC)
{
	// ZU ERLEDIGEN: Code zum Zeichnen hier einfügen
}

/////////////////////////////////////////////////////////////////////////////
// Diagnose CIstoolKipListView

#ifdef _DEBUG
void CIstoolKipListView::AssertValid() const
{
	CView::AssertValid();
}

void CIstoolKipListView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CIstoolKipListView 

int CIstoolKipListView::OnCreate(LPCREATESTRUCT CS) 
{
	if (CView::OnCreate(CS) == -1)
		return -1;
	((CIstoolDoc*)GetDocument())->m_pKipListView = this;

	RECT r = {CS->x,CS->y,CS->cx,CS->cy};

	CBitmap bm;
	bm.LoadBitmap(IDB_IMAGESTAT);
	myImageList.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	myImageList.Add(&bm, RGB(255,255,255));

	DWORD dwExStyle = this->GetExStyle();


	DWORD dwStyle = (WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SHOWSELALWAYS|LVS_OWNERDATA);
	if (!m_KipListCtrl.CreateEx(dwExStyle, dwStyle,
		r, this, IDS_KIP_LV))
		return -1;

	m_KipListCtrl.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 
// 	m_KipList.IgnoreFirst = TRUE; // erstes Element nicht sortieren

	//-----------------------------------------------------------------------
	m_KipListCtrl.SetImageList( &myImageList, LVSIL_SMALL );

	return 0;
}

void CIstoolKipListView::SetupDynColumns() {

	LV_COLUMN aColumn;
	int nColumnCount = m_KipListCtrl.GetHeaderCtrl()->GetItemCount();

	// Delete all of the columns.
	for (int i=0;i < nColumnCount;i++)
	{
	   m_KipListCtrl.DeleteColumn(0);
	}
	
	((CFlatHeaderCtrl*) m_KipListCtrl.GetHeaderCtrl())->m_pColumNames = &CKip::extra_attrib_name;

	int i = 0;
	POSITION pan = CKip::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = CKip::extra_attrib_name.GetAt(pan);
		if (an->visible) {
			aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
			aColumn.fmt = LVCFMT_LEFT;
			aColumn.cx  = an->size;
			aColumn.pszText=an->name.GetBuffer(256);
			if (i==0) {
				aColumn.iSubItem = -1;
				m_KipListCtrl.InsertColumn(0,&aColumn);
			} else {
				aColumn.iSubItem =  an->order;
				m_KipListCtrl.InsertColumn(an->order,&aColumn);
			}
			m_KipListCtrl.SetColumnType(an->order,an->sorttype);
			++i;
		}
		CKip::extra_attrib_name.GetNext(pan);
	}
}


void CIstoolKipListView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	m_KipListCtrl.MoveWindow( 0, 0, cx, cy );
	if (cy) {
		CString ss;
		ss.Format("%d",cy);
		Cpilotini::WriteSPilotProfileString("windowpos","kipview_y1",ss);
	}
}

void CIstoolKipListView::OnInitialUpdate() 
{
	CView::OnInitialUpdate();
	SetupDynColumns();
	showKipList();
}


void CIstoolKipListView::showKipList() {

	m_pdoc = (CIstoolDoc*) GetDocument();
	CKipList* kiplist = &(m_pdoc->mykiplist);

	m_KipListCtrl.deleteAllItems();  //Listctrl

	POSITION p = kiplist->GetHeadPosition();
	if (p) {
		while (p) {
			CKip* ko = kiplist->GetAt(p);
			m_KipListCtrl.addItem((CObject*) ko);
			kiplist->GetNext(p);
		}  
		m_KipListCtrl.redraw();
		//SetItemCount(sl.GetCount());
	}
	m_KipListCtrl.ReSortItems();
}

// Aktuelle Einstellung der Listenheader für Serialisierung sichern
void CIstoolKipListView::saveListHeader() {
	int cnt = m_KipListCtrl.m_wndFlatHeader.GetItemCount();
	CString Name;
	HDITEM aHeaderItem;

	POSITION pan = CKip::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = CKip::extra_attrib_name.GetAt(pan);
		an->visible = FALSE;
		for(int i=0; i < cnt; ++i) {
			aHeaderItem.mask = HDI_TEXT|HDI_WIDTH|HDI_ORDER;
			aHeaderItem.cchTextMax = 256;
		 	aHeaderItem.pszText = Name.GetBuffer(256);
			m_KipListCtrl.m_wndFlatHeader.GetItem(i,&aHeaderItem);
			if (an->name == Name) {
				an->visible = TRUE;
				an->size = aHeaderItem.cxy;
				an->order = aHeaderItem.iOrder;
			}	 
		}
		CUserData::extra_attrib_name.GetNext(pan);
	}
}

void CIstoolKipListView::OnNeuerkip() 
{
	CKip* ko = (CKip *) new CKip;

	int index = -1;
	if ((index = m_KipListCtrl.GetNextItem(-1,LVNI_FOCUSED)) > 0)
		m_KipListCtrl.SetItemState(index,0,LVIS_SELECTED);
	else {
		index = 1; // oder bei 1
		m_KipListCtrl.SetItemState(0,0,LVIS_SELECTED);
	}

	pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEWKIP);
	CIstoolRVKip* pView = (CIstoolRVKip*) pMFRAME->GetRightPaneView();
	pView->UpdatePropSheet(ko, index, EDIT_ITEM_NEW, NULL); 
	pView->SetTitle("Neuer kundenindividueller Preis (KIP)");		

}


void CIstoolKipListView::OnUpdateNeuerkip(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(TRUE);	
}

void CIstoolKipListView::OnEigenschaften() {

	int index;

	CFlatVListCtrl *view = &m_KipListCtrl;

	pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEWKIP);
	CIstoolRVKip* pView = (CIstoolRVKip*) pMFRAME->GetRightPaneView();

	if ((index = view->GetNextItem(-1,LVNI_SELECTED)) == 0) { //neuer Kunde

			CKip* ko = (CKip *) new CKip;


			pView->UpdatePropSheet(ko, index, EDIT_ITEM_NEW, NULL); 
			pView->SetTitle("kundenindividueller Preis (KIP)");		

	} else if ((index = view->GetNextItem(-1,LVNI_SELECTED)) >= 1) {	
			CKip* ko = (CKip*)m_KipListCtrl.GetItemData(index);
			ASSERT (ko);
			pView->UpdatePropSheet(ko, index, EDIT_ITEM_OK, NULL); 
			pView->SetTitle((CString)"KIP [Artikel:" +ko->GetIdNr() + " Kunde:"+ ko->getUserId()  +"]");
	}	
}



void CIstoolKipListView::OnSelchangeKip(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (DisableOnSelectionChange) return; // kein update
	if (!pNMHDR) return;
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;


	if ((pNMListView->uNewState == 3) ||	// Neues Item Selektiert
		(pNMListView->uOldState == 0)) {
		if ((m_KipListCtrl.GetNextItem(-1,LVNI_SELECTED) > 0) && 
			(pNMListView->uChanged != 4)) {	/* Hierdurch wird Fehler abgefangen, wenn 
											 Spaltenköpfe gedrückt werden */
			OnEigenschaften();
		} else {
			OnNeuerkip();
		}
	}
}

void CIstoolKipListView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
	SetupDynColumns();
	//showKundenList();
}

void CIstoolKipListView::OnEditDelete() 
{
	int index;
	CArray<int, int> myArray;

    CIstoolDoc* d = (CIstoolDoc*) GetDocument();
	CKipList &sl = d->mykiplist;

	int count = m_KipListCtrl.GetSelectedCount();
	if (count > 1) // Sicherheitsabfrage
		if (IDYES != AfxMessageBox("Sie haben mehrere Elemente ausgewählt.\nWollen Sie, dass die Operation\nmit allen Elementen ausgeführt wird ?",MB_YESNO))
			return;

	CKip *x;
	if ((index = m_KipListCtrl.GetNextItem(-1,LVNI_FOCUSED))> 0) {

		
		POSITION pos = m_KipListCtrl.GetFirstSelectedItemPosition();
		while (pos)
		{
            if(0==(index = m_KipListCtrl.GetNextSelectedItem(pos))) continue;  // index 0 überspringen
	 		myArray.InsertAt(0,index); //merken und Reihenfolge drehen
	 		x = (CKip*) m_KipListCtrl.GetItemData(index);
 		
   		    POSITION p =  sl.Find(x);
		    delete x; // Deletion avoids memory leak.
 			sl.RemoveAt(p); // aus Liste  entfernen
		}

		DisableOnSelectionChange = TRUE; // kein Update erlauben
		for(int i=0; i <= myArray.GetUpperBound(); ++i) 
		{
		  m_KipListCtrl.deleteItem(myArray[i]);
		}
		DisableOnSelectionChange = FALSE;

		GetDocument()->SetModifiedFlag(TRUE);
	}
	pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEWKIP);
	CIstoolRVKip* pView = (CIstoolRVKip*) pMFRAME->GetRightPaneView();
	pView->UpdatePropSheet(NULL); 
	pView->SetTitle("kundenindividueller Preis (KIP)");		

	DisableAllItems();
	showKipList();
//	m_pSheet->kip = NULL;
}

void CIstoolKipListView::OnUpdateEditDelete(CCmdUI* pCmdUI) 
{
	if (m_KipListCtrl.GetNextItem(-1,LVNI_FOCUSED) >= 0)
		pCmdUI->Enable(true);
	else
	    pCmdUI->Enable(false);	
}

void CIstoolKipListView::QuitEditKip(CKip *ko, int action, int index, CKip* save, BOOL bAfterSwitching)
{
	DisableOnSelectionChange = TRUE;

	switch(action) {
	case EDIT_NO_OPERATION: break;

	case EDIT_ITEM_NEW_ABORT:
			delete ko;
			break;
	case EDIT_ITEM_NEW:
			((CIstoolDoc*)GetDocument())->mykiplist.AddHead(ko);
			m_KipListCtrl.SetItemState(0,0,LVIS_SELECTED);
			m_KipListCtrl.insertItem(ko,1);
			DisableOnSelectionChange = FALSE;
			//if (!bAfterSwitching)
			m_KipListCtrl.SetItemState(1,LVIS_SELECTED,LVIS_SELECTED);
			((CIstoolDoc*)GetDocument())->SetModifiedFlag(TRUE);
			break;
	case EDIT_ITEM_OK:
			m_KipListCtrl.deleteItem(index,FALSE); // kein redraw 
			m_KipListCtrl.insertItem(ko,index);	// Update Data

			DisableAllItems();

			if (!bAfterSwitching)
				m_KipListCtrl.SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);
			((CIstoolDoc*)GetDocument())->SetModifiedFlag(TRUE);
			break;
	}
	DisableOnSelectionChange = FALSE;
}

void CIstoolKipListView::OnRclickKip(NMHDR* pNMHDR, LRESULT* pResult) {
	CPoint curPoint;
	GetCursorPos(&curPoint);
	ScreenToClient(&curPoint);

	LVHITTESTINFO lvhti;

	// Clear the subitem text the user clicked on.
	lvhti.pt = curPoint;
	m_KipListCtrl.SubItemHitTest(&lvhti);
	if (lvhti.iItem <= 0) {
		*pResult = 0;
		return;
	}
	
	CMenu popMenu;
	popMenu.LoadMenu(IDR_KIP_MENU);
	
	CPoint posMouse;
	GetCursorPos(&posMouse);

	popMenu.GetSubMenu(0)->TrackPopupMenu(0,posMouse.x,posMouse.y,AfxGetMainWnd());
	
	*pResult = 0;		
}



UINT CIstoolKipListView::DisableAllItems() {
	UINT res = 0;
	for (int i = 0; i < m_KipListCtrl.GetItemCount(); i++) {
		//if (m_KipListCtrl.GetItemState(i, LVIF_STATE) != 0) {
			m_KipListCtrl.SetItemState(i, 0, LVIS_SELECTED);
			m_KipListCtrl.SetItemState(i, 0, LVIS_FOCUSED );
			res++;
		//}
	}
	return res;
}

void CIstoolKipListView::OnDblclickKip(NMHDR* pNMHDR, LRESULT* pResult) {
	if (m_KipListCtrl.get_draw_type() != DRAW_KIP) { *pResult = 0; return; }
	OnEigenschaften(); // Property View rechts anzeigen
}
