// IstoolAuftrListView.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolAuftrListView.h"
#include "IstoolDoc.h"
#include "HTMLView.h"
#include "statobj.h"
#include "OrderItemInfo.h"
#include "IstoolAuftrSView.h"
#include "TabView.h"
#include "FileDialogs.h"
#include "mainfrm.h"
#include "istoolrvorder.h"
#include "istoolmview.h"
#include "ordersheet.h"
#include "pilotini.h"
#include "Util.h"
#include "CatAttrib.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIstoolAuftrListView

IMPLEMENT_DYNCREATE(CIstoolAuftrListView, CView)

CIstoolAuftrListView::CIstoolAuftrListView()
{
	//m_AuftrList.m_pistoolmview = NULL; //(CIstoolMView *) this;
	m_puserdata = NULL;
	isinkundenview = FALSE;
	in_delete_mode = FALSE;
	m_bViewingSearchResults = FALSE;
	m_AuftrList.set_draw_type(DRAW_ORDER); // für Callback in CFlatVListCtrl
}

CIstoolAuftrListView::~CIstoolAuftrListView()
{

}

BOOL CIstoolAuftrListView::dirty = FALSE;


BEGIN_MESSAGE_MAP(CIstoolAuftrListView, CView)
	//{{AFX_MSG_MAP(CIstoolAuftrListView)
	ON_WM_SIZE()
	
	ON_NOTIFY(NM_RCLICK, IDS_AUFTR_LV, OnRclickAuftrag)
	ON_COMMAND(ID_EDIT_DELETE, OnEditDelete)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DELETE, OnUpdateEditDelete)
	ON_UPDATE_COMMAND_UI(ID_DRUCK_XML,OnUpdateAnzeigeXml)
	ON_COMMAND(ID_ANZEIGE_XML, OnAnzeigeXml)
	ON_COMMAND(ID_DRUCK_XML, OnDruckeXml)
	ON_COMMAND(ID_KUNDE_AUS_AUFTRAG,OnKundeAusAuftrag)
	ON_UPDATE_COMMAND_UI(ID_KUNDE_AUS_AUFTRAG,OnUpdateKundeAusAuftrag)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT,OnUpdateFilePrintPreview)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT,OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT,OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW,OnFilePrintPreview)
	ON_COMMAND(ID_EXPORT_XML, OnExportXml)
	ON_UPDATE_COMMAND_UI(ID_ANZEIGE_XML,OnUpdateAnzeigeXml)
	ON_UPDATE_COMMAND_UI(ID_KUNDE_AUS_AUFTRAG,OnUpdateEditDelete)
	ON_UPDATE_COMMAND_UI(ID_EXPORT_XML, OnUpdateAnzeigeXml)
	//}}AFX_MSG_MAP
	ON_WM_CREATE()
	ON_COMMAND(ID_BEARBEITEN_AUFTRAGSUCHEN, OnBearbeitenAuftragsuchen)
END_MESSAGE_MAP()


int CIstoolAuftrListView::OnCreate(LPCREATESTRUCT CS)
{
	if (CView::OnCreate(CS) == -1)
		return -1;

//	((CIstoolDoc*)GetDocument())->m_pKListView = this;
	// Give the document a pointer to this view
	((CIstoolDoc*)GetDocument())->m_pAListView = this;

	RECT r = {CS->x,CS->y,CS->cx,CS->cy};

	CBitmap bmp;
	bmp.LoadBitmap(IDB_IMAGESTAT);
	myImageList.Create(16, 16, ILC_COLOR16|ILC_MASK, 1, 1);
	myImageList.Add(&bmp, RGB(255,255,255));

	//myImageList.Create( IDB_IMAGESTAT, 16, 1, RGB(255,255,255) );

	DWORD dwExStyle = this->GetExStyle();


	DWORD dwStyle = (WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SHOWSELALWAYS|LVS_OWNERDATA);
	if (!m_AuftrList.CreateEx(dwExStyle, dwStyle,
		r, this, IDS_AUFTR_LV))
		return -1;

	m_AuftrList.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 
// 	m_KundenList.IgnoreFirst = TRUE; // erstes Element nicht sortieren

	//-----------------------------------------------------------------------
	m_AuftrList.SetImageList( &myImageList, LVSIL_SMALL );

	// TODO:  Fügen Sie Ihren spezialisierten Erstellcode hier ein.

	return 0;
}

