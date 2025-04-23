// MessageProp.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "MessageProp.h"
#include "MessageLayoutPg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMessageProp

IMPLEMENT_DYNAMIC(CMessageProp, CPropertySheet)

CMessageProp::CMessageProp(CFrame *f,CShop *s, UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
		myf =f;
		m_pPage1 = new CMessageLayoutPg(f);
		m_pPage2 = new CMessageOptionPg(f);
		m_pPage2->m_itemid   = myf->m_itemid;
		m_pPage2->m_descr    = myf->m_descr;
		m_pPage2->m_zusatz   = myf->m_zusatz;
		m_pPage2->m_ergaenz1 = myf->m_ergaenz1;
		m_pPage2->m_ergaenz2 = myf->m_ergaenz2;
		m_pPage2->m_detail   = myf->m_detail;
		AddPage(m_pPage1);
//		AddPage(m_pPage2);
}

CMessageProp::CMessageProp(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
}

CMessageProp::~CMessageProp()
{
	delete m_pPage1;
	delete m_pPage2;
}


BEGIN_MESSAGE_MAP(CMessageProp, CPropertySheet)
	//{{AFX_MSG_MAP(CMessageProp)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CMessageProp 

BOOL CMessageProp::OnInitDialog() 
{
	BOOL bResult = CPropertySheet::OnInitDialog();
	m_pPage1->m_VorlagenVerz = m_VorlagenVerz;
	SetTitle("Einstellung Meldungen");
	return bResult;
}

int CMessageProp::DoModal() 
{

	int ret =  CPropertySheet::DoModal();
    if (ret == IDOK) {
	 myf->m_itemid   = m_pPage2->m_itemid;
	 myf->m_descr    = m_pPage2->m_descr;
	 myf->m_zusatz   = m_pPage2->m_zusatz;
	 myf->m_ergaenz1 = m_pPage2->m_ergaenz1;  
	 myf->m_ergaenz2 = m_pPage2->m_ergaenz2;
	 myf->m_detail   = m_pPage2->m_detail;
	}
	return ret;
}
