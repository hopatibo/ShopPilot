// FtpUtils.cpp: Implementierung der Klasse CFtpUtils.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "FtpUtils.h"
#include "Util.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CFtpUtils::CFtpUtils()
{

}

CFtpUtils::~CFtpUtils()
{

}

BOOL CFtpUtils::DoFtpCommand(CString s, CShop* shop) {
	// Initialize WinInet
    HINTERNET hSession = InternetOpen("FtpCmd Utility", 
                                      INTERNET_OPEN_TYPE_PRECONFIG, 
                                      NULL, 
                                      NULL, 
                                      0);
    // Setup connection
    HINTERNET hConnection = InternetConnect(hSession,
                                            shop->m_ftpserver, 
                                            INTERNET_DEFAULT_FTP_PORT,
                                            shop->m_username,
                                            shop->decrypt(shop->m_password),
                                            INTERNET_SERVICE_FTP,
                                            0,
                                            NULL);

    HINTERNET hResponse;  // To be used for the response info

	BOOL res = FtpCommand(hConnection, // WinInet Connection handle
                           FALSE,        // Yes, I expect a response
                           FTP_TRANSFER_TYPE_ASCII, // I'm receiving ASCII
                           s,
						   // This is the FTP command I am passing
                           0,           // No context needed
                           &hResponse); // The handle to read the response 

	InternetCloseHandle(hConnection);
    return res;
}

int CFtpUtils::CreateDirectoryExt(CString remote) {

	CString buffer = "mkdir " +  CString("\"") + remote + "\"" + "\n"; 
	return DoSFtpCommand(buffer);

}


int CFtpUtils::SetCurrentDirectoryExt(CString remote) {

	CString buffer = "cd " +  CString("\"") + remote + "\"" + "\n"; 
	return DoSFtpCommand(buffer);
}


// rekursive Funktion zum Anlegen von Verzeichnissen per FTP
int CFtpUtils::MakeFTPDir(CString path,CFtpConnection *myftpc, CShop *shop, BOOL cgidir) {
	// shop->myMsgBox(path);

    CString AStr1, AStr2;
	if (pISTOOLDOC->m_shop.m_usesftp) {
		if (SetCurrentDirectoryExt(shop->m_ftpwwwroot + "/" + path) == 0) {
			return 1; 
		}
	} else {
		if (myftpc->SetCurrentDirectory(shop->m_ftpwwwroot + "/" + path)) { //Verzeichnis existiert
			return 1; //ok
		}
	}
	int e = GetLastError();
	// CString s; s.Format("%d",e);
	// shop->myMsgBox(s + " : " + shop->m_ftpwwwroot + "/" + path);
	if (path.IsEmpty()) return 0;
	CString p = GetParentDirectory(path);
	if (MakeFTPDir(p,myftpc,shop,cgidir))  {
		if (pISTOOLDOC->m_shop.m_usesftp) {
			if(CreateDirectoryExt(shop->m_ftpwwwroot + "/" + path) != 0) {
				return 0; // Fehler
			}
		} else {
			if (!myftpc->CreateDirectory(shop->m_ftpwwwroot + "/" + path))   // nächstes Verzeichnis anlegen
			{ // shop->myMsgBox("err " + shop->m_ftpwwwroot + "/" + path);
			return 0; } // Fehler
		}
		if (cgidir  && (p.FindOneOf("/\\") < 0) ) {// letztes Verzeichnis
			if (!SetCgiDirMode(shop->m_ftpwwwroot + "/" + path,shop)) {	
				AStr1 = "Dateiattribute von ";
				AStr2 =" konnten nicht gesetzt werden";
				shop->myMsgBox(AStr1 +  path + AStr2 + "\n\nFehler: " + CFtpUtils::GetLastErrorMsg());		
			}
		}
		return 1;
	}
	return 0;
}

// Schneidet bis zum nächsten / oder \ ab
CString CFtpUtils::GetParentDirectory(CString p) {
	int i;
	for (i=p.GetLength()-1; i >= 0; --i) {
		if ((p[i] =='/') ||	(p[i] =='\\'))
			return p.Left(i);
	}
	return "";
}

void CFtpUtils::SetOptions(CInternetSession* isp) {
	isp->SetOption(INTERNET_OPTION_CONNECT_TIMEOUT,10*1000,0);  // sre 17.02.03 Zeit runter gesetzt
	isp->SetOption(INTERNET_OPTION_CONNECT_RETRIES,15,0);
	isp->SetOption(INTERNET_OPTION_DATA_SEND_TIMEOUT,10*1000,0);
	isp->SetOption(INTERNET_OPTION_RECEIVE_TIMEOUT,10*1000,0);
}

