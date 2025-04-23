// HaendlerMinderPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "HaendlerMinderPg.h"
#include "haendlerprop.h"
#include "Shop.h"
#include ".\haendlerminderpg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CHaendlerMinderPg 

IMPLEMENT_DYNCREATE(CHaendlerMinderPg, CPropertyPage)

CHaendlerMinderPg::CHaendlerMinderPg() : CPropertyPageExt(CHaendlerMinderPg::IDD)
{
}

CHaendlerMinderPg::~CHaendlerMinderPg()
{
}

void CHaendlerMinderPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHaendlerMinderPg)
	DDX_Text(pDX, IDC_VERSANDKBETRAG, m_versandkbetrag);
	DDX_Text(pDX, IDC_VERSANDKBIS, m_versandkbis);
	DDX_Check(pDX, IDC_VERSANK_IMMER_ANZ, m_vesand_immer_anz);
	DDX_Text(pDX, IDC_VERSANKTEXT, m_versandtext);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHaendlerMinderPg, CPropertyPage)
	//{{AFX_MSG_MAP(CHaendlerMinderPg)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CHaendlerMinderPg 

void CHaendlerMinderPg::OnOK() 
{
	UpdateData();
	CPropertyPage::OnOK();
}

void CHaendlerMinderPg::EnableDialog(BOOL show) {
	CArray<int, int> ctrls;
	ctrls.Add(IDC_VERSANK_IMMER_ANZ);
	ctrls.Add(IDC_VERSANKTEXT);
	ctrls.Add(IDC_VERSANDKBETRAG);
	ctrls.Add(IDC_VERSANDKBIS);
	
	for (int i = 0; i < ctrls.GetCount(); i++) {
		GetDlgItem(ctrls[i])->EnableWindow(show);
	}
}

BOOL CHaendlerMinderPg::OnSetActive()
{
	EnableDialog((BOOL)m_pSheet->m_pHaendler);
	return CPropertyPageExt::OnSetActive();
}
