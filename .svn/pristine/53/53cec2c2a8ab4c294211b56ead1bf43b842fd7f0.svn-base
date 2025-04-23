// SeiteFormularSheet.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "catobj.h"
#include "SeiteSubSheet.h"
#include "IstoolDoc.h"
#include "PageDlgSub.h"
#include "Util.h"
#include "PageBDDDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSeiteFormularSheet

IMPLEMENT_DYNAMIC(CSeiteSubSheet, CPropertySheet)

CSeiteSubSheet::CSeiteSubSheet(CPage* p,  CWnd* pParentWnd, UINT iSelectPage)
	: CResizePropertySheet("Eigenschaften Seite", pParentWnd,iSelectPage)
{
	m_page1 = new CPageDlgSub(p,pISTOOLDOC); 
	m_page2 = new CPageBDDDlgSub(p,pISTOOLDOC);


	m_VorlagenVerz = pISTOOLDOC->m_shop.m_Catalog;
	m_page1->m_VorlagenVerz = m_VorlagenVerz;
	m_page2->m_VorlagenVerz = m_VorlagenVerz;
	AddPage(m_page1);
	AddPage(m_page2);
}


CSeiteSubSheet::~CSeiteSubSheet()
{
	delete m_page1;
	delete m_page2;
}


BEGIN_MESSAGE_MAP(CSeiteSubSheet, CResizePropertySheet)
	//{{AFX_MSG_MAP(CSeiteSubSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSeiteSubSheet 

int CSeiteSubSheet::DoModal() 
{
	int ret =  CResizePropertySheet::DoModal();
    if (ret == IDOK) {

	}
	return ret;
}

BOOL CSeiteSubSheet::OnInitDialog() 
{
	BOOL bResult = CResizePropertySheet::OnInitDialog();
	CUtil::WindowPosRestore(this, "pagedlg");
	return bResult;
}

void CSeiteSubSheet::SetSheet(int i) {

};




BOOL CSeiteSubSheet::DestroyWindow()
{
	CUtil::WindowPosStore(this, "pagedlg");
	return CResizePropertySheet::DestroyWindow();
}
