// FilesMView.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "FilesMView.h"
#include "istooldoc.h"
#include "pagedlg.h"
#include "loginprop.h"
#include "orderprop.h"
#include "searchprop.h"
#include "messageprop.h"
//#include "feedbackprop.h"
#include "cartprop.h"
#include "tabdlg.h"
#include "OrderZKDlg.h"
#include "haendlerprop.h"

#include "mainfrm.h"
#include "ArtikelOptionenView.h"
#include "IstoolRightView.h"
#include "IstoolRVMerch.h"

#include "ItemExSheet.h"
#include "IstoolRVSubkat.h"

#include "SeiteSheet.h"
#include "PageDlgSub.h"
#include "PageDlgSub_wk.h"
#include "PageDlgSub_3P.h"


#include "SeiteFormularSheet.h"
//#include "AlterOrderProp.h"
#include "TabView.h"

#include "istoolmview.h" // wegen Konstanten

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFilesMView

IMPLEMENT_DYNCREATE(CFilesMView, CView)

CFilesMView::CFilesMView()
{
}

CFilesMView::~CFilesMView()
{
}


BEGIN_MESSAGE_MAP(CFilesMView, CView)
	//{{AFX_MSG_MAP(CFilesMView)
	ON_WM_CREATE()
	ON_NOTIFY(NM_DBLCLK, IDS_FILESMVIEWLIST, OnDblclkSearch)
	ON_NOTIFY(NM_RCLICK, IDS_FILESMVIEWLIST, OnRClickSearch)
	ON_NOTIFY(LVN_ITEMCHANGED,IDS_FILESMVIEWLIST, OnItemchanged)
	ON_COMMAND(IDM_FILESEDIT, OnFilesedit)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Zeichnung CFilesMView 

void CFilesMView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// ZU ERLEDIGEN: Code zum Zeichnen hier einfügen
}

/////////////////////////////////////////////////////////////////////////////
// Diagnose CFilesMView

#ifdef _DEBUG
void CFilesMView::AssertValid() const
{
	CView::AssertValid();
}

void CFilesMView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CFilesMView 

BOOL CFilesMView::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext) 
{
	// TODO: Speziellen Code hier einfügen und/oder Basisklasse aufrufen
	
	return CWnd::Create(lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext);
}

int CFilesMView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	LPCREATESTRUCT CS = lpCreateStruct;
	
	if (CView::OnCreate(CS) == -1)
		return -1;

	RECT r = {CS->x,CS->y,CS->cx,CS->cy};

	// Give the document a pointer to this view
	//GetDocument()->m_pMListView = this;
	
	DWORD dwExStyle = this->GetExStyle();
	
	// nur ein Artikel selektierbar
	DWORD dwStyle = (WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_SHOWSELALWAYS|LVS_SINGLESEL);
	if (!m_ListCtrl.CreateEx(dwExStyle, dwStyle,
		r, this, IDS_FILESMVIEWLIST))
		return -1;

	CBitmap bm;
	bm.LoadBitmap(IDB_IMAGELIST);
	m_ImgList.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	m_ImgList.Add(&bm, RGB(255,255,255));
	CBitmap bm2;
	bm2.LoadBitmap(IDB_IMAGELISTSUB);
	m_ImgListEx.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	m_ImgListEx.Add(&bm2, RGB(255,255,255));

	for (int i = 0; i < m_ImgListEx.GetImageCount(); i++) {
		m_ImgList.Add(m_ImgListEx.ExtractIcon(i));
	}

	m_ListCtrl.SetImageList(&m_ImgList, LVSIL_SMALL);

	m_ListCtrl.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 
	m_ListCtrl.IgnoreFirst = TRUE; // erstes Element nicht sortieren
	
	return 0;
}

