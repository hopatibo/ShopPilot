// FrameDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "Util.h"
#include "FileDialogs.h"
#include "FrameDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CFrameDlg 


CFrameDlg::CFrameDlg(CFrame* f,int myID, CWnd* pParent /*=NULL*/)
	: CDialog(myID, pParent)
{
	myIDD = myID;
	frame = f;
	//{{AFX_DATA_INIT(CFrameDlg)
	m_b_breite = 0;
	m_b_hoehe = 0;
	m_f_hoehe = 0;
	m_scroll = FALSE;
	m_template = _T("");
	m_border = FALSE;
	//}}AFX_DATA_INIT
}


void CFrameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFrameDlg)
	DDX_Text(pDX, IDC_B_BREITE, m_b_breite);
	DDV_MinMaxInt(pDX, m_b_breite, 0,100);
	DDX_Text(pDX, IDC_B_HOEHE, m_b_hoehe);
	DDV_MinMaxInt(pDX, m_b_hoehe, 0, 100);
	DDX_Text(pDX, IDC_F_HOEHE, m_f_hoehe);
	DDV_MinMaxInt(pDX, m_f_hoehe, 0, 1000);
	DDX_Check(pDX, IDC_SCROLL, m_scroll);
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Check(pDX, IDC_BORDER, m_border);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFrameDlg, CDialog)
	//{{AFX_MSG_MAP(CFrameDlg)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CFrameDlg 

BOOL CFrameDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CSpinButtonCtrl* sp;
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_SF_HOEHE);
	sp->SetRange(0,1000);
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_SB_BREITE);
	sp->SetRange(0,100);
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_SB_HOEHE);
	sp->SetRange(0,100);

	m_b_breite = frame->Get_b_breite();
	m_b_hoehe = frame->Get_b_hoehe();
	m_f_hoehe = frame->Get_f_hoehe();
	m_scroll = frame->Get_scroll();
	m_template = frame->GetTemplate();
	m_border = frame->Get_border();
	UpdateData(FALSE);	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CFrameDlg::OnOK() 
{
	UpdateData();
	frame->Set_b_breite(m_b_breite);
	frame->Set_b_hoehe(m_b_hoehe); 
	frame->Set_f_hoehe(m_f_hoehe);
	frame->Set_scroll(m_scroll);
	frame->Set_border(m_border);
	frame->SetTemplate(m_template); 

	CDialog::OnOK();
}



void CFrameDlg::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);

	UpdateData(FALSE);
}
