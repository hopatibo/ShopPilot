// FtpUtils.h: Schnittstelle für die Klasse CFtpUtils.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_FTPUTILS_H__90694B38_3323_4178_9F81_36A25303F63C__INCLUDED_)
#define AFX_FTPUTILS_H__90694B38_3323_4178_9F81_36A25303F63C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"
#include "ProgDlg.h"
#include "shop.h"
#include "istool.h"
#include "istooldoc.h"


class CShop;
class CProgressDlg;

#define FTP_DL_OK						0
#define FTP_DL_ERR_NOT_CONNECTED		1
#define FTP_DL_ERR_SRC_NOT_FOUND		2
#define FTP_DL_ERR_SRC_NOT_OPENED		3
#define FTP_DL_ERR_SRC_TRANSFERRED		4
#define FTP_DL_ERR_TARGET_NOT_CREATED	5
#define FTP_DL_ERR_FILESIZE_DIFFERS		6

#define NO_OF_STEPS	16;

class CFtpUtils  
{
public:
	CFtpUtils();
	virtual ~CFtpUtils();

	static CString get_Server() {return pISTOOLDOC->m_shop.m_ftpserver;};
	static CString get_User() {return pISTOOLDOC->m_shop.m_username;};
	static CString get_Password() {return pISTOOLDOC->m_shop.decrypt(pISTOOLDOC->m_shop.m_password);};
	static int DoSFtpCommand(CString cmdln);


	static BOOL DoFtpCommand(CString s, CShop *shop);
	static int MakeFTPDir(CString path,CFtpConnection *myftpc, CShop *shop, BOOL cgidir = FALSE);
	static CString GetParentDirectory(CString p);
	static void SetOptions(CInternetSession* isp);
    static BOOL SetCgiMode(CString cgidir, CShop *shop);
    static BOOL SetCgiDirMode(CString cgidir, CShop *shop);
    static BOOL GetConnection(BOOL reconnect, CShop *shop, CInternetSession ** ppInetSession, CProgressDlg *dlg, CFtpConnection ** ppmyftpc); //sre


	static int PutFileExt (CString local, CString remote, DWORD ttype);
	static int SetCurrentDirectoryExt(CString remote);
	static int CreateDirectoryExt(CString remote);


	static int GetFileExt (CString local, CString remote, DWORD ttype);

	static DWORD DownloadFile(
		CString strServer,
		CString strUser,
		CString strPassword,
		CString strSrcFilepath,
		CString strTargetFilepath,
		CString* pStrErrOut,
		CProgressDlg* pProgressDlg = NULL,
		int nPort = 21,
		BOOL bPassive = TRUE,
		DWORD dwTransferMode = FTP_TRANSFER_TYPE_ASCII,
		DWORD dwAccessMode = GENERIC_READ,
		BOOL bTestOnly = FALSE
	);

	static DWORD DownloadFileExt(
		CString strServer,
		CString strUser,
		CString strPassword,
		CString strSrcFilepath,
		CString strTargetFilepath,
		CString* pStrErrOut,
		CProgressDlg* pProgressDlg = NULL,
		int nPort = 21,
		BOOL bPassive = TRUE,
		DWORD dwTransferMode = FTP_TRANSFER_TYPE_ASCII,
		DWORD dwAccessMode = GENERIC_READ,
		BOOL bTestOnly = FALSE
	);

	static int SimpleFtpTransferFileExt(CString local, CString remote, DWORD ttype);


	CFtpConnection *myftpc;

	static int SimpleFtpTransferFile(CString local, CString remote, DWORD ttype);


	static bool CFtpUtils::isCgiTarget(CString file);

	static CString GetLastErrorMsg();

	static CString ConvertToUnix(CString filepath);

};

#endif // !defined(AFX_FTPUTILS_H__90694B38_3323_4178_9F81_36A25303F63C__INCLUDED_)
