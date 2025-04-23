// OrderMailPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderMailPg.h"
#include "Util.h"
#include "CatObj.h"
#include "Shop.h"
#include "FileDialogs.h"
#include <stdio.h>
#include <process.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COrderMailPg 

IMPLEMENT_DYNCREATE(COrderMailPg, CPropertyPage)

COrderMailPg::COrderMailPg(CFrame* myf, CShop* mys) : CPropertyPage(COrderMailPg::IDD)
, m_startkdnr(0)
, m_startbstnr(0)
, m_kundeauto(FALSE)
, m_haendlerwechseln(FALSE)
, m_wk_loeschen(FALSE)
{
	frame = myf;
	shop = mys;
	m_neu_fenster = frame->Get_Bestell_Neu_Fenster();
}

COrderMailPg::~COrderMailPg()
{
}

void COrderMailPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COrderMailPg)
	DDX_Check(pDX, IDC_CHECK_NEU_FENSTER, m_neu_fenster);
	DDX_Text(pDX, IDC_F_HOEHE, m_w_hoehe);
	if (m_neu_fenster) DDV_MinMaxInt(pDX, m_w_hoehe, 100, 800);
	DDX_Text(pDX, IDC_B_BREITE, m_w_breite);
	if (m_neu_fenster) DDV_MinMaxInt(pDX, m_w_breite, 100, 800);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_STARTKDNR, m_startkdnr);
	DDV_MinMaxInt(pDX, m_startkdnr, 0, 100000000);
	DDX_Text(pDX, IDC_STARTBSTNR, m_startbstnr);
	DDV_MinMaxInt(pDX, m_startbstnr, 0, 100000000);
	DDX_Check(pDX, IDC_KUNDEAUTO2, m_kundeauto);
	DDX_Check(pDX, IDC_HAENDLERWECHSEL, m_haendlerwechseln);
	DDX_Check(pDX, IDC_WK_LOESCHEN, m_wk_loeschen);
}


BEGIN_MESSAGE_MAP(COrderMailPg, CPropertyPage)
	//{{AFX_MSG_MAP(COrderMailPg)
	ON_BN_CLICKED(IDC_CHECK_NEU_FENSTER, OnCheckNeuFenster)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COrderMailPg 

BOOL COrderMailPg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	CSpinButtonCtrl* sp;
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_SF_HOEHE);
	if (m_neu_fenster) sp->SetRange(100,800);
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_SB_BREITE);
	if (m_neu_fenster) sp->SetRange(100,800);

	m_w_breite = frame->Get_b_breite();
	m_w_hoehe  = frame->Get_f_hoehe();

	m_startkdnr = shop->startkdnr;
	m_startbstnr = shop->startbstnr;
	m_kundeauto = shop->kundeauto;
	m_haendlerwechseln = shop->haendlerwechsel_erlauben;
	m_wk_loeschen = shop->m_wk_loeschen;

	UpdateData(FALSE);	
	OnCheckNeuFenster();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void COrderMailPg::OnOK() 
{
	UpdateData();
	frame->Set_b_breite(m_w_breite);
	frame->Set_f_hoehe(m_w_hoehe);
    frame->Set_Bestell_Neu_Fenster(m_neu_fenster);

	shop->startkdnr =   m_startkdnr;
	shop->startbstnr =  m_startbstnr;
	shop->kundeauto =   m_kundeauto;
	shop->haendlerwechsel_erlauben  = m_haendlerwechseln;
	shop->m_wk_loeschen  = m_wk_loeschen;

	CPropertyPage::OnOK();
}



void COrderMailPg::OnCheckNeuFenster() 
{
	UpdateData();

	if (m_neu_fenster) {
		GetDlgItem(IDC_B_BREITE)->EnableWindow(TRUE);
		GetDlgItem(IDC_SB_BREITE)->EnableWindow(TRUE);
		GetDlgItem(IDC_F_HOEHE)->EnableWindow(TRUE);
		GetDlgItem(IDC_SF_HOEHE)->EnableWindow(TRUE);
	} else {
		GetDlgItem(IDC_B_BREITE)->EnableWindow(FALSE);
		GetDlgItem(IDC_SB_BREITE)->EnableWindow(FALSE);
		GetDlgItem(IDC_F_HOEHE)->EnableWindow(FALSE);
		GetDlgItem(IDC_SF_HOEHE)->EnableWindow(FALSE);
	}

}
