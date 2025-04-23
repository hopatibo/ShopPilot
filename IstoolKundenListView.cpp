// IstoolKundenListView.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolKundenListView.h"
#include "IstoolDoc.h"
#include "HTMLView.h"
#include "statobj.h"
#include "filterobj.h"
#include "catattrib.h"
#include "OrderItemInfo.h"
#include "IstoolAuftrSView.h"
#include "IstoolAuftrListView.h"
#include "IstoolRVKunden.h"
#include "IstoolRVKip.h"
#include "mainfrm.h"

#include "TabView.h"
#include "FileDialogs.h"
#include "ViewTabElem.h"
#include "SendMailDlg.h"
#include "util.h"
#include "pilotini.h"
#include ".\istoolkundenlistview.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIstoolKundenListView

IMPLEMENT_DYNCREATE(CIstoolKundenListView, CView)

CIstoolKundenListView::CIstoolKundenListView()
{
//	 m_KundenList.m_pistoolmview = NULL; //(CIstoolMView *) this;
	 DisableOnSelectionChange = FALSE;
 	 m_KundenList.set_draw_type(DRAW_USER);
}

CIstoolKundenListView::~CIstoolKundenListView()
{

}


BEGIN_MESSAGE_MAP(CIstoolKundenListView, CView)
	//{{AFX_MSG_MAP(CIstoolKundenListView)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_NOTIFY(LVN_ITEMCHANGED, IDS_AUFTR_LV, OnSelchangeAuftrag)
	ON_COMMAND(ID_EDIT_DELETE, OnEditDelete)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DELETE, OnUpdateEditDelete)
	ON_NOTIFY(NM_RCLICK, IDS_AUFTR_LV, OnRclickKunde)
	ON_NOTIFY(NM_DBLCLK, IDS_AUFTR_LV, OnDblclickKunde)
	ON_COMMAND(IDM_AUFTR_NEU_KUNDE,OnNeuerkunde)
	ON_UPDATE_COMMAND_UI(IDM_AUFTR_NEU_KUNDE, OnUpdateNeuerkunde)
	ON_COMMAND(IDM_SEND_MAIL, OnSendMail)
	ON_UPDATE_COMMAND_UI(IDM_SEND_MAIL, OnUpdateSendMail)
	ON_NOTIFY(LVN_BEGINDRAG, IDS_AUFTR_LV, OnBegindrag)
	//}}AFX_MSG_MAP
	ON_COMMAND(ID_RESET_USERID, OnResetUserid)
	ON_UPDATE_COMMAND_UI(ID_RESET_USERID, OnUpdateResetUserid)
	ON_COMMAND(ID_BEARBEITEN_KUNDENSUCHEN, OnBearbeitenKundensuchen)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Zeichnung CIstoolKundenListView 

void CIstoolKundenListView::OnDraw(CDC* pDC)
{
	// ZU ERLEDIGEN: Code zum Zeichnen hier einfügen
}

/////////////////////////////////////////////////////////////////////////////
// Diagnose CIstoolKundenListView

#ifdef _DEBUG
void CIstoolKundenListView::AssertValid() const
{
	CView::AssertValid();
}

void CIstoolKundenListView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CIstoolKundenListView 

int CIstoolKundenListView::OnCreate(LPCREATESTRUCT CS) 
{
	if (CView::OnCreate(CS) == -1)
		return -1;
	((CIstoolDoc*)GetDocument())->m_pKListView = this;

	RECT r = {CS->x,CS->y,CS->cx,CS->cy};

	CBitmap bm;
	bm.LoadBitmap(IDB_IMAGESTAT);
	myImageList.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	myImageList.Add(&bm, RGB(255,255,255));

	DWORD dwExStyle = this->GetExStyle();

	DWORD dwStyle = (WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SHOWSELALWAYS|LVS_OWNERDATA);
	if (!m_KundenList.CreateEx(dwExStyle, dwStyle,
		r, this, IDS_AUFTR_LV))
		return -1;

	m_KundenList.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 
// 	m_KundenList.IgnoreFirst = TRUE; // erstes Element nicht sortieren

	//-----------------------------------------------------------------------
	m_KundenList.SetImageList( &myImageList, LVSIL_SMALL );

	return 0;
}

