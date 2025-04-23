// OrderDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "Util.h"
#include "FileDialogs.h"
#include "OrderDlg.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderDlg 



COrderDlg::COrderDlg(CFrame* f,int myID, CWnd* pParent /*=NULL*/)
	: CDialog(myID, pParent)
{
	myIDD = myID;
	frame = f;
	//{{AFX_DATA_INIT(COrderDlg)
	m_custack = _T("");
	m_emailmerchant = _T("");
	m_merchack = _T("");
	m_template = _T("");
	m_emailmerreply = _T("");
	m_betreff_kunde = _T("");
	m_betreff_haendler = _T("");
	//}}AFX_DATA_INIT
}


void COrderDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COrderDlg)
	DDX_Text(pDX, IDC_CUSTACK, m_custack);
	DDX_Text(pDX, IDC_EMAILMERCHANT, m_emailmerchant);
	DDX_Text(pDX, IDC_MERCHACK, m_merchack);
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Text(pDX, IDC_EMAILMERREPLY, m_emailmerreply);
	DDX_Text(pDX, IDC_BETREFF_KUNDE, m_betreff_kunde);
	DDX_Text(pDX, IDC_GETRFF_HAENDLER, m_betreff_haendler);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COrderDlg, CDialog)
	//{{AFX_MSG_MAP(COrderDlg)
	ON_BN_CLICKED(IDC_VORL_AUSW,  OnVorlAusw)
	ON_BN_CLICKED(IDC_VORL_AUSW2, OnText1Ausw)
	ON_BN_CLICKED(IDC_VORL_AUSW3, OnText2Ausw)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COrderDlg 

void COrderDlg::OnOK() 
{
	UpdateData();
	frame->SetTemplCustAck(m_custack);
	frame->m_emailmerchant = m_emailmerchant;
	frame->SetTemplMerchAck(m_merchack);
	frame->m_template.SetFilename(m_template);
	frame->m_emailmerreply = m_emailmerreply;
	frame->betreff_haendler = m_betreff_haendler;
	frame->betreff_kunde = m_betreff_kunde;
	CDialog::OnOK();
}

BOOL COrderDlg::OnInitDialog() 
{
	m_custack = frame->GetTemplCustAck();
	m_emailmerchant =frame->m_emailmerchant;
	m_merchack = frame->GetTemplMerchAck();
	m_template = frame->m_template.GetFilename();
	m_emailmerreply = frame->m_emailmerreply;
	m_betreff_haendler = frame->betreff_haendler;
	m_betreff_kunde = frame->betreff_kunde;

	UpdateData(FALSE);	
	CDialog::OnInitDialog();
	return TRUE;
}

void COrderDlg::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
	
}

void COrderDlg::OnText1Ausw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgText(m_VorlagenVerz,&m_custack);

	UpdateData(FALSE);
	
}

void COrderDlg::OnText2Ausw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgText(m_VorlagenVerz,&m_merchack);
	UpdateData(FALSE);
}

