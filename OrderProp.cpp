// OrderProp.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "OrderProp.h"
#include "OrderMailPg.h"
#include "OrderStaffel.h"
#include "OrderUstPg.h"
#include "OrderZahlungskPg.h"
#include "OrderLieferzonePg.h"
#include "IstoolDoc.h"
#include ".\orderprop.h"
#include "util.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COrderProp

IMPLEMENT_DYNAMIC(COrderProp, CPropertySheet)

COrderProp::COrderProp(CFrame *f,CIstoolDoc *d, UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CResizePropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
		myf =f;
		mydoc =d; 
		m_pPage1 = new COrderMailPg(f,&(d->m_shop));
		AddPage(m_pPage1);
		m_pPage4 = new COrderUstPg(&(d->m_shop));
		AddPage(m_pPage4);
		m_pPage5 = new COrderStaffel(&(d->m_shop));
		AddPage(m_pPage5);
		m_pPage7= new COrderZahlungskPg(d);
		AddPage(m_pPage7);
		m_pPage8= new COrderLieferzonePg(d);
		AddPage(m_pPage8);
}

COrderProp::COrderProp(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CResizePropertySheet(pszCaption, pParentWnd, iSelectPage)
{
}

COrderProp::~COrderProp()
{
	delete m_pPage1;
	delete m_pPage4;
	delete m_pPage5;
	delete m_pPage7;
	delete m_pPage8;
}


BEGIN_MESSAGE_MAP(COrderProp, CResizePropertySheet)
	//{{AFX_MSG_MAP(COrderProp)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
	ON_WM_SIZE()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COrderProp 

BOOL COrderProp::OnInitDialog() 
{
	BOOL bResult = CResizePropertySheet::OnInitDialog();
	if (myf->type == CFrame::FT_ORDER) {
		SetTitle("Einstellung Bestellformular");
	}

	CUtil::WindowPosRestore(this, "COrderProp");

	return bResult;
}

int COrderProp::DoModal() 
{
	int ret =  CResizePropertySheet::DoModal();
    if (ret == IDOK) {
	}

	return ret;
}

void COrderProp::OnDestroy()
{
	CUtil::WindowPosStore(this, "COrderProp");
	CResizePropertySheet::OnDestroy();
}
