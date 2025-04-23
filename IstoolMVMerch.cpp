// IstoolMVMerch.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"

#include "mainfrm.h"
#include "haendlerprop.h"
#include "util.h"
#include "istoolRVMerch.h"
#include "IstoolMVMerch.h"
#include "CatAttrib.h"


// CIstoolMVMerch

IMPLEMENT_DYNCREATE(CIstoolMVMerch, CView)

CIstoolMVMerch::CIstoolMVMerch()
{
	DisableOnSelectionChange = FALSE;
	m_bIsChanging = FALSE;
	m_nIDClipisitem = RegisterClipboardFormat(_T("istool_merch"));
}

CIstoolMVMerch::~CIstoolMVMerch()
{
}

BEGIN_MESSAGE_MAP(CIstoolMVMerch, CView)
	ON_WM_CREATE()
	ON_WM_SIZE()

	ON_COMMAND(ID_EDIT_DELETE, List_OnMerchDel)
	ON_COMMAND(ID_EDIT_COPY, List_OnMerchCopy)
	//ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_COMMAND(ID_EDIT_PASTE, List_OnMerchPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, List_OnUpdateMerchCopy)
	//ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DELETE, List_OnUpdateMerchDel)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, List_OnUpdateMerchPaste)

	ON_NOTIFY(NM_RCLICK, IDS_MERCH_LV, List_OnRclickMerch)
	ON_NOTIFY(LVN_ITEMCHANGED, IDS_MERCH_LV, List_OnItemchanged)
	ON_COMMAND(IDM_MERCH_COPY, List_OnMerchCopy)
	ON_COMMAND(IDM_MERCH_PASTE, List_OnMerchPaste)
	ON_COMMAND(IDM_MERCH_DEL, List_OnMerchDel)
	ON_UPDATE_COMMAND_UI(IDM_MERCH_COPY, List_OnUpdateMerchCopy)
	ON_UPDATE_COMMAND_UI(IDM_MERCH_PASTE, List_OnUpdateMerchPaste)
	ON_UPDATE_COMMAND_UI(IDM_MERCH_DEL, List_OnUpdateMerchDel)
	ON_COMMAND(IDM_MERCH_TOGGLESTD, List_OnToggleStd)
	ON_UPDATE_COMMAND_UI(IDM_MERCH_TOGGLESTD, List_OnUpdateToggleStd)
END_MESSAGE_MAP()

CIstoolDoc* CIstoolMVMerch::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CIstoolDoc)));
	return (CIstoolDoc*)m_pDocument;
}

void CIstoolMVMerch::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
}


#ifdef _DEBUG
void CIstoolMVMerch::AssertValid() const
{
	CView::AssertValid();
}

void CIstoolMVMerch::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif


// CIstoolMVMerch-Meldungshandler
int CIstoolMVMerch::OnCreate(LPCREATESTRUCT CS) 
{
	if (CView::OnCreate(CS) == -1)
		return -1;

	RECT r = {CS->x,CS->y,CS->cx,CS->cy};

	// Give the document a pointer to this view
	GetDocument()->m_pMVMerch = this;

	CBitmap bm;
	bm.LoadBitmap(IDB_IMAGELIST);
	myImageList.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	myImageList.Add(&bm, RGB(255,255,255));

	DWORD dwExStyle = this->GetExStyle() | LVS_EX_INFOTIP;
	// nur ein Artikel selektierbar
	DWORD dwStyle = (WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SHOWSELALWAYS/*|LVS_SINGLESEL*/);
	
	if (!m_ctrlList.CreateEx(dwExStyle, dwStyle ,
		r, this, IDS_MERCH_LV ))
		return -1;
	m_ctrlList.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT);
	m_ctrlList.IgnoreFirst = TRUE; // erstes Element nicht sortieren

	m_active = IDS_MERCH_LV ;
	LV_COLUMN aColumn;

