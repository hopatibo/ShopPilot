// OrderParaPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderUstPg.h"
#include "Shop.h"
#include "Util.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite OrderUst 

IMPLEMENT_DYNCREATE(COrderUstPg, CPropertyPage)

COrderUstPg::COrderUstPg(CShop *s) : CPropertyPage(COrderUstPg::IDD)
{
	mys = s;
	m_ustsatz       = mys->m_UstSatz  ;
	m_ustsatz2      = mys->m_UstSatz2  ;
	m_ustsatz3      = mys->m_UstSatz3  ;
	m_ustsatz4      = mys->m_UstSatz4  ;
	m_ustsatz5      = mys->m_UstSatz5  ;
	m_ustsatz6      = mys->m_UstSatz6  ;
	m_neueustdate   = atoi(mys->m_neueustdate);
	m_usttext      = mys->m_UstText  ;
}

COrderUstPg::~COrderUstPg()
{
}

void COrderUstPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COrderUstPg)
	DDX_Text(pDX, IDC_USTSATZ, m_ustsatz);
	DDV_MinMaxFloat(pDX, m_ustsatz, 0.f, 100.f);
	DDX_Text(pDX, IDC_USTTEXT, m_usttext);
	DDX_Text(pDX, IDC_USTSATZ2, m_ustsatz2);
	DDV_MinMaxFloat(pDX, m_ustsatz2, 0.f, 100.f);
	DDX_Text(pDX, IDC_USTSATZ3, m_ustsatz3);
	DDV_MinMaxFloat(pDX, m_ustsatz3, 0.f, 100.f);
	DDX_Text(pDX, IDC_USTSATZ4, m_ustsatz4);
	DDV_MinMaxFloat(pDX, m_ustsatz4, 0.f, 100.f);
	DDX_Text(pDX, IDC_USTSATZ5, m_ustsatz5);
	DDV_MinMaxFloat(pDX, m_ustsatz5, 0.f, 100.f);
	DDX_Text(pDX, IDC_USTSATZ6, m_ustsatz6);
	DDV_MinMaxFloat(pDX, m_ustsatz6, 0.f, 100.f);
	DDX_DateTimeCtrl(pDX, IDC_DATETIMEPICKER1, m_neueustdate);	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COrderUstPg, CPropertyPage)
	//{{AFX_MSG_MAP(COrderUstPg)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten OrderUst 

void COrderUstPg::OnOK() 
{
	UpdateData();
	mys->m_UstSatz   = m_ustsatz;
	mys->m_UstSatz2  = m_ustsatz2;
	mys->m_UstSatz3  = m_ustsatz3;
	mys->m_UstSatz4  = m_ustsatz4;
	mys->m_UstSatz5  = m_ustsatz5;
	mys->m_UstSatz6  = m_ustsatz6;

	/* Zeit Korrektur auf 00:00 */
	int nYear = m_neueustdate.GetYear();
	int nMonth = m_neueustdate.GetMonth();
	int nDay = m_neueustdate.GetDay();
    m_neueustdate = CTime(nYear, nMonth, nDay, 1, 0, 1);
	mys->m_neueustdate = CUtil::d2s(m_neueustdate);

	mys->m_UstText   = m_usttext;
	CPropertyPage::OnOK();
}
