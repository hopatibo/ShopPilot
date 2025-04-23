// IstoolRVKunden.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolRVKip.h"
#include "IstoolDoc.h"
#include "mainfrm.h"
#include "ViewTabElem.h"
#include "IstoolKipListView.h"
#include "IstoolKundenListView.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CIstoolRVKip, CFormView)

CIstoolRVKip::CIstoolRVKip() : CFormViewEx(CIstoolRVKip::IDD)
{
	m_pSheet = NULL;
	m_bInitialPaint = true;
	m_index = -1;
	m_bPinned = 0;

	memset(&m_lf, 0, sizeof(LOGFONT));       // zero out structure
	m_lf.lfHeight = 20;                      // request a 12-pixel-height font
	m_lf.lfWeight = 400;
	strcpy_s(m_lf.lfFaceName, "Arial");        // request a face name "Arial"
	VERIFY(m_font.CreateFontIndirect(&m_lf));  // create the font

}

CIstoolRVKip::~CIstoolRVKip()
{
}


BEGIN_MESSAGE_MAP(CIstoolRVKip, CFormView)
	//{{AFX_MSG_MAP(CIstoolRVKip)
		ON_WM_CREATE()
		ON_WM_SIZE()
		ON_WM_LBUTTONUP()
		ON_BN_CLICKED(IDC_ABBRECHEN, OnAbbrechen)
		ON_BN_CLICKED(IDC_ANNEHMEN, OnAnnehmen)
		ON_BN_CLICKED(IDC_NEXT,OnNext)
		ON_BN_DOUBLECLICKED(IDC_NEXT,OnNext)
		ON_BN_CLICKED(IDC_PREV,OnPrev)
		ON_BN_DOUBLECLICKED(IDC_PREV,OnPrev)
		ON_BN_CLICKED(IDC_IMAGE_PIN, SwitchPinState)
		ON_WM_HSCROLL()
		ON_BN_CLICKED(IDC_CROSSITEM, OnCrossitem)
		ON_WM_MOUSEMOVE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// Diagnose CIstoolRVSubkat

#ifdef _DEBUG
void CIstoolRVKip::AssertValid() const
{
	CView::AssertValid();
}

void CIstoolRVKip::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

CIstoolDoc* CIstoolRVKip::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CIstoolDoc)));
	return (CIstoolDoc*)m_pDocument;
}

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CIstoolRVSubkat 


void CIstoolRVKip::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CIstoolRVKip)
	DDX_Control(pDX, IDC_PREV, m_prev);
	DDX_Control(pDX, IDC_NEXT, m_next);
	DDX_Control(pDX, IDC_CROSSITEM, m_btnCrossitem);
	DDX_Control(pDX, IDC_IMAGE_PIN, m_staticPin);
	//}}AFX_DATA_MAP
}


int CIstoolRVKip::OnCreate(LPCREATESTRUCT lpCreateStruct) {
	
	if (CFormView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	ModifyStyleEx(0, WS_EX_TRANSPARENT);   
	ModifyStyle(WS_HSCROLL, 0);
	
	return 0;
}



void CIstoolRVKip::SetTitle(CString title) {
	m_title = title;

	CRect rect;
	GetWindowRect(&rect);
	CRect rtitle = CRect(0, 0, rect.Width(), 30);
 	InvalidateRect(&rtitle); //redraw erzwingen
}

void CIstoolRVKip::OnDraw(CDC* pDC) 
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

void CIstoolRVKip::OnSize(UINT nType, int cx, int cy) 
{
	if (nType != 0 || cx != 0 || cy != 0)
		CFormView::OnSize(nType, cx, cy);
		
	DrawButtons();

	if ((cx != 0 || cy != 0 || m_bInitialPaint) && m_pSheet) 
		m_pSheet->Resize();	

}

void CIstoolRVKip::ResizeNow()
{
	CRect rect;
	GetWindowRect(&rect);
	OnSize(0,rect.Width(),rect.Height());
}

//wird von m_pSheet->Resize() aufgerufen
void CIstoolRVKip::DrawButtons() {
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

}		


void CIstoolRVKip::OnLButtonUp(UINT nFlags, CPoint point) 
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
				int ret = AfxMessageBox("Änderungen KIP übernehmen?", MB_YESNOCANCEL);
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
			//done TODO: switchviews
			CView::OnLButtonUp(nFlags, point);
			SetFocus();
            pMFRAME->SwitchViews(i);
			return;
		}
	}

	CView::OnLButtonUp(nFlags, point);
}

void CIstoolRVKip::SaveSheet() {
	if (m_pSheet) {
		if (m_pSheet->saveData()) // Daten speichern
			m_pSheet->SetAllModified(false);		
	}	
}