/////////////////////////////////////////////////////////////////////////////
// Zeichnung CIstoolAuftrListView 

void CIstoolAuftrListView::OnDraw(CDC* pDC)
{
	if (isinkundenview && dirty) {//Updaten wegen Löschen
		showOrderList();
		dirty = FALSE;
	}
}

/////////////////////////////////////////////////////////////////////////////
// Diagnose CIstoolAuftrListView

#ifdef _DEBUG
void CIstoolAuftrListView::AssertValid() const
{
	CView::AssertValid();
}

void CIstoolAuftrListView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CIstoolAuftrListView 

void CIstoolAuftrListView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	m_AuftrList.MoveWindow( 0, 0, cx, cy );
	CString ss;
	ss.Format("%d",cy);
	if (cy) {
		if (isinkundenview) 
			Cpilotini::WriteSPilotProfileString("windowpos","kundensplitv_y2",ss);
		else 
			Cpilotini::WriteSPilotProfileString("windowpos","auftrsplitv_y1",ss);
	}
}
void CIstoolAuftrListView::SetupDynColumns() {

	LV_COLUMN aColumn;
	int nColumnCount = m_AuftrList.GetHeaderCtrl()->GetItemCount();

	// Delete all of the columns
	int i;
	for (i=0;i < nColumnCount;i++)
	{
	   m_AuftrList.DeleteColumn(0);
	}
	
	((CFlatHeaderCtrl*) m_AuftrList.GetHeaderCtrl())->m_pColumNames = &COrderItem::extra_attrib_name;

	POSITION pan = COrderItem::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(pan);
		if (an->visible) {
			aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
			aColumn.fmt = LVCFMT_LEFT;
			aColumn.cx  = an->size;
			aColumn.pszText=an->name.GetBuffer(256);
			if (i==0) {
				aColumn.iSubItem = -1;
				m_AuftrList.InsertColumn(0,&aColumn);
				m_AuftrList.SetColumnType(an->order,an->sorttype);
			} else {
				aColumn.iSubItem =  an->order;
				m_AuftrList.InsertColumn(an->order,&aColumn);
				m_AuftrList.SetColumnType(an->order,an->sorttype);
			}
			++i;
		}
		COrderItem::extra_attrib_name.GetNext(pan);
	}
}


// Aktuelle Einstellung der Listenheader für Serialisierung sichern
void CIstoolAuftrListView::saveListHeader() {
	int cnt = m_AuftrList.m_wndFlatHeader.GetItemCount();
	CString Name;
	HDITEM aHeaderItem;

	POSITION pan = COrderItem::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(pan);
		an->visible = FALSE;
		for(int i=0; i < cnt; ++i) {
			aHeaderItem.mask = HDI_TEXT|HDI_WIDTH|HDI_ORDER;
			aHeaderItem.cchTextMax = 256;
		 	aHeaderItem.pszText = Name.GetBuffer(256);
			m_AuftrList.m_wndFlatHeader.GetItem(i,&aHeaderItem);
			if (an->name == Name) {
				an->visible = TRUE;
				an->size = aHeaderItem.cxy;
				an->order = aHeaderItem.iOrder;
			}	 
		}
		COrderItem::extra_attrib_name.GetNext(pan);
	}
}



void CIstoolAuftrListView::OnInitialUpdate() 
{
	m_puserdata = NULL;
	CView::OnInitialUpdate();
	m_AuftrList.ConnectToStatusBar(&(pMFRAME->m_wndStatusBar), 4, FALSE);
	SetupDynColumns();
	showOrderList();
}

