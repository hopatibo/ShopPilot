#include "stdafx.h"
#include ".\staticbuilder.h"
#include "util.h"
#include "ftputils.h"
#include "shop.h"
#include "istool.h"
#include "istooldoc.h"

CStaticBuilder::CStaticBuilder(CShop* pShop)
{
	m_strFolder			= "";
	m_bAuto				= false;	
    m_bLinkliste		= false;
    m_lIndex_seiten_nr	= -1;
    m_bAutoindex2		= false;
    m_strIndex_folder	= "";	
	m_bNoDetailPages	= false;
	// Neue Vars
	m_iMaxLength		= 40;
	m_strSeparator		= "_";
	m_bSplitLinkList	= false;
	m_iSplitLinkListVal = 2;
	m_sSplitLinkListVal = "100";
	m_sFilenameOpt		= FALSE;
	m_nMDSelectedMerch	= 0; // 0 == Standardhändler
	m_bLinkStartPage2HTMLRoot = FALSE;
	m_buniqueDetail		= FALSE;

	m_bUseModRewrite	= FALSE;		// Neue Methode nutzen (Mod-Rewrite + Ibostatic.pm)
	m_bCatNamesInDeeplinks = FALSE;		// Name der Übergeordneten Kategorien für Detailseiten ausgeben?
	m_convert_not_to_lc    = 0;         // Nicht nach lowercase konvertiernen 
	m_pShop = pShop;
}

CStaticBuilder::~CStaticBuilder(void)
{
}

CString	CStaticBuilder::getFolder() { return m_strFolder; }
void CStaticBuilder::setFolder(CString strFolder) {	m_strFolder = strFolder; }
BOOL CStaticBuilder::getAuto() { return m_bAuto; }
void CStaticBuilder::setAuto(BOOL bAuto) { m_bAuto = bAuto; }
BOOL CStaticBuilder::getLinkliste() { return m_bLinkliste; }
void CStaticBuilder::setLinkliste(BOOL bLinkliste) { m_bLinkliste = bLinkliste; }
long CStaticBuilder::getIndexSeitenNr() { return m_lIndex_seiten_nr; }
void CStaticBuilder::setIndexSeitenNr(long lSeitennr) {	m_lIndex_seiten_nr = lSeitennr; }
BOOL CStaticBuilder::getAutoindex2() { return m_bAutoindex2; }
void CStaticBuilder::setAutoindex2(BOOL bAutoindex2) { m_bAutoindex2 = bAutoindex2; }
CString	CStaticBuilder::getIndexFolder() { return m_strIndex_folder; }
void CStaticBuilder::setIndexFolder(CString strIndexFolder) { m_strIndex_folder = strIndexFolder; }
int CStaticBuilder::getMaxLength() { return m_iMaxLength; }
void CStaticBuilder::setMaxLength(int iLength) { m_iMaxLength = iLength; }
CString CStaticBuilder::getSeparator() { return m_strSeparator; }	
void CStaticBuilder::setSeparator(CString strSeparator) { m_strSeparator = strSeparator; }
void CStaticBuilder::setNoDetailPages(BOOL bNoDetailPages) { m_bNoDetailPages = bNoDetailPages; }
BOOL CStaticBuilder::getNoDetailPages() { return m_bNoDetailPages; }



