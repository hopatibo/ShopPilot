// LizenzInfoDlg2.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "LizenzInfoDlg2.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CLizenzInfoDlg2 


CLizenzInfoDlg2::CLizenzInfoDlg2(CWnd* pParent /*=NULL*/)
	: CDialog(CLizenzInfoDlg2::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLizenzInfoDlg2)
		// HINWEIS: Der Klassen-Assistent fügt hier Elementinitialisierung ein
	//}}AFX_DATA_INIT
}


void CLizenzInfoDlg2::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLizenzInfoDlg2)
		// HINWEIS: Der Klassen-Assistent fügt hier DDX- und DDV-Aufrufe ein
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLizenzInfoDlg2, CDialog)
	//{{AFX_MSG_MAP(CLizenzInfoDlg2)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CLizenzInfoDlg2 
