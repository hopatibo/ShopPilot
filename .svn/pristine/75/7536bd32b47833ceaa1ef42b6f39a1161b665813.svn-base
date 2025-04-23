// FtpTest.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "FtpTest.h"
#include "FtpOption1.h"
#include "ftputils.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CFtpTest 


CFtpTest::CFtpTest(CFtpOption1 *podlg, CWnd* pParent /*=NULL*/)
	: CDialog(CFtpTest::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFtpTest)
		// HINWEIS: Der Klassen-Assistent fügt hier Elementinitialisierung ein
	//}}AFX_DATA_INIT
	mypodlg = podlg;
	myftpc = NULL;
}


void CFtpTest::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFtpTest)
	DDX_Control(pDX, IDC_TREE1, m_ftptree);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFtpTest, CDialog)
	//{{AFX_MSG_MAP(CFtpTest)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CFtpTest 





BOOL CFtpTest::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_Image.Create(IDB_FTPDIR,16,0,RGB(255,0,255));
	m_Image.SetBkColor(GetSysColor(COLOR_WINDOW) );

	m_ftptree.SetImageList(&m_Image,TVSIL_NORMAL);

	m_ftptree.PopulateTree(myftpc,mypodlg->m_ftpwwwroot);

	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CFtpTest::OnDestroy() 
{
	CDialog::OnDestroy();
	if (myftpc)	{
		delete myftpc;
		InetSession.Close();
	}
}

BOOL CFtpTest::Connect()
{

	CString strServerName;
	CString strObject;
	INTERNET_PORT nPort;
	DWORD dwServiceType;

	if (mypodlg->m_ftpserver.IsEmpty())
	{
			AfxMessageBox("kein FTP-Server angegeben", MB_OK);
			return FALSE;
	}

	if (!AfxParseURL(mypodlg->m_ftpserver, dwServiceType, strServerName, strObject, nPort))
	{
		// try adding the "ftp://" protocol
		CString strFtpURL = _T("ftp://");
		strFtpURL += mypodlg->m_ftpserver;

		if (!AfxParseURL(strFtpURL, dwServiceType, strServerName, strObject, nPort))
		{
			AfxMessageBox("ungültige URL (FTP-Server)", MB_OK);
			return FALSE;
		}
	}
	// Now open an annonymous FTP connection to the server
	if ((dwServiceType == INTERNET_SERVICE_FTP) && !strServerName.IsEmpty())
	{
		CWaitCursor cursor;	// this will automatically display a wait cursor
		try
		{
			myftpc = InetSession.GetFtpConnection(strServerName,
					  mypodlg->m_username,mypodlg->m_password,nPort,mypodlg->m_passive);
		}
		catch (CInternetException* pEx)
		{
  		// catch errors from WinINet
			//CString nr;
			//nr.Format("Windows-Fehlernummer: %d",pEx->m_dwError);
			AfxMessageBox("keine Verbindung möglich\n\nFehler: " + CFtpUtils::GetLastErrorMsg(), MB_OK);
			pEx->Delete();
			return FALSE;
		}
	}
	else
	{
		AfxMessageBox("ungültige URL (FTP-Server)", MB_OK);
		return FALSE;

	}
	return TRUE; 
}
