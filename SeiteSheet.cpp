// SeiteFormularSheet.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "catobj.h"
#include "SeiteSheet.h"
#include "IstoolDoc.h"
#include "PageDlg.h"
#include "Util.h"
#include "PageBDDDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSeiteFormularSheet

IMPLEMENT_DYNAMIC(CSeiteSheet, CPropertySheet)

CSeiteSheet::CSeiteSheet(CPage* p,  CWnd* pParentWnd, UINT iSelectPage)
	: CResizePropertySheet("Eigenschaften Seite", pParentWnd,iSelectPage)
{
	m_page1 = new CPageDlg(p,pISTOOLDOC); 
	m_page2 = new CPageBDDDlg(p,pISTOOLDOC);


	m_VorlagenVerz = pISTOOLDOC->m_shop.m_Catalog;
	m_page1->m_VorlagenVerz = m_VorlagenVerz;
	m_page2->m_VorlagenVerz = m_VorlagenVerz;
	AddPage(m_page1);
	AddPage(m_page2);
}


CSeiteSheet::~CSeiteSheet()
{
	delete m_page1;
	delete m_page2;
}


BEGIN_MESSAGE_MAP(CSeiteSheet, CResizePropertySheet)
	//{{AFX_MSG_MAP(CSeiteSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSeiteSheet 

int CSeiteSheet::DoModal() 
{
	int ret =  CResizePropertySheet::DoModal();
    if (ret == IDOK) {

	}
	return ret;
}

BOOL CSeiteSheet::OnInitDialog() 
{
	BOOL bResult = CResizePropertySheet::OnInitDialog();
	CUtil::WindowPosRestore(this, "pagedlg");
	return bResult;
}

void CSeiteSheet::SetSheet(int i) {

};




BOOL CSeiteSheet::DestroyWindow()
{
	CUtil::WindowPosStore(this, "pagedlg");
	return CResizePropertySheet::DestroyWindow();
}
