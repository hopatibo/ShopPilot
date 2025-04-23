// SBuilderDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "shop.h"
#include "istooldoc.h"
#include "htmlview.h"
#include "util.h"
#include "FTPUtils.h"

#include "SBuilderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSBuilderDlg 

CSBuilderDlg::CSBuilderDlg(CIstoolDoc *mydoc, CWnd* pParent /*=NULL*/)
	: CDialog(CSBuilderDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSBuilderDlg)
	m_autosbuild = FALSE;
	m_verzeichnis = _T("");
	m_seiten_nr = 0;
	m_linkliste = FALSE;
	m_index_folder = _T("");
	m_autoindex2 = FALSE;
	//}}AFX_DATA_INIT
	pdoc = mydoc;
	shop = &(pdoc->m_shop);
}



void CSBuilderDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSBuilderDlg)
	DDX_Check(pDX, IDC_AUTOSBUILD, m_autosbuild);
	DDX_Text(pDX, IDC_VERZEICHNS, m_verzeichnis);
	DDX_Text(pDX, IDC_SEITEN_NR, m_seiten_nr);
	DDV_MinMaxLong(pDX, m_seiten_nr, 0, 1400000000);
	DDX_Check(pDX, IDC_SBUILD_LINKLISTE, m_linkliste);
	DDX_Text(pDX, IDC_VERZEICHNIS_I, m_index_folder);
	DDX_Check(pDX, IDC_AUTOINDEX2, m_autoindex2);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSBuilderDlg, CDialog)
	//{{AFX_MSG_MAP(CSBuilderDlg)
	ON_BN_CLICKED(IDC_AUTOINDEX2, OnAutoindex2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSBuilderDlg 


void CSBuilderDlg::StartSB() {
	if (!CheckVerzeichnis()) 
		return;
	if (!SetupStatDir()) {
		return;
	}
	DoCmd();
}


BOOL CSBuilderDlg::CheckVerzeichnis() {
	if (m_verzeichnis.IsEmpty())  {
		AfxMessageBox("Bitte geben Sie ein Verzeichnis an, in dem die erzeugten Dateien\n\
auf dem Server abgelegt werden sollen.");
		return FALSE;
	}
	return TRUE;
}


BOOL CSBuilderDlg::DoCmd()
{
	CWaitCursor cursor;	// this will automatically display a wait cursor
	CString bytes;
	CString doc;
	CString key;
	key.Format("%d",CUtil::GetOldLicenseKey(pdoc->m_shop.WebServer,pdoc->m_shop.LicenseKey)/31917);
	if (pdoc->m_shop.CgiOnSrvAlias.IsEmpty()) {
		doc = pdoc->m_shop.WebServer + "/"
			+ pdoc->m_shop.CgiOnServer + "/" + CC_iboshop + "?sbuild,"
			+ key;
	} else {
		doc = pdoc->m_shop.WebServer + "/"
			+ pdoc->m_shop.CgiOnSrvAlias + "/" + CC_iboshop + "?sbuild,"
			+ key;
	}
	pdoc->m_pHTMLView->navigate(doc);

	return TRUE;
}

BOOL CSBuilderDlg::SetupStatDir() 
{
	CString strServerName;
	CString strObject;
	INTERNET_PORT nPort;
	DWORD dwServiceType;

	CInternetSession InetSession;
	CFtpConnection *myftpc = NULL;
 
	CString testfile = shop->m_Catalog + "\\" + "_test"; //dummy file

	CWaitCursor cursor;	// this will automatically display a wait cursor

	if (!AfxParseURL(shop->m_ftpserver, dwServiceType, strServerName, strObject, nPort))
	{
		// try adding the "ftp://" protocol
		CString strFtpURL = _T("ftp://");
		strFtpURL += shop->m_ftpserver;

		if (!AfxParseURL(strFtpURL, dwServiceType, strServerName, strObject, nPort)) {	
			shop->myMsgBox("ungültige URL (FTP-Server)", MB_OK);
			return FALSE;
		}
	}
	if ((dwServiceType == INTERNET_SERVICE_FTP) && !strServerName.IsEmpty())
	{
		try
			{
			myftpc = InetSession.GetFtpConnection(strServerName,
					  shop->m_username,shop->decrypt(shop->m_password),nPort,shop->ftp_passive);
				CFtpUtils::SetOptions(&InetSession);
		}
		catch (CInternetException* pEx)	{
			CString nr;
			nr.Format("Windows-Fehlernummer: %d",pEx->m_dwError);
			shop->myMsgBox("keine Verbindung möglich \n" + nr, MB_OK);
			goto abort;
		}


		CFile *mytestfile = new CFile(testfile,CFile::modeCreate | CFile::modeWrite);
		mytestfile->Write( "abc",3);
		mytestfile->Close();

		// Datei zum Testen übertragen
		myftpc->SetCurrentDirectory(shop->m_ftpwwwroot); // in root wechseln
		if (!myftpc->PutFile(testfile,m_verzeichnis + "/" + "test.txt",FTP_TRANSFER_TYPE_ASCII))
		{
			int e = GetLastError();
			CString adde;
			if (e==12003) {
                int verz_anlegen = FALSE;
                if (shop->m_afe == 0) { //  nachfragen! Bei m_afe > 0 werden Verzeichnisse automatisch angelegt
					verz_anlegen = shop->myMsgBox("Das Verzeichnis existiert noch nicht\n"
					+ (CString)"Soll ShopPilot versuchen, das Verzeichnis anzulegen ?\n\n",
					MB_YESNO|MB_ICONQUESTION);
                }
                else
                {
                    verz_anlegen = IDYES;  // über Option bereits festgelegt, dass Verzeichnisse automatisch angelegt werden sollen
                }
                if (verz_anlegen == IDYES) {
                    if (CFtpUtils::MakeFTPDir(m_verzeichnis,myftpc,shop)) { //anlegen versuchen
					    CString s = "SITE chmod 777 " + shop->m_ftpwwwroot + "/" + m_verzeichnis;
					    CFtpUtils::DoFtpCommand(s,shop); //attribute setzen
                    }
                    else {
                        shop->myMsgBox("Das Anlegen des Verzeichnisses " + m_verzeichnis
                            + " auf dem Server ist misslungen!\n"
                            ,MB_OK|MB_ICONEXCLAMATION);
                        goto abort;
                    }
				}
                else
                    goto abort;
			}
		}
	}
	if (myftpc)	{
		delete myftpc;
		InetSession.Close();
        return TRUE;
    }

abort:
	if (myftpc)	{
		delete myftpc;
		InetSession.Close();
	}
	return FALSE;
}




BOOL CSBuilderDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_verzeichnis = shop->m_sb_folder;
	if (m_verzeichnis.IsEmpty())
		m_verzeichnis = shop->CatalogOnServer + "_s";
	m_autosbuild   = shop->m_sb_auto;
    m_linkliste    = shop->m_sb_linkliste;
    m_seiten_nr    = shop->m_sb_index_seiten_nr;
    m_autoindex2   = shop->m_sb_autoindex2;
    m_index_folder = shop->m_sb_index_folder;

	UpdateData(FALSE);
    OnAutoindex2();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CSBuilderDlg::OnOK() 
{
	UpdateData();
	if (CheckVerzeichnis())	{
		shop->m_sb_folder = m_verzeichnis ;
		shop->m_sb_auto = m_autosbuild ;
        shop->m_sb_linkliste = m_linkliste;
        shop->m_sb_index_seiten_nr = m_seiten_nr;
        shop->m_sb_autoindex2 = m_autoindex2;
        shop->m_sb_index_folder = m_index_folder;
		CDialog::OnOK();
	}
}

void CSBuilderDlg::OnAutoindex2() 
{
	UpdateData();

	if (m_autoindex2) {
		GetDlgItem(IDC_VERZEICHNIS_I)->EnableWindow(TRUE);
	} else {
		GetDlgItem(IDC_VERZEICHNIS_I)->EnableWindow(FALSE);
	}

}