BOOL CFtpUtils::SetCgiDirMode(CString cgidir,CShop *shop) {
	CString s = "SITE chmod 777 " + cgidir;
	if (shop->m_afe >= 3) return CFtpUtils::DoFtpCommand(s,shop);
	else return TRUE;
}

BOOL CFtpUtils::SetCgiMode(CString cgifile,CShop *shop) {
   	CString s = "SITE chmod 755 " + cgifile;
 	if (shop->m_afe >= 2) return CFtpUtils::DoFtpCommand(s,shop);
 	else return TRUE;
}

//sre  neu 17.02.03
BOOL CFtpUtils::GetConnection(BOOL reconnect, CShop *shop, CInternetSession ** ppInetSession, CProgressDlg *dlg, CFtpConnection ** ppmyftpc)
{
		CString strServerName;
		CString strObject;
		INTERNET_PORT nPort;
		DWORD dwServiceType;


		if (pISTOOLDOC->m_shop.m_usesftp)
			return TRUE; //spielt bei SFTP keine Rolle

	    if (*ppInetSession && !reconnect)
			return TRUE; //Verbindung besteht noch

  		if (shop->m_ftpserver.IsEmpty()) {
				shop->myMsgBox("kein FTP-Server angegeben", MB_OK);
				return FALSE;
		}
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
			CWaitCursor cursor;	// this will automatically display a wait cursor
			try
			{
               if (*ppInetSession) {
				   if (!reconnect) {
						if (dlg) dlg->SetStatus(_T("Verbindungsfehler, versuche Wiederholung ..."));
				   } else {
						if (dlg) dlg->SetStatus(_T("Verbindung wird erneuert ..."));
				   }
                    (*ppInetSession)->Close();
		            if (reconnect) Sleep(10000);
                    delete *ppInetSession;
					if (*ppmyftpc) delete *ppmyftpc;
                }
                
                (*ppInetSession) = new CInternetSession;

				if (dlg) dlg->SetStatus(_T("Öffne FTP-Verbindung"));

				(*ppmyftpc) = (*ppInetSession)->GetFtpConnection(strServerName,
						  shop->m_username,shop->decrypt(shop->m_password),nPort,shop->ftp_passive);

    			CFtpUtils::SetOptions(*ppInetSession);
 			}
			catch (CInternetException* pEx)	{
				shop->myMsgBox("keine Verbindung möglich, \n\
Überprüfen Sie Username und Password und ob eine Online-Verbindung aufgebaut ist.\n\n" + CFtpUtils::GetLastErrorMsg(), MB_OK);
				*ppInetSession = NULL;
                *ppmyftpc = NULL;
				pEx->Delete();
				return FALSE;
			}
		} else {
			shop->myMsgBox("ungültige URL (FTP-Server)", MB_OK);
			return FALSE;
		}
		if (dlg) dlg->SetStatus( _T("Verbindung initialisiert"));
		return TRUE;  
}

int CFtpUtils::DoSFtpCommand(CString cmdln) {

	CString psftp = "\"" +  CUtil::GetProgDir() + "\\psftp.exe \"";
	CString ftpscript = "ftpscript.txt";

	CFile f;
	while(!f.Open(ftpscript, CFile::modeCreate | CFile::modeWrite)) {
		int err=GetLastError();
		if (err==32) { Sleep(200);}
		else return err;
	}

	f.Write(cmdln.GetBuffer(),cmdln.GetLength());
	f.Flush();
	f.Close();
	
	if (!CUtil::FileExists(ftpscript)) {return 4711;} //throw some error

	CString lv = psftp  + " -b " + "\"" +  ftpscript + "\"" + " -bc "  + "\"" + get_User() + "@" + get_Server() + "\"" + " -pw "  + "\"" + get_Password() + "\"";
	STARTUPINFO si;
    PROCESS_INFORMATION *ppi = new PROCESS_INFORMATION;

    ZeroMemory( &si, sizeof(si) );
    si.cb = sizeof(si);
	si.dwFlags = STARTF_USESHOWWINDOW;
	si.wShowWindow = SW_MINIMIZE;

    // Start the child process. 
    if( !CreateProcess( NULL, // No module name (use command line). 
        lv.GetBuffer(1000), // Command line. 
        NULL,             // Process handle not inheritable. 
        NULL,             // Thread handle not inheritable. 
        FALSE,            // Set handle inheritance to FALSE. 
		NULL,             // DETACHED_PROCESS, // no console. 
        NULL,             // Use parent’s environment block. 
        NULL,             // Use parent’s starting directory. 
        &si,              // Pointer to STARTUPINFO structure.
        ppi )             // Pointer to PROCESS_INFORMATION structure.
    ) 
	{
		AfxMessageBox("CreateProcess failed.\n" + lv);
		return FALSE;
	}
	else {
		// Wait until child process exits.
		WaitForSingleObject( ppi->hProcess, INFINITE );
		if (int err = GetLastError()) {
			CString s; s.Format("%d",err);
			AfxMessageBox("Some Error in psftp.exe. Errnr: " + s + "\n");
		}

		// Close process and thread handles. 
		CloseHandle( ppi->hProcess );
		CloseHandle( ppi->hThread );
		return NULL;
    }
}

