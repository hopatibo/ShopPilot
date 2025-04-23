// istool.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"

#include "MainFrm.h"
#include "istoolMView.h"
#include "TabView.h"
#include "HTMLView.h"
#include "istoolDoc.h"
#include "util.h"

#include <dos.h>
#include <direct.h>
#include "Splash.h"
#include "pilotini.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIstoolApp

BEGIN_MESSAGE_MAP(CIstoolApp, CWinApp)
	//{{AFX_MSG_MAP(CIstoolApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	// Standard print setup command
	ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CIstoolApp construction

CIstoolApp::CIstoolApp()
{
	UpdateBrowserEmulation(0); // Updaten bevor DLL's geladen sind (klappt das ?)
	// Neu seit: HTMLEditor
	m_fInitialized = FALSE;
	m_fFilterIn = FALSE;
	m_pColorMenu = new CColorMenu(ID_BGCOLOR0);
	ASSERT(m_pColorMenu);
	// Ende neu
}

// Neu seit: HTMLEditor
CIstoolApp::~CIstoolApp() {
	if (m_pColorMenu)
		delete m_pColorMenu;

    if ( m_fInitialized )
	{
        OleUninitialize();
	}

}
// Ende neu


void CIstoolApp::UpdateBrowserEmulation(int mode) {
	HKEY hkey;
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE,"SOFTWARE\\Microsoft\\Internet Explorer\\MAIN\\FeatureControl\\FEATURE_BROWSER_EMULATION",
		0,KEY_ALL_ACCESS,&hkey) == ERROR_SUCCESS) {
		//32 bit key existiert
		DWORD value = mode | 9999; //Windows Internet Explorer 9. Webpages are displayed in IE9 Standards mode, regardless of the !DOCTYPE directive.
		RegSetValueEx(hkey, "spilot.exe", 0,REG_DWORD,(BYTE*)&value,sizeof(DWORD));
		RegCloseKey(hkey);
	}
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE,"SOFTWARE\\Wow6432Node\\Microsoft\\Internet Explorer\\MAIN\\FeatureControl\\FEATURE_BROWSER_EMULATION",
		0,KEY_ALL_ACCESS,&hkey) == ERROR_SUCCESS) {
		//64 bit key existiert
		DWORD value = mode | 9999; //Windows Internet Explorer 9. Webpages are displayed in IE9 Standards mode, regardless of the !DOCTYPE directive.
		RegSetValueEx(hkey, "spilot.exe", 0,REG_DWORD,(BYTE*)&value,sizeof(DWORD));
		RegCloseKey(hkey);
	}

}

