// RVOrder.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "mainfrm.h"
#include "ordersheet.h"
#include "viewtabelem.h"
#include "istooldoc.h"
#include "istoolkundenlistview.h"
#include "istoolauftrlistview_std.h"
#include "istoolauftrlistview_kunde.h"
#include "FlatListCtrl.h"
#include ".\istoolrvorder.h"

IMPLEMENT_DYNCREATE(CIstoolRVOrder, CFormView)

CIstoolRVOrder::CIstoolRVOrder()
	: CFormViewEx(CIstoolRVOrder::IDD)
{
	m_pSheet = NULL;
	m_bInitialPaint = true;
	m_index = -1;

	memset(&m_lf, 0, sizeof(LOGFONT));       // zero out structure
	m_lf.lfHeight = 20;                      // request a 12-pixel-height font
	m_lf.lfWeight = 400;
	strcpy_s(m_lf.lfFaceName, "Arial");        // request a face name "Arial"
	VERIFY(m_font.CreateFontIndirect(&m_lf));  // create the font
}

CIstoolRVOrder::~CIstoolRVOrder()
{
}

void CIstoolRVOrder::DoDataExchange(CDataExchange* pDX)
{
	CFormViewEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CIstoolRVOrder, CFormViewEx)
		ON_WM_CREATE()
		ON_WM_SIZE()
		ON_WM_LBUTTONUP()
		ON_BN_CLICKED(IDC_ABBRECHEN, OnAbbrechen)
		ON_BN_CLICKED(IDC_ANNEHMEN, OnAnnehmen)
		ON_BN_CLICKED(IDC_NEXT,OnNext)
		ON_BN_DOUBLECLICKED(IDC_NEXT,OnNext)
		ON_BN_CLICKED(IDC_PREV,OnPrev)
		ON_BN_DOUBLECLICKED(IDC_PREV,OnPrev)
END_MESSAGE_MAP()


// CRVOrder-Diagnose

#ifdef _DEBUG
void CIstoolRVOrder::AssertValid() const
{
	CFormViewEx::AssertValid();
}

void CIstoolRVOrder::Dump(CDumpContext& dc) const
{
	CFormViewEx::Dump(dc);
}
#endif //_DEBUG


// CIstoolRVOrder-Meldungshandler
int CIstoolRVOrder::OnCreate(LPCREATESTRUCT lpCreateStruct) {
	
	if (CFormViewEx::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	ModifyStyleEx(0, WS_EX_TRANSPARENT);   
	ModifyStyle(WS_HSCROLL, 0);
	
	return 0;
}

CIstoolDoc* CIstoolRVOrder::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CIstoolDoc)));
	return (CIstoolDoc*)m_pDocument;
}

void CIstoolRVOrder::SetTitle(CString title) {
	m_title = title;

	CRect rect;
	GetWindowRect(&rect);
	CRect rtitle = CRect(0, 0, rect.Width(), 30);
 	InvalidateRect(&rtitle); //redraw erzwingen
}

void CIstoolRVOrder::OnDraw(CDC* pDC) 
{	
	if (!pDC) return;

	// Überschrift zeichnen
	CRect rect;
	this->GetWindowRect(&rect);
	pDC->DPtoLP(rect);
	pDC->FillSolidRect(0,
		0,
		rect.Width(), 
		30, // Höhe der Textausgabe
		RGB(100,100,100));
							
	pDC->SetTextColor(RGB(255,255,255));	
	CFont* def_font = pDC->SelectObject(&m_font);
	if (!def_font) return;
	pDC->TextOut(5, 5, m_title);
	pDC->SelectObject(def_font);

	if (m_bInitialPaint) {
		OnSize(0,0,0);
		m_bInitialPaint = false;
	}
	//Tabs zeichnen
	pMFRAME->m_rViewTab.Draw(pDC);
}

void CIstoolRVOrder::OnSize(UINT nType, int cx, int cy) 
{
	if (nType != 0 || cx != 0 || cy != 0)
		CFormView::OnSize(nType, cx, cy);
		
	DrawButtons();

	if (m_pSheet != NULL) {
		//if (cx != 0 || cy != 0 || m_bInitialPaint) { 
			/*CWnd* pOk = GetDlgItem(IDC_ANNEHMEN);
			ASSERT(pOk);
			CRect rOk;
			pOk->GetWindowRect(&rOk);
			*/// Lass das Sheet seine Seiten resizen
			m_pSheet->Resize();
	}
}

void CIstoolRVOrder::ResizeNow()
{
	CRect rect;
	GetWindowRect(&rect);
	OnSize(0,rect.Width(),rect.Height());
}