int CFtpUtils::PutFileExt (CString local, CString remote, DWORD ttype) {
	return SimpleFtpTransferFileExt(local, remote, ttype);
}

int CFtpUtils::SimpleFtpTransferFileExt(CString local, CString remote, DWORD ttype) {
	if (ttype == FTP_TRANSFER_TYPE_ASCII) {
		local = ConvertToUnix(local);
	}
	CString buffer = "put " + CString("\"") +  local + "\" " + remote +  "\n"; 
	return DoSFtpCommand(buffer);
}


DWORD CFtpUtils::DownloadFileExt(
		CString strServer,
		CString strUser,
		CString strPassword,
		CString strSrcFilepath,
		CString strTargetFilepath,
		CString* pStrErrOut,
		CProgressDlg* pProgressDlg/* = NULL*/,
		int nPort/* = 21*/,
		BOOL bPassive/* = TRUE*/,
		DWORD dwTransferMode/* = FTP_TRANSFER_TYPE_ASCII*/,
		DWORD dwAccessMode/* = GENERIC_READ*/,
		BOOL bTestOnly/* = FALSE*/
	)
{

	CString buffer = "get " + strSrcFilepath + " \"" + strTargetFilepath + "\"" + "\n"; 
	return DoSFtpCommand(buffer);
}

	//return DownloadFile(strServer,strUser,strPassword,strSrcFilepath,strTargetFilepath,pStrErrOut,pProgressDlg,nPort,bPassive,dwTransferMode,dwAccessMode, bTestOnly);