void CFilesMView::OnInitialUpdate() 
{
	CView::OnInitialUpdate();

	((CIstoolDoc*)GetDocument())->m_pFilesMView = this;

	// ListCtrl neu aufbauen
	m_ListCtrl.DeleteAllItems();
	m_ListCtrl.DeleteColumn(2);
	m_ListCtrl.DeleteColumn(1);
	m_ListCtrl.DeleteColumn(0);
	m_ListCtrl.InsertColumn(0, "Artikel- / Seitennr.", LVCFMT_LEFT, 100, -1);
	m_ListCtrl.InsertColumn(1, "Beschreibung", LVCFMT_LEFT, 200, -1);
	m_ListCtrl.InsertColumn(2, "Datei", LVCFMT_LEFT, 200, -1);
}

#include "itemsheet.h"
void CFilesMView::OnDblclkSearch(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// Doppelklick erlaubt berabeiten
	EditSelectedResultItem();
	*pResult = 0;
}

CIstoolDoc* CFilesMView::GetDocument()
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CIstoolDoc)));
	return (CIstoolDoc*)m_pDocument;
}

// Hier wird der zum Artikel / Seite / Frame ... gehörende Eigenschaftsdialog
// aufgerufen, sodass die Suchergebnisse direkt bearbeitet werden können
void CFilesMView::EditSelectedResultItem()
{
	int index = m_ListCtrl.GetSelectionMark();
	if (index >= 0) {
		CFilesFlatListCtrl::TSearchItem* pData = (CFilesFlatListCtrl::TSearchItem*)m_ListCtrl.GetItemData(index);
		if (pData) {
			if (!pData->pItem) pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
			if (pData->pItem) {	
				//////////////////////////////////////
/*				int index;
				
				// kann auch aus den Suchergebnissen aufegrufen werden
				//if (m_active == IDS_SEARCHARTICLE_LV)
				//	 view = &m_IstoolSearchView;
				//else view = &m_IstoolView;

				if ((index = m_ListCtrl.GetNextItem(-1,LVNI_SELECTED))>= 0) {
					
						pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEW);

						CArtikelOptionenView* pView = GetDocument()->m_pRightView->m_pArtikelView;

						CItem* x = (CItem*) pData->pItem;//m_ListCtrl.GetItemData(index);
						//m_selectedItem = x; //wg Umsch nach Subkat. merken

						CItem* save = x;
						CItemSheet *propSheet;

						
						CString titel;
						if (x->GetLink()) 
							titel = (CString)" [" + x->GetIdNr() + "] (Verknüpfung)";
						else 
							titel = (CString)" [" + x->GetIdNr() + "]";
						if (x->notstored)
						titel += " - nicht übertragen";
						
						if (!pView->m_bPinned) {
							
						//	if (org || (m_active == IDS_SEARCHARTICLE_LV)) {
						//		if (org) {
						//			x = (CItem*) x->linkobj; // Original bearbeiten
						//			propSheet = pView->UpdatePropSheet(x,index,EDIT_ITEM_OKORIGINAL,m_selectedPage,save);
						//			propSheet->SetTitle("Original " + titel);
						//		} else {
						//			propSheet = pView->UpdatePropSheet(x,index,EDIT_ITEM_OKSEARCH,m_selectedPage);
						//			propSheet->SetTitle("Artikel " + titel);
						//		}
						//	} else { // nur hier prev | next Button
								propSheet = pView->UpdatePropSheet(x,index,EDIT_ITEM_OK,NULL);
								propSheet->SetTitle("Artikel " + titel);
						//	}
						}
				
				} else 
					pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
	/////////////////////////////
				// ARTIKEL *****************************************************************
				/*CItem* x = (CItem*) pData->pItem;
				CItemSheet propSheet(x,&m_ListCtrl,GetDocument());
				if (x->GetLink()) {
					CString AStr1;
					AStr1.LoadString(IDS_CIstoolMView_A18); // Eigenschaften des Artikels (Verknüpfung)
					propSheet.SetTitle(AStr1);
				}
				else {
					CString AStr1;
					AStr1.LoadString(IDS_CIstoolMView_A19); // Eigenschaften des Artikels
					propSheet.SetTitle(AStr1);
				}
				propSheet.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
				if (propSheet.DoModal()==IDOK) {
					GetDocument()->SetModifiedFlag(TRUE);
				}*/
			} else if (pData->pPage && !pData->pPageEx) {	
				// SEITE *******************************************************************
				CPage* p = pData->pPage;
				if ((p->GetIntIdNr()==CPage::DPT_LOGINOK) || (p->GetIntIdNr()==CPage::DPT_LOGINERR)) {
					CLoginProp LoginProp(p,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
					LoginProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
					if (LoginProp.DoModal() == IDOK) {
							GetDocument()->SetModifiedFlag(TRUE);
					}

				} else if (p->GetIntIdNr()==CPage::DPT_AGB) { // Bestellhinweise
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
				} else if (p->GetType()==CPage::PageType::PT_FORM) { // Formulare
					CSeiteFormularSheet ps(IDS_SEITE_FORMULAR_CAPTION);
					ps.form_page = pData->pPage;
					POSITION pos = (GetDocument()->myforms).GetHeadPosition();
					while (pos) {
						CFormObj* pf = (GetDocument()->myforms).GetAt(pos);
						if ((CString)pData->pPage->GetIdNr() == (CString) pf->GetPageRef()) {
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
						GetDocument()->SetModifiedFlag(TRUE);
					}
				} else if (p->GetIntIdNr()==CPage::DPT_ALTER_ORDER) { //Login Eingang
					CTabView::ShowDlgAlterOrder(p);
				} else { //normale Seite
				CSeiteSheet PageDlg(p); 
					PageDlg.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
					if (PageDlg.DoModal() == IDOK) {
						GetDocument()->SetModifiedFlag(TRUE);
					}
				}
			} else if (pData->pPage && pData->pPageEx) {
				CPage *p = pData->pPage;
				int i = p->GetIntIdNr();
				if ((i == CPage::DPT_CART) ||
					(i == CPage::DPT_MESSAGE) ||
					(i == CPage::DPT_BESTELLLISTE))
				{
					CPageDlgSub_wk PageDlg(p,GetDocument(),pData->pPageEx->subcatid); 
					PageDlg.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
					if (PageDlg.DoModal() == IDOK) {
						GetDocument()->SetModifiedFlag(TRUE);
						//walk_tree_check(0,m_t_subcat,0,1);
					}
				} else if (i == CPage::DPT_SEARCH) { // 3 Vorlagen
					CPageDlgSub_3P PageDlg(p,GetDocument(),pData->pPageEx->subcatid); 
					PageDlg.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
					if (PageDlg.DoModal() == IDOK) {
						GetDocument()->SetModifiedFlag(TRUE);
						//walk_tree_check(0,m_t_subcat,0,1);
					}
				} else {
					CPageDlgSub PageDlg(p,GetDocument(),pData->pPageEx->subcatid); 
					PageDlg.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
					if (PageDlg.DoModal() == IDOK) {
						//m_t_subcat.SetItemText(t1,p->GetTitleTextSub());
						GetDocument()->SetModifiedFlag(TRUE);
						//walk_tree_check(0,m_t_subcat,0,1);
					}
				}
			} else if (pData->pFrame) {
				// FRAME *******************************************************************
				CFrame* f= (CFrame*) pData->pFrame;
				if (f->type == CFrame::FT_ORDER) {
					COrderProp OrderProp(f,GetDocument(),IDS_PROPSHT_CAPTION);
					OrderProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
					if (OrderProp.DoModal() == IDOK) {
	 					GetDocument()->SetModifiedFlag(TRUE);
					}
				} else if (f->type == CFrame::FT_SEARCH) {
					CSearchProp SearchProp(f,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
					SearchProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
					if (SearchProp.DoModal() == IDOK) {
	 					GetDocument()->SetModifiedFlag(TRUE);
					}
				} else if (f->type == CFrame::FT_MESSAGE) {
					CMessageProp MessageProp(f,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
					MessageProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
					if (MessageProp.DoModal() == IDOK) {
	 					GetDocument()->SetModifiedFlag(TRUE);
					}
				} /*else 
					if (f->type == CFrame::FT_FEEDBACK) {
					CFeedbackProp FeedbackProp(f,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
					FeedbackProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
					if (FeedbackProp.DoModal() == IDOK) {
	 					GetDocument()->SetModifiedFlag(TRUE);
					}
				} */else {
					CCartProp CartProp(f,&(GetDocument()->m_shop),IDS_PROPSHT_CAPTION);
					CartProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
					if (CartProp.DoModal()== IDOK) {
	 					GetDocument()->SetModifiedFlag(TRUE);
					}

				}
			} else if (pData->bTabs) {
				CTabDlg dlg(&GetDocument()->m_shop, GetDocument());
				if (dlg.DoModal() == IDOK) {
					GetDocument()->SetModifiedFlag();
				}
			} else if (pData->bAufschlag) {
				CFrame* f = NULL;

				POSITION pos = GetDocument()->myframes.GetHeadPosition();
				while (pos) {
					f = GetDocument()->myframes.GetAt(pos);
					if (f->type == CFrame::FT_ORDER) break;
					else f = NULL;
					GetDocument()->myframes.GetNext(pos);
				}
				
				if (f) {
					COrderProp OrderProp(f,GetDocument(),IDS_PROPSHT_CAPTION);
					OrderProp.m_VorlagenVerz = GetDocument()->m_shop.m_Catalog;
					if (OrderProp.DoModal() == IDOK) {
	 					//m_t_cat.SetItemText(t1,f->GetDescription());
						GetDocument()->SetModifiedFlag(TRUE);
					}
				}
			} else if (pData->bMakro) {
				GetDocument()->OnProjDarst();
			} else if (pData->pHaendler) {
				// Wird jetzt in OnItemchanged im rechten View durchgeführt
			} else {
	#ifdef _DEBUG
				AfxMessageBox("No Data");
	#endif
			}
		}
	}
}

void CFilesMView::OnRClickSearch(NMHDR* pNMHDR, LRESULT* pResult) {
	CMenu popMenu;
 	popMenu.LoadMenu(IDR_EXPLORER);
 	
 	CPoint posMouse,posMouseClient;
 	GetCursorPos(&posMouse);
 	posMouseClient = posMouse;
 	ScreenToClient(&posMouseClient);
 
 	// Select the item that is at the point myPoint.
 	UINT uFlags;
	
 	int iItem = m_ListCtrl.HitTest(posMouseClient, &uFlags);
 
 	if ((iItem >= 0) && (TVHT_ONITEM & uFlags))
 	{
		CFilesFlatListCtrl::TSearchItem* pData = (CFilesFlatListCtrl::TSearchItem*)m_ListCtrl.GetItemData(iItem);
		if (pData) {
			if (pData->pItem) {
				popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILESEDIT, MF_BYCOMMAND | MF_GRAYED);
			} else {
				
				popMenu.GetSubMenu(0)->TrackPopupMenu(TPM_RIGHTBUTTON| TPM_LEFTBUTTON ,posMouse.x,posMouse.y,this);
			}
		}
	}
 	
 	*pResult = 0;
}

void CFilesMView::OnFilesedit() 
{
	EditSelectedResultItem();
}

void CFilesMView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);

	// Das ListCtrl muss auch angepasst werden...
	CRect rect;
	m_ListCtrl.GetWindowRect(&rect);
	ScreenToClient(rect);
	rect.right = rect.left + cx;
	rect.bottom = rect.top + cy;
	m_ListCtrl.MoveWindow(&rect);
	
	m_ListCtrl.SetColumnWidth(1, rect.Width()-m_ListCtrl.GetColumnWidth(0));
}

void CFilesMView::OnItemchanged(NMHDR* pNMHDR, LRESULT* pResult) {
	if (pNMHDR == NULL) return;

	//m_bIsChanging = TRUE;

	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	*pResult = 0;

	//if(DisableOnSelectionChange) return;	
	
	int index;
	if ((pNMListView->uNewState == 3) ||	// Neues Item Selektiert
		(pNMListView->uOldState == 0)) {
		if ((pNMListView->uChanged != 4)) {		/* Hierdurch wird Fehler abgefangen, wenn 
												   Spaltenköpfe gedrückt werden */
			
				if (((index = m_ListCtrl.GetNextItem(-1,LVNI_SELECTED)) >= 0)) {	
					// Eigenschaften-View darstellen
					
					CFilesFlatListCtrl::TSearchItem* pData = (CFilesFlatListCtrl::TSearchItem*)m_ListCtrl.GetItemData(index);
					if (pData) {
						if (pData->pHaendler) {
							CHaendlerData* x = pData->pHaendler;

							pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEWMERCH);
							CIstoolRVMerch* pView = (CIstoolRVMerch*) pMFRAME->GetRightPaneView();
							CHaendlerProp *ppropSheet;
 							ppropSheet = pView->UpdatePropSheet(x,index,EDIT_ITEM_OK,NULL,NULL);

							pView->ResizeNow();
						} else if (pData->pItemEx) {
							CItem* x = pData->pItem;

							pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEWSUBKAT);
							CIstoolRVSubkat* pView = (CIstoolRVSubkat*) pMFRAME->GetRightPaneView();
							CItemExSheet *ppropSheet;
 							ppropSheet = pView->UpdatePropSheet(x,index,EDIT_SUBKATITEM_OK,NULL,NULL);

							if (!x->GetLink())  
								ppropSheet->SetTitle((CString)"Subkat-Artikel [" + x->GetIdNr() + "]");
							else 
								ppropSheet->SetTitle((CString)"Subkat-Artikel [" + x->GetIdNr() + "] (Verküpfung)");
		
							pView->ResizeNow();
						} else if (pData->pItem) {
							pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEW);

							CArtikelOptionenView* pView = GetDocument()->m_pRightView->m_pArtikelView;

							CItem* x = (CItem*) pData->pItem;//m_ListCtrl.GetItemData(index);
							//m_selectedItem = x; //wg Umsch nach Subkat. merken

							CItem* save = x;
							CItemSheet *propSheet;

							
							CString titel;
							if (x->GetLink()) 
								titel = (CString)" [" + x->GetIdNr() + "] (Verknüpfung)";
							else 
								titel = (CString)" [" + x->GetIdNr() + "]";
							if (x->notstored)
							titel += " - nicht übertragen";
							
							if (!pView->m_bPinned) {
							
								// Eigentlich sollten keine Subartikel erscheinen!
							//	if (org || (m_active == IDS_SEARCHARTICLE_LV)) {
							//		if (org) {
							//			x = (CItem*) x->linkobj; // Original bearbeiten
							//			propSheet = pView->UpdatePropSheet(x,index,EDIT_ITEM_OKORIGINAL,m_selectedPage,save);
							//			propSheet->SetTitle("Original " + titel);
							//		} else {
							//			propSheet = pView->UpdatePropSheet(x,index,EDIT_ITEM_OKSEARCH,m_selectedPage);
							//			propSheet->SetTitle("Artikel " + titel);
							//		}
							//	} else { // nur hier prev | next Button
								//UpdatePropSheet(CItem *i, int index, int action, CPage* editpage,CItem *save, int calledBy) {
								propSheet = pView->UpdatePropSheet(x,index,EDIT_ITEM_OK,NULL,NULL,(int)CArtikelOptionenView::calledBy::ExplorerView);
								propSheet->SetTitle("Artikel " + titel);
							//	}*/
							}
						} else {
							pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
						}



					/*
						if (!pData->pItem) { // Wenn KEIN Artikel selektiert
											 // HTML View (Vorschau) wieder darstellen
							
						} else if (pData->pItemEx) { // Subkat-Artikel?
							


						} else { // Artikel anzeigen
							//////////////////////////////////////
									
							
						}
					*/
					}


				}
			
		}
		//pwnd->SetFocus();					// Hier Fokus wieder zurücksetzen
	}

	//m_bIsChanging = FALSE;



}
