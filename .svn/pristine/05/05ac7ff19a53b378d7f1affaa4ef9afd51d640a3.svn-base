// SonderSeite5Prop.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "SonderSeite5Prop.h"
#include "SonderSeite5LayoutPg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSonderSeite5Prop

IMPLEMENT_DYNAMIC(CSonderSeite5Prop, CPropertySheet)

CSonderSeite5Prop::CSonderSeite5Prop(CPage *f,CShop *s, UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
		myp =f;
		m_pPage1 = new CSonderSeite5LayoutPg(f);
		AddPage(m_pPage1);
}

CSonderSeite5Prop::CSonderSeite5Prop(CPage *f, CShop *s, LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
		myp =f;
		m_pPage1 = new CSonderSeite5LayoutPg(f);
		AddPage(m_pPage1);
}

CSonderSeite5Prop::~CSonderSeite5Prop()
{
}

BEGIN_MESSAGE_MAP(CSonderSeite5Prop, CPropertySheet)
	//{{AFX_MSG_MAP(CSonderSeite5Prop)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSonderSeite5Prop 

BOOL CSonderSeite5Prop::OnInitDialog() 
{
	BOOL bResult = CPropertySheet::OnInitDialog();
	m_pPage1->m_VorlagenVerz = m_VorlagenVerz;
	SetTitle((CString) "Einstellung " + myp->GetTitel());
	return bResult;
}

int CSonderSeite5Prop::DoModal() 
{
	int ret =  CPropertySheet::DoModal();
    if (ret == IDOK) {
	}
	return ret;
}

/////////////////////////////////////////////////////////////////////////////
// CSonderSeite4Prop

IMPLEMENT_DYNAMIC(CSonderSeite4Prop, CPropertySheet)

CSonderSeite4Prop::CSonderSeite4Prop(CPage *f,CShop *s, UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
		myp =f;
		m_pPage1 = new CSonderSeite4LayoutPg(f);
		AddPage(m_pPage1);
}

CSonderSeite4Prop::CSonderSeite4Prop(CPage *f, CShop *s, LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
		myp =f;
		m_pPage1 = new CSonderSeite4LayoutPg(f);
		AddPage(m_pPage1);
}

CSonderSeite4Prop::~CSonderSeite4Prop()
{
}

BEGIN_MESSAGE_MAP(CSonderSeite4Prop, CPropertySheet)
	//{{AFX_MSG_MAP(CSonderSeite4Prop)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSonderSeite4Prop 

BOOL CSonderSeite4Prop::OnInitDialog() 
{
	BOOL bResult = CPropertySheet::OnInitDialog();
	m_pPage1->m_VorlagenVerz = m_VorlagenVerz;
	SetTitle((CString) "Einstellung " + myp->GetTitel());
	return bResult;
}

int CSonderSeite4Prop::DoModal() 
{
	int ret =  CPropertySheet::DoModal();
    if (ret == IDOK) {
	}
	return ret;
}

