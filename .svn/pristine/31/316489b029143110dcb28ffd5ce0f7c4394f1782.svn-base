// ArtikelOptionenView.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "itemsheet.h"
#include "istooldoc.h"
#include "istoolrightview.h"
#include "HTMLEditor/crtview.h"
#include "VisualForms/vmemdc.h"
#include "ViewTabElem.h"
#include "Istoolmview.h"
#include "mainfrm.h"
#include ".\artikeloptionenview.h"
#include ".\tabview.h"
#include "pilotini.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CArtikelOptionenView

IMPLEMENT_DYNCREATE(CArtikelOptionenView, CFormView)

CArtikelOptionenView::CArtikelOptionenView()
	: CFormViewEx(CArtikelOptionenView::IDD)
{
	//{{AFX_DATA_INIT(CArtikelOptionenView)
	//}}AFX_DATA_INIT
	m_pSheet = NULL;
	m_bInitialPaint = true;

	memset(&m_lf, 0, sizeof(LOGFONT));       // zero out structure
	m_lf.lfHeight = 20;                      // request a 12-pixel-height font
	m_lf.lfWeight = 400;
	strcpy_s(m_lf.lfFaceName, "Arial");        // request a face name "Arial"
	VERIFY(m_font.CreateFontIndirect(&m_lf));  // create the font
}

CArtikelOptionenView::~CArtikelOptionenView()
{
	if (m_pSheet) delete m_pSheet;
	m_pSheet = NULL;
}

void CArtikelOptionenView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CArtikelOptionenView)
	DDX_Control(pDX, IDC_CROSSITEM, m_btnCrossitem);
	DDX_Control(pDX, IDC_IMAGE_PIN, m_staticPin);
	DDX_Control(pDX, IDC_PREV, m_prev);
	DDX_Control(pDX, IDC_NEXT, m_next);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CArtikelOptionenView, CFormView)
	//{{AFX_MSG_MAP(CArtikelOptionenView)
	ON_WM_SIZE()
	ON_WM_CREATE()
	ON_BN_CLICKED(IDC_ABBRECHEN, OnAbbrechen)
	ON_BN_CLICKED(IDC_ANNEHMEN, OnAnnehmen)
	ON_BN_CLICKED(IDC_NEXT,OnNext)
	ON_BN_CLICKED(IDC_PREV,OnPrev)
	ON_BN_CLICKED(IDC_IMAGE_PIN, OnImagePin)
	ON_BN_DOUBLECLICKED(IDC_NEXT,OnNext)
	ON_BN_DOUBLECLICKED(IDC_PREV,OnPrev)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_CROSSITEM, OnCrossitem)
	//}}AFX_MSG_MAP
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Diagnose CArtikelOptionenView

#ifdef _DEBUG
void CArtikelOptionenView::AssertValid() const
{
	CFormView::AssertValid();
}

