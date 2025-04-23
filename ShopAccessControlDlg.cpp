// ShopAccessControlDlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "ShopAccessControlDlg.h"
#include ".\shopaccesscontroldlg.h"
#include "ftputils.H"
#include "istooldoc.h"
#include "staticbuilder.h"
#include "util.h"

// CShopAccessControlDlg-Dialogfeld

IMPLEMENT_DYNAMIC(CShopAccessControlDlg, CDialog)
CShopAccessControlDlg::CShopAccessControlDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CShopAccessControlDlg::IDD, pParent)
{
	m_strLockfile_dyn = pISTOOLDOC->m_shop.m_Catalog + "\\lockfile.html";
	m_strLockfile_stat = pISTOOLDOC->m_shop.m_Catalog + "\\htaccess.txt";
	m_strRemoteLockfile_dyn = pISTOOLDOC->m_shop.m_ftpwwwroot + "/" + pISTOOLDOC->m_shop.CgiOnServer + "/lockfile.lock";
	m_strRemoteLockfile_stat = pISTOOLDOC->m_shop.m_ftpwwwroot + "/" + pISTOOLDOC->m_shop.m_pStaticBuilder->getFolder() + "/.htaccess";
	m_strRemoteLockfile_stat_bak = pISTOOLDOC->m_shop.m_ftpwwwroot + "/" + pISTOOLDOC->m_shop.m_pStaticBuilder->getFolder() + "/.htaccess.lock";	
}

CShopAccessControlDlg::~CShopAccessControlDlg()
{
}

void CShopAccessControlDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CShopAccessControlDlg, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_TOGGLE_DYN, OnBnClickedBtnToggleDyn)
	ON_BN_CLICKED(IDC_BTN_TOGGLE_STAT, OnBnClickedBtnToggleStat)
	ON_BN_CLICKED(IDC_BTN_EDIT_LOCKFILE_DYN, OnBnClickedBtnEditLockfileDyn)
	ON_BN_CLICKED(IDC_BTN_EDIT_LOCKFILE_STAT, OnBnClickedBtnEditLockfileStat)
END_MESSAGE_MAP()


// CShopAccessControlDlg-Meldungshandler

void CShopAccessControlDlg::OnBnClickedOk()
{
	OnOK();
}

BOOL CShopAccessControlDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	UpdateForm();

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

BOOL CShopAccessControlDlg::IsLocked_Dyn() throw(...) {
	CString errors = "";

	DWORD dwStatus = CFtpUtils::DownloadFile(
					pISTOOLDOC->m_shop.m_ftpserver, 
					pISTOOLDOC->m_shop.m_username,
					pISTOOLDOC->m_shop.decrypt(pISTOOLDOC->m_shop.m_password),
					m_strRemoteLockfile_dyn,
					"",
					&errors, NULL, 21, 1, 
					FTP_TRANSFER_TYPE_ASCII, 
					GENERIC_READ,
					TRUE);
	switch (dwStatus) {
		case FTP_DL_OK: {
							return TRUE;
							break;
						}
		case FTP_DL_ERR_SRC_NOT_FOUND: 
		case FTP_DL_ERR_SRC_TRANSFERRED:
						{
							return FALSE;
							break;
						}
		default: {
							throw errors;
						};
	}

	return FALSE;
}

BOOL CShopAccessControlDlg::IsLocked_Stat() throw(...) {
	CString errors = "";

	DWORD dwStatus = CFtpUtils::DownloadFile(
					pISTOOLDOC->m_shop.m_ftpserver, 
					pISTOOLDOC->m_shop.m_username,
					pISTOOLDOC->m_shop.decrypt(pISTOOLDOC->m_shop.m_password),
					m_strRemoteLockfile_stat_bak,
					"",
					&errors, NULL, 21, 1, 
					FTP_TRANSFER_TYPE_ASCII, 
					GENERIC_READ,
					TRUE);
	switch (dwStatus) {
		case FTP_DL_OK: {
							return TRUE;
							break;
						}
		case FTP_DL_ERR_SRC_NOT_FOUND: 
		case FTP_DL_ERR_SRC_TRANSFERRED:
						{
							return FALSE;
							break;
						}
		default: {
							throw errors;
						};
	}

	return false;
}

