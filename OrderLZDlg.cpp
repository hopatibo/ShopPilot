// OrderLZDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderLZDlg.h"
#include ".\orderlzdlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderLZDlg 


COrderLZDlg::COrderLZDlg(CWnd* pParent /*=NULL*/)
	: CDialog(COrderLZDlg::IDD, pParent)
	, m_freeshipping(FALSE)
{
	//{{AFX_DATA_INIT(COrderLZDlg)
	m_anzeige = _T("");
	m_bezeichnung = _T("");
	m_kabsolut = COleCurrency(0, 0);
	m_zkabsolut = COleCurrency(0, 0);
	//}}AFX_DATA_INIT
}


void COrderLZDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COrderLZDlg)
	DDX_Text(pDX, IDC_ANZEIGE, m_anzeige);
	DDX_Text(pDX, IDC_BEZEICHNUNG, m_bezeichnung);
/*	DDX_Text(pDX, IDC_KABSOLUT, m_kabsolut); */
	DDX_Text(pDX, IDC_ZKABSOLUT, m_zkabsolut);
	DDX_Check(pDX, IDC_FREESHIPPING, m_freeshipping);
	DDX_Check(pDX, IDC_DISABLE_FREESHIPPING, m_disable_freeshipping);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_STEUER, m_steuereigenschaft);
}


BEGIN_MESSAGE_MAP(COrderLZDlg, CDialog)
	//{{AFX_MSG_MAP(COrderLZDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
	ON_CBN_SELCHANGE(IDC_STEUER, onCbnSelchangeSteuer)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COrderLZDlg 

int COrderLZDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

//steuerfrei;EU mit UstID;Inland;

	m_steuereigenschaft.AddString(LZ_STEUERFREI);
	m_steuereigenschaft.AddString(LZ_USTID);
	m_steuereigenschaft.AddString(LZ_INLAND);



	CString steuer;
	int i = m_bezeichnung.Find(":",0);
	if (i > 1) { //Steuereigenschaft vorhanden
		steuer = m_bezeichnung.Left(i);
		m_steuereigenschaft.SelectString(0,steuer);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	                // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void COrderLZDlg::onCbnSelchangeSteuer() {
	CString steuer;
	int i = m_bezeichnung.Find(":",0);
	if (i > 1) { //Steuereigenschaft vorhanden
		steuer = m_bezeichnung.Left(i);
		m_bezeichnung.Replace(steuer + ":","");
	}
	int sel = m_steuereigenschaft.GetCurSel();
	if (sel == -1) return;

    CString curr;
	m_steuereigenschaft.GetLBText(sel, curr);
	m_bezeichnung = curr + ":" + m_bezeichnung;
	UpdateData(0);
}
