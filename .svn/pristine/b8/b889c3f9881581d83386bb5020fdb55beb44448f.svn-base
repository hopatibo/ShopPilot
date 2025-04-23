// datenbank_Config_dlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "shop.h"
#include "Datenbank_Config_dlg.h"
#include "filedialogs.h"
#include "Datenban_Config_Ext_Dlg.h"
#include "util.h"

// CDatenbank_Config_dlg-Dialogfeld

IMPLEMENT_DYNAMIC(CDatenbank_Config_dlg, CDialog)
CDatenbank_Config_dlg::CDatenbank_Config_dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDatenbank_Config_dlg::IDD, pParent)
	, m_dbname(_T(""))
	, m_dbuser(_T(""))
	, m_dbpassword(_T(""))
	, m_ODBC(FALSE)
	, m_mdbfile(_T(""))
{
	m_db_vend = 0;
}

CDatenbank_Config_dlg::~CDatenbank_Config_dlg()
{
}

void CDatenbank_Config_dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_DBNAME, m_dbname);
	DDX_Text(pDX, IDC_DBUSER, m_dbuser);
	DDX_Text(pDX, IDC_DBPASSWORD, m_dbpassword);
	DDX_Radio(pDX, IDC_ODBC, m_ODBC);
	DDX_Text(pDX, IDC_DSNSTR, m_dsnstr);
	DDX_Control(pDX, IDC_DRIVER, ctldrivers);
	DDX_Text(pDX, IDC_MDBFILE, m_mdbfile);
}


BEGIN_MESSAGE_MAP(CDatenbank_Config_dlg, CDialog)
	ON_BN_CLICKED(IDC_ODBC, OnBnClickedOdbc)
	ON_BN_CLICKED(IDC_SELECT, OnBnClickedSelect)
	ON_BN_CLICKED(IDC_SELECT2, OnBnClickedSelect2)
	ON_BN_CLICKED(IDC_ODBC2, OnBnClickedOdbc2)
	ON_BN_CLICKED(IDC_ODBC3, OnBnClickedOdbc3)
	ON_CBN_SELCHANGE(IDC_DRIVER, OnCbnSelchangeDriver)
	ON_BN_CLICKED(IDC_DSNBEARBEITEN, OnBnClickedDsnbearbeiten)
END_MESSAGE_MAP()


// CDatenbank_Config_dlg-Meldungshandler

