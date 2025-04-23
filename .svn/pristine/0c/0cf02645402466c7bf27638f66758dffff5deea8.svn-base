// LoginLayoutPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "LoginLayoutPg.h"
#include "Util.h"
#include "CatObj.h"
#include "FileDialogs.h"
#include <stdio.h>
#include <process.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CLoginLayoutPg 

IMPLEMENT_DYNCREATE(CLoginLayoutPg, CPropertyPage)

CLoginLayoutPg::CLoginLayoutPg(CPage* myp) : CPropertyPage(CLoginLayoutPg::IDD)
{
	page = myp;
}

CLoginLayoutPg::~CLoginLayoutPg()
{
}

void CLoginLayoutPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLoginLayoutPg)
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLoginLayoutPg, CPropertyPage)
	//{{AFX_MSG_MAP(CLoginLayoutPg)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CLoginLayoutPg 
void CLoginLayoutPg::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
}

BOOL CLoginLayoutPg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_template = page->GetTemplate();
	SetDlgItemText(ID_LOGIN_DESCR,page->GetDescription());

	UpdateData(FALSE);	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CLoginLayoutPg::OnOK() 
{
	UpdateData();
	page->setTemplate(m_template);
	CPropertyPage::OnOK();
}

void CLoginLayoutPg::OnEditvorlage() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}