void CShopAccessControlDlg::UpdateForm() {
	
	BOOL bLockedDyn = FALSE;
	BOOL bLockedStat = FALSE;

	try {
		bLockedDyn = IsLocked_Dyn();
		bLockedStat = IsLocked_Stat();
	} catch (CString err) {
		throw err; // Weiterreichen...
	}

	CString lockfile_dyn_info = "?";
	CString lockfile_stat_info = "?";
	CString lockfile_dyn_btn = "?";
	CString lockfile_stat_btn = "?";

	if (bLockedDyn) {
		lockfile_dyn_info = "gesperrt";
		lockfile_dyn_btn = "Entsperren";
	} else {
		lockfile_dyn_info = "offen";
		lockfile_dyn_btn = "Sperren";
	}
	
	if (bLockedStat) {
		lockfile_stat_info = "gesperrt";
		lockfile_stat_btn = "Entsperren";
	} else {
		lockfile_stat_info = "offen";
		lockfile_stat_btn = "Sperren";
	}

	GetDlgItem(IDC_STATUS_DYN)->SetWindowText(lockfile_dyn_info);
	GetDlgItem(IDC_STATUS_STAT)->SetWindowText(lockfile_stat_info);
	GetDlgItem(IDC_BTN_TOGGLE_DYN)->SetWindowText(lockfile_dyn_btn);
	GetDlgItem(IDC_BTN_TOGGLE_STAT)->SetWindowText(lockfile_stat_btn);

	if (!CUtil::LicenseGetStaticBuilder(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey)) {
		GetDlgItem(IDC_STATUS_STAT)->SetWindowText("*Kein SB lizenziert*");
		GetDlgItem(IDC_BTN_TOGGLE_STAT)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_EDIT_LOCKFILE_STAT)->EnableWindow(FALSE);
	}
}

/*
	Dynamischen Shop (ent)sperren

	Zum Sperren wird im cgi-bin eine Datei lockfile.lock abgelegt. Inhalt ist der HTML-Code der Hinweisseite.
	Zum Entsperren wird die Datei wieder gelöscht.
*/
void CShopAccessControlDlg::OnBnClickedBtnToggleDyn()
{
	try {
		if (SetLock_Dyn(!IsLocked_Dyn())) UpdateForm();
	} catch (CString err) {
		pISTOOLDOC->m_shop.myMsgBox(err);
	}
}

/*
	Statischen Shop (ent)sperren

	Zum Sperren wird im SB-Verz. eine .htaccess abgelegt. Falls dort vorher schon eine .htaccess lag, 
	wird diese zu .htaccess.lock umbenannt. Falls dort keine .htaccess lag, wird eine neue, leere Datei angelegt.
	Zum Entsperren wird die .htaccess gelöscht und die .htaccess.lock wieder nach .htaccess umbenannt.
*/
void CShopAccessControlDlg::OnBnClickedBtnToggleStat()
{
	try {
		if (SetLock_Stat(!IsLocked_Stat())) UpdateForm();
	} catch (CString err) {
		pISTOOLDOC->m_shop.myMsgBox(err);
	}
}

/*
	Lock-Datei für den dyn. Shop bearbeiten

	Wenn die Datei nicht existiert wird eine Standardvorlage angelegt.
*/
void CShopAccessControlDlg::OnBnClickedBtnEditLockfileDyn()
{
	CStdioFile tmp; 
	if (!tmp.Open(m_strLockfile_dyn, CFile::modeRead)) {
		tmp.Open(m_strLockfile_dyn, CFile::modeCreate | CFile::modeWrite);
		tmp.WriteString("\
			<html>\n\
				<head>\n\
					<title>Dieser Shop ist momentan geschlossen</title><style type=\"text/css\">\n\
						body {\n\
							text-align:center;\n\
							padding-top:20px;\n\
							background-color:#efefef;\n\
							font-family:Verdana, Arial, sans-serif;\n\
						}\n\
						.box {\n\
							margin-left:20%;\n\
							margin-right:20%;\n\
							width:auto;\n\
							border:1px solid gray;\n\
							border-right:2px solid gray;\n\
							border-bottom:2px solid gray;\n\
							background-color:white; }\n\
					</style>\n\
				</head>\n\
				<body>\n\
					<div class=\"box\">\n\
						<h1>Hinweis</h1>\n\
						<p>\n\
							Dieser Shop ist aufgrund von Wartungsarbeiten vorübergehend geschlossen<br>\n\
							Bitte versuchen Sie es später noch einmal.\n\
						</p>\n\
						<p>\n\
							Vielen Dank für Ihr Verständnis!\n\
						</p>\n\
					</div>\n\
				</body>\n\
			</html>"
		);
	}
	tmp.Close();

	CUtil::EditFile(m_strLockfile_dyn);
}