void CStaticBuilder::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << m_strFolder;
		ar << m_bAuto;
		ar << m_bLinkliste;
		ar << m_lIndex_seiten_nr;
		ar << m_bAutoindex2;
		ar << m_strIndex_folder;
		ar << m_iMaxLength;
		ar << m_strSeparator;
		// 2.50 157
		ar << m_bNoDetailPages;
		if (SCHEMA >= 163) {
			ar << m_nMDSelectedMerch;
			ar << m_bLinkStartPage2HTMLRoot;
		}
		ar << m_delete_time;    // ab SCHEMA 164
		ar << m_bSplitLinkList;
		ar << m_iSplitLinkListVal;
		ar << m_sSplitLinkListVal;
		ar << m_sFilenameOpt;
		ar << m_buniqueDetail;
		ar << m_bmaxDetail;
		ar << m_hauptka_artikel;
		ar << m_katpfad_seiten;
		ar << m_convert_not_to_lc;
		ar << m_iReserve2;
		ar << m_bUseModRewrite;
		ar << m_bCatNamesInDeeplinks;
	}
	else
	{	// loading code
		ar >> m_strFolder;
		ar >> m_bAuto;
		ar >> m_bLinkliste;
		ar >> m_lIndex_seiten_nr;
		ar >> m_bAutoindex2;
		ar >> m_strIndex_folder;
		ar >> m_iMaxLength;
		ar >> m_strSeparator;
		// 2.50 157
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 157) {
			ar >> m_bNoDetailPages;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 163) {
			ar >> m_nMDSelectedMerch;
			ar >> m_bLinkStartPage2HTMLRoot;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 164) {
			ar >> m_delete_time;
			ar >> m_bSplitLinkList;
			ar >> m_iSplitLinkListVal;
			ar >> m_sSplitLinkListVal;
			ar >> m_sFilenameOpt;
			ar >> m_buniqueDetail;
			ar >> m_bmaxDetail;
			ar >> m_hauptka_artikel;
			ar >> m_katpfad_seiten;
			ar >> m_convert_not_to_lc;
			ar >> m_iReserve2;
		}
		
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 167) {
			ar >> m_bUseModRewrite;
			ar >> m_bCatNamesInDeeplinks;
		}

	}
}

CString CStaticBuilder::StartSB() {
	if (!CheckVerzeichnis()) 
		return "";
	if (!SetupStatDir()) {
		return "";
	}
	return DoCmd();
}

int CStaticBuilder::StartSBMD(CStringList &urls, CHaendlerDataList *pOutHaendler /* = NULL */, BOOL bAllUrls /* = FALSE */) {
	urls.RemoveAll();
	if (pOutHaendler) pOutHaendler->RemoveAll();

	CString key;
	key.Format("%d",CUtil::GetOldLicenseKey(m_pShop->WebServer,m_pShop->LicenseKey)/31917);

	// XSTATICDIR alle Händler ausgeben (sofern angegeben)
	POSITION pos = pISTOOLDOC->myhaendlerlist.GetHeadPosition();
	while (pos) {
		CHaendlerData* p = pISTOOLDOC->myhaendlerlist.GetAt(pos);

		CString hid = p->Gethid();
		CString staticdir = p->GetDatabyName("XSTATICDIR");
		CString domain = p->GetDatabyName("XDOMAIN");
		if ((staticdir != "") && (domain != "")) {
			
			CString doc;
			CString strCmd = "logoffsbuild";

			if (this->m_bUseModRewrite) {
				strCmd = "logoffsbuildmrw";
			}
			
			if (this->m_nMDSelectedMerch == -1 || // Alle
				(this->m_nMDSelectedMerch == 0 && p->Getstandard()) ||
				this->m_nMDSelectedMerch == atoi(p->Gethid()) ||
				bAllUrls) { 
					if (m_pShop->CgiOnSrvAlias.IsEmpty()) {
					doc = domain + "/"
						+ m_pShop->CgiOnServer + "/" + CC_iboshop + "?"+strCmd+","
						+ key + ",,,hid=ID" + p->Gethid();
				} else {
					doc = domain + "/"
						+ m_pShop->CgiOnSrvAlias + "/" + CC_iboshop + "?"+strCmd+","
						+ key + ",,,hid=ID" + p->Gethid();
				}
				urls.AddTail(doc);
				if (pOutHaendler) pOutHaendler->AddTail(p);
			}
		}

		pISTOOLDOC->myhaendlerlist.GetNext(pos);
	}

	return urls.GetCount();
}

BOOL CStaticBuilder::CheckVerzeichnis() {
	if (m_strFolder.IsEmpty())  {
		return false;
	}
	return true;
}

CString CStaticBuilder::DoCmd()
{
	CWaitCursor cursor;	// this will automatically display a wait cursor
	CString bytes;
	CString doc;
	CString key;
	key.Format("%d",CUtil::GetOldLicenseKey(m_pShop->WebServer,m_pShop->LicenseKey)/31917);

	CString strCmd = "sbuild";

	if (this->m_bUseModRewrite) {
		strCmd = "logoffsbuildmrw";
	}

	if (m_pShop->CgiOnSrvAlias.IsEmpty()) {
		doc = m_pShop->WebServer + "/"
			+ m_pShop->CgiOnServer + "/" + CC_iboshop + "?"+strCmd+","
			+ key;
	} else {
		doc = m_pShop->WebServer + "/"
			+ m_pShop->CgiOnSrvAlias + "/" + CC_iboshop + "?"+strCmd+","
			+ key;
	}

	if (getUseModRewrite()) {
		doc.Replace("sbuild,", "sbuildmrw,");
	}

	//pdoc->m_pHTMLView->navigate(doc);
	// Muss nach dem Aufruf erledigt werden!

	return doc;
}