void CIstoolKundenListView::SetupDynColumns() {

	LV_COLUMN aColumn;
	int nColumnCount = m_KundenList.GetHeaderCtrl()->GetItemCount();

	// Delete all of the columns.
	int i;
	for ( i=0;i < nColumnCount;i++)
	{
	   m_KundenList.DeleteColumn(0);
	}
	
	((CFlatHeaderCtrl*) m_KundenList.GetHeaderCtrl())->m_pColumNames = &CUserData::extra_attrib_name;

	i = 0;
	POSITION pan = CUserData::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(pan);
		if (an->visible) {
			aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
			aColumn.fmt = LVCFMT_LEFT;
			aColumn.cx  = an->size;
			aColumn.pszText=an->name.GetBuffer(256);
			if (i==0) {
				aColumn.iSubItem = -1;
				m_KundenList.InsertColumn(0,&aColumn);
			} else {
				aColumn.iSubItem =  an->order;
				m_KundenList.InsertColumn(an->order,&aColumn);
			}
			m_KundenList.SetColumnType(an->order,an->sorttype);
			++i;
		}
		CUserData::extra_attrib_name.GetNext(pan);
	}
}

void draw_user( int index, int subindex) {

}

void CIstoolKundenListView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	m_KundenList.MoveWindow( 0, 0, cx, cy );
	if (cy) {
		CString ss;
		ss.Format("%d",cy);
		Cpilotini::WriteSPilotProfileString("windowpos","kundensplitv_y1",ss);
	}
}

void CIstoolKundenListView::OnInitialUpdate() 
{
	CView::OnInitialUpdate();
	m_KundenList.ConnectToStatusBar(&(pMFRAME->m_wndStatusBar), 4, TRUE);
	SetupDynColumns();
	showKundenList();
}


void CIstoolKundenListView::showKundenList(CKundenFilter *f) {
	m_KundenList.set_draw_type(DRAW_USER);
	m_pdoc = (CIstoolDoc*) GetDocument();
	CUserDataList &sl = m_pdoc->myuserlist;

	POSITION p = sl.GetHeadPosition();
	m_KundenList.deleteAllItems(); 


	if (p) {
		while (p) {
			CUserData* u = sl.GetAt(p);
			if (f) { //filtern
				if (f->dofilter(u))
					m_KundenList.addItem((CObject*) u);
			} 
			else // alle aufnehmen
				m_KundenList.addItem((CObject*) u);
			sl.GetNext(p);
		}  
		// force redraw
		m_KundenList.redraw();
		//SetItemCount(sl.GetCount());
	}
	m_KundenList.ReSortItems();
}

// Aktuelle Einstellung der Listenheader für Serialisierung sichern
void CIstoolKundenListView::saveListHeader() {
	int cnt = m_KundenList.m_wndFlatHeader.GetItemCount();
	CString Name;
	HDITEM aHeaderItem;

	POSITION pan = CUserData::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(pan);
		an->visible = FALSE;
		for(int i=0; i < cnt; ++i) {
			aHeaderItem.mask = HDI_TEXT|HDI_WIDTH|HDI_ORDER;
			aHeaderItem.cchTextMax = 256;
		 	aHeaderItem.pszText = Name.GetBuffer(256);
			m_KundenList.m_wndFlatHeader.GetItem(i,&aHeaderItem);
			if (an->name == Name) {
				an->visible = TRUE;
				an->size = aHeaderItem.cxy;
				an->order = aHeaderItem.iOrder;
			}	 
		}
		CUserData::extra_attrib_name.GetNext(pan);
	}
}