void CArtikelOptionenView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CArtikelOptionenView 
// i = NULL -> Sheet deaktivieren
CItemSheet* CArtikelOptionenView::UpdatePropSheet(CItem *i, int index, int action, CPage* editpage,CItem *save, int calledBy) {
	m_iCalledBy = calledBy;	
	if (m_bPinned) return m_pSheet;
	p_doc = (CIstoolDoc*) GetDocument();

	// Wenn Artikel View vom Dateiexplorer angezeigt wird
	// < und > nicht sinnvoll
	int show = SW_SHOW;
	if (p_doc->m_pTabView->m_active == IDS_TREE_FILES) {
		show = SW_HIDE;
	} 
	GetDlgItem(IDC_NEXT)->ShowWindow(show);
	GetDlgItem(IDC_PREV)->ShowWindow(show);

	if (!m_pSheet) {	
		//erster Aufruf

		// Sheet anlegen
		m_pSheet = new CItemSheet((CIstoolDoc*) GetDocument(), this);
		m_pSheet->SetItem(i);

		// Oberfläche des Sheets erzeugen
		VERIFY(m_pSheet->Create(this, WS_CHILD | WS_VISIBLE, 0));
		
		//CWnd* pwndPlatzhalter = GetDlgItem(IDC_PLATZHALTER);
		//m_pSheet = new CItemSheet((CIstoolDoc*) GetDocument(), pwndPlatzhalter);
		//m_pSheet->SetItem(i);

		//if (!m_pSheet->Create(pwndPlatzhalter, 
		//	WS_CHILD | WS_VISIBLE, 0))
		//{
		//	delete m_pSheet;
		//	m_pSheet = NULL;
		//	return NULL;
		//}
	} else {
		// Prüfen, ob zuletzt angezeigtes (UND AUCH DAS NEUE) Item noch existiert...
		// Falls nicht sollen auch keine Prüfungen durchgeführt werden.
		// Das kann beim Drag & Drop passieren, weil da das Item gelöscht und
		// neu angelegt wird
		if (!p_doc->myitems.Find(i) && (action != EDIT_ITEM_NEW)) { i = NULL; }
		POSITION pos = p_doc->myitems.Find(m_pSheet->GetItem());
		if (pos) { // Ok Item noch vorhanden, Test durchführen
			if (m_pSheet->IsModified() ) {
				int ret = AfxMessageBox("Änderungen Artikel übernehmen?", MB_YESNO);
				if (ret == IDYES) 
					AnnehmenSwitch();
				else
					OnAbbrechen();
			}		
		} else {
			// NULLen, damit spätere Tests in SetItem nicht wieder zum Absturz führen
			m_pSheet->SetItem(NULL);
		}
		m_pSheet->SetItem(i);
	}
//Neue Werte setzen
	m_index = index;
	m_save = save;
	m_action = action;
	m_editpage = editpage;

// Darstellung updaten

	m_pSheet->setData(true,false);
	SetButtonStatus();

	// Reiter aktualisieren
	CViewTabElem* pelem = 
	pMFRAME->m_rViewTab.GetElem(((CIstoolDoc*)GetDocument())->m_pRightView);
	if (pelem) {
		if (pelem->Status == VTE_DISABLED)
			pelem->Status = VTE_ENABLED;
	}	
	return m_pSheet;
}

void CArtikelOptionenView::SetTitle(CString title) {
	m_title = title;

	CRect rect;
	this->GetWindowRect(&rect);
	CRect rtitle = CRect(0, 0, rect.Width(), 30);
	InvalidateRect(&rtitle);
}

void CArtikelOptionenView::OnDraw(CDC* pDC) 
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
}

void CArtikelOptionenView::OnSize(UINT nType, int cx, int cy) 
{
	if (nType != 0 || cx != 0 || cy != 0) {
		CFormView::OnSize(nType, cx, cy);
		this->ShowScrollBar(SB_HORZ, FALSE);
	}
	
	if (cy) {
		CString ss;
		ss.Format("%d",cy);
		Cpilotini::WriteSPilotProfileString("windowpos","artikel_htmledit_y1",ss);
	}

	DrawButtons();

	if ((cx != 0 || cy != 0 || m_bInitialPaint) && m_pSheet) 
		m_pSheet->Resize();	

}

//wird von m_pSheet->Resize() aufgerufen
void CArtikelOptionenView::DrawButtons() {
	CRect rCancel, rOk;

	CRect rect;
	GetWindowRect(&rect);

	CWnd* pCancel = GetDlgItem(IDC_ABBRECHEN);
	CWnd* pOk = GetDlgItem(IDC_ANNEHMEN);
	// Abbrechen-Btn zeichnen
	if (pCancel) {
		pCancel->GetWindowRect(&rCancel);
		
		// PropertySheet Fläche verkleinern
		rect = CRect(rect.left, rect.top, rect.right, rect.bottom - rCancel.Height());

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
		rnext = CRect(30, rCancel.top, 54, rCancel.bottom);

		pnext->MoveWindow(&rnext);
	}

	CRect rprev;
	CWnd* pprev = GetDlgItem(IDC_PREV);
	if (pprev) {
		pprev->GetWindowRect(&rprev);
		rprev = CRect(5, rCancel.top, 29, rCancel.bottom);

		pprev->MoveWindow(&rprev);
	}

	CRect rPin;
	CWnd* pPin = GetDlgItem(IDC_IMAGE_PIN);

	if (pPin) {
		rPin = rect;
		rPin.top += 5;
		rPin.bottom = rPin.top + 20;
		rPin.right -= 10;
		rPin.left = rPin.right - 20;

		ScreenToClient(&rPin);

		pPin->MoveWindow(&rPin, TRUE);
	}

	CRect rCross;
	CWnd* pCross = GetDlgItem(IDC_CROSSITEM);

	if (pCross) {
		CRect oldRect;
		pCross->GetWindowRect(&oldRect);
		rCross = rnext;
		rCross.left += 50;
		rCross.right = rCross.left + oldRect.Width();
		
		pCross->MoveWindow(&rCross);
	}
}		


