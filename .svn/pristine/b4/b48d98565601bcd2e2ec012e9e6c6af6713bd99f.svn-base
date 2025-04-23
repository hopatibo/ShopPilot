// OptionDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OptionDlg.h"
#include "FtpTest.h"
#include "Util.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COptionDlg 


COptionDlg::COptionDlg(CWnd* pParent /*=NULL*/)
	: CDialog(COptionDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(COptionDlg)
	m_destin = -1;
	m_ftpserver = _T("");
	m_ftpwwwroot = _T("");
	m_localweb = _T("");
	m_password = _T("");
	m_username = _T("");
	m_incr_save = FALSE;
	m_passive = FALSE;
	//}}AFX_DATA_INIT
}


void COptionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionDlg)
	DDX_Radio(pDX, IDC_DESTIN, m_destin);
	DDX_Text(pDX, IDC_FTPSERVER, m_ftpserver);
	DDX_Text(pDX, IDC_FTPWWWROOT, m_ftpwwwroot);
	DDX_Text(pDX, IDC_LOCALWEB2, m_localweb);
	DDX_Text(pDX, IDC_PASSWORD, m_password);
	DDX_Text(pDX, IDC_USERNAME, m_username);
	DDX_Check(pDX, IDC_INCR_SAVE, m_incr_save);
	DDX_Check(pDX, IDC_PASSIVE, m_passive);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COptionDlg, CDialog)
	//{{AFX_MSG_MAP(COptionDlg)
	ON_BN_CLICKED(IDTESTFTP, OnTestftp)
	ON_BN_CLICKED(IDC_DESTIN, OnDestin)
	ON_BN_CLICKED(IDC_RADIO2, OnRadio2)
	ON_EN_KILLFOCUS(IDC_LOCALWEB2, OnKillfocusLocalweb2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COptionDlg 


void COptionDlg::OnTestftp() 
{
	UpdateData();

	CFtpTest ft(this);
	// kann Verbindung aufgebaut werden
	if (ft.Connect())
		ft.DoModal();
}

void COptionDlg::OnDestin() 
{
	UpdateData();

	if (m_destin == 0) {
		GetDlgItem(IDC_LOCALWEB2)->EnableWindow(TRUE);
		GetDlgItem(IDC_FTPSERVER)->EnableWindow(FALSE);
		GetDlgItem(IDC_USERNAME)->EnableWindow(FALSE);
		GetDlgItem(IDC_PASSWORD)->EnableWindow(FALSE);
		GetDlgItem(IDC_FTPWWWROOT)->EnableWindow(FALSE);
		GetDlgItem(IDTESTFTP)->EnableWindow(FALSE);
		GetDlgItem(IDC_PASSIVE)->EnableWindow(FALSE);
	} else {
		GetDlgItem(IDC_LOCALWEB2)->EnableWindow(FALSE);
		GetDlgItem(IDC_FTPSERVER)->EnableWindow(TRUE);
		GetDlgItem(IDC_USERNAME)->EnableWindow(TRUE);
		GetDlgItem(IDC_PASSWORD)->EnableWindow(TRUE);
		GetDlgItem(IDC_FTPWWWROOT)->EnableWindow(TRUE);
		GetDlgItem(IDTESTFTP)->EnableWindow(TRUE);
		GetDlgItem(IDC_PASSIVE)->EnableWindow(TRUE);
	}
}


BOOL COptionDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	UpdateData(FALSE);
	OnDestin();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void COptionDlg::OnRadio2() 
{
	OnDestin();	
}

void COptionDlg::OnKillfocusLocalweb2() 
{
	UpdateData();
	CUtil::DirExists(m_localweb);
}
