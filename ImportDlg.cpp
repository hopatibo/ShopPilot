// ImportDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "catobj.h"
#include "importdlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld ImportDlg 


ImportDlg::ImportDlg(CWnd* pParent /*=NULL*/)
	: CDialog(ImportDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(ImportDlg)
	m_impcatalog = _T("");
	m_delim = _T("");
	//}}AFX_DATA_INIT
}


void ImportDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(ImportDlg)
	DDX_Text(pDX, IDC_IMPKATALOG, m_impcatalog);
	DDX_CBString(pDX, IDC_TRENNCOMBO, m_delim);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(ImportDlg, CDialog)
	//{{AFX_MSG_MAP(ImportDlg)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten ImportDlg 

void ImportDlg::OnVorlAusw() 
{
	UpdateData();
	char *filter ="Katalog Datei (*.txt;*.dbs)|*.txt;*.dbs|Alle Dateien (*.*)|*.*||";
	CFileDialog fd(TRUE,NULL,"",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);
	if (fd.DoModal() == IDOK) {
		m_impcatalog = fd.GetFileName();
	}
	UpdateData(FALSE);
}
