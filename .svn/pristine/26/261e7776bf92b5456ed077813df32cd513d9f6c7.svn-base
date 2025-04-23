// SearchProp.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "SearchProp.h"
#include "SearchLayoutPg.h"
#include "SearchSortPg.h"
#include "SearchASNPg.h"
#include "SearchToleranzPg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSearchProp

IMPLEMENT_DYNAMIC(CSearchProp, CPropertySheet)

CSearchProp::CSearchProp(CFrame *f,CShop *s, UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
		myf =f;
		m_pShop = s;
		m_pPage1 = new CSearchLayoutPg(f, s);
		m_pPage2 = new CSearchOptionPg(f);
		m_pPage3 = new CSearchSortPg(s);
		m_pPageASN = new CSearchASNPg(f, s);
		m_pPageTol = new CSearchToleranzPg(f, s);
		m_pPage2->m_itemid   = myf->m_itemid;
		m_pPage2->m_descr    = myf->m_descr;
		m_pPage2->m_zusatz   = myf->m_zusatz;
		m_pPage2->m_ergaenz1 = myf->m_ergaenz1;
		m_pPage2->m_ergaenz2 = myf->m_ergaenz2;
		m_pPage2->m_detail   = myf->m_detail;
		m_pPage2->m_ergaenz3 = myf->m_ergaenz3;
		m_pPage2->m_ergaenz4 = myf->m_ergaenz4;
//		if (m_pPage2->m_itemid || m_pPage2->m_descr);
//		else m_pPage2->m_descr = TRUE;
		AddPage(m_pPage1);
		AddPage(m_pPage2);
		AddPage(m_pPage3);
		AddPage(m_pPageASN);
		AddPage(m_pPageTol);
}

CSearchProp::CSearchProp(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
}

CSearchProp::~CSearchProp()
{
	delete m_pPage1;
	delete m_pPage2;
	delete m_pPage3;
	delete m_pPageASN;
	delete m_pPageTol;
}


BEGIN_MESSAGE_MAP(CSearchProp, CPropertySheet)
	//{{AFX_MSG_MAP(CSearchProp)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSearchProp 

BOOL CSearchProp::OnInitDialog() 
{
	BOOL bResult = CPropertySheet::OnInitDialog();
	m_pPage1->m_VorlagenVerz = m_VorlagenVerz;
	m_pPageASN->m_VorlagenVerz = m_VorlagenVerz;

	SetTitle("Einstellung Suchen");
	return bResult;
}

int CSearchProp::DoModal() 
{
	int ret =  CPropertySheet::DoModal();
    if (ret == IDOK) {
	 myf->m_itemid   = m_pPage2->m_itemid;
	 myf->m_descr    = m_pPage2->m_descr;
	 myf->m_zusatz   = m_pPage2->m_zusatz;
	 myf->m_ergaenz1 = m_pPage2->m_ergaenz1;  
	 myf->m_ergaenz2 = m_pPage2->m_ergaenz2;
	 myf->m_detail   = m_pPage2->m_detail;
	 myf->m_ergaenz3 = m_pPage2->m_ergaenz3;  
	 myf->m_ergaenz4 = m_pPage2->m_ergaenz4;
	}
	return ret;
}