int CArtikelOptionenView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CFormView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	ModifyStyleEx(0, WS_EX_TRANSPARENT);   
	ModifyStyle(WS_HSCROLL, 0);
	

	return 0;
}

void CArtikelOptionenView::ResizeNow()
{
	OnSize(0,0,0);
}

void CArtikelOptionenView::OnAbbrechen() 
{
	m_pSheet->setData(true,false); //Daten neu lesen
}

void CArtikelOptionenView::OnAnnehmen() 
{
	if (!p_doc) return;

	// Wenn im Explorer gearbeitet wird, sollen die Daten im IstoolMView 
	// nicht verändert werden!
	if (m_iCalledBy == calledBy::ExplorerView) {	
		p_doc->SetModifiedFlag(TRUE);
		SaveSheet();
		//m_pSheet->SetAllModified(false);
		return;
	}

	if (m_pSheet->saveData()) { // Daten speichern
		// view aktualisieren
		p_doc->m_pMListView->QuitEditItem(m_pSheet->GetItem(),m_action,m_index,m_editpage,m_save,FALSE);
	} else { // Daten fehlerhaft
		p_doc->m_pMListView->QuitEditItem(m_pSheet->GetItem(),EDIT_NO_OPERATION, m_index,m_editpage,NULL, TRUE);
	}
}

void CArtikelOptionenView::AnnehmenSwitch() {
	if (m_pSheet->saveData()) { // Daten speichern
		// view aktualisieren
		p_doc->m_pMListView->QuitEditItem(m_pSheet->GetItem(),m_action,m_index,m_editpage,m_save, TRUE);
	} else { // Daten fehlerhaft
		p_doc->m_pMListView->QuitEditItem(m_pSheet->GetItem(),EDIT_NO_OPERATION, m_index,m_editpage,NULL, TRUE);
	}
}

void CArtikelOptionenView::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();

	// ToolTips für die < > Btns erzeugen
	if (!m_tooltip.m_hWnd)
		m_tooltip.Create(this);
	m_tooltip.AddTool(GetDlgItem(IDC_NEXT), IDS_RIGHTVIEW_NAVIGATE);
	m_tooltip.AddTool(GetDlgItem(IDC_PREV), IDS_RIGHTVIEW_NAVIGATE);
	m_tooltip.SetTitle(1, "Tipp");
	m_tooltip.Activate(TRUE);
	
	if (!m_bmPinup.m_hObject)
		m_bmPinup.LoadBitmap(IDB_BITMAP_PINUP);
	if (!m_bmPindown.m_hObject)
		m_bmPindown.LoadBitmap(IDB_BITMAP_PINDOWN);
	m_staticPin.SetBitmap(m_bmPinup);

	m_bPinned = FALSE;
	m_btnCrossitem.EnableWindow(FALSE);

	this->ShowScrollBar(SB_HORZ, FALSE);	


}

void CArtikelOptionenView::OnNext() 
{
	int next;
	int index;

	CPropertyPageExt* page = m_pSheet->GetActivePage();
	ASSERT(page);
	CWnd* focused = page->GetFocus();

	if(m_pSheet->IsModified()) OnAnnehmen();
	
	CFlatListCtrl* pflc = p_doc->m_pMListView->GetActiveListCtrl(); 

	//Anfangsposition bestimmen
	LVFINDINFO f;
	f.flags  = LVFI_PARAM;
	f.lParam = (long) m_pSheet->GetItem();
	index = pflc->FindItem(&f);
	if ((next = pflc->GetNextItem(index,LVNI_BELOW)) > 0) {
		pflc->SetItemState(index,~LVIS_SELECTED,LVIS_SELECTED);	
		index = next;
		pflc->SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);		
		pflc->EnsureVisible(index,FALSE);
	} 
	SetButtonStatus();
}

