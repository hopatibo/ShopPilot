// CartProp.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "CartProp.h"
#include "CartLayoutPg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCartProp

IMPLEMENT_DYNAMIC(CCartProp, CPropertySheet)

CCartProp::CCartProp(CFrame *f,CShop *s, UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
		myf =f;

		m_pPage1  = NULL;
		m_pPage2  = NULL;
		m_pPage1b = NULL;
		m_pPage2b = NULL;
		m_pPage3b = NULL;

		
		if (f->type == CFrame::FT_CART) {
			m_pPage1 = new CCartLayoutPg(f);
			AddPage(m_pPage1);

			m_pPage2 = new CCartShowWkPg(f);
			AddPage(m_pPage2);
		} else {
			m_pPage1b = new CNaviLayoutPg(f);
			AddPage(m_pPage1b);

			m_pPage2b = new CNaviJSMenu(f);
			AddPage(m_pPage2b);

			m_pPage3b = new CNavJSMExt(f);
			AddPage(m_pPage3b);
		}
}

CCartProp::CCartProp(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
}

CCartProp::~CCartProp()
{
	if (m_pPage1) delete m_pPage1;
	if (m_pPage2) delete m_pPage2;
	if (m_pPage1b) delete m_pPage1b;
	if (m_pPage2b) delete m_pPage2b;
	if (m_pPage3b) delete m_pPage3b;
}


BEGIN_MESSAGE_MAP(CCartProp, CPropertySheet)
	//{{AFX_MSG_MAP(CCartProp)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CCartProp 

BOOL CCartProp::OnInitDialog() 
{
	BOOL bResult = CPropertySheet::OnInitDialog();

	if (myf->type == CFrame::FT_CART) {
		m_pPage1->m_VorlagenVerz = m_VorlagenVerz;
		m_pPage2->m_VorlagenVerz = m_VorlagenVerz;
		SetTitle("Einstellung Warenkorb");
	}
	if (myf->type == CFrame::FT_NAVI) {
		m_pPage1b->m_VorlagenVerz = m_VorlagenVerz;
		m_pPage2b->m_VorlagenVerz = m_VorlagenVerz;
		m_pPage3b->m_VorlagenVerz = m_VorlagenVerz;
		SetTitle("Einstellung Navigations Frame");
	}
			
	return bResult;
}

int CCartProp::DoModal() 
{
	int ret =  CPropertySheet::DoModal();
    if (ret == IDOK) {
	
	// nichts

	}
	return ret;
}