void CIstoolAuftrListView::showOrderList() {
	m_bViewingSearchResults = FALSE;

	m_pdoc = (CIstoolDoc*) GetDocument();
	CStatObjList &sl = m_pdoc->mystats;

	if (m_pdoc->mystats.IsEmpty()) return;
	CStatObj *s = m_pdoc->mystats.GetHead();

	POSITION p = s->myorders.GetHeadPosition();
	m_AuftrList.deleteAllItems(); 

	if (p) {
		while (p) {
			COrderItem* oi = s->myorders.GetAt(p);
			if (m_puserdata) {
				if ((CString) m_puserdata->GetIdNr() == oi->kundennr) {
					m_AuftrList.addItem(oi); // Nur mit gleicher Kundennummer
				}
	 		}
			else 
				m_AuftrList.addItem(oi); //Alle Aufträge
	
			s->myorders.GetNext(p);
		}  
	}
	m_AuftrList.redraw();
}

void CIstoolAuftrListView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
	showOrderList();
}

void CIstoolAuftrListView::OnRclickAuftrag(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint curPoint;
	GetCursorPos(&curPoint);
	ScreenToClient(&curPoint);

	CMenu popMenu;
	popMenu.LoadMenu(IDR_AUFTRMENU1);
	
	CPoint posMouse;
	GetCursorPos(&posMouse);

	popMenu.GetSubMenu(0)->TrackPopupMenu(0,posMouse.x,posMouse.y,AfxGetMainWnd());
	
	*pResult = 0;
}


#include "istoolkundenlistview.h"
#include ".\istoolauftrlistview.h"
void CIstoolAuftrListView::OnEditDelete() 
{
	if (AfxMessageBox("Möchten Sie die ausgewählten Aufträge wirklich löschen?", MB_YESNO) != IDYES) return; 
	int index;
	COrderItem* x;
	CArray<int, int> myArray;

	if (pMFRAME) {
		CIstoolRVOrder* pOrderView = NULL;
		CView* pView = pMFRAME->GetRightPaneView();
		// Falls rechts zb die Bestelldatenvorlage angezeigt wird MUSS umgeswitcht werden
		// Andernfalls stürzt SP evtl ab, da pOrderView vom falschen Datentyp ist.
		if (!pView->IsKindOf(RUNTIME_CLASS(CIstoolRVOrder))) {
			pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEWORDER);
		}
		pOrderView = (CIstoolRVOrder*) pMFRAME->GetRightPaneView();
		pOrderView->UpdatePropSheet(NULL, 0, 0, NULL, &m_AuftrList);
	}
	
	CIstoolDoc* d = (CIstoolDoc*) GetDocument();
	CStatObjList &sl = d->mystats;
	if (sl.IsEmpty()) return; 

	int count = m_AuftrList.GetSelectedCount();
	//if (count > 1) // Sicherheitsabfrage
	//	if (IDYES != AfxMessageBox("Sie haben mehrere Elemente ausgewählt.\nWollen Sie, dass die Operation\nmit allen Elementen ausgeführt wird ?",MB_YESNO))
	//		return;

	if ((index = m_AuftrList.GetNextItem(-1,LVNI_SELECTED))>= 0) {
		POSITION pos = m_AuftrList.GetFirstSelectedItemPosition();
		while (pos)
		{
			index = m_AuftrList.GetNextSelectedItem(pos);
	 		myArray.InsertAt(0,index); //merken und Reihenfolge drehen
	 		x = (COrderItem*) m_AuftrList.GetItemData(index);
 		
   		    POSITION p =  sl.GetHead()->myorders.Find(x); 
			if (p) {
				delete x; // Deletion avoids memory leak.
 				sl.GetHead()->myorders.RemoveAt(p); // aus Liste  entfernen
			}
		}

		in_delete_mode = TRUE; // kein update
		for(int i=0; i <= myArray.GetUpperBound(); ++i) 
		{
		  m_AuftrList.deleteItem(myArray[i]);
		}
		in_delete_mode = FALSE; // update erlauben

		dirty = TRUE; //anderen View aktualisieren
		GetDocument()->SetModifiedFlag(TRUE);
	}

	if ((index = m_pdoc->m_pKListView->m_pKundenAuftrListView->m_AuftrList.GetNextItem(-1,LVNI_SELECTED))>= 0) {
		m_pdoc->m_pKListView->m_pKundenAuftrListView->UpdateListData(NULL);
	}

}

