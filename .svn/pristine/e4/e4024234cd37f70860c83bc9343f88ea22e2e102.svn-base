// ZeitBereichDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "ZeitBereichDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CZeitBereichDlg 


CZeitBereichDlg::CZeitBereichDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CZeitBereichDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CZeitBereichDlg)
	m_von = 0;
	m_bis = 0;
	//}}AFX_DATA_INIT
}


void CZeitBereichDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CZeitBereichDlg)
	DDX_DateTimeCtrl(pDX, IDC_VON, m_von);
	DDX_DateTimeCtrl(pDX, IDC_BIS, m_bis);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CZeitBereichDlg, CDialog)
	//{{AFX_MSG_MAP(CZeitBereichDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CZeitBereichDlg 
