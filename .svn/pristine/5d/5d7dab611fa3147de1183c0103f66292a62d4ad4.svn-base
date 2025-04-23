// export_shopdatadlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "export_shopdatadlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld export_shopdatadlg 


export_shopdatadlg::export_shopdatadlg(CWnd* pParent /*=NULL*/)
	: CDialog(export_shopdatadlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(export_shopdatadlg)
	m_anfang = time_t(0);
	m_ccc = 0;
	//}}AFX_DATA_INIT
}


void export_shopdatadlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(export_shopdatadlg)
	DDX_Text(pDX, IDC_EDIT2, m_anfang);
	DDX_Text(pDX, IDC_EDIT1, m_ccc);
	DDV_MinMaxInt(pDX, m_ccc, 2, 34);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(export_shopdatadlg, CDialog)
	//{{AFX_MSG_MAP(export_shopdatadlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten export_shopdatadlg 