void CIstoolAuftrListView::OnUpdateEditDelete(CCmdUI* pCmdUI) 
{
	//löschen nur im Auftragsview
	if ((m_AuftrList.GetNextItem(-1,LVNI_SELECTED) >= 0) && (!isinkundenview))
		pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
	else
	    pCmdUI->Enable(false && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));	
}

void CIstoolAuftrListView::OnUpdateAnzeigeXml(CCmdUI* pCmdUI) 
{
	int t;
	if ((t = m_AuftrList.GetNextItem(-1,LVNI_FOCUSED))>= 0) {
		if (m_AuftrList.GetItemData(t)) {
			COrderItem *oi = (COrderItem*)(m_AuftrList.GetItemData(t));
			// gleichzeitig im HTML-Fenster darstellen	
			if (!oi->xmlorder.IsEmpty()) {
				pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
				return;
			}
		}
	}
	pCmdUI->Enable(false);
}


void CIstoolAuftrListView::OnAnzeigeXml() 
{
	int t;
	if ((t = m_AuftrList.GetNextItem(-1,LVNI_FOCUSED))>= 0) {
		if (m_AuftrList.GetItemData(t)){

			COrderItem *oi = (COrderItem*)(m_AuftrList.GetItemData(t));
			CIstoolDoc* pdoc = (CIstoolDoc*) GetDocument(); 

			// gleichzeitig im HTML-Fenster darstellen	
			if (!oi->xmlorder.IsEmpty()) {
				CString extension = "xml"; //default
				// Dateiendung aus Bestelldatenvorlag des Standardhaendlers
				// ermitteln.
				POSITION p = pdoc->myhaendlerlist.GetHeadPosition();
				while(p) {
					CHaendlerData* hl = pdoc->myhaendlerlist.GetAt(p);
					if (hl->Getstandard()) {
						extension = hl->m_bestelldaten_vorl.GetExtension();
						break;
					}
					pdoc->myhaendlerlist.GetNext(p);
				}
			
				CString wbuffer = oi->xmlorder;	
				if ((extension != "xml") || m_pdoc->m_shop.m_exp_xmltoansi) {
							wbuffer = CUtil::UTF8toANSI(wbuffer);
				}

				CString filename  = pdoc->m_shop.m_Catalog + "/_temp_order." + extension; 
				TRY
				{	
					CStdioFile* f = new CStdioFile(filename, CFile::modeCreate | CFile::modeWrite | CFile::typeText );
					f->WriteString(wbuffer);
					f->Close();
					delete f;
					CString data = pdoc->m_shop.m_Catalog;
					pdoc->m_pHTMLView->navigate(filename);
					pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
				}
				CATCH( CFileException, e )
				{
					CString err;
					err.Format("Fehler: %d",e->m_cause);
					AfxMessageBox("Fehler beim Erstellen der Temporären XML-Dateien\n" + err,
					MB_ICONEXCLAMATION);
				}
				END_CATCH
			}
		}
	}
}

void CIstoolAuftrListView::OnDruckeXml() {
	((CIstoolDoc*) GetDocument())->m_pHTMLView->Print();
}


void CIstoolAuftrListView::OnKundeAusAuftrag() 
{
	int t;
	COrderItem* oi;
	if ( (t = m_AuftrList.GetNextItem(-1,LVNI_FOCUSED)) >= 0 ) {

		if ( ((CObject*)(m_AuftrList.GetItemData(t)))->IsKindOf(RUNTIME_CLASS(COrderItem)) ) {
			oi = (COrderItem*) m_AuftrList.GetItemData(t);
			((CIstoolDoc*) GetDocument())->m_pTabView->KundeAusAuftrag(oi);
		}
	}
}

