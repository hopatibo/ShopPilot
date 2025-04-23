// ViewTab.cpp: Implementierung der Klasse CViewTab.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ViewTab.h"
#include "ViewTabElem.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CViewTab::CViewTab()
{
	m_RectWidth = 50;
	m_Height = 16;


	m_rgb_hintergrund = RGB(200,200,200);
	m_rgb_black = RGB(0,0,0);
	m_rgb_white = RGB(255,255,255);
	
	m_rgb_gray = RGB(150,150,150);
	m_rgb_system = ::GetSysColor(COLOR_BTNFACE);

	m_pen_black = new CPen;
	if (!m_pen_black->CreatePen(PS_SOLID, 1, m_rgb_black)) { ASSERT(1==2); return;}

	m_pen_white = new CPen;
	if (!m_pen_white->CreatePen(PS_SOLID, 1, m_rgb_white)) { ASSERT(1==2); return;}

	m_pen_background = new CPen;
	if (!m_pen_background->CreatePen(PS_SOLID, 1, m_rgb_system)) { ASSERT(1==2); return;}

	m_pen_gray = new CPen;
	if (!m_pen_gray->CreatePen(PS_SOLID, 1, m_rgb_gray)) { ASSERT(1==2); return;}

	m_br_white = new CBrush;
	if (!m_br_white->CreateSolidBrush(m_rgb_white)) { ASSERT(1==2); return;}

	m_br_background = new CBrush;
	if (!m_br_background->CreateSolidBrush(m_rgb_hintergrund)) { ASSERT(1==2); return;}
	
	
	memset(&m_lf, 0, sizeof(LOGFONT));       // zero out structure
	m_lf.lfHeight = 13;                      // request a 12-pixel-height font
	m_lf.lfWeight = 300;
	strcpy_s(m_lf.lfFaceName, "Arial");        // request a face name "Arial"
	VERIFY(m_font.CreateFontIndirect(&m_lf));  // create the font
}

CViewTab::~CViewTab()
{
	delete m_pen_black;
	delete m_pen_white;
	delete m_pen_background;
	delete m_pen_gray;

	delete m_br_white;
	delete m_br_background;
}

