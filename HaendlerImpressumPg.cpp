// HaendlerImpressumPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "HaendlerImpressumPg.h"
#include "Shop.h"
#include "FileDialogs.h"
#include "haendlerprop.h"
#include <stdio.h>
#include <process.h>
#include "util.h"
#include ".\haendlerimpressumpg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CHaendlerImpressumPg 

IMPLEMENT_DYNCREATE(CHaendlerImpressumPg, CPropertyPage)

CHaendlerImpressumPg::CHaendlerImpressumPg() : CPropertyPageExt(CHaendlerImpressumPg::IDD)
{
}

CHaendlerImpressumPg::~CHaendlerImpressumPg()
{
}

void CHaendlerImpressumPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHaendlerImpressumPg)
	DDX_Text(pDX, IDC_IMPRESSUM, m_impressum);
	DDX_Text(pDX, IDC_IMPDATEI, m_impdatei);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CHaendlerImpressumPg, CPropertyPage)
	//{{AFX_MSG_MAP(CHaendlerImpressumPg)
		ON_BN_CLICKED(IDC_EDITVORLAGE2, OnEditvorlage2)
		ON_BN_CLICKED(IDC_VORL_AUSW2, OnVorlAusw2)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CHaendlerImpressumPg 

void CHaendlerImpressumPg::OnOK() 
{
	CPropertyPage::OnOK();
}

void CHaendlerImpressumPg::OnEditvorlage2() 
{
	CString p,a;
	UpdateData();
	p = CUtil::GetHTMLApplication();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_impdatei);
}

void CHaendlerImpressumPg::OnVorlAusw2() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_impdatei);
	UpdateData(FALSE);
}

void CHaendlerImpressumPg::EnableDialog(BOOL show) {
	CArray<int, int> ctrls;
	ctrls.Add(IDC_IMPDATEI);
	ctrls.Add(IDC_IMPRESSUM);
	
	for (int i = 0; i < ctrls.GetCount(); i++) {
		GetDlgItem(ctrls[i])->EnableWindow(show);
	}
}


BOOL CHaendlerImpressumPg::OnSetActive()
{
	EnableDialog((BOOL)m_pSheet->m_pHaendler);
	return CPropertyPageExt::OnSetActive();
}
