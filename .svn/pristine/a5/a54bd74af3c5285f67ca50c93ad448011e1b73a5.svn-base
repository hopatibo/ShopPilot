// CDShop_Dlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolDoc.h"
#include "CDShop_Dlg.h"
#include ".\cdshop_dlg.h"
#include "CDShop_OfflineUser.h"
#include "catobj.h"
#include "util.h"
#include <direct.h>


// CCDShop_Dlg-Dialogfeld
// CDEnabler Such-Tag für CDEnabler

IMPLEMENT_DYNAMIC(CCDShop_Dlg, CDialog)
CCDShop_Dlg::CCDShop_Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCDShop_Dlg::IDD, pParent)
	, m_cdimagepath(_T(""))
	, m_password_mdb(_T("C:\\A478DFKS9"))
	, m_fortschritt(_T(""))
{
	pdoc = (CIstoolDoc*) pISTOOLDOC; 
}

CCDShop_Dlg::~CCDShop_Dlg()
{
}

void CCDShop_Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_CDIMAGEPATH, m_cdimagepath);
	DDX_Text(pDX, IDC_TEMPP, m_password_mdb);
	DDX_Text(pDX, IDC_FORTSCHRITT, m_fortschritt);
}


BEGIN_MESSAGE_MAP(CCDShop_Dlg, CDialog)
	ON_BN_CLICKED(IDC_OFFLINEUSER, OnBnClickedOfflineuser)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CCDShop_Dlg-Meldungshandler
void CCDShop_Dlg::OnBnClickedOfflineuser()
{
	CCDShop_OfflineUser dlg;
	if (IDOK == dlg.DoModal()) {
	}
}




void CCDShop_Dlg::OnBnClickedOk()
{

	CString progdir;
	progdir = ((CIstoolApp*)AfxGetApp())->m_ProgDir;
	UpdateData();

	
	m_fortschritt =" Start ...";
	UpdateData(FALSE);

	CString port;
	int i = pdoc->m_shop.LocWebServer.Find(":",10);
	if (i >= 10) {
		port = pdoc->m_shop.LocWebServer.Right(pdoc->m_shop.LocWebServer.GetLength() - i - 1);
	} else port = "80";

	CWaitCursor cur;

	CString dir;
	dir = m_cdimagepath;
	// Verzeichnis anlegen, wenn nicht existiert
	if (!CUtil::DirExists(dir)) return;
    
	// Katalog und cgi-bin Variable zwischenspeichern
	// un neu setzen
	CString temp_cat  =pdoc->m_shop.CatalogOnServer;
	CString temp_cgi  =pdoc->m_shop.CgiOnServer;

	pdoc->m_shop.CatalogOnServer = "cat";
	pdoc->m_shop.CgiOnServer = "cgi-bin";

	// Scripte erzeugen dabei Connect in ibodata.pm setzen

	m_fortschritt ="Aktuellen Stand für CDEnabler erzeugen ....";
	Sleep(100);
	pdoc->OnCommonWebsite(TRUE,FALSE,TRUE);
	CWaitCursor cur2;
	UpdateData(FALSE);
	Sleep(100);

	// Variablen wieder zurücksetzen
	pdoc->m_shop.CatalogOnServer = temp_cat;
	pdoc->m_shop.CgiOnServer = temp_cgi;

	CString source;
	CString target;
	int overwritemode = OVERWRITE_ALL | TAGFILES_YES;
	BOOL askoverwrite = FALSE;

	m_fortschritt ="Projektverzeichnis kopieren ....";
	Sleep(100);

	// Projektverz. kopieren
	source = pdoc->m_shop.m_Catalog;
	target = dir + "\\catalog";
	CUtil::CopyDirRecursive(source, target, target, TRUE, &askoverwrite, &overwritemode);
	
	m_fortschritt ="Bibliotheken kopieren ....";
	UpdateData(FALSE);
	Sleep(100);

	// Dateien kopieren
	overwritemode = OVERWRITE_NONE;
	source = progdir + "\\..\\lib";
	target = dir + "\\lib";
	CUtil::CopyDirRecursive(source, target, target, TRUE, &askoverwrite, &overwritemode);

	overwritemode = OVERWRITE_NONE;
	source = progdir + "\\..\\site";
	target = dir + "\\site";
	CUtil::CopyDirRecursive(source, target, target, TRUE, &askoverwrite, &overwritemode);

	//überflüssige Dateien löschen

	m_fortschritt ="Cart Dateien löschen ....";
	UpdateData(FALSE);
	Sleep(100);

	// Cart Dateien
	CFileFind finder;
	target = dir + "\\catalog\\cart";
	BOOL bWorking = finder.FindFile(target + "\\*.*");
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		CString path=finder.GetFilePath();
		remove(path);
	}
	_rmdir(target);

	m_fortschritt ="Sonstige MDB Dateien löschen ....";
	UpdateData(FALSE);
	Sleep(100);

	// sonstige mdb
	target = dir + "\\catalog\\*.mdb";
	bWorking = finder.FindFile(target);
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		CString path=finder.GetFilePath();
		remove(path);
	}

	m_fortschritt ="Sonstige Dateien löschen ....";
	Sleep(100);

	// ist* Dateien
	target = dir + "\\catalog\\*.ist*";
	bWorking = finder.FindFile(target);
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		CString path=finder.GetFilePath();
		remove(path);
	}


	target = dir + "\\catalog\\" + LOGFILE_LIVEVIEW;
	remove(target);

	target = dir + "\\catalog\\" + LOGFILE_SERVER;
	remove(target);

	target = dir + "\\catalog\\" + LOGFILE_SERVER_TEMP;
	remove(target);

	target = dir + "\\catalog\\pilotlog.txt";
	remove(target);
	
	target = dir + "\\catalog\\catalog.dbs";
	remove(target);

	m_fortschritt ="Programmdateien kopieren ....";
	Sleep(100);

	_mkdir(dir + "\\bin");
	CopyFile(progdir + "\\perl\\bin\\perl.exe",dir + "\\perl\\bin\\perl.exe",TRUE);
	CopyFile(progdir + "\\perl\\bin\\perl520.dll",dir + "\\perl\\bin\\perl520.dll",TRUE);
	CopyFile(progdir + "\\liveview.exe",dir + "\\bin\\liveview.exe",TRUE);

	BOOL testlicence = TRUE;
	CString code = "687215";
	// falls CDStart.exe im bin Verzeichnis und nicht CDEnable.exe --> KEINE testlizenz 
	if ( CUtil::FileExists(progdir + "\\CDStart.exe") && !(CUtil::FileExists(progdir + "\\CDEnable.exe")) ) { 
		testlicence = FALSE;
		code = "14561";
	}
	if (testlicence){
		CopyFile(progdir + "\\CDEnable.exe",dir + "\\CDStart.exe",TRUE);
	} else {
		CopyFile(progdir + "\\CDStart.exe",dir + "\\CDStart.exe",TRUE);
	}

	m_fortschritt ="Startdateieen anlegen ....";
	UpdateData(FALSE);
	Sleep(100);

	CStdioFile* f = new CStdioFile(dir + "//start.bat", CFile::modeCreate | CFile::modeWrite | CFile::typeText );
	f->WriteString((CString) "@echo off\n.\\cdstart 1 liveview.exe .\\bin\\liveview.exe .\\catalog cat cgi-bin " + port + " index-cd.html " + code + " 1 0\n");
	f->Close();
	delete f;

	f = new CStdioFile(dir + "//AUTORUN.INF", CFile::modeCreate | CFile::modeWrite | CFile::typeText );
	f->WriteString((CString) "[autorun]\nopen .\\cdstart 1 liveview.exe .\\bin\\liveview.exe .\\catalog cat cgi-bin " + port + " index-cd.html "  + code + " 1 0\nicon = .\\bin\\liveview.exe,1\n");
	f->Close();
	delete f;

	// Datenbank kopieren und umbenennen
	CString mdbfile = CUtil::GetConnectMdbFile(pdoc->m_shop.m_loc_db_name,0);
	if (mdbfile != "") {
		// Relative Pfadangaben korrigieren
		if (mdbfile.Find(":\\") == -1) {
			mdbfile = pdoc->m_shop.m_Catalog + "\\" + mdbfile;
		}
	}
	if (!CopyFile(mdbfile,dir + "\\catalog\\cd.mdb",TRUE)) {
		AfxMessageBox("Konnte mdb ("+mdbfile+") nicht kopieren.");
	}

	// Indexdatei erzeugen, falls nicht vorhanden
	if (!CUtil::FileExists(dir + "\\catalog\\index-cd.html")) {
		CStdioFile* f = new CStdioFile(dir + "\\catalog\\index-cd.html", CFile::modeCreate | CFile::modeWrite | CFile::typeText );
		CString url = "http://127.0.0.1:" + port + "/cgi-bin/iboshop.cgi?show0";
		f->WriteString((CString) 
			"<html><head><meta http-equiv=\"refresh\" content=\"0; url=" + url + "\">\n<title>Start</title>\n</head>\n<body text=\"#000000\" bgcolor=\"#000066\" link=\"#0000EE\" vlink=\"#551A8B\" alink=\"#FF0000\">\n<br><br><br><br><br><br><br><br>\n<center><B><font face=\"Arial,Helvetica\"><font color=\"#FFFFFF\">Shop is loading...</font></font></b></center>\n<center><b><font face=\"Arial,Helvetica\"><font color=\"#FFFFFF\"><a href=\"" + url + "\">Click\nhere</a></font></FONT></B></center></body></html>");
		f->Close();
		delete f;
	}
	m_fortschritt ="Fertig ! Beenden Sie ShopPilot bevor Sie testen !";
	UpdateData(FALSE);
}

void CCDShop_Dlg::OnTimer(UINT nIDEvent)
{
	KillTimer(4711);
	CDialog::OnTimer(nIDEvent);
	UpdateData(FALSE);
}
