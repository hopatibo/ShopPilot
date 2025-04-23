#ifndef AFX_COPYFILESDLG_H__5313FD42_3368_11D2_AF41_444553540000__INCLUDED_
#define AFX_COPYFILESDLG_H__5313FD42_3368_11D2_AF41_444553540000__INCLUDED_

// CopyfilesDlg.h : Header-Datei
//
#include "stdafx.h"
#include "Shop.h"
#include "ProgDlg.h"
class CFileObj;

struct pfile {
	CString file;
	BOOL cgi;
	CTime ftime;
	CFileObj *pfo;
};

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CCopyfilesDlg 

class CCopyfilesDlg
{
// Konstruktion
public:
	CCopyfilesDlg(CShop *s, CWnd* pParent = NULL);   // Standardkonstruktor
	int  DoModal(BOOL cgionly = FALSE); 
	void DoCopy(CStringList& missingfiles);

	CFileObj *m_pcfo;
	int count;
	int done;
	int timerID;
	CPtrList ufile;
	POSITION pf;
	CShop *shop;
	BOOL pre;
	CInternetSession *pInetSession;
	CFtpConnection *myftpc;
	CProgressDlg *dlg;
	BOOL m_cgionly;
	DWORD m_dwFtpConnected;
	int m_nReconnectAfter;

	int FtpTransferFile(CString local, CString remote, DWORD ttype);
	int FtpTransferFileExt(CString local, CString remote, DWORD ttype);

	int FtpTransferFile(CString local, CString remote, DWORD ttype, DWORD &dwNeededTime);
	int FtpGetServerFile(CString local, CString remote, DWORD ttype);
	BOOL IsPicture(CFileObj *pfo);

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_COPYFILESDLG_H__5313FD42_3368_11D2_AF41_444553540000__INCLUDED_
