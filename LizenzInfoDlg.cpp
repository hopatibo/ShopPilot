// LizenzInfoDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "LizenzInfoDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CLizenzInfoDlg 


CLizenzInfoDlg::CLizenzInfoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLizenzInfoDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLizenzInfoDlg)
	m_days = 0;
	//}}AFX_DATA_INIT
}


void CLizenzInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLizenzInfoDlg)
	DDX_Text(pDX, IDC_DAYS, m_days);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLizenzInfoDlg, CDialog)
	//{{AFX_MSG_MAP(CLizenzInfoDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CLizenzInfoDlg 
