// IstoolRVSubkat.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolRVSubkat.h"
#include "istooldoc.h"
#include "ViewTab.h"
#include "ViewTabElem.h"
#include "MainFrm.h"
#include "itemexsheet.h"
#include "istoolmview.h"
#include ".\istoolrvsubkat.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIstoolRVSubkat

IMPLEMENT_DYNCREATE(CIstoolRVSubkat, CFormView)

CIstoolRVSubkat::CIstoolRVSubkat() : CFormViewEx(CIstoolRVSubkat::IDD)
{
	m_pSheet = NULL;
	m_bInitialPaint = true;
	m_iShowWindows = 0;

	memset(&m_lf, 0, sizeof(LOGFONT));       // zero out structure
	m_lf.lfHeight = 20;                      // request a 12-pixel-height font
	m_lf.lfWeight = 400;
	strcpy_s(m_lf.lfFaceName, "Arial");        // request a face name "Arial"
	VERIFY(m_font.CreateFontIndirect(&m_lf));  // create the font
}

CIstoolRVSubkat::~CIstoolRVSubkat()
{
}


BEGIN_MESSAGE_MAP(CIstoolRVSubkat, CView)
	//{{AFX_MSG_MAP(CIstoolRVSubkat)
		ON_WM_CREATE()
		ON_WM_SIZE()
		ON_WM_LBUTTONUP()
		ON_BN_CLICKED(IDC_ABBRECHEN, OnAbbrechen)
		ON_BN_CLICKED(IDC_ANNEHMEN, OnAnnehmen)
		ON_BN_CLICKED(IDC_NEXT,OnNext)
		ON_BN_CLICKED(IDC_PREV,OnPrev)
		ON_BN_DOUBLECLICKED(IDC_NEXT,OnNext)
		ON_BN_DOUBLECLICKED(IDC_PREV,OnPrev)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// Diagnose CIstoolRVSubkat

#ifdef _DEBUG
void CIstoolRVSubkat::AssertValid() const
{
	CView::AssertValid();
}

void CIstoolRVSubkat::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

CIstoolDoc* CIstoolRVSubkat::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CIstoolDoc)));
	return (CIstoolDoc*)m_pDocument;
}


void CIstoolRVSubkat::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CIstoolRVSubkat)
	DDX_Control(pDX, IDC_PREV, m_prev);
	DDX_Control(pDX, IDC_NEXT, m_next);
	//}}AFX_DATA_MAP
}


/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CIstoolRVSubkat 

int CIstoolRVSubkat::OnCreate(LPCREATESTRUCT lpCreateStruct) {
	
	if (CFormView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	ModifyStyleEx(0, WS_EX_TRANSPARENT);   
	ModifyStyle(WS_HSCROLL, 0);
	
	return 0;
}



void CIstoolRVSubkat::SetTitle(CString title) {
	m_title = title;

	CRect rect;
	GetWindowRect(&rect);
	CRect rtitle = CRect(0, 0, rect.Width(), 30);
 	InvalidateRect(&rtitle); //redraw erzwingen
}

void CIstoolRVSubkat::OnDraw(CDC* pDC) 
{	
	if (!pDC) return;
	// Überschrift zeichnen
	CRect rect;
	GetWindowRect(&rect);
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

	//font.DeleteObject();

	if (m_bInitialPaint) {
		OnSize(0,0,0);
		m_bInitialPaint = false;
	}
	//Tabs zeichnen
	pMFRAME->m_rViewTab.Draw(pDC);
}

void CIstoolRVSubkat::OnSize(UINT nType, int cx, int cy) 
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
			//m_pSheet->Resize(NULL, 0, 30, 0, rOk.Height() + CVT_HEIGHT);	
		m_pSheet->Resize(); // 20: Standard, CVT_HEIGHT Tabs!
		//}
		// Fläche verkleinern um Tabs zeichnen zu können	16
		//m_pSheet->MoveWindow( 0, 0, cx, cy - rOk.Height());
	}
}

void CIstoolRVSubkat::ResizeNow()
{
	CRect rect;
	GetWindowRect(&rect);
	OnSize(0,rect.Width(),rect.Height());
}

