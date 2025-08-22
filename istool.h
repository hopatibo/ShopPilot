// istool.h : main header file for the ISTOOL application
//

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif
#ifndef ISTOOL_H_
#define ISTOOL_H_
#include "resource.h"       // main symbols
#include <locale.h>
// Neu seit: HTMLEditor
#include "HTMLEditor\crtopt.h"
#include "HTMLEditor\colorlis.h"
// Ende neu

#define _ALLOW_RTCc_IN_STL

typedef struct _TToolbarStates {
	BOOL	HTMLToolbar;
	BOOL	Statusleiste;
	BOOL	MainToolbar;
} TToolbarStates;
/////////////////////////////////////////////////////////////////////////////
// CIstoolApp:
// See istool.cpp for the implementation of this class
//
class CIstoolDoc;

class CIstoolApp : public CWinApp
{
public:
	TToolbarStates		m_toolbarStates;
	void LoadStdProfileSettings(UINT nMaxMRU);

	void UpdateBrowserEmulation(int mode);

	// Neu seit: HTMLEditor
	CIstoolApp::~CIstoolApp();
	BOOL m_fInitialized;
	CString m_strPath;
	BOOL	m_fFilterIn;
	CColorMenu* m_pColorMenu;
	CCEditOptions& GetOptions() {
		return m_options;
	};
	CCEditOptions	m_options;
	// Ende neu

	CString m_ProgDir;
	int DocVersion;

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	CSingleDocTemplate* pDocTemplate;
	CIstoolDoc* GetDocument();
	
	CIstoolApp();

	CDialogBar  *m_wndDlgBar;

// Overrides
    BOOL ProcessShellCommand(CCommandLineInfo& rCmdInfo);
	BOOL AutoFlag; 

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CIstoolApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CIstoolApp)
	afx_msg void OnAppAbout();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


//////////////////
// Custom class to parse command line switches.
// To parse your own switches, just override 
// CCommandLineInfo::ParseParam.
class CMyCmdLineInfo : public CCommandLineInfo {
public:
	virtual void ParseParam(const char* pszParam, BOOL bFlag, BOOL bLast);
	enum { AutoUpdate	 =128,
		   AutoDownload	 =256,
		   AutoSave		 =512,
		   AutoImport	 =1024,
		   AutoExport	 =2048,
		   AutoNewDB	 =4096,
		   AutoImportSubcats =8192,
		   AutoNoExit	 =16384,
		   AutoImportUser = 16384*2, 
		   AutoImportOrder = 16384*4,
		   _BuildLocalShop = 16384*8,
		   AutoImportProfile = 16384*16,
		   _BuildOnlineShop = 16384*32,
		   AutoLock = 16384*64,
		   AutoUnlock = 16384*128,
		   AutoImportAddress = 16384*256,
		   AutoImportKip = 16384*512 
	};
	int my_ShellCommand;
	CString lastSwitchName;
	// Enthält zu den Switches gehörende Zusatzparameter
	CMap<int, int, CString, CString> extraParams;
};


/////////////////////////////////////////////////////////////////////////////
#endif