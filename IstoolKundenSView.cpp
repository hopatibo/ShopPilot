// IstoolAuftrSView.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolAuftrListView_Kunde.h"
#include "IstoolKundenListView.h"
#include "IstoolAuftrSView.h"
#include "IstoolKundenSView.h"
#include "OrderItemInfo.h"
#include "pilotini.h"
#include ".\istoolkundensview.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIstoolKundenSView

IMPLEMENT_DYNCREATE(CIstoolKundenSView, CView)

CIstoolKundenSView::CIstoolKundenSView()
{
}

CIstoolKundenSView::~CIstoolKundenSView()
{
}


BEGIN_MESSAGE_MAP(CIstoolKundenSView, CView)
	//{{AFX_MSG_MAP(CIstoolKundenSView)
	ON_WM_CREATE()
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Zeichnung CIstoolKundenSView 

void CIstoolKundenSView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// ZU ERLEDIGEN: Code zum Zeichnen hier einfügen
}

/////////////////////////////////////////////////////////////////////////////
// Diagnose CIstoolKundenSView

#ifdef _DEBUG
void CIstoolKundenSView::AssertValid() const
{
	CView::AssertValid();
}

void CIstoolKundenSView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CIstoolKundenSView 

int CIstoolKundenSView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// TODO: Add your specialized creation code here
	m_wndSplitter.CreateStatic(this, 2, 1);

	CCreateContext *pContext = (CCreateContext*) lpCreateStruct->lpCreateParams;

	int y1 = atoi(Cpilotini::GetSPilotProfileString("windowpos","kundensplitv_y1"));
	int y2 = atoi(Cpilotini::GetSPilotProfileString("windowpos","kundensplitv_y2"));
	int y3 = atoi(Cpilotini::GetSPilotProfileString("windowpos","kundensplitv_y3"));
	
	m_wndSplitter.CreateView(0,0,RUNTIME_CLASS(CIstoolKundenListView), CSize(y1,0), pContext);
	m_wndSplitter.CreateView(1,0,RUNTIME_CLASS(CIstoolAuftrListView_Kunde), CSize(y2,0), pContext);
	//m_wndSplitter.CreateView(2,0,RUNTIME_CLASS(COrderItemInfo), CSize(y3,0), pContext);
	
	m_pIstoolKundenListView = (CIstoolKundenListView*) m_wndSplitter.GetPane(0,0);
	m_pIstoolKundenAuftrListView = (CIstoolAuftrListView_Kunde*) m_wndSplitter.GetPane(1,0);
	m_pIstoolKundenAuftrListView->isinkundenview = TRUE;
	//m_pOrderItemInfo = (COrderItemInfo*) m_wndSplitter.GetPane(2,0);
	//m_pIstoolKundenAuftrListView->m_pOrderItemInfo = m_pOrderItemInfo;
	m_pIstoolKundenListView->m_pKundenAuftrListView = m_pIstoolKundenAuftrListView;

	return 0;
}


void CIstoolKundenSView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	// TODO: Add your message handler code here
	m_wndSplitter.MoveWindow(-2,-2,cx+4,cy+4);

	int y1 = atoi(Cpilotini::GetSPilotProfileString("windowpos","kundensplitv_y1"));	
	m_wndSplitter.SetRowInfo(0, y1, 20);

	int y2 = atoi(Cpilotini::GetSPilotProfileString("windowpos","kundensplitv_y2"));	
	m_wndSplitter.SetRowInfo(1, y2, 20);

	/*int y3 = atoi(AfxGetApp()->GetProfileString("windowpos","auftrsplitv_y2"));	
	m_wndSplitter.SetRowInfo(2, y3, 20);*/
	m_wndSplitter.RecalcLayout();

}

void CIstoolKundenSView::OnPrint(CDC* pDC, CPrintInfo* pInfo) 
{
	// TODO: Speziellen Code hier einfügen und/oder Basisklasse aufrufen
	
	CView::OnPrint(pDC, pInfo);
}

void CIstoolKundenSView::OnUpdate(CView* /*pSender*/, LPARAM /*lHint*/, CObject* /*pHint*/)
{
  // Update hier nicht weitergeben
}