void CIstoolKundenListView::OnNeuerkunde() 
{
	if (pISTOOLDOC->m_rvkip->m_bPinned) return;

	CUserData* u = (CUserData *) new CUserData;

	int index = -1;
	if ((index = m_KundenList.GetNextItem(-1,LVNI_FOCUSED)) > 0)
		m_KundenList.SetItemState(index,0,LVIS_SELECTED);
	else {
		index = 1; // oder bei 1
		m_KundenList.SetItemState(0,0,LVIS_SELECTED);
	}

	pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEWKUNDEN);
	CIstoolRVKunden* pView = (CIstoolRVKunden*) pMFRAME->GetRightPaneView();

	// Neuen User vorbelegen mit ID und Login
	u->setIdNr(CUserData::FindFirstFreeId());

	u->cttype=CUserData::CustomerType::CT_NORMAL;
	pView->UpdatePropSheet(u, 0, EDIT_ITEM_NEW, NULL); 
	pView->SetTitle("Neuer Kunde");		
}


void CIstoolKundenListView::OnUpdateNeuerkunde(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));	
}

void CIstoolKundenListView::OnEigenschaften() {

	int index;

	CFlatVListCtrl *view = &m_KundenList;

	if (pISTOOLDOC->m_rvkip->m_bPinned) return;

	pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEWKUNDEN);
	CIstoolRVKunden* pView = (CIstoolRVKunden*) pMFRAME->GetRightPaneView();
	if ((index = view->GetNextItem(-1,LVNI_SELECTED)) == 0) { //neuer Kunde ODER neue Suche
		if (m_KundenList.get_draw_type() == DRAW_USER) {
			CUserData* u = (CUserData *) new CUserData;

			// Neuen User vorbelegen mit ID und Login
			u->setIdNr(CUserData::FindFirstFreeId());

			u->cttype=CUserData::CustomerType::CT_NORMAL;
			pView->UpdatePropSheet(u, index, EDIT_ITEM_NEW, NULL); 
			pView->SetTitle("Neuer Kunde");		
		} else if (m_KundenList.get_draw_type() == DRAW_USER_SEARCH) {
			OnBearbeitenKundensuchen();
			//Fenster unterhalb	aktualisieren
			//CUserData *ud = (CUserData*) m_KundenList.GetItemData(index);
			m_pKundenAuftrListView->UpdateListData(NULL);
		}

	} else if ((index = view->GetNextItem(-1,LVNI_SELECTED)) >= 1) {	
			CUserData* u = (CUserData*)m_KundenList.GetItemData(index);
			ASSERT (u);
			pView->UpdatePropSheet(u, index, EDIT_ITEM_OK, NULL); 
			pView->SetTitle((CString)"Kunde [" +u->name + "," + u->firma + "," + u->GetIdNr() + "]");
	}	
	
	if ((index = m_KundenList.GetNextItem(-1,LVNI_SELECTED))> 0) {
		//Fenster unterhalb	aktualisieren
		CUserData *ud = (CUserData*) m_KundenList.GetItemData(index);
		m_pKundenAuftrListView->UpdateListData(ud);
	}			


}



void CIstoolKundenListView::OnSelchangeAuftrag(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (DisableOnSelectionChange) return; // kein update
	if (!pNMHDR) return;
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;


	if ((pNMListView->uNewState == 3) ||	// Neues Item Selektiert
		(pNMListView->uOldState == 0)) {
		//CWnd* pwnd = GetFocus();			// Zuletzt fokussiertes Fenster holen
		if ((m_KundenList.GetNextItem(-1,LVNI_SELECTED) > 0) && 
			(pNMListView->uChanged != 4)) {	/* Hierdurch wird Fehler abgefangen, wenn 
											 Spaltenköpfe gedrückt werden */
			OnEigenschaften();
		} else {
			if (m_KundenList.get_draw_type() == DRAW_USER) OnNeuerkunde();
			//else if (m_KundenList.get_draw_type() == DRAW_USER_SEARCH) OnBearbeitenKundensuchen();
		}
		//pwnd->SetFocus();
	}
}

