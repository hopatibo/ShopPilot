// SearchLayoutPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "SearchLayoutPg.h"
#include "Util.h"
#include "CatObj.h"
#include "FileDialogs.h"
#include <stdio.h>
#include <process.h>
#include ".\searchlayoutpg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CSearchLayoutPg 

IMPLEMENT_DYNCREATE(CSearchLayoutPg, CPropertyPage)

CSearchLayoutPg::CSearchLayoutPg(CFrame* myf, CShop *pShop) : CPropertyPage(CSearchLayoutPg::IDD)
{
	m_pShop = pShop;
	frame = myf;
}

CSearchLayoutPg::~CSearchLayoutPg()
{
}

void CSearchLayoutPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSearchLayoutPg)
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Text(pDX, IDC_NOTFOUND, m_notfound);

	//}}AFX_DATA_MAP
	
}


BEGIN_MESSAGE_MAP(CSearchLayoutPg, CPropertyPage)
	//{{AFX_MSG_MAP(CSearchLayoutPg)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	ON_BN_CLICKED(IDC_VORL_AUSW2, OnVorlAusw2)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
	ON_BN_CLICKED(IDC_EDITVORLAGE2, OnEditvorlage2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSearchLayoutPg 
void CSearchLayoutPg::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
}

void CSearchLayoutPg::OnVorlAusw2() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_notfound);
	UpdateData(FALSE);
}

BOOL CSearchLayoutPg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_template = frame->GetTemplate();
	m_notfound = frame->GetTemplCustAck();
	
	UpdateData(FALSE);	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CSearchLayoutPg::OnOK() 
{
	UpdateData();
	frame->SetTemplate(m_template);
	frame->SetTemplCustAck(m_notfound);

	CPropertyPage::OnOK();
}

void CSearchLayoutPg::OnEditvorlage() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}

void CSearchLayoutPg::OnEditvorlage2() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_notfound);
}

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CSearchOptionPg 

IMPLEMENT_DYNCREATE(CSearchOptionPg, CPropertyPage)

CSearchOptionPg::CSearchOptionPg(CFrame* myf) : CPropertyPage(CSearchOptionPg::IDD)
{
	frame = myf;
}

CSearchOptionPg::~CSearchOptionPg()
{
}

void CSearchOptionPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSearchOptionPg)
	DDX_Check(pDX, IDC_DEATIL, m_detail);
	DDX_Check(pDX, IDC_DESCR, m_descr);
	DDX_Check(pDX, IDC_ERGAENZ1, m_ergaenz1);
	DDX_Check(pDX, IDC_ERGAENZ2, m_ergaenz2);
	DDX_Check(pDX, IDC_ITEMID, m_itemid);
	DDX_Check(pDX, IDC_ZUSATZ, m_zusatz);
	DDX_Check(pDX, IDC_ERGAENZ3, m_ergaenz3);
	DDX_Check(pDX, IDC_ERGAENZ4, m_ergaenz4);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSearchOptionPg, CPropertyPage)
	//{{AFX_MSG_MAP(CSearchOptionPg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSearchOptionPg 


BOOL CSearchOptionPg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	UpdateData(FALSE);	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CSearchOptionPg::OnOK() 
{
	UpdateData();
	CPropertyPage::OnOK();
}
