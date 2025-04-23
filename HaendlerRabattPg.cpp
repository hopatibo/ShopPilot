// HaendlerParaPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "HaendlerRabattPg.h"
#include "haendlerprop.h"
#include "Shop.h"
#include ".\haendlerrabattpg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite HaendlerRabatt 

IMPLEMENT_DYNCREATE(CHaendlerRabattPg, CPropertyPage)

CHaendlerRabattPg::CHaendlerRabattPg() : CPropertyPageExt(CHaendlerRabattPg::IDD)
{
}

CHaendlerRabattPg::~CHaendlerRabattPg()
{
}

void CHaendlerRabattPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHaendlerRabattPg)
	DDX_Check(pDX, IDC_RABATT_IMMER_ANZ, m_rabattimmeranz);
	DDX_Text(pDX, IDC_RABATTAB, m_rabattab);
	DDX_Text(pDX, IDC_RABATTSATZ, m_rabattsatz);
	DDV_MinMaxFloat(pDX, m_rabattsatz, -99.9f, 99.9f);
	DDX_Text(pDX, IDC_RABATTTEXT, m_rabatttext);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHaendlerRabattPg, CPropertyPage)
	//{{AFX_MSG_MAP(CHaendlerRabattPg)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten HaendlerRabattPg 

void CHaendlerRabattPg::OnOK() 
{
	UpdateData();
	CPropertyPage::OnOK();
}

void CHaendlerRabattPg::EnableDialog(BOOL show) {
	CArray<int, int> ctrls;
	ctrls.Add(IDC_RABATT_IMMER_ANZ);
	ctrls.Add(IDC_RABATTTEXT);
	ctrls.Add(IDC_RABATTSATZ);
	ctrls.Add(IDC_RABATTAB);
	
	for (int i = 0; i < ctrls.GetCount(); i++) {
		GetDlgItem(ctrls[i])->EnableWindow(show);
	}
}

BOOL CHaendlerRabattPg::OnSetActive()
{
	EnableDialog((BOOL)m_pSheet->m_pHaendler);
	return CPropertyPageExt::OnSetActive();
}
