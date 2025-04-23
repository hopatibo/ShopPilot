// HaendlerSonstPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "HaendlerSonstPg.h"
#include "Shop.h"
#include "FileDialogs.h"
#include <stdio.h>
#include "haendlerprop.h"
#include <process.h>
#include "util.h"
#include ".\haendlersonstpg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CHaendlerSonstPg 

IMPLEMENT_DYNCREATE(CHaendlerSonstPg, CPropertyPage)

CHaendlerSonstPg::CHaendlerSonstPg() : CPropertyPageExt(CHaendlerSonstPg::IDD)
, m_defuser(_T(""))
{
}

CHaendlerSonstPg::~CHaendlerSonstPg()
{
}

void CHaendlerSonstPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHaendlerSonstPg)
	DDX_Text(pDX, IDC_BESTELLDATEN_VORL, m_bestelldaten_vorl);
	DDX_Check(pDX, IDC_NETTO_PREIS, m_ust_netto_preise);
	DDX_Check(pDX, IDC_IMMER_ANZ, m_ust_immer_anz);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_DEFUSER, m_defuser);
	DDV_MaxChars(pDX, m_defuser, 20);
}


BEGIN_MESSAGE_MAP(CHaendlerSonstPg, CPropertyPage)
	//{{AFX_MSG_MAP(CHaendlerSonstPg)
		ON_BN_CLICKED(IDC_EDITVORLAGE2, OnEditvorlage2)
		ON_BN_CLICKED(IDC_VORL_AUSW2, OnVorlAusw2)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CHaendlerSonstPg 

void CHaendlerSonstPg::OnOK() 
{
	CPropertyPage::OnOK();
}

void CHaendlerSonstPg::OnEditvorlage2() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_bestelldaten_vorl);
}


void CHaendlerSonstPg::OnVorlAusw2() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML_XML(m_VorlagenVerz,&m_bestelldaten_vorl);
	UpdateData(FALSE);
}

void CHaendlerSonstPg::EnableDialog(BOOL show) {
	CArray<int, int> ctrls;
	ctrls.Add(IDC_BESTELLDATEN_VORL);
	ctrls.Add(IDC_NETTO_PREIS);
	ctrls.Add(IDC_IMMER_ANZ);
	ctrls.Add(IDC_DEFUSER);
	
	for (int i = 0; i < ctrls.GetCount(); i++) {
		GetDlgItem(ctrls[i])->EnableWindow(show);
	}
}

BOOL CHaendlerSonstPg::OnSetActive()
{
	EnableDialog((BOOL)m_pSheet->m_pHaendler);
	return CPropertyPageExt::OnSetActive();
}