/*
#define FTP_DL_OK						0
#define FTP_DL_ERR_NOT_CONNECTED		1
#define FTP_DL_ERR_SRC_NOT_FOUND		2
#define FTP_DL_ERR_SRC_NOT_OPENED		3
#define FTP_DL_ERR_SRC_TRANSFERRED		4
#define FTP_DL_ERR_TARGET_NOT_CREATED	5
#define FTP_DL_ERR_FILESIZE_DIFFERS		6
*/
DWORD CFtpUtils::DownloadFile(
		CString strServer,
		CString strUser,
		CString strPassword,
		CString strSrcFilepath,
		CString strTargetFilepath,
		CString* pStrErrOut,
		CProgressDlg* pProgressDlg/* = NULL*/,
		int nPort/* = 21*/,
		BOOL bPassive/* = TRUE*/,
		DWORD dwTransferMode/* = FTP_TRANSFER_TYPE_ASCII*/,
		DWORD dwAccessMode/* = GENERIC_READ*/,
		BOOL bTestOnly/* = FALSE*/
	)
{
   if (pISTOOLDOC->m_shop.m_usesftp) {
	   int res = DownloadFileExt(strServer,strUser,strPassword,strSrcFilepath, strTargetFilepath,
	   pStrErrOut, pProgressDlg,nPort, bPassive,dwTransferMode,dwAccessMode,bTestOnly);
	   return res;
   } else {
		*pStrErrOut = "";
		DWORD res = FTP_DL_OK;

		if (strServer.MakeLower().Find("ftp://") == 0) {
			strServer.Delete(0, 6);
		}

		// Zuerst mal eine Connection herstellen
		CInternetSession* pSession = NULL;
		CFtpConnection* pFTPC = NULL;
		try 
		{
			pSession = new CInternetSession();
			pFTPC = pSession->GetFtpConnection(strServer, strUser, strPassword, nPort, bPassive);
			CFtpUtils::SetOptions(pSession);
		}
		catch(CInternetException* pEx)
		{
			*pStrErrOut = "keine Verbindung möglich\n\nFehler: " + CFtpUtils::GetLastErrorMsg();
			if (pSession) delete pSession;
			pEx->Delete();
			return FTP_DL_ERR_NOT_CONNECTED;
		}
	

		char* buffer = NULL;
		try
		{
    		ULONGLONG nFileSize = 0;
			ULONGLONG nRead = 0;
		
			{ // Dateigrösse auf dem Server bestimmen
				CString filepath = "";
				CString filename = "";
				int nIndex = strSrcFilepath.ReverseFind('/');
				filename = strSrcFilepath;
				if (nIndex > -1) {
					filename.Delete(0, nIndex+1);
					filepath = strSrcFilepath.Left(nIndex);
				}
				pFTPC->SetCurrentDirectory(filepath);
			
				if (!bTestOnly) {
					CFtpFileFind cFind(pFTPC);
					if (cFind.FindFile(filename)) {
						cFind.FindNextFile();
						nFileSize = cFind.GetLength(); 
					} else {
						*pStrErrOut = "Quelldatei " + strSrcFilepath + " nicht vorhanden";
						res = FTP_DL_ERR_SRC_NOT_FOUND;
					}
				} else {
					// Für bTestOnly hier eine Sonderbehandlung damit auf .htaccess geprüft werden kann.
					// Dateien die mit . beginnen können scheinbar per CFtpFileFind NIE gefunden werden.
					CInternetFile* pTMP = pFTPC->OpenFile(strSrcFilepath);
					if (pTMP) {
						pTMP->Close();
					} else {
						// keine Behandlung nötig,
						// da eine Exception ausgelöst wird.
					}
				}
			}

			if ((res == FTP_DL_OK) && !bTestOnly) {
				CInternetFile* ifile = pFTPC->OpenFile(strSrcFilepath, dwAccessMode, FTP_TRANSFER_TYPE_BINARY);

				if (pProgressDlg) pProgressDlg->StepIt();
				CFile* fw = new CFile(strTargetFilepath, CFile::modeCreate | CFile::modeWrite);

				if (nFileSize > 0) {
					int steps = (int)nFileSize/NO_OF_STEPS + 1;
					int rbytes;

					buffer = new char[steps + 1024];
					do {  
						rbytes = ifile->Read(buffer,steps);
						nRead += rbytes;
				
						if (dwTransferMode == FTP_TRANSFER_TYPE_ASCII) {
							CString bufout("");
							char cLast = 0;
							for (int i = 0; i < rbytes; i++) {
								if ((buffer[i] == '\n') && (cLast != '\r')) {
									bufout += '\r';
								}
								bufout += buffer[i];
								cLast = buffer[i];
							}
							fw->Write(bufout.GetBuffer(), bufout.GetLength());
						} else {
							fw->Write(buffer,rbytes);
						}
				
						if (pProgressDlg) pProgressDlg->StepIt();
					} 
					while ( rbytes == steps);
				}
				ifile->Close();
				fw->Close();
				delete fw;

				// Anzahl heruntergeladener Bytes != abgefragte Dateigrösse
				// Da scheint was schief gelaufen zu sein.
				if (nRead < nFileSize)
				{
					CString msg = "";
					CString transferred = "";

					if (nFileSize >= (1024 * 1024)) {
						transferred.Format("%.2f / %.2f MB", nRead / (1024.*1024.), nFileSize / (1024.*1024.));
					} else if (nFileSize >= 1024) {
						transferred.Format("%.2f / %.2f KB", nRead / 1024., nFileSize / 1024.);
					} else {
						transferred.Format("%d / %d Bytes", (int)nRead, (int)nFileSize);
					}

					pStrErrOut->Format("Logfile wurde nicht korrekt übertragen (%s übertragen).", transferred);
					res = FTP_DL_ERR_FILESIZE_DIFFERS;
				}
			}

		} catch (CInternetException* ei)	{
			*pStrErrOut = "Datei kann nicht übertragen werden:\n" + strSrcFilepath + "\n\nFehler: " + CFtpUtils::GetLastErrorMsg();
			res = FTP_DL_ERR_SRC_TRANSFERRED;
			ei->Delete();
		}
		catch ( CFileException* ef )
		{
			CString err = "";
			err.Format("%d", ef->m_cause);
			*pStrErrOut = "Konnte Logfile nicht schreiben:\n" +	strTargetFilepath + "\n\nFehler: " + err;
			res = FTP_DL_ERR_TARGET_NOT_CREATED;
		}

		if (pFTPC) {
			pFTPC->Close();
			delete pFTPC;
		}
		if (pSession) {
			pSession->Close();
			delete pSession;
		}
		if (buffer) delete buffer;

		return res;
	}
}