CKipSheet* CIstoolRVKip::UpdatePropSheet(CKip* ko, int index, int action, CKip *save)
{

	CIstoolDoc* p_doc = (CIstoolDoc*) GetDocument();

	if (!m_pSheet) {	
		//erster Aufruf
		m_pSheet = new CKipSheet(ko, p_doc, this);
		m_pSheet->SetKip(ko);

		VERIFY(m_pSheet->Create(this, WS_CHILD | WS_VISIBLE, 0));
	} else {
		if (ko)
		{
			if (m_pSheet->IsModified()) {
				int ret = AfxMessageBox("Änderungen Kunden Preis übernehmen?", MB_YESNO);
				if (ret == IDYES) 
					AnnehmenSwitch();
				else
					OnAbbrechen();

			}		
		}
		m_pSheet->SetKip(ko);
	}
//Neue Werte setzen
	m_index = index;
	m_save = save;
	m_action = action;

// Darstellung updaten
	m_pSheet->setData(true);
	m_pSheet->Resize();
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

void CIstoolRVKip::OnAbbrechen() 
{
	m_pSheet->setData(true); //Daten neu lesen
	m_pSheet->SetAllModified(false);
}

void CIstoolRVKip::OnAnnehmen() 
{
	if (m_pSheet->saveData()) {// Daten speichern
		m_pSheet->SetAllModified(false);
		((CIstoolDoc*) GetDocument())->m_pKipListView->QuitEditKip(m_pSheet->kip, m_action, m_index, NULL, FALSE);
		if (m_action == EDIT_ITEM_NEW) { //keinen weitern User anlegen
			m_pSheet->kip = NULL;
			SetTitle("kein Kunde selektiert");
			m_pSheet->setData(true); //Daten neu lesen
		}
	} else { // Daten fehlerhaft
		((CIstoolDoc*) GetDocument())->m_pKipListView->QuitEditKip(m_pSheet->kip,EDIT_NO_OPERATION, m_index, NULL, FALSE);
	}
}

void CIstoolRVKip::AnnehmenSwitch() {
	if (m_pSheet->saveData()) {// Daten speichern
		m_pSheet->SetAllModified(false);
		((CIstoolDoc*) GetDocument())->m_pKipListView->QuitEditKip(m_pSheet->kip, m_action, m_index, NULL, TRUE);
		if (m_action == EDIT_ITEM_NEW) { //keinen weitern User anlegen
			m_pSheet->kip = NULL;
			SetTitle("kein Kunde selektiert");
			m_pSheet->setData(true); //Daten neu lesen
		}
	} else { // Daten fehlerhaft
		((CIstoolDoc*) GetDocument())->m_pKipListView->QuitEditKip(m_pSheet->kip,EDIT_NO_OPERATION, m_index, NULL, TRUE);
	}
}

void CIstoolRVKip::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();

	// ToolTips für die < > Btns erzeugen
	if (!m_tooltip.m_hWnd)
		m_tooltip.Create(this);
	m_tooltip.AddTool(GetDlgItem(IDC_NEXT), IDS_RIGHTVIEW_NAVIGATE);
	m_tooltip.AddTool(GetDlgItem(IDC_PREV), IDS_RIGHTVIEW_NAVIGATE);
	m_tooltip.SetTitle(1, "Tipp");
	m_tooltip.Activate(TRUE);

	m_next.LoadBitmaps(IDB_NEXT,IDB_NEXT1,IDB_NEXT,IDB_NEXT2);
	m_prev.LoadBitmaps(IDB_PREV,IDB_PREV1,IDB_PREV,IDB_PREV2);

	if (!m_bmPinup.m_hObject)
		m_bmPinup.LoadBitmap(IDB_BITMAP_PINUP);
	if (!m_bmPindown.m_hObject)
		m_bmPindown.LoadBitmap(IDB_BITMAP_PINDOWN);
	m_staticPin.SetBitmap(m_bmPinup);

	m_bPinned = FALSE;

	SetDlgItemText(IDC_CROSSITEM,"Kunde/Artikel einfügen");


	m_btnCrossitem.EnableWindow(FALSE);

}

void CIstoolRVKip::OnNext() 
{
	int next;
	int index;

	if(m_pSheet->IsModified()) OnAnnehmen();

	
	CFlatVListCtrl* pflc = &(((CIstoolDoc*) GetDocument())->m_pKipListView->m_KipListCtrl); 

	//Anfangsposition bestimmen
	index = pflc->findItem((CObject*) m_pSheet->kip);

	if ((next = pflc->GetNextItem(index,LVNI_BELOW)) > 0) {
		GetDlgItem(IDC_NEXT)->EnableWindow(TRUE);
		GetDlgItem(IDC_PREV)->EnableWindow(TRUE);
		pflc->SetItemState(index,~LVIS_SELECTED,LVIS_SELECTED);	
		index = next;
		pflc->SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);		
		pflc->EnsureVisible(index,FALSE);
	} else {
		GetDlgItem(IDC_NEXT)->EnableWindow(FALSE);
	}
}