void CIstoolKundenListView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
	SetupDynColumns();
	//showKundenList();
}


void CIstoolKundenListView::OnEditDelete() {
   if (AfxMessageBox("Möchten Sie die ausgewählten Kunden wirklich löschen?", MB_YESNO) != IDYES) return; 
	DoEditDelete();
}



void CIstoolKundenListView::DoEditDelete() {
	int index;
	CArray<int, int> myArray;

    CIstoolDoc* d = (CIstoolDoc*) GetDocument();
	CUserDataList &sl = d->myuserlist;

	int count = m_KundenList.GetSelectedCount();
	//if (count > 1) // Sicherheitsabfrage
	//	if (IDYES != AfxMessageBox("Sie haben mehrere Elemente ausgewählt.\nWollen Sie, dass die Operation\nmit allen Elementen ausgeführt wird ?",MB_YESNO))
	//		return;

	CUserData *x;
	if ((index = m_KundenList.GetNextItem(-1,LVNI_FOCUSED))> 0) {

		CWaitCursor c;

		// Sheeet deaktivieren
		CKundenSheet *propSheet;
		CIstoolRVKunden* pView =
				(CIstoolRVKunden*) pMFRAME->GetRightPaneView();

		propSheet = pView->UpdatePropSheet(0,0,EDIT_NO_OPERATION,0);
		propSheet->SetTitle("Kein Kunde selektiert");		

		
		POSITION pos = m_KundenList.GetFirstSelectedItemPosition();
		while (pos)
		{
            if(0==(index = m_KundenList.GetNextSelectedItem(pos))) continue;  // index 0 überspringen
	 		myArray.InsertAt(0,index); //merken und Reihenfolge drehen
	 		x = (CUserData*) m_KundenList.GetItemData(index);
 		
   		    POSITION p =  sl.Find(x);
		    delete x; // Deletion avoids memory leak.
 			sl.RemoveAt(p); // aus Liste  entfernen
		}

		DisableOnSelectionChange = TRUE; // kein Update erlauben
		for(int i=0; i <= myArray.GetUpperBound(); ++i) 
		{
		  m_KundenList.deleteItem(myArray[i]);
		}
		DisableOnSelectionChange = FALSE;

		GetDocument()->SetModifiedFlag(TRUE);
	}
	//Vorsichtshalber zu Null setzen weil kein Kunde selektiert
	m_pKundenAuftrListView->UpdateListData(NULL);
}

void CIstoolKundenListView::OnUpdateEditDelete(CCmdUI* pCmdUI) 
{
	if (m_KundenList.GetNextItem(-1,LVNI_FOCUSED) >= 0)
		pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
	else
	    pCmdUI->Enable(false);	
}

void CIstoolKundenListView::QuitEditUser(CUserData *u, int action, int index, CUserData* save, BOOL bAfterSwitching)
{
	DisableOnSelectionChange = TRUE;

	switch(action) {
	case EDIT_NO_OPERATION: break;

	case EDIT_ITEM_NEW_ABORT:
			delete u;
			break;
	case EDIT_ITEM_NEW:
			u->Modified = CUtil::GetModiTime(); // Damit dieser Kunde auf jeden Fall mit hochgespielt wird!
			((CIstoolDoc*)GetDocument())->myuserlist.AddHead(u);
			u->cttype=CUserData::CustomerType::CT_NORMAL;
			m_KundenList.SetItemState(0,0,LVIS_SELECTED);
			m_KundenList.insertItem(u,1);
			DisableOnSelectionChange = FALSE;
			//if (!bAfterSwitching)
			m_KundenList.SetItemState(1,LVIS_SELECTED,LVIS_SELECTED);
			((CIstoolDoc*)GetDocument())->SetModifiedFlag(TRUE);
			break;
	case EDIT_ITEM_OK:
			m_KundenList.deleteItem(index,FALSE); // kein redraw 
			m_KundenList.insertItem(u,index);	// Update Data

			DisableAllItems();

			if (!bAfterSwitching)
				m_KundenList.SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);
			((CIstoolDoc*)GetDocument())->SetModifiedFlag(TRUE);
			break;
	}
	DisableOnSelectionChange = FALSE;
}

