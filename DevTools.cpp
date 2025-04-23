// DevTools.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include ".\devtools.h"
#include "util.h"


// CDevTools-Dialogfeld

IMPLEMENT_DYNAMIC(CDevTools, CDialog)
CDevTools::CDevTools(CIstoolDoc* pDoc, CWnd* pParent /*=NULL*/)
	: CDialog(CDevTools::IDD, pParent)
	, m_time(0)
	, m_zeitdatum(_T(""))
	, m_conlocal(_T(""))
	, m_conremote(_T(""))
{
	m_pDoc = pDoc;
}

CDevTools::~CDevTools()
{
}

void CDevTools::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, m_time);
	DDX_Text(pDX, IDC_ZEITDATUM, m_zeitdatum);
	DDX_Text(pDX, IDC_CONLOCAL, m_conlocal);
	DDX_Text(pDX, IDC_CONREMOTE, m_conremote);
	DDX_Text(pDX, IDC_CONIMPORT, m_conimport);

}


BEGIN_MESSAGE_MAP(CDevTools, CDialog)
	ON_BN_CLICKED(IDC_BTN_SETTINGS_LOAD, OnBnClickedBtnSettingsLoad)
	ON_BN_CLICKED(IDC_BTN_SETTINGS_SAVE, OnBnClickedBtnSettingsSave)
	ON_BN_CLICKED(IDC_UNIX, OnBnClickedUnix)
	ON_BN_CLICKED(IDC_SPSESS, OnBnClickedSpsess)
	ON_EN_CHANGE(IDC_EDIT1, OnEnChangeEdit1)
	ON_BN_CLICKED(IDC_DRIVERCONNECT, OnBnClickedDriverconnectLocal)
	ON_BN_CLICKED(IDC_DRIVERCONNECT2, OnBnClickedDriverconnectRemote)
	ON_BN_CLICKED(IDC_DRIVERCONNECT3, OnBnClickedDriverconnectImport)
	ON_BN_CLICKED(IDC_BTN_EXECINTFUNC, OnBnClickedBtnExecintfunc)
	ON_BN_CLICKED(IDC_BTN_EXPORT_EXTFILES, OnBnClickedBtnExportExtfiles)
	ON_BN_CLICKED(IDC_BTN_EXEC_SQL, OnBnClickedBtnExecSql)
	ON_BN_CLICKED(IDC_BTN_CREATE_TABLE_STATICURLS, OnBnClickedBtnCreateTableStaticurls)
	ON_BN_CLICKED(IDC_BTN_SBMRW_STORESETTINGS, OnBnClickedBtnSbmrwStoresettings)
	ON_BN_CLICKED(IDC_BTN_SAVE, OnBnClickedBtnSave)
	ON_BN_CLICKED(IDC_BTN_RESET_STRUCTCHANGED_OFFLINE, OnBnClickedBtnResetStructchangedOffline)
	ON_BN_CLICKED(IDC_BTN_RESET_STRUCTCHANGED_ONLINE, OnBnClickedBtnResetStructchangedOnline)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_DECRYPT_ORDERLINE, &CDevTools::OnBnClickedBtnDecryptOrderline)
END_MESSAGE_MAP()


// CDevTools-Meldungshandler

void CDevTools::OnBnClickedBtnSettingsLoad()
{
	CFileDialog fd(TRUE, 0, 0, OFN_HIDEREADONLY|OFN_OVERWRITEPROMPT, "ini (*.ini)|*.ini||");
	fd.m_pOFN->lpstrInitialDir = m_pDoc->m_shop.m_Catalog;
	if (fd.DoModal() == IDOK) {
		CStdioFile file;
		if (LoadSettingsFile(fd.GetPathName())) {

			ShowSettingsBox("Einstellungen übernommen");

			m_conlocal = m_pDoc->m_shop.m_loc_db_name;
			m_conremote = m_pDoc->m_shop.m_db_name;

			UpdateData(0);

		} else {
			AfxMessageBox("Konnte Datei nicht öffnen");
		}
	}
}

BOOL CDevTools::LoadSettingsFile(CString filename) {
	CStdioFile file;
	if (file.Open(filename, CFile::modeRead)) {
		CString line;
		while (file.ReadString(line)) {
			CString name = "", val = "";
			int ipos = line.Find("=",1);

			if (ipos == -1) { AfxMessageBox("Ungültige Zeile\n"+line); }
			else {
				name = line.Left(ipos);
				val = line.Right(line.GetLength() - ipos - 1);
				useSetting(name, val);
			}
		}
		CUtil::m_isdecode = FALSE;
		//AfxMessageBox("Einstellungen übernommen");
		file.Close();

		pISTOOLDOC->SetModifiedFlag();

		pISTOOLDOC->p_liveviewpi = CUtil::RestartLiveView(pISTOOLDOC->p_liveviewpi ? &pISTOOLDOC->p_liveviewpi : NULL);
	} else {
		//AfxMessageBox("Konnte Datei nicht öffnen");
		return FALSE;
	}
	return TRUE;
}