// Zeichnen der Tabs
void CViewTab::Draw(CDC *pDC)
{
	if (!pDC) {return;}

	

	CRect wndrect, tabrect;
	CWnd *whdl=	pDC->GetWindow();
	if (whdl == NULL) return; // falls ungültig

	whdl->GetWindowRect(&wndrect);
	whdl->ScreenToClient(&wndrect);
	tabrect = CRect(wndrect.left, wndrect.bottom - m_Height, wndrect.right, wndrect.bottom);
	
		
	// Tab-Fläche ausfüllen
	pDC->FillSolidRect(tabrect, m_rgb_system);

	// Obere Trennlinie zeichnen
	pDC->MoveTo(tabrect.TopLeft());
	pDC->LineTo(tabrect.TopLeft() + CSize(tabrect.Width(), 0));

	
	CFont* def_font = pDC->SelectObject(&m_font);
	if (!def_font) {return;}
	
	//pDC->SelectObject(def_font);

	//font.DeleteObject();

	int i = 0;
	int count = 5;				// Abstand links

	CViewTabElem* pelem;
	for (POSITION pos = m_ElemList.GetHeadPosition(); pos != NULL; m_ElemList.GetNext(pos)) {
		pelem = (CViewTabElem*)m_ElemList.GetAt(pos);
		ASSERT(pelem);
		CRect r = pelem->Rect;
		pDC->DrawText(pelem->Name, r, DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_CALCRECT);
		int wi = r.Width() + 14;
		r.left = count;
		r.right = r.left + wi;
		r.top = tabrect.bottom - m_Height;
		r.bottom = tabrect.bottom;
		pelem->Rect = r;
		if (pelem->Status == VTE_ENABLED) {
			pDC->SetBkMode(TRANSPARENT);
			pDC->SetBkColor(m_rgb_hintergrund);
			if (!pDC->SelectObject(m_pen_black)) {return;}
			if (!pDC->SelectObject(m_br_background)) {return;}
			pDC->Rectangle(r);
			pDC->SetTextColor(m_rgb_black);

			pDC->Rectangle(r);
			pDC->DrawText(pelem->Name, r, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
		} else if (pelem->Status == VTE_DISABLED) {
			pDC->SetBkMode(TRANSPARENT);
			pDC->SetBkColor(m_rgb_hintergrund);
			if (!pDC->SelectObject(m_pen_gray)) {return;}
			if (!pDC->SelectObject(m_br_background)) {return;}
			pDC->Rectangle(r);
			pDC->SetTextColor(m_rgb_gray);

			pDC->Rectangle(r);
			pDC->DrawText(pelem->Name, r, DT_CENTER | DT_SINGLELINE | DT_VCENTER);

			if (!pDC->SelectObject(m_pen_black)) {return;}
			pDC->MoveTo(r.TopLeft());
			pDC->LineTo(r.TopLeft() + CSize(r.Width(), 0));
			if (!pDC->SelectObject(m_pen_gray)) {return;}
		} else if (pelem->Status == VTE_ACTIVE) {
			pDC->SetBkMode(TRANSPARENT);
			pDC->SetBkColor(m_rgb_white);
			if (!pDC->SelectObject(m_pen_black)) {return;}
			if (!pDC->SelectObject(m_br_white)) {return;}
			pDC->Rectangle(r);
			pDC->SetTextColor(m_rgb_black);		
			pDC->DrawText(pelem->Name, r, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
			
			if (!pDC->SelectObject(m_pen_white)) {return;}
			pDC->MoveTo(r.TopLeft());
			pDC->LineTo(r.TopLeft() + CSize(r.Width(), 0));
			if (!pDC->SelectObject(m_pen_black)) {return;}
		}

		// Untere Ecken "abrunden"
		//pDC->SelectObject(pen_black);
		if (!pDC->SelectObject(m_br_background)) {return;}

		// Linke Ecke
		CPoint ppoints[3];
		ppoints[0] = r.TopLeft() + CSize(0, r.Height());
		ppoints[1] = ppoints[0] - CSize(0, 3);
		ppoints[2] = ppoints[0] + CSize(3, 0);
		CRgn rgn;
		if (!rgn.CreatePolygonRgn(ppoints, 3, ALTERNATE)) {return;}
		pDC->FillRgn(&rgn, m_br_background);
		pDC->MoveTo(ppoints[1]);
		pDC->LineTo(ppoints[2]);
		
		// Rechte Ecke
		ppoints[0] = r.BottomRight();
		ppoints[1] = ppoints[0] - CSize(0, 3);
		ppoints[2] = ppoints[0] - CSize(3, 0);
		//rgn.Detach();
		rgn.DeleteObject();
		if (!rgn.CreatePolygonRgn(ppoints, 3, ALTERNATE)) {return;}
		pDC->FillRgn(&rgn, m_br_background);
		pDC->MoveTo(ppoints[1] - CSize(1,0));
		pDC->LineTo(ppoints[2] - CSize(1,0));
		rgn.DeleteObject();
		count += r.Width();

		i++;
	}
}

// Neuen Reiter anhängen
void CViewTab::AddElem(CString name,	// Text für den Reiter
					   CView* pView,	// Zugehöriger View
					   int index) {		// Zug. Index (wie in CMainFrame)
	CViewTabElem* newElem = new CViewTabElem;
	ASSERT(newElem);
	newElem->Name = name;
	newElem->pView = pView;

	int count = m_ElemList.GetCount();

	newElem->Rect = CRect(0,0,0,0);
	newElem->Index = index;
	m_ElemList.AddTail((CObject*) newElem);
}

// Reiter angeklickt?
int CViewTab::HitTest(CPoint p)
{
	int i = 1;

	CViewTabElem* pelem;
	for (POSITION pos = m_ElemList.GetHeadPosition(); pos != NULL; m_ElemList.GetNext(pos)) {
		pelem = (CViewTabElem*)m_ElemList.GetAt(pos);
		ASSERT(pelem);
		CRect r = pelem->Rect;
		BOOL status = r.PtInRect(p);
		if (status && pelem->Status != VTE_DISABLED) 
			return pelem->Index;
		i++;
	}

	return 0;
}

CViewTabElem* CViewTab::GetElem(CView *pView)
{
	CViewTabElem* pelem;
	for (POSITION pos = m_ElemList.GetHeadPosition(); pos != NULL; m_ElemList.GetNext(pos)) {
		pelem = (CViewTabElem*)m_ElemList.GetAt(pos);
		ASSERT(pelem);
		if (pelem->pView == pView) 
			return pelem;
	}

	return NULL;
}

// Umschalten der Views
void CViewTab::SwitchedTo(int index)
{
	CViewTabElem* pelem, *pcurelem = NULL;
	for (POSITION pos = m_ElemList.GetHeadPosition(); pos != NULL; m_ElemList.GetNext(pos)) {
		pelem = (CViewTabElem*)m_ElemList.GetAt(pos);
		ASSERT(pelem);
		if (pelem->Index == index) {
			pelem->Status = VTE_ACTIVE; 
			pcurelem = pelem;
		}
		else {
			if (pelem->Status == VTE_ACTIVE) pelem->Status = VTE_ENABLED;
		}
	}
	if (pcurelem)
		Draw(pcurelem->pView->GetDC());
}

// Setzen des Status eines Reiters:
// VTE_DISABLED 0
// VTE_ENABLED	1
// VTE_ACTIVE	2
void CViewTab::SetElemStatus(int index, int status)
{
	CViewTabElem* pelem, *pcurelem = NULL;
	for (POSITION pos = m_ElemList.GetHeadPosition(); pos != NULL; m_ElemList.GetNext(pos)) {
		pelem = (CViewTabElem*)m_ElemList.GetAt(pos);
		ASSERT(pelem);
		if (pelem->Index == index) {
			pelem->Status = status; 
		}
	}
}

void CViewTab::DelAllTabs()
{
	if (m_ElemList.IsEmpty()) return;
	CViewTabElem* pelem = (CViewTabElem*)m_ElemList.GetHead();
	
	while (pelem != NULL) {
		delete pelem;
		m_ElemList.RemoveHead();
		if (m_ElemList.IsEmpty()) return;
		pelem = (CViewTabElem*)m_ElemList.GetHead();
	}
}