/*
	Lock-Datei für den stat. Shop bearbeiten

	Wenn die Datei nicht existiert wird eine Standardvorlage angelegt.
*/
void CShopAccessControlDlg::OnBnClickedBtnEditLockfileStat()
{
	CStdioFile tmp; 
	if (!tmp.Open(m_strLockfile_stat, CFile::modeRead)) {
		tmp.Open(m_strLockfile_stat, CFile::modeCreate | CFile::modeWrite);
		tmp.WriteString("\
RewriteEngine On\n\n\
RewriteRule ^ /" + pISTOOLDOC->m_shop.CgiOnServer + "/iboshop.cgi?show0 [R=302]\n"
		);
	}
	tmp.Close();

	CUtil::EditFile(m_strLockfile_stat);
}

BOOL CShopAccessControlDlg::SetLock_Dyn(BOOL bLock/* = TRUE*/) throw (...) {
	BOOL bError = FALSE;
	CString strThrow = "";

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(m_strLockfile_dyn, &FindFileData);
	if (hFind == INVALID_HANDLE_VALUE) {
		pISTOOLDOC->m_shop.myMsgBox("Die Hinweisseite wurde noch nicht erstellt.\nKlicken Sie zunächst auf 'Hinweisseite bearbeiten'.");
		return FALSE;
	} else FindClose(hFind);

	if (bLock == IsLocked_Dyn()) { return TRUE; }

	CString  strServer = pISTOOLDOC->m_shop.m_ftpserver;
	if (strServer.MakeLower().Find("ftp://") == 0) {
		strServer.Delete(0, 6);
	}

	HINTERNET hSession = InternetOpen("FtpCmd Utility", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
	HINTERNET hConnection = InternetConnect(hSession,
												strServer, 
												INTERNET_DEFAULT_FTP_PORT,
												pISTOOLDOC->m_shop.m_username,
												pISTOOLDOC->m_shop.decrypt(pISTOOLDOC->m_shop.m_password),
												INTERNET_SERVICE_FTP,
												0,
												NULL);
	if (!hConnection) {
		strThrow = "Keine Verbindung zum Server möglich.\n\nFehler: " + CFtpUtils::GetLastErrorMsg();
	} else {
		if (!bLock) {
			// Entsperren
			if (!FtpDeleteFile(hConnection, m_strRemoteLockfile_dyn)) {
				CString strIneterr = CFtpUtils::GetLastErrorMsg();
				strThrow = "Die Datei\n"+m_strRemoteLockfile_dyn+"\nkonnte nicht gelöscht werden.\n\nFehler: " + CFtpUtils::GetLastErrorMsg();
				bError = TRUE;
			}
		} else {
			// Sperren
			if (!FtpPutFile(hConnection, m_strLockfile_dyn, m_strRemoteLockfile_dyn, FTP_TRANSFER_TYPE_ASCII, NULL)) {
				CString strIneterr = CFtpUtils::GetLastErrorMsg();
				strThrow = "Die Datei\n" + m_strLockfile_dyn + "\nkonnte nicht nach\n" + m_strRemoteLockfile_dyn + "\nkopiert werden.\n\nFehler: " + CFtpUtils::GetLastErrorMsg();
				bError = TRUE;
			}
		}

		InternetCloseHandle(hConnection);
	}


	if (bError) throw strThrow;

	return TRUE;
}

BOOL CShopAccessControlDlg::SetLock_Stat(BOOL bLock/* = TRUE*/) throw (...) {
	BOOL bError = FALSE;
	CString strThrow = "";

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(m_strLockfile_stat, &FindFileData);
	if (hFind == INVALID_HANDLE_VALUE) {
		pISTOOLDOC->m_shop.myMsgBox("Die Weiterleitungen wurden noch nicht eingerichtet.\nKlicken Sie zunächst auf 'Weiterleitungen bearbeiten'.");
		return FALSE;
	} else FindClose(hFind);
	
	if (bLock == IsLocked_Stat()) { return TRUE; }

	CString  strServer = pISTOOLDOC->m_shop.m_ftpserver;
	if (strServer.MakeLower().Find("ftp://") == 0) {
		strServer.Delete(0, 6);
	}


	HINTERNET hSession = InternetOpen("FtpCmd Utility", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
	HINTERNET hConnection = InternetConnect(hSession,
												strServer, 
												INTERNET_DEFAULT_FTP_PORT,
												pISTOOLDOC->m_shop.m_username,
												pISTOOLDOC->m_shop.decrypt(pISTOOLDOC->m_shop.m_password),
												INTERNET_SERVICE_FTP,
												0,
												NULL);
	if (!hConnection) {
		strThrow = "Keine Verbindung zum Server möglich.\n\nFehler: " + CFtpUtils::GetLastErrorMsg();
	} else {
		if (!bLock) {
			// Entsperren
			if (!FtpDeleteFile(hConnection, m_strRemoteLockfile_stat)) {
				strThrow = "Die Datei\n"+m_strRemoteLockfile_stat+"\nkonnte nicht gelöscht werden.\n\nFehler: " + CFtpUtils::GetLastErrorMsg();
				bError = TRUE;
			} else {
				if (!FtpRenameFile(hConnection, m_strRemoteLockfile_stat_bak, m_strRemoteLockfile_stat)) {
					strThrow = "Die Sicherungskopie der alten .htaccess konnte nicht wieder eingespielt werden.\n\nFehler: " + CFtpUtils::GetLastErrorMsg();
					bError = TRUE;
				}
			}
		} else {
			// Sperren
			WIN32_FIND_DATA lpFind;
			if (FtpFindFirstFile(hConnection, m_strRemoteLockfile_stat, &lpFind, 0, NULL)) {
				if (!FtpRenameFile(hConnection, m_strRemoteLockfile_stat, m_strRemoteLockfile_stat_bak)) {
					strThrow = "Die Sicherungskopie der .htaccess konnte nicht angelegt werden.\n\nFehler: " + CFtpUtils::GetLastErrorMsg();	
					bError = TRUE;
				}
			} else {
				// Falls keine .htaccess existierte hier eine leere anlegen,
				// da die .htaccess.lock existieren MUSS, wenn der Shop gesperrt ist.
				HINTERNET hWrite = FtpOpenFile(hConnection, m_strRemoteLockfile_stat_bak, GENERIC_WRITE, FTP_TRANSFER_TYPE_ASCII, NULL);
				if (!hWrite) {
					strThrow = "Konnte\n" + m_strRemoteLockfile_stat_bak + "\nnicht anlegen\n\nFehler: " + CFtpUtils::GetLastErrorMsg();
					bError = TRUE;
				} else {
					InternetCloseHandle(hWrite);
				}
			}
			
			if (!bError) {
				if (!FtpPutFile(hConnection, m_strLockfile_stat, m_strRemoteLockfile_stat, FTP_TRANSFER_TYPE_ASCII, NULL)) {
					strThrow = "Die Datei\n" + m_strLockfile_stat + "\nkonnte nicht nach\n" + m_strRemoteLockfile_stat + "\nkopiert werden.\n\nFehler: " + CFtpUtils::GetLastErrorMsg();
					bError = TRUE;
				}
			}
			
		}

		InternetCloseHandle(hConnection);
	}

	if (bError) throw strThrow;
	
	return TRUE;
}