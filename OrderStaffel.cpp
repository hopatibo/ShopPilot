// OrderStaffel.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderStaffel.h"
#include "shop.h"
#include ".\orderstaffel.h"

// COrderStaffel-Dialogfeld

IMPLEMENT_DYNAMIC(COrderStaffel, CPropertyPage)
COrderStaffel::COrderStaffel(CShop *s)
	: CPropertyPage(COrderStaffel::IDD)
	, m_prozent(FALSE)
	, m_vprozent(FALSE)
{
		mys = s;
		m_prozent = mys->staffel_prozent;
		m_vprozent = mys->staffel_varianten_prozent; 
}

COrderStaffel::~COrderStaffel()
{
}

void COrderStaffel::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_PROZENT, m_prozent);
	DDX_Radio(pDX, IDC_VARIANTEN_COLA, m_vprozent);
}


BEGIN_MESSAGE_MAP(COrderStaffel, CPropertyPage)
END_MESSAGE_MAP()


// COrderStaffel-Meldungshandler

BOOL COrderStaffel::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	// TODO:  hier zusätzliche Initialisierung hinzufügen.

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void COrderStaffel::OnOK()
{
	// TODO: Fügen Sie hier Ihren spezialisierten Code ein, und/oder rufen Sie die Basisklasse auf.
	UpdateData();
	mys->staffel_prozent = m_prozent;
	mys->staffel_varianten_prozent = m_vprozent;

	CPropertyPage::OnOK();
}
