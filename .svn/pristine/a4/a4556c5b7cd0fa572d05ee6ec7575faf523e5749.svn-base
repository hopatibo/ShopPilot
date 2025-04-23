// WebIndexDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "WebIndexDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CWebIndexDlg 


CWebIndexDlg::CWebIndexDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWebIndexDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWebIndexDlg)
	m_index = FALSE;
	m_index2 = FALSE;
	//}}AFX_DATA_INIT
}


void CWebIndexDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWebIndexDlg)
	DDX_Check(pDX, IDC_INDEX, m_index);
	DDX_Check(pDX, IDC_INDEX2, m_index2);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWebIndexDlg, CDialog)
	//{{AFX_MSG_MAP(CWebIndexDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CWebIndexDlg 