void CDatenbank_Config_dlg::OnBnClickedOdbc()
{
	UpdateData();
	
	if (m_ODBC == 0) {
		GetDlgItem(IDC_SELECT)->EnableWindow(TRUE);
		GetDlgItem(IDC_SELECT2)->EnableWindow(FALSE);
		GetDlgItem(IDC_DBNAME)->EnableWindow(FALSE);
		GetDlgItem(IDC_DBUSER)->EnableWindow(FALSE);
		GetDlgItem(IDC_DBPASSWORD)->EnableWindow(FALSE);
		GetDlgItem(IDC_DRIVER)->EnableWindow(FALSE);
		GetDlgItem(IDC_MDBFILE)->EnableWindow(FALSE);
	}
	if (m_ODBC == 1) {
		GetDlgItem(IDC_SELECT)->EnableWindow(FALSE);
		GetDlgItem(IDC_SELECT2)->EnableWindow(TRUE);
		GetDlgItem(IDC_DBNAME)->EnableWindow(FALSE);
		GetDlgItem(IDC_DBUSER)->EnableWindow(FALSE);
		GetDlgItem(IDC_DBPASSWORD)->EnableWindow(FALSE);
		GetDlgItem(IDC_DRIVER)->EnableWindow(TRUE);
		GetDlgItem(IDC_DRIVER)->EnableWindow(TRUE);
	}
	if (m_ODBC == 2) {
		GetDlgItem(IDC_SELECT)->EnableWindow(FALSE);
		GetDlgItem(IDC_SELECT2)->EnableWindow(FALSE);
		GetDlgItem(IDC_DBNAME)->EnableWindow(TRUE);
		GetDlgItem(IDC_DBUSER)->EnableWindow(TRUE);
		GetDlgItem(IDC_DBPASSWORD)->EnableWindow(TRUE);
		GetDlgItem(IDC_DRIVER)->EnableWindow(FALSE);
		GetDlgItem(IDC_MDBFILE)->EnableWindow(FALSE);
	}
}
void CDatenbank_Config_dlg::OnBnClickedSelect()
{
	CDBDef m_Database;
	CString olddsn = m_dsnstrinklpass; // Alten Connect-String für den Fehlerfall sichern.
	if (m_Database.Open(NULL,FALSE,FALSE)) {
		m_dsnstrinklpass = m_Database.GetConnectEx(); 
		
		// Infos zur Datenquelle per ODBC-API auslesen.
		char bufDriver[256]; // zb myodbc3.dll || myodbc5.dll
		SQLSMALLINT nReadChars = 0;

		BOOL bStoreNewDSNString = TRUE;

		try {
			// Driver per ODBC-API auslesen (zb myodbc3.dll o. myodbc5.dll)
			SQLRETURN ret = SQLGetInfo((SQLHDBC)m_Database.m_hdbc, SQL_DRIVER_NAME, (SQLPOINTER)bufDriver, 256, &nReadChars);
			if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) 
				throw ret;
			
			/**
				Sonderbehandlung MyODBC Version 5

				Ab myodbc5 enthält der Connect-Str lediglich den Namen der ODBC-Datenquelle.
				(ZB ODBC;DSN=local_mysql_server_51;)
				Alle anderen Parameter (DATABASE, SERVER, PORT, UID und PWD) werden nicht zurückgegeben.
				Da die Parameter aber für die Scripte benötigt werden, 
				werden sie aus der Registry gelesen und daraus dann ein Driver-Connect-String erstellt.
			*/
			if (CString(bufDriver) == "myodbc5.dll") {
				// Benutzer-DSN: HKEY_USERS\S-1-5-21-795779316-3419727621-1792971498-1002\Software\ODBC\ODBC.INI\ODBC Data Sources
				// System-DSN: HKEY_LOCAL_MACHINE\SOFTWARE\ODBC\ODBC.INI\ODBC Data Sources
				CString dsn = "";
				int pos = m_dsnstrinklpass.Find("DSN=");
				if (pos == -1) throw 0;

				for (int i = pos+4; i < m_dsnstrinklpass.GetLength(); i++) {
					char c = m_dsnstrinklpass.GetAt(i);
					if (c == ';') break;
					dsn += c;
				}

				DWORD dwType = 0;
				char bufDATABASE[255];
				char bufSERVER[255];
				char bufPORT[255];
				char bufUID[255];
				char bufPWD[255];
				char bufDRIVER[255];
				DWORD bufSize = 255;
				LONG res = 0;

				HUSKEY handle;

				// Parameter auslesen
				res = SHRegOpenUSKey("Software\\ODBC\\ODBC.INI\\" + dsn, KEY_READ, NULL, &handle, FALSE);
				if (res != ERROR_SUCCESS) throw res;
				res |= SHRegQueryUSValue(handle, "SERVER", &dwType, bufSERVER, &bufSize, FALSE, NULL, 0); bufSize=255;
				res |= SHRegQueryUSValue(handle, "DATABASE", &dwType, bufDATABASE, &bufSize, FALSE, NULL, 0); bufSize=255;
				res |= SHRegQueryUSValue(handle, "PORT", &dwType, bufPORT, &bufSize, FALSE, NULL, 0); bufSize=255;
				res |= SHRegQueryUSValue(handle, "UID", &dwType, bufUID, &bufSize, FALSE, NULL, 0); bufSize=255;
				res |= SHRegQueryUSValue(handle, "PWD", &dwType, bufPWD, &bufSize, FALSE, NULL, 0); bufSize=255;
				SHRegCloseUSKey(handle);
				if (res != ERROR_SUCCESS) throw res;

				// Wert für DRIVER={...}; aus Registry lesen, da das festlegt, welche DLL benutzt wird.
				res = SHRegOpenUSKey("Software\\ODBC\\ODBC.INI\\ODBC Data Sources", KEY_READ, NULL, &handle, FALSE);
				if (res != ERROR_SUCCESS) throw res;
				res = SHRegQueryUSValue(handle, dsn, &dwType, bufDRIVER, &bufSize, FALSE, NULL, 0); bufSize=255;
				if (res != ERROR_SUCCESS) throw res;
				SHRegCloseUSKey(handle);

				// Connect-String bilden
				m_dsnstrinklpass += "SERVER="+CString(bufSERVER)+";";
				m_dsnstrinklpass += "PORT="+CString(bufPORT)+";";
				m_dsnstrinklpass += "UID="+CString(bufUID)+";";
				m_dsnstrinklpass += "PWD="+CString(bufPWD)+";";
				m_dsnstrinklpass += "DATABASE="+CString(bufDATABASE)+";";
				
				// ODBC muss raus aus dem Connectstring, sonst wird später der String wieder gekürzt.
				// Deshalb hier in Driver!-Connect-Str umwandeln.
				{
					int i = 0;
					CString odbc = m_dsnstrinklpass.Tokenize(";", i);
					if (odbc == "ODBC") {
						m_dsnstrinklpass = m_dsnstrinklpass.Right(m_dsnstrinklpass.GetLength()- i);
						CIstoolDoc *pdoc = pISTOOLDOC;
						m_dsnstrinklpass = "DRIVER={" + CString(bufDRIVER) + "};" + m_dsnstrinklpass;
					}
				}

				bStoreNewDSNString = TRUE;
			}
		} catch (long error) {
			// Irgendow ist ein Fehler aufgetreten...
			// Connect-String zurücksetzen und abbruch.
			CString errmsg = "Datenquelleninformationen konnten nicht ausgelesen werden!";
			if (error) {
				LPVOID lpMsgBuf;
				if (FormatMessage( 
					FORMAT_MESSAGE_ALLOCATE_BUFFER | 
					FORMAT_MESSAGE_FROM_SYSTEM | 
					FORMAT_MESSAGE_IGNORE_INSERTS,
					NULL,
					error,
					MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
					(LPTSTR) &lpMsgBuf,
					0,
					NULL ))
				{
					errmsg += "\nFehler: " + (CString((char*)lpMsgBuf));
				}
			}
			AfxMessageBox(errmsg);
			bStoreNewDSNString = FALSE;
			m_dsnstrinklpass = olddsn;
		}

		if (bStoreNewDSNString) {
			m_dsnstr = CUtil::ReplaceDBPWD(m_dsnstrinklpass);
			UpdateData(FALSE);
		}
		m_Database.Close();

	}
}