void CDevTools::OnBnClickedBtnSettingsSave()
{
	CFileDialog fd(FALSE, 0, DevTools::Const::constSettingsfilename, OFN_HIDEREADONLY|OFN_OVERWRITEPROMPT, "ini (*.ini)|*.ini||");
	fd.m_pOFN->lpstrInitialDir = m_pDoc->m_shop.m_Catalog;
	if (fd.DoModal() == IDOK) {
		CStdioFile file;

		if (file.Open(fd.GetPathName(), CFile::modeCreate | CFile::modeWrite)) {
			CString temp = "";

			file.WriteString("m_LocalWeb=" + m_pDoc->m_shop.m_LocalWeb + "\n");

			// FTP
			file.WriteString("m_ftpserver=" + m_pDoc->m_shop.m_ftpserver + "\n");
			file.WriteString("m_username=" + m_pDoc->m_shop.m_username + "\n");
			file.WriteString("m_password=" + m_pDoc->m_shop.decrypt(m_pDoc->m_shop.m_password) + "\n");
			file.WriteString("m_ftpwwwroot=" + m_pDoc->m_shop.m_ftpwwwroot + "\n");
			file.WriteString("ftp_passive=" + ((m_pDoc->m_shop.ftp_passive) ? CString("true") : CString("false") ) + "\n");
			temp.Format("m_afe=%d\n", m_pDoc->m_shop.m_afe);
			file.WriteString(temp);

			// Webeinstellungen
				// Online
			file.WriteString("IndexName=" + m_pDoc->m_shop.IndexName.GetFilename() + "\n");
			file.WriteString("WebServer=" + m_pDoc->m_shop.WebServer + "\n");
			file.WriteString("CatalogOnServer=" + m_pDoc->m_shop.CatalogOnServer + "\n");
			file.WriteString("CgiOnServer=" + m_pDoc->m_shop.CgiOnServer + "\n");
			file.WriteString("CgiOnSrvAlias=" + m_pDoc->m_shop.CgiOnSrvAlias + "\n");
			file.WriteString("CatalogOnServerAsym=" + m_pDoc->m_shop.CatalogOnServerAsym + "\n");
			temp.Format("autoindex=%d\n", m_pDoc->m_shop.autoindex);
			file.WriteString(temp);
			temp.Format("autoindex2=%d\n", m_pDoc->m_shop.autoindex2);
			file.WriteString(temp);
			file.WriteString("SecureWebServer=" + m_pDoc->m_shop.SecureWebServer + "\n");

				// Offline
			file.WriteString("LocWebServer=" + m_pDoc->m_shop.LocWebServer + "\n");
			file.WriteString("LocCgiOnServer=" + m_pDoc->m_shop.LocCgiOnServer + "\n");
			file.WriteString("LocCgiOnSrvAlias=" + m_pDoc->m_shop.LocCgiOnSrvAlias + "\n");
				// Secure
			file.WriteString("SecureWebServer=" + m_pDoc->m_shop.SecureWebServer + "\n");
			temp.Format("crypt_on=%d\n", m_pDoc->m_shop.crypt_on);
			file.WriteString(temp);
			
			// Lienzschlüssel
			file.WriteString("LicenseKey=" + m_pDoc->m_shop.LicenseKey + "\n");
			
			// DB
			file.WriteString("m_db_name=" + m_pDoc->m_shop.m_db_name + "\n");
			file.WriteString("m_loc_db_name=" + m_pDoc->m_shop.m_loc_db_name + "\n");
			file.WriteString("bool_prefixenable=" + ((m_pDoc->m_shop.bool_prefixenable) ? CString("true") : CString("false"))  + "\n");
			temp.Format("db_loc_vend=%d\n", m_pDoc->m_shop.db_loc_vend);
			file.WriteString(temp);
			temp.Format("db_vend=%d\n", m_pDoc->m_shop.db_vend);
			file.WriteString(temp);
			
			file.Close();

			AfxMessageBox("Einstellungen gespeichert");
			m_pDoc->SetModifiedFlag();
		} else {
			AfxMessageBox("Konnte Datei nicht öffnen");
		}
	}
}