void CIstoolKundenListView::OnRclickKunde(NMHDR* pNMHDR, LRESULT* pResult) {
	CPoint curPoint;
	GetCursorPos(&curPoint);
	ScreenToClient(&curPoint);

	LVHITTESTINFO lvhti;

	// Clear the subitem text the user clicked on.
	lvhti.pt = curPoint;
	m_KundenList.SubItemHitTest(&lvhti);
	if (lvhti.iItem <= 0) {
		*pResult = 0;
		return;
	}

	OnEigenschaften(); // Property View rechts anzeigen

	CMenu popMenu;
	popMenu.LoadMenu(IDR_AUFTRMENU);
	
	CPoint posMouse;
	GetCursorPos(&posMouse);

	popMenu.GetSubMenu(0)->TrackPopupMenu(0,posMouse.x,posMouse.y,AfxGetMainWnd());
	
	*pResult = 0;		
}

void CIstoolKundenListView::OnDblclickKunde(NMHDR* pNMHDR, LRESULT* pResult) {
	if (m_KundenList.get_draw_type() != DRAW_USER_SEARCH) { *pResult = 0; return; }
	OnEigenschaften(); // Property View rechts anzeigen
}


void CIstoolKundenListView::OnSendMail() 
{
	CSendMailDlg dlg;
	pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
	CUserData* x;
	CString Recipients;
	int count = 0;

	CIstoolDoc *pdoc = (CIstoolDoc*) GetDocument();

	POSITION pos = m_KundenList.GetFirstSelectedItemPosition();
	while (pos)
	{
		int index;
		if(0==(index = m_KundenList.GetNextSelectedItem(pos))) continue;  // index 0 überspringen
	 	x = (CUserData*) m_KundenList.GetItemData(index);
		x->lastmail= CTime::GetCurrentTime();
		Recipients += (CString) x->GetIdNr() + ";";
		++count;
   	}	
	dlg.m_anzahl_empf = count;

	dlg.m_subject= pdoc->m_shop.last_mail_subject;
	dlg.m_from = pdoc->m_shop.last_mail_from;
	dlg.m_template= pdoc->m_shop.last_mail_template;

#define MAXTEMPLATE 32000
	char buffer[MAXTEMPLATE];
	int len;
	CString ext;
	if ((dlg.DoModal() == IDOK) && (dlg.m_saveexit == FALSE))  {
		
		pdoc->m_shop.last_mail_subject = dlg.m_subject;
		pdoc->m_shop.last_mail_from = dlg.m_from ;
		pdoc->m_shop.last_mail_template = dlg.m_template;

		try
		{	
			CFile* fr = new CFile(pdoc->m_shop.m_Catalog + "\\" + dlg.i_template,
								  CFile::modeRead);
			CString fname = fr->GetFileName();
			int pointpos = fname.ReverseFind('.');
			ext = (fname.Right(fname.GetLength() - pointpos -1));
			len=fr->Read(buffer,MAXTEMPLATE);	//max 64k
			fr->Close();
		}
		catch( CFileException* e )
		{
			e->ReportError();
			return;
		}
		buffer[len] = 0x0;

		if (len >= MAXTEMPLATE -1) {
			AfxMessageBox("Achtung: Mailvorlage ist zu lang\nAktion wird abgebrochen!",
			MB_ICONEXCLAMATION|MB_OK);
			return;
		}
		CString postdata;
		CString mailbody = buffer;

		CString subj;

		postdata += "subject=" + CUtil::URLEncode(dlg.i_subject);
		postdata += "&from=" + CUtil::URLEncode(dlg.i_from);
		postdata += "&recipients=" + CUtil::URLEncode(Recipients);
		postdata += "&type=" + CUtil::URLEncode(ext);
		postdata += "&body=" + CUtil::URLEncode(mailbody);

		CString doc;
		CString key;
		
		key.Format("%d",CUtil::GetOldLicenseKey(pdoc->m_shop.WebServer,pdoc->m_shop.LicenseKey)/31917);
	
		
		if (pdoc->m_shop.m_destin) { //Internet
			if (pdoc->m_shop.CgiOnSrvAlias.IsEmpty()) {
				doc = pdoc->m_shop.WebServer + "/"
					+ pdoc->m_shop.CgiOnServer + "/" + CC_iboshop + "?smail,"
					+ key;
			} else {
				doc = pdoc->m_shop.WebServer + "/"
					+ pdoc->m_shop.CgiOnSrvAlias + "/" + CC_iboshop + "?smail,"
					+ key;
			}
		} else {
			doc = pdoc->m_shop.LocWebServer + "/" + CC_iboshop + "?smail," + key;
		}
		pdoc->m_pHTMLView->navigate(doc,postdata);

	} 
	if (dlg.m_saveexit) { // speichern ohne mails senden
		pdoc->m_shop.last_mail_subject = dlg.m_subject;
		pdoc->m_shop.last_mail_from = dlg.m_from ;
		pdoc->m_shop.last_mail_template = dlg.m_template;
 
	}
}

