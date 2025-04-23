// SearchSortDlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "catattrib.h"
#include ".\searchsortpg.h"


// CSearchSortDlg-Dialogfeld

IMPLEMENT_DYNAMIC(CSearchSortPg, CPropertyPage)
CSearchSortPg::CSearchSortPg(CShop *pShop)
	: CPropertyPage(CSearchSortPg::IDD)
{
	m_pShop = pShop;
}

CSearchSortPg::~CSearchSortPg()
{
}

void CSearchSortPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_COLS, m_comboCols);
}


BEGIN_MESSAGE_MAP(CSearchSortPg, CPropertyPage)
END_MESSAGE_MAP()

// CSearchSortDlg-Meldungshandler

BOOL CSearchSortPg::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	m_comboCols.AddString("0: nicht sortieren");
	m_comboCols.AddString("1: " + CString(DN_PREIS));
	m_comboCols.AddString("2: " + CString(DN_ARTIKEL));
	m_comboCols.AddString("3: " + CString(DN_BESCHR));
	m_comboCols.AddString("4: " + CString(DN_ZUSATZT));
	m_comboCols.AddString("5: " + CString(DN_ERGAENZ1));
	m_comboCols.AddString("6: " + CString(DN_ERGAENZ2));
	m_comboCols.AddString("7: " + CString(DN_ERGAENZ3));
	m_comboCols.AddString("8: " + CString(DN_ERGAENZ4));
	m_comboCols.AddString("9: " + CString(DN_DETAILBESCHR));

	if (m_pShop->m_strSortName == DN_PREIS) { m_comboCols.SetCurSel(1); } 
	else if (m_pShop->m_strSortName == DN_ARTIKEL) { m_comboCols.SetCurSel(2); }
	else if (m_pShop->m_strSortName == DN_BESCHR) { m_comboCols.SetCurSel(3); }
	else if (m_pShop->m_strSortName == DN_ZUSATZT) { m_comboCols.SetCurSel(4); }
	else if (m_pShop->m_strSortName == DN_ERGAENZ1) { m_comboCols.SetCurSel(5); }
	else if (m_pShop->m_strSortName == DN_ERGAENZ2) { m_comboCols.SetCurSel(6); }
	else if (m_pShop->m_strSortName == DN_ERGAENZ3) { m_comboCols.SetCurSel(7); }
	else if (m_pShop->m_strSortName == DN_ERGAENZ4) { m_comboCols.SetCurSel(8); }
	else if (m_pShop->m_strSortName == DN_DETAILBESCHR) { m_comboCols.SetCurSel(9); }
	else {
		m_comboCols.SetCurSel(0);
	}
	
	((CButton*)GetDlgItem(IDC_RADIO_ASC))->SetCheck(m_pShop->m_bSortAscending);
	((CButton*)GetDlgItem(IDC_RADIO_DESC))->SetCheck(!m_pShop->m_bSortAscending);	

	/*if (!m_pShop->m_strSortName.IsEmpty()) 
		m_comboCols.SelectString(-1, m_pShop->m_strSortName);
	else 
		m_comboCols.SetCurSel(0);*/

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CSearchSortPg::OnOK()
{
	CString selCol = "";
	if (m_comboCols.GetCurSel() > 0) {
		m_comboCols.GetLBText(m_comboCols.GetCurSel(), selCol);
	}
	// "x: " rausfiltern
	int iLeerzeichen = 0;
	selCol.Tokenize(" ", iLeerzeichen);
	selCol = selCol.Right(selCol.GetLength() - iLeerzeichen);

	m_pShop->m_strSortName = selCol;

	m_pShop->m_bSortAscending = ((CButton*)GetDlgItem(IDC_RADIO_ASC))->GetCheck();

	CPropertyPage::OnOK();
}