//wird von m_pSheet->Resize() aufgerufen
void CIstoolRVSubkat::DrawButtons() {
	CRect rCancel, rOk;

	CRect rect;
	GetWindowRect(&rect);

	CWnd* pCancel = GetDlgItem(IDC_ABBRECHEN);
	CWnd* pOk = GetDlgItem(IDC_ANNEHMEN);
	
	// Abbrechen-Btn zeichnen
	if (pCancel) {
		pCancel->GetWindowRect(&rCancel);
		
		rect = CRect(rect.left, rect.top, rect.right, rect.bottom - rCancel.Height() - 17);

		rCancel = CRect(rect.right-rCancel.Width(), rect.bottom,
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
		rnext = CRect(30, rCancel.top - 1, 
						54, rCancel.bottom -3);

		pnext->MoveWindow(&rnext);
	}

	CRect rprev;
	CWnd* pprev = GetDlgItem(IDC_PREV);
	if (pprev) {
		pprev->GetWindowRect(&rprev);
		rprev = CRect(5, rCancel.top - 1, 
						29, rCancel.bottom - 3);

		pprev->MoveWindow(&rprev);
	}
}		





void CIstoolRVSubkat::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// In Tab geklickt?
	BOOL bSwitch = FALSE;
	int i = pMFRAME->m_rViewTab.HitTest(point);
	if (i != 0) 
	{
		if (m_pSheet) 
		{	
			if (m_pSheet->IsModified()) 
			{
				int ret = AfxMessageBox("Änderungen Kunde übernehmen?", MB_YESNOCANCEL);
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

CItemExSheet* CIstoolRVSubkat::UpdatePropSheet(CItem *i, int index, int action, CPage *editpage, CItem *save)
{

	CIstoolDoc* p_doc = (CIstoolDoc*) GetDocument();

	if (!m_pSheet) {	
		//erster Aufruf
		m_pSheet = new CItemExSheet(p_doc,this);
		m_pSheet->SetItem(i);

		VERIFY(m_pSheet->Create(this, WS_CHILD | WS_VISIBLE, 0));
		/*{
			delete m_pSheet;
			m_pSheet = NULL;
			return NULL;
		}*/
	} else {
		if (m_pSheet->IsModified()) {
			int ret = AfxMessageBox("Änderungen übernehmen?", MB_YESNO);
			if (ret == IDYES) 
				OnAnnehmen();
			else
				OnAbbrechen();

		}		
		m_pSheet->SetItem(i);
	}
//Neue Werte setzen
	m_index = index;
	m_save = save;
	m_action = action;
	m_editpage = editpage;

// Darstellung updaten
	m_pSheet->setData(true);
	ResizeNow();
	// Reiter aktualisieren
	CViewTabElem* pelem = 
	pMFRAME->m_rViewTab.GetElem(pMFRAME->GetRightPaneView());
	if (pelem) {
		if (pelem->Status == VTE_DISABLED)
			pelem->Status = VTE_ENABLED;
	}	
	return m_pSheet;
}

void CIstoolRVSubkat::OnAbbrechen() 
{
	m_pSheet->setData(true); //Daten neu lesen
	m_pSheet->SetAllModified(false);
}

void CIstoolRVSubkat::OnAnnehmen() 
{
	m_pSheet->saveData(); // Daten speichern
	// view aktualisieren
	((CIstoolDoc*) GetDocument())->m_pMListView->
		QuitEditSubkatItem(m_pSheet->m_pitem,m_action,m_index,m_editpage);
	m_pSheet->SetAllModified(false);
}


void CIstoolRVSubkat::OnInitialUpdate() 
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


void CIstoolRVSubkat::OnNext() 
{
	int next;
	int index;

	if(m_pSheet->IsModified())
		OnAnnehmen();
	
	CFlatListCtrl* pflc = ((CIstoolDoc*) GetDocument())->m_pMListView->GetActiveListCtrl(); 

	//Anfangsposition bestimmen
	LVFINDINFO f;
	f.flags  = LVFI_PARAM;
	f.lParam = (long) m_pSheet->m_pitem;
	index = pflc->FindItem(&f);
	if ((next = pflc->GetNextItem(index,LVNI_BELOW)) >= 0) {
		pflc->SetItemState(index,~LVIS_SELECTED,LVIS_SELECTED);	
		index = next;
		pflc->SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);		
		pflc->EnsureVisible(index,FALSE);
	} else {
		GetDlgItem(IDC_NEXT)->EnableWindow(FALSE);
	} 
	UpdateButtons();
}

void CIstoolRVSubkat::OnPrev() 
{
	int prev;
	int index;

	if(m_pSheet->IsModified()) OnAnnehmen();

	CFlatListCtrl* pflc = ((CIstoolDoc*) GetDocument())->m_pMListView->GetActiveListCtrl(); 

	//Anfangsposition bestimmen
	LVFINDINFO f;
	f.flags  = LVFI_PARAM;
	f.lParam = (long) m_pSheet->m_pitem;
	index = pflc->FindItem(&f);

	if ((prev = pflc->GetNextItem(index,LVNI_ABOVE)) >= 0) {
		pflc->SetItemState(index,~LVIS_SELECTED,LVIS_SELECTED);	
		index = prev;
		pflc->SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);	
		pflc->EnsureVisible(index,FALSE);
	} else {
		GetDlgItem(IDC_PREV)->EnableWindow(FALSE);
	}
	UpdateButtons();
}

void CIstoolRVSubkat::UpdateButtons() {
	CFlatListCtrl* pflc = ((CIstoolDoc*) GetDocument())->m_pMListView->GetActiveListCtrl(); 

	//Anfangsposition bestimmen
	LVFINDINFO f;
	f.flags  = LVFI_PARAM;
	f.lParam = (long) m_pSheet->m_pitem;
	int index = pflc->FindItem(&f);

	GetDlgItem(IDC_NEXT)->EnableWindow(TRUE);
	GetDlgItem(IDC_PREV)->EnableWindow(TRUE);

	if ((pflc->GetNextItem(index,LVNI_ABOVE)) < 0) {
		GetDlgItem(IDC_PREV)->EnableWindow(FALSE);
	} 

	if ((pflc->GetNextItem(index,LVNI_BELOW)) < 0) {
		GetDlgItem(IDC_NEXT)->EnableWindow(FALSE);
	} 
}

void CIstoolRVSubkat::SaveSheet() {
	if (m_pSheet) {
		m_pSheet->saveData(); // Daten speichern
		m_pSheet->SetAllModified(false);		
	}	
}

void CIstoolRVSubkat::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	if (bShow == false) {
		/* Wenn der View versteckt werden soll, muss dem VPEEdit der Fokus abgenommen
		   werden, da sich das Programm sonst aufhängt */
		//AfxGetMainWnd()->SetFocus();
		//AfxGetMainWnd()->SetActiveWindow();
	}

	CView::OnShowWindow(bShow, nStatus);
}

BOOL CIstoolRVSubkat::PreTranslateMessage(MSG* pMsg)
{
	m_tooltip.RelayEvent(pMsg);

	return CFormViewEx::PreTranslateMessage(pMsg);
}

void CIstoolRVSubkat::ResetSheet(void)
{
	if (m_pSheet) UpdatePropSheet(NULL);
}