void CIstoolRVKip::OnPrev() 
{
	int prev;
	int index;

	if(m_pSheet->IsModified()) OnAnnehmen();

	CFlatVListCtrl* pflc = &(((CIstoolDoc*) GetDocument())->m_pKipListView->m_KipListCtrl); 

	//Anfangsposition bestimmen
	index = pflc->findItem((CObject*) m_pSheet->kip);

	if ((prev = pflc->GetNextItem(index,LVNI_ABOVE)) > 0) {
		GetDlgItem(IDC_NEXT)->EnableWindow(TRUE);
		GetDlgItem(IDC_PREV)->EnableWindow(TRUE);
		pflc->SetItemState(index,~LVIS_SELECTED,LVIS_SELECTED);	
		index = prev;
		pflc->SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);	
		pflc->EnsureVisible(index,FALSE);
	} else {
		GetDlgItem(IDC_PREV)->EnableWindow(FALSE);
	}
}

void CIstoolRVKip::SetButtonStatus()
{
	int index;
	
	CFlatVListCtrl* pflc = &(((CIstoolDoc*) GetDocument())->m_pKipListView->m_KipListCtrl);

	//Anfangsposition bestimmen
	index = pflc->findItem((CObject*) m_pSheet->kip);
	
	if (index <= 0) {
		GetDlgItem(IDC_PREV)->EnableWindow(FALSE);
		GetDlgItem(IDC_NEXT)->EnableWindow(FALSE);	
	} else {
		GetDlgItem(IDC_PREV)->EnableWindow(TRUE);
		GetDlgItem(IDC_NEXT)->EnableWindow(TRUE);
	}

}

BOOL CIstoolRVKip::PreTranslateMessage(MSG* pMsg)
{
	m_tooltip.RelayEvent(pMsg);

	// TODO: Speziellen Code hier einfügen und/oder Basisklasse aufrufen
	if (pMsg->message == WM_LBUTTONUP) {
		CRect rect;
		CPoint point = pMsg->pt;
		m_staticPin.GetWindowRect(&rect);
		if (rect.PtInRect(point)) {
			SwitchPinState();
		}
	}
	
	return CFormViewEx::PreTranslateMessage(pMsg);
}




void CIstoolRVKip::SwitchPinState()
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



void CIstoolRVKip::ResetSheet(void)
{
	if (m_pSheet) UpdatePropSheet(NULL);
}

#include "flatlistctrl.h"
#include "flatvlistctrl.h"
#include "istoolmview.h"

void CIstoolRVKip::OnCrossitem() 
{
	m_btnCrossitem.SetState(FALSE);

	CFlatListCtrl* pflc = pISTOOLDOC->m_pMListView->GetActiveListCtrl(); 
	POSITION pos = pflc->GetFirstSelectedItemPosition();
	int index;
	while (pos) {
        if(0==(index = pflc->GetNextSelectedItem(pos))) continue;  // index 0 überspringen
	 	CItem* x = (CItem*) pflc->GetItemData(index);
        if (x) {
			CString id = (CString) x->GetIdNr();
			if (m_pSheet->getItem()) {
				if (id != (CString) m_pSheet->getItem()->GetIdNr()) {
					CPropertyPageExt *activepage = (CPropertyPageExt*)(m_pSheet->GetPage(m_pSheet->GetActiveIndex()));
					ASSERT(activepage);
//					if (activepage->m_editid && (activepage->m_editid==IDC_ITEMID)) {
						CWnd* pWnd = activepage->GetDlgItem(IDC_ITEMID);

	 					if (pWnd != NULL)
							if (IsWindow(pWnd->m_hWnd)) {
								pWnd->SetWindowText(id);
								activepage->SetModified(TRUE);
								activepage->UpdateData();
							}
//					}
				}
			}
		}
	}
	CFlatVListCtrl* pfvlc = &(pISTOOLDOC->m_pKListView->m_KundenList); 
	pos = pfvlc->GetFirstSelectedItemPosition();
	while (pos) {
        if(0==(index = pfvlc->GetNextSelectedItem(pos))) continue;  // index 0 überspringen
	 	CUserData* x = (CUserData*) pfvlc->GetItemData(index);
        if (x) {
			CString user = (CString) x->GetIdNr();
			if (m_pSheet->getItem()) {
				CPropertyPageExt *activepage = (CPropertyPageExt*)(m_pSheet->GetPage(m_pSheet->GetActiveIndex()));
				ASSERT(activepage);
//				if (activepage->m_editid && (activepage->m_editid==IDC_KUNDENNR)) {
					CWnd* pWnd = activepage->GetDlgItem(IDC_KUNDENNR);

	 				if (pWnd != NULL)
						if (IsWindow(pWnd->m_hWnd)) {
							pWnd->SetWindowText(user);
							activepage->SetModified(TRUE);
							activepage->UpdateData();
						}
//				   }
			   }
		   }
		}
	
}
