// IstoolAuftrSView.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolAuftrListView.h"
#include "IstoolAuftrSView.h"
#include "OrderItemInfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIstoolAuftrSView

IMPLEMENT_DYNCREATE(CIstoolAuftrSView, CIstoolAuftrListView)

CIstoolAuftrSView::CIstoolAuftrSView()
{
}

CIstoolAuftrSView::~CIstoolAuftrSView()
{
}


BEGIN_MESSAGE_MAP(CIstoolAuftrSView, CIstoolAuftrListView)
	//{{AFX_MSG_MAP(CIstoolAuftrSView)
	ON_WM_CREATE()
	ON_WM_SIZE()
/*	ON_COMMAND(ID_FILE_PRINT, OnFilePrint)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT, OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, OnFilePrintPreview)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW, OnUpdateFilePrintPreview)
*/	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Zeichnung CIstoolAuftrSView 

void CIstoolAuftrSView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// ZU ERLEDIGEN: Code zum Zeichnen hier einfügen
}

/////////////////////////////////////////////////////////////////////////////
// Diagnose CIstoolAuftrSView

#ifdef _DEBUG
void CIstoolAuftrSView::AssertValid() const
{
	CView::AssertValid();
}

void CIstoolAuftrSView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CIstoolAuftrSView 

int CIstoolAuftrSView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CIstoolAuftrListView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// TODO: Add your specialized creation code here
	/*m_wndSplitter.CreateStatic(this, 1, 1);

	CCreateContext *pContext = (CCreateContext*) lpCreateStruct->lpCreateParams;

	int y1 = atoi(AfxGetApp()->GetProfileString("windowpos","auftrsplitv_y1"));
	int y2 = atoi(AfxGetApp()->GetProfileString("windowpos","auftrsplitv_y2"));
	
	m_wndSplitter.CreateView(0,0,RUNTIME_CLASS(CIstoolAuftrListView), CSize(y1,0), pContext);
	//m_wndSplitter.CreateView(1,0,RUNTIME_CLASS(COrderItemInfo), CSize(y2,0), pContext);
	
	m_pIstoolAuftrListView = (CIstoolAuftrListView*) m_wndSplitter.GetPane(0,0);
	//m_pOrderItemInfo = (COrderItemInfo*) m_wndSplitter.GetPane(1,0);
	//m_pOrderItemInfo->SetDocument(m_pIstoolAuftrListView->m_pdoc);
	//m_pIstoolAuftrListView->m_pOrderItemInfo = m_pOrderItemInfo;
*/
	return 0;
}


void CIstoolAuftrSView::OnSize(UINT nType, int cx, int cy) 
{
	CIstoolAuftrListView::OnSize(nType, cx, cy);
	// TODO: Add your message handler code here
	/*m_wndSplitter.MoveWindow(-2,-2,cx+4,cy+4);

	int y1 = atoi(AfxGetApp()->GetProfileString("windowpos","auftrsplitv_y1"));	
	m_wndSplitter.SetRowInfo(0, y1, 20);

	int y2 = atoi(AfxGetApp()->GetProfileString("windowpos","auftrsplitv_y2"));	
	m_wndSplitter.SetRowInfo(1, y2, 20);
	m_wndSplitter.RecalcLayout();*/

}

void CIstoolAuftrSView::OnPrint(CDC* pDC, CPrintInfo* pInfo) 
{
	// TODO: Speziellen Code hier einfügen und/oder Basisklasse aufrufen
	
	CIstoolAuftrListView::OnPrint(pDC, pInfo);
}
/*
void CIstoolAuftrSView::OnFilePrint() 
{
	m_pOrderItemInfo->ExFilePrint();
}

void CIstoolAuftrSView::OnUpdateFilePrint(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));			
}

void CIstoolAuftrSView::OnFilePrintPreview() 
{
	m_pOrderItemInfo->ExFilePrintPreview();
}

void CIstoolAuftrSView::OnUpdateFilePrintPreview(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));	
}
*/