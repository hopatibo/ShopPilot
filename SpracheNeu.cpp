// SpracheNeu.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "SpracheNeu.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSpracheNeu 


CSpracheNeu::CSpracheNeu(CWnd* pParent /*=NULL*/)
	: CDialog(CSpracheNeu::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSpracheNeu)
	m_datei = _T("");
	m_sname = _T("");
	//}}AFX_DATA_INIT
}


void CSpracheNeu::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSpracheNeu)
	DDX_Text(pDX, IDC_DATEI, m_datei);
	DDX_Text(pDX, IDC_SNAME, m_sname);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSpracheNeu, CDialog)
	//{{AFX_MSG_MAP(CSpracheNeu)
	ON_BN_CLICKED(IDC_AUSWAEHLEN, OnAuswaehlen)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSpracheNeu 

void CSpracheNeu::OnAuswaehlen() 
{
	UpdateData();
	char *filter ="Sprach-Datei (*.isl)|*.isl||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz+"\\*.isl",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);
	if (fd.DoModal() == IDOK) {
		m_datei = fd.GetFileName();
	}
	UpdateData(FALSE);
}