CString CFtpUtils::GetLastErrorMsg() {
	BOOL bGotInetMsg = FALSE;
	DWORD dwErrStart = GetLastError();

	CString strRes = "";
	CString strErrMsg = "";
	CString strExtErrMsg = "";

	// Erweiterter Fehler, dann wird vom FTP-Server noch ein Meldungstext mitgegeben
	if (dwErrStart == ERROR_INTERNET_EXTENDED_ERROR) {
		DWORD dwErr = dwErrStart;
		DWORD len = 3000;
		char buf[3000];
		if (InternetGetLastResponseInfo(&dwErr, buf, &len)) strExtErrMsg = (CString)buf;
	}

	HANDLE hWininet = ::GetModuleHandle(_T("WinINet.dll"));
	if(hWininet != NULL) { 
		// Versuche Meldung von Wininet zu erhalten
		DWORD dwErr = dwErrStart;
		LPTSTR p;
		if(::FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER |
			FORMAT_MESSAGE_FROM_HMODULE,
			(LPCVOID)hWininet,
			dwErr,
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // default language
			(LPTSTR)&p,
			0,
			NULL) != 0)
		{
			strErrMsg = (CString)p;
			strErrMsg.Replace(_T("\r\n"), _T(" "));
			bGotInetMsg = TRUE;
		}
	}
	
	strRes.Format(_T("(%d) %s"), dwErrStart, strErrMsg);
	
	if (strExtErrMsg != "") {
		strRes += "\nServer meldet: " + strExtErrMsg;
	}

	return strRes;
}

int CFtpUtils::SimpleFtpTransferFile(CString local, CString remote, DWORD ttype)
{

   if (pISTOOLDOC->m_shop.m_usesftp) {
	   int res = SimpleFtpTransferFileExt(local, remote, ttype);
		return ~res;
   } else {
		BOOL reconnect = FALSE;
		CInternetSession *pInetSession = NULL;
		CFtpConnection *myftpc =  NULL;

		CIstoolDoc* pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();

		CShop *pshop = &(pdoc->m_shop);

		if (CFtpUtils::GetConnection(reconnect, pshop, &pInetSession, NULL, &myftpc)) {

			if (myftpc->PutFile(local,remote,ttype))  {
				return true;
			}
		}
		return false;
   }
}



bool CFtpUtils::isCgiTarget(CString file) {
	if (
			(file.Find(".pm") > 0) 
		|| (file.Find(".pl") > 0)
		|| (file.Find(".ipl") > 0)
		|| (file.Find(".cgi") > 0)
		|| (file.Find(".skey") > 0) // ESD Schlüsseldatei
		)
	return true;
	else 
	return false;
}


CString CFtpUtils::ConvertToUnix(CString filepath) {
	
	CStdioFile input;
	if (!input.Open(filepath, CFile::modeRead)) {
		AfxMessageBox("Open failed:" + filepath);
	};

	// Dateinamen eindeutig machen. Ende der Ursprungsdatei hinzufügen
	// Sonst wird Datei vom Virenscanner gelockt
/*	int i;
	for (i=filepath.GetLength()-1; i >= 0; --i) {
		if ((filepath[i] =='/') ||	(filepath[i] =='\\')) {
			filepath = filepath.Right(filepath.GetLength() - (i + 1));
			break;
		}
	}
*/


	CString outputfile ="_conv.conv";

    CFile output;
	while(!output.Open(outputfile, CFile::modeWrite | CFile::modeCreate )) {
		int err=GetLastError();
		if (err==32) {
			Sleep(200);
		} else {
			CString msg = GetLastErrorMsg();
			AfxMessageBox("Open failed:" + outputfile + " " + msg);
			return "";
		}
	}

    CString buf;
    while (input.ReadString(buf)) {
		buf += '\n';
		output.Write(buf,buf.GetLength()); 
	}

    input.Close();

	output.Flush();
    output.Close();
	
	return outputfile;
}