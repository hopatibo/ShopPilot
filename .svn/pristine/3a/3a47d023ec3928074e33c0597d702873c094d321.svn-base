// EinstSheet.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "resource.h"
#include "EinstSheet.h"
#include "CatObj.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEinstSheet

IMPLEMENT_DYNAMIC(CEinstSheet, CPropertySheet)

CEinstSheet::CEinstSheet(CIstoolDoc *d, CWnd* pWndParent)
	 : CPropertySheet(IDS_PROPSHT_CAPTION1, pWndParent)
{
	m_pdoc=d;
	AddPage(&m_PgSonst);
	AddPage(&m_PgAnwend);
}

CEinstSheet::~CEinstSheet()
{
}


BEGIN_MESSAGE_MAP(CEinstSheet, CPropertySheet)
	//{{AFX_MSG_MAP(CEinstSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein oder entfernt sie.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CEinstSheet -Behandlungsroutinen



int CEinstSheet::DoModal() 
{
	SetTitle("ShopPilot Einstellungen");
	int ret =  CPropertySheet::DoModal();
    if (ret == IDOK) {


	}
	return ret;
}

BOOL CEinstSheet::OnInitDialog() 
{
	BOOL bResult = CPropertySheet::OnInitDialog();
	return bResult;
}
