// LoginProp.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "LoginProp.h"
#include "LoginLayoutPg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLoginProp

IMPLEMENT_DYNAMIC(CLoginProp, CPropertySheet)

CLoginProp::CLoginProp(CPage *f,CShop *s, UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
		myp =f;
		m_pPage1 = new CLoginLayoutPg(f);
		AddPage(m_pPage1);
}

CLoginProp::CLoginProp(CPage *f, CShop *s, LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
		myp =f;
		m_pPage1 = new CLoginLayoutPg(f);
		AddPage(m_pPage1);
}

CLoginProp::~CLoginProp()
{
}

BEGIN_MESSAGE_MAP(CLoginProp, CPropertySheet)
	//{{AFX_MSG_MAP(CLoginProp)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CLoginProp 

BOOL CLoginProp::OnInitDialog() 
{
	BOOL bResult = CPropertySheet::OnInitDialog();
	m_pPage1->m_VorlagenVerz = m_VorlagenVerz;
	SetTitle((CString) "Einstellung " + myp->GetTitel());
	return bResult;
}

int CLoginProp::DoModal() 
{
	int ret =  CPropertySheet::DoModal();
    if (ret == IDOK) {
	}
	return ret;
}
