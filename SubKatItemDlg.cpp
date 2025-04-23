// SubKatItemDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "SubKatItemDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSubKatItemDlg 


CSubKatItemDlg::CSubKatItemDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSubKatItemDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSubKatItemDlg)
	m_nichtanzeigen = FALSE;
	m_orginalbenutzen = FALSE;
	m_preis = _T("");
	m_stafp1 = _T("");
	m_stafp2 = _T("");
	m_stafp3 = _T("");
	m_stafp4 = _T("");
	m_stafm1 = _T("");
	m_stafm2 = _T("");
	m_stafm3 = _T("");
	m_stafm4 = _T("");
	m_bestellnr = _T("");
	//}}AFX_DATA_INIT
}


void CSubKatItemDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSubKatItemDlg)
	DDX_Check(pDX, IDC_NICHTANZEIGEN, m_nichtanzeigen);
	DDX_Check(pDX, IDC_ORIGNALBENUTZEN, m_orginalbenutzen);
	DDX_Text(pDX, IDC_PREIS, m_preis);
	DDX_Text(pDX, IDC_STAFP1, m_stafp1);
	DDX_Text(pDX, IDC_SATFP2, m_stafp2);
	DDX_Text(pDX, IDC_SATFP3, m_stafp3);
	DDX_Text(pDX, IDC_STAFP4, m_stafp4);
	DDX_Text(pDX, IDC_STAFM1, m_stafm1);
	DDX_Text(pDX, IDC_STAFM2, m_stafm2);
	DDX_Text(pDX, IDC_STAFM3, m_stafm3);
	DDX_Text(pDX, IDC_STAFM4, m_stafm4);
	DDX_Text(pDX, IDC_BESTELLNR, m_bestellnr);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSubKatItemDlg, CDialog)
	//{{AFX_MSG_MAP(CSubKatItemDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSubKatItemDlg 