void CIstoolAuftrListView::OnUpdateKundeAusAuftrag(CCmdUI* pCmdUI) {
	int t;
	COrderItem* oi;
	if ( (t = m_AuftrList.GetNextItem(-1,LVNI_FOCUSED)) >= 0 ) {

		if ( ((CObject*)(m_AuftrList.GetItemData(t)))->IsKindOf(RUNTIME_CLASS(COrderItem)) ) {
			oi = (COrderItem*) m_AuftrList.GetItemData(t);
			if ((oi->kundennr.IsEmpty()) || (oi->kundennr == "-1") && 
				(!m_pdoc->m_shop.kundeauto)) { // nur falls es noch kein Kunde ist
				pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
				return;
			}
		}
	}		
	pCmdUI->Enable(FALSE);
}


void CIstoolAuftrListView::OnUpdateFilePrintPreview(CCmdUI* pCmdUI) {
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolAuftrListView::OnUpdateFilePrint(CCmdUI* pCmdUI)  {
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolAuftrListView::OnFilePrint() 
{
	//XXXm_pOrderItemInfo->ExFilePrint();
	ASSERT(pMFRAME);
	ASSERT(pMFRAME->GetRightPaneView());
	if (pMFRAME->GetRightPaneView()->IsKindOf(RUNTIME_CLASS(CIstoolRVOrder))) {
		CIstoolRVOrder* pV = (CIstoolRVOrder*)pMFRAME->GetRightPaneView();
		if (pV->m_pSheet) {
			if (pV->m_pSheet->m_PageStatus) {
				if (pV->m_pSheet->m_PageStatus.m_pInfoWnd) {
					pV->m_pSheet->m_PageStatus.m_pInfoWnd->ExFilePrint();
				}
			
			}
		}
	}
}

void CIstoolAuftrListView::OnFilePrintPreview() 
{
	ASSERT(pMFRAME);
	ASSERT(pMFRAME->GetRightPaneView());
	if (pMFRAME->GetRightPaneView()->IsKindOf(RUNTIME_CLASS(CIstoolRVOrder))) {
		CIstoolRVOrder* pV = (CIstoolRVOrder*)pMFRAME->GetRightPaneView();
		if (pV->m_pSheet) {
			if (pV->m_pSheet->m_PageStatus) {
				if (pV->m_pSheet->m_PageStatus.m_pInfoWnd) {
					pV->m_pSheet->m_PageStatus.m_pInfoWnd->ExFilePrintPreview();
				}
			
			}
		}
	}
}


void CIstoolAuftrListView::OnExportXml() 
{
	int t;
	COrderItem* oi;
	if ( (t = m_AuftrList.GetNextItem(-1,LVNI_FOCUSED)) >= 0 ) {
		if ( ((CObject*)(m_AuftrList.GetItemData(t)))->IsKindOf(RUNTIME_CLASS(COrderItem)) ) {
			oi = (COrderItem*) m_AuftrList.GetItemData(t);
			if (!oi->xmlorder.IsEmpty()) {
				CString extension = "xml"; //default
				// Dateiendung aus Bestelldatenvorlag des Standardhaendlers
				// ermitteln.
				POSITION p = m_pdoc->myhaendlerlist.GetHeadPosition();
				while(p) {
					CHaendlerData* hl = m_pdoc->myhaendlerlist.GetAt(p);
					if (hl->Getstandard()) {
						extension = hl->m_bestelldaten_vorl.GetExtension();
						break;
					}
					m_pdoc->myhaendlerlist.GetNext(p);
				}

				CString wbuffer = oi->xmlorder;	
				if ((extension != "xml") || m_pdoc->m_shop.m_exp_xmltoansi) {
					wbuffer = CUtil::UTF8toANSI(wbuffer);
				}

				char *filter ="Alle Dateien (*.*)|*.*||";
				CFileDialog fd(FALSE,NULL,NULL,
					OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST ,filter); 
				fd.m_ofn.lpstrTitle = "Auftrag exportieren";
				if (m_pdoc)
					fd.m_ofn.lpstrInitialDir = m_pdoc->m_shop.m_exp_xml_dir;
				else
					fd.m_ofn.lpstrInitialDir = "C:\\";
				CString FileName = oi->rtime.Format("%y-%m-%d-%H-%M--") + oi->sessionid + "." + extension; 
				fd.m_ofn.lpstrFile = FileName.GetBuffer(_MAX_PATH);



				if (IDOK == fd.DoModal()) {
					FileName = fd.GetPathName();
					TRY
					{	
						CStdioFile* f = new CStdioFile(FileName, CFile::modeCreate | CFile::modeWrite | CFile::typeText );
						f->WriteString(wbuffer);
						f->Close();
						delete f;
					}
					CATCH( CFileException, e )
					{
						CString err;
						err.Format("Fehler: %d",e->m_cause);
						AfxMessageBox("Fehler beim Erstellen der Export Datei\n" + FileName + "\n" + err,
						MB_ICONEXCLAMATION);
					}
					END_CATCH
				}
			}
		}
	}
}

void CIstoolAuftrListView::UpdateListData(CUserData *ud) {
   m_puserdata = ud;
   showOrderList();
};

UINT CIstoolAuftrListView::DisableAllItems() {
	UINT res = 0;
	for (int i = 0; i < m_AuftrList.GetItemCount(); i++) {
			m_AuftrList.SetItemState(i, 0, LVIS_SELECTED);
			m_AuftrList.SetItemState(i, 0, LVIS_FOCUSED );
			res++;
	}
	return res;
}

void CIstoolAuftrListView::QuitEditOrder(COrderItem *order, int action, int index, COrderItem* save, BOOL bAfterSwitching)
{
	DisableOnSelectionChange = TRUE;

	switch(action) {
	case EDIT_NO_OPERATION: break;

/*	case EDIT_ITEM_NEW_ABORT:
			delete u;
			break;
	case EDIT_ITEM_NEW:
			((CIstoolDoc*)GetDocument())->myuserlist.AddHead(u);
			u->cttype=CUserData::CustomerType::CT_NORMAL;
			m_KundenList.SetItemState(0,0,LVIS_SELECTED);
			m_KundenList.insertItem(u,1);
			DisableOnSelectionChange = FALSE;
			//if (!bAfterSwitching)
			m_KundenList.SetItemState(1,LVIS_SELECTED,LVIS_SELECTED);
			((CIstoolDoc*)GetDocument())->SetModifiedFlag(TRUE);
			break;*/
	case EDIT_ITEM_OK:
			m_AuftrList.deleteItem(index,FALSE); // kein redraw 
			m_AuftrList.insertItem(order,index);	// Update Data

			DisableAllItems();

			if (!bAfterSwitching)
				m_AuftrList.SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);
			((CIstoolDoc*)GetDocument())->SetModifiedFlag(TRUE);
			break;
	}
	DisableOnSelectionChange = FALSE;
}

#include "suchen_auftraege.h"
void CIstoolAuftrListView::OnBearbeitenAuftragsuchen()
{
	if (m_pdoc->mystats.GetHead()) {
		// evtl. aktiviertes Sheet deaktivieren
		CView* pView = pMFRAME->GetRightPaneView();
		if (pView->GetRuntimeClass() == RUNTIME_CLASS(CIstoolRVOrder)) {
			CIstoolRVOrder* pRView = (CIstoolRVOrder*) pView;
			COrderSheet *propSheet = pRView->UpdatePropSheet(0,0,EDIT_NO_OPERATION,0);
			propSheet->SetTitle("Kein Auftrag selektiert");
		}

		COrderItemList out;
		CSuchen_Auftraege dlg(&m_pdoc->mystats.GetHead()->myorders, &out);
		if (dlg.DoModal() == IDOK) {
			//m_AuftrList.set_draw_type(DRAW_USER_SEARCH);
			m_bViewingSearchResults = TRUE;
			m_AuftrList.deleteAllItems();
			
			POSITION pos = out.GetHeadPosition();
			while (pos) {
				COrderItem* pOrder = out.GetAt(pos);
				m_AuftrList.addItem((CObject*) pOrder);
				out.GetNext(pos);
			}
			m_AuftrList.redraw();
		}
	}
}