void CArtikelOptionenView::OnPrev() 
{
	int prev;
	int index;

	if(m_pSheet->IsModified()) OnAnnehmen();

	CFlatListCtrl* pflc = p_doc->m_pMListView->GetActiveListCtrl(); 

	//Anfangsposition bestimmen
	LVFINDINFO f;
	f.flags  = LVFI_PARAM;
	f.lParam = (long) m_pSheet->GetItem();
	index = pflc->FindItem(&f);

	if ((prev = pflc->GetNextItem(index,LVNI_ABOVE)) > 0) {
		pflc->SetItemState(index,~LVIS_SELECTED,LVIS_SELECTED);	
		index = prev;
		pflc->SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);	
		pflc->EnsureVisible(index,FALSE);
	}
	SetButtonStatus();
} 

void CArtikelOptionenView::SetButtonStatus()
{
	int index;

	CFlatListCtrl* pflc = p_doc->m_pMListView->GetActiveListCtrl(); 

	//Anfangsposition bestimmen
	LVFINDINFO f;
	f.flags  = LVFI_PARAM;
	f.lParam = (long) m_pSheet->GetItem();
	index = pflc->FindItem(&f);
	
	m_prev.EnableWindow(TRUE);
	m_next.EnableWindow(TRUE);

	if (index <= 1) {
		m_prev.EnableWindow(FALSE);
	}
	if (index == pflc->GetItemCount() - 1) {
		m_next.EnableWindow(FALSE);
	}
}


void CArtikelOptionenView::SaveSheet() {
	if (m_pSheet) {
		if (m_pSheet->saveData()) // Daten speichern
			m_pSheet->SetAllModified(false);		
	}	
}

void CArtikelOptionenView::OnImagePin() 
{
	SwitchPinState();	
}

BOOL CArtikelOptionenView::PreTranslateMessage(MSG* pMsg) 
{
	m_tooltip.RelayEvent(pMsg);
	// TODO: Speziellen Code hier einfügen und/oder Basisklasse aufrufen
	if (pMsg->message == WM_LBUTTONUP) {
		CRect rect;
		CPoint point = pMsg->pt;

		m_staticPin.GetWindowRect(&rect);
		if (rect.PtInRect(point)) {
			OnImagePin();
		}
	}
	
	return CFormViewEx::PreTranslateMessage(pMsg);
}

void CArtikelOptionenView::OnCrossitem() 
{
	m_btnCrossitem.SetState(FALSE);

	CFlatListCtrl* pflc = p_doc->m_pMListView->GetActiveListCtrl(); 

	POSITION pos = pflc->GetFirstSelectedItemPosition();
	int index;
	while (pos) {
        if(0==(index = pflc->GetNextSelectedItem(pos))) continue;  // index 0 überspringen
	 	CItem* x = (CItem*) pflc->GetItemData(index);
        if (x) {
			CString id = (CString) x->GetIdNr();
			if (m_pSheet->GetItem()) {
				if (id != (CString) m_pSheet->GetItem()->GetIdNr()) {
					CPropertyPageExt *activepage = (CPropertyPageExt*)(m_pSheet->GetPage(m_pSheet->GetActiveIndex()));
					ASSERT(activepage);
					if (activepage->m_editid) {
						CWnd* pWnd = activepage->GetDlgItem(activepage->m_editid);

	 					if (pWnd != NULL)
							if (IsWindow(pWnd->m_hWnd)) {
								CString temp;
								pWnd->GetWindowText(temp);
								if (!temp.IsEmpty()) temp += ",";
								temp += id;
								pWnd->SetWindowText(temp);
								activepage->SetModified(TRUE);
								activepage->UpdateData();
							}
					}
				}
			}
		}
	}

}

void CArtikelOptionenView::SwitchPinState()
{
	if (m_bPinned) { // Unpin
		m_staticPin.SetBitmap(m_bmPinup);
		m_bPinned = FALSE;
		m_btnCrossitem.EnableWindow(FALSE);
		// Hier vielleicht zum richtigen Eintrag springen...
		// Problem, wenn andere Unterkategorie
	} else {		 // Pin
		m_staticPin.SetBitmap(m_bmPindown);
		m_bPinned = TRUE;
		m_btnCrossitem.EnableWindow(TRUE);
		m_next.EnableWindow(FALSE);
		m_prev.EnableWindow(FALSE);
	}
}
void CArtikelOptionenView::ResetSheet(void)
{
	if (m_pSheet) {
		UpdatePropSheet(NULL);
	}
}