void CIstoolKundenListView::OnUpdateSendMail(CCmdUI* pCmdUI) 
{
	if (m_KundenList.GetNextItem(-1,LVNI_FOCUSED) >= 0)
		pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
	else
	    pCmdUI->Enable(false);		
}

void CIstoolKundenListView::OnBegindrag(NMHDR* pNMHDR, LRESULT* pResult)    // sre verändert
{
	
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	int index = pNMListView->iItem;
	// Hier werden falsche Selektionen korrigiert
	for (int icount = 1; icount < m_KundenList.GetItemCount(); icount++) {
		if (index == icount) {
			m_KundenList.SetItemState(icount, LVIS_SELECTED, LVIS_SELECTED);
			m_KundenList.SetItemState(icount, LVIS_FOCUSED , LVIS_FOCUSED );
		} else {
			m_KundenList.SetItemState(icount, 0, LVIS_SELECTED);
			m_KundenList.SetItemState(icount, 0, LVIS_FOCUSED );
		}
	}
}

UINT CIstoolKundenListView::DisableAllItems() {
	UINT res = 0;
	for (int i = 0; i < m_KundenList.GetItemCount(); i++) {
		//if (m_KundenList.GetItemState(i, LVIF_STATE) != 0) {
			m_KundenList.SetItemState(i, 0, LVIS_SELECTED);
			m_KundenList.SetItemState(i, 0, LVIS_FOCUSED );
			res++;
		//}
	}
	return res;
}

