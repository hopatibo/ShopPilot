// MessageLayoutPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "MessageLayoutPg.h"
#include "Util.h"
#include "FileDialogs.h"

#include "CatObj.h"
#include <stdio.h>
#include <process.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CMessageLayoutPg 

IMPLEMENT_DYNCREATE(CMessageLayoutPg, CPropertyPage)

CMessageLayoutPg::CMessageLayoutPg(CFrame* myf) : CPropertyPage(CMessageLayoutPg::IDD)
{
	frame = myf;
}

CMessageLayoutPg::~CMessageLayoutPg()
{
}

void CMessageLayoutPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMessageLayoutPg)
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Text(pDX, IDC_NOTFOUND, m_notfound);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMessageLayoutPg, CPropertyPage)
	//{{AFX_MSG_MAP(CMessageLayoutPg)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	ON_BN_CLICKED(IDC_VORL_AUSW2, OnVorlAusw2)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
	ON_BN_CLICKED(IDC_EDITVORLAGE2, OnEditvorlage2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CMessageLayoutPg 
void CMessageLayoutPg::OnVorlAusw() 
{
	UpdateData();

	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);

	UpdateData(FALSE);
}

void CMessageLayoutPg::OnVorlAusw2() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_notfound);
	UpdateData(FALSE);
}

BOOL CMessageLayoutPg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_template = frame->GetTemplate();
	m_notfound = frame->GetTemplCustAck();
	UpdateData(FALSE);	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CMessageLayoutPg::OnOK() 
{
	UpdateData();
	frame->SetTemplate(m_template);
	frame->SetTemplCustAck(m_notfound);
	CPropertyPage::OnOK();
}

void CMessageLayoutPg::OnEditvorlage() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}

void CMessageLayoutPg::OnEditvorlage2() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_notfound);
}

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CMessageOptionPg 

IMPLEMENT_DYNCREATE(CMessageOptionPg, CPropertyPage)

CMessageOptionPg::CMessageOptionPg(CFrame* myf) : CPropertyPage(CMessageOptionPg::IDD)
{
	frame = myf;
}

CMessageOptionPg::~CMessageOptionPg()
{
}

void CMessageOptionPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMessageOptionPg)
	DDX_Check(pDX, IDC_DEATIL, m_detail);
	DDX_Check(pDX, IDC_DESCR, m_descr);
	DDX_Check(pDX, IDC_ERGAENZ1, m_ergaenz1);
	DDX_Check(pDX, IDC_ERGAENZ2, m_ergaenz2);
	DDX_Check(pDX, IDC_ITEMID, m_itemid);
	DDX_Check(pDX, IDC_ZUSATZ, m_zusatz);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMessageOptionPg, CPropertyPage)
	//{{AFX_MSG_MAP(CMessageOptionPg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CMessageOptionPg 


BOOL CMessageOptionPg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	UpdateData(FALSE);	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CMessageOptionPg::OnOK() 
{
	UpdateData();
	if (m_descr || m_detail || m_ergaenz1 || m_ergaenz2 || m_itemid || m_zusatz) {
	} else {
		AfxMessageBox("Sie müssen mindestens einen Suchbereich auswählen\nEs wird deshalb die Beschreibung als Suchbereich aktiviert.");
		m_descr = TRUE;
	}
	CPropertyPage::OnOK();
}