BOOL CStaticBuilder::SetupStatDir() 
{
	CString strServerName;
	CString strObject;
	INTERNET_PORT nPort;
	DWORD dwServiceType;

	CInternetSession InetSession;
	CFtpConnection *myftpc = NULL;
	
	// Asym. Verzeichnisstruktur
	if (m_pShop->CatalogOnServerAsym.GetLength()) return TRUE;

	CString testfile = m_pShop->m_Catalog + "\\" + "_test"; //dummy file

	CWaitCursor cursor;	// this will automatically display a wait cursor

	if (!AfxParseURL(m_pShop->m_ftpserver, dwServiceType, strServerName, strObject, nPort))
	{
		// try adding the "ftp://" protocol
		CString strFtpURL = _T("ftp://");
		strFtpURL += m_pShop->m_ftpserver;

		if (!AfxParseURL(strFtpURL, dwServiceType, strServerName, strObject, nPort)) {	
			m_pShop->myMsgBox("ungültige URL (FTP-Server)", MB_OK);
			return FALSE;
		}
	}
	if ((dwServiceType == INTERNET_SERVICE_FTP) && !strServerName.IsEmpty())
	{
		try
			{
			myftpc = InetSession.GetFtpConnection(strServerName,
					  m_pShop->m_username,m_pShop->decrypt(m_pShop->m_password),nPort,m_pShop->ftp_passive);
				CFtpUtils::SetOptions(&InetSession);
		}
		catch (CInternetException* pEx)	{
			CString nr;
			nr.Format("Windows-Fehlernummer: %d",pEx->m_dwError);
			m_pShop->myMsgBox("keine Verbindung möglich \n" + nr, MB_OK);
			goto abort;
		}


		CFile *mytestfile = new CFile(testfile,CFile::modeCreate | CFile::modeWrite);
		mytestfile->Write( "abc",3);
		mytestfile->Close();

		// Datei zum Testen übertragen
		if (pISTOOLDOC->m_shop.m_usesftp) {
			// bei sftp vorerst nichts machen
		}
		else {
			myftpc->SetCurrentDirectory(m_pShop->m_ftpwwwroot); // in root wechseln
			if (!myftpc->PutFile(testfile, m_strFolder + "/" + "test.txt", FTP_TRANSFER_TYPE_ASCII))
			{
				int e = GetLastError();
				CString adde;
				if (e == 12003) {
					int verz_anlegen = FALSE;
					if (m_pShop->m_afe == 0) { //  nachfragen! Bei m_afe > 0 werden Verzeichnisse automatisch angelegt
						verz_anlegen = m_pShop->myMsgBox("Das Verzeichnis existiert noch nicht\n"
							+ (CString)"Soll ShopPilot versuchen, das Verzeichnis anzulegen ?\n\n",
							MB_YESNO | MB_ICONQUESTION);
					}
					else
					{
						verz_anlegen = IDYES;  // über Option bereits festgelegt, dass Verzeichnisse automatisch angelegt werden sollen
					}
					if (verz_anlegen == IDYES) {
						if (CFtpUtils::MakeFTPDir(m_strFolder, myftpc, m_pShop)) { //anlegen versuchen
							CString s = "SITE chmod 777 " + m_pShop->m_ftpwwwroot + "/" + m_strFolder;
							CFtpUtils::DoFtpCommand(s, m_pShop); //attribute setzen
						}
						else {
							m_pShop->myMsgBox("Das Anlegen des Verzeichnisses " + m_strFolder
								+ " auf dem Server ist misslungen!\n"
								, MB_OK | MB_ICONEXCLAMATION);
							goto abort;
						}
					}
					else
						goto abort;
				}
			}
		}
	}
	if (myftpc)	{
		delete myftpc;
		InetSession.Close();
        return TRUE;
    }

abort:
	if (myftpc)	{
		delete myftpc;
		InetSession.Close();
	}
	return FALSE;
}