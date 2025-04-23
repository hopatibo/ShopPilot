#ifndef AFX_FTPTEST_H__2E444E62_32BA_11D2_AF41_444553540000__INCLUDED_
#define AFX_FTPTEST_H__2E444E62_32BA_11D2_AF41_444553540000__INCLUDED_

// FtpTest.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CFtpTest 

#include "FtpTrCtl.h"

class CFtpOption1;

class CFtpTest : public CDialog
{
// Konstruktion
public:
	CFtpTest(CFtpOption1 *podlg, CWnd* pParent = NULL);   // Standardkonstruktor
	CFtpOption1 *mypodlg;

// Dialogfelddaten
	//{{AFX_DATA(CFtpTest)
	enum { IDD = IDD_FTPTREE };
	CFtpTrCtl	m_ftptree;
	//}}AFX_DATA

public:
	BOOL Connect();
	CFtpConnection *myftpc;
	CImageList m_Image;
	CInternetSession InetSession;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CFtpTest)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CFtpTest)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_FTPTEST_H__2E444E62_32BA_11D2_AF41_444553540000__INCLUDED_