//wird von m_pSheet->Resize() aufgerufen
void CIstoolRVOrder::DrawButtons() {
	CRect rCancel, rOk;

	CRect rect;
	GetWindowRect(&rect);

	CWnd* pCancel = GetDlgItem(IDC_ABBRECHEN);
	CWnd* pOk = GetDlgItem(IDC_ANNEHMEN);
	
	// Abbrechen-Btn zeichnen
	if (pCancel) {
		pCancel->GetWindowRect(&rCancel);
		
		rect = CRect(rect.left, rect.top, rect.right, rect.bottom - rCancel.Height() - 17);

		rCancel = CRect(rect.right-rCancel.Width(), rect.bottom ,
			rect.right, rect.bottom + rCancel.Height());

		
		ScreenToClient(&rCancel);
		pCancel->MoveWindow(&rCancel);
	}
	// OK-Btn zeichnen
	if (pOk) {
		pOk->GetWindowRect(&rOk);
		rOk = CRect(rCancel.left - rOk.Width(), rCancel.top, 
					rCancel.left, rCancel.bottom);
		pOk->MoveWindow(&rOk);
	}
	
	CRect rnext;
	CWnd* pnext = GetDlgItem(IDC_NEXT);
	if (pnext) {
		pnext->GetWindowRect(&rnext);
		rnext = CRect(30, rCancel.top -1, 
						54, rCancel.bottom - 3 );
		pnext->MoveWindow(&rnext);
	}

	CRect rprev;
	CWnd* pprev = GetDlgItem(IDC_PREV);
	if (pprev) {
		pprev->GetWindowRect(&rprev);
		rprev = CRect(5, rCancel.top -1 , 
						29, rCancel.bottom - 3);
		pprev->MoveWindow(&rprev);
	}
}		


void CIstoolRVOrder::OnLButtonUp(UINT nFlags, CPoint point) 
{
	//// In Tab geklickt?
	//int i = pMFRAME->m_rViewTab.HitTest(point);
	//if (i != 0) pMFRAME->SwitchViews(i);
	// In Tab geklickt?
	BOOL bSwitch = FALSE;
	int i = pMFRAME->m_rViewTab.HitTest(point);
	if (i != 0) 
	{
		if (m_pSheet) 
		{	
			if (m_pSheet->IsModified()) 
			{
				int ret = AfxMessageBox("Änderungen Bestellung übernehmen?", MB_YESNOCANCEL);
				if (ret == IDYES)
				{
					bSwitch = TRUE;
					SaveSheet();
				} else if (ret == IDNO) 
				{
					bSwitch = TRUE;
					ResetSheet();
				}
			} else
				bSwitch = TRUE;
			//m_pSheet->SetUser(u);
		}
		if (bSwitch) {
			CView::OnLButtonUp(nFlags, point);
			SetFocus();
			//done TODO: switchviews
            pMFRAME->SwitchViews(i);
			return;
		}
	}

	CView::OnLButtonUp(nFlags, point);
}

void CIstoolRVOrder::SaveSheet() {
	if (m_pSheet) {
		if (m_pSheet->saveData()) // Daten speichern
			m_pSheet->SetAllModified(FALSE);		
	}	
}

COrderSheet* CIstoolRVOrder::UpdatePropSheet(COrderItem* order, int index, int action, COrderItem *save, CFlatVListCtrl* flctrl)
{
	CIstoolDoc* p_doc = (CIstoolDoc*) GetDocument();

	//ASSERT(flctrl); // Muss nicht! Bei ResetSheet wird NULL übergeben
	m_pfl = flctrl;
	
	if (!m_pSheet) {	
		//erster Aufruf
		m_pSheet = new COrderSheet(order, p_doc, this);
		m_pSheet->SetOrder(order);

		VERIFY(m_pSheet->Create(this, WS_CHILD | WS_VISIBLE, 0));
	} else {
		if (order){
			if (m_pSheet->IsModified()) {
				int ret = AfxMessageBox("Änderungen übernehmen?", MB_YESNO);
				if (ret == IDYES) 
					AnnehmenSwitch();
				else
					OnAbbrechen();

			}
		}
		m_pSheet->SetOrder(order);
	}
//Neue Werte setzen
	m_index = index;
	m_save = save;
	m_action = action;

// Darstellung updaten
	m_pSheet->setData(true);
	CString datum;
	CString title;
	if (order) {
		datum = order->rtime.Format("%c");
		title.Format("Bestellung Nr. %d [%s, %s, %s] vom %s", order->GetOrderNr(), order->name, order->firma, order->kundennr, datum);
	} else {
		title = "Keine Bestellung markiert";
	}
	SetTitle(title);
	ResizeNow();
	SetButtonStatus();

	// Reiter aktualisieren
	CViewTabElem* pelem = 
	pMFRAME->m_rViewTab.GetElem(pMFRAME->GetRightPaneView());
	if (pelem) {
		if (pelem->Status == VTE_DISABLED)
			pelem->Status = VTE_ENABLED;
	}	

	return m_pSheet;
}

