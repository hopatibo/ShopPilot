// OptionSheet.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "resource.h"
#include "OptionSheet.h"
#include "CatObj.h"
#include "vpelistctrl.h"
#include "IStoolDoc.h"


#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COptionSheet

IMPLEMENT_DYNAMIC(COptionSheet, CPropertySheet)

COptionSheet::COptionSheet(CIstoolDoc *d, CWnd* pWndParent)
	 : CPropertySheet(IDS_PROPSHT_CAPTION1, pWndParent)
{
	AddPage(&m_Page1);
	AddPage(&m_Page2);
	AddPage(&m_Page3);
	AddPage(&m_Page4);
	AddPage(&m_Page5);
}

COptionSheet::~COptionSheet()
{
}


BEGIN_MESSAGE_MAP(COptionSheet, CPropertySheet)
	//{{AFX_MSG_MAP(COptionSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein oder entfernt sie.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// COptionSheet -Behandlungsroutinen



int COptionSheet::DoModal() 
{
	int ret =  CPropertySheet::DoModal();
    if (ret == IDOK) {
		
	}
	return ret;
}

BOOL COptionSheet::OnInitDialog() 
{
	
	BOOL bResult = CPropertySheet::OnInitDialog();
	SetTitle("Optionen");
  	return bResult;
}
