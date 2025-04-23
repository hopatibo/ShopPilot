// FtpOption1.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "FtpOption1.h"
#include "FtpTest.h"
#include "Util.h"
#include ".\ftpoption1.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CFtpOption1 


CFtpOption1::CFtpOption1() : CPropertyPage(CFtpOption1::IDD)
{
	//{{AFX_DATA_INIT(CFtpOption1)
	m_destin = -1;
	m_ftpserver = _T("");
	m_ftpwwwroot = _T("");
	m_localweb = _T("");
	m_password = _T("");
	m_username = _T("");
	m_passive = FALSE;
	m_usesftp = FALSE;
	//}}AFX_DATA_INIT
}


void CFtpOption1::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFtpOption1)
	DDX_Control(pDX, IDC_AUTOERSTELLEN, m_autoerstellen);
	DDX_Radio(pDX, IDC_DESTIN, m_destin);
	DDX_Text(pDX, IDC_FTPSERVER, m_ftpserver);
	DDX_Text(pDX, IDC_FTPWWWROOT, m_ftpwwwroot);
	DDX_Text(pDX, IDC_LOCALWEB2, m_localweb);
	DDX_Text(pDX, IDC_PASSWORD, m_password);
	DDX_Text(pDX, IDC_USERNAME, m_username);
	DDX_Check(pDX, IDC_PASSIVE, m_passive);
	DDX_Check(pDX, IDC_USESFTP, m_usesftp);

	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFtpOption1, CDialog)
	//{{AFX_MSG_MAP(CFtpOption1)
	ON_BN_CLICKED(IDTESTFTP, OnTestftp)
	ON_BN_CLICKED(IDC_DESTIN, OnDestin)
	ON_BN_CLICKED(IDC_RADIO2, OnRadio2)
	ON_EN_KILLFOCUS(IDC_LOCALWEB2, OnKillfocusLocalweb2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CFtpOption1 


void CFtpOption1::OnTestftp() 
{
	UpdateData();

	CFtpTest ft(this);
	// kann Verbindung aufgebaut werden
	if (ft.Connect())
		ft.DoModal();
}

void CFtpOption1::OnDestin() 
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
		GetDlgItem(IDC_USESFTP)->EnableWindow(FALSE);

		GetDlgItem(IDC_AUTOERSTELLEN)->EnableWindow(FALSE);
	} else {
		GetDlgItem(IDC_LOCALWEB2)->EnableWindow(FALSE);
		GetDlgItem(IDC_FTPSERVER)->EnableWindow(TRUE);
		GetDlgItem(IDC_USERNAME)->EnableWindow(TRUE);
		GetDlgItem(IDC_PASSWORD)->EnableWindow(TRUE);
		GetDlgItem(IDC_FTPWWWROOT)->EnableWindow(TRUE);
		GetDlgItem(IDTESTFTP)->EnableWindow(TRUE);
		GetDlgItem(IDC_PASSIVE)->EnableWindow(TRUE);
		GetDlgItem(IDC_USESFTP)->EnableWindow(TRUE);
		GetDlgItem(IDC_AUTOERSTELLEN)->EnableWindow(TRUE);
	}
}


BOOL CFtpOption1::OnInitDialog() 
{
	CDialog::OnInitDialog();
	UpdateData(FALSE);
	m_autoerstellen.SetCurSel(m_afe);
	OnDestin();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CFtpOption1::OnRadio2() 
{
	OnDestin();	
}

void CFtpOption1::OnKillfocusLocalweb2() 
{
	UpdateData();
	CUtil::DirExists(m_localweb);
}

void CFtpOption1::OnOk() {
    if (::IsWindow(m_hWnd)) {
        UpdateData();
        m_afe = m_autoerstellen.GetCurSel();
    }
}

BOOL CFtpOption1::OnKillActive() {
	UpdateData(TRUE);
	
	m_afe = m_autoerstellen.GetCurSel();

	return CPropertyPage::OnKillActive();
}


//----------------------------------------------------------

CFtpOption2::CFtpOption2() : CPropertyPage(CFtpOption2::IDD)
, m_bNoMD5(FALSE)
, m_nNoMD5Size(0)
{
}


void CFtpOption2::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFtpOption2)
	DDX_Check(pDX, IDC_INCR_SAVE,m_incr_save);
	DDX_Check(pDX, IDC_NOPICS, m_nopics);
	DDX_Check(pDX, IDC_NOERRMSG, m_noerrmsg);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_CHECK_NOMD5, m_bNoMD5);
	DDX_Text(pDX, IDC_EDIT_NOMD5SIZE, m_nNoMD5Size);
}


BEGIN_MESSAGE_MAP(CFtpOption2, CDialog)
	//{{AFX_MSG_MAP(CFtpOption2)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_CHECK_NOMD5, OnBnClickedCheckNomd5)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CFtpOption2 

void CFtpOption2::OnOk() {
    if (::IsWindow(m_hWnd)) {
        UpdateData();
    }
}

BOOL CFtpOption2::OnKillActive() {
	UpdateData(TRUE);
	
	return CPropertyPage::OnKillActive();
}

void CFtpOption2::OnBnClickedCheckNomd5()
{
	UpdateData();
	//GetDlgItem(IDC_EDIT_NOMD5SIZE)->EnableWindow(m_bNoMD5);
}

BOOL CFtpOption2::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	//OnBnClickedCheckNomd5();

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}