//-----------------------m_ctrlList-----------------------------------
	int nCol = 0;

	m_ctrlList.SetImageList( &myImageList, LVSIL_SMALL );
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 90;
	aColumn.pszText="ID";
	aColumn.iSubItem = -1;
	m_ctrlList.InsertColumn(nCol,&aColumn);
	m_ctrlList.SetColumnType(nCol,dtINT);
	nCol++;

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 100;
	aColumn.pszText="Name";
	aColumn.iSubItem = 1;
	m_ctrlList.InsertColumn(nCol,&aColumn);
	m_ctrlList.SetColumnType(nCol,dtSTRING);
	nCol++;

	m_ctrlList.SetImageList( &myImageList, LVSIL_SMALL );
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 100;
	aColumn.pszText="Subkatalog";
	aColumn.iSubItem = -1;
	m_ctrlList.InsertColumn(nCol,&aColumn);
	m_ctrlList.SetColumnType(nCol,dtSTRING);
	nCol++;

	m_ctrlList.SetImageList( &myImageList, LVSIL_SMALL );
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 100;
	aColumn.pszText="Zusatz";
	aColumn.iSubItem = -1;
	m_ctrlList.InsertColumn(nCol,&aColumn);
	m_ctrlList.SetColumnType(nCol,dtSTRING);
	nCol++;

	m_ctrlList.SetImageList( &myImageList, LVSIL_SMALL );
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 100;
	aColumn.pszText="Email (Händler)";
	aColumn.iSubItem = -1;
	m_ctrlList.InsertColumn(nCol,&aColumn);
	m_ctrlList.SetColumnType(nCol,dtSTRING);
	nCol++;

	m_ctrlList.SetImageList( &myImageList, LVSIL_SMALL );
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 100;
	aColumn.pszText="Email (Antwort)";
	aColumn.iSubItem = -1;
	m_ctrlList.InsertColumn(nCol,&aColumn);
	m_ctrlList.SetColumnType(nCol,dtSTRING);
	nCol++;

	return 0;
}


void CIstoolMVMerch::List_insertMerch(CHaendlerData* pHaendler, int i) {
	int nCol = 1;

	CString strHid = pHaendler->Gethid();

	int nImage = 27;
	if (pHaendler->Getstandard()) {
		nImage = 32;
	}

	m_ctrlList.InsertItem(i, strHid, nImage);
	m_ctrlList.SetItemText(i, nCol, pHaendler->Gethname()); nCol++;

	CString strSubcats = "";
	for (int j = 0; j < pHaendler->subcatids.GetCount(); j++) {
		CString tmp = "";
		tmp.Format("%d", pHaendler->subcatids[j]);
		strSubcats += ((j > 0) ? ", " : "") + tmp;
	}
	if (strSubcats == "-1") { strSubcats = "<Hauptkatalog>"; }

	m_ctrlList.SetItemText(i, nCol, strSubcats); nCol++;
	m_ctrlList.SetItemText(i, nCol, pHaendler->Gethzusatz()); nCol++;
	m_ctrlList.SetItemText(i, nCol, pHaendler->Gethemail()); nCol++;
	m_ctrlList.SetItemText(i, nCol, pHaendler->Gethemailreply()); nCol++;

	m_ctrlList.SetItemData(i, (DWORD)pHaendler);
}

void CIstoolMVMerch::List_build() {
	CIstoolRVMerch* pView = (CIstoolRVMerch*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWMERCH);
	CHaendlerData* pLastSelected = NULL;
	if (pView->m_pSheet) {
		pLastSelected = pView->m_pSheet->m_pHaendler;
	}

	m_ctrlList.DeleteAllItems();

	m_ctrlList.InsertItem(0, "Haendler neu", 14);

	CHaendlerDataList* pList = &(GetDocument()->myhaendlerlist);
	CWaitCursor _w;
	POSITION p = pList->GetHeadPosition();
	CHaendlerData* pData = NULL;
	int i = 1; // Wegen "Haendler neu"
	while (p) {
		pData = pList->GetAt(p);
		List_insertMerch(pData,i);
		if (pData == pLastSelected) {
			m_ctrlList.SetItemState(i,LVIS_SELECTED,LVIS_SELECTED);
		}
		pList->GetNext(p);
		++i ;
	}
}