void CIstoolRVOrder::OnAbbrechen() 
{
	m_pSheet->setData(true); //Daten neu lesen
	m_pSheet->SetAllModified(false);
}

void CIstoolRVOrder::OnAnnehmen() 
{
	if (m_pSheet->saveData()) {// Daten speichern
		m_pSheet->SetAllModified(false);
		CIstoolAuftrListView* view = (CIstoolAuftrListView*) m_pfl->GetParent();
		ASSERT(view);
		view->QuitEditOrder(m_pSheet->m_pOrder, m_action, m_index, NULL, FALSE);
	}
}

void CIstoolRVOrder::AnnehmenSwitch() {
	OnAnnehmen();
}

void CIstoolRVOrder::OnInitialUpdate() 
{
	CView::OnInitialUpdate();

	// ToolTips für die < > Btns erzeugen
	if (!m_tooltip.m_hWnd)
		m_tooltip.Create(this);
	m_tooltip.AddTool(GetDlgItem(IDC_NEXT), IDS_RIGHTVIEW_NAVIGATE);
	m_tooltip.AddTool(GetDlgItem(IDC_PREV), IDS_RIGHTVIEW_NAVIGATE);
	m_tooltip.SetTitle(1, "Tipp");
	m_tooltip.Activate(TRUE);

	m_next.LoadBitmaps(IDB_NEXT,IDB_NEXT1,IDB_NEXT,IDB_NEXT2);
	m_prev.LoadBitmaps(IDB_PREV,IDB_PREV1,IDB_PREV,IDB_PREV2);
}

void CIstoolRVOrder::OnNext() 
{
	int next;
	int index;

	CPropertyPageExt* page = m_pSheet->GetActivePage();
	ASSERT(page);
	CWnd* focused = page->GetFocus();
	if(m_pSheet->IsModified()) OnAnnehmen();

	//Anfangsposition bestimmen
	index = m_pfl->findItem((CObject*) m_pSheet->m_pOrder);

	if ((next = m_pfl->GetNextItem(index,LVNI_BELOW)) > -1) {
		// Hebe Selektierung für alle Items auf
		for (int i = 0; i < m_pfl->GetItemCount(); i++) {
			m_pfl->SetItemState(index,~LVIS_SELECTED,LVIS_SELECTED);
		}
		index = next;
		m_pfl->SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);	
	}
	SetButtonStatus(index);
	//focused->SetFocus();
}

void CIstoolRVOrder::OnPrev() 
{
	int prev;
	int index;

	CPropertyPageExt* page = m_pSheet->GetActivePage();
	ASSERT(page);
	CWnd* focused = page->GetFocus();
	if(m_pSheet->IsModified()) OnAnnehmen();

	//Anfangsposition bestimmen
	index = m_pfl->findItem((CObject*) m_pSheet->m_pOrder);

	if ((prev = m_pfl->GetNextItem(index,LVNI_ABOVE)) > -1) {
		// Hebe Selektierung für alle Items auf
		for (int i = 0; i < m_pfl->GetItemCount(); i++) {
			m_pfl->SetItemState(index,~LVIS_SELECTED,LVIS_SELECTED);
		}
		index = prev;
		m_pfl->SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);	
	}
	SetButtonStatus(index);
	//focused->SetFocus();
}

void CIstoolRVOrder::SetButtonStatus(int iIndex)
{
	int index;

	if (!m_pfl) { return; }

	GetDlgItem(IDC_PREV)->EnableWindow(FALSE);
	GetDlgItem(IDC_NEXT)->EnableWindow(FALSE);	
	
	if (iIndex == -1) {
		LVFINDINFO findInfo;
		findInfo.flags = LVFI_PARAM;
		findInfo.lParam = (LPARAM)m_pSheet->m_pOrder;
		index = m_pfl->FindItem(&findInfo);
	} else {
		index = iIndex;
	}
	
	if ((index > -1) && (index < m_pfl->GetItemCount())) {
		GetDlgItem(IDC_PREV)->EnableWindow(TRUE);
		GetDlgItem(IDC_NEXT)->EnableWindow(TRUE);
	}

}
BOOL CIstoolRVOrder::PreTranslateMessage(MSG* pMsg)
{
	m_tooltip.RelayEvent(pMsg);

	return CFormViewEx::PreTranslateMessage(pMsg);
}

void CIstoolRVOrder::ResetSheet(void)
{
	if (m_pSheet) UpdatePropSheet(NULL);
}