#include "ResetUserid.h"
void CIstoolKundenListView::OnResetUserid()
{
	CUserData* pOldUser = NULL;
	POSITION pos = m_KundenList.GetFirstSelectedItemPosition();
	int selIndex = -1;
	while (pos)
	{
		int index;
		if(0==(index = m_KundenList.GetNextSelectedItem(pos))) continue;  // index 0 überspringen
	 	pOldUser = (CUserData*) m_KundenList.GetItemData(index);
		selIndex = index;
		break;
   	}	

	CIstoolRVKunden* pView =
		(CIstoolRVKunden*) pMFRAME->GetRightPaneView();
	CKundenSheet *propSheet = pView->UpdatePropSheet(0,0,EDIT_NO_OPERATION,0);
	propSheet->SetTitle("Kein Kunde selektiert");
	DisableOnSelectionChange = TRUE; // kein Update erlauben
		
	CResetUserid dlg((CString)pOldUser->GetIdNr(), &m_pdoc->myuserlist);
	if (dlg.DoModal() == IDOK) {
		CString olduserid = CString(pOldUser->GetIdNr());
		CString newuserid = dlg.GetNewUserid();
		CUserData* pNew = new CUserData(newuserid, pOldUser);
		m_pdoc->myuserlist.AddHead(pNew);
		DoEditDelete();
		m_KundenList.insertItem(pNew, selIndex);

		// In Aufträgen nach der alten Kundennummer suchen und auf die neue ändern
		COrderItemList *ol = &((m_pdoc->mystats.GetHead())->myorders);
		POSITION pos = ol->GetHeadPosition();
		while (pos) {
			COrderItem* p = ol->GetAt(pos);
			if (p->kundennr == olduserid) {
				p->SetKundenNr(newuserid);
			}
			ol->GetNext(pos);
		}

		m_pdoc->SetModifiedFlag(true);
	}

	DisableOnSelectionChange = FALSE;
	//Vorsichtshalber zu Null setzen weil kein Kunde selektiert
	//m_pKundenAuftrListView->UpdateListData(NULL);
}

void CIstoolKundenListView::OnUpdateResetUserid(CCmdUI *pCmdUI)
{
	UINT count = m_KundenList.GetSelectedCount();
	pCmdUI->Enable((count == 1));
}

#include "suchen_kunden.h"
void CIstoolKundenListView::OnBearbeitenKundensuchen()
{
	// evtl. aktiviertes Sheet deaktivieren
	CView* pView = pMFRAME->GetRightPaneView();
	if (pView->GetRuntimeClass() == RUNTIME_CLASS(CIstoolRVKunden)) {
		CIstoolRVKunden* pRView = (CIstoolRVKunden*) pView;
		CKundenSheet *propSheet = pRView->UpdatePropSheet(0,0,EDIT_NO_OPERATION,0);
		propSheet->SetTitle("Kein Kunde selektiert");
	}

	CUserDataList out;
	CSuchen_Kunden dlg(&m_pdoc->myuserlist, &out, &m_pdoc->mykfilter);
	int nFilterCount = m_pdoc->mykfilter.GetCount();
	
	if (dlg.DoModal() == IDOK) {
		m_KundenList.set_draw_type(DRAW_USER_SEARCH);
		m_KundenList.deleteAllItems();
		
		POSITION pos = out.GetHeadPosition();
		while (pos) {
			CUserData* pUser = out.GetAt(pos);
			m_KundenList.addItem((CObject*) pUser);
			out.GetNext(pos);
		}
		m_KundenList.redraw();
	}

	// Kundenfilter neu darstellen, falls User einen neue(n) angelegt hat
	if (m_pdoc->mykfilter.GetCount() > nFilterCount) {
		// Erst mal die alten Filter entfernen
		HTREEITEM htdel = NULL;
		while (htdel = m_pdoc->m_pTabView->m_t_auftr.GetChildItem(m_pdoc->m_pTabView->t_userroot)) {
			m_pdoc->m_pTabView->m_t_auftr.DeleteItem(htdel);
		}

		// Jetzt neu aufbauen
		POSITION pos = m_pdoc->mykfilter.GetTailPosition();
		while (pos) {
			CKundenFilter* pFilter = m_pdoc->mykfilter.GetAt(pos);
			int img = 15;
			m_pdoc->m_pTabView->m_t_auftr.InsertItem(TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
				pFilter->name,img,img,0,0,(long)pFilter,m_pdoc->m_pTabView->t_userroot,TVI_FIRST);
			m_pdoc->mykfilter.GetPrev(pos);
		}
		m_pdoc->SetModifiedFlag(TRUE);
		m_pdoc->m_pTabView->m_t_auftr.RedrawWindow();
	}
}
