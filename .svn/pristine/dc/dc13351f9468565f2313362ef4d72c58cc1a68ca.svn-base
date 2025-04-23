// DlgMessageEx.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "DlgMessageEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CDlgMessageEx 


CDlgMessageEx::CDlgMessageEx(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgMessageEx::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgMessageEx)
	m_radio1 = -1;
	m_check = FALSE;
	//}}AFX_DATA_INIT
}


void CDlgMessageEx::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgMessageEx)
	DDX_Radio(pDX, IDC_RADIO1, m_radio1);
	DDX_Check(pDX, IDC_CHECK, m_check);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgMessageEx, CDialog)
	//{{AFX_MSG_MAP(CDlgMessageEx)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CDlgMessageEx 

BOOL CDlgMessageEx::OnInitDialog() 
{
	CDialog::OnInitDialog();
	SetWindowText(m_titel);	
    GetDlgItem(IDC_DESCR)->SetWindowText(m_descr);
    GetDlgItem(IDC_RADIO1)->SetWindowText(m_text1);
    GetDlgItem(IDC_RADIO2)->SetWindowText(m_text2);
    GetDlgItem(IDC_RADIO3)->SetWindowText(m_text3);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}
