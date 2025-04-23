// SonderSeite5LayoutPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "SonderSeite5LayoutPg.h"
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
// Eigenschaftenseite CSonderSeite5LayoutPg 

IMPLEMENT_DYNCREATE(CSonderSeite5LayoutPg, CPropertyPage)

CSonderSeite5LayoutPg::CSonderSeite5LayoutPg(CPage* myp) : CPropertyPage(CSonderSeite5LayoutPg::IDD)
{
	page = myp;
}

CSonderSeite5LayoutPg::~CSonderSeite5LayoutPg()
{
}

void CSonderSeite5LayoutPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSonderSeite5LayoutPg)
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Text(pDX, IDC_TEMPLATE2, m_template2);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSonderSeite5LayoutPg, CPropertyPage)
	//{{AFX_MSG_MAP(CSonderSeite5LayoutPg)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
	ON_BN_CLICKED(IDC_VORL_AUSW2, OnVorlAusw2)
	ON_BN_CLICKED(IDC_EDITVORLAGE2, OnEditvorlage2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSonderSeite5LayoutPg 
void CSonderSeite5LayoutPg::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
}

void CSonderSeite5LayoutPg::OnVorlAusw2() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template2);
	UpdateData(FALSE);
}

BOOL CSonderSeite5LayoutPg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_template = page->GetTemplate();
	m_template2 = page->GetPicture();
	afx_msg void OnEditvorlage();
	SetDlgItemText(ID_SONDERSEITE5_DESCR,page->GetDescription());

	UpdateData(FALSE);	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CSonderSeite5LayoutPg::OnOK() 
{
	UpdateData();
	page->setTemplate(m_template);
	page->setPicture(m_template2);   // wird für dass 2. template missbraucht
	CPropertyPage::OnOK();
}

void CSonderSeite5LayoutPg::OnEditvorlage() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}

void CSonderSeite5LayoutPg::OnEditvorlage2() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template2);
}

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CSonderSeite4LayoutPg 

IMPLEMENT_DYNCREATE(CSonderSeite4LayoutPg, CPropertyPage)

CSonderSeite4LayoutPg::CSonderSeite4LayoutPg(CPage* myp) : CPropertyPage(CSonderSeite4LayoutPg::IDD)
{
	page = myp;
}

CSonderSeite4LayoutPg::~CSonderSeite4LayoutPg()
{
}

void CSonderSeite4LayoutPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSonderSeite4LayoutPg)
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSonderSeite4LayoutPg, CPropertyPage)
	//{{AFX_MSG_MAP(CSonderSeite4LayoutPg)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSonderSeite4LayoutPg 
void CSonderSeite4LayoutPg::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
}

BOOL CSonderSeite4LayoutPg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_template = page->GetTemplate();
	SetDlgItemText(ID_SONDERSEITE4_DESCR,page->GetDescription());

	UpdateData(FALSE);	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CSonderSeite4LayoutPg::OnOK() 
{
	UpdateData();
	page->setTemplate(m_template);
	CPropertyPage::OnOK();
}

void CSonderSeite4LayoutPg::OnEditvorlage() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}



