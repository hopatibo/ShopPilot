// TabViewMS.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "TabViewMS.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabViewMS

IMPLEMENT_DYNCREATE(CTabViewMS, CView)

CTabViewMS::CTabViewMS(CWnd* pParent)
{
	m_tabHeight = 30;
	ASSERT(pParent != NULL);
	m_pParent = pParent;
}

CTabViewMS::~CTabViewMS()
{
}


BEGIN_MESSAGE_MAP(CTabViewMS, CView)
	//{{AFX_MSG_MAP(CTabViewMS)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Zeichnung CTabViewMS 

void CTabViewMS::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();

	CRect TabRect, thisRect;
	m_pParent->GetWindowRect(&thisRect);	
	
	TabRect = CRect(thisRect.left, thisRect.bottom-m_tabHeight, thisRect.right, thisRect.bottom);
	m_pParent->ScreenToClient(TabRect);
	m_pParent->GetDC()->FillSolidRect(TabRect, RGB(100,100,100));
}

/////////////////////////////////////////////////////////////////////////////
// Diagnose CTabViewMS

#ifdef _DEBUG
void CTabViewMS::AssertValid() const
{
	CView::AssertValid();
}

void CTabViewMS::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CTabViewMS 

void CTabViewMS::Zeichne(CDC *pDC)
{
	OnDraw(pDC);
}
