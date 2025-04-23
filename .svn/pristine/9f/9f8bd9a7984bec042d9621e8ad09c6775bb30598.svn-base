// IstoolMidFrame.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolMidFrame.h"
#include "IstoolAuftrSView.h"
#include "IstoolKundenSView.h"
#include "IstoolMView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIstoolMidFrame

IMPLEMENT_DYNCREATE(CIstoolMidFrame, CFrameWnd)

CIstoolMidFrame::~CIstoolMidFrame()
{
}


BEGIN_MESSAGE_MAP(CIstoolMidFrame, CFrameWnd)
	//{{AFX_MSG_MAP(CIstoolMidFrame)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CIstoolMidFrame 

BOOL CIstoolMidFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class

	m_pMView = new CIstoolMView;
	((CView*) m_pMView)->Create(NULL, NULL, 0L, CFrameWnd::rectDefault, this, VIEW_MVIEW, pContext);
	SetActiveView(m_pMView);
	m_pMView->ShowWindow(SW_SHOW);
	m_pMView->SetDlgCtrlID(AFX_IDW_PANE_FIRST);
	m_nCurrentViewID = VIEW_MVIEW;

	m_pAuftrListView = new CIstoolAuftrListView;
	m_pAuftrListView->Create(NULL, NULL, 0L, CFrameWnd::rectDefault, this, VIEW_AUFTRS, pContext);
	m_pAuftrListView->ShowWindow(SW_HIDE);
	m_pAuftrListView->SetDlgCtrlID(VIEW_AUFTRS);
	
	m_pKundenSView = new CIstoolKundenSView;
	m_pKundenSView->Create(NULL, NULL, 0L, CFrameWnd::rectDefault, this, VIEW_KUNDENS, pContext);
	m_pKundenSView->ShowWindow(SW_HIDE);
	m_pKundenSView->SetDlgCtrlID(VIEW_KUNDENS);

	RecalcLayout();
	
	return TRUE;
}

void CIstoolMidFrame::SwitchToView(UINT nView)
{
	CView* pNewActiveView = NULL;
	CView* pOldActiveView = NULL;

	switch (nView)
	{
	case	VIEW_AUFTRS:
				pNewActiveView = (CView*) m_pAuftrListView;
				break;

	case	VIEW_MVIEW:
				pNewActiveView = (CView*) m_pMView;
				break;
	}

	if (pNewActiveView)
	{
		// don't switch when views are the same
		switch(m_nCurrentViewID) 
		{ 
			case VIEW_AUFTRS: 
			pOldActiveView = (CView*) m_pAuftrListView; 
			break; 
			case VIEW_MVIEW: 
			pOldActiveView = (CView*) m_pMView; 
			break; 
		} 

		if (pOldActiveView == pNewActiveView) return;

		ASSERT(pOldActiveView);
		ASSERT(pNewActiveView);


		pOldActiveView->ShowWindow(SW_HIDE);
		pOldActiveView->SetDlgCtrlID(m_nCurrentViewID);

		SetActiveView(pNewActiveView);

		pNewActiveView->ShowWindow(SW_SHOW);
		pNewActiveView->SetDlgCtrlID(AFX_IDW_PANE_FIRST);
		m_nCurrentViewID = nView;

		RecalcLayout();
	}
}

// UPDTAE_UI an aktiven View weiterleiten
BOOL CIstoolMidFrame::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) 
{
	return GetActiveView()->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}
