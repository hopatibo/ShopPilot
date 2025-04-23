// ProjLogoDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "ProjLogoDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CProjLogoDlg 


CProjLogoDlg::CProjLogoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CProjLogoDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CProjLogoDlg)
	m_logo = _T("");
	m_zusatz_in_mail = FALSE;
	m_index_keywords = FALSE;
	m_lb_default_check = FALSE;
	//}}AFX_DATA_INIT
}


void CProjLogoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CProjLogoDlg)
	DDX_Text(pDX, IDC_LOGO, m_logo);
	DDX_Check(pDX, IDC_ZusatzInMail, m_zusatz_in_mail);
	DDX_Check(pDX, IDC_KEYWORDS, m_index_keywords);
	DDX_Check(pDX, IDC_LB_DEFAULT, m_lb_default_check);
	DDX_Check(pDX, IDC_AUTO_HIDE, m_auto_hide_check);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CProjLogoDlg, CDialog)
	//{{AFX_MSG_MAP(CProjLogoDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CProjLogoDlg 