//////////////////
// Custom override to parse my own switches.
// Recognizes /ShellNew
//
void CMyCmdLineInfo::ParseParam(const char* pszParam, BOOL bFlag, BOOL bLast)
{
   if (bFlag && _stricmp(pszParam, "AutoUpdate")==0)
      my_ShellCommand += AutoUpdate;

   if (bFlag && _stricmp(pszParam, "AutoDownload")==0)
      my_ShellCommand += AutoDownload;
 
   if (bFlag && _stricmp(pszParam, "AutoSave")==0)
      my_ShellCommand += AutoSave;

   if (bFlag && _stricmp(pszParam, "AutoImport")==0)
      my_ShellCommand += AutoImport;

   if (bFlag && _stricmp(pszParam, "AutoExport")==0)
      my_ShellCommand += AutoExport;

   if (bFlag && _stricmp(pszParam, "AutoNewDB")==0)
      my_ShellCommand += AutoNewDB;

   if (bFlag && _stricmp(pszParam, "AutoImportSubcats")==0)
      my_ShellCommand += AutoImportSubcats;

   if (bFlag && _stricmp(pszParam, "AutoNoExit")==0)
      my_ShellCommand += AutoNoExit;

   if (bFlag && _stricmp(pszParam, "AutoImportUser")==0)
      my_ShellCommand += AutoImportUser;

   if (bFlag && _stricmp(pszParam, "AutoImportAddress")==0)
      my_ShellCommand += AutoImportAddress;

   if (bFlag && _stricmp(pszParam, "AutoImportKip")==0)
      my_ShellCommand += AutoImportKip;

   if (bFlag && _stricmp(pszParam, "AutoImportOrders")==0)
      my_ShellCommand += AutoImportOrder;

   if (bFlag && _stricmp(pszParam, "_BuildLocalShop")==0)
      my_ShellCommand += _BuildLocalShop;

   if (bFlag && _stricmp(pszParam, "AutoImportProfile")==0)
	   my_ShellCommand += AutoImportProfile;

   if (bFlag && _stricmp(pszParam, "_BuildOnlineShop")==0)
	   my_ShellCommand += _BuildOnlineShop;

   
   if (bFlag && _stricmp(pszParam, "AutoLock")==0)
	   my_ShellCommand += AutoLock;
   
   if (bFlag && _stricmp(pszParam, "AutoUnlock")==0)
	   my_ShellCommand += AutoUnlock;

   
   BOOL bDoParseParam = TRUE;
   if (bFlag) { // pszParam ist ein Switch: merken für weitere Parameter
	   lastSwitchName = (CString) pszParam;
   } else {		// Ansonsten erweiterte Parameter des Switches abarbeiten
		if (lastSwitchName.CompareNoCase("AutoImportProfile") == 0) {
			CString tmp;
			if (!extraParams.Lookup(AutoImportProfile, tmp)) {
				extraParams.SetAt(AutoImportProfile, (CString) pszParam);
				// aktueller Paremeter ist die iprof-Datei: nicht parsen lassen
				// Falls doch geparsed würde, würde die die iprof-Datei als
				// Projektdatei benutzt.
				bDoParseParam = FALSE;
			}
		} else if (lastSwitchName.CompareNoCase("AutoLock") == 0) {
			CString tmp;
			if (!extraParams.Lookup(AutoLock, tmp)) {
				extraParams.SetAt(AutoLock, (CString) pszParam);
				bDoParseParam = FALSE;
			}
		} else if (lastSwitchName.CompareNoCase("AutoUnlock") == 0) {
			CString tmp;
			if (!extraParams.Lookup(AutoUnlock, tmp)) {
				extraParams.SetAt(AutoUnlock, (CString) pszParam);
				bDoParseParam = FALSE;
			}
		}

   }

   if (bDoParseParam) CCommandLineInfo::ParseParam(pszParam, bFlag, bLast);
}


/////////////////////////////////////////////////////////////////////////////
// The one and only CIstoolApp object

CIstoolApp theApp;

#include "myrecentfilelist.h"
// Ctestprojekt2App Initialisierung
void CIstoolApp::LoadStdProfileSettings(UINT nMaxMRU)
/* We override the CWinApp version to make it use VIRecentFileList
 * instead of CRecentFileList.
 */
{
	//CWinApp::LoadStdProfileSettings(nMaxMRU);
	
	ASSERT_VALID(this);
	ASSERT(m_pRecentFileList == NULL);

	if (nMaxMRU != 0)
	{
		// create file MRU since nMaxMRU not zero

		// Here's the important part--overriding CRecentFileList
		m_pRecentFileList = new CMyRecentFileList(0, "Recent File List", "File%d", nMaxMRU);

		m_pRecentFileList->ReadList();
	}
	// 0 by default means not set
	m_nNumPreviewPages = GetProfileInt("Settings", "PreviewPages", 0);
}

/////////////////////////////////////////////////////////////////////////////
// CIstoolApp initialization

BOOL CIstoolApp::InitInstance()
{
    setlocale(LC_ALL, "German");
	AfxEnableControlContainer();
	{
		CCommandLineInfo cmdInfo;
		ParseCommandLine(cmdInfo);
		if (cmdInfo.m_strFileName.IsEmpty())	// Wenn mit ist-Datei als Param aufgerufen
												// KEINEN Splash Screen anzeigen
			CSplashWnd::EnableSplashScreen(cmdInfo.m_bShowSplash);
	}

	if(!AfxOleInit()){
		AfxMessageBox(_T("Ole Initialization failed"));
		return FALSE;
	}	// Standard initialization

	AfxInitRichEdit2();

	char buf[256];
	GetModuleFileName(NULL,buf,255);

	int l = strlen(buf);
    for (int s = l-1; s > 0;  --s) {
		if (buf[s] == '\\') {
			buf[s] = NULL;
			break;
		}
    }
//	AfxMessageBox(buf,MB_ICONSTOP);

	Cpilotini::InitializeINIFile(NULL);

	//m_ProgDir = Cpilotini::GetSPilotProfileString("directories","program");
	m_ProgDir = CUtil::GetProgDir();

   	// Change the extension for the default help file
    // spilot.chm
	CString strHelpFile = m_pszHelpFilePath;
	strHelpFile.Replace(".HLP", ".chm");
	free((void*)m_pszHelpFilePath);
	m_pszHelpFilePath = _tcsdup(strHelpFile);
	
	CFileStatus status;
	CString dname;
	dname = m_ProgDir + "\\..\\template"; 
    if( CFile::GetStatus( dname, status ) )   // static function
    {
        #ifdef _DEBUG
            afxDump << "Full file name = " << status.m_szFullName << "\n";
        #endif
    } else {
		AfxMessageBox("Verzeichnis" +dname + " 'template' nicht gefunden",MB_ICONSTOP);
        #ifdef _DEBUG
		#else
		return FALSE;
	    #endif
	}

	dname = m_ProgDir + "\\..\\doc"; 
    if( CFile::GetStatus( dname, status ) )   // static function
    {
        #ifdef _DEBUG
            afxDump << "Full file name = " << status.m_szFullName << "\n";
        #endif
    } else {
		AfxMessageBox("Verzeichnis 'doc' nicht gefunden",MB_ICONSTOP);
        #ifdef _DEBUG
		#else
		return FALSE;
	    #endif
	}

    CString test;
	test  = Cpilotini::GetSPilotProfileString("cgi","extension");
	if (test=="pl") CC_iboshop = "iboshop.pl";
	else CC_iboshop = "iboshop.cgi";

	LoadStdProfileSettings(10);  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	pDocTemplate = new CSingleDocTemplate(
		IDR_MAINFRAME,
		RUNTIME_CLASS(CIstoolDoc),
		RUNTIME_CLASS(CMainFrame),       // main SDI frame window
		RUNTIME_CLASS(CTabView));
	AddDocTemplate(pDocTemplate);


	
	// Enable DDE Execute open
	EnableShellOpen();
	RegisterShellFileTypes(TRUE);

	//verify if licence time run out
//	CTime at = CTime::GetCurrentTime();
//	CTime t2( 1998, 12, 30, 0, 0, 0 ); // 0:0AM 12 - 30, 1998
//	if (at > t2) {
//		AfxMessageBox("Zeitraum für die Evaluierung\ndieser Preview-Version ist abgelaufen.");
//		return FALSE;
//	}

	// find Program Directory
	
	// Parse command line for standard shell commands, DDE, file open
	CMyCmdLineInfo cmdInfo; //my own commands
	cmdInfo.my_ShellCommand=0;
	cmdInfo.lastSwitchName = "";

	ParseCommandLine(cmdInfo);

	AutoFlag = FALSE;
	if (cmdInfo.my_ShellCommand >= CMyCmdLineInfo::AutoUpdate) {
		AutoFlag = TRUE;
	}
	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo))
			return FALSE;


	// Enable drag/drop open
	m_pMainWnd->DragAcceptFiles();

	CIstoolDoc* pDoc;
	POSITION p = pDocTemplate->GetFirstDocPosition();
	pDoc = (CIstoolDoc*) pDocTemplate->GetNextDoc(p);

	if (cmdInfo.my_ShellCommand >= CMyCmdLineInfo::AutoUpdate) {
		pDoc->AutoHandler(cmdInfo.my_ShellCommand, &cmdInfo);
		if (!(cmdInfo.my_ShellCommand & CMyCmdLineInfo::AutoNoExit))
			OnAppExit();
	}
	return TRUE;
}

BOOL CIstoolApp::ProcessShellCommand(CCommandLineInfo& cmdInfo)
{
    return CWinApp::ProcessShellCommand(cmdInfo);  // let MFC do it
}

CIstoolDoc*  CIstoolApp::GetDocument() {
	POSITION p = pDocTemplate->GetFirstDocPosition();
    return ((CIstoolDoc*) pDocTemplate->GetNextDoc(p));
}



/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	CString	m_rsatext;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual BOOL OnInitDialog();
	//{{AFX_MSG(CAboutDlg)
		// No message handlers
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	m_rsatext = _T("");
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	DDX_Text(pDX, IDC_EDIT1, m_rsatext);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// App command to run the dialog
void CIstoolApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CIstoolApp commands

BOOL CAboutDlg::OnInitDialog()
{
	// CG: Folowing code is added by System Info Component
	{
	CDialog::OnInitDialog();
#ifndef _MAC
	CString strFreeDiskSpace;
	CString strFreeMemory;
	CString strFmt;
    CString strVersion;

    // Versionsnummer schreiben
    strVersion.Format("ENTERPRISE V%s\n%s", VERSION , V_DATUM);
    SetDlgItemText(IDC_VERSION, strVersion); 

	// Fill available memory
	MEMORYSTATUS MemStat;
	MemStat.dwLength = sizeof(MEMORYSTATUS);
	GlobalMemoryStatus(&MemStat);
	strFmt.LoadString(CG_IDS_PHYSICAL_MEM);
	strFreeMemory.Format(strFmt, MemStat.dwAvailPhys  / 1024L);

	//TODO: Add a static control to your About Box to receive the memory
	//      information.  Initialize the control with code like this:
	SetDlgItemText(IDC_PHYSICAL_MEM, strFreeMemory);

	// Fill disk free information
	struct _diskfree_t diskfree;
	int nDrive = _getdrive(); // use current default drive
	if (_getdiskfree(nDrive, &diskfree) == 0)
	{
		strFmt.LoadString(CG_IDS_DISK_SPACE);
		strFreeDiskSpace.Format(strFmt,
			(DWORD)diskfree.avail_clusters *
			(DWORD)diskfree.sectors_per_cluster *
			(DWORD)diskfree.bytes_per_sector / (DWORD)1024L,
			nDrive-1 + _T('A'));
	}
 	else
 		strFreeDiskSpace.LoadString(CG_IDS_DISK_SPACE_UNAVAIL);

	//TODO: Add a static control to your About Box to receive the memory
	//      information.  Initialize the control with code like this:
	SetDlgItemText(IDC_DISK_SPACE, strFreeDiskSpace);

#endif //_MAC
	}

#ifndef testbin
	GetDlgItem(IDC_TEST)->ShowWindow(FALSE);
#endif

#ifndef OL2
	GetDlgItem(IDC_OPENLICENCE)->ShowWindow(FALSE);
#endif

		m_rsatext = "\
Parts of this software derived from the RSA Data Security, Inc.\r\n\
MD5 Message-Digest Algorithm.\r\n\
\r\n\
Copyright (C) 1990-2, RSA Data Security, Inc. Created 1990.\r\n\
All rights reserved.\r\n\r\n\
RSA Data Security, Inc. makes no representations concerning either\r\n \
the merchantability of this software or the suitability of this\r\n \
software for any particular purpose. It is provided ""as is""\r\n \
without express or implied warranty of any kind.\r\n \
\r\n";

	UpdateData(FALSE);
	return TRUE;
}

BOOL CIstoolApp::PreTranslateMessage(MSG* pMsg)
{
	// CG:Die folgenden Zeilen wurde von der Komponente "Begrüßungsbildschirm" hinzugefügt.
	if (CSplashWnd::PreTranslateAppMessage(pMsg))
		return TRUE;

	return CWinApp::PreTranslateMessage(pMsg);
}