void CDatenbank_Config_dlg::OnBnClickedSelect2()
{
	CFileDialogs fd;
	fd.DoDlgMdb("",&m_mdbfile);
	UpdateData(FALSE);
}

void CDatenbank_Config_dlg::OnBnClickedOdbc2()
{
	OnBnClickedOdbc();
}

void CDatenbank_Config_dlg::OnBnClickedOdbc3()
{
	OnBnClickedOdbc();
}

#include <odbcinst.h>

BOOL CDatenbank_Config_dlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	char buffer[8000];
	unsigned short count;

	::SQLGetInstalledDrivers(buffer,8000,&count);
	int select = 0;	
	int k,s;
	for (k = 0; k <= count;) {
		CString name;
		for(s = k; buffer[s] != NULL; ++s) {
			name += buffer[s];
		}

		int i = ctldrivers.AddString(name);
		if (name == m_driver) select = i; 
		k=s+1;
	}
	ctldrivers.SetCurSel(select);

	OnBnClickedOdbc();

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CDatenbank_Config_dlg::OnCbnSelchangeDriver()
{
	int id = ctldrivers.GetCurSel();
	if (id >= 0) {
		ctldrivers.GetLBText(id,m_driver);
	}
}


void CDatenbank_Config_dlg::OnBnClickedDsnbearbeiten()
{
	CDatenban_Config_Ext_Dlg dlg;
	dlg.m_dsnstr = m_dsnstrinklpass;
	if (IDOK == dlg.DoModal()) {
		m_dsnstrinklpass = dlg.m_dsnstr;
		m_dsnstr = CUtil::ReplaceDBPWD(m_dsnstrinklpass);
	}
	UpdateData(FALSE);
}