BOOL CDevTools::useSetting(CString name, CString val)
{
	if (name == "m_LocalWeb") { m_pDoc->m_shop.m_LocalWeb = val; }
	else if (name == "m_ftpserver") { m_pDoc->m_shop.m_ftpserver = val; }
	else if (name == "m_username") { m_pDoc->m_shop.m_username = val; }
	else if (name == "m_password") { m_pDoc->m_shop.m_password = m_pDoc->m_shop.crypt(val); }
	else if (name == "m_ftpwwwroot") { m_pDoc->m_shop.m_ftpwwwroot = val; }
	else if (name == "CatalogOnServer") { m_pDoc->m_shop.CatalogOnServer = val; }
	else if (name == "WebServer") { m_pDoc->m_shop.WebServer = val; }
	else if (name == "SecureWebServer") { m_pDoc->m_shop.SecureWebServer = val; }
	else if (name == "CgiOnServer") { m_pDoc->m_shop.CgiOnServer = val; }
	else if (name == "CgiOnSrvAlias") { m_pDoc->m_shop.CgiOnSrvAlias = val; }
	else if (name == "LocWebServer") { m_pDoc->m_shop.LocWebServer = val; }
	else if (name == "LocCgiOnServer") { m_pDoc->m_shop.LocCgiOnServer = val; }
	else if (name == "LocCgiOnSrvAlias") { m_pDoc->m_shop.LocCgiOnSrvAlias = val; }
	else if (name == "LicenseKey") { m_pDoc->m_shop.LicenseKey = val; }
	else if (name == "ftp_passive") { m_pDoc->m_shop.ftp_passive = ((val == "true") ? TRUE : FALSE ); }
	else if (name == "CatalogOnServerAsym") { m_pDoc->m_shop.CatalogOnServerAsym = val; }
	else if (name == "m_db_name") { m_pDoc->m_shop.m_db_name = val; }
	else if (name == "m_loc_db_name") { m_pDoc->m_shop.m_loc_db_name = val; }
	else if (name == "bool_prefixenable") { m_pDoc->m_shop.bool_prefixenable = ((val == "true") ? TRUE : FALSE ); }
	else if (name == "db_loc_vend") { m_pDoc->m_shop.db_loc_vend = CShop::db_vendor(atoi(val)); }
	else if (name == "db_vend") { m_pDoc->m_shop.db_vend = CShop::db_vendor(atoi(val)); }
	else if (name == "m_afe") { m_pDoc->m_shop.m_afe = CShop::EAutoFtpErstellen(atoi(val)); }
	else if (name == "crypt_on") { m_pDoc->m_shop.crypt_on = atoi(val); }
	else if (name == "autoindex") { m_pDoc->m_shop.autoindex = atoi(val); }
	else if (name == "autoindex2") { m_pDoc->m_shop.autoindex2 = atoi(val); }
	else if (name == "IndexName") { m_pDoc->m_shop.IndexName.SetFilename(val); }
	else if (name == "SecureWebServer") { m_pDoc->m_shop.SecureWebServer = val; }
	else {
		AfxMessageBox("Unbekannte Option: " + name);
		return FALSE;
	}

	return TRUE;
}

void CDevTools::OnBnClickedUnix()
{
	UpdateData();
	CTime t((__time64_t) m_time);
	m_zeitdatum = t.Format("%d.%m.%y %H:%M:%S");
	UpdateData(FALSE);
}

void CDevTools::OnBnClickedSpsess()
{
	UpdateData();
	CTime t((__time64_t) m_time);
    CString s;
	s.Format("%I64d",m_time);
	if (s.GetLength() > 11) { // Lange Sessionnr
		s = s.Left(s.GetLength() - 5);
	}
	DWORD ti = atoi(s);
	ti = ti + 723346756;
    t = (__time64_t) ti;
	m_zeitdatum = t.Format("%d.%m.%y %H:%M:%S");
	UpdateData(FALSE);
}

void CDevTools::OnEnChangeEdit1()
{
	// TODO:  Falls dies ein RICHEDIT-Steuerelement ist, wird das Kontrollelement
	// diese Benachrichtigung nicht senden, es sei denn, Sie setzen den CDialog::OnInitDialog() außer Kraft.
	// Funktion und Aufruf CRichEditCtrl().SetEventMask()
	// mit dem ENM_CHANGE-Flag ORed in der Eingabe.

	// TODO:  Fügen Sie hier Ihren Code für die Kontrollbenachrichtigungsbehandlung ein.
}

#include "util.h"
void CDevTools::ShowSettingsBox(CString msg)
{
	if (msg.GetLength()) msg += "\n\n";
	
	msg += "FTP\n";
	msg += "  Server:\t\t" + m_pDoc->m_shop.m_ftpserver + "\n";
	msg += "  WWW-Root:\t" + m_pDoc->m_shop.m_ftpwwwroot + "\n";
	msg += "  User:\t\t" + m_pDoc->m_shop.m_username + "\n\n";

	msg += "Web (online)\n";
	msg += "  Server:\t\t" + m_pDoc->m_shop.WebServer + "\n";
	msg += "  Kat-Dir:\t\t" + m_pDoc->m_shop.CatalogOnServer + "\n";
	msg += "  CGI-Dir:\t\t" + m_pDoc->m_shop.CgiOnServer + "\n";
	msg += "  Kat-Asym:\t" + m_pDoc->m_shop.CatalogOnServerAsym + "\n";
	msg += "  SSL-Server:\t" + m_pDoc->m_shop.SecureWebServer + "\n\n";

	msg += "DB\n";
	msg += "  Lokal:\t\t" + m_pDoc->m_shop.m_loc_db_name + "\n";
	msg += "  Online:\t\t" + m_pDoc->m_shop.m_db_name + "\n";
	msg += "  Prefix:\t\t" + ((m_pDoc->m_shop.bool_prefixenable) ? CString("true") : CString("false")) + "\n";


	int ikey2 = CUtil::GetOldLicenseKey(m_pDoc->m_shop.WebServer,m_pDoc->m_shop.LicenseKey)/31917;
	CString lc2;
	lc2.Format("%d", ikey2);

	msg += "License Key 2: " + lc2 + "\n";
	
	
	AfxMessageBox(msg);
}
// DSN Zugriff in direkten Treiberzugriff wandeln
void CDevTools::OnBnClickedDriverconnectLocal()
{
	int i = 0;
	CString odbc = m_conlocal.Tokenize(";", i);
	if (odbc == "ODBC") {
		m_conlocal = m_conlocal.Right(m_conlocal.GetLength()- i);
		CString driver = m_pDoc->m_shop.db_vend_driver
			[m_pDoc->m_shop.db_loc_vend];
		m_conlocal = driver + ";" + m_conlocal;
	}
	UpdateData(FALSE);
}

void CDevTools::OnBnClickedDriverconnectRemote()
{
	int i = 0;
	CString odbc = m_conremote.Tokenize(";", i);
	if (odbc == "ODBC") {
		m_conremote = m_conremote.Right(m_conremote.GetLength()- i);
		CString driver = m_pDoc->m_shop.db_vend_driver
			[m_pDoc->m_shop.db_vend];
		m_conremote = driver + ";" + m_conremote;
	}
	UpdateData(FALSE);
}

void CDevTools::OnBnClickedDriverconnectImport()
{
	int i = 0;
	CString odbc = m_conimport.Tokenize(";", i);
	if (odbc == "ODBC") {
		m_conimport = m_conimport.Right(m_conimport.GetLength()- i);
		// nur für Access
		CString driver = m_pDoc->m_shop.db_vend_driver[0];
		m_conimport = driver + ";" + m_conimport;
	}
	UpdateData(FALSE);
}

// #include "catattrib.h"
/* Anpassen aller Vorlagen der Seiten eines Subkats */
	/*POSITION pos = m_pDoc->mypages.GetHeadPosition();
	while (pos) {
		CPage* p = m_pDoc->mypages.GetAt(pos);
		CString templ = p->GetTemplate();
		templ = "ev_templates/" + templ;
		p->pageexroot->setTemplate(templ);
		m_pDoc->mypages.GetNext(pos);
	}*/

/* Anpassen aller Benutzerdef. Felder xdtemplate für den aktuellen Subkat */
	/*POSITION pos = m_pDoc->myitems.GetHeadPosition();
	while (pos) {
		CItem* it = m_pDoc->myitems.GetAt(pos);
		CString templ = it->GetTemplate();
		POSITION pos2 = it->itemexroot->extra_attrib_data.GetHeadPosition();
		while (pos2) {
			CCatAttribData* cat = it->itemexroot->extra_attrib_data.GetAt(pos2);
			if (cat->name == "xdtemplate") {
				cat->SetValue("ev_templates/" + templ, it);
				break;
			}
			it->itemexroot->extra_attrib_data.GetNext(pos2);
		}
		m_pDoc->myitems.GetNext(pos);
	}*/


#include "autogenimage.h"
#include "ftputils.h"
#include "md5checksum.h"
#include "sqlite.h"

static int my_callbackfunc(void *resultset, int argc, char **argv, char **azColName){
	CStringArray* line = new CStringArray(); // TODO: delete!!!
	BOOL bStoreNames = FALSE;
	if (!((CSQLite::dt_resultset*)resultset)->colnames.GetCount()) bStoreNames = TRUE;

	for(int i = 0; i < argc; i++){
		//printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");		
		if (bStoreNames) ((CSQLite::dt_resultset*)resultset)->colnames.Add(azColName[i]);
		line->Add(argv[i]);
	}
	((CSQLite::dt_resultset*)resultset)->rows.Add(line);
	//printf("\n");
	return 0;
}

#include <windows.h>
//#include "regex.h"

void CDevTools::OnBnClickedBtnExecintfunc()
{

	AfxMessageBox(CUtil::EncryptUserPassword("test"));
	return;


	__time64_t tNow = 0;
	_time64(&tNow);
	
	CString sNow = "";
	sNow.Format("%I64d", tNow);
	AfxMessageBox(sNow);



	/*CUtilImage::copyResized("d:\\W23_0.jpg", "d:\\tv.jpg", 100, 100, pISTOOLDOC);
	CUtilImage::copyResized("d:\\02_006_10_0.jpg", "d:\\th.jpg", 100, 100, pISTOOLDOC);*/

	return;
	
	/*CAutoGenImages_ExternalImages_Sheet sheet("Bildverarbeitung für externe Bild-Dateien");
	sheet.DoModal();*/

	/*OSVERSIONINFOEX osvi;
	BOOL bOsVersionInfoEx;

	// Try calling GetVersionEx using the OSVERSIONINFOEX structure.
	// If that fails, try using the OSVERSIONINFO structure.

	ZeroMemory(&osvi, sizeof(OSVERSIONINFOEX));
	osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);

	if( !(bOsVersionInfoEx = GetVersionEx ((OSVERSIONINFO *) &osvi)) )
	{
		osvi.dwOSVersionInfoSize = sizeof (OSVERSIONINFO);
		if (! GetVersionEx ( (OSVERSIONINFO *) &osvi) ) 
			return;
	}

	if (osvi.dwMajorVersion >= 6) {
		AfxMessageBox("Vista! :(");
	} else {
		AfxMessageBox("nix Vista :)");
	}

	return;	*/

	/*CString errors("");
	DWORD dwStatus = CFtpUtils::DownloadFile("demo.shopspot.de", "ahe", "aheahe", 
							"/html/demo_konfiguratorshop/images/catalog/cdrw1.jpg",
							"d:\\___test_bin.jpg",
							&errors, NULL, 21, 1, 
							FTP_TRANSFER_TYPE_BINARY);
	dwStatus = CFtpUtils::DownloadFile("demo.shopspot.de", "ahe", "aheahe", 
							"/html/demo_konfiguratorshop/images/catalog/cdrw1.jpg",
							"d:\\___test_asc.jpg",
							&errors, NULL, 21, 1, 
							FTP_TRANSFER_TYPE_ASCII);
	dwStatus = CFtpUtils::DownloadFile("demo.shopspot.de", "ahe", "aheahe", 
							"/html/demo_konfiguratorshop/mail/mail_feedback_haendler.html",
							"d:\\___test_bin.html",
							&errors, NULL, 21, 1, 
							FTP_TRANSFER_TYPE_BINARY);
	dwStatus = CFtpUtils::DownloadFile("demo.shopspot.de", "ahe", "aheahe", 
							"/html/demo_konfiguratorshop/mail/mail_feedback_haendler.html",
							"d:\\___test_asc.html",
							&errors, NULL, 21, 1, 
							FTP_TRANSFER_TYPE_ASCII);
	dwStatus = CFtpUtils::DownloadFile("demo.shopspot.de", "ahe", "aheahe", 
							"/html/demo_konfiguratorshop/mail/test.pl",
							"d:\\___test_bin.pl",
							&errors, NULL, 21, 1, 
							FTP_TRANSFER_TYPE_BINARY);
	dwStatus = CFtpUtils::DownloadFile("demo.shopspot.de", "ahe", "aheahe", 
							"/html/demo_konfiguratorshop/mail/test.pl",
							"d:\\___test_asc.pl",
							&errors, NULL, 21, 1, 
							FTP_TRANSFER_TYPE_ASCII);*/

	/*CUtilImage::copyResized("d:\\wollinsel.bmp", "c:\\___page_0_0.png", 0, 0);
	CUtilImage::copyResized("d:\\wollinsel.bmp", "c:\\___page_100_0.png", 100, 0);
	CUtilImage::copyResized("d:\\wollinsel.bmp", "c:\\___page_0_100.png", 0, 100);
	CUtilImage::copyResized("d:\\wollinsel.bmp", "c:\\___page_100_100.png", 100, 100);*/

	/*CString filename = "d:\\page.png";
	int x = 500;
	int y = 500;
	CxImage* p = new CxImage(filename, CUtilImage::getType(filename));
	CxImage out1, out2, out3;
	p->Resample2(x, y, CxImage::InterpolationMethod::IM_BICUBIC, CxImage::OverflowMethod::OM_REPEAT, &out1);
	p->Resample2(x, y, CxImage::InterpolationMethod::IM_BICUBIC2, CxImage::OverflowMethod::OM_REPEAT, &out2);
	p->Resample2(x, y, CxImage::InterpolationMethod::IM_BILINEAR, CxImage::OverflowMethod::OM_REPEAT, &out3);
	
	out1.Save("d:\\___bicubic.png", CXIMAGE_FORMAT_PNG);
	out2.Save("d:\\___bicubic2.png", CXIMAGE_FORMAT_PNG);
	out3.Save("d:\\___bilinear.png", CXIMAGE_FORMAT_PNG);*/
	
	return;
	/*CItemList templist;
	for (int i = 0; i < 1000000; i++) {
		CItem *p = new CItem();
		templist.AddTail(p);
	} 
	AfxMessageBox("created all items");

	DWORD start = GetTickCount(); */

	//while (templist.GetCount()) delete templist.RemoveHead();
	// ca. 3850 ticks (100.000)

	/*POSITION pos = templist.GetHeadPosition();
	while (pos) {
		delete templist.GetAt(pos);
		templist.GetNext(pos);
	}
	templist.RemoveAll();*/
	// ca. 3800 ticks (100.000)

	//templist.RemoveAll();
	// ca 10 ticks...

	/*DWORD end = GetTickCount();
	DWORD diff = end-start;

	CString out = "";
	out.Format("deleted in %u ticks", diff);
	AfxMessageBox(out);*/

	/*TRACE("\n----- Dumping CFileObj -----\n");
	CFileObj* p = CFileObj::root;
	while (p) {
		if (p->GetFilename() != "") {
			if (!p->cgi && p->catfile) {
				TRACE("*** %s (e=%d,m=%d,md5=%s)\n", p->GetFilename(), p->enabled, p->Modified, p->MD5Checksum);
			}
		}
		p = p->next;
	}

	TRACE("\n----- Dumping myufiles -----\n");
	POSITION pos = m_pDoc->myufiles.GetHeadPosition();
	while (pos) {
		CUniqueFile* u = m_pDoc->myufiles.GetAt(pos);
		TRACE("%s %s\n", u->pcfile, u->pathname);
		m_pDoc->myufiles.GetNext(pos);
	}*/
}

void CDevTools::dumpItemExroots(CString callingFunc) {
#ifdef _DEBUG
	{
		POSITION pos = pISTOOLDOC->myitems.GetHeadPosition();
		TRACE("--- Starting OnDateiSubkatAllImport (%s)---\n", callingFunc);
		while (pos) {
			CItem* p = pISTOOLDOC->myitems.GetAt(pos);
			TRACE("-- %d %s %s\n", p->itemexroot->subcatid, p->GetIdNr(), p->GetDescription());
			pISTOOLDOC->myitems.GetNext(pos);
		}
		TRACE("--- Ende OnDateiSubkatAllImport ---\n");
	}
#endif
}
void CDevTools::OnBnClickedBtnExportExtfiles()
{
	CWaitCursor wc;
	CStdioFile fout;
	CString filename = pISTOOLDOC->m_shop.m_Catalog + "\\" + "_extfiles.txt";
	try {
		fout.Open(filename, CFile::modeCreate | CFile::modeWrite);
		
		// Daten eintragen
		POSITION p = pISTOOLDOC->myextfiles.GetHeadPosition();
		while(p) {
			CExtFileObj* efo = pISTOOLDOC->myextfiles.GetAt(p);
			if (!efo->GetFile().IsEmpty()) {
				fout.WriteString(efo->GetFile() + "\n");
			}
			pISTOOLDOC->myextfiles.GetNext(p);
		}
		
		fout.Close();
		AfxMessageBox("Export abgeschlossen.\nAusgabedatei:\n" + filename, MB_ICONINFORMATION);
	} catch( CFileException* e )
	{
		e->ReportError();
	}
}

void CDevTools::OnBnClickedBtnExecSql()
{
	CString strSQL = "";
	this->GetDlgItem(IDC_EDIT_SQL)->GetWindowText(strSQL);
	CListCtrl* pList = (CListCtrl*)this->GetDlgItem(IDC_LIST_SQL);

	if (strSQL == "") { 
		AfxMessageBox("Kein Stmt angegeben");
		return;
	}

	pList->DeleteAllItems();
	while (pList->DeleteColumn(0));
	
	//IDC_LIST_SQL
    
	try {
		CSQLite sql(pISTOOLDOC->GetSQLiteDBFile());
		BOOL bStatus = TRUE;

		if (strSQL.Find("SELECT") == 0) {
			CSQLite::dt_resultset out;
			if (!sql.Select(strSQL, &out)) {
				AfxMessageBox(sql.GetLastSQLError());
				return;
			} else {
				pList->InsertColumn(0, "NR", 0, 50);
				for (int i = 0; i < out.colnames.GetCount(); i++) {
					pList->InsertColumn(i+1, out.colnames[i], 0, 150);
				}

				for (int i = 0; i < out.rows.GetCount(); i++) {
					CString id = ""; id.Format("%d", i+1);
					int index = pList->InsertItem(i+1, id);
					for (int j = 0; j < out.colnames.GetCount(); j++) {
						pList->SetItemText(index, j+1, out.rows[i]->GetAt(j));
					}
				}
				//out.colnames
				sql.FreeResultset(&out);
			}
		} else {
			AfxMessageBox("Unkown command...");
		}

	} catch (CString error) {
		// got some low-level-error...
		AfxMessageBox(error);
	} catch (CException *e) {
		int i = 0;
		e->Delete();
	} catch (...) {
		int i = 0;
	}
}

#include "staticbuilder.h"
#include <direct.h>

BOOL CDevTools::OnInitDialog()
{
	CDialog::OnInitDialog();

	this->GetDlgItem(IDC_EDIT_SQL)->SetWindowText(_T("SELECT COUNT(*) FROM STATITEMS"));

	((CButton*)GetDlgItem(IDC_CHECK_SBMRW_ENABLED))->SetCheck(pISTOOLDOC->m_shop.m_pStaticBuilder->getUseModRewrite());
	((CButton*)GetDlgItem(IDC_CHECK_SBMRW_INCLUDECATPATHS))->SetCheck(pISTOOLDOC->m_shop.m_pStaticBuilder->getCatNamesInDeeplinks());

	{
		CString tmp = "";
		tmp.Format("%d", pISTOOLDOC->m_shop.m_nNoMD5Size);
		GetDlgItem(IDC_EDIT_NOMD5SIZE)->SetWindowText(tmp);		
		((CButton*)GetDlgItem(IDC_CHECK_NOMD5))->SetCheck(pISTOOLDOC->m_shop.m_bNoMD5);
	}

	// MD5-Verschlüsselte Kundenpasswörter
	{
		((CButton*) GetDlgItem(IDC_RADIO_MD5PWD_ACTIVE))->SetCheck(pISTOOLDOC->m_shop.m_bMD5PWDOnline);
		((CButton*) GetDlgItem(IDC_RADIO_MD5PWD_INACTIVE))->SetCheck(!pISTOOLDOC->m_shop.m_bMD5PWDOnline);
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CDevTools::OnBnClickedBtnCreateTableStaticurls()
{
	CDBDef db;
	CString strTable = "STATICURLS";
	CString strTableSB = "STATICURLSSB";

	if (pISTOOLDOC->m_shop.bool_prefixenable) {
		CString pre = CUtil::GetTablePrefix(pISTOOLDOC);
		strTable = pre + strTable;
		strTableSB = pre + strTableSB;
	}

	CString sql1 = "CREATE TABLE "+strTable+" (\
  ITEMID VARCHAR(40) NOT NULL,\
  PGID INTEGER NOT NULL,\
  SUBPAGE INTEGER NOT NULL,\
  SUBCATID INTEGER NOT NULL,\
  URL VARCHAR(255) NOT NULL,\
  CMD VARCHAR(250) NOT NULL,\
  PRIMARY KEY (ITEMID,PGID,SUBPAGE,SUBCATID,URL),\
  INDEX IDX_CMD (CMD)\
);";
	CString sql2 = "CREATE TABLE "+strTableSB+" (\
  ITEMID VARCHAR(40) NOT NULL,\
  PGID INTEGER NOT NULL,\
  SUBPAGE INTEGER NOT NULL,\
  SUBCATID INTEGER NOT NULL,\
  URL VARCHAR(255) NOT NULL,\
  CMD VARCHAR(250) NOT NULL,\
  PRIMARY KEY (ITEMID,PGID,SUBPAGE,SUBCATID,URL),\
  INDEX IDX_CMD (CMD)\
);";

	if (!CUtil::IsDriverConnect(pISTOOLDOC->m_shop.m_db_name) && !CUtil::IsGatewayConnect(pISTOOLDOC->m_shop.m_db_name) ) {
		// open the database per DSN
		if (pISTOOLDOC->m_shop.m_db_name.GetLength()) {
			//nur DSN holen
			CString DSName = CUtil::GetDSN(pISTOOLDOC->m_shop.m_db_name);
			if (db.Open(DSName,FALSE,FALSE,"ODBC;")) {
				//*pdb_name = m_Database.GetConnectEx();
				//return TRUE;
				try { db.ExecuteSQL(sql1); } catch (CDBException* err) { err->ReportError(); err->Delete(); }
				try { db.ExecuteSQL(sql2); } catch (CDBException* err) { err->ReportError(); err->Delete(); }

				db.Close();
			}
		}
	} else if (CUtil::IsDriverConnect(pISTOOLDOC->m_shop.m_db_name)) {
		//über Driver Connect gehen
		//z.B. Connect = "DRIVER={Microsoft Access Driver (*.mdb)};DBQ=C:\\test.mdb;FIL=MS Access;MaxBufferSize=2048;PageTimeout=5;";
		// wg. relativen Pfaden ins Projektverz. wechseln
		CString dir;
		CString data = pISTOOLDOC->m_shop.m_Catalog;

		_getcwd(dir.GetBuffer(1024), 1024);
		_chdir(data);

		if (db.Open(NULL,FALSE,FALSE,pISTOOLDOC->m_shop.m_db_name)) {

			try { db.ExecuteSQL(sql1); } catch (CDBException* err) { err->ReportError(); err->Delete(); }
			try { db.ExecuteSQL(sql2); } catch (CDBException* err) { err->ReportError(); err->Delete(); }

			db.Close();
		}
		_chdir(dir);
	}

	AfxMessageBox("Fertig");

	//AfxMessageBox(pISTOOLDOC->m_shop.m_pStaticBuilder->DoCmd());

}

void CDevTools::OnBnClickedBtnSbmrwStoresettings()
{
	pISTOOLDOC->m_shop.m_pStaticBuilder->setUseModRewrite(((CButton*)GetDlgItem(IDC_CHECK_SBMRW_ENABLED))->GetCheck());
	pISTOOLDOC->m_shop.m_pStaticBuilder->setCatNamesInDeeplinks(((CButton*)GetDlgItem(IDC_CHECK_SBMRW_INCLUDECATPATHS))->GetCheck());
	pISTOOLDOC->SetModifiedFlag();
}

void CDevTools::OnBnClickedBtnSave()
{
	CString tmp = "";
	GetDlgItem(IDC_EDIT_NOMD5SIZE)->GetWindowText(tmp);
	pISTOOLDOC->m_shop.m_nNoMD5Size = atoi(tmp);
	pISTOOLDOC->m_shop.m_bNoMD5 = (BOOL)((CButton*)GetDlgItem(IDC_CHECK_NOMD5))->GetCheck();
	pISTOOLDOC->SetModifiedFlag();
}

void CDevTools::OnBnClickedBtnResetStructchangedOffline()
{
	if (AfxMessageBox("Achtung!\nSollte nur benutzt werden, wenn neue Felder für Bestell(positionen)\n\
oder Kunden angelegt wurden und für diese Felder die DB-Replizierung abgeschaltet wurde.\n\
Die nötigen Felder müssen dann manuell angelegt werden!\nFortfahren?", MB_YESNO) == IDYES) {
		pISTOOLDOC->m_shop.resetDatenbankschema_veraendert_local();
		pISTOOLDOC->SetModifiedFlag();
	}
}

void CDevTools::OnBnClickedBtnResetStructchangedOnline()
{
	if (AfxMessageBox("Achtung!\nSollte nur benutzt werden, wenn neue Felder für Bestell(positionen)\n\
oder Kunden angelegt wurden und für diese Felder die DB-Replizierung abgeschaltet wurde.\n\
Die nötigen Felder müssen dann manuell angelegt werden!\nFortfahren?", MB_YESNO) == IDYES) {
		pISTOOLDOC->m_shop.resetDatenbankschema_veraendert_remote();
		pISTOOLDOC->SetModifiedFlag();
}
}

void CDevTools::OnBnClickedOk()
{
	// MD5-Verschlüsselte Kundenpasswörter
	{
		BOOL bActivate = ((CButton*) GetDlgItem(IDC_RADIO_MD5PWD_ACTIVE))->GetCheck();
		if (pISTOOLDOC->m_shop.m_bMD5PWDOnline != bActivate) {
			pISTOOLDOC->m_shop.m_bMD5PWDOnline = bActivate;
			pISTOOLDOC->m_shop.m_bMD5PWDRewriteAllOnlinePasswords = TRUE;
			pISTOOLDOC->SetModifiedFlag();
		}
	}	
	OnOK();
}


void CDevTools::OnBnClickedBtnDecryptOrderline()
{
	CString strOrderlineEncrypted = "";
	CString strOrderlineDecrypted = "";
	GetDlgItem(IDC_EDIT_ORDER_ENCRYPTED)->GetWindowTextA(strOrderlineEncrypted);
	strOrderlineDecrypted = "I," + CUtil::xdecrypt(strOrderlineEncrypted.Right(strOrderlineEncrypted.GetLength() - 2),
			            CUtil::GetOldLicenseKey(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey));
	GetDlgItem(IDC_EDIT_ORDER_DECRYPTED)->SetWindowTextA(strOrderlineDecrypted);

}
