// DatenLadenDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "DatenLadenDlg.h"
#include "istooldoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld DatenLadenDlg 


DatenLadenDlg::DatenLadenDlg(CWnd* pParent /*=NULL*/)
	: CDialog(DatenLadenDlg::IDD, pParent)
	, m_logfile(_T(""))
	, m_logfiletemp(_T(""))
	, m_localfile(_T(""))
{
	//{{AFX_DATA_INIT(DatenLadenDlg)
	m_zeilen = _T("");
	//}}AFX_DATA_INIT
	result = 0;
}


void DatenLadenDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DatenLadenDlg)
	DDX_Control(pDX, ID_LOAD_ZWIE, m_load_zwie);
	DDX_Control(pDX, ID_LOAD_LOG, m_load_log);
	DDX_Control(pDX, ID_CP_AND_LOAD_ZWIE, m_cp_and_load_zwie);
	DDX_Text(pDX, IDC_ZEILEN, m_zeilen);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_EDIT_LOGFILE, m_logfile);
	DDX_Text(pDX, IDC_EDIT_LOGFILE_TEMP, m_logfiletemp);
	DDX_Text(pDX, IDC_EDIT_LOCALFILE, m_localfile);
}


BEGIN_MESSAGE_MAP(DatenLadenDlg, CDialog)
	//{{AFX_MSG_MAP(DatenLadenDlg)
	ON_BN_CLICKED(ID_CP_AND_LOAD_ZWIE, OnCpAndLoadZwie)
	ON_BN_CLICKED(ID_LOAD_LOG, OnLoadLog)
	ON_BN_CLICKED(ID_LOAD_ZWIE, OnLoadZwie)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten DatenLadenDlg 

BOOL DatenLadenDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	b_cp_and_load_zwie.LoadBitmap(IDB_DATENLADEN1);
	b_load_log.LoadBitmap(IDB_DATENLADEN2);
	b_load_zwie.LoadBitmap(IDB_DATENLADEN3);

	m_cp_and_load_zwie.SetBitmap(HBITMAP(b_cp_and_load_zwie));
	m_load_log.SetBitmap(HBITMAP(b_load_log));
	m_load_zwie.SetBitmap(HBITMAP(b_load_zwie));

	m_logfile = pISTOOLDOC->m_shop.m_ftpwwwroot + "/" + pISTOOLDOC->m_shop.CgiOnServer + "/" + LOGFILE_SERVER;
	m_logfiletemp = pISTOOLDOC->m_shop.m_ftpwwwroot + "/" + pISTOOLDOC->m_shop.CgiOnServer + "/" + LOGFILE_SERVER_TEMP;
	m_localfile = pISTOOLDOC->m_shop.m_Catalog + "\\" + LOGFILE_ONLINEDATEN;

	UpdateData(0);
		
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void DatenLadenDlg::OnCpAndLoadZwie() 
{
	result =1;	
	CDialog::OnOK();
}

void DatenLadenDlg::OnLoadLog() 
{
	result =2;	
	CDialog::OnOK();
}

void DatenLadenDlg::OnLoadZwie() 
{
	result =3;	
	CDialog::OnOK();
}

