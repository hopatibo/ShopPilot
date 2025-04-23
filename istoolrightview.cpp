// IstoolRightView.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolRightView.h"
#include "HTMLEditor/crtview.h"
#include "ArtikelOptionenView.h"
#include "istooldoc.h"
#include "HTMLView.h"
#include "ViewTab.h"
#include "ViewTabElem.h"
#include "TabView.h"
#include "MainFrm.h"
#include "pilotini.h"
#include ".\istoolrightview.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIstoolRightView

IMPLEMENT_DYNCREATE(CIstoolRightView, CView)

CIstoolRightView::CIstoolRightView()
{
	
}

CIstoolRightView::~CIstoolRightView()
{
	GetDocument()->m_pRightView = NULL;
}


BEGIN_MESSAGE_MAP(CIstoolRightView, CView)
	//{{AFX_MSG_MAP(CIstoolRightView)
		ON_WM_CREATE()
		ON_WM_SIZE()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Zeichnung CIstoolRightView 

void CIstoolRightView::OnDraw(CDC* pDC)
{
	if (!pDC) {
		pDC = this->GetDC();
	}
	// Tabs neu zeichnen
	pMFRAME->m_rViewTab.Draw(pDC);
}

/////////////////////////////////////////////////////////////////////////////
// Diagnose CIstoolRightView

#ifdef _DEBUG
void CIstoolRightView::AssertValid() const
{
	CView::AssertValid();
}

void CIstoolRightView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

CIstoolDoc* CIstoolRightView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CIstoolDoc)));
	return (CIstoolDoc*)m_pDocument;
}

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CIstoolRightView 

int CIstoolRightView::OnCreate(LPCREATESTRUCT lpCreateStruct) {
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	GetDocument()->m_pRightView = this;
	// TODO: Add your specialized creation code here
	m_wndSplitter.CreateStatic(this, 2, 1);

	CCreateContext *pContext = (CCreateContext*) lpCreateStruct->lpCreateParams;

	int y1 = atoi(Cpilotini::GetSPilotProfileString("windowpos","artikel_htmledit_y1"));
	int y2 = atoi(Cpilotini::GetSPilotProfileString("windowpos","artikel_htmledit_y2"));
	int x  = atoi(Cpilotini::GetSPilotProfileString("windowpos","htmlx"));
	
	m_wndSplitter.CreateView(0,0 ,RUNTIME_CLASS(CArtikelOptionenView), CSize(x, y1), pContext);
	m_wndSplitter.CreateView(1,0 ,RUNTIME_CLASS(CCEditView), CSize(x, 0), pContext);

	m_pEditView = (CCEditView*) m_wndSplitter.GetPane(1,0);
	m_pArtikelView = (CArtikelOptionenView*) m_wndSplitter.GetPane(0,0);
	
	m_wndSplitter.SetActivePane(0, 0, NULL);
	return 0;
}

void CIstoolRightView::OnSize(UINT nType, int cx, int cy) {
	CView::OnSize(nType, cx, cy);
	
	// Fläche verkleinern um Tabs zeichnen zu können	16
	m_wndSplitter.MoveWindow(-2,-2,cx+4,cy-CVT_HEIGHT + 1);
	m_wndSplitter.RecalcLayout();
}


void CIstoolRightView::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// In Tab geklickt?
	
	int i = pMFRAME->m_rViewTab.HitTest(point);
	//done TODO: switchviews
	CView::OnLButtonUp(nFlags, point);
	//SetFocus();
	if (i != 0) pMFRAME->SwitchViews(i);
}

void CIstoolRightView::OnInitialUpdate() 
{
	CView::OnInitialUpdate();
}

void CIstoolRightView::Redraw()
{
	OnDraw(NULL);
}

void CIstoolRightView::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Fügen Sie hier Ihren Meldungsbehandlungscode ein, und/oder benutzen Sie den Standard.

	CView::OnMouseMove(nFlags, point);
}
