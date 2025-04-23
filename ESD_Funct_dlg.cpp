// ESD_Funct_dlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "ESD_Funct_dlg.h"
#include ".\esd_funct_dlg.h"
#include "CatObj.h"
#include "IstoolDoc.h"
#include "util.h"


// CESD_Funct_dlg-Dialogfeld

IMPLEMENT_DYNCREATE(CESD_Funct_dlg, CDialog)

CESD_Funct_dlg::CESD_Funct_dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CESD_Funct_dlg::IDD, pParent)
{
}

CESD_Funct_dlg::~CESD_Funct_dlg()
{
}

void CESD_Funct_dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BOOL CESD_Funct_dlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	return TRUE;  // Geben Sie TRUE zurück, außer ein Steuerelement soll den Fokus erhalten
}

BEGIN_MESSAGE_MAP(CESD_Funct_dlg, CDialog)
	ON_BN_CLICKED(IDACTIVATE, OnBnClickedActivate)
END_MESSAGE_MAP()



void CESD_Funct_dlg::OnBnClickedActivate()
{
	CWaitCursor cursor;	// this will automatically display a wait cursor
	CString bytes;
	CString doc;
	CString itemid = pitem->GetIdNr();
/*
	CInternetSession* InetSession = NULL;
	try
	{
		InetSession = new CInternetSession();
		CString key;
		key.Format("%d",CUtil::GetOldLicenseKey(pdoc->m_shop.WebServer,pdoc->m_shop.LicenseKey)/31917);
		if (pdoc->m_shop.CgiOnSrvAlias.IsEmpty()) {
			doc = pdoc->m_shop.WebServer + "/"
				+ pdoc->m_shop.CgiOnServer + "/" + CC_iboshop + "?esdactivate,"
				+ key + "," + itemid;
		} else {
			doc = pdoc->m_shop.WebServer + "/"
				+ pdoc->m_shop.CgiOnSrvAlias + "/" + CC_iboshop + "?esdactivate,"
				+ key + "," + itemid;
		}
		if (!doc.Find("https://",0)) { doc.Delete(4,1); } // s aus https entfernen


		CHttpFile* httpfile = (CHttpFile*)InetSession->OpenURL(doc);
		DWORD dwStatusCode = 0;

		// HTTP Status Code prüfen
		if (httpfile->QueryInfoStatusCode(dwStatusCode)) {
			if (((dwStatusCode < 200) || (dwStatusCode > 299))) { // 200-299: Success
				CString strMsg = "";
				httpfile->QueryInfo(HTTP_QUERY_STATUS_TEXT, strMsg, NULL);
				CString nr = "";
				nr.Format("HTTP Status Code: %d\nHTTP Status Text: %s\n",dwStatusCode, strMsg);
				pdoc->m_shop.myMsgBox(doc + "\nKann iboshop nicht erreichen\n\n" + nr, MB_OK);
				InetSession->Close();
				delete InetSession;
			}
		} else {
			CString nr;
			nr.Format("Windows-Fehlernummer: %d", dwStatusCode);
			pdoc->m_shop.myMsgBox(doc + "\nKann HTTP Status Code nicht überprüfen\n" + nr, MB_OK);
			InetSession->Close();
		}

		CStdioFile *f = (CStdioFile*)httpfile;
		
		char buffer[1000];
		int rbytes = f->Read(buffer,500);
		CString cbuf(buffer,rbytes);
		int pos = 0;
		CString x1 = CUtil::GetToken(cbuf,";",pos); //dummy
		CString lines = CUtil::GetToken(cbuf,";",pos);
		CString bytes = CUtil::GetToken(cbuf,";",pos);
	}
	catch (CInternetException* pEx)	{
		CString nr;
		nr.Format("Windows-Fehlernummer: %d",pEx->m_dwError);
		pdoc->m_shop.myMsgBox(doc + "\nKann iboshop nicht erreichen\n" + nr, MB_OK);
	}
	InetSession->Close();
	delete InetSession; */
}