void CIstoolMVMerch::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	m_ctrlList.MoveWindow( 0, 0, cx, cy );
}

void CIstoolMVMerch::QuitEditMerch(CHaendlerData *i, int action, int index, CHaendlerData *save, BOOL bAfterSwitching) {
	DisableOnSelectionChange = TRUE;

	switch(action) {
	case EDIT_NO_OPERATION: break;

	case EDIT_ITEM_NEW_ABORT:
			delete i;
			i = NULL;
			break;
	case EDIT_ITEM_NEW:
			List_insertMerch(i,index);
			DisableOnSelectionChange = FALSE;
			i->Modified = CUtil::GetModiTime(); // Damit dieser Händler auf jeden Fall mit hochgespielt wird!
			GetDocument()->myhaendlerlist.AddTail(i);
			GetDocument()->SetModifiedFlag(TRUE);
			List_build();
			break;
	case EDIT_ITEM_OK:
			List_build();
			DisableOnSelectionChange = FALSE;
			m_ctrlList.SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);
			break;
	}
	DisableOnSelectionChange = FALSE;
}

void CIstoolMVMerch::List_OnItemchanged(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (pNMHDR == NULL) return;

	m_bIsChanging = TRUE;

	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	*pResult = 0;

	if(DisableOnSelectionChange) return;	

	if ((pNMListView->uNewState == 3) ||	// Neues Item Selektiert
		(pNMListView->uOldState == 0)) {
		if ((pNMListView->uChanged != 4)) {		/* Hierdurch wird Fehler abgefangen, wenn 
												   Spaltenköpfe gedrückt werden */
			int index;
	
			if (((index = m_ctrlList.GetNextItem(-1,LVNI_SELECTED)) >= 0)) {	
				if (index == 0) { // Klick auf Icon
					// Neuen Händler anlegen
					CHaendlerData* pHaendler = createNewMerch();
					
					CHaendlerProp* propSheet;
					pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEWMERCH);

					CIstoolRVMerch* pView = (CIstoolRVMerch*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWMERCH);
					propSheet = pView->UpdatePropSheet(pHaendler,1,EDIT_ITEM_NEW,NULL,&m_ctrlList);
					propSheet->SetTitle("Neuen Händler anlegen");
				} else {	// Gültiger Händler markiert
					pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEWMERCH);
					CIstoolRVMerch* pView = (CIstoolRVMerch*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWMERCH);
					CHaendlerData* x = (CHaendlerData*) m_ctrlList.GetItemData(index);

					CHaendlerData* save = x;
					CHaendlerProp* propSheet;

					propSheet = pView->UpdatePropSheet(x, index, EDIT_ITEM_OK, save, &m_ctrlList);

					DisableOnSelectionChange = TRUE;
					// Neu selektieren
					for (int i = 0; i < m_ctrlList.GetItemCount(); i++) {
						if (m_ctrlList.GetItemState(i, LVIS_SELECTED) & LVIS_SELECTED)
							m_ctrlList.SetItemState(i,~LVIS_SELECTED,LVIS_SELECTED);
					}
					m_ctrlList.SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);
					DisableOnSelectionChange = FALSE;
				}
			} else 
				pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
		}
	}

	m_bIsChanging = FALSE;
}

CHaendlerData* CIstoolMVMerch::createNewMerch() {
	if (!isNewMerchAvailable()) return NULL;

	int nHID = getNextFreeHid();
	if (nHID == -1) return NULL;

	CHaendlerData* h = new CHaendlerData;
	if (GetDocument()->myhaendlerlist.IsEmpty()) h->Setstandard("1");
	else h->Setstandard("0");

	CHaendlerData* sh = NULL;
	POSITION p =  GetDocument()->myhaendlerlist.GetHeadPosition();
	while (p) {
		sh = GetDocument()->myhaendlerlist.GetAt(p);
		if (sh->Getstandard()) break;
		GetDocument()->myhaendlerlist.GetNext(p);
	}
	if (sh) {
		if (sh->subcatids.IsEmpty()) sh->subcatids.Add(-1); // wg. Vorversion
		h->subcatids[0] = sh->subcatids[0];
		h->m_zahlungsk_immer_anz = sh->m_zahlungsk_immer_anz;
		h->m_ust_immer_anz = sh->m_ust_immer_anz;
		h->m_ust_netto_preise = sh->m_ust_netto_preise;
		h->m_minderk_immer_anz = sh->m_minderk_immer_anz;
		h->m_rabatt_immer_anz = sh->m_rabatt_immer_anz;
		h->m_versandk_immer_anz = sh->m_versandk_immer_anz;
		h->m_RabattSatz = sh->m_RabattSatz;
		h->m_RabattAb = sh->m_RabattAb;   
		h->m_VersandKBetrag = sh->m_VersandKBetrag;
		h->m_VersandKBis = sh->m_VersandKBis;
		h->m_MinderKBetrag = sh->m_MinderKBetrag;
		h->m_MinderKBis = sh->m_MinderKBis;

		h->m_MinderKText  = sh->m_MinderKText ;
		h->m_RabattText   = sh->m_RabattText;
		h->m_VersandKText = sh->m_VersandKText ;

		h->Sethimpressum(sh->Gethimpressum());
		h->Sethname(sh->Gethname());
		h->Sethzusatz(sh->Gethzusatz());

		h->Sethemail(sh->Gethemail());
		h->Sethemailreply(sh->Gethemailreply());
		h->Sethcsubj(sh->Gethcsubj());
		h->Sethmsubj(sh->Gethmsubj());
		h->Sethurl_hp(sh->Gethurl_hp());
	}
	
	CString newhid = ""; newhid.Format("%u", nHID);
	h->Sethid(newhid);
	return h;
}

int CIstoolMVMerch::getNextFreeHid(int nTryThisHIDFirst) {
	CMap<int, int, int, int> arrUsedHids;
	int tmp = 0;

	// Belegte HIDs merken
	POSITION pos = GetDocument()->myhaendlerlist.GetHeadPosition();
	while (pos) {
		CHaendlerData *pData = GetDocument()->myhaendlerlist.GetAt(pos);
		arrUsedHids.SetAt(atoi(pData->Gethid()), 1);
		GetDocument()->myhaendlerlist.GetNext(pos);
	}

	if (nTryThisHIDFirst) 
		if (!arrUsedHids.Lookup(nTryThisHIDFirst, tmp)) return nTryThisHIDFirst;
	
	// Freie HID bestimmen
	for (int i = 1000000; i <= 9999999; i++) {
		if (!arrUsedHids.Lookup(i, tmp)) {
			return i;
		}
	}

	// Keine Id im Bereich 1Mio bis 10Mio frei???
	AfxMessageBox("Es steht keine unbenutzte Händler-ID zur Verfügung.");
	return -1;
}

void CIstoolMVMerch::List_OnMerchCopy()
{
	int index;
	if ((index = m_ctrlList.GetNextItem(-1,LVNI_FOCUSED)) >= 1) {

		COleDataSource*	pSource = new COleDataSource();
		CSharedFile	sf(GMEM_MOVEABLE|GMEM_DDESHARE|GMEM_ZEROINIT);
		CArchive ar(&sf,CArchive::store);

        // Anzahl zu kopierender Artikel ermitteln (ohne den 0., falls mit markiert)
	    POSITION pos = m_ctrlList.GetFirstSelectedItemPosition();
	    int count=0;
	    while (pos)
	    {
	      if(0==(index = m_ctrlList.GetNextSelectedItem(pos))) continue;  // index 0 überspringen
          count++;
        }

		// Definition der Benutzerdef. Felder speichern
		CHaendlerData::extra_attrib_name.Serialize(ar);

	    ar << count;

		pos = m_ctrlList.GetFirstSelectedItemPosition();

		while (pos)
		{
			if(0==(index = m_ctrlList.GetNextSelectedItem(pos))) continue;  // index 0 überspringen
			CHaendlerData *pData = (CHaendlerData*) m_ctrlList.GetItemData(index);
			pData->Serialize(ar);
		}

		ar.Close();
		HGLOBAL hMem = sf.Detach();
		if (!hMem) return;
		pSource->CacheGlobalData(m_nIDClipisitem, hMem);
		pSource->SetClipboard();
	}
}

BOOL CIstoolMVMerch::isNewMerchAvailable() {
	CShop* pshop = &(GetDocument()->m_shop);

#ifdef OL2
	return TRUE;
#endif

	int maxcount = CUtil::LicenseGetHaendler(pshop->WebServer,pshop->LicenseKey);
	int subcats =  CUtil::LicenseGetSubCats(pshop->WebServer,pshop->LicenseKey);
	// für Gallay
	if ( (subcats > 10) && (subcats > maxcount) ) {
	 	  maxcount = subcats ;
	}
	int actcount = GetDocument()->myhaendlerlist.GetCount();
	if (actcount != 0) { // ein Händler immer erlauben
		if ( actcount >=  maxcount) {
			CUtil::ShowInvalidLicense("LE1001");
			return FALSE;
		}
	}
	return TRUE;
}

void CIstoolMVMerch::List_OnMerchPaste()
{
	if (!isNewMerchAvailable()) return;

	COleDataObject	obj;
    CTypedPtrList< CObList, CHaendlerData* > stack;

	//if (!m_selectedPage) return;

	if (!obj.AttachClipboard()) return;
	if (!obj.IsDataAvailable(m_nIDClipisitem)) return;
	
	HGLOBAL hmem = obj.GetGlobalData(m_nIDClipisitem);
	CMemFile sf((BYTE*) ::GlobalLock(hmem), ::GlobalSize(hmem));
	CArchive ar(&sf,CArchive::load);
	//SCHEMA aktualisieren
	ar.SetObjectSchema(SCHEMA);
	int index;
	CHaendlerData* x;
	if ((index = m_ctrlList.GetNextItem(-1,LVNI_FOCUSED))>= 1) ;
	else index = 1;
	int count;
	
	// Definition der Benutzerdef. Felder auslesen und mit der
	// hier gültigen Definition vergleichen
	CCatAttribNameList srcattribs;
	srcattribs.Serialize(ar);
	ar >> count;

	if (!CHaendlerData::extra_attrib_name.compareLists(&srcattribs)) {
		CString msg = _T("Der Händler kann nicht eingefügt werden.\n");
		if (count > 1) msg = _T("Die Händler können nicht eingefügt werden.\n");
		msg += _T("Die benutzerdefinierten Felder dieses Shops entsprechen nicht denen des einzufügenden Händlers.");
		AfxMessageBox(msg);
		ar.Close();
		::GlobalUnlock(hmem);
		return;
	}

	while (count) {
		x = new CHaendlerData(ar);
		//x->Serialize(ar);
		x->Setstandard("0");

		// Zahlarten explizit auf "geändert" setzen, damit die bei dem nächsten Veröffentlichen auch mit in die DB geschrieben werden.
		// Andernfalls würde nur der Händler in die DB geschrieben, allerdings ohne aktive Zahlarten.
		POSITION pos = x->haendleraufschlag.GetHeadPosition();
		while (pos) {
			CHaendlerAufschlag* pAufschlag = x->haendleraufschlag.GetAt(pos);
			pAufschlag->setModified();
			x->haendleraufschlag.GetNext(pos);
		}

		// Benutzerdefinierte Felder Händler
		// Pointer einrichten, da bei Serialisierung
		// die Pointer zu den Namen noch nicht vorliegt
		/*if (!CHaendlerData::extra_attrib_name.IsEmpty()) {
				POSITION pad = x->extra_attrib_data.GetHeadPosition();
				while (pad) {
					CCatAttribData *ad = x->extra_attrib_data.GetAt(pad);
					POSITION pan = CHaendlerData::extra_attrib_name.GetHeadPosition();
					while (pan) {
						CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(pan);
						if ((ad->name == an->name) && 
							(an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) {
							ad->Setup(an);
							break;
						}
						CHaendlerData::extra_attrib_name.GetNext(pan);
					}
					x->extra_attrib_data.GetNext(pad);
			}	
		}*/
		
		// Reihenfolge vertauschen push
        stack.AddHead(x);
		--count;
	}

	// pop und einfügen
	POSITION p = stack.GetHeadPosition();
	while(p) {
		CHaendlerData *x = stack.GetAt(p);
		
		// Nächste Freie ID suchen oder aktuelle benutzen falls leer
		int nHID = getNextFreeHid(atoi(x->Gethid()));
		CString tmp = ""; tmp.Format("%u", nHID);
		x->Sethid(tmp);

		GetDocument()->myhaendlerlist.AddTail(x);
		GetDocument()->SetModifiedFlag();

		stack.GetNext(p);
	}
	ar.Close();
	::GlobalUnlock(hmem);
	GetDocument()->SetModifiedFlag(TRUE);

	List_build();
}

void CIstoolMVMerch::List_OnMerchDel()
{
	int index;
	CArray<int, int> myArray;
	
	//TRACE("### List_OnMerchDel ###\n");
	if (AfxMessageBox("Möchten Sie die ausgewählten Händler wirklich löschen?", MB_YESNO) != IDYES) return; 

    CIstoolDoc* d = (CIstoolDoc*) GetDocument();
	CHaendlerDataList &sl = d->myhaendlerlist;

	int count = m_ctrlList.GetSelectedCount();
	if (count > 1) // Sicherheitsabfrage
		if (IDYES != AfxMessageBox("Sie haben mehrere Elemente ausgewählt.\nWollen Sie, dass die Operation\nmit allen Elementen ausgeführt wird ?",MB_YESNO))
			return;

	CHaendlerData *x;
	if ((index = m_ctrlList.GetNextItem(-1,LVNI_FOCUSED))> 0) {

		// Sheeet deaktivieren
		CHaendlerProp *propSheet;
		CIstoolRVMerch* pView =
				(CIstoolRVMerch*) pMFRAME->GetRightPaneView();

		propSheet = pView->UpdatePropSheet(0,0,EDIT_NO_OPERATION,0);
		propSheet->SetTitle("Kein Händler selektiert");		

		
		POSITION pos = m_ctrlList.GetFirstSelectedItemPosition();
		while (pos)
		{
            if(0==(index = m_ctrlList.GetNextSelectedItem(pos))) continue;  // index 0 überspringen
	 		myArray.InsertAt(0,index); //merken und Reihenfolge drehen
	 		x = (CHaendlerData*) m_ctrlList.GetItemData(index);
 		
   		    POSITION p =  sl.Find(x);
		    delete x; // Deletion avoids memory leak.
 			sl.RemoveAt(p); // aus Liste  entfernen
		}

		DisableOnSelectionChange = TRUE; // kein Update erlauben
		for(int i=0; i <= myArray.GetUpperBound(); ++i) 
		{
		  m_ctrlList.DeleteItem(myArray[i]);
		}
		DisableOnSelectionChange = FALSE;

		if (m_ctrlList.GetItemCount() > index)
			m_ctrlList.SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);

		GetDocument()->SetModifiedFlag(TRUE);
	}
}

void CIstoolMVMerch::List_OnUpdateMerchCopy(CCmdUI *pCmdUI)
{
	pCmdUI->Enable( (m_ctrlList.GetNextItem(-1,LVNI_FOCUSED) > 0) );
}
void CIstoolMVMerch::List_OnUpdateMerchPaste(CCmdUI *pCmdUI)
{
	pCmdUI->Enable( TRUE ); // Geht immer
}
void CIstoolMVMerch::List_OnUpdateMerchDel(CCmdUI *pCmdUI)
{
	int nIndex = m_ctrlList.GetNextItem(-1,LVNI_FOCUSED);

	if (nIndex > 0) {
#ifdef OL2
		pCmdUI->Enable(TRUE);
		return;
#else
		CHaendlerData* pHaendler = (CHaendlerData*)m_ctrlList.GetItemData(nIndex);
		pCmdUI->Enable(!pHaendler->Getstandard());
		return;
#endif
	}

	pCmdUI->Enable(FALSE);
}

void CIstoolMVMerch::List_OnRclickMerch(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint curPoint;
	GetCursorPos(&curPoint);
	ScreenToClient(&curPoint);

	CMenu popMenu;
	popMenu.LoadMenu(IDR_CONTEXTMENU_MERCH);
	
	CPoint posMouse;
	GetCursorPos(&posMouse);

	popMenu.GetSubMenu(0)->TrackPopupMenu(0,posMouse.x,posMouse.y,AfxGetMainWnd());
	
	*pResult = 0;
}
void CIstoolMVMerch::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	// ListCtrl neu aufbauen
/*	m_ctrlList.DeleteAllItems();
	m_ctrlList.DeleteColumn(1);
	m_ctrlList.DeleteColumn(0);
	m_ctrlList.InsertColumn(0, "ID", LVCFMT_LEFT, 100, -1);
	m_ctrlList.InsertColumn(1, "Name", LVCFMT_LEFT, 200, -1);*/
}

BOOL CIstoolMVMerch::PreTranslateMessage(MSG* pMsg)
{
	/*if (pMsg->message == WM_KEYUP) {
		if (pMsg->wParam == VK_DELETE) {
			TRACE("### VK_DELETE ###\n");
			POSITION pos = m_ctrlList.GetFirstSelectedItemPosition();
			if (pos) {
	            int test = m_ctrlList.GetNextSelectedItem(pos);
				if (test > 0) {
					if (AfxMessageBox("Möchten Sie den ausgewählten Händler löschen?", MB_YESNO) == IDYES)
						List_OnMerchDel();
				}
			}
		}
	}*/

	return CView::PreTranslateMessage(pMsg);
}

void CIstoolMVMerch::List_OnToggleStd()
{
	for (int i = 1; i < m_ctrlList.GetItemCount(); i++) {
		CHaendlerData *pData = (CHaendlerData*)m_ctrlList.GetItemData(i);
		if (m_ctrlList.GetItemState(i,LVIS_SELECTED) & LVIS_SELECTED)
			pData->Setstandard("1");
		else
			pData->Setstandard("0");
	}
	List_build();
	GetDocument()->SetModifiedFlag();
}

void CIstoolMVMerch::List_OnUpdateToggleStd(CCmdUI *pCmdUI)
{
	int nIndex = m_ctrlList.GetNextItem(-1,LVNI_FOCUSED);

	if (nIndex > 0) {
		CHaendlerData* pHaendler = (CHaendlerData*)m_ctrlList.GetItemData(nIndex);
		if (!pHaendler->Getstandard()) {
			pCmdUI->Enable(TRUE);
			return;
		}
	}

	pCmdUI->Enable(FALSE);
}

void CIstoolMVMerch::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
	// Liste neu erzeugen
	List_build();
}




//BOOL CIstoolMVMerch::isDeletableHaendler()
//{
//	HTREEITEM t = m_t_cat.GetSelectedItem();
//	if (t== NULL) return FALSE;
//	if ( ((CObject*)(m_t_cat.GetItemData(t)))->IsKindOf(RUNTIME_CLASS(CHaendlerData)) ) {
//		CHaendlerData *h = (CHaendlerData*) m_t_cat.GetItemData(t);
//		if (h->standard != "1") return TRUE;
//	}
//	return FALSE;   
//}

/*void CIstool::OnUpdateEditDelete(CCmdUI* pCmdUI) 
{
	BOOL state = isEditable() || isDeletableHaendler() || isFilterObj();
	state |= !m_t_cat.ItemHasChildren(m_t_cat.GetSelectedItem());
	pCmdUI->Enable(state);
}*/
