// LizenzDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "LizenzDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CLizenzDlg 


CLizenzDlg::CLizenzDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLizenzDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLizenzDlg)
	m_lizenzschluessel = _T("");
	m_domain = _T("");
	//}}AFX_DATA_INIT
}


void CLizenzDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLizenzDlg)
	DDX_Text(pDX, IDC_LIZENZSCHLUESSEL, m_lizenzschluessel);
	DDX_Text(pDX, IDC_DOMAIN, m_domain);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLizenzDlg, CDialog)
	//{{AFX_MSG_MAP(CLizenzDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CLizenzDlg 
