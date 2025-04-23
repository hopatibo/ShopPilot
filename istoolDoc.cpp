// istoolDoc.cpp : implementation of the CIstoolDoc class
//


#include "stdafx.h"
#include "istool.h"
#include "catobj.h"
#include "synonym.h"
#include "catattrib.h"
#include "statobj.h"
#include "VorlagenVerz.h"
#include "istoolMView.h"
#include "HTMLView.h"
#include "ShopWizzard.h"
#include "PageSheet.h"
#include "MyPropertySheet.h"
#include "MyPropertyPage1.h"
#include "ModulUtil.h"
#include "InsertFileDlg.h"
#include "LizenzDlg.h"
#include "WaehrungenDlg.h"
#include "FileImport.h"
#include "Projekteigenschaften.h"
//#include "Sprache.h"
#include "shop.h"
#include "od_tabselect.h"
#include "od_tabselect_user.h"
#include "od_tabselect_address.h"
#include "od_tabselect_kip.h"
#include "od_tabselect_subcat.h"
#include "od_tabselect_order.h"
#include "od_tabselect_merch.h"
//#include "anwddlg.h"
//#include "optionsheet.h"
#include "optiontree.h"

#include "Neueslayoutdlg.h"
//#include "Einstsheet.h"
#include "Util.h"
#include "CopyFilesDlg.h"
#include "StyleTempl.h"
#include "DatenbankErstellen1.h"
#include "DbReplication.h"
#include "DbOptions.h"
#include <winbase.h>
#include "mainfrm.h"
#include "subcatalogneudlg.h"
#include "BddDlg.h"
#include "BddExDlg.h"
#include "BddUsrDlg.h"
#include "BddAdrDlg.h"
#include "BddMerchDlg.h"
#include "BddOrderDlg.h"
#include "BddOrderPosDlg.h"
#include "BddPageDlg.h"

#include "pilotini.h"

#include <htmlhelp.h>          //  HTML-Workshop (Online-Hilfe)

#include "istoolDoc.h"
#include "tabview.h"
#include "VisualForms/VFView.h"
#include "VisualForms/VFText.h"

// Neu seit: HTMLEditor
#include "IstoolRightView.h"
#include "ViewTabElem.h"
#include "IstoolKundenSView.h"
#include "IstoolKundenListView.h"
#include "IstoolAuftrListView_std.h"
#include "IstoolRVKunden.h"
#include "istoolrvmerch.h"
#include "IstoolRightView.h"
#include "ArtikelOptionenView.h"
#include "IstoolRVSubkat.h"
#include "IstoolRVkip.h"
#include "FilterObj.h"
// Ende neu

#include "istoolrvorder.h"
#include "artikeloptionenview.h"

#include "selobcache.h"

#include "StaticBuilderSheet.h"
#include "staticbuilder.h"
#include "CDShop_Dlg.h"

#include "devtools.h"

#include "alisteditsheet.h"
#include "importprofile.h"
#include "autogenimage.h"
#include "AutoGenImage_ManageDlg.h"
#include "SubcatIdChange.h"
#include "ShopAccessControlDlg.h"

#include "sqlite.h"
#include "longtermstatdlg.h"
#include "OL2Upgrade.h"
#include "Regex.h"

#include "BackupRestoreDlg.h"
#include "DesignAnpassen.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIstoolDoc

IMPLEMENT_DYNCREATE(CIstoolDoc, CDocument)

BEGIN_MESSAGE_MAP(CIstoolDoc, CDocument)
	//{{AFX_MSG_MAP(CIstoolDoc)
	ON_COMMAND(IDC_VORLAGENVERZ, OnVorlagenverz)
	ON_COMMAND(ID_FILE_NEW, OnFileNew)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateFileSaveAs)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DELETE, OnUpdateEditDelete)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
	ON_UPDATE_COMMAND_UI(IDD_IMPORT, OnUpdateImport)
	ON_UPDATE_COMMAND_UI(IDC_VORLAGENVERZ, OnUpdateVorlagenverz)
	ON_COMMAND(ID_KURZBESCHREIBUNG, OnKurzbeschreibung)
	ON_COMMAND(ID_KATALOG, OnKatalog)
	ON_COMMAND(ID_WEBSITE, OnWebsite)
	ON_UPDATE_COMMAND_UI(ID_WEBSITE, OnUpdateWebsite)
	ON_UPDATE_COMMAND_UI(ID_KATALOG, OnUpdateKatalog)
	ON_COMMAND(ID_WEB_EINST, OnWebEinst)
	ON_UPDATE_COMMAND_UI(ID_WEB_EINST, OnUpdateWebEinst)
	ON_UPDATE_COMMAND_UI(ID_LOKALABL, OnUpdateLokalabl)
	ON_UPDATE_COMMAND_UI(ID_PROJ_DARST, OnUpdateProjDarst)
	ON_COMMAND(ID_OPTION, OnOption)
	ON_UPDATE_COMMAND_UI(ID_OPTION, OnUpdateOption)
	ON_COMMAND(ID_INTERWEBSITE, OnInterwebsite)
	ON_UPDATE_COMMAND_UI(ID_INTERWEBSITE, OnUpdateInterwebsite)
	ON_COMMAND(ID_INSERTFILE, OnInsertfile)
	ON_UPDATE_COMMAND_UI(ID_INSERTFILE, OnUpdateInsertfile)
	ON_COMMAND(IDM_NEW_STAT, OnNewStat)
	ON_UPDATE_COMMAND_UI(IDM_NEW_STAT, OnUpdateNewStat)
	ON_COMMAND(ID_H_FAQ, OnHFaq)
	ON_COMMAND(ID_H_LIZENZEINGEBEN, OnHLizenzeingeben)
	ON_COMMAND(ID_HLIZENZKEY_ANFORDERN, OnHlizenzkeyAnfordern)
	ON_UPDATE_COMMAND_UI(ID_H_LIZENZEINGEBEN, OnUpdateHLizenzeingeben)
	ON_COMMAND(IDM_DEL_STAT, OnDelStat)
	ON_UPDATE_COMMAND_UI(IDM_DEL_STAT, OnUpdateDelStat)
	ON_COMMAND(IDM_DEL_ORDER, OnDelOrder)
	ON_UPDATE_COMMAND_UI(IDM_DEL_ORDER, OnUpdateDelOrder)
	ON_COMMAND(IDM_WAEHRUNG, OnWaehrung)
	ON_UPDATE_COMMAND_UI(IDM_WAEHRUNG, OnUpdateWaehrung)
	ON_COMMAND(IDM_EDITLIST, OnEditlist)
	ON_UPDATE_COMMAND_UI(IDM_EDITLIST, OnUpdateEditlist)
	ON_COMMAND(ID_FILE_IMPORT, OnFileImport)
	ON_UPDATE_COMMAND_UI(ID_FILE_IMPORT, OnUpdateFileImport)
	ON_COMMAND(IDM_PROJEIGEN, OnProjeigen)
	ON_UPDATE_COMMAND_UI(IDM_PROJEIGEN, OnUpdateProjeigen)
//	ON_COMMAND(IDM_SPRACHE, OnSprache)
//	ON_UPDATE_COMMAND_UI(IDM_SPRACHE, OnUpdateSprache)
	ON_COMMAND(ID_SHOPDATEN_EXPORT_AUFTRAG, OnShopdatenExportAuftrag)
	ON_COMMAND(ID_SHOPDATEN_EXPORT_STATISTIK, OnShopdatenExportStatistik)
	ON_UPDATE_COMMAND_UI(ID_SHOPDATEN_EXPORT_AUFTRAG, OnUpdateShopdatenExportAuftrag)
	ON_UPDATE_COMMAND_UI(ID_SHOPDATEN_EXPORT_STATISTIK, OnUpdateShopdatenExportStatistik)
	ON_COMMAND(ID_DATEI_IMPORTDATENBANK_IMPORT, OnDateiImportdatenbankImport)
	ON_COMMAND(ID_DATEI_IMPORTDATENBANK_IMPORT_USER, OnDateiImportdatenbankImport_User)
	ON_COMMAND(ID_DATEI_IMPORTDATENBANK_IMPORT_ADDRESS, OnDateiImportdatenbankImport_Address)
	ON_UPDATE_COMMAND_UI(ID_DATEI_IMPORTDATENBANK_IMPORT, OnUpdateDateiImportdatenbankImport)
	ON_UPDATE_COMMAND_UI(ID_DATEI_IMPORTDATENBANK_IMPORT_USER, OnUpdateDateiImportdatenbankImport_User)
	ON_UPDATE_COMMAND_UI(ID_DATEI_IMPORTDATENBANK_IMPORT_ADDRESS, OnUpdateDateiImportdatenbankImport_Address)
	ON_COMMAND(ID_DATEI_IMPORTDATENBANK_NEUEDATENQUELLE, OnDateiImportdatenbankNeuedatenquelle)
	ON_UPDATE_COMMAND_UI(ID_DATEI_IMPORTDATENBANK_NEUEDATENQUELLE, OnUpdateDateiImportdatenbankNeuedatenquelle)
	ON_COMMAND(ID_BEARBEITEN_EINSTELLUNG, OnBearbeitenEinstellung)
	ON_UPDATE_COMMAND_UI(ID_BEARBEITEN_EINSTELLUNG, OnUpdateBearbeitenEinstellung)
	ON_COMMAND(IDM_PROJEKT_LOGO, OnProjektLogo)
	ON_UPDATE_COMMAND_UI(IDM_PROJEKT_LOGO, OnUpdateProjektLogo)
	ON_COMMAND(IDM_DATEI_NEUESLAYOUT, OnDateiNeueslayout)
	ON_UPDATE_COMMAND_UI(IDM_DATEI_NEUESLAYOUT, OnUpdateDateiNeueslayout)
	ON_COMMAND(AFX_ID_ERSTELLEN_LIVE, OnIdErstellenLive)
	ON_UPDATE_COMMAND_UI(AFX_ID_ERSTELLEN_LIVE, OnUpdateIdErstellenLive)
	ON_COMMAND(ID_SHOPDATEN_EXPORT_SUCH, OnShopdatenExportSuch)
	ON_UPDATE_COMMAND_UI(ID_SHOPDATEN_EXPORT_SUCH, OnUpdateShopdatenExportSuch)
	ON_COMMAND(IDM_DEL_SEARCH, OnDelSearch)
	ON_UPDATE_COMMAND_UI(IDM_DEL_SEARCH, OnUpdateDelSearch)
	ON_UPDATE_COMMAND_UI(ID_START_BROWSER, OnUpdateStartBrowser)
	ON_COMMAND(ID_START_BROWSER, OnStartBrowser)
	ON_COMMAND(ID_ERSTELLEN_DATENBANK, OnErstellenDatenbank)
	ON_UPDATE_COMMAND_UI(ID_ERSTELLEN_DATENBANK, OnUpdateErstellenDatenbank)
	ON_COMMAND(ID_ERSTELLEN_DATENBANK_LOKAL, OnErstellenDatenbankLokal)
	ON_UPDATE_COMMAND_UI(ID_ERSTELLEN_DATENBANK_LOKAL, OnUpdateErstellenDatenbankLokal)
	ON_COMMAND(ID_DATENBANK_OPTIONEN, OnDatenbankOptionen)
	ON_UPDATE_COMMAND_UI(ID_DATENBANK_OPTIONEN, OnUpdateDatenbankOptionen)
	ON_COMMAND(ID_DATEI_SUBKATALOG_LOESCHEN, OnDateiSubkatalogLoeschen)
	ON_COMMAND(IDM_DATEI_SUBKAT_NEU, OnDateiSubkatNeu)
	ON_COMMAND(IDM_DATEI_SUBKAT_IMPORT, OnDateiSubkatImport)
	ON_UPDATE_COMMAND_UI(IDM_DATEI_SUBKAT_IMPORT, OnUpdateDateiSubkatImport)
	ON_COMMAND(IDM_PROJ_BDD_ARTIKEL, OnProjBddArtikel)
	ON_UPDATE_COMMAND_UI(IDM_PROJ_BDD_ARTIKEL, OnUpdateProjBddArtikel)
	ON_COMMAND(IDM_PROJ_BDD_SUBC_ARTIKEL, OnProjBddSubcArtikel)
	ON_UPDATE_COMMAND_UI(IDM_PROJ_BDD_SUBC_ARTIKEL, OnUpdateProjBddSubcArtikel)
	ON_COMMAND(IDM_PROJ_BDD_USER, OnProjBddUser)
	ON_UPDATE_COMMAND_UI(IDM_PROJ_BDD_USER, OnUpdateProjBddUser)
	ON_COMMAND(ID_BENUTZERDEFINIERTEDATENFELDER_ADRESSEN, OnProjBddAdr)
	ON_UPDATE_COMMAND_UI(ID_BENUTZERDEFINIERTEDATENFELDER_ADRESSEN, OnUpdateProjBddAdr)
	ON_COMMAND(IDM_PROJ_BDD_MERCH, OnProjBddMerch)
	ON_UPDATE_COMMAND_UI(IDM_PROJ_BDD_MERCH, OnUpdateProjBddMerch)
	ON_COMMAND(ID_FILE_SAVE, OnFileSave)
	ON_COMMAND(ID_FILE_SAVE_AS, OnFileSaveAs)
	ON_COMMAND(ID_DATEI_SUBKATALOG_UMBENENNE, OnDateiSubkatalogUmbenenne)
	ON_CBN_SELCHANGE(IDC_SUBKATALOG, OnSelchangeSubkatalog)
	ON_COMMAND(IDM_ERST_SBULDER, OnSBuilder)
	ON_UPDATE_COMMAND_UI(IDM_ERST_SBULDER, OnUpdateSBuilder)
	ON_COMMAND(IDM_FORMATTOOLBAR, OnViewFormatToolbar)
	ON_UPDATE_COMMAND_UI(IDM_FORMATTOOLBAR, OnUpdateViewFormatToolbar)
	ON_COMMAND(ID_VIEW_TOOLBAR, OnViewToolbar)
	ON_UPDATE_COMMAND_UI(ID_VIEW_TOOLBAR, OnUpdateViewToolbar)
	ON_COMMAND(ID_VIEW_STATUS_BAR, OnViewStatusBar)
	ON_UPDATE_COMMAND_UI(ID_VIEW_STATUS_BAR, OnUpdateViewStatusBar)
	ON_COMMAND(ID_PROJ_DARST, OnProjDarst)
	ON_UPDATE_COMMAND_UI(ID_DATEI_SUBKATALOG_LOESCHEN, OnUpdateDateiSubkatLoeschen)
	ON_COMMAND(IDM_DATEI_SUBKAT_ALL_IMPORT, OnDateiSubkatAllImport)
	ON_UPDATE_COMMAND_UI(IDM_DATEI_SUBKAT_ALL_IMPORT, OnUpdateDateiSubkatAllImport)
	ON_COMMAND(IDM_TABS, OnTabs)
	ON_UPDATE_COMMAND_UI(IDM_TABS, OnUpdateTabs)
	ON_COMMAND(IDM_PROJ_BDD_AUFTRAG, OnProjBddAuftrag)
	ON_UPDATE_COMMAND_UI(IDM_PROJ_BDD_AUFTRAG, OnUpdateProjBddAuftrag)
	//}}AFX_MSG_MAP
	ON_COMMAND(ID_IMPORTAUSDATENBANK_IMPORTAUFTR, OnDateiImportdatenbankImport_Auftrag)
	ON_UPDATE_COMMAND_UI(ID_IMPORTAUSDATENBANK_IMPORTAUFTR, OnUpdateDateiImportdatenbankImport_Auftrag)
	ON_COMMAND(ID_MODULUEBERSICHT, OnModulverwaltung)
	ON_UPDATE_COMMAND_UI(ID_MODULUEBERSICHT, OnUpdateModulverwaltung)
	ON_COMMAND(ID_PROFIL_LADEN, OnProfilLaden)
	ON_COMMAND(ID_PROFIL_SPEICHERN, OnProfilSpeichern)
	ON_UPDATE_COMMAND_UI(ID_PROFIL_SPEICHERN, OnUpdateProfilSpeichern)
	ON_UPDATE_COMMAND_UI(ID_PROFIL_LADEN, OnUpdateProfilLaden)
	ON_COMMAND(ID_DATEI_IMPORTTEXTDATEIASSISTENT, OnDateiImporttextdateiassistent)
	ON_UPDATE_COMMAND_UI(ID_DATEI_IMPORTTEXTDATEIASSISTENT, OnUpdateDateiImporttextdateiassistent)
	ON_COMMAND(IDM_NEW_STAT_DEBUG, OnNewStatDebug)
	ON_CBN_SELCHANGE(IDC_ONOFFLINE, OnCbnSelchangeOnoffline)
	ON_COMMAND(ID_ERSETLLEN_CDSHOP, OnErsetllenCdshop)
	ON_UPDATE_COMMAND_UI(ID_ERSETLLEN_CDSHOP, OnUpdateErsetllenCdshop)
	ON_COMMAND(IDM_OD_ALTE_AUFTRAEGE_LOESCHEN, OnOdAlteAuftraegeLoeschen)
	ON_UPDATE_COMMAND_UI(IDM_OD_ALTE_AUFTRAEGE_LOESCHEN, OnUpdateOdAlteAuftraegeLoeschen)
	ON_COMMAND(ID_DEVTOOLS, OnDevtools)
	ON_COMMAND(IDM_PROJ_BDD_AUFTRAGPOS, OnProjBddAuftragpos)
	ON_UPDATE_COMMAND_UI(IDM_PROJ_BDD_AUFTRAGPOS, OnUpdateProjBddAuftragpos)
	ON_COMMAND(ID_Hilfe_Start, OnHilfeStart)
	ON_UPDATE_COMMAND_UI(ID_Hilfe_Start,OnUpdateHilfeStart)
	ON_COMMAND(IDM_PROJECT_NOTES, OnProjectNotes)
	ON_UPDATE_COMMAND_UI(IDM_PROJECT_NOTES,OnUpdateProjectNotes)
	ON_COMMAND(ID_SUBKATALOG_TEMPLATES_FROM_DIR, OnSubkatalogTemplatesFromDir)
	ON_UPDATE_COMMAND_UI(ID_SUBKATALOG_TEMPLATES_FROM_DIR, OnUpdateSubkatalogTemplatesFromDir)
	ON_COMMAND(ID_PROJEKT_BILDVERARBEITUNG, OnProjektBildverarbeitung)
	ON_UPDATE_COMMAND_UI(ID_PROJEKT_BILDVERARBEITUNG, OnUpdateProjektBildverarbeitung)
	ON_NOTIFY(TBN_DROPDOWN, AFX_IDW_TOOLBAR, OnToolbarDropDown)
	ON_COMMAND(ID_ANSICHT_HTML, OnAnsichtHtml)
	ON_UPDATE_COMMAND_UI(ID_ANSICHT_HTML, OnUpdateAnsichtHtml)
	ON_COMMAND(ID_IMPORTAUSDATENBANK_IMPORTMERCH, OnImportausdatenbankImportmerch)
	ON_UPDATE_COMMAND_UI(ID_IMPORTAUSDATENBANK_IMPORTMERCH, OnUpdateImportausdatenbankImportmerch)
	ON_COMMAND(ID_IMPORTAUSDATENBANK_IMPORTKIP, OnDateiImportdatenbankImport_Kip)
	ON_UPDATE_COMMAND_UI(ID_IMPORTAUSDATENBANK_IMPORTKIP, OnUpdateDateiImportausdatenbankImport_Kip)
	ON_COMMAND(ID_SUBKATALOG_ID, OnSubkatalogId)
	ON_UPDATE_COMMAND_UI(ID_SUBKATALOG_ID, OnUpdateSubkatalogId)

	ON_UPDATE_COMMAND_UI(ID_ACC_ERSTELLEN, OnUpdateAccErstellen)
	ON_COMMAND(ID_ACC_ERSTELLEN, OnAccErstellen)
	ON_UPDATE_COMMAND_UI(ID_ACC_DBANLEGEN, OnUpdateAccDbanlegen)
	ON_COMMAND(ID_ACC_DBANLEGEN, OnAccDbanlegen)
	ON_COMMAND(ID_SHOP_LOCK, OnShopLock)
	ON_UPDATE_COMMAND_UI(ID_SHOP_LOCK, OnUpdateShopLock)
	ON_COMMAND(ID_LANGZEITSTATISTIK_EINSTELLUNGEN, OnLangzeitstatistikEinstellungen)
	ON_UPDATE_COMMAND_UI(ID_LANGZEITSTATISTIK_EINSTELLUNGEN, OnUpdateLangzeitstatistikEinstellungen)
	ON_COMMAND(ID_BENUTZERDEFINIERTEDATENFELDER_OL2UPGRADE, OnBenutzerdefiniertedatenfelderOl2upgrade)
	ON_UPDATE_COMMAND_UI(ID_BENUTZERDEFINIERTEDATENFELDER_OL2UPGRADE, OnUpdateBenutzerdefiniertedatenfelderOl2upgrade)
	ON_COMMAND(IDM_PROJ_BENDEF_PAGE, &CIstoolDoc::OnProjBendefPage)
	ON_COMMAND(ID_PROJEKT_DESIGNANPASSEN, &CIstoolDoc::OnProjektDesignanpassen)
	ON_UPDATE_COMMAND_UI(ID_PROJEKT_DESIGNANPASSEN, &CIstoolDoc::OnUpdateProjektDesignanpassen)
	END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CIstoolDoc construction/destruction

CMultiMap CIstoolDoc::itemmap;


CIstoolDoc::CIstoolDoc()
{
	m_DocIsOpen = FALSE;
	SEP ="!_!";
	m_shop.pist = this;
	p_liveviewpi =  NULL; //wg, initialem DeleteContens
	auto_import = false;
	itemmap.InitHashTable(159071); // für Import
	 
	ppagemap = NULL; // hashes für WalkObj
	pitemmap = NULL;
	m_is_ep_basic = FALSE;
	cdenabler = unknown;
	bClosingApp = FALSE;
}

CIstoolDoc::~CIstoolDoc()
{
	//AfxMessageBox("x1");
}

BOOL CIstoolDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
	SetPathName("kein Shop geladen.ist",FALSE);
	SetTitle("kein Shop geladen");
	return TRUE;
}


UINT ThreadDoCopy(CString src, CString dest, int nMaxBackups, BOOL bSaving) {
	// Sonderbehandlung beim Speichern.
	// Hier wird eine eigene Datei benutzt, damit es nicht passieren kann,
	// dass bei mehrmaligem Speichern alle Backups korrupt überschrieben werden,
	// weil SP zwar korrupte Dateien speichert, dabei aber nicht abstürzt.
	/*if (bSaving) {
		dest += ".current";
	}*/

	// Schreibschutz aufheben, falls vorhanden
	CFileStatus fileStatus;
	if (CFile::GetStatus(dest, fileStatus)) {
		if (fileStatus.m_attribute & CFile::Attribute::readOnly) {
			fileStatus.m_attribute -= CFile::Attribute::readOnly;
			CFile::SetStatus(dest, fileStatus);
		}
	}

	/*
	if (!bSaving) {
		// Welche alten Backups müssen umkopiert werden?
		CStringList files;
		CString strCurBackup = dest;
		for (int i = 0; i < nMaxBackups; i++) {
			files.AddTail(strCurBackup);
			CString strNewExt = "";
			strNewExt.Format(".bak%03d", i+1);
			strCurBackup = dest + strNewExt;
		}

		// Alte Backups umkopieren
		POSITION pos = files.GetTailPosition();
		CString strBackupTarget = "";
		while (pos) {
			CString strCurFile = files.GetAt(pos);
			if (pos != files.GetTailPosition()) { // Letztes Mögliches Backup erst mal nur löschen.
				DeleteFile(strBackupTarget); // Backupziel löschen (ansonsten schlägt MoveFile fehl)
				if (!MoveFile(strCurFile,strBackupTarget)) { // Backup umbenennen
					DWORD dwErr = 0;
					CString strErr = "";
					CUtil::GetLastError_AsString(dwErr, strErr);
					
					int err = (int)dwErr;
					CString errcode = "";
					errcode.Format("%d", err);
					pISTOOLDOC->m_shop.myLogLine("ThreadDoCopy", "("+src+") rename, move failed (" + errcode + ")");
					if (err != ERROR_FILE_NOT_FOUND) {
						// Nur Abbruch wenn Fehler ungleich "nicht gefunden".
						// Beim ersten Mal exitieren ja noch keine Backups.
						CString errstr;
						errstr.Format("(ThreadDoCopy) Kann Datei nicht kopieren!\nFehlercode: %d\nFehlertext: %s\nvon %s\nnach %s",err,strErr,src,dest);
						pISTOOLDOC->m_shop.myMsgBox(errstr);
						return 0;
					}
				}
			}
			strBackupTarget = strCurFile;
			files.GetPrev(pos);
		}
	}
	*/

	// Eigentliches Backup erzeugen
	BOOL bStatus = CopyFile(src,dest,FALSE);
	if (!bStatus) {
		DWORD dwErr = GetLastError();
		CString strErr = "";
		CUtil::GetLastError_AsString(dwErr, strErr);

		int err = (int)dwErr;
		CString errstr;
		errstr.Format("Kann Datei nicht kopieren!\nFehlercode: %d\nFehlertext: %s\nvon %s\nnach %s",err,strErr,src,dest);
		pISTOOLDOC->m_shop.myMsgBox(errstr);
		return 0;
	}
	return 1;
}


// pParam Zeiger auf CString
UINT ThreadMakeBackup(LPVOID pParam) {
	ThreadMakeBackupData* pData = (ThreadMakeBackupData*)pParam;
	CString path = (LPCSTR) pData->strPathname;

	LPCTSTR pPath = path.GetBuffer(256);

	//Get File name
    LPCTSTR pT; 
 
    for (pT = pPath; *pPath; pPath = CharNext(pPath)) { 
        if ((pPath[0] == TEXT('\\') || pPath[0] == TEXT(':')) && pPath[1] && (pPath[1] != TEXT('\\'))) 
            pT = pPath + 1; 
    } 
 
	CString file = (LPCSTR) pT;
	
	CString dest = (LPCSTR)pData->strBackupDir;

	CString srcfilename = path;
	if (!path.IsEmpty()) { // Neues Projekt, noch keine ist-Datei eingetragen
		CStringList l;
		l.AddTail("");
		l.AddTail("c");
		l.AddTail("u");
		l.AddTail("lo");
		l.AddTail("l");

		CString curBackupDir = "";
		CString project = file.Left(file.GetLength()-4);
		
		if (!CreateDirectory(dest,NULL)) {
			if (GetLastError() != ERROR_ALREADY_EXISTS) {
				pISTOOLDOC->m_shop.myMsgBox("Kann Backup-Hauptverzeichnis '"+dest+"' nicht anlegen!");
				return 0;
			}
		}
		if (!CreateDirectory(dest + "\\" + project,NULL)) {
			if (GetLastError() != ERROR_ALREADY_EXISTS) {
				pISTOOLDOC->m_shop.myMsgBox("Kann Backup-Hauptverzeichnis '"+dest+"\\"+project+"' nicht anlegen!");
				return 0;
			}
		}


		{
			CTime tNow = CTime::GetCurrentTime();
			curBackupDir.Format("%s\\%s\\%04d-%02d-%02d--%02d-%02d-%02d", dest, project, tNow.GetYear(), tNow.GetMonth(), tNow.GetDay(), tNow.GetHour(), tNow.GetMinute(), tNow.GetSecond());
		}
		if (!CreateDirectory(curBackupDir,NULL)) {
			if (GetLastError() != ERROR_ALREADY_EXISTS) {
				pISTOOLDOC->m_shop.myMsgBox("Kann Backup-Hauptverzeichnis '"+curBackupDir+"' nicht anlegen!");
				return 0;
			}
		}

		//curBackupDir.Format("%s\\shoppilot-backup-%s-%04d-%02d-%02d", dest, file.Left(file.GetLength()-4), 0, 0, 0);

		POSITION pos = l.GetHeadPosition();
		while (pos) {
			CString postfix = l.GetAt(pos);
			CFileFind ff;
			if (ff.FindFile(path + postfix)) {
				if(!ThreadDoCopy(path + postfix, curBackupDir + "\\" + file + postfix, pData->nMaxBackups, pData->bOnSave)) {
					ff.Close(); 
					delete pData;
					return 0;
				}
			}
			ff.Close();
			l.GetNext(pos);
		}

		if (pData->nMaxBackups > 0) {
			CStringArray backups;

			CUtil::GetBackups(backups);

			// Lösche alte Backups falls nötig
			while (backups.GetCount() > pData->nMaxBackups) {
				CString todel = backups[0];
				backups.RemoveAt(0);
				CString logline = "";

				logline.Format("Lösche Backup (max=%d): %s", pData->nMaxBackups, todel);
				pISTOOLDOC->m_shop.myLogLine("Shop Backup", logline);

				{
					CFileFind ff;
					BOOL bWorking = ff.FindFile(todel + "\\*.*");
					while (bWorking) {
						bWorking = ff.FindNextFile();
						
						if (!ff.IsDots() && !ff.IsDirectory()) {
							DeleteFile(ff.GetFilePath());
						}
					}
				}
			   
				RemoveDirectory(todel);
				
			}
		}
	}
	delete pData;
	return 0;
}



/////////////////////////////////////////////////////////////////////////////
// CIstoolDoc serialization

void CIstoolDoc::Serialize(CArchive& ar)
{
	CFile* fp = ar.GetFile();

	CString pathl = fp->GetFilePath() + "l";
	CString pathu = fp->GetFilePath() + "u";
	CString pathc = fp->GetFilePath() + "c";

	CFile* fpl = NULL;
	CFile* fpu = NULL;
	CFile* fpc = NULL;

	int mode,fmode;
	
	if (ar.IsStoring()) { // nur zum laden benutzen !
		AfxMessageBox("Falscher Aufruf von serialize\n");
		return;
	}

	mode = CArchive::load;
	fmode = CFile::modeRead;
	
	int nVersion = ar.GetObjectSchema();
	if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;

	CFileStatus x; //testen ob Datei vorhanden ist
	if (!CFile::GetStatus(pathc,x)) { // alte version
			mypages.Serialize(ar);
			myitems.Serialize(ar);
			myframes.Serialize(ar);
			if (DOCVER >= 10) {
				myalists.Serialize(ar);
			}
			m_shop.Serialize(ar);
			if (DOCVER >= 7) {
				myextfiles.Serialize(ar);
			}
			if (DOCVER >= 8) {
				mystats.Serialize(ar);
			}
			if (DOCVER >= 15) {
				mysubitems.Serialize(ar);
			}
			if ((DOCVER >= 16) &&
				(DOCVER <= 144))
			{
				myuserlist.Serialize(ar);
			} 
			if (DOCVER >= 100) {
				myhaendlerlist.Serialize(ar);
				CDelItem::mydellist.Serialize(ar);
				CDelSItem::mydellist.Serialize(ar);
				if (DOCVER >= 128 ){
					CDelSItemEx::mydellist.Serialize(ar);
				}
				CDelPage::mydellist.Serialize(ar);
			} 
			if ((DOCVER >= 103) && (DOCVER <= 144)) {
				CDelUser::mydellist.Serialize(ar);
			}
			if (DOCVER >= 103) {
				CDelHaendler::mydellist.Serialize(ar);
			}
			if (DOCVER >= 130) {
				CDelHaendlerAufschlag::mydellist.Serialize(ar);
				CDelAufschlag::mydellist.Serialize(ar);
			}
			if (DOCVER >= 104) {
				mysubcatalogs.Serialize(ar);
			}
			if (DOCVER >= 105) {
				CDelItemEx::mydellist.Serialize(ar);
				CDelPageEx::mydellist.Serialize(ar);
			}
			// Benutzerdefinierte Daten
			if (DOCVER >= 120) {
				CItem::extra_attrib_name.Serialize(ar);		
				CItemEx::extra_attrib_name.Serialize(ar);		
			}


			// Versand oder Zahlungskosten
			if (DOCVER >= 121 ){
				myaufschlaglist.Serialize(ar);
			}
			if ((DOCVER >= 122 )  && (DOCVER <= 144)) {
				CUserData::extra_attrib_name.Serialize(ar);		
			}

			
			//Formulare
			if (DOCVER >= 134 ){
				myforms.Serialize(ar);
			}

			// VisualForms Daten
			if (DOCVER >= 137 ){
				m_VisualFormsSeiten.Serialize(ar);
				m_VisualFormsLinien.Serialize(ar);
			}
			
			// VisualForms mit Texten
			if (DOCVER >= 138 )
				m_VisualFormsTexte.Serialize(ar);

		}
	else { //neue Verison 2.0
		fpl = new CFile(pathl,fmode);
		fpu = new CFile(pathu,fmode);
		fpc = new CFile(pathc,fmode);

		// Dateien wurden erfolgreich geöffnet.
		// Dann kann jetzt das Arbeitsverzeichnis auf das Projektverzeichnis gesetzt werden.
		SetCurrentDirectory(pathc.Left(pathc.ReverseFind('\\')+1));

		CArchive arl(fpl,mode,8192*2);
		CArchive aru(fpu,mode,8192*2);
		CArchive arc(fpc,mode,8192*2);

		int schema;  //Version
		ar >> schema;
		DOCVER = schema;	

	

		m_shop.Serialize(ar);



		if (DOCVER <= 155 ){ // pre e2.50

			myextfiles.Serialize(ar);  
			// Serialisierung der VisualForms-Daten
			m_VisualFormsSeiten.Serialize(ar);
			m_VisualFormsLinien.Serialize(ar);
			m_VisualFormsTexte.Serialize(ar);
		}
		mysubcatalogs.Serialize(ar);
		// Module
		if (DOCVER >= 152) {
			m_module.Serialize(ar);
		}
		if (DOCVER == 155 ){
			myufiles.Serialize(ar);
		}

		//Benutzerdefinierte Daten
		m_pMListView->saveListHeader();

		mypages.Serialize(arc);
		myitems.Serialize(arc);
		myframes.Serialize(arc);

		CFrame * f; // testen, ob FT_HAENDLER enthalten
		BOOL found = false;
		POSITION p = myframes.GetHeadPosition();
		while (p) { 
			f = myframes.GetAt(p);
			if (f->GetType() == CFrame::FT_HAENDLER) {
				found  = true;
			}
			if (f->GetType() == CFrame::FT_ORDER) {
				f->SetDescription("Bestellung");
			}
			myframes.GetNext(p);
		}
		if (!found) { // wenn nicht, neuen anlegen
			f = new CFrame();
			f->SetType(CFrame::FT_HAENDLER);
		    myframes.AddTail(f);
		}

		myalists.Serialize(arc);
		mysubitems.Serialize(arc);
		myhaendlerlist.Serialize(arc);

		CDelItem::mydellist.Serialize(arc);
		CDelSItem::mydellist.Serialize(arc);
		CDelSItemEx::mydellist.Serialize(arc);
		CDelPage::mydellist.Serialize(arc);
		CDelHaendler::mydellist.Serialize(arc);
		CDelHaendlerAufschlag::mydellist.Serialize(arc);
		CDelAufschlag::mydellist.Serialize(arc);
		CDelItemEx::mydellist.Serialize(arc);
		CDelPageEx::mydellist.Serialize(arc);
		if (DOCVER >= 150 ){
			CDelOrderItem::mydellist.Serialize(arc);
		}
		
		CItem::extra_attrib_name.Serialize(arc);
		CItemEx::extra_attrib_name.Serialize(arc);

	// Vorbelegungen für alte Versionen
		if (DOCVER >= 150 ){
			COrderItem::extra_attrib_name.Serialize(arc);		
		}
		//Zahlung und Versandkosten
		myaufschlaglist.Serialize(arc);

		// Lieferzonen
		if (DOCVER >= 149 ){
			myzonenlist.Serialize(arc);
		}

		myforms.Serialize(arc);

		if (DOCVER >= 156 ){ //e2.50
			myextfiles.Serialize(arc); //e2.50
			m_VisualFormsSeiten.Serialize(arc); //e2.50
			m_VisualFormsLinien.Serialize(arc); //e2.50
			m_VisualFormsTexte.Serialize(arc); //e2.50
			myufiles.Serialize(arc); //e2.50

			// e2.50
			COrderList::extra_attrib_name.Serialize(arc);		
		}

		if (DOCVER >= 159) {
			myautogenimages.Serialize(arc);
		}

		//alle User Objekte von aru
		myuserlist.Serialize(aru);
		TRACE("[INIT] serialized %d users\n", myuserlist.GetCount());
		CDelUser::mydellist.Serialize(aru);
		TRACE("[INIT] serialized %d delusers\n", CDelUser::mydellist.GetCount());
		CUserData::extra_attrib_name.Serialize(aru);
		mykfilter.Serialize(aru);

		if (DOCVER >= 173) {
			myaddresslist.Serialize(aru);
			TRACE("[INIT] serialized %d addresses\n", myaddresslist.GetCount());
			CDelAddress::mydellist.Serialize(aru);
			TRACE("[INIT] serialized %d delusers\n", CDelAddress::mydellist.GetCount());
			CAddressData::extra_attrib_name.Serialize(aru);
			// hier Einlesen von istu CAddressData::extra_attrib_name verhindern
		}

		//alle Stat Objekte von arl
		mystats.Serialize(arl);

		// Benutzerdefinierte Daten
		if (DOCVER >= 162) {
			CHaendlerData::extra_attrib_name.Serialize(arc);		
		}

		if (DOCVER >=164){
			CDelSynonym::mydellist.Serialize(arc);
		}

		if (DOCVER >= 168) {
			myDelAListList.Serialize(arc);
		}
		// Benutdef. Felder CPage
		if (DOCVER >= 175 )
			CPage::extra_attrib_name.Serialize(arc);		

		// CKip
		if (DOCVER >= 177 ) {
			mykiplist.Serialize(arc);
			CKip::extra_attrib_name.Serialize(arc);
			CDelKip::mydellist.Serialize(arc);
		}
	}		

	//repair forms
	BOOL posfound,negfound;

	CTypedPtrList < CObList, CFormObj*> tempforms;

	POSITION p;
	p = mypages.GetHeadPosition();
	while (p) {
		CPage* pg = mypages.GetAt(p);
		if (pg->GetType() == CPage::PT_FORM) {
			posfound = FALSE;
			negfound = FALSE;
			POSITION fpos = myforms.GetHeadPosition();
			while (fpos) {
				CFormObj* pf = myforms.GetAt(fpos);
				if ((CString)pg->GetIdNr() == (CString) pf->GetPageRef()) {
					if (pf->rtype == CFormObj::CResultState::CR_POSITIVE) {
						tempforms.AddTail(pf);
						posfound = TRUE;
					} else {
						tempforms.AddTail(pf);
						negfound = TRUE;
					}
				}
				if (posfound && negfound) break;
				myforms.GetNext(fpos);
			}
		}
		mypages.GetNext(p);

	}

	myforms.RemoveAll();

	POSITION fpos = tempforms.GetHeadPosition();
	while (fpos) {
		CFormObj* pf = tempforms.GetAt(fpos);
		myforms.AddTail(pf);
		tempforms.GetNext(fpos);
	}

	// Vorbelegungen für alte Versionen
	if (DOCVER < 125 ){
		CItem::AddStandardAttribNames();
	}
	
	// Vorbelegungen für alte Versionen
	/*if (DOCVER < 140 ){
		CItem::AddStandardAttribNames2();
	}*/ // Entfernt, da STAFFELMENGE4 und STAFFELPREIS schon in AddStandardAttribNames
		// angelegt werden

	// Varianten für Subkatalog hinzufügen
	if (DOCVER < 128 ){
		AddSubItemEx();
	}

	//feste Attribute für Subitems hinzufügen
	if (DOCVER < 129 ){
		CItem::AddSubitemStandardAttribNames();
	}

	// Vorbelegungen für alte Versionen
	if (DOCVER < 145 ){
		CUserData::AddStandardAttribNames();
	}

	// Vorbelegungen für alte Versionen
	if (DOCVER < 147 ){
		CUserData::AddStandardAttribNames2();
	}

	// Problem wenn Shop neu angelegt wurde.
	// Dann sind die extra_attrib_names leer und werden auch leer serialisiert.
	if ((DOCVER < 156) || (COrderItem::extra_attrib_name.GetCount() == 0)){
		COrderItem::extra_attrib_name.RemoveAll();
		COrderItem::AddStandardAttribNames();
	}

	// Problem wenn Shop neu angelegt wurde.
	// Dann sind die extra_attrib_names leer und werden auch leer serialisiert.
	if ((DOCVER < 161) || (CHaendlerData::extra_attrib_name.GetCount() == 0)){
		CHaendlerData::extra_attrib_name.RemoveAll();
		CHaendlerData::AddStandardAttribNames();
	}

	if ((DOCVER < 161) || (CHaendlerData::extra_attrib_name.GetCount() == 0)){
		CHaendlerData::extra_attrib_name.RemoveAll();
		CHaendlerData::AddStandardAttribNames();
	}

	if (DOCVER < 174) {
		// zuviel angelegte StandardAttribNames löschen
		POSITION pos = CAddressData::extra_attrib_name.GetTailPosition();
		int count =  1; 
		while (pos && count) {
	   		CCatAttribName* an = CAddressData::extra_attrib_name.GetAt(pos);
			if (an->name && (an->datatype > CCatAttribName::BDD_MAX)) {
				CAddressData::extra_attrib_name.RemoveAt(pos);	
			}

			count = CAddressData::extra_attrib_name.GetCount();
			CAddressData::extra_attrib_name.GetPrev(pos);
		}
		// wieder einmal hinzufügen
		CAddressData::AddStandardAttribNames();
	}

	if (DOCVER < 166) {
		// Von alter Version updaten
		/*
			Die Feldzuordnungen waren fälschlicherweise für ALLE Subkataloge identisch.
			Das wird hier korrigiert und die alten Zuordnungen dabei übernommen.
		*/
		POSITION pos_subcat = mysubcatalogs.GetHeadPosition();
		while (pos_subcat) {
			CSubCatalog *pSubcat = mysubcatalogs.GetAt(pos_subcat);
			
			POSITION pos = CItemEx::extra_attrib_name.GetHeadPosition();
			while (pos) {
				CCatAttribName* pAttr = CItemEx::extra_attrib_name.GetAt(pos);
				
				od_selected_attrib* pnew = new od_selected_attrib;
				pnew->name = pAttr->extname;
				pnew->description = pAttr->name;
				pSubcat->subcat_extra_attribs.AddTail(pnew);

				CItemEx::extra_attrib_name.GetNext(pos);
			}

			mysubcatalogs.GetNext(pos_subcat);
		}
	}

	
	CHaendlerData::AddStandardAttribNames2();

	if (DOCVER < 177) {
		pISTOOLDOC->m_shop.dra_kip =  true; //Sicherheitshalber abschalten, wenn die KIP schon in Verwendung sein sollte
		CKip::AddStandardAttribNames();
	} else {
		while (CKip::extra_attrib_name.GetCount() > 12) { // Anzahl der Attributnamen in CKip. In einer Vorversion konnte sich die Attributliste verlängern, wenn man
			// ein neues Projekt geladen hat ohne spilot.exe zu schließen.
			CKip::extra_attrib_name.RemoveTail();
		}
	}


	if (DOCVER != SCHEMA) {
		int i = AfxMessageBox("Achtung: Die Dateien des Projekts (*.ist*) entstammen einer älteren Version.\n\
Die Dateien werden beim Abspeichern konvertiert.\n\
Es wird dringend empfohlen vor der Konvertierung eine\nSicherheitskopie der Orginaldateien zu erstellen !\n\
Falls Sie kein Kopie haben, beenden Sie das Programm jetzt OHNE ABZUSPEICHERN !\n\n\
Beachten Sie ausserdem:\n\
- Die Datenbank muss evtl. neu angelegt werden. Erlauben Sie hier das Löschen\n\
aller Tabellen.",MB_ICONEXCLAMATION);
	}

	m_shop.m_bwegdaten_naendern = FALSE; //damit beim Datenbank neu Anlegen alles neu angelegt wird.

/*
	//repair subitems
	CMultiMap simap;
	//doppelte löschen 
	POSITION pos = mysubitems.GetHeadPosition();
	while (pos) {
		CSubItem* pf = mysubitems.GetAt(pos);
		if (!simap.Find(pf->GetIdNr()) ) {
			simap.Insert(pf->GetIdNr(),pf);
			mysubitems.GetNext(pos);
		} else {
			POSITION ptemp = pos;
		    mysubitems.GetNext(pos);
			mysubitems.RemoveAt(ptemp);
			// keine gespeicherten delete Statements erzeugen
			pf->create_no_delobj = TRUE;
			delete pf;
			pf->create_no_delobj = FALSE;
		}
	}
	*/

	UpdateSubcatOptions();
	InitDataLinks();

	// Falls das aus irgendeinem Grund mal anders serialisiert wurde...
	if (!CUtil::IsLicenseRangeValid(
			m_shop.WebServer,
			m_shop.LicenseKey, 
			999999)
	) {
		m_shop.dra_items = FALSE;
		m_shop.dra_pages = FALSE;
		m_shop.dra_lists = FALSE;
	}

	if (fpl) delete fpl; 
	if (fpu) delete fpu; 
	if (fpc) delete fpc; 
}

/////////////////////////////////////////////////////////////////////////////
// CIstoolDoc diagnostics

#ifdef _DEBUG
void CIstoolDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CIstoolDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);

}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CIstoolDoc commands

BOOL CIstoolDoc::OnOpenDocument(LPCTSTR lpszPathName) 
{
	if (!CUtil::CheckFileExtension((CString)lpszPathName, "ist")) return FALSE; 

	CString DocumentDir = admin.GetFilenames(lpszPathName);
	m_shop.m_Catalog = DocumentDir;

	CString pathnameBAK = m_pathname;
	CString catalogBAK = m_shop.m_Catalog;

	m_pathname = lpszPathName;
	m_shop.m_Catalog = DocumentDir;

	// alle INI-Einträge auf Projektebene
	Cpilotini::InitializeINIFile(this);
	// iboshop.cgi bzw. iboshop.pl entsprechend der project.ini einstellen
    CString test;
	test  = Cpilotini::GetProjectProfileString("cgi","extension");
	if (test=="pl") CC_iboshop = "iboshop.pl";
	else CC_iboshop = "iboshop.cgi";
	m_shop.iboshop.SetFilename(CC_iboshop);

	CString Mode = Cpilotini::GetProjectProfileString("multiuser","share");
	if ( Mode == CString("exclusive")) {
		if(!admin.ExclusiveOpenAllowed()) return FALSE;
	}
	if ( Mode == CString("multiuser")) {
		if(!admin.RegisterUser())
			return FALSE;
	}

	if (!CDocument::OnOpenDocument(lpszPathName)) {
		CStringArray backups;
		if (CUtil::GetBackups(backups)) {
			// Mindestens 1 Backup vorhanden: Meldung ausgeben

			CBackupRestoreDlg dlg;
			dlg.DoModal();

/*
			AfxMessageBox("Die Projektdateien sind beschädigt.\n\
Die letzten Backups der Projektdateien befinden sich im Verzeichnis:\n\
\t"+strBackupDir+"\n\n\
Schliessen Sie ShopPilot nun wieder.\n\
Sichern Sie dann alle Projektdateien und Backups in ein neues Verzeichnis und\n\
kopieren Sie danach das gewünschte Backup in das aktuelle Projektverzeichnis.\n\n\
Möchten Sie ein älteres als das letzte Backup einspielen,\n\
achten Sie darauf die Dateiendung (bak*) zu entfernen.", MB_ICONSTOP);
*/
		}

		m_pathname = pathnameBAK;
		m_shop.m_Catalog = catalogBAK;

		return FALSE;
	}

	// Nochmal setzen, zumindest m_shop.m_Catalog scheint nämlich in CDocument::OnOpenDocument(lpszPathName) geleert zu werden...
	m_pathname = lpszPathName;
	m_shop.m_Catalog = DocumentDir;

	m_shop.openLogFile();

	ThreadMakeBackupData *data = new ThreadMakeBackupData;
	CUtil::GetThreadMakeBackupData(data);

	if (data->nMaxBackups > 0) {
		// Backuperstellung in eigenem Thread nur verwenden, wenn SP nicht per Kommandozeile gestartet wurde.
		// Andernfalls kann es u.U. vorkommen, dass eine grosse Projektdatei noch per CopyFile kopiert wird,
		// während das Projekt schon gespeichert wird. 
		// Dabei würde dann eine Zugriffsverletzung auftreten, da CopyFile die Datei exklusiv öffnet.
		if (((CIstoolApp*) AfxGetApp())->AutoFlag) {
			ThreadMakeBackup((LPVOID)data); // Direktaufruf, Rücksprung erfolgt erst, wenn alle Backups angelegt wurden.
		} else {
			AfxBeginThread(ThreadMakeBackup,data);
		}
	}
	
	m_DocIsOpen=TRUE;
	
	p_liveviewpi =  NULL;
	if (!(  Cpilotini::GetSPilotProfileString("liveview","status")==(CString)"off"))
	{
		CString Cgi;
		if (!m_shop.LocCgiOnSrvAlias.IsEmpty())
					Cgi = m_shop.LocCgiOnSrvAlias;
		else
					Cgi = m_shop.LocCgiOnServer;
		CString port;
		int i = m_shop.LocWebServer.Find(":",10);
		if (i >= 10) {
			port = m_shop.LocWebServer.Right(m_shop.LocWebServer.GetLength() - i - 1);
		} else port = "80";

		p_liveviewpi = CUtil::StartLiveView(m_shop.m_Catalog,
			Cgi + "/",
			m_shop.CatalogOnServer + "/", port);
	}
	// Sprachdatei einlesen
//	CSprache sprache(this);
//	sprache.ReadLanguageFile(m_shop.lang_name);


// falls die Datei noch nicht existiert aus bin kopieren
	CopyFile( ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/mytexts.pm",m_shop.m_Catalog + "/" +  CC_mytexts,TRUE);

	CUtil::DecTrenner="";
	//Testen, ob Dezimaltrenner vorhanden ist.
	CString m =  "21.23";
	CUtil::FormatMoney(m, this);
	// Combobox fuer Subkatalogauswahl
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	d->RemoveAll();

	// Combobox fuer OnOffline
	d->initOnOffline(m_shop.m_destin);


	// KatalogID des ersten Eintrag holen
	POSITION p = myitems.GetHeadPosition();
	int subcatid = 0;
	if (p) {
		CItem *it = (CItem *) myitems.GetAt(p);
		while (it->linkobj && it) { // erster Artikel der keine Verknüpfung ist finden
			it = (CItem*) it->linkobj;
		}
		if (it->itemexroot)  subcatid = (it->itemexroot)->subcatid;
	}

	p = mysubcatalogs.GetHeadPosition();
	CSubCatalog *firstsubcat = NULL;
	while (p) 
	{
		CSubCatalog *s = (CSubCatalog*) mysubcatalogs.GetAt(p);
		// index merken
		if (s->subcatid == subcatid) {
			CString nr;
			nr.Format("%2d - %s (%s)",s->subcatid,s->name,s->langname);
			firstsubcat = s; d->insertCombo((void*)s,nr);
		}
		else {
			CString nr;
			nr.Format("%2d - %s (%s)",s->subcatid,s->name,s->langname);
			d->insertCombo((void*) s,nr);
		}
		mysubcatalogs.GetNext(p);
	}
	d->SetSelect((void*) firstsubcat);

	//Kennzeichen für Gutschein
	CItem::VoucherPrefix =  Cpilotini::GetProjectProfileString("voucher","prefix");

	ReadjustSubkatalog();
	
	//m_pMListView->SetupDynColumns();

	// Sheets deaktivieren
	pMFRAME->inactivate_sheet_views();

	// Projektbeschreibung anzeigen
	OnProjectNotes();

	if (m_pTabView) 	
		m_pTabView->m_t_files.m_bFirstStart = true;

	// DevTools
	{
		CString filename = m_shop.m_Catalog + "\\" + DevTools::Const::constSettingsfilename;
		CFileFind ff;
		if (ff.FindFile(filename)) {
			if (AfxMessageBox("Einstellungsdatei gefunden.\nSollen die Einstellungen geladen werden?", MB_YESNO) == IDYES) {
				CDevTools devtools(this);
				if (devtools.LoadSettingsFile(filename)) {
					devtools.ShowSettingsBox("Einstellungen übernommen");
					SetModifiedFlag();
				} else {
					AfxMessageBox("Konnte Datei nicht öffnen");
				}
			}
		}
	}

/*	int ret;
	ret = CUtil::DoesProjectNotMatchLicense(m_shop.WebServer,m_shop.LicenseKey);
	if (ret) {
		if (ret == 1) {
			AfxMessageBox("Die Software passt nicht zur Lizenz des Shop-Projekts:\nOL Projekt mit Standardversion!");
			return FALSE;
		}
		if (ret == 2) {
			AfxMessageBox("Die Software passt nicht zur Lizenz des Shop-Projekts:\nNicht OL Projekt mit OL-Version!");
			return FALSE;
		}
	}
*/
	

	{
		// Checken, ob Voraussetzungen für 3.0 gegeben

		BOOL KundenID_Found = FALSE;
		BOOL SessionID_Found = FALSE;
		BOOL Rabatt_Found = FALSE;
		BOOL VersandK_Found = FALSE;
		BOOL Mindermenge_Found = FALSE;
		BOOL Zahlkosten_Found = FALSE;
		BOOL AndereKosten_Found = FALSE;

		POSITION p = COrderItem::extra_attrib_name.GetHeadPosition();
		while(p) {
			CCatAttribName * an = COrderItem::extra_attrib_name.GetAt(p);
			if ((an->colname.IsEmpty()) && (an->datatype > CCatAttribName::BDD_MAX)) {
				if (an->name == DN_ANREDE) an->colname = CN_ANREDE;
				if (an->name == DN_FIRMA) an->colname = CN_FIRMA;
				if (an->name == DN_FAX) an->colname = CN_FAX;
				if (an->name == DN_EMAIL) an->colname = CN_EMAIL;
				if (an->name == DN_PLZ) an->colname = CN_PLZ;
				if (an->name == DN_STRASSE) an->colname = CN_STRASSE;
				if (an->name == DN_TEL) an->colname = CN_TEL;
				if (an->name == DN_VORNAME) an->colname = CN_VORNAME;
				if (an->name == DN_NAME) an->colname = CN_NAME;
				if (an->name == DN_ORT) an->colname = CN_ORT;
				if (an->name == DN_LKZ) an->colname = CN_LKZ;

				if (an->name == DN_ORDERNR)   {  an->colname = CN_ORDERNR;
												 an->visible = TRUE; // Mindestens die Auftragsnummer muss sichtbar sein
											     an->datatype = CCatAttribName::INT_INT;}
				if (an->name == DN_ORDERDATE) {  an->colname = CN_ORDERDATE;
											     an->datatype = CCatAttribName::INT_INT;}
				if (an->name == DN_TRACKINGCODE) an->colname = CN_TRACKINGCODE;
				if (an->name == DN_NOTI_TYPE)  { an->colname = CN_NOTI_TYPE;
 											     an->datatype = CCatAttribName::INT_INT;}
				if (an->name == DN_STATUS)     { an->colname = CN_STATUS;
 											     an->datatype = CCatAttribName::INT_INT;}
				if (an->name == DN_KUNDENID)   { KundenID_Found = TRUE; 
												 an->colname = CN_KUNDENID;
 											     an->datatype = CCatAttribName::INT_TEXT40;}

				if (an->name == DN_SESSIONID)   { SessionID_Found = TRUE;
												 an->name     = DN_SESSIONID;
												 an->colname  = CN_SESSIONID;
											     an->datatype = CCatAttribName::INT_TEXT25;}

				if (an->name == DN_HAENDLER)   { an->colname = CN_HAENDLER;
 											     an->datatype = CCatAttribName::INT_TEXT25;}
				if (an->name == DN_SUBCATID)   { an->colname = CN_SUBCATID;
 												 an->datatype = CCatAttribName::INT_INT;}
				if (an->name == DN_ZAHLUNG) {    an->colname = CN_ZAHLUNG;
											     an->datatype = CCatAttribName::INT_INT;}
				// Spalte wird nicht benutzt (wg. Upgrade von Zwischenständen noch vorhanden)
				if (an->name == DN_VERSAND) {    an->colname = CN_VERSAND;
											     an->datatype = CCatAttribName::INT_INT;}
			} else { // Benutzerdefinierte Felder, die noch keinen Spaltennamen haben
				if (an->colname == "") {
					an->colname = an->name;
				}
			}
			COrderItem::extra_attrib_name.GetNext(p);
		}
		if (!SessionID_Found) {
			CCatAttribName*pan = new CCatAttribName();
			COrderItem::extra_attrib_name.AddHead(pan);
			pan->name     = DN_SESSIONID;
			pan->colname  = CN_SESSIONID;
			pan->datatype = CCatAttribName::INT_TEXT25;
			pan->visible = FALSE;
			pan->size =  0;
			pan->order = 0;
			pan->sorttype = dtSTRING;
		}
		if (!KundenID_Found) {
//				AfxMessageBox("Kunden_ID");
			CCatAttribName* pan = new CCatAttribName();
			COrderItem::extra_attrib_name.AddTail(pan);
			pan->name     = DN_KUNDENID;
			pan->colname  = CN_KUNDENID;
			pan->datatype = CCatAttribName::INT_TEXT25;
			pan->visible = TRUE;
			pan->size = 80;
			pan->order = 18;
			pan->sorttype = dtSTRING;
		}

	}
	if (CUtil::LicenseGetSubCats(m_shop.WebServer,m_shop.LicenseKey) == 0) {
		#if defined _DEMO
			m_is_ep_basic = FALSE;  //Testversion auch mit Import
		#else
			m_is_ep_basic = TRUE;
		#endif
	}


	return TRUE;
}



BOOL CIstoolDoc::OnSaveDocument(LPCTSTR lpszPathName) 
{
/**********************/
#ifdef _DEBUG
CMemoryState oldstate, newstate, diffstate;
oldstate.Checkpoint();
#endif
/**********************/	

	// ahe: Überbleibsel aus Profi Version, also nicht mehr benötigt.
	// Kostet ansonsten beim Speichern einiges an Zeit.
	//Katalog(1); // Katalog sicheren

/**********************/
#ifdef _DEBUG
newstate.Checkpoint();
diffstate.Difference(oldstate, newstate);
diffstate.DumpStatistics();
//oldstate.DumpAllObjectsSince();
#endif
/**********************/
	

	// Admin
	if (HAS_ACCESS_TO_CMD(IDR_SAVE_ADMIN)) {

		CFileException fe;
		CFile* pFile = NULL;
		pFile = GetFile(lpszPathName, CFile::modeCreate |
			CFile::modeReadWrite | CFile::shareExclusive, &fe);

		if (pFile == NULL)
		{
			CString errmsg = CUtil::ProcessFileException(&fe);
			AfxMessageBox(errmsg);
			return FALSE;
		}

		CArchive ar(pFile, CArchive::store | CArchive::bNoFlushOnDelete,8192*2);
		ar.m_pDocument = this;
		ar.m_bForceFlat = FALSE;

		try
		{
			CWaitCursor wait;
			ar << SCHEMA; // Version

			m_shop.Serialize(ar);

//         --> nach itsc
//			myextfiles.Serialize(ar);

			// Serialisierung der VisualForms-Daten --> nach itsc
/*			m_VisualFormsSeiten.Serialize(ar);
			m_VisualFormsLinien.Serialize(ar);
			m_VisualFormsTexte.Serialize(ar);  */

			mysubcatalogs.Serialize(ar);
			m_module.Serialize(ar);

//         --> nach itsc
//			myufiles.Serialize(ar);

			ar.Close();
			ReleaseFile(pFile, FALSE);
		}
		catch (CFileException* fe) 
		{
			ReleaseFile(pFile, TRUE);
			TRY
			{
				CString errmsg = CUtil::ProcessFileException(fe);
				AfxMessageBox(errmsg);				
			}
			END_TRY
//			DELETE_EXCEPTION(e);
			return FALSE;
		}
		catch (CException* e)
		{
			ReleaseFile(pFile, TRUE);
			TRY
			{
				ReportSaveLoadException(lpszPathName, e,
					TRUE, AFX_IDP_FAILED_TO_SAVE_DOC);
			}
			END_TRY
//			DELETE_EXCEPTION(e);
			return FALSE;
		}
	}
	// Katalog
	if (HAS_ACCESS_TO_CMD(IDR_SAVE_CATALOG)) {
		CFileException fe;
		CFile* pFile = NULL;
		CString filename =  (CString) lpszPathName + "c";
		pFile = GetFile(filename, CFile::modeCreate |
			CFile::modeReadWrite | CFile::shareExclusive, &fe);

		if (pFile == NULL)
		{
			CString errmsg = CUtil::ProcessFileException(&fe);
			AfxMessageBox(errmsg);
			return FALSE;
		}

		CArchive arc(pFile, CArchive::store | CArchive::bNoFlushOnDelete,8192*4);
		arc.m_pDocument = this;
		arc.m_bForceFlat = FALSE;

		try
		{
			CWaitCursor wait;
			mypages.Serialize(arc);
			myitems.Serialize(arc);
			myframes.Serialize(arc);
			myalists.Serialize(arc);
			mysubitems.Serialize(arc);
			myhaendlerlist.Serialize(arc);

			CDelItem::mydellist.Serialize(arc);
			CDelSItem::mydellist.Serialize(arc);
			CDelSItemEx::mydellist.Serialize(arc);
			CDelPage::mydellist.Serialize(arc);
			CDelHaendler::mydellist.Serialize(arc);
			CDelHaendlerAufschlag::mydellist.Serialize(arc);
			CDelAufschlag::mydellist.Serialize(arc);
			CDelItemEx::mydellist.Serialize(arc);
			CDelPageEx::mydellist.Serialize(arc);
			CDelOrderItem::mydellist.Serialize(arc);
			
			
			//Benutzerdefinierte Daten
			m_pMListView->saveListHeader(); //aktualisieren
			CItem::extra_attrib_name.Serialize(arc);		
			CItemEx::extra_attrib_name.Serialize(arc);		
			COrderItem::extra_attrib_name.Serialize(arc);

			//Zahlung und Versandkosten
			myaufschlaglist.Serialize(arc);
			myzonenlist.Serialize(arc);
			myforms.Serialize(arc);

			// aus *ist übernommen e2.50
			myextfiles.Serialize(arc);
			m_VisualFormsSeiten.Serialize(arc);
			m_VisualFormsLinien.Serialize(arc);
			m_VisualFormsTexte.Serialize(arc);
			myufiles.Serialize(arc);

			// e2.50
			COrderList::extra_attrib_name.Serialize(arc);		
			myautogenimages.Serialize(arc);

			CHaendlerData::extra_attrib_name.Serialize(arc);
			
			
			CDelSynonym::mydellist.Serialize(arc); // Für SCHEMA 164

			if (SCHEMA >= 168) {
				myDelAListList.Serialize(arc);
			}
			
			CPage::extra_attrib_name.Serialize(arc); //für Schema 175

			mykiplist.Serialize(arc);  //für Schema 177
			CKip::extra_attrib_name.Serialize(arc);
			CDelKip::mydellist.Serialize(arc);


			arc.Close();
			ReleaseFile(pFile, FALSE);
		}
		catch (CFileException* fe) 
		{
			ReleaseFile(pFile, TRUE);
			TRY
			{
				CString errmsg = CUtil::ProcessFileException(fe);
				AfxMessageBox(errmsg);				
			}
			END_TRY
//			DELETE_EXCEPTION(e);
			return FALSE;
		}
		catch (CException* e)
		{
			ReleaseFile(pFile, TRUE);
			TRY
			{
				TCHAR   szCause[255];
				CString strFormatted;

				e->GetErrorMessage(szCause, 255);

				// (in real life, it's probably more
				// appropriate to read this from
				//  a string resource so it would be easy to
				// localize)

				//strFormatted = _T("The data file could not be opened because of this error: ");
				strFormatted.Format("%s", szCause);

				m_shop.myMsgBox("Error 2: " + strFormatted, MB_OK, 1);

				ReportSaveLoadException(lpszPathName, e,
					TRUE, AFX_IDP_FAILED_TO_SAVE_DOC);
			}
			END_TRY
//			DELETE_EXCEPTION(e);
			return FALSE;
		}
	}
	// User 
	if (HAS_ACCESS_TO_CMD(IDR_SAVE_ORDERS)) {

		CFileException fe;
		CFile* pFile = NULL;
		CString filename =  (CString) lpszPathName + "u";
		pFile = GetFile(filename, CFile::modeCreate |
			CFile::modeReadWrite | CFile::shareExclusive, &fe);

		if (pFile == NULL)
		{
			CString errmsg = CUtil::ProcessFileException(&fe);
			AfxMessageBox(errmsg);
			return FALSE;
		}

		CArchive aru(pFile, CArchive::store | CArchive::bNoFlushOnDelete,8192*4);
		aru.m_pDocument = this;
		aru.m_bForceFlat = FALSE;

		try
		{
			CWaitCursor wait;
			//alle User Objekte nach aru
			myuserlist.Serialize(aru);
			CDelUser::mydellist.Serialize(aru);
			CUserData::extra_attrib_name.Serialize(aru);

			mykfilter.Serialize(aru);

			myaddresslist.Serialize(aru);
			CDelAddress::mydellist.Serialize(aru);
			CAddressData::extra_attrib_name.Serialize(aru);

			aru.Close();
			ReleaseFile(pFile, FALSE);
		}
		catch (CFileException* fe) 
		{
			ReleaseFile(pFile, TRUE);
			TRY
			{
				CString errmsg = CUtil::ProcessFileException(fe);
				AfxMessageBox(errmsg);				
			}
			END_TRY
//			DELETE_EXCEPTION(e);
			return FALSE;
		}
		catch (CException* e)
		{
			ReleaseFile(pFile, TRUE);
			TRY
			{
				ReportSaveLoadException(lpszPathName, e,
					TRUE, AFX_IDP_FAILED_TO_SAVE_DOC);
			}
			END_TRY
//			DELETE_EXCEPTION(e);
			return FALSE;
		}
	}
	// Orders und Log 
	if (HAS_ACCESS_TO_CMD(IDR_SAVE_ORDERS)) {

		CFileException fe;
		CFile* pFile = NULL;
		CString filename =  (CString) lpszPathName + "l";
		pFile = GetFile(filename, CFile::modeCreate |
			CFile::modeReadWrite | CFile::shareExclusive, &fe);

		if (pFile == NULL)
		{
			CString errmsg = CUtil::ProcessFileException(&fe);
			AfxMessageBox(errmsg);
			return FALSE;
		}

		CArchive arl(pFile, CArchive::store | CArchive::bNoFlushOnDelete,8192*4);
		arl.m_pDocument = this;
		arl.m_bForceFlat = FALSE;

		try
		{
			CWaitCursor wait;
			//alle Stat Objekte nach arl
			mystats.Serialize(arl);

			arl.Close();
			ReleaseFile(pFile, FALSE);
		}
		catch (CFileException* fe) 
		{
			ReleaseFile(pFile, TRUE);
			TRY
			{
				CString errmsg = CUtil::ProcessFileException(fe);
				AfxMessageBox(errmsg);				
			}
			END_TRY
//			DELETE_EXCEPTION(e);
			return FALSE;
		}
		catch (CException* e)
		{
			ReleaseFile(pFile, TRUE);
			TRY
			{
				ReportSaveLoadException(filename, e,
					TRUE, AFX_IDP_FAILED_TO_SAVE_DOC);
			}
			END_TRY
//			DELETE_EXCEPTION(e);
			return FALSE;
		}
	}

	// SQLite-DB mitkopieren, falls unter anderem Dateinamen gespeichert wurde.
	if (this->GetPathName() != lpszPathName) { 
		CString strOld = this->GetPathName();
		CString strNew = lpszPathName;
		strOld.Delete(strOld.GetLength()-1 - 3, 4); //.ist entfernen
		strNew.Delete(strNew.GetLength()-1 - 3, 4); //.ist entfernen
		strOld += ".sqlite";
		strNew += ".sqlite";
		if (CUtil::FileExists(strOld)) { //es kann sein, dass die .sqlite noch nicht existiert 
			if (!CopyFile(strOld, strNew, FALSE))
			{ 
				// Fehler: Datei konnte nicht kopiert werden!
				DWORD dw = GetLastError();
				CString err = "";
				if (FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | 
					FORMAT_MESSAGE_IGNORE_INSERTS, NULL, dw, 
					MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR) &err, 0, NULL ))
				{
					// Fehlermeldung erzeugen
					AfxMessageBox(err);
				}
				return FALSE;
			}
		}
	}

	SetModifiedFlag(FALSE);     // back to unmodified
	return TRUE;        // success
}

// laesst die Id entweder
// auf der alten Id, falls dies nicht
// vorhanden ist oder ermittelt
// eine neue Id als maxwert
void CIstoolDoc::GetPageId(CPage *pg)
{
	int max=0;

	CString nr;
	CString old;
	int newnr = 0;
	old = pg->GetIdNr();

	CPage* page;
	POSITION p = mypages.GetHeadPosition();
	if (old.GetLength() == 0) newnr = 1; 
	while (p) 
	{
		page = (CPage*) mypages.GetAt(p);
		int inr = page->GetIntIdNr();
		// feste Seiten nicht berücksichtigen
		if ((inr >= START_INFO_PAGE) && (inr < END_INFO_PAGE))
			inr -= START_INFO_PAGE;
		if ((inr >= START_FORM_PAGE) && (inr < END_FORM_PAGE))
			inr -= START_FORM_PAGE;
		if ((inr >= START_DIR_PAGE) && (inr < END_DIR_PAGE))
			inr -= START_DIR_PAGE;
		if (inr < MODULE_OFFSET) { //keine Seiten aus Modulen berücksichtigen
			// nr ist schon vorhanden, deshalb neue bilden
			if (old == (nr = page->GetIdNr())) newnr = 1;
			if (inr > max) max = inr;
		}
		mypages.GetNext(p);
	}
	if (newnr) {
		pg->SetItem(NULL); // keine Artikel
		nr.Format("%d",max + 10);
		pg->setIdNr(nr);
	}
}




void CIstoolDoc::InitDataLinks()
{
	CWaitCursor cur;

    // Map für Varianten (sitem) anlegen
	CMultiMap sitemmap;
	sitemmap.InitHashTable(33217);
	POSITION s = mysubitems.GetHeadPosition();
	while (s) {
		CSubItem* sit = mysubitems.GetAt(s);
	    sitemmap.Insert(sit->GetItemRef(),sit);
		mysubitems.GetNext(s);
	}

	POSITION i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		if (!it->GetLink()) {

			// Benutzerdefinierte Felder Item
			// Pointer einrichten, da bei Serialisierung
			// die Pointer zu den Namen noch nicht vorliegt
			if (!CItem::extra_attrib_name.IsEmpty()) {
					POSITION pad = it->extra_attrib_data.GetHeadPosition();
					while (pad) {
						CCatAttribData *ad = it->extra_attrib_data.GetAt(pad);
						POSITION pan = CItem::extra_attrib_name.GetHeadPosition();
						while (pan) {
							CCatAttribName *an = CItem::extra_attrib_name.GetAt(pan);
							if ((ad->name == an->name) && 
								(an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) {
								ad->Setup(an);
								break;
							}
							CItem::extra_attrib_name.GetNext(pan);
						}
						it->extra_attrib_data.GetNext(pad);
				}	
			}
		}
		else { //Zeiger auf Original eintragen
			CItem* item;
			int start = 0;
			while (item = (CItem*) CIstoolDoc::itemmap.Find(it->GetIdNr(),start))
			{ // erstes Original suchen
				if (!item->GetLink()) {
				        it->linkobj = item;
						break;
				}
			}
		}
		myitems.GetNext(i);
	}

	BOOL cartpagefound = FALSE;
	BOOL searchpagefound = FALSE;
	BOOL messagepagefound = FALSE;

    init_walkObj_pages();
    init_walkObj_items();


	POSITION p = mypages.GetHeadPosition();
	// find root 
	while (p) { 
		CPage* pa = mypages.GetAt(p);
		int pnr  =  pa->GetIntIdNr(); // pagenumber
		int pref =  atoi(pa->GetPageRef()); //parent pagenumber
		if ((pref == -1))   {
			pa->SetParent(0);
			pa->SetItem(0);
			if (pnr == CPage::DPT_LOGINOK) {
				pa->SetType(CPage::PT_CUSTOMPAGE);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if (pnr == CPage::DPT_LOGINERR) {
				pa->SetType(CPage::PT_CUSTOMPAGE);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if (pnr == CPage::DPT_LOGINEING) {
				pa->SetType(CPage::PT_LOGINEING);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if (pnr == CPage::DPT_AGB) {
				pa->SetType(CPage::PT_CUSTOMPAGE);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if (pnr == CPage::DPT_ALTER_ORDER) {
				pa->SetType(CPage::PT_ALTER_ORDER);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if (pnr == CPage::DPT_BESTELLLISTE) {
				pa->SetType(CPage::PT_CUSTOMPAGE);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if (pnr == CPage::DPT_CART) {
				pa->SetType(CPage::PT_CART);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if (pnr == CPage::DPT_SEARCH) {
				pa->SetType(CPage::PT_SEARCH);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if (pnr == CPage::DPT_MESSAGE) {
				pa->SetType(CPage::PT_MESSAGE);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if ((pnr  >= START_INFO_PAGE) && (pnr  < END_INFO_PAGE)) {
				pa->SetType(CPage::PT_INFO);
				if (pa->getForcedCOType() != CCatObj::CO_UNDEF)
					pa->otype = pa->getForcedCOType();
				else 
					pa->otype = CCatObj::CO_FIXED;
			} else
			if ((pnr  >= START_FORM_PAGE) && (pnr  < END_FORM_PAGE)) {
				pa->SetType(CPage::PT_FORM);
				pa->otype = CCatObj::CO_FIXED;
			} else
			if ((pnr  >= START_DIR_PAGE) && (pnr  < END_DIR_PAGE)) {
				pa->SetType(CPage::PT_DIR);
				pa->otype = CCatObj::CO_FIXED;
			}
			walkObj(pa);
 		}
		if (pnr == CPage::DPT_CART) {
			cartpagefound =  TRUE;
			pa->otype = CCatObj::CO_FIXED;
			//pa->SetType(CPage::PT_CART); //anwenden, falls Zuordnung strubbelig
		}
		if (pnr == CPage::DPT_SEARCH) {
			searchpagefound =  TRUE;
			pa->otype = CCatObj::CO_FIXED;
			//pa->SetType(CPage::PT_SEARCH); //anwenden, falls Zuordnung strubbelig
		}
		if (pnr == CPage::DPT_MESSAGE) {
			messagepagefound =  TRUE;
			pa->otype = CCatObj::CO_FIXED;
			//pa->SetType(CPage::PT_MESSAGE); //anwenden, falls Zuordnung strubbelig
		}
		if (strcmp(pa->GetPageRef(),"-2") == 0) {
			pa->SetParent(0);
			pa->SetItem(0);
			pa->otype = CCatObj::CO_FIXED;
			pa->SetType(CPage::PT_STORE);
			walkObj(pa);
 		}

		mypages.GetNext(p);
	}
	//Fehlende Seiten anlegen
	if (!cartpagefound) {
		class CPage *p = (CPage*) new CPage(&mysubcatalogs,FALSE);
		p->setIdNr(CPage::PageDef::DPT_CART);
		p->setPageRef("-1");
		p->SetTitel("Warenkorb");
		p->setDescription("Template für Warenkorb");
		CFrame* f =  CUtil::GetFrame(CFrame::FT_CART);
		p->setTemplate(f->GetTemplate());
		p->setPicture(f->GetTemplCustAck());  //missbraucht für 2. Template
		p->SetType(CPage::PT_CART);
		p->SetOType(CCatObj::CO_FIXED);
		mypages.AddTail(p);
	}
	if (!searchpagefound) {
		class CPage *p = (CPage*) new CPage(&mysubcatalogs,FALSE);
		p->setIdNr(CPage::PageDef::DPT_SEARCH);
		p->setPageRef("-1");
		p->SetTitel("Suchen");
		p->setDescription("Template für Suchergebnisse");
		CFrame* f =  CUtil::GetFrame(CFrame::FT_SEARCH);
		p->setTemplate(f->GetTemplate());
		p->setPicture(f->GetTemplCustAck());  //missbraucht für 2. Template
		p->SetIcon(f->GetTemplMerchAck());
		p->SetType(CPage::PT_SEARCH);
		p->SetOType(CCatObj::CO_FIXED);
		mypages.AddTail(p);
	}
	if (!messagepagefound) {
		class CPage *p = (CPage*) new CPage(&mysubcatalogs,FALSE);
		p->setIdNr(CPage::PageDef::DPT_MESSAGE);
		p->setPageRef("-1");
		p->SetTitel("Meldungen");
		p->setDescription("Template für Medlungen");
		CFrame* f =  CUtil::GetFrame(CFrame::FT_MESSAGE);
		p->setTemplate(f->GetTemplate());
		p->setPicture(f->GetTemplCustAck());  //missbraucht für 2. Template
		p->SetType(CPage::PT_MESSAGE);
		p->SetOType(CCatObj::CO_FIXED);
		mypages.AddTail(p);
	}

    // Optimierung später

	// Benutzerdefinierte Felder ItemEx
   	i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		if (!CItemEx::extra_attrib_name.IsEmpty()) {
			CItemEx* ie = it->itemexroot;
			while (ie) { //für alle Subkataloge
				POSITION pad = ie->extra_attrib_data.GetHeadPosition();
				while (pad) {
					CCatAttribData *ad = ie->extra_attrib_data.GetAt(pad);
					POSITION pan = CItemEx::extra_attrib_name.GetHeadPosition();
					while (pan) {
						CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(pan);
						if (ad->name == an->name) {
							ad->Setup(an);
							break;
						}
						CItemEx::extra_attrib_name.GetNext(pan);
					}
					ie->extra_attrib_data.GetNext(pad);
				}	
				ie=ie->next;
			}
		}

		//Links auf Subitems (Varianten)
		if (!it->GetLink()) { // nicht für Verknüpfungen
			CSubItem* first = 0;
			CSubItem* prev = 0;
			int start = 0;
			CSubItem* sit = NULL;
		    while( sit = (CSubItem*) sitemmap.Find(it->GetIdNr(),start) ) {
				if (!first) {
					first = sit;
					prev = sit;
					sit->SetPrev(0);
					sit->SetNext(0);
					it->SetSubItem(sit);
				} else {
					prev->SetNext(sit);
					sit->SetPrev(prev);
					sit->SetNext(0);
				}
				prev = sit;
				sit->SetParent(it->GetParent());
			}
		} else 
			it->SetSubItem(NULL);

		myitems.GetNext(i);
	}


	i = myuserlist.GetHeadPosition();
	while (i) {
		CUserData *u = myuserlist.GetAt(i);
		// Benutzerdefinierte Felder CUserData
		if (!CUserData::extra_attrib_name.IsEmpty()) {
				POSITION pad = u->extra_attrib_data.GetHeadPosition();
				while (pad) {
					CCatAttribData *ad = u->extra_attrib_data.GetAt(pad);
					POSITION pan = CUserData::extra_attrib_name.GetHeadPosition();
					while (pan) {
						CCatAttribName *an = CUserData::extra_attrib_name.GetAt(pan);
						if (ad->name == an->name) {
							ad->Setup(an);
							break;
						}
						CUserData::extra_attrib_name.GetNext(pan);
					}
					u->extra_attrib_data.GetNext(pad);
				}	
		}
		myuserlist.GetNext(i);
	}

	i = myaddresslist.GetHeadPosition();
	while (i) {
		CAddressData *u = myaddresslist.GetAt(i);
		// Benutzerdefinierte Felder CAddressData
		if (!CAddressData::extra_attrib_name.IsEmpty()) {
				POSITION pad = u->extra_attrib_data.GetHeadPosition();
				while (pad) {
					CCatAttribData *ad = u->extra_attrib_data.GetAt(pad);
					POSITION pan = CAddressData::extra_attrib_name.GetHeadPosition();
					while (pan) {
						CCatAttribName *an = CAddressData::extra_attrib_name.GetAt(pan);
						if (ad->name == an->name) {
							ad->Setup(an);
							break;
						}
						CAddressData::extra_attrib_name.GetNext(pan);
					}
					u->extra_attrib_data.GetNext(pad);
				}	
		}
		myaddresslist.GetNext(i);
	}


	i = mypages.GetHeadPosition();
	while (i) {
		CPage *p = mypages.GetAt(i);
		// Benutzerdefinierte Felder CPageEx, Namen sind bei CPage gespeichert
		if (!CPage::extra_attrib_name.IsEmpty()) {
				CPageEx* pe = p->pageexroot;
				while (pe) { // für alle Subkataloge
					POSITION  pad = pe->extra_attrib_data.GetHeadPosition();
					while(pad) {
						CCatAttribData *ad = pe->extra_attrib_data.GetAt(pad);
						POSITION pan = CPage::extra_attrib_name.GetHeadPosition();
						while (pan) {
							CCatAttribName *an = CPage::extra_attrib_name.GetAt(pan);
							if (ad->name == an->name) {
								ad->Setup(an);
								break;
							}
							CPage::extra_attrib_name.GetNext(pan);
					}
					pe->extra_attrib_data.GetNext(pad);
				}	
				pe = pe->next;
			}
		}
		mypages.GetNext(i);
	}


	i = mypages.GetHeadPosition();
	while (i) {
		CPage *p = mypages.GetAt(i);
		// Benutzerdefinierte Felder CPage
		if (!CPage::extra_attrib_name.IsEmpty()) {
				POSITION pad = p->extra_attrib_data.GetHeadPosition();
				while (pad) {
					CCatAttribData *ad = p->extra_attrib_data.GetAt(pad);
					POSITION pan = CPage::extra_attrib_name.GetHeadPosition();
					while (pan) {
						CCatAttribName *an = CPage::extra_attrib_name.GetAt(pan);
						if (ad->name == an->name) {
							ad->Setup(an);
							break;
						}
						CPage::extra_attrib_name.GetNext(pan);
					}
					p->extra_attrib_data.GetNext(pad);
				}	
		}
		mypages.GetNext(i);
	}


	if (!mystats.IsEmpty()) {
		CStatObj* stat = mystats.GetTail();
		i = stat->myorders.GetHeadPosition();
		while (i) {
			COrderItem *oi = stat->myorders.GetAt(i);
			// Benutzerdefinierte Felder CUserData
			if (!CUserData::extra_attrib_name.IsEmpty()) {
					POSITION pad = oi->extra_attrib_data_user.GetHeadPosition();
					while (pad) {
						CCatAttribData *ad = oi->extra_attrib_data_user.GetAt(pad);
						POSITION pan = CUserData::extra_attrib_name.GetHeadPosition();
						while (pan) {
							CCatAttribName *an = CUserData::extra_attrib_name.GetAt(pan);
							if (ad->name == an->name) {
								ad->Setup(an);
								break;
							}
							CUserData::extra_attrib_name.GetNext(pan);
						}
						oi->extra_attrib_data_user.GetNext(pad);
					}	
			}
			stat->myorders.GetNext(i);
		}
		// orders
		i = stat->myorders.GetHeadPosition();
		while (i) {
			COrderItem *oi = stat->myorders.GetAt(i);
			// Benutzerdefinierte Felder COrderItem
			if (!COrderItem::extra_attrib_name.IsEmpty()) {
				POSITION pad = oi->extra_attrib_data.GetHeadPosition();
				while (pad) {
					CCatAttribData *ad = oi->extra_attrib_data.GetAt(pad);
					POSITION pan = COrderItem::extra_attrib_name.GetHeadPosition();
					while (pan) {
						CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(pan);
						if (ad->name == an->name) {
							ad->Setup(an);
							break;
						}
						COrderItem::extra_attrib_name.GetNext(pan);
					}
					oi->extra_attrib_data.GetNext(pad);
				}	
			}
			if (!COrderList::extra_attrib_name.IsEmpty()) {
				// orderpos
				POSITION k = oi->mylist.GetHeadPosition();
				while (k) {
					if (!COrderList::extra_attrib_name.IsEmpty()) {
						COrderList *opos = oi->mylist.GetAt(k);

						POSITION pad = opos->extra_attrib_data.GetHeadPosition();
						while (pad) {
							CCatAttribData *ad = opos->extra_attrib_data.GetAt(pad);
							POSITION pan = COrderList::extra_attrib_name.GetHeadPosition();
							while (pan) {
								CCatAttribName *an = COrderList::extra_attrib_name.GetAt(pan);
								if (ad->name == an->name) {
									ad->Setup(an);
									break;
								}
								COrderList::extra_attrib_name.GetNext(pan);
							}
							opos->extra_attrib_data.GetNext(pad);
						}
					}
					oi->mylist.GetNext(k);
				}
			}
			stat->myorders.GetNext(i);
		}
	}


	i = mysubitems.GetHeadPosition();
	while (i) {
		CSubItem *u = mysubitems.GetAt(i);
		// Benutzerdefinierte Felder CSubItem
		if (!CItem::extra_attrib_name.IsEmpty()) {
				POSITION pad = u->extra_attrib_data.GetHeadPosition();
				while (pad) {
					CCatAttribData *ad = u->extra_attrib_data.GetAt(pad);
					POSITION pan = CItem::extra_attrib_name.GetHeadPosition();
					while (pan) {
						CCatAttribName *an = CItem::extra_attrib_name.GetAt(pan);
//				        AfxMessageBox(ad->name);
						if (ad->name == an->name) {
							ad->Setup(an);
							break;
						}
						CItem::extra_attrib_name.GetNext(pan);
					}
					u->extra_attrib_data.GetNext(pad);
				}	
		}
		mysubitems.GetNext(i);
	}
	BuildDefOrderStateList();
	
	//Falls noch kein StatObj angelegt ist
	if (mystats.IsEmpty()) { 
		CStatObj* x = new CStatObj();
		mystats.AddTail(x);
	}

	// Benutzerdefinierte Felder Händler
	// Pointer einrichten, da bei Serialisierung
	// die Pointer zu den Namen noch nicht vorliegt
	i = myhaendlerlist.GetHeadPosition();
	while (i) {
		CHaendlerData* it = myhaendlerlist.GetAt(i);
		if (!CHaendlerData::extra_attrib_name.IsEmpty()) {
			POSITION pad = it->extra_attrib_data.GetHeadPosition();
			while (pad) {
				CCatAttribData *ad = it->extra_attrib_data.GetAt(pad);
				POSITION pan = CHaendlerData::extra_attrib_name.GetHeadPosition();
				while (pan) {
					CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(pan);
					if ((ad->name == an->name) && 
						(an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) {
						ad->Setup(an);
						break;
					}
					CHaendlerData::extra_attrib_name.GetNext(pan);
				}
				it->extra_attrib_data.GetNext(pad);
			}	
		}
		myhaendlerlist.GetNext(i);
	}
}



void CIstoolDoc::BuildDefOrderStateList() {
	BOOL bFound = FALSE;
	POSITION p = myalists.GetHeadPosition();
	while (p) {
		CAList* a = myalists.GetAt(p);
		CString s = a->GetIdNr();
		if (s.CompareNoCase("xorderstatus") == 0) {
			bFound = TRUE;
			break;
		}
		myalists.GetNext(p);
	}
	if (!bFound) {
		CAList* pNew = new CAList;
		pNew->setIdNr("xorderstatus");
        pNew->setDescription("Auftrag eingegangen,Auftrag angenommen,Waren versendet");
		myalists.AddTail(pNew);
	}
}

void CIstoolDoc::init_walkObj_pages() {
	if (ppagemap) {
		delete ppagemap;
	    ppagemap = NULL;
	}
	if (!ppagemap) {
	  ppagemap	=	new CMultiMap;
	  ppagemap->InitHashTable(33217);
	 
	  POSITION p = mypages.GetHeadPosition();
	  while (p) { 
			CPage* pa = mypages.GetAt(p);
			CString pnr = pa->GetPageRef();
		    ppagemap->Insert(pnr,pa);
			mypages.GetNext(p);
	  }
	}
}

void CIstoolDoc::init_walkObj_items() {
	if (pitemmap) {
		delete pitemmap;
		pitemmap = NULL;
	}

	if (!pitemmap) {
	  pitemmap	=	new CMultiMap_ItemToPage();
	  POSITION i = myitems.GetHeadPosition();
	  while (i) { 
			CItem* it = myitems.GetAt(i);
			CString pnr = it->GetPageRef();
		    pitemmap->Insert(pnr,it);
			myitems.GetNext(i);
	  }
	}
}

BOOL* CIstoolDoc::walkObj(CPage *pp)
{
	BOOL* itemfound = new BOOL[subcat_opt_auto_hide_page.GetCount() + 1];
	int n;
	for(n=0; n < (subcat_opt_auto_hide_page.GetCount() + 1); ++n) {
		itemfound[n] = FALSE;
	}
	CItem* first = 0;
	CItem* prev = 0;
	int count=0;
	int start = 0;
	CItem* it;
	while( it = (CItem*) pitemmap->Find(pp->GetIdNr(),start) ) {
		if (it->itemexroot) {
			//für alle Subkataloge
			CItemEx *nextex = it->itemexroot;
			while (nextex) {
				if (nextex->hidden == FALSE) {
					itemfound[nextex->subcatid] = TRUE;
				}
				nextex = nextex->next;
			}
		}
		if (!first) {
			first = it;
			prev =it;
			it->SetPrev(0);
			pp->SetItem(it);
		} else {
			prev->SetNext(it);
			it->SetPrev(prev);
		}
		it->SetParent(pp);
		prev = it;
		it->SetSubItem(0); //temporär
	}

	if (first) { 
		prev->SetNext(0);
	}

	{
		CPage *pa;
		int start = 0;
		CPage* first = 0;
		CPage* prev = 0;
        // alle Unterseiten
	    while( pa = (CPage*) ppagemap->Find(pp->GetIdNr(),start) ) {
			int pnr = pa->GetIntIdNr();
			if (!first) {
				first = pa;
				prev =  pa;
				pa->SetPrev(0);
			} else {
				prev->SetNext(pa);
				pa->SetPrev(prev);
			}
			if ((pnr  >= START_DIR_PAGE) && (pnr  < END_DIR_PAGE)) {
				pa->SetType(CPage::PT_DIR);
				pa->otype = CCatObj::CO_FIXED;
			}
			if ((pnr  >= START_INFO_PAGE) && (pnr  < END_INFO_PAGE)) {
				pa->SetType(CPage::PT_INFO);
				pa->otype = CCatObj::CO_FIXED;
			}
			if ((pnr  >= START_FORM_PAGE) && (pnr  < END_FORM_PAGE)) {
				pa->SetType(CPage::PT_FORM);
				pa->otype = CCatObj::CO_FIXED;
			}
			pa->SetParent(pp);
			pa->SetItem(0);
			prev = pa;

			BOOL *ifret = walkObj(pa);
			for (int i = 0; i <= subcat_opt_auto_hide_page.GetCount();++i) {
				itemfound[i]  |= ifret[i];
			}
			delete ifret;
		}
	}
	int pnr = pp->GetIntIdNr();
	//für alle Subkataloge keine Info- oder Ordnerseiten, Formularseiten und Funktionsseiten
	//beim automatischen Ein/Ausblenden berücksichtigen
	if (pp->pageexroot && !( ((pnr  >= START_INFO_PAGE) && (pnr  < END_INFO_PAGE)) || 
		((pnr  >= START_DIR_PAGE) && (pnr  < END_DIR_PAGE)) ||
		((pnr  >= START_FORM_PAGE) && (pnr  < END_FORM_PAGE)) ||
		((pnr  > CPage::DPT_START) && (pnr  < CPage::DPT_END)))
		) {
		CPageEx *nextex = pp->pageexroot;
		while (nextex) {
			int s1 = nextex->subcatid;
			int h1 = subcat_opt_auto_hide_page[nextex->subcatid];

			if (subcat_opt_auto_hide_page[nextex->subcatid]) {
				if (!itemfound[nextex->subcatid]) {
				//TRACE2("sub %d page %d hide\n",nextex->subcatid,atoi(pp->GetIdNr()));
					nextex->Sethidden(true,pp->GetIdNr());
				} else {
				//TRACE2("sub %d page %d show\n",nextex->subcatid,atoi(pp->GetIdNr()));
					nextex->Sethidden(false,pp->GetIdNr());
				}
			}
			nextex = nextex->next;
		}
		if (first) prev->SetNext(0);
	}
	return itemfound;
}



void CIstoolDoc::DeleteContents() 
{
	ResetRightViews();

	CDocument::DeleteContents();

	m_shop.closeLogFile();

	if (p_liveviewpi) {
		TerminateProcess(p_liveviewpi->hProcess,0);
		CloseHandle( p_liveviewpi->hProcess );
		CloseHandle( p_liveviewpi->hThread );
		delete p_liveviewpi;
        p_liveviewpi =  NULL;
	}

#ifndef _DEBUG // Sonst dauert das Beenden der Anwendung im Debug-Modus ewig lange...
	if (bClosingApp) {
		//AfxMessageBox("DeleteContents: NOT freeing mem");
		return;
	}
#endif
	//AfxMessageBox("DeleteContents: freeing mem");

//	if (Cpilotini::GetProjectProfileString("multiuser","share") == CString("exclusive")) {
//		if (pOpenLockFile) pOpenLockFile->Close();
//		delete pOpenLockFile;
//		pOpenLockFile = NULL;  
//	}

	while (myitems.GetCount()) delete myitems.RemoveHead();
	while (mysubitems.GetCount()) delete mysubitems.RemoveHead();
	while (mypages.GetCount()) delete mypages.RemoveHead();
	while (myframes.GetCount()) delete myframes.RemoveHead();
	while (myextfiles.GetCount()) delete myextfiles.RemoveHead();
	while (mystats.GetCount()) delete mystats.RemoveHead();
	while (myalists.GetCount()) delete myalists.RemoveHead();
	while (myuserlist.GetCount()) delete myuserlist.RemoveHead();
	while (myaddresslist.GetCount()) delete myaddresslist.RemoveHead();
	while (myhaendlerlist.GetCount()) delete myhaendlerlist.RemoveHead();	
	while (mysubcatalogs.GetCount()) delete mysubcatalogs.RemoveHead();	
	while (myaufschlaglist.GetCount()) delete myaufschlaglist.RemoveHead();	
	while (myzonenlist.GetCount()) delete myzonenlist.RemoveHead();	
	while (myufiles.GetCount()) delete myufiles.RemoveHead();
	while (myforms.GetCount()) delete myforms.RemoveHead();
	while (mykfilter.GetCount()) delete mykfilter.RemoveHead();
	while (mykiplist.GetCount()) delete mykiplist.RemoveHead();
	
	//while (texts.GetCount()) delete texts.RemoveHead();
	while (myautogenimages.GetCount()) delete myautogenimages.RemoveHead();
	m_module.RemoveAll();
	
	while (m_VisualFormsSeiten.GetCount()) delete m_VisualFormsSeiten.RemoveHead();	
	while (m_VisualFormsLinien.GetCount()) delete m_VisualFormsLinien.RemoveHead();	
	while (m_VisualFormsTexte.GetCount()) delete m_VisualFormsTexte.RemoveHead();	

	CItem::extra_attrib_name.RemoveAll();
	CItemEx::extra_attrib_name.RemoveAll();
	CUserData::extra_attrib_name.RemoveAll();
	COrderItem::extra_attrib_name.RemoveAll();
	COrderList::extra_attrib_name.RemoveAll();
	CHaendlerData::extra_attrib_name.RemoveAll();
	CPage::extra_attrib_name.RemoveAll();
	CAddressData::extra_attrib_name.RemoveAll();
	CKip::extra_attrib_name.RemoveAll();

	while (m_shop.m_waehrungen.GetCount()) { delete m_shop.m_waehrungen.RemoveHead(); }
	
	while (m_shop.m_SynonymList.GetCount()) { delete m_shop.m_SynonymList.RemoveHead(); }


	DelReset();
	DelResetLokal();

    m_shop.m_Catalog = "";
	CUtil::m_isdecode = FALSE;

	subcat_opt_auto_hide_page.RemoveAll();

	UpdateAllViews(NULL);
}

void CIstoolDoc::ResetRightViews() 
{
	// Flags müssen auf FALSE gesetzt werden!
	// Sonst Fehler beim Neuanlegen eines Projektes
	// nachdem ein altes bearbeitet wurde
	CMainFrame* mf = pMFRAME; //6, 8, 9, 10
	if (!mf) return; // Beim Schliessen ist MainFrame == NULL
	if (mf->GetRuntimeClass()->m_lpszClassName != "CMainFrame") return;
	//if ((mf->m_nView6 == -1) && (mf->m_nView8 == -1) && (mf->m_nView9 == -1) && (mf->m_nView10 == -1)) return;
	CIstoolRightView *rv = (CIstoolRightView*)mf->GetView(MF_VIEW_RIGHTVIEW);
	CIstoolRVSubkat *rv_subkat = (CIstoolRVSubkat*)mf->GetView(MF_VIEW_RIGHTVIEWSUBKAT); 
	CIstoolRVKunden *rv_kunden = (CIstoolRVKunden*)mf->GetView(MF_VIEW_RIGHTVIEWKUNDEN); 
	CIstoolRVOrder *rv_orders = (CIstoolRVOrder*)mf->GetView(MF_VIEW_RIGHTVIEWORDER);
	CIstoolRVMerch *rv_merch = (CIstoolRVMerch*)mf->GetView(MF_VIEW_RIGHTVIEWMERCH);
	CIstoolRVKip *rv_kip = (CIstoolRVKip*)mf->GetView(MF_VIEW_RIGHTVIEWKIP);
	m_rvkip = rv_kip;

	if (rv)
		if (rv->m_pArtikelView) rv->m_pArtikelView->ResetSheet();
	if (rv_subkat) rv_subkat->ResetSheet();
	if (rv_kunden) rv_kunden->ResetSheet();
	if (rv_orders) rv_orders->ResetSheet();
	if (rv_merch) rv_merch->ResetSheet();
	if (rv_kip) rv_kip->ResetSheet();
}

void CIstoolDoc::OnVorlagenverz() 
{
	CVorlagenVerz VorlagDlg;
	VorlagDlg.m_VorlagenVerz = m_shop.m_Catalog;
	if (!(IDOK==VorlagDlg.DoModal())) return;
	m_shop.m_Catalog=VorlagDlg.m_VorlagenVerz;
	SetModifiedFlag(TRUE);
}


void CIstoolDoc::OnFileNew() 
{
	if (IsModified()) {
		int ret = AfxMessageBox("Soll das aktuelle Projekt gespeichert werden ?", MB_YESNO);
		if (ret==IDYES) {
		   OnFileSave(); 
		}
	}
	bClosingApp = FALSE;
	DeleteContents();

	//CSprache sprache(this);
	//sprache.ReadLanguageFile(m_shop.lang_name);

	SetTitle("NeuerShop");
	m_shop.SetDefaults();
    ShopWizzard sw(this);
	if (sw.NewShop()) {
		CWaitCursor cur;

		// notwendige Module Installieren 
		CModulUtil::ModuleInit();
		//project.ini anlegen
		Cpilotini::InitializeINIFile(this);

		POSITION pos =  sw.ps->m_pPage1->SelectedStyle->modules_needed.GetTailPosition();
		while(pos) {
			CString modulename = sw.ps->m_pPage1->SelectedStyle->modules_needed.GetAt(pos);
			CString progdir = ((CIstoolApp*)AfxGetApp())->m_ProgDir;
			CString module = progdir + "\\..\\ep-modules\\" + modulename + ".mod";
			CModulUtil::ModuleInstall(module,sw.ps->m_pPage1->m_VorlagenVerz,  true);
			sw.ps->m_pPage1->SelectedStyle->modules_needed.GetPrev(pos);
		}
	    CString templ = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\..\\template";

		// entsprechende Moduldatei überschreiben
		CopyFile(templ + "\\scripts/IBOFormBuilder/IBOFormBuilder_defs.pm",sw.ps->m_pPage1->m_VorlagenVerz + "\\scripts/IBOFormBuilder/IBOFormBuilder_defs.pm",false);


		SetPathName(m_shop.m_Catalog + "\\NeuerShop.ist",FALSE);
		CItem::AddStandardAttribNames();
		CUserData::AddStandardAttribNames();
		CUserData::AddStandardAttribNames2();
		COrderItem::AddStandardAttribNames();
		CHaendlerData::AddStandardAttribNames();
		CAddressData::AddStandardAttribNames();
		CKip::AddStandardAttribNames();

		CWaehrung *w = new CWaehrung(0,"EUR","h,h H","h.h H",1-0);
		m_shop.m_waehrungen.AddTail(w);


		//Zwei Subkatloge anlegen
		SubkatNeu(NULL,"öffentlich","deutsch,de",true,true,false,false);
		SubkatNeu(NULL,"Kunden","deutsch,de",true,true,false,false);



		//Es muessen verschiedene Vorlagen eingetragen werden,
		//jenachdem ob Framedesign oder NoFrame
		//Bsp. adv_verz <-- Frame
		//oder p_verz   <-- NoFrame
		CString verz = "";
		CString prod = "";
		CString detail = "";
		// Welches Layout wurde gewählt?
		// --> Für spätere Tests notwendig
		int test_layout = sw.ps->m_pPage1->selected_layout;
		
		if (test_layout == 2){
			//Vorlagen für Framelos
			verz = "html_de/p_verz.html"; 
			prod = "html_de/p_prod.html";
			detail = "html_de/p_detail.html";
			
		}
		else
		{
			//Vorlagen für Frames
			verz = "adv_verz.html";
			prod = "adv_produkt.html";
			detail = "adv_detail.html";
		}
		/* benutzerdef Felder anlegen */
		CCatAttribName *an;
		{
			//Benutzerdefinierte Feldler für Artikel
			CBddDlg dlg(this);
			an = new CCatAttribName;
			an->name = "WKMIN";
			an->colname = "WKMIN";;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "WKPACK";
			an->colname = "WKPACK";;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 
			an = new CCatAttribName;
			an->name = "UVP";
			an->colname = "UVP";;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "XSHIPPING";
			an->colname = "XSHIPPING";;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "LBSAUTO";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "TOPSELLERHP";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 
//--- 1
			an = new CCatAttribName;
			an->name = "IMG1LG";
			an->colname = "IMG1LG";
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_FILEIMG;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "IMG1MD";
			an->colname = "IMG1MD";
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_FILEIMG;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "IMG1SM";
			an->colname = "IMG1SM";
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_FILEIMG;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 
			an = new CCatAttribName;
//--- 2

			an = new CCatAttribName;
			an->name = "IMG2LG";
			an->colname = "IMG2LG";
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_FILEIMG;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "IMG2MD";
			an->colname = "IMG2MD";
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_FILEIMG;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "IMG2SM";
			an->colname = "IMG2SM";
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_FILEIMG;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 
			an = new CCatAttribName;

//--- 3
			an = new CCatAttribName;
			an->name = "IMG3LG";
			an->colname = "IMG3LG";
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_FILEIMG;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "IMG3MD";
			an->colname = "IMG3MD";
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_FILEIMG;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "IMG3SM";
			an->colname = "IMG3SM";
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_FILEIMG;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 
			an = new CCatAttribName;
//--- 4

			an = new CCatAttribName;
			an->name = "IMG4LG";
			an->colname = "IMG4LG";
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_FILEIMG;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "IMG4MD";
			an->colname = "IMG4MD";
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_FILEIMG;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "IMG4SM";
			an->colname = "IMG4SM";
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_FILEIMG;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

		}

		{
			//Benutzerdefinierte Feldler für Adressen
			CBddAdrDlg dlg(this);
			an = new CCatAttribName;
			an->name = "POSTNR";
			an->colname = an->name;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "PACKNR";
			an->colname = an->name;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 
		}

		{
			//Benutzerdefinierte Feldler für Kunden
			CBddUsrDlg dlg(this);
			an = new CCatAttribName;
			an->name = "ZAHLUNGSART";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "LIEFERZONE";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "NOCOOKIE";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "NOFAVORDER";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "XCCLEAR";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "XCSTORE";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "XINACTIVE";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "LNAME";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "LVORNAME";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "LFIRMA";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "LORT";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "LSTRASSE";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "LPLZ";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "LLKZ";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "LTEL";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 

			an = new CCatAttribName;
			an->name = "LFAX";
			an->colname = an->name;
			an->use_in_subitems = true;
			an->datatype = CCatAttribName::BDD_TEXTNUM;
			an->SetSortType(an->datatype);
			dlg.extra_attrib_new(an, true); 
		}


		/* Login Seiten anlegen */

		CPage* p0;

		p0 = new CPage(&mysubcatalogs);
		p0->SetTitel("Login Ok");
		p0->setTemplate("html_de/p_login_ok.html");
		p0->setPageRef("-1");
		p0->SetType(CPage::PageType::PT_CUSTOMPAGE);
		p0->setIdNr(1);
		mypages.AddTail(p0);

		p0 = new CPage(&mysubcatalogs);
		p0->SetTitel("Login Fehler");
		p0->setTemplate("html_de/p_login_err.html"); 
		p0->setPageRef("-1");
		p0->SetType(CPage::PageType::PT_CUSTOMPAGE);
		p0->setIdNr(2);
		mypages.AddTail(p0);

		/* Favoriten/Bestellliste */


		p0 = new CPage(&mysubcatalogs);
		p0->SetTitel("Favoriten");
		p0->setTemplate("html_de/p_fav.html");
		p0->setPicture("html_de/p_fav_empty.html");
		p0->setPageRef("-1");
		p0->SetType(CPage::PageType::PT_CUSTOMPAGE);
		p0->setIdNr(CPage::PageDef::DPT_BESTELLLISTE);
		mypages.AddTail(p0);


		/* Demo-Artikel und -Seiten anlegen*/
		p0 = new CPage(&mysubcatalogs);
		p0->SetTitel("Home");
		p0->setDescription("Startseite");
		p0->setTemplate(verz); //Je nach Auswahl (Noframe oder Framedesign)
		p0->setPageRef("-1");
		p0->SetType(CPage::PageType::PT_ROOT);
		p0->setIdNr(0);
		mypages.AddTail(p0);

		CPage* p1 = new CPage(&mysubcatalogs);
		p1->SetTitel("Berufsbekleidung");
		p1->setDescription("Zweckmäßig und sicher gekleidet, das ist das A und O für Profis ");
		p1->setTemplate(verz); //Je nach Auswahl (Noframe oder Framedesign)
		p1->setPicture("images/category/berufsbekleidung.jpg");
		p1->setPageRef("0");
		p1->SetType(CPage::PageType::PT_BLANK);
		p1->setIdNr(10);
		mypages.AddTail(p1);

		CPage* p11 = new CPage(&mysubcatalogs);
		p11->SetTitel("Bauhelme");
		p11->setDescription("Damit ihr Kopf geschützt ist und Sie auch in Zukunft klar denken können");
		p11->setTemplate(prod); //Je nach Auswahl (Noframe oder Framedesign)
		p11->setPageRef("10");
		p11->setPicture("images/category/bauhelm.jpg");
		p11->SetParent(p1);
		p11->SetType(CPage::PageType::PT_PRODU);
		p11->setIdNr(20);
		mypages.AddTail(p11);

		CPage* p2 = new CPage(&mysubcatalogs);
		p2->SetTitel("Handschuhe");
		p2->setDescription("Mit den richtigen Handschuhen sicher und geschützt arbeiten");
		p2->setTemplate(prod); //Je nach Auswahl (Noframe oder Framedesign)
		p2->setPageRef("0");
		p2->setPicture("images/category/handschuhe.jpg");
		p2->SetType(CPage::PageType::PT_PRODU);
		p2->setIdNr(30);
		mypages.AddTail(p2);

		CItem* i1 = new CItem(&mysubcatalogs);
		i1->setIdNr("artnr1");
		i1->setPrice("5,00");
		i1->SetTemplate(detail);
		i1->SetDetailText("Detailtext des Artikels Nr. artnr1<br><br><ul><li>Lorem ipsum dolor sit amet, consectetuer adipiscing elit.</li><li>Aenean commodo ligula eget dolor. Aenean massa.</li><li> Cum sociis natoque penatibus et magnis dis parturient montes, nascetur ridiculus mus. </li><li>Donec quam felis, ultricies nec, pellentesque eu, pretium quis, sem.</li><li>Nulla consequat massa quis enim. Donec pede justo, fringilla vel, aliquet nec, vulputate eget, arcu. In enim justo, rhoncus ut</li></ul>");
		i1->setDescription("Bauhelm nach DIN 4711 aus Polyamid (Artikel mit Listen)");
		i1->setPicture("generatedimgs/250x250/artnr1_1.jpg");
		i1->SetListbox1("Farbe");
		i1->SetListbox2("Groesse");
		i1->setPageRef("20");
		i1->SetDatabyDBName("TOPSELLERHP","1");
		myitems.AddTail(i1);


		CAList* l1 = new CAList;
		l1->setIdNr("Farbe");
        l1->setDescription("bitte wählen,blau,orange,rot,gelb,schwarz");
		myalists.AddTail(l1);

		CAList* l2 = new CAList;
		l2->setIdNr("Groesse");
        l2->setDescription("bitte wählen,XS,S,M,L,XL,2XL,3XL");
		myalists.AddTail(l2);


		CItem* i2 = new CItem(&mysubcatalogs);
		i2->setIdNr("artnr2");
		i2->setPrice("9,99");
		i2->SetTemplate(detail);
		i2->SetDetailText("Detailtext des Artikels Nr. artnr2<br><br><ul><li>Lorem ipsum dolor sit amet, consectetuer adipiscing elit.</li><li>Aenean commodo ligula eget dolor. Aenean massa.</li><li> Cum sociis natoque penatibus et magnis dis parturient montes, nascetur ridiculus mus. </li><li>Donec quam felis, ultricies nec, pellentesque eu, pretium quis, sem.</li><li>Nulla consequat massa quis enim. Donec pede justo, fringilla vel, aliquet nec, vulputate eget, arcu. In enim justo, rhoncus ut</li></ul>");
		i2->setDescription("Handschuhe Heavy Duty mit Lederteilbesatz nach EN 6799 (einfacher Artikel)");
		i2->setPageRef("30");
		i2->SetDatabyDBName("LBSAUTO","10");
		i2->SetDatabyDBName("TOPSELLERHP","1");
		myitems.AddTail(i2);

		
		CItem* i3 = new CItem(&mysubcatalogs);
		i3->setIdNr("artnr3");
		i3->setPrice("9,99");
		i3->SetTemplate(detail);
		i3->SetDetailText("Detailtext des Artikels Nr. artnr3<br><br><ul><li>Lorem ipsum dolor sit amet, consectetuer adipiscing elit.</li><li>Aenean commodo ligula eget dolor. Aenean massa.</li><li> Cum sociis natoque penatibus et magnis dis parturient montes, nascetur ridiculus mus. </li><li>Donec quam felis, ultricies nec, pellentesque eu, pretium quis, sem.</li><li>Nulla consequat massa quis enim. Donec pede justo, fringilla vel, aliquet nec, vulputate eget, arcu. In enim justo, rhoncus ut</li></ul>");
		i3->setDescription("Handschuhe Low Duty mit Kunstoffteilbesatz nach EN 6770 (Artikel mit Varianten)");
		i3->SetDatabyDBName("LBSAUTO","122");
		i3->SetDatabyDBName("TOPSELLERHP","1");
		i3->setPageRef("30");
		myitems.AddTail(i3);

		CSubItem* si = new CSubItem(&mysubcatalogs);
		si->setIdNr("artnr3-1");
		si->setDescription("Grösse1");
		si->SetPrice("19,99");
		si->SetItemRef("artnr3");
		si->SetDatabyName("LBSAUTO","2");
		mysubitems.AddTail(si);
	
		si = new CSubItem(&mysubcatalogs);
		si->setIdNr("artnr3-2");
		si->setDescription("Grösse2");
		si->SetPrice("21,99");
		si->SetItemRef("artnr3");
		si->SetDatabyName("LBSAUTO","0");
		mysubitems.AddTail(si);

		si = new CSubItem(&mysubcatalogs);
		si->setIdNr("artnr3-3");
		si->setDescription("Grösse3");
		si->SetPrice("23,99");
		si->SetItemRef("artnr3");
		si->SetDatabyName("LBSAUTO","10");
		mysubitems.AddTail(si);

		p2 = new CPage(&mysubcatalogs);
		p2->SetTitel("Kundenfunktionen");
		p2->setDescription("Kundenfunktionen");
		p2->setTemplate(""); //Ordner
		p2->setPageRef("-1");
		p2->SetType(CPage::PageType::PT_DIR);
		p2->setIdNr(1400000520);
		mypages.AddTail(p2);

		p2 = new CPage(&mysubcatalogs);
		p2->SetTitel("Neuer Kunde Registrieren");
		p2->setDescription("Neuer Kunde Registrieren");
		p2->setTemplate("html_de/p_registrieren.html"); //Neue Kunde registrieren
		p2->setPageRef("1400000520");
		p2->SetType(CPage::PageType::PT_FORM);
		p2->setIdNr(1300000530);
		mypages.AddTail(p2);

		CFormObj* f = new CFormObj();
		myforms.AddTail(f);
		f->SetParent(p2);
		f->SetMailSubject("");
		f->SetMerchMailTemplate("");
		f->SetUsrMailTemplate("");
		f->SetRType(CFormObj::CResultState::CR_POSITIVE);
		f->SetNextPage("1200000540");
		f->SetUdc("udc_newuser_singlestep");
		f->setUseCaptcha();
		f->setIdNr(p2->GetIdNr());
		f->setPageRef(p2->GetIdNr());

		f = new CFormObj();
		myforms.AddTail(f);
		f->SetParent(p2);
		f->SetMailSubject("");
		f->SetMerchMailTemplate("");
		f->SetUsrMailTemplate("");
		f->SetRType(CFormObj::CResultState::CR_NEGATIVE);
		f->SetNextPage("0");
		f->SetUdc("udc_newuser_singlestep");
//		f->setUseCaptcha();
		f->setIdNr(p2->GetIdNr() + 1);
		f->setPageRef(p2->GetIdNr());


		p2 = new CPage(&mysubcatalogs);
		p2->SetTitel("Registrierung abgeschlossen");
		p2->setDescription("Registrierung abgeschlossen");
		p2->setTemplate("html_de/p_registrieren_ok.html"); // registrieren ok
		p2->setPageRef("1400000520");
		p2->SetType(CPage::PageType::PT_INFO);
		p2->setIdNr(1200000540);
		mypages.AddTail(p2);


		p2 = new CPage(&mysubcatalogs);
		p2->SetTitel("Passwort vergessen");
		p2->setDescription("Passwort vergessen");
		p2->setTemplate("html_de/p_passwortvergessen.html"); 
		p2->setPageRef("1400000520");
		p2->SetType(CPage::PageType::PT_FORM);
		p2->setIdNr(1300000620);
		mypages.AddTail(p2);


		f = new CFormObj();
		myforms.AddTail(f);
		f->SetParent(p2);
		f->SetMailSubject("Zurücksetzen Ihres Passworts");
		f->SetMerchMailTemplate("");
		f->SetUsrMailTemplate("mail/mail_passwortvergessen.html");
		f->SetRType(CFormObj::CResultState::CR_POSITIVE);
		f->SetNextPage("1200000630");
		f->SetUdc("udc_pwlost");
		f->setUseCaptcha();
		f->setIdNr(p2->GetIdNr());
		f->setPageRef(p2->GetIdNr());

		f = new CFormObj();
		myforms.AddTail(f);
		f->SetParent(p2);
		f->SetMailSubject("");
		f->SetMerchMailTemplate("");
		f->SetUsrMailTemplate("");
		f->SetRType(CFormObj::CResultState::CR_NEGATIVE);
		f->SetNextPage("1200000640");
		f->SetUdc("udc_pwlost");
		f->setUseCaptcha();
		f->setIdNr(p2->GetIdNr() + 1);
		f->setPageRef(p2->GetIdNr());


		p2 = new CPage(&mysubcatalogs);
		p2->SetTitel("Passwort zugesendet");
		p2->setDescription("Passwort zugesendet");
		p2->setTemplate("html_de/p_passwortvergessen_ok.html"); 
		p2->setPageRef("1400000520");
		p2->SetType(CPage::PageType::PT_INFO);
		p2->setIdNr(1200000630);
		mypages.AddTail(p2);

		p2 = new CPage(&mysubcatalogs);
		p2->SetTitel("E-Mail nicht gefunden");
		p2->setDescription("Passwort nicht versendet");
		p2->setTemplate("html_de/p_passwortvergessen_err.html");
		p2->setPageRef("1400000520");
		p2->SetType(CPage::PageType::PT_INFO);
		p2->setIdNr(1200000640);
		mypages.AddTail(p2);



		p2 = new CPage(&mysubcatalogs);
		p2->SetTitel("Kontakt");
		p2->setDescription("Kontakt");
		p2->setTemplate("html_de/p_kontakt.html"); 
		p2->setPageRef("1400000520");
		p2->SetType(CPage::PageType::PT_FORM);
		p2->setIdNr(1300000300);
		mypages.AddTail(p2);

		f = new CFormObj();
		myforms.AddTail(f);
		f->SetParent(p2);
		f->SetMailSubject("Kontakt");
		f->SetMerchMailTemplate("mail/mail_feedback_haendler.html");
		f->SetUsrMailTemplate("mail/mail_feedback_kunde.html");
		f->SetRType(CFormObj::CResultState::CR_POSITIVE);
		f->SetNextPage("1200000310");
		f->SetUdc("udc_feedback");
		f->setUseCaptcha();
		f->setIdNr(p2->GetIdNr());
		f->setPageRef(p2->GetIdNr());

		f = new CFormObj();
		myforms.AddTail(f);
		f->SetParent(p2);
		f->SetMailSubject("");
		f->SetMerchMailTemplate("");
		f->SetUsrMailTemplate("");
		f->SetRType(CFormObj::CResultState::CR_NEGATIVE);
		f->SetNextPage("0");
		f->SetUdc("udc_feedback");
		f->setUseCaptcha();
		f->setIdNr(p2->GetIdNr() + 1);
		f->setPageRef(p2->GetIdNr());


		p2 = new CPage(&mysubcatalogs);
		p2->SetTitel("Kontakt");
		p2->setDescription("Kontakt");
		p2->setTemplate("html_de/p_feedback_ok.html"); 
		p2->setPageRef("1400000520");
		p2->SetType(CPage::PageType::PT_INFO);
		p2->setIdNr(1200000310);
		mypages.AddTail(p2);

		//Nur bei framelosem Design
		if (test_layout == 2){
			//DPT_ALTER_ORDER

			// alternativer Bestellablauf
			CPage* ao = new CPage(&mysubcatalogs);
			mypages.AddTail(ao);

			ao->SetTitel("Alternativer Bestellablauf");
			ao->setDescription("");
			ao->setTemplate(verz); //Je nach Auswahl (Noframe oder Framedesign)
			ao->setPageRef("-1");
			ao->setIdNr(CPage::PageDef::DPT_ALTER_ORDER);
			ao->SetType(CPage::PT_CUSTOMPAGE);
			ao->SetOType(CCatObj::CO_FIXED);
			ao->setTemplate("html_de/p_altorder_auswahl.html");
			ao->SetIcon("html_de/p_altorder_bestellformular.html");
			ao->setPicture("html_de/p_altorder_zusammenfassung.html"); //missbraucht für zweites Template


			//Informationsseite für Impressum anlegen
			CPage *pImp = new CPage(&mysubcatalogs);
			pImp->SetTitel("Impressum");
			pImp->setDescription("Impressum");
			pImp->setTemplate("html_de/p_impressum.html");
			pImp->setPageRef("-1");
			pImp->SetType(CPage::PageType::PT_INFO);
			pImp->setIdNr(1200000040);
			mypages.AddTail(pImp);
			//Informationsseite für AGB anlegen
			CPage *pAGB = new CPage(&mysubcatalogs);
			pAGB->SetTitel("AGB");
			pAGB->setDescription("AGB");
			pAGB->setTemplate("html_de/p_agb.html");
			pAGB->setPageRef("-1");
			pAGB->SetType(CPage::PageType::PT_INFO);
			pAGB->setIdNr(1200000050);
			mypages.AddTail(pAGB);
			//Informationsseite für Versandkosten
			CPage *pVersandkosten = new CPage(&mysubcatalogs);
			pVersandkosten->SetTitel("Versandkosten");
			pVersandkosten->setDescription("Versandkosten");
			pVersandkosten->setTemplate("html_de/p_versandkosten.html");
			pVersandkosten->setPageRef("-1");
			pVersandkosten->SetType(CPage::PageType::PT_INFO);
			pVersandkosten->setIdNr(1200000420);
			mypages.AddTail(pVersandkosten);
			//Informationsseite für Datenschutz anlegen
			CPage *pDaS = new CPage(&mysubcatalogs);
			pDaS->SetTitel("Datenschutz");
			pDaS->setDescription("Datenschutz");
			pDaS->setTemplate("html_de/p_datenschutz.html");
			pDaS->setPageRef("-1");
			pDaS->SetType(CPage::PageType::PT_INFO);
			pDaS->setIdNr(1200000060);
			mypages.AddTail(pDaS);
		}
		
		// Connectstring für StdDatenbank anlegen
		m_shop.m_loc_db_name = "DRIVER={Microsoft Access Driver (*.mdb)};DBQ=liveview.mdb;DriverId=25;FIL=MS Access;MaxBufferSize=2048;PageTimeout=5;DefaultDir=.\\;";
		
		//Bestellung kein neues Fenster öffnen wenn Frameloses Design
		POSITION posFr = myframes.GetHeadPosition();
		if (test_layout == 2){
			while(posFr){
				CFrame* f = myframes.GetAt(posFr);
				if (f->GetType() == CFrame::FT_ORDER){
					f->Set_Bestell_Neu_Fenster(FALSE);
				}
				if (f->GetType() == CFrame::FT_MESSAGE){
					//templates für Meldungen eintragen, so kann Bestellvorgang ganz durchgeführt werden
					f->SetTemplate("html_de/p_bestellung_ok.html");
					f->SetTemplCustAck("html_de/p_meldung.html");
				}
				myframes.GetNext(posFr);
			}
		}
		
		//2 Lieferzonen einrichten
		CLieferzone* liefer = new CLieferzone; //Deutschland
		liefer->ZonenId = 1;
		liefer->anzeige = "Deutschland";
		liefer->bezeichnung = "Inland:DE";
		this->myzonenlist.AddTail(liefer);
		CLieferzone* liefer2 = new CLieferzone; //Schweiz
		liefer2->ZonenId = 2;
		liefer2->anzeige = "Schweiz";
		liefer2->bezeichnung = "steuerfrei:CH";
		this->myzonenlist.AddTail(liefer2);

		//2 Zahlungsarten
		CAufschlag* a = new CAufschlag; //Vorkasse
		COleCurrency c;
		c.SetCurrency(6,0);
		a->SetAufschlagId(1);
		a->setDescription("Nachnahme");
		a->Setbezeichnung("Nachnahme");
		a->Setprozentualekosten(0.00);  
		a->Setpreis(c);
		a->Setzscode(0);
		a->Setbestform("html_de/p_altorder_zahlungsart.html");
		a->Setmailvorlage("mail/mail_bestellung_kunde.html");
		a->lieferzonen.Add(1);				//Lieferzone zu Zahlungssart hinzufügen
		a->lieferzonen.Add(2);				//Lieferzonen zu Zahlungssart hinzufügen
		this->myaufschlaglist.AddTail(a);
		CAufschlag* a2 = new CAufschlag; //Bankeinzug
		a2->SetAufschlagId(2);
		a2->Setbezeichnung("Bankeinzug");
		a2->setDescription("Bankeinzug");
		a2->Setprozentualekosten(0.00);
		a2->Setzscode(0);
		a2->Setbestform("html_de/p_altorder_zahlungsart_lastschrift.html");
		a2->Setmailvorlage("mail/mail_bestellung_kunde.html");
		a2->lieferzonen.Add(1);			//Lieferzonen zu Zahlungssart hinzufügen
		a2->lieferzonen.Add(2);			//Lieferzonen zu Zahlungssart hinzufügen
		this->myaufschlaglist.AddTail(a2);

		//Händlerdaten vorbereiten
		CString h_name = sw.ps->m_pPage5->m_haendler_name;
		CString h_HP = sw.ps->m_pPage5->m_haendl_hp;
		CString h_mail = sw.ps->m_pPage5->m_haendl_email;
		CString h_mail_betr = sw.ps->m_pPage5->m_haendl_betreff_bestell;
		CString h_betr_best  = sw.ps->m_pPage5->m_haendl_betreff_best;
		CString h_logo = sw.ps->m_pPage5->m_haendler_logo;
		CString h_adresse = sw.ps->m_pPage5->m_haendler_adresse;
		h_adresse.Replace("\n", "\n<br>"); // \n nach <br> ersetzen zur richtigen Darstellung im Impressum
		
		CHaendlerData* h = new CHaendlerData; //Den ersten Händler anlegen
		h->Sethid("1000000"); // Haendlerid
		h->Sethname(h_name); //Händlername
		h->Sethurl_hp(h_HP); //Händler Homepage
		h->Sethemail(h_mail); //Händler Email für Bestellungen
		h->Sethmsubj(h_mail_betr); //Händler Betreff für Bestellungen
		h->Sethcsubj(h_betr_best); // Händler Betreff für Bestätigung
		h->Sethemailreply(h_mail); //Händler Email für Bestätigungen
		h->Setstandard("1000000"); // Zum Standardhaendler machen
		h->Setzahlarten("1:2");	   // Zahlungsart 1 und 2 zuweisen
		h->Sethlogo(h_logo);	   // Händlerlogo eintragen
		h->Sethhaendler_ack("mail/mail_bestellung_haendler.html"); //Mailvorlage an Händler eintragen
		h->Sethzusatz(h_adresse);	//Händleradresse in Zusatz schreiben

		h->Sethimpressum(h_adresse + "<br><br>Geschäftsfüher Enrico Mustermann<br>Telefon 0123456789<br>" +  h_mail);
		//Händler hinzufühen 
		this->myhaendlerlist.AddTail(h);

		this->m_shop.m_catcss = 1; //Catalog Identifier über css darstellen
		

		//1. Kunden anlegen

		CUserData* u = (CUserData *) new CUserData;
		myuserlist.AddHead(u);
		u->setIdNr("1");
		u->Setfirma("Test AG");
		u->Setname("Testermann");
		u->Setvorname("Testi");
		u->Setort("Testerhausen");
		u->Setstrasse("Testerweg 7");
		u->SetPLZ("12345");
		u->Setemail("info@shoppilot.de");
		u->SetPasswd("test");
		u->SetLogin("test");

		#include ".\autogenimage.h"
		CAutoGenImage_ManageDlg::Setup(this);

		// mit jedem Erstellen ausführen
		m_shop.m_bSyncAutoGenImagesOnReplication = true;

		POSITION agipos = myautogenimages.findByFieldName(DN_BILD);
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(250);
			agi->setWidth(250);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_1");
		}


		agipos = myautogenimages.findByFieldName(DN_DETAILBILD);
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(500);
			agi->setWidth(500);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_2");
		}
		agipos = myautogenimages.findByFieldName("IMG1LG");
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(1000);
			agi->setWidth(1000);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_1");
		}
		agipos = myautogenimages.findByFieldName("IMG1MD");
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(500);
			agi->setWidth(500);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_1");
		}
		agipos = myautogenimages.findByFieldName("IMG1SM");
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(250);
			agi->setWidth(250);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_1");
		}
		agipos = myautogenimages.findByFieldName("IMG2LG");
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(1000);
			agi->setWidth(1000);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_2");
		}
		agipos = myautogenimages.findByFieldName("IMG2MD");
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(500);
			agi->setWidth(500);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_2");
		}
		agipos = myautogenimages.findByFieldName("IMG2SM");
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(250);
			agi->setWidth(250);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_2");
		}
		agipos = myautogenimages.findByFieldName("IMG3LG");
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(1000);
			agi->setWidth(1000);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_3");
		}
		agipos = myautogenimages.findByFieldName("IMG3MD");
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(500);
			agi->setWidth(500);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_3");
		}
		agipos = myautogenimages.findByFieldName("IMG3SM");
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(250);
			agi->setWidth(250);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_3");
		}
		agipos = myautogenimages.findByFieldName("IMG4LG");
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(1000);
			agi->setWidth(1000);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_4");
		}
		agipos = myautogenimages.findByFieldName("IMG4MD");
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(500);
			agi->setWidth(500);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_4");
		}
		agipos = myautogenimages.findByFieldName("IMG4SM");
		if (agipos) {
			CAutoGenImage* agi = myautogenimages.GetAt(agipos);

			agi->setOverwriteAll(true);
			agi->setHeight(250);
			agi->setWidth(250);
			agi->setImageDir("images/product");
			agi->setSrc("(Verzeichnis)");
			agi->setImageDirPostfix("_4");
		}


		InitDataLinks();
		WriteCgi(m_shop.logotext); // das erste CGI für Schnellansicht erzeugen
		m_DocIsOpen=TRUE;
		
		OnProjectNotes(); // Infos zum Projekt anzeigen

		// alle INI-Einträge auf Projektebene
		Cpilotini::InitializeINIFile(this);

		UpdateAllViews(NULL);
		SetModifiedFlag(TRUE);
		DOCVER = SCHEMA;

		CString Cgi;
		if (!m_shop.LocCgiOnSrvAlias.IsEmpty())
			Cgi = m_shop.LocCgiOnSrvAlias;
		else
			Cgi = m_shop.LocCgiOnServer;


		CString port;
		int i = m_shop.LocWebServer.Find(":",10);
		if (i >= 10) {
			port = m_shop.LocWebServer.Right(m_shop.LocWebServer.GetLength() - i - 1);
		} else port = "80";

		
		p_liveviewpi =  NULL;
		if (!(  Cpilotini::GetSPilotProfileString("liveview","status")==(CString)"off")) {
		p_liveviewpi = CUtil::StartLiveView(m_shop.m_Catalog,
			Cgi + "/",
			m_shop.CatalogOnServer + "/",port);
		}
		// Combobox auf Offline setzen 
		CComboBox* co = (CComboBox*) pMFRAME->m_wndDlgBar.GetDlgItem(IDC_ONOFFLINE);
		co->SetCurSel(0);
		co->UpdateData(false);

		m_shop.openLogFile();





	} else {
		SetTitle("kein Shop geladen");
		SetPathName("kein Shop geladen.ist",FALSE);
	}



}

void CIstoolDoc::OnUpdateFileSave(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnUpdateFileSaveAs(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnUpdateEditCopy(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(FALSE);
}

void CIstoolDoc::OnUpdateEditCut(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(FALSE);
}

void CIstoolDoc::OnUpdateEditDelete(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(FALSE);
}

void CIstoolDoc::OnUpdateEditPaste(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(FALSE);
}

void CIstoolDoc::OnUpdateImport(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnUpdateVorlagenverz(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

CItem* CIstoolDoc::GetFirstPageItem(CString PageId)
{
	POSITION i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		if (strcmp(it->GetPageRef(),PageId) == NULL) {
			if (it->GetPrev() == NULL) return it;
		} 	
		myitems.GetNext(i);
	}
	return NULL;
}

void CIstoolDoc::TempExportPage(CString & str, CString id)
{
	WriteLists(NULL,&str, 1);
	POSITION p = mypages.GetHeadPosition();
	// find page
	while (p) { 
		CPage* pa = mypages.GetAt(p);
		if (atoi(pa->GetIdNr())==atoi(id)) {
			WritePage(pa,&str);
 		}
		mypages.GetNext(p);
	}
}

void CIstoolDoc::TempExportItem(CString &str, CString id)
{
	WriteLists(NULL,&str, 1);
	POSITION p = myitems.GetHeadPosition();
	// find page
	while (p) { 
		CItem* pi = myitems.GetAt(p);
		if (strcmp(pi->GetIdNr(),id) == 0) {
			WriteItem(pi,&str);
 		}
		myitems.GetNext(p);
	}
}

void CIstoolDoc::OnKurzbeschreibung() 
{
   HWND hwnd =
   HtmlHelp(
             GetDesktopWindow(),
             AfxGetApp()->m_pszHelpFilePath,
             HH_DISPLAY_TOPIC,
             NULL) ;
}

void CIstoolDoc::Katalog(int mode) {
	CString CatFile = m_shop.m_Catalog + "\\catalog.dbs";
	TRY
	{	
		CStdioFile* df = NULL;
		CStdioFile* f = new CStdioFile(CatFile.GetBuffer(1024), CFile::modeCreate | CFile::modeWrite | CFile::typeText );

		WriteLists(f,(CString*) 0, !mode);

		

		POSITION p = mypages.GetHeadPosition();
		// find root 
		while (p) { 
			CPage* pa = mypages.GetAt(p);
			if (strcmp(pa->GetPageRef(),"-1") == 0) {
				WriteCatalog(pa,f,df,!mode);
 			}
			if ((strcmp(pa->GetPageRef(),"-2") == 0)) {
				WriteCatalog(pa,f,df,!mode);
 			}
			mypages.GetNext(p);
		}
		WriteSitem(f,(CString*) 0, !mode);
		if (df) df->Close();
		f->Close();
		if (df) delete df;
		delete f;
	}
	CATCH( CFileException, e )
	{
		CString err;
		err.Format("Fehler: %d",e->m_cause);
		AfxMessageBox(CatFile + ": Konnte Datei nicht erstellen\n" + err,
		MB_ICONEXCLAMATION);
	}
	END_CATCH
	if (mode) { //zusätzliche Dateien bei Sicherung
		TRY
		{	
			CString Seiten  = m_shop.m_Catalog + "\\seiten.dbs";
			CString Artikel = m_shop.m_Catalog + "\\artikel.dbs";

			CStdioFile* catalog = new CStdioFile(CatFile.GetBuffer(1024), CFile::modeRead | CFile::typeText );;
			CStdioFile* a = new CStdioFile(Artikel.GetBuffer(1024), CFile::modeCreate | CFile::modeWrite | CFile::typeText );
			CStdioFile* s = new CStdioFile(Seiten.GetBuffer(1024), CFile::modeCreate | CFile::modeWrite | CFile::typeText );
			CString d = "\";\"";

			CString fline = "\"SeitenNr" +d+ "ArtikelNr" +d+ "Beschreibung" +d+ "Preis\"\n";
			a->WriteString(fline);
			
			fline = "\"SeitenNr" +d+ "SeitenReferenz" +d+ "Beschreibung\"\n";
			s->WriteString(fline);

			CString line;
			
			while (catalog->ReadString(line)) {
				if (line.Left(4) == "item") {
					line = line.Right(line.GetLength() -7);
					line.Replace(SEP,d);
					a->WriteString("\"" + line + "\"\n");
				}
				if (line.Left(4) == "page") {
					line = line.Right(line.GetLength() -7);
					line.Replace(SEP,d);
					s->WriteString("\"" + line  + "\"\n");
				}
			}
			s->Close();
			a->Close();
			catalog->Close();
		}
		CATCH( CFileException, e )
		{
			CString err;
			err.Format("Fehler: %d",e->m_cause);
			AfxMessageBox("Fehler beim Erstellen der Export-Dateien\n" + err,
			MB_ICONEXCLAMATION);
		}
		END_CATCH
	}
}

// mode > 0 = Kataog sichern
void CIstoolDoc::OnKatalog() 
{
	Katalog(0);
}

void CIstoolDoc::OnWebsite() 
{
	OnCommonWebsite(FALSE);
}

BOOL CIstoolDoc::OnCommonWebsite(BOOL liveview, BOOL NoReplication, BOOL cdshop) 
{	
	
	SaveSheets();

	//Frames aus Vorlage erzeugen
	CString s;
    CString navi_template, order_template, cart_template;
	CString merchack, emailmerchant, custack, emailmerreply;
	CString csubject, msubject, search_template, notfound_template;	
	CString showwk_template;
	CString search_text;
	CString errmsg_templ, okmsg_templ;
	BOOL reloadsperre_deaktiv,positionenzaehlen,keinwarenkorb,zwk_letzte_seite;
	CString jsmvars;

	if (!CUtil::IsLicenseValid(m_shop.WebServer,m_shop.LicenseKey)) {
			CUtil::ShowInvalidLicense("LE1002");
			return false;
	}

	int count = myitems.GetCount() + mysubitems.GetCount();
	// Artikelanzahl überprüfen

	if (!CUtil::IsLicenseRangeValid(m_shop.WebServer,m_shop.LicenseKey, count)) {
			CUtil::ShowInvalidLicense("LE2002");
			return false;
	}

	
// bei Testversion hartcodiert limitieren
#ifdef testbin
    if ((count > 35) && !liveview) {
		AfxMessageBox("Diese Testversion kann maximal 35 Artikel verarbeiten");
	}
#endif
	
	if (!liveview && (mysubcatalogs.GetCount() > CUtil::LicenseGetSubCats(m_shop.WebServer,m_shop.LicenseKey)))  {
		CUtil::ShowInvalidLicense("LE1003");
		return FALSE;
	}

	if (myhaendlerlist.IsEmpty()) {
		AfxMessageBox("Sie müssen mindestens den Standardhändler definieren um fortfahren zu können\n\
(Unter dem Icon Bestellung|Händler im linken Fenster (Katalog))");
		return false;
	}

	CString DbName;
	int DbType;
	if (m_shop.m_destin && !liveview) { //Internet
		DbName = m_shop.m_db_name;
		DbType = m_shop.db_vend;
	} else { 
		DbName = m_shop.m_loc_db_name;
		DbType = m_shop.db_loc_vend;
	}

	// Hat sich eines der beiden Schemata verändert?
	if (m_shop.getDatenbankschema_veraendert_local() || m_shop.getDatenbankschema_veraendert_remote()) {
		UINT reason = 0;
		BOOL bBreak = FALSE;

		if (m_shop.getDatenbankschema_veraendert_local() && ((m_shop.m_destin == 0) || liveview)) {
			reason = m_shop.getDatenbankschema_veraendert_local_reason();
			bBreak = TRUE;
		} else if (m_shop.getDatenbankschema_veraendert_remote() && m_shop.m_destin) {
			reason = m_shop.getDatenbankschema_veraendert_remote_reason();
			bBreak = TRUE;
		}
		if (bBreak) {
			CString msg = "";

			// Grund / Gründe für den aktuellen Modus bestimmen.

			// Gateway-Connects unterstützen die neuen Angleich-Funktionen nicht.
			// Deshalb muss dort in allen Fällen die DB neu angelegt werden.
			if (CUtil::IsGatewayConnect(DbName)) {
				if (reason & DB_STRUCT_CHANGE_USERDEFFIELDS)
					msg += "\n\n- Sie haben die Datenbankstruktur verändert, indem Sie ein Feld\n\
hinzugefügt oder gelöscht haben. Sie müssen die Datenbank neu anlegen\n\
damit diese Änderungen berücksichtigt werden können.";
				if (reason & DB_STRUCT_CHANGE_NEWSCHEMA)
					msg += "\n\n- Die Datenbankstruktur hat sich mit der neuen Programmversion geändert.";
			}

			// Diese Änderungen erfordern in jedem Fall eine Neuanlage der DB
			if (reason & DB_STRUCT_CHANGE_UNKNOWN) 
				msg += " ";
			if (reason & DB_STRUCT_CHANGE_DELSTMTS)
				msg += "\n\n- Die Anzahl gespeicherter Delete Statements hat eine Grenze überschritten\nsiehe Datenbank | Optionen.";
			if (reason & DB_STRUCT_CHANGE_SUBCATNR)
				msg += "\n\n- Die Nummerierung mindestens eines Subkatalogs hat sich geändert.";
			if (reason & DB_STRUCT_CHANGE_PGID)
				msg += "\n\n- Die Nummer (ID) mindestens einer Seite hat sich geändert.";
			if (reason & DB_PASSWORD_ENCYPTION_CHANGED)
				msg += "\n\n- Die Passwortverschlüsselung wurde geändert.";
			if (msg != "") {
				AfxMessageBox("Die Datenbank muss neu angelegt werden.\nsiehe Hauptmenü (Datenbank|Anlegen))\n\nUrsache:" + msg);
				return FALSE;
			}
		}
	}

	if (m_shop.m_bAutoUpdateCurrencys) // Automatischer Kursabgleich mit EZB
		CWaehrung::UpdateAllCurrencysToEZB(m_shop.HauptWaehrung, &m_shop.m_waehrungen, true);

	if (m_shop.ShopLayout == CShop::LO_NONE) {
		s.LoadString(IDS_INDEX4);
		CUtil::ReplaceFirst(s,"iboshop.cgi",CC_iboshop); }
	if (m_shop.ShopLayout == CShop::LO_LEFT) {
		s.LoadString(IDS_INDEX3);
		CUtil::ReplaceFirst(s,"iboshop.cgi",CC_iboshop); }
	if (m_shop.ShopLayout == CShop::LO_RIGHT) {
		s.LoadString(IDS_INDEX2);
		CUtil::ReplaceFirst(s,"iboshop.cgi",CC_iboshop); }
	if (m_shop.ShopLayout == CShop::LO_BOTH) {
		s.LoadString(IDS_INDEX1);
		CUtil::ReplaceFirst(s,"iboshop.cgi",CC_iboshop); }

	m_shop.jsm_html.enabled = FALSE;
	m_shop.jsm_js.enabled = FALSE;

	// JS Menu
	if ((m_shop.ShopLayout == CShop::LO_NONE) || (m_shop.ShopLayout == CShop::LO_LEFT)) {
		POSITION p = myframes.GetHeadPosition();
		while (p) { 
			CFrame* f = myframes.GetAt(p);
			if ((f->m_enablejsnavi) && (f->GetType() == CFrame::FT_NAVI)) {

				m_shop.jsm_html.enabled = TRUE;
				m_shop.jsm_js.enabled = TRUE;
				f->m_ecke.enabled = TRUE;
				f->m_eckeplus.enabled = TRUE;
				f->m_eckeminus.enabled = TRUE;
				f->m_t.enabled = TRUE;
				f->m_tplus.enabled = TRUE;
				f->m_tminus.enabled = TRUE;
				f->m_vertikal.enabled = TRUE;
				f->m_platzhalter.enabled = TRUE;
				f->m_bgimg.enabled = TRUE;
				
				if (m_shop.ShopLayout == CShop::LO_NONE)  { 
					if (!f->m_jsmenueoben) s.LoadString(IDS_INDEX5);
					else s.LoadString(IDS_INDEX6);
				} else {
					if (!f->m_jsmenueoben) s.LoadString(IDS_INDEX7); //jS Menue unten
					else s.LoadString(IDS_INDEX8);
				}
				CUtil::ReplaceFirst(s,"iboshop.cgi",CC_iboshop);
				CString nh; nh.Format("%d",f->m_naviframeheight);
				CUtil::ReplaceFirst(s,"__NAVHEIGHT__",nh);
				TRY
				{ // start html-Datei für JS-Menü 
					CString jsm;
					jsm.LoadString(IDS_JSM_HTML);

					CStdioFile  f(m_shop.m_Catalog + "/" + m_shop.jsm_html.GetFilename(),
												   CFile::modeCreate | CFile::modeWrite | CFile::typeText );
					f.WriteString(jsm);
					f.Close();
				}
				CATCH( CFileException, e )
				{
					CString err;
					err.Format("Fehler: %d",e->m_cause);
					AfxMessageBox(m_shop.m_Catalog + "/" + m_shop.jsm_html.GetFilename() + ": Konnte Datei nicht erstellen\n" + err,
						MB_ICONEXCLAMATION);

				}
				END_CATCH
				TRY
				{ // start html-Datei für JS-Menü 

					HRSRC hrsrc;		//handle of the resource	
					HGLOBAL hmem;		//handle to resource memory

					hrsrc=FindResource(NULL,(LPCTSTR) IDR_JSM, "MYRCDATA");

					hmem=LoadResource (NULL,hrsrc);

					//lock the resource to get a pointer for it
					char* rd=(char*)LockResource (hmem);
					
					CString jsm = rd;

					CStdioFile  f(m_shop.m_Catalog + "/" + m_shop.jsm_js.GetFilename(),
												   CFile::modeCreate | CFile::modeWrite | CFile::typeText );
					f.WriteString(jsm);
					f.Close();
				}
				CATCH( CFileException, e )
				{
					CString err;
					err.Format("Fehler: %d",e->m_cause);
					AfxMessageBox(m_shop.m_Catalog + "/" + m_shop.jsm_html.GetFilename() + ": Konnte Datei nicht erstellen\n" + err,
						MB_ICONEXCLAMATION);

				}
				END_CATCH




				CString port;
				int i = m_shop.LocWebServer.Find(":",10);
				if (i >= 10) {
					port = m_shop.LocWebServer.Right(m_shop.LocWebServer.GetLength() - i - 1);
				} else port = "";

				CString base; // Basis URL für JS Menüframe
				if (m_shop.m_destin && !liveview) { //Internet
					base = m_shop.WebServer + "/" + m_shop.CatalogOnServer  + "/";
				} else {  //lokal
						if (liveview)
							if (port.IsEmpty())
								base =  "http://127.0.0.1/" + m_shop.CatalogOnServer + "/";
							else
								base =  "http://127.0.0.1:" + port + "/" + m_shop.CatalogOnServer + "/";
						else
							base = m_shop.LocWebServer + "/" + m_shop.CatalogOnServer + "/";
				}

				CString fontsize; fontsize.Format("%d",f->m_fontsize);
				CString enablepm; enablepm.Format("%d",f->m_enablepm);
                CString autoclose; autoclose.Format("%d",f->m_jsmautoclose);
				jsmvars = "var jsmBackground= \"" +f->m_bgimg.GetFilename() +
                        "\"; var jsmstyles     = \"" +f->m_morestyles.GetFilename() +
                        "\"; var jsmBgColor    = \"" +f->m_bgcol +
						"\"; var jsmFgColor    = \"" +f->m_fgcol +   
						"\"; var jsmHiBg       = \"" +f->m_selbgcol +
						"\"; var jsmHiFg       = \"" +f->m_selfgcol +
						"\"; var jsmFont       = \"" +f->m_font +
						"\"; var jsmFontSize   = \"" + fontsize +
						"\"; var jsmFolders    = \"" + enablepm +
						"\"; var jsmBase       = \"" + base +
						"\"; var jsmCorner     = \"" +f->m_ecke.GetFilename() +
						"\"; var jsmCornerPlus = \"" +f->m_eckeplus.GetFilename() +
						"\"; var jsmCornerMinus= \"" +f->m_eckeminus.GetFilename() +
						"\"; var jsmT		    = \"" +f->m_t.GetFilename() +
						"\"; var jsmTPlus      = \"" +f->m_tplus.GetFilename() +
						"\"; var jsmTMinus     = \"" +f->m_tminus.GetFilename() +
						"\"; var jsmVertical   = \"" +f->m_vertikal.GetFilename() +
                        "\"; var jsmautoclose  = \"" + autoclose +
						"\"; var jsmSpace      = \"" +f->m_platzhalter.GetFilename() + "\";\n";
				} else {
				f->m_ecke.enabled = FALSE;
				f->m_eckeplus.enabled = FALSE;
				f->m_eckeminus.enabled = FALSE;
				f->m_t.enabled = FALSE;
				f->m_tplus.enabled = FALSE;
				f->m_tminus.enabled = FALSE;
				f->m_vertikal.enabled = FALSE;
				f->m_platzhalter.enabled = FALSE;
				f->m_bgimg.enabled = FALSE;
			}
			myframes.GetNext(p);
		}
	}
	
	
	POSITION pp = mypages.GetHeadPosition();
	CPage *pa;
	while (pp) { // Seite 0 finden
		pa = mypages.GetAt(pp);
		if (pa->GetIntIdNr() == 0) break;
		mypages.GetNext(pp);
	}
    CUtil::ReplaceFirst(s,"__TITEL__",pa->GetDescription());


	CFrame * f;
    POSITION p = myframes.GetHeadPosition();
	int border = 0;
	while (p) { 
		f = myframes.GetAt(p);
		if (f->Get_border()) { // in Framesets 
  	 		CUtil::ReplaceFirst(s,"__BRDW__",3);
  			CUtil::ReplaceFirst(s,"__BRDW__",3);
			border = 1;
        }
		myframes.GetNext(p);
	}

	if (!border) { // kein Border
		CUtil::ReplaceFirst(s,"__BRDW__",0);
		CUtil::ReplaceFirst(s,"__BRDW__",0);
    }



	CString port;
	int i = m_shop.LocWebServer.Find(":",10);
	if (i >= 10) {
		port = m_shop.LocWebServer.Right(m_shop.LocWebServer.GetLength() - i - 1);
	} else port = "";

	CString CgiOnServer;
	CString WebServer;
	if ((m_shop.m_destin == 0) || liveview) { //lokal
		CgiOnServer  = m_shop.LocCgiOnServer;
	
		if (liveview)
			if (port.IsEmpty())
				WebServer = "http://127.0.0.1";
			else
				WebServer = "http://127.0.0.1:" + port;
		else WebServer = m_shop.LocWebServer;
	} else { // Internet
		CgiOnServer  = m_shop.CgiOnServer;
		WebServer = m_shop.WebServer;
	}


	CString HTTPCgi;
	if (m_shop.m_destin && !liveview)  //Internet
		if (!m_shop.CgiOnSrvAlias.IsEmpty())
			HTTPCgi = m_shop.CgiOnSrvAlias;
		else
			HTTPCgi = m_shop.CgiOnServer;
	else	 //lokal
		if (!m_shop.LocCgiOnSrvAlias.IsEmpty())
			HTTPCgi = m_shop.LocCgiOnSrvAlias;
		else
			HTTPCgi = m_shop.LocCgiOnServer;

	p = myframes.GetHeadPosition();
	while (p) { 
		f = myframes.GetAt(p);
		// Nur bei Layout mit Navigation
        if ((f->GetType() == CFrame::FT_NAVI)  &&
			((m_shop.ShopLayout == CShop::LO_LEFT) || (m_shop.ShopLayout == CShop::LO_NONE)) ) {
			navi_template = f->GetTemplate();
			CString url =	WebServer + "/" + HTTPCgi + "/" + CC_iboshop + "?shownavi,__KEY__";
  			CUtil::ReplaceFirst(s,"__NAVI__",url);
			CUtil::ReplaceFirst(s,"__SIZE__",f->Get_f_hoehe());
			CUtil::ReplaceFirst(s,"__MW__",f->Get_b_breite());
			CUtil::ReplaceFirst(s,"__MH__",f->Get_b_hoehe());
			if (f->Get_scroll()) 
				CUtil::ReplaceFirst(s,"__SCROLL__","AUTO");
			else
				CUtil::ReplaceFirst(s,"__SCROLL__","NO");
			if (f->Get_border()) 
				CUtil::ReplaceFirst(s,"__BORDER__","YES");
			else
				CUtil::ReplaceFirst(s,"__BORDER__","NO");
			url =	WebServer + "/" + HTTPCgi + "/" + CC_iboshop + "?jsmenu,__KEY__";
			CUtil::ReplaceFirst(s,"__MYJSM__",url);
		}
        

		// Nur bei Layout mit Warenkorb
        if (f->GetType() == CFrame::FT_CART) {
            cart_template = f->GetTemplate();
		    showwk_template = f->GetAltCartTempl();
            if ((m_shop.ShopLayout == CShop::LO_LEFT) || (m_shop.ShopLayout == CShop::LO_RIGHT)) {
			    CString url =	WebServer + "/" + HTTPCgi + "/" + CC_iboshop + "?showcart,__KEY__";
			    CUtil::ReplaceFirst(s,"__CART__",url);
			    CUtil::ReplaceFirst(s,"__SIZE2__",f->Get_f_hoehe());
			    CUtil::ReplaceFirst(s,"__MW__",f->Get_b_breite());
			    CUtil::ReplaceFirst(s,"__MH__",f->Get_b_hoehe());
			    if (f->Get_scroll()) 
			    CUtil::ReplaceFirst(s,"__SCROLL__","AUTO");
			    else
			    CUtil::ReplaceFirst(s,"__SCROLL__","NO");
			    if (f->Get_border()) 
				    CUtil::ReplaceFirst(s,"__BORDER__","YES");
			    else
				    CUtil::ReplaceFirst(s,"__BORDER__","NO");
            }
			positionenzaehlen = f->GetPositionenZaehlen();

			if (m_shop.ShopLayout >= m_shop.LO_BOTH) //  nur bei Basic und Alternate 
				keinwarenkorb = f->GetKeinWarenkorb();
			else
				keinwarenkorb = false;
			
			zwk_letzte_seite = f->GetLetzteSeiteAnzeigen();
			reloadsperre_deaktiv = f->GetReloadsperreDeaktiv();

		}
        if (f->GetType() == CFrame::FT_ORDER) {
			// wird wegen Händlerliste nicht mehr gebraucht
			// f->SetTemplMerchAck("");
			f->SetTemplCustAck("");

			order_template = f->GetTemplate();
            merchack = f->GetTemplMerchAck();
			emailmerchant =f->m_emailmerchant;
			CUtil::ReplaceFirst(emailmerchant,"@","\\@"); //perl 5
			custack = f->GetTemplCustAck();
			emailmerreply = f->m_emailmerreply;
			CUtil::ReplaceFirst(emailmerreply,"@","\\@"); //perl 5
			csubject = f->betreff_kunde;
			msubject = f->betreff_haendler;
		}
        if (f->GetType() == CFrame::FT_SEARCH) {
			search_template = f->GetTemplate();
			notfound_template = f->GetTemplCustAck();
			int nfirst = 0;
			CString t;

			if (f->m_itemid) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_descr) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_ergaenz1) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_ergaenz2) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_zusatz) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_detail) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_ergaenz3) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
			if (f->m_ergaenz4) { 
				search_text += "1";
			} else {
				search_text += "0";
			}
		}
        if (f->GetType() == CFrame::FT_MESSAGE) {
			errmsg_templ  = f->GetTemplCustAck();
			okmsg_templ   = f->GetTemplate();
		}
		CString url =	WebServer + "/" + HTTPCgi + "/" + CC_iboshop + "?show0,__KEY__";
//        CUtil::ReplaceFirst(s,"__CATALOG__",url);
		myframes.GetNext(p);
	}
	
	if (m_shop.ShopLayout != CShop::LO_BOTH) {
		// index2
		if (m_shop.autoindex2) {
			TRY
			{
				CStdioFile  f(m_shop.m_Catalog + "/" + m_shop.index2.GetFilename(),
											   CFile::modeCreate | CFile::modeWrite | CFile::typeText );
				f.WriteString(s);
				f.Close();
			}
			CATCH( CFileException, e )
			{
				CString err;
				err.Format("Fehler: %d",e->m_cause);
				AfxMessageBox(m_shop.m_Catalog + "/" + m_shop.index2.GetFilename() + ": Konnte Datei nicht erstellen\n" + err,
					MB_ICONEXCLAMATION);

			}
			END_CATCH
			#ifdef _DEBUG
				AfxMessageBox(s);
			#endif
		}
		CString index2_url = WebServer + "/" + HTTPCgi + "/" + CC_iboshop + "?index";
 			
		s.LoadString(PRE_INDEX);
		CUtil::ReplaceFirst(s,"iboshop.cgi",CC_iboshop);


		CUtil::ReplaceFirst(s,"__LOCATION__",index2_url);
		CUtil::ReplaceFirst(s,"__LOCATION__",index2_url);
	} else { //BASIC
		CString url =	WebServer + "/" + HTTPCgi + "/" + CC_iboshop + "?show0";
        CUtil::ReplaceFirst(s,"__CATALOG__",url);
	}

	if (m_shop.index_keywords) {
		CString keyw,desc;
		POSITION kp = mypages.GetHeadPosition();
		while (kp) { 
			CPage* pa = mypages.GetAt(kp);
			CString t;
			t = pa->GetTitel();
			if (t.GetLength() == 0) t = pa->GetDescription();
			keyw += t + ", ";
			mypages.GetNext(kp);
		}
		CUtil::ReplaceFirst(s,"__KEYWORDS__",keyw);

		POSITION ki = myitems.GetHeadPosition();
		while (ki) { 
			CItem* pi = myitems.GetAt(ki);
			CString t;
			t = pi->GetDescription();
			desc += t + " ";
			mypages.GetNext(ki);
		}
		CUtil::ReplaceFirst(s,"__DESCRIPTION__",desc);

		// Titel für index.html (bei Basic doppelt geschr.)
		POSITION tp = mypages.GetHeadPosition();
		CString t;
		while (tp) { 
				CPage* pa = mypages.GetAt(tp);
				if (pa->GetIntIdNr() == 0) {
					t = pa->GetTitel();
					if (t.GetLength() == 0) t = pa->GetDescription();
					break;
				}
				mypages.GetNext(tp);
		}
	    CUtil::ReplaceFirst(s,"__TITEL__",t);

	}

	if (m_shop.autoindex) {
		TRY
		{
 			CStdioFile f(m_shop.m_Catalog +"/" + m_shop.IndexName.GetFilename(),
										   CFile::modeCreate | CFile::modeWrite | CFile::typeText );
			f.WriteString(s);
			f.Close();
		}
		CATCH( CFileException, e ) {
			CString err;
			err.Format("Fehler: %d",e->m_cause);

			AfxMessageBox( m_shop.IndexName.GetFilename()  + ": Konnte Datei nicht erstellen\n" + err,
				MB_ICONEXCLAMATION);
		}
		END_CATCH
	}
		
	{
		CWaitCursor cur;

		WriteCgi(m_shop.logotext, navi_template, order_template, cart_template, merchack, emailmerchant,
				custack, emailmerreply,csubject, msubject, search_template, notfound_template,
				showwk_template,search_text,errmsg_templ,okmsg_templ,positionenzaehlen,keinwarenkorb,jsmvars,liveview,
				zwk_letzte_seite,reloadsperre_deaktiv,cdshop);
	}
	
	if (!CUtil::IsGatewayConnect(DbName)) {
		CDbReplication dbr(this,&DbName,DbType);
		// Soll Protokollfenster kommen ?
		if (IDOK != dbr.DoModal(m_shop.m_db_protokoll,m_shop.m_db_verbose,liveview)) return false;

		// falls sich der Connectstring geändert hat
		if (m_shop.m_destin && !liveview) { //Internet
			m_shop.m_db_name = DbName;
		} else { 
			m_shop.m_loc_db_name = DbName; 
		}	

		if (!liveview) { // kein liveview
			CCopyfilesDlg cf(&m_shop);
			cf.DoModal();
		}

	} else { // Reihenfolge umdrehen

		if (!liveview) { // kein liveview
			CCopyfilesDlg cf(&m_shop);
			cf.DoModal(TRUE); // IMMER nur cgis übertragen
		}

		if (!NoReplication) { // bei Datenbank anlegen keine Replikation

			CDbReplication dbr(this,&DbName,DbType);
			// Soll Protokollfenster kommen ?
			if (IDOK != dbr.DoModal(m_shop.m_db_protokoll,m_shop.m_db_verbose,liveview)) return false;

			// falls sich der Connectstring geändert hat
			if (m_shop.m_destin && !liveview) { //Internet
				m_shop.m_db_name = DbName;
			} else { 
				m_shop.m_loc_db_name = DbName; 
			}

			if (!liveview) { // kein liveview
				CCopyfilesDlg cf(&m_shop);
				cf.DoModal(FALSE); // Alles nötige übertragen
			}
		}
	}
	//Zeit der letzten Erstellung eintragen
	if (m_shop.m_destin && !liveview) { // FTP Kopieren
		m_shop.LastSaved = CUtil::GetModiTime();
		DelReset();
	} else {
		m_shop.LastSavedLoc = CUtil::GetModiTime();
		DelResetLokal();
	}

	SetModifiedFlag(TRUE); // Erstellungszeit
	
	return true;
}



void CIstoolDoc::OnUpdateKatalog(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnWebEinst() 
{
	CNewShop ns;
	ns.m_pPage2->m_startseite = m_shop.IndexName.GetFilename();
	ns.m_pPage2->m_webserver = m_shop.WebServer ;
	ns.m_pPage2->m_server_katalogverz = m_shop.CatalogOnServer ;
	ns.m_pPage2->m_server_cgibin = m_shop.CgiOnServer;
	ns.m_pPage2->m_server_cgibin_alias = m_shop.CgiOnSrvAlias;
	ns.m_pPage2->m_serverkatalogverz_asym=m_shop.CatalogOnServerAsym;

	ns.m_pPage2->my_auto  = m_shop.autoindex;
	ns.m_pPage2->my_auto2 = m_shop.autoindex2;

	ns.m_pPage3->m_webserver = m_shop.LocWebServer ;
	ns.m_pPage3->m_server_cgibin = m_shop.LocCgiOnServer;
	ns.m_pPage3->m_server_cgibin_alias = m_shop.LocCgiOnSrvAlias;

	ns.m_pPage3b->m_secure_webserver = m_shop.SecureWebServer;
	ns.m_pPage3b->m_crypt_on = m_shop.crypt_on;
	ns.m_pPage3b->m_bMD5PWDOnline = m_shop.m_bMD5PWDOnline;

    // Ursprung der LiveView relevanten Felder merken
    CString tmp_CatalogOnServer, tmp_CgiOnServer, tmp_LocWebServer;
    tmp_CatalogOnServer = m_shop.CatalogOnServer;
    tmp_CgiOnServer     = m_shop.CgiOnServer;
    tmp_LocWebServer    = m_shop.LocWebServer;
	
	if (ns.DoModal() != IDOK) {
		return;
	}
	m_shop.IndexName.SetFilename(ns.m_pPage2->m_startseite);
	m_shop.WebServer = ns.m_pPage2->m_webserver;
	m_shop.CatalogOnServer = ns.m_pPage2->m_server_katalogverz;
	m_shop.CgiOnServer = ns.m_pPage2->m_server_cgibin;
	m_shop.CgiOnSrvAlias = ns.m_pPage2->m_server_cgibin_alias;
	m_shop.autoindex  = ns.m_pPage2->my_auto;
	m_shop.autoindex2 =  ns.m_pPage2->my_auto2;
	m_shop.CatalogOnServerAsym = ns.m_pPage2->m_serverkatalogverz_asym;

	m_shop.LocWebServer = ns.m_pPage3->m_webserver;
	m_shop.LocCgiOnServer = ns.m_pPage3->m_server_cgibin;
	m_shop.LocCgiOnSrvAlias = ns.m_pPage3->m_server_cgibin_alias;
	m_shop.SecureWebServer = ns.m_pPage3b->m_secure_webserver;
	m_shop.crypt_on = ns.m_pPage3b->m_crypt_on;
	m_shop.m_bMD5PWDOnline = ns.m_pPage3b->m_bMD5PWDOnline;


	
	CUtil::m_isdecode = FALSE; // noch nicht decodiert

	SetModifiedFlag(TRUE);

    // wurde das Kataolgverzeichnis oder CGI-BIN geändert, LiveView neu starten
    if ( (tmp_CatalogOnServer != m_shop.CatalogOnServer) ||
         (tmp_CgiOnServer     != m_shop.CgiOnServer) ||
         (tmp_LocWebServer    != m_shop.LocWebServer)) {

		p_liveviewpi = CUtil::RestartLiveView(p_liveviewpi ? &p_liveviewpi : NULL);
    }
}

void CIstoolDoc::OnUpdateWebEinst(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}


void CIstoolDoc::OnUpdateLokalabl(CCmdUI* pCmdUI) 
{
   if (m_shop.m_LocalWeb.IsEmpty()) pCmdUI->Enable(FALSE);
   else  pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}



void CIstoolDoc::WriteLists(CStdioFile* f, CString *str, int conv)
{
	CString buf,tmp;
	//Listen schreiben
    POSITION l = myalists.GetHeadPosition();
	while (l) { 
		CAList* pl = myalists.GetAt(l);
		if (conv) CUtil::HTMLConv(pl->GetDescription(),tmp);
		else tmp = pl->GetDescription(); 
		buf = "list" + SEP + pl->GetIdNr() + SEP + tmp + "\n";
				if (f != NULL) f->WriteString(buf);
				if (str != NULL) *str =  *str + buf; 
		myalists.GetNext(l);
	}
}

void CIstoolDoc::WriteSitem(CStdioFile* f, CString *str, int conv)
{
	CString buf,tmp;
	//Variantenartikel
	POSITION p = myitems.GetHeadPosition();
	while(p) {
		CItem* it = myitems.GetAt(p);
		if (!it->GetLink()) { 
			CSubItem *si = it->GetSubItem();
			while (si) { 
				CString r;
				if (conv) { //für online Katalog
					CUtil::HTMLConv(si->GetDescription(),tmp);
					buf = "sitm" + SEP + si->GetIdNr() + SEP + si->GetItemRef() + SEP + si->GetPrice() + SEP + tmp + "\n";
				}
				else { //für Sicherung
 					 tmp = si->GetDescription();
			  		 buf = "sitm" + SEP +  SEP + si->GetIdNr() + SEP
					   + tmp +  SEP + si->GetPrice()
					   + SEP  // pic
					   + SEP  // zusatz
					   + SEP  // Template
					   + SEP  // detailpic,
					   + SEP  // detailtext
					   + SEP  // Listbox1 
					   + SEP  // Listbox2
					   + SEP  // Steuer
					   + SEP + si->GetItemRef()
					   + SEP + "\n";
				}
				if (f != NULL) f->WriteString(buf);
				if (str != NULL) *str =  *str + buf; 
				si = si->GetNext();
			}
		}
		myitems.GetNext(p);
	}
}

CString CIstoolDoc::WriteDetail(CItem *it, CStdioFile* df) 
{
	CString buf,tmp;
	int pos = (int) df->GetPosition();
	if (it->GetTemplate().GetLength() > 3) {
	    buf = it->GetTemplate() + SEP + it->GetDetailPicture() + "\n";
		CUtil::HTMLConv(it->GetDetailText(),tmp);
		buf += tmp;
		if (df != NULL) df->WriteString(buf + "\n");
		buf.Format("%d",pos);
	} else buf= ""; // kein Detail
	return buf; //Position in der Datei
}

void CIstoolDoc::WriteCatalog(CPage *pp, CStdioFile* f, CStdioFile* df, int conv)
{
	//CString r,t,e1,e2,e3,e4;
 
	// catalog.dbs und fixed-Seite nicht schreiben
	if ( (!conv) && pp->isFixed() ) return;
	CString		*buf = new CString(),
				*r = new CString(),
				*t = new CString(),
				*e1 = new CString(),
				*e2 = new CString(),
				*e3 = new CString(),
				*e4 = new CString();

/*	// ist es eine Seite im Lagerbereich
	CPage *pg = pp;
	while (pg->GetParent()) {
		pg=pg->GetParent();
	}
	// dann nur wenn Sie als OnlineSeite gekennzeichnet ist
	if (atoi(pg->GetPageRef()) < -1) {
		if ((pp->OnlineSeite) && (conv)) ; else return;
	}
*/	
	if (conv) CUtil::HTMLConv(pp->GetDescription(),*r);
	else *r = pp->GetDescription();

	if (conv) CUtil::HTMLConv(pp->GetTitel(),*t);
	else *t = pp->GetTitel();



	*buf = "page" + SEP + pp->GetIdNr() + SEP + pp->GetPageRef() + SEP
				 + *r + SEP + pp->GetTemplate()
				 + SEP + pp->GetPicture()
  			     + SEP + *t 
				 + SEP + pp->GetIcon() + "\n";

	if (f != NULL) f->WriteString(*buf);

	// items zu dieser Seite finden
	CItem* it = pp->GetItem();
	while (it) { // items schreiben
		CString r,detailpos,z;
		if (conv) CUtil::HTMLConv(it->GetDescription(),r);
		else r = it->GetDescription();
		
		// Zusatztext
		if (conv) CUtil::HTMLConv(it->GetZText(),z);
		else z = it->GetZText();

		// Ergaenzung
		if (conv) CUtil::HTMLConv(it->GetErgaenz1(),*e1);
		else *e1 = it->GetErgaenz1();

		if (conv) CUtil::HTMLConv(it->GetErgaenz2(),*e2);
		else *e2 = it->GetErgaenz2();

		CString ss;		ss.Format("%d",it->GetSteuersatz());

		*buf = "item" + SEP + it->GetPageRef() + SEP + it->GetIdNr() + SEP
				   + r + SEP + it->GetPrice()
				   + SEP + it->GetPicture() + SEP + z;
		//Detailtext
		if (conv) { // optimiert für Katalog
			*buf += SEP + ss;
			detailpos = WriteDetail(it,df); // Detail ins separates File
			if (detailpos.GetLength()) {
				*buf += SEP + *e1 + SEP + *e2
					+ SEP + detailpos; 
				if (it->GetListbox2().GetLength()) {
						 *buf += SEP + it->GetListbox1();
						 *buf += SEP + it->GetListbox2();
				} else if (it->GetListbox1().GetLength()) 
						   *buf += SEP + it->GetListbox1();
			} else { // keine Details
				if (e2->GetLength()) {
				   *buf += SEP + *e1;
				   *buf += SEP + *e2;
				} else  
				if (e1->GetLength()) {
				   *buf += SEP + *e1;
				}
			}

		}
		else { // für Sicherung
		    *e3 = it->GetErgaenz3();
			*e4 = it->GetErgaenz4();
			*buf += SEP + it->GetTemplate()
				    +  SEP + it->GetDetailPicture()
					+  SEP + it->GetDetailText()
				    +  SEP + it->GetListbox1()
				    +  SEP + it->GetListbox2()
					+  SEP + ss
					+  SEP //Hauptartikel nich vorhanden
					+  SEP + *e1 + SEP + *e2 
					+  SEP + *e3 + SEP + *e4
                    +  SEP
					+ it->getStafm1() + SEP 
					+ it->getStafp1() + SEP 
					+ it->getStafm2() + SEP 
					+ it->getStafp2() + SEP 
					+ it->getStafm3() + SEP 
					+ it->getStafp3() + SEP 
					+ it->getStafm4() + SEP 
					+ it->getStafp4();
					// benutzerdefinierte Werte
					POSITION p = it->extra_attrib_data.GetHeadPosition();
					while (p) {
						CCatAttribData *ad = it->extra_attrib_data.GetAt(p);
						if (ad->np->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
							*buf += SEP + ad->GetValue();
						}
						it->extra_attrib_data.GetNext(p);
					}
		}
		*buf += "\n";
		if (f != NULL) f->WriteString(*buf);
		it = it->GetNext();
	}

	delete buf;
	delete r;
	delete t;
	delete e1;
	delete e2;
	delete e3;
	delete e4;

	//Seiten und Artikel schreiben	
	POSITION p = mypages.GetHeadPosition();
	while (p) { 
		CPage* pa = mypages.GetAt(p);
		if (pa->GetParent() == pp) {
				WriteCatalog(pa,f,df,conv);
		}
		mypages.GetNext(p);
	}
}

// für Schnellansicht
void CIstoolDoc::WritePage(CPage *pp, CString *str)
{
	CString buf;
	CString r,t;
	CUtil::HTMLConv(pp->GetDescription(),r);
	CUtil::HTMLConv(pp->GetTitel(),t);
	
	buf = "page" + SEP + pp->GetIdNr() + SEP + pp->GetPageRef() + SEP
				 + r + SEP + pp->GetTemplate()
				 + SEP + pp->GetPicture()
				 + SEP + t 
				 + SEP + pp->GetIcon() + "\n";

	buf.Replace((CString)"\r",(CString)""); // Cariage Return
	buf.Replace((CString)"\n",(CString)""); // Linefeeed

	*str =  *str + buf; 

	//Artikel finden	
	if (pp->GetItem() != 0) {
		CString r,z,e1,e2;
		// items zu dieser Seite finden
		CItem* it = pp->GetItem();
		while (it) { // items schreiben

			CUtil::HTMLConv(it->GetDescription(),r);
			
			// Zusatztext
			CUtil::HTMLConv(it->GetZText(),z);

			// Ergaenzung
			CUtil::HTMLConv(it->GetErgaenz1(),e1);
			CUtil::HTMLConv(it->GetErgaenz2(),e2);
			
			CString ss;
			ss.Format("%d",it->GetSteuersatz());

			buf = "item" + SEP + it->GetPageRef() + SEP + it->GetIdNr() + SEP
					   + r + SEP + it->GetPrice()
					   + SEP + it->GetPicture() + SEP + z + SEP + ss;
			buf += SEP + e1 + SEP + e2;

			buf.Replace((CString)"\r",(CString)""); // Cariage Return
			buf.Replace((CString)"\n",(CString)""); // Linefeeed

			// Deatil vorhanden
			if (it->GetTemplate().GetLength() > 3)	buf += SEP + "0\n";
			else buf += "\n";
			*str =  *str + buf; 
			it = it->GetNext();
		}	
	}
	// Seiten finden
	POSITION p = mypages.GetHeadPosition();
	while (p) { 
		CPage* pa = mypages.GetAt(p);
		if (pa->GetParent() == pp) {
			CString r,t;
			CUtil::HTMLConv(pa->GetTitel(),t);
			CUtil::HTMLConv(pa->GetDescription(),r);

			buf = "page" + SEP + pa->GetIdNr() + SEP + pa->GetPageRef() + SEP
				   + r + SEP + pa->GetTemplate()
				   + SEP + pa->GetPicture()
				   + SEP + t 
				 + SEP + pa->GetIcon()  +"\n";

			buf.Replace((CString)"\r",(CString)""); // Cariage Return
			buf.Replace((CString)"\n",(CString)""); // Linefeeed

			*str =  *str + buf; 
		}
		mypages.GetNext(p);
	}
}
// für Schnellansicht
void CIstoolDoc::WriteItem(CItem *it, CString *str)
{
	CString buf;

	CString r,d,z,e1,e2;
	CUtil::HTMLConv(it->GetDetailText(),d);
	CUtil::HTMLConv(it->GetDescription(),r);
	
	// Zusatztext
	CUtil::HTMLConv(it->GetZText(),z);

	// Ergaenzung
	CUtil::HTMLConv(it->GetErgaenz1(),e1);
	CUtil::HTMLConv(it->GetErgaenz2(),e2);
	
	CString ss;
	ss.Format("%d",it->GetSteuersatz());

	buf = "item" + SEP + it->GetPageRef() + SEP + it->GetIdNr() + SEP
			   + r + SEP + it->GetPrice()
			   + SEP + it->GetPicture() + SEP + z + SEP + ss;
	buf += SEP + e1 + SEP + e2;

	buf += SEP + d + SEP + it->GetListbox1() + SEP + it->GetListbox2() 
		  + SEP + it->GetTemplate() + SEP + it->GetDetailPicture();

	buf.Replace((CString)"\r",(CString)""); // Cariage Return
	buf.Replace((CString)"\n",(CString)""); // Linefeeed

	buf += "\n";
	*str = *str + buf;
	
	//Variantenartikel
	CSubItem *si = it->GetSubItem();
	while (si) { 
		CString r;
		buf = "sitm" + SEP + si->GetIdNr() + SEP + si->GetItemRef() + SEP + si->GetPrice() + SEP + si->GetDescription() + "\n";

		buf.Replace((CString)"\r",(CString)""); // Cariage Return
		buf.Replace((CString)"\n",(CString)""); // Linefeeed
		
		*str =  *str + buf; 
		si = si->GetNext();
	}
}

void CIstoolDoc::OnProjDarst()
{
	CPageSheet propSheet(&m_shop);
	if (!(IDOK==propSheet.DoModal())) return;
	WriteCgi(m_shop.logotext);  //Aktualisieren
	SetModifiedFlag(TRUE);
}

void CIstoolDoc::OnUpdateProjDarst(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}


void CIstoolDoc::WriteCgi(CString logo_text,CString navi_template,CString  order_template,CString cart_template,
						  CString merchack, CString emailmerchant,
						  CString custack, CString emailmerreply,
						  CString csubject, CString msubject, 
						  CString search_template, CString notfound_template,
						  CString showwk_template,
						  CString search_text,
						  CString errmsg_templ,
						  CString okmsg_templ,
						  BOOL positionenzaehlen,
						  BOOL keinwarenkorb,
						  CString jsmvars,
						  BOOL liveview,
						  BOOL zwk_letzte_seite,
						  BOOL reloadsperre_deaktiv,
						  BOOL cdshop)
{	
	//links eintragen
	CString ldetail = m_shop.ConstructLink(CShop::M_DETAIL);
	CString linhalt = m_shop.ConstructLink(CShop::M_INHALT);
	CString lzurueck = m_shop.ConstructLink(CShop::M_ZURUECK);
	CString lbestellen = m_shop.ConstructLink(CShop::M_BESTELLEN);
	CString lsbestellen = m_shop.ConstructLink(CShop::M_SBESTELLEN);
	CString lwarenkorb = m_shop.ConstructLink(CShop::M_WARENKORB);
	CString lshowwkorb = m_shop.ConstructLink(CShop::M_SHOWWK);
	CString delwk =  m_shop.ConstructLink(CShop::M_DELWK);
	CString lwk_form =  m_shop.ConstructLink(CShop::M_WK_FORM);


	CString favhinzu =  m_shop.ConstructLink(CShop::M_FAVHINZU);
	CString favloesch =  m_shop.ConstructLink(CShop::M_FAVLOESCH);
	CString delart =  m_shop.ConstructLink(CShop::M_DELART);

	// Zuruecklink für Warenkorb
	CString lzurueck2 = m_shop.GetLinkZurueck2();

	CString lsuchen;
	lsuchen.LoadString(IDS_HSUCHEN); //Suchformular
	CUtil::ReplaceFirst(lsuchen,"iboshop.cgi",CC_iboshop);

	CString xlsuchen;
	xlsuchen.LoadString(IDS_XHSUCHEN); // XSuchen
	CUtil::ReplaceFirst(xlsuchen,"iboshop.cgi",CC_iboshop);

	CString llogin;
	llogin.LoadString(IDS_LLOGIN); //Login
	CUtil::ReplaceFirst(llogin,"iboshop.cgi",CC_iboshop);

	CString xlogin;
	xlogin.LoadString(IDS_XLOGIN); //XLogin
	CUtil::ReplaceFirst(xlogin,"iboshop.cgi",CC_iboshop);

	CString xfavaufr;
	xfavaufr.LoadString(IDS_XFAVAUFR); //Link fuer Favoriten aufrufen
	CUtil::ReplaceFirst(xfavaufr,"iboshop.cgi",CC_iboshop);

	CString xxpath;
	xxpath.LoadString(IDS_XXPATH); //Link fuer Favoriten aufrufen
	CUtil::ReplaceFirst(xxpath,"iboshop.cgi",CC_iboshop);
	
	BOOL is_ol2 = FALSE;
	is_ol2 = CUtil::LicenseGetOL2(m_shop.WebServer,m_shop.LicenseKey);

	try
	{
		// Captcha-Datei kopieren
		CopyFile(((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\captcha.bin", m_shop.m_Catalog + "\\captcha.bin", FALSE);
		m_shop.m_fileCaptcha.SetFilename("captcha.bin");

#define MAX_INFILES 14
#define ESD_FILE 7
#define MYTEXTS 13

		CString input[MAX_INFILES];
		input[0] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/iboshop.cgx";
		input[1] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibocart.px";
		input[2] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibodata.px";
		input[3] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibouser.px";
		input[4] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibossp.px";
		input[5] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibosb.px";
		input[6] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibopay.px";
		input[7] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Iboesd.px"; //Achtung Feste Position
		input[8] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibosicom.px";
		input[9] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibolib.px";
		input[10] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibostatic.px";
		//Javascriptdatei erstellt, aus iboshop.cgi ausgelagert
		input[11] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/" + CC_jsfunct;
		input[12] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/Ibolang.px";
		input[13] = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "/mytexts.pm"; //Achtung Feste Position
		
		CString output[MAX_INFILES];
		output[0] = m_shop.m_Catalog + "/" + CC_iboshop;
		output[1] = m_shop.m_Catalog + "/" + CC_ibocart;
		output[2] = m_shop.m_Catalog + "/" + CC_ibodata;
		output[3] = m_shop.m_Catalog + "/" + CC_ibouser;
		output[4] = m_shop.m_Catalog + "/" + CC_ibossp;
		output[5] = m_shop.m_Catalog + "/" + CC_ibosb;
		output[6] = m_shop.m_Catalog + "/" + CC_ibopay;
		output[7] = m_shop.m_Catalog + "/" + CC_iboesd;
		output[8] = m_shop.m_Catalog + "/" + CC_ibosicom;
		output[9] = m_shop.m_Catalog + "/" + CC_ibolib;
		output[10] = m_shop.m_Catalog + "/" + CC_ibostatic;
		//Javascriptdatei erstellt, aus iboshop.cgi ausgelagert
		output[11] = m_shop.m_Catalog + "/" + CC_jsfunct;
		output[12] = m_shop.m_Catalog + "/" +  CC_ibolang;
		output[13] = m_shop.m_Catalog + "/" +  CC_mytexts;


//Strings für benutzerdefinierte Felder bilden Item und SubItem
		CString pre = CUtil::GetTablePrefix(this) + "ITEM." ;
		CString s_pre = CUtil::GetTablePrefix(this) + "SITM." ;

		BOOL firstvariant = TRUE;
		BOOL firstitem = TRUE;

		CString extitemname, extitemname_sql;
		CString extsitemname, extsitemname_sql;

		POSITION b = CItem::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = CItem::extra_attrib_name.GetAt(b);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (firstitem) {
					extitemname = "'" + an->name + "'";
					firstitem = FALSE;
				} else extitemname += ",'" + an->name + "'";
				extitemname_sql += ", " + pre + an->name;
				
				if (an->use_in_subitems) { // Feld auch für Variante
					if (firstvariant) {
						extsitemname = "'" + an->name + "'";
						firstvariant = FALSE;
					}
					else  extsitemname += ",'" + an->name + "'";
					extsitemname_sql += ", " + s_pre + an->name;
				}
			}
			CItem::extra_attrib_name.GetNext(b);
		}

		if (!firstitem) { // kein benutzerdef. Feld
			extitemname += ",";
		}
		extitemname += "'xcreated','xmodified'";
		extitemname_sql += ", " + pre + "XCREATED, " + pre + "XMODIFIED" ;

		if (!firstvariant) { // kein benutzerdef. Feld
			extsitemname += ",";
		}
		extsitemname += "'xcreated','xmodified'";
		extsitemname_sql += ", " + s_pre + "XCREATED, " + s_pre + "XMODIFIED" ;


//Strings für benutzerdefinierte Felder bilden ItemOL und SubItemOL
		pre = CUtil::GetTablePrefix(this) + "ITEMOL." ;
		s_pre = CUtil::GetTablePrefix(this) + "SITMOL." ;

		firstvariant = TRUE;
		firstitem = TRUE;

		CString extitemolname, extitemolname_sql;
		CString extsitemolname, extsitemolname_sql;


		b = CItem::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = CItem::extra_attrib_name.GetAt(b);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (firstitem) {
					extitemolname = "'" + an->name + "'";
					firstitem = FALSE;
				} else extitemolname += ",'" + an->name + "'";
				extitemolname_sql += ", " + pre + an->name;
				
				if (an->use_in_subitems) { // Feld auch für Variante
					if (firstvariant) {
						extsitemolname = "'" + an->name + "'";
						firstvariant = FALSE;
					}
					else  extsitemolname += ",'" + an->name + "'";
					extsitemolname_sql += ", " + s_pre + an->name;
				}
			}
			CItem::extra_attrib_name.GetNext(b);
		}

		if (!firstitem) { // kein benutzerdef. Feld
			extitemname += ",";
		}
		extitemolname += "'xcreated','xmodified'";
		extitemolname_sql += ", " + pre + "XCREATED, " + pre + "XMODIFIED" ;

		if (!firstvariant) { // kein benutzerdef. Feld
			extsitemname += ",";
		}
		extsitemolname += "'xcreated','xmodified'";
		extsitemolname_sql += ", " + s_pre + "XCREATED, " + s_pre + "XMODIFIED" ;


		
		//Strings für benutzerdefinierte Felder bilden ItemEx
		pre = CUtil::GetTablePrefix(this) + "ISCAT." ;
		CString extitemexname, extitemexname_sql;


		BOOL firstitemex = TRUE;

		b = CItemEx::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(b);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (firstitemex) {
					extitemexname = "'" + an->name + "'";
					firstitemex = FALSE;
				} else 	extitemexname += ",'" + an->name + "'";
				extitemexname_sql += ", " + pre + an->name;
			}
			CItemEx::extra_attrib_name.GetNext(b);
		}

		//Strings für benutzerdefinierte Felder bilden ItemEx
		pre = CUtil::GetTablePrefix(this) + "ISCATOL." ;
		CString extitemexolname, extitemexolname_sql;
		CString fillup;

		if (!CUtil::LicenseGetOL2x(m_shop.WebServer,m_shop.LicenseKey)) {
			fillup =" '' AS "; // Wenn ISCATOL nicht vorhanden 
		} else {
			fillup =" $t_iscatol." ; //  ISCATOL ist vorhanden 
		}
		firstitemex = TRUE;

		b = CItemEx::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(b);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (firstitemex) {
					extitemexolname = "'" + an->name + "'";
					firstitemex = FALSE;
				} else 	extitemexolname += ",'" + an->name + "'";
				extitemexolname_sql += "," + fillup +  an->name;
			}
			CItemEx::extra_attrib_name.GetNext(b);
		}


//Strings für benutzerdefinierte Felder bilden User
		pre = CUtil::GetTablePrefix(this) + "USR." ;
		CString extusername, extusername_sql;

		BOOL firstuserex = TRUE;
		b = CUserData::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = CUserData::extra_attrib_name.GetAt(b);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (firstuserex) {
					extusername = "'" + an->name + "'";
					firstuserex = FALSE;
				} else 	extusername += ",'" + an->name + "'";
				extusername_sql += ", " + pre + an->name;
			}
			CUserData::extra_attrib_name.GetNext(b);
		}

//Strings für benutzerdefinierte Felder bilden ORDERS
		pre = CUtil::GetTablePrefix(this) + "ORDERS." ;
		CString extordername, extordername_sql;

		BOOL firstorderex = TRUE;
		b = COrderItem::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(b);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (firstorderex) {
					extordername = "'" + an->name + "'";
					firstorderex = FALSE;
				} else 	extordername += ",'" + an->name + "'";
//				extordername_sql += ", " + pre + an->name;
				extordername_sql += ", " + an->name;
			}
			COrderItem::extra_attrib_name.GetNext(b);
		}

//Strings für benutzerdefinierte Felder bilden ORDERS
//		pre = CUtil::GetTablePrefix(this) + "OITEMS." ;
		CString extorderposname, extorderposname_sql;

		BOOL firstorderposex = TRUE;
		b = COrderList::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = COrderList::extra_attrib_name.GetAt(b);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (firstorderposex) {
					extorderposname = "'" + an->name + "'";
					firstorderposex = FALSE;
				} else 	extorderposname += ",'" + an->name + "'";
//				extorderposname_sql += ", " + pre + an->name;
				extorderposname_sql += ", " +  an->name;
			}
			COrderList::extra_attrib_name.GetNext(b);
		}

//Strings für benutzerdefinierte Felder bilden Händler
		pre = CUtil::GetTablePrefix(this) + "MERCH." ;
		CString extmerchname, extmerchname_sql;

		BOOL firstmerchex = TRUE;
		b = CHaendlerData::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(b);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (firstmerchex) {
					extmerchname = "'" + an->name + "'";
					firstmerchex = FALSE;
				} else 	extmerchname += ",'" + an->name + "'";
				extmerchname_sql += ", " + pre + an->name;
			}
			CHaendlerData::extra_attrib_name.GetNext(b);
		}

//Strings für benutzerdefinierte Felder bilden Page und PageEx
		pre = CUtil::GetTablePrefix(this) + "PAGE." ;
		CString preex = CUtil::GetTablePrefix(this) + "PSCAT.";
		CString extpagename, extpagename_sql, extpageexname_sql;


		BOOL firstpageex = TRUE;
		b = CPage::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = CPage::extra_attrib_name.GetAt(b);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (firstpageex) {
					extpagename = "'" + an->name + "'";
					firstpageex = FALSE;
				} else 	extpagename += ",'" + an->name + "'";
				extpagename_sql += ", " + pre + an->name;
				extpageexname_sql += ", " + preex + an->name;
			}
			CPage::extra_attrib_name.GetNext(b);
		}
//Strings für benutzerdefinierte Felder bilden Pageol und PageExol
		
		CString extpagenameol_sql, extpageexnameol_sql;
		{
			pre = CUtil::GetTablePrefix(this) + "PAGEOL." ;
			CString preex = CUtil::GetTablePrefix(this) + "PSCATOL.";

			BOOL firstpageex = TRUE;
			b = CPage::extra_attrib_name.GetHeadPosition();
			while (b) {
				CCatAttribName *an = CPage::extra_attrib_name.GetAt(b);
				if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
					extpagenameol_sql += ", " + pre + an->name;
					extpageexnameol_sql += ", " + preex + an->name;
				}
				CPage::extra_attrib_name.GetNext(b);
			}
		}
		// Dient als Vorgabewert
		CString sSUEW_USER_ID = Cpilotini::GetProjectProfileString("sofortueberweisung","user_id");
		CString sSUEW_PROJ_ID  = Cpilotini::GetProjectProfileString("sofortueberweisung","project_id");
		CString sSUEW_PASSWORD = Cpilotini::GetProjectProfileString("sofortueberweisung","password");
		CString sSUEW_HASH     = Cpilotini::GetProjectProfileString("sofortueberweisung","hash");
		CString sSUEW_SHA1; 
		if (sSUEW_HASH == "MD5") {
			sSUEW_SHA1 = "0";
		} else {       // SHA1
			sSUEW_SHA1 = "1";
		}
		CString sSUEW_REASONTYPE = Cpilotini::GetProjectProfileString("sofortueberweisung","reasontype");


// Datenstruktur für exterene Zahlungssysteme
/*   v ZahlungsID
$ZS{"3"} = ['businness', 'description','ReturnPage','CancelReturnPage','Currency'] # Paypal
$ZS{"7"} = ['user_id', 'project_id','password','hashverfahren',benachrichtignuspassword,''] # Sofortüberweisung
*/
		CString zahlungssystemtext;
		POSITION pos = myaufschlaglist.GetHeadPosition();
		while (pos) { 
			CAufschlag * a = myaufschlaglist.GetAt(pos);
			
			if (a->zscode == PAYPALMUTIACCOUNT) {
				CString ln;
				ln.Format("$ZS{%d} = ['%s','%s','%s','%s','%s','%s'];\n",
				a->AufschlagId,a->zahlungsparameter[0],a->zahlungsparameter[1],a->zahlungsparameter[2],
				a->zahlungsparameter[3],a->zahlungsparameter[4], "");
				zahlungssystemtext += ln;
			}

			if (a->zscode == ZS_SOFORTUEBW) {
		    	CString ln;
				CString hash;
				
				// falls noch keine Zahlungsparameter angelegt sind
				while (a->zahlungsparameter.GetSize() < 10) {
					a->zahlungsparameter.Add("");
				}

				if (a->zahlungsparameter[0].IsEmpty()) {
					a->zahlungsparameter[0] = sSUEW_USER_ID;
				}
				
				if (a->zahlungsparameter[1].IsEmpty()) {
					a->zahlungsparameter[1] = sSUEW_PROJ_ID;
				}

				if (a->zahlungsparameter[2].IsEmpty()) {
					a->zahlungsparameter[2] = sSUEW_PASSWORD;
				}

				if (a->zahlungsparameter[3].IsEmpty()) {
					a->zahlungsparameter[3] = sSUEW_HASH;
				}

				if (a->zahlungsparameter[3] == "MD5") {
			    	hash = "0";
			    } else {       // SHA1
					hash = "1";
			    }

				if (a->zahlungsparameter[4].IsEmpty()) {
					a->zahlungsparameter[4] = sSUEW_PASSWORD;  //Benachrichtigungspassword
				}

				CString para2 = a->zahlungsparameter[2];
				para2.Replace("\\","\\\\");
				para2.Replace("'","\'");


				CString para4 = a->zahlungsparameter[4];
				para4.Replace("\\","\\\\");
				para4.Replace("'","\\'");

				ln.Format("$ZS{%d} = ['%s','%s','%s','%s','%s','%s'];\n",
				a->AufschlagId,a->zahlungsparameter[0],a->zahlungsparameter[1],para2,hash,para4,"");
				zahlungssystemtext += ln;
			}


			myaufschlaglist.GetNext(pos);
		}

//Ersetzung für Lieferzonen ermitteln
/* Anzeigetext, Versandk, Zahlungk, VKfrei
#Anzeigetext, Versandk,[klasse-zuschlag:klasse-zuschlag:...],Zahlungskosten,Versandkostenfrei,Steuer, Alt.Bezeichnung
#$LZ{"0"} = ["DEUTSCHLAND",0-200:400-700,0.0,1,Inland,DE];
#$LZ{"2"} = ["EU",0-800:400-1700,0.0,0,UStID,EU];
#$LZ{"4"} = ["SCHWEIZ",0-800:400-1700,0.0,0,steuerfrei,CH];
@lzorder = (0,2,4);
$PZ{"1"} = [0,2,4]; # Nachnahme
$PZ{"2"} = [0,4]; # Kreditkarte
*/
		
		CString lzorder = "@lzorder = (";
		CString lieferzonentext;
		pos = myzonenlist.GetHeadPosition();
		int i = 1;
		while (pos) { 
			CLieferzone *l = myzonenlist.GetAt(pos);
			CString ln;

//			CString o = l->zuschlag.Format(); // COleCurrency 
//			CUtil::ReplaceFirst(o,(CString)",",(CString)".");

			CString o;
			for (int k=0; k < l->m_klassen.GetCount(); ++k) {
				CString pair;
				pair.Format("%d-%d",l->m_klassen[k],l->m_zuschlaege[k]); 
				o += pair + ":";
			}
			o = o.Left(o.GetLength() -1); // letzen ":" entfernen

			CString p = l->zkzuschlag.Format(); // COleCurrency 
			CUtil::ReplaceFirst(p,(CString)",",(CString)".");

			CString vkfrei;
			// für gekenntzeichnete Artikel Versandkostenfrei
			if (l->enable_free_shipping)
				 vkfrei = "1";  
			else			
				 vkfrei = "0";  

			CString nichtvkfrei;
			// keine Versandkostenfreiheit für diese Zone
			if (l->disable_free_shipping)
				 nichtvkfrei = "1";  
			else			
				 nichtvkfrei = "0";  

			CString steuer; 
			CString alt_bezeichnung; //Alternative Bezeichnung der Zone
			alt_bezeichnung = l->bezeichnung;

			int i =l->bezeichnung.Find(":",0);
			if (i > 1) { //Steuereigenschaft vorhanden
				steuer = alt_bezeichnung.Left(i);
				alt_bezeichnung.Replace(steuer + ":","");
			}
			if (steuer.GetLength() == 0) {
				steuer="0";
			}
			if (steuer == LZ_INLAND) {
					steuer="1";
			}  
			if (steuer == LZ_STEUERFREI) {
					steuer="2";
			}  
			if (steuer == LZ_USTID) {
					steuer="3";
			}

			ln.Format("$LZ{%d} = [\"%s\",\"%s\",%s,%s,%s,\"%s\",\"%s\"];\n",l->ZonenId,l->anzeige,o,p,vkfrei,
			nichtvkfrei,steuer,alt_bezeichnung);
			lieferzonentext += ln;
			ln.Format("%d,",l->ZonenId);
			lzorder += ln;
			++i;
			myzonenlist.GetNext(pos);
		}
		// letztes Komma wegnehmen falls mindestens ein Eintrag erfolgt ist
		if (i > 1)	lzorder = lzorder.Left(lzorder.GetLength() - 1);

		lzorder += ");\n";

		lieferzonentext += lzorder;

		CString waehrungen = "";
		{ 
			CString hauptwaehrung;
			CString altwaehrung;

			POSITION pos = m_shop.m_waehrungen.GetHeadPosition();
			while (pos) {
				CWaehrung* pw = m_shop.m_waehrungen.GetAt(pos);
				CString line;
				CString fak; 
				// Gültigen double Wert für PERL erzeugen
				fak.Format("%f", pw->faktor); fak.Replace(",",".");
				hauptwaehrung   = m_shop.HauptWaehrung;
				altwaehrung		= pw->aname;
				if (altwaehrung == "(keine)") { altwaehrung = ""; fak = "1.0"; }
				// Format (Haupt): $currency[0]=['EUR','','h,h H',1.0];
				// Format (Alt): $currency[1]=['EUR','USD','h,h H',1.2];
				CString formatstr;
				if (pw->formatid == 1) formatstr = pw->freiformat;
				else formatstr = pw->format;

				formatstr.Replace("'", "\\'");

				line.Format("$currency[%d]=['%s','%s','%s',%s];\n", 
					pw->id, hauptwaehrung, altwaehrung, formatstr, fak);
								
				waehrungen += line;
				
				m_shop.m_waehrungen.GetNext(pos);
			}
		}

		// Zuordnung Zahlungskosten Lieferzonen ermitteln
		pos = myaufschlaglist.GetHeadPosition();
		while (pos) { 
			CAufschlag * a = myaufschlaglist.GetAt(pos);
			CString ln;
			int count =  a->lieferzonen.GetSize();
			if (count) {
				ln.Format("$PZ{%d} = [%d",a->AufschlagId,a->lieferzonen[0]);

				for (int i =1; i < count; ++i) {
					CString tmp;
					tmp.Format(",%d",a->lieferzonen[i]);
					ln += tmp;
				}
				ln += "];\n";
				lieferzonentext += ln;
			}
			myaufschlaglist.GetNext(pos);
		}
//		AfxMessageBox(lieferzonentext);


		// Ersetzung für Content String für ESD
		CString contentstr;
		CString ext;
		CString test;
		int extc = 1;
		do {
			ext.Format("ext%d",extc);
			test  = Cpilotini::GetProjectProfileString("content-type",ext);
			if (test.GetLength()) {
				contentstr += "push(@mime,\"" + test + "\");\n" ;
			}
			++extc;
		} while (test.GetLength());

		// Bestimmung des Suchstrings
		CString orderstr = " ";
		BOOL	orderAsc = m_shop.m_bSortAscending;
		CString orderCol = m_shop.m_strSortName;
		if (!orderCol.IsEmpty()) {
			orderCol = CItem::GetDBColnameByName(orderCol); 
			if (!orderCol.IsEmpty()) {
				CString db = "";
				if (m_shop.m_destin && !liveview)  //Internet
					db = m_shop.db_vend_name[m_shop.db_vend];
				else
					db = m_shop.db_vend_name[m_shop.db_loc_vend];
				
				if ((orderCol == CN_PREIS) && (db == "MySQL")) { // Sonderbehandlung
					// ORDER BY (ITEM.PRICE+0.0) ASC
					orderstr = " ORDER BY (" + CUtil::GetTablePrefix(this) + "ITEM."	
						+ orderCol + "+0.0)";
				} else {
					// ORDER BY ITEM.XXX ASC
					orderstr = " ORDER BY " + CUtil::GetTablePrefix(this) + "ITEM."	
						+ orderCol;
				}
				
				if (orderAsc) orderstr += " ASC";
				else orderstr += " DESC";
			}
		
		}

		//******************** Strings für OL2
		CString OL2_TABLEDEFS, OL2_QUERIES, OL2_USERQUERY, OL2_PAGEUNIONa, OL2_PAGEUNIONb;
		CString OL2_ITEMUNION1, OL2_ITEMUNION2a, OL2_ITEMUNION2b, OL2_SITEMUNION1, OL2_SITEMUNION2;
		CString STD_OR_OL2_SEARCH1, STD_OR_OL2_SEARCH2, OL2_IS_ITEM_VALID, OL2_INDEXOFFSET;

		OL2_INDEXOFFSET = "0";

		if (CUtil::LicenseGetOL2(m_shop.WebServer,m_shop.LicenseKey)) {
			CString pre = CUtil::GetTablePrefix(this);
			OL2_TABLEDEFS  = "$t_itemol = \"" + pre + "ITEMOL\";\n";
			OL2_TABLEDEFS += "$t_pageol = \"" + pre + "PAGEOL\";\n";
			OL2_TABLEDEFS += "$t_sitmol = \"" + pre + "SITMOL\";\n";
			OL2_TABLEDEFS += "$t_iscatol  = \"" + pre + "ISCATOL\";\n";
			OL2_TABLEDEFS += "$t_pscatol  = \"" + pre + "PSCATOL\";\n";

			if (CUtil::LicenseGetOL2x(m_shop.WebServer,m_shop.LicenseKey)) {
			// OLx mit OL Subkatalogen
				OL2_QUERIES = "$itemol_sqlstr = qq {SELECT $t_itemol.PGID,$t_itemol.ITEMID,$t_itemol.DESCR,$t_itemol.PRICE,$t_itemol.IMG,$t_itemol.ZTEXT,$t_itemol.UST,$t_itemol.ERG1,$t_itemol.ERG2,$t_itemol.LIST1,$t_itemol.LIST2,\
$t_itemol.TEMPL,$t_itemol.DIMG,$t_itemol.DETAIL,$t_itemol.ERG3,$t_itemol.ERG4,$t_itemol.STAFM1,$t_itemol.STAFP1,$t_itemol.STAFM2,$t_itemol.STAFP2,$t_itemol.STAFM3,$t_itemol.STAFP3,$t_itemol.STAFM4,$t_itemol.STAFP4\n"
 		    + extitemolname_sql +
			", $t_iscatol.SCID, $t_iscatol.MODI, $t_iscatol.BESTNR, $t_iscatol.PRICE, $t_iscatol.STAFM1, $t_iscatol.STAFP1,\
 $t_iscatol.STAFM2, $t_iscatol.STAFP2, $t_iscatol.STAFM3,$t_iscatol.STAFP3,$t_iscatol.STAFM4, $t_iscatol.STAFP4\n"
			 + extitemexolname_sql + " };\n";
			} else {
			// OL nur aus ITEMOL
				OL2_QUERIES = "$itemol_sqlstr = qq {SELECT $t_itemol.PGID,$t_itemol.ITEMID,$t_itemol.DESCR,$t_itemol.PRICE,$t_itemol.IMG,$t_itemol.ZTEXT,$t_itemol.UST,$t_itemol.ERG1,$t_itemol.ERG2,$t_itemol.LIST1,$t_itemol.LIST2,\
$t_itemol.TEMPL,$t_itemol.DIMG,$t_itemol.DETAIL,$t_itemol.ERG3,$t_itemol.ERG4,$t_itemol.STAFM1,$t_itemol.STAFP1,$t_itemol.STAFM2,$t_itemol.STAFP2,$t_itemol.STAFM3,$t_itemol.STAFP3,$t_itemol.STAFM4,$t_itemol.STAFP4\n"
 		    + extitemolname_sql +
			",-1 AS SCID, 0 AS MODI, '4711' AS BESTNR, '0' AS PRICE_OL, '0' AS STAFM1_OL, '0' AS STAFP1_OL,\
 '0' AS STAFM2_OL, '0' AS STAFP2_OL, '0' AS STAFM3_OL, '0' AS STAFP3_OL, '0' AS STAFM4_OL, '0' AS STAFP4_OL\n"
			 + extitemexolname_sql + "};\n";
			}
			
			OL2_QUERIES += "$sitemol_sqlstr = qq {SELECT $t_sitmol.ITEMID,$t_sitmol.MITEMID,$t_sitmol.PRICE,$t_sitmol.DESCR\n"
			+ extsitemolname_sql + "};\n";


			OL2_USERQUERY ="$sqlstr = qq { SELECT  ANREDE,VORNAME,NAME,FIRMA,ORT,PLZ,STRASSE,EMAIL, \
 TEL,FAX,LKZ,LOGIN,PASSWORD,RABATT,HAENDLERID,SUBC,KUNDENNR,PFAKTOR,CTYPE " +  extusername_sql
			+ " FROM  $t_usr WHERE $whereclause }; \n";

			OL2_PAGEUNIONa = "$sqlstr= qq { (SELECT SID AS SID2, $t_page.PGID, PPGID, $t_page.DESCR, $t_page.TEMPL, IMG,\
$t_page.TITLE, ICON, $t_pscat.TEMPL, $t_pscat.TITLE, $t_pscat.DESCR, '' AS MERCHID " + extpagename_sql + extpageexname_sql + 
" FROM $t_page, $t_pscat	WHERE $t_page.PGID = $t_pscat.PGID AND  $t_pscat.SCID = $subcatid $insert) \
UNION (SELECT SID + 1000000 AS SID2 , $t_pageol.PGID, $t_pageol.PPGID, $t_pageol.DESCR, $t_pageol.TEMPL, IMG, $t_pageol.TITLE, ICON, \
$t_pscatol.TEMPL, $t_pscatol.TITLE , $t_pscatol.DESCR,  $t_pageol.MERCHID" + extpagenameol_sql +  extpageexnameol_sql +
"  FROM $t_pageol, $t_pscatol WHERE $t_pageol.PGID = $t_pscatol.PGID $insertol) ORDER BY SID2,PGID };";
			
			OL2_PAGEUNIONb = "shift(@token); ## SID entfernen\n";
			OL2_INDEXOFFSET = "1";

			OL2_ITEMUNION1 = "$sqlstr=\"( \" . $itemex_sqlstr . qq { ,SID FROM $t_iscat, $t_item \
WHERE $t_iscat.ITEMID = $t_item.ITEMID AND $t_iscat.PGID = $pgid \
AND $t_item.PGID=$pgid AND SCID = $subcatid  $zeitbereich };\n";

			CString olxcond;
			CString olxfrom;
			CString olxsubcat;
			if (CUtil::LicenseGetOL2x(m_shop.WebServer,m_shop.LicenseKey)) {
			// OLx mit OL Subkatalogen
				olxcond = " AND  ($t_iscatol.SCID = $subcatid) AND ($t_iscatol.ITEMID = $t_itemol.ITEMID)  AND ($t_iscatol.PGID = $pgid) ";
				olxfrom = " ,$t_iscatol ";
				olxsubcat = " $t_itemol.ITEMID = $t_iscatol.ITEMID AND ";
			}

			OL2_ITEMUNION1 += "$sqlstr .= qq{  ) UNION  ( $itemol_sqlstr , SID FROM $t_itemol" + olxfrom + " WHERE \
(($t_itemol.PGID = $pgid) AND ($t_itemol.MERCHID =  $h_id)) " + olxcond  + " ) ORDER BY SID};\n";


			OL2_ITEMUNION2a = "if ('!DBVEND!' eq 'MySQL') {$sqlstr .= \"  UNION ( \" . $itemol_sqlstr . qq { FROM $t_itemol" + olxfrom + " \
WHERE " + olxsubcat + "$t_itemol.ITEMID IN ($y_sql) AND XISLINK=0 \
) };}";

			OL2_ITEMUNION2b = "if ('!DBVEND!' eq 'MySQL') { $sqlstr .= qq{ ) UNION  ( \
$itemol_sqlstr FROM $t_itemol, $t_iscatol WHERE $t_itemol.ITEMID = $t_iscatol.ITEMID AND\
			ITEMID IN ($y_sql) AND ($t_itemol.MERCHID  = $h_id AND $t_sitscat.SCID = $subcatid) \
			ORDER BY $t_itemol.SID )};}";

			OL2_SITEMUNION1 +="$sqlstr = \"( \" . $sitem_sqlstr .  qq { ,$t_iscat.MODI,$t_sitscat.PRICE \
FROM $t_sitm, $t_iscat, $t_sitscat WHERE $t_sitm.MITEMID IN ($y_sql) \
AND $t_sitm.ITEMID  =  $t_sitscat.ITEMID AND $t_sitm.MITEMID = $t_iscat.ITEMID \
AND $t_sitscat.SCID = $subcatid AND $t_iscat.SCID = $subcatid  ORDER BY $t_sitm.SID )};";


			OL2_SITEMUNION1 += "$sqlstr .= \" UNION ( \" . $sitemol_sqlstr . qq {,0 AS MODI, '0' AS PRICE \
FROM $t_sitmol WHERE  $t_sitmol.MITEMID IN ($y_sql) AND  ($t_sitmol.MERCHID =  $h_id)  ORDER BY $t_sitmol.SID )};";		  

			OL2_SITEMUNION2 = "$sqlstr = \"( \" . $sitem_sqlstr .  qq { ,$t_iscat.MODI,$t_sitscat.PRICE,$t_sitscat.DESCR  FROM \
$t_sitm, $t_iscat, $t_sitscat WHERE $t_sitm.ITEMID IN ($itid) AND $t_sitm.ITEMID  =  $t_sitscat.ITEMID \
AND $t_sitm.MITEMID = $t_iscat.ITEMID AND $t_sitscat.SCID = $subcatid AND $t_iscat.SCID = $subcatid  ORDER BY $t_sitm.SID )}; \
$sqlstr .= \" UNION ( \" . $sitemol_sqlstr . qq {,0 AS DUMMYMODI, '0' AS DUMMYPRICE,'' AS DUMYMDESCR FROM $t_sitmol WHERE \
$t_sitmol.ITEMID IN ($itid) AND  ($t_sitmol.MERCHID =  $h_id)  ORDER BY $t_sitmol.SID )};";

			STD_OR_OL2_SEARCH1 ="$sqlstr= qq {SELECT $t_page.PGID, PPGID\n\
FROM $t_page, $t_pscat\n\
WHERE $t_page.PGID = $t_pscat.PGID AND  $t_pscat.SCID = $subcatid\n\
UNION\n\
SELECT $t_pageol.PGID, $t_pageol.PPGID\n\
FROM $t_pageol\n\
WHERE $t_pageol.MERCHID = $h_id};\n";



if (CUtil::LicenseGetOL2x(m_shop.WebServer,m_shop.LicenseKey)) {
	// OLx mit OL Subkatalogen
	STD_OR_OL2_SEARCH2 +=" $sortstr =~ s/$t_item\\.//gs; \
	my $user_cond = get_user_cond(1,\\@s);\
	$sqlstr .= $cond . $user_cond;\
	$cond =~ s/$t_item\\./$t_itemol./gs;\
	$cond =~ s/$t_iscat\\./$t_iscatol./gs;\
	$user_cond =~ s/$t_item\\./$t_itemol/gs;\
	$user_cond =~ s/$t_iscat\\./$t_iscatol./gs;";

	STD_OR_OL2_SEARCH2 += "$sqlstrol = $itemol_sqlstr . \" FROM $t_itemol,$t_iscatol WHERE ($t_itemol.MERCHID = $h_id) AND ($t_iscatol.SCID = $subcatid) AND \" . $cond . $user_cond;";
} else {
	// OL nur aus ITEMOL
	STD_OR_OL2_SEARCH2 +=" $sortstr =~ s/$t_item\\.//gs; \
	my $user_cond = get_user_cond(1,\\@s);\
	$sqlstr .= $cond . $user_cond;\
	$cond =~ s/$t_item\\./$t_itemol./gs;\
	$user_cond =~ s/$t_item\\./$t_itemol./gs;\
	$cond =~ s/$t_iscat\\.\\w+/''/gs;";

	STD_OR_OL2_SEARCH2 += "$sqlstrol = $itemol_sqlstr . \" FROM $t_itemol WHERE ($t_itemol.MERCHID = $h_id) AND \" . $cond . $user_cond;";
}

STD_OR_OL2_SEARCH2 += "\n$sqlstr = \"( $sqlstr ) UNION ( $sqlstrol ) $sortstr\";\n";


			OL2_IS_ITEM_VALID ="   $itemid = qdb($itemid); \n\
			$ilbs =\"\"; \n\
			if (length($lbscol)) { $ilbs = \",$t_itemol.$lbscol \"; } \n\
			my $sqlstr = qq{SELECT $t_itemol.ITEMID $ilbs FROM $t_itemol WHERE $t_itemol.ITEMID = '$itemid' \n\
							AND ($t_itemol.MERCHID =  $h_id) }; \n\
			$sth=$dbh->prepare($sqlstr); \n\
			if (!$sth->execute()) {plog \"E,exec_sql_390: SQLERR: $sqlstr -- \" . $sth->errstr . \"\n\";} \n\
			my @token = $sth->fetchrow_array(); \n\
			$$ritemcnt = $token[1] ; ## leerer Lagerbestand wird nicht ausgewertet \n\
			if (length($token[0]) && ($token[0] eq $itemid)) {return $token[0];} \n\
			my $ilbs =\"\"; \n\
			if (length($slbscol)) { $ilbs = \",$t_sitmol.$slbscol \"; } \n\
			$sqlstr = qq{SELECT $t_sitmol.ITEMID $ilbs FROM $t_sitmol WHERE ITEMID = '$itemid'}; \n\
			$sth=$dbh->prepare($sqlstr); \n\
			if (!$sth->execute()) {plog \"E,exec_sql_400: SQLERR: $sqlstr -- \" . $sth->errstr . \"\n\";} \n\
			my @token = $sth->fetchrow_array(); \n\
			$$ritemcnt = $token[1] ; ## leerer Lagerbestand wird nicht ausgewertet \n\
			if (length($token[0]) && ($token[0] eq $itemid)) {return $token[0];} ";


		} else {
			STD_OR_OL2_SEARCH1 ="$sqlstr= qq {SELECT $t_page.PGID, PPGID\n\
FROM $t_page, $t_pscat\n\
WHERE $t_page.PGID = $t_pscat.PGID AND  $t_pscat.SCID = $subcatid};\n";

			STD_OR_OL2_SEARCH2 ="if (!$crossmode && (length($sortstr) < 2)) { # bei crossmode gibt es schon eine Sortierung\n\
				$sqlstr .= $cond . get_user_cond(1,\\@s) . \" $sortstr\";\n\
				} else {$sqlstr .= $cond  . \" $sortstr\";}\n";
		}


		
//DWORD _START = GetTickCount();
		
		// Performance-Verbesserung: Einstellungen vor Schleife auslesen
		CString sPERL = Cpilotini::GetProjectProfileString("cgi","perl");
		CString sSENDMAIL = Cpilotini::GetProjectProfileString("cgi","sendmail");
		CString sCART = Cpilotini::GetProjectProfileString("cgi","cart");
		CString sLOGDIR = Cpilotini::GetProjectProfileString("cgi","logdir");
		CString sLIFEDAYS = Cpilotini::GetProjectProfileString("cgi","lifedays");
		CString sSESSIONTIMEOUT = Cpilotini::GetProjectProfileString("cgi","session-timeout");
		CString sUSERCOOKIEEXPIRES = Cpilotini::GetProjectProfileString("cgi","user_cookie_expires");
		CString sSESSIONEXTENSION = Cpilotini::GetProjectProfileString("cgi","session-time-extension");
		CString sADSOURCETIMEOUT = Cpilotini::GetProjectProfileString("cgi","adsource-timeout");
		CString sCARTDETAILPAGE = Cpilotini::GetProjectProfileString("cgi","cart-detail-page");
		CString sHTTPSPROXY = Cpilotini::GetProjectProfileString("cgi", "httpsproxy");
		CString sCHECKIP = Cpilotini::GetProjectProfileString("cgi", "check-ip");
		CString sCHECKIPEDN = Cpilotini::GetProjectProfileString("cgi", "check-ip-except-dnames");
		CString sCHECKSESSIONCOOKIE = Cpilotini::GetProjectProfileString("cgi", "check-session-cookie", "no");
		CString sMAENVELOPS = Cpilotini::GetProjectProfileString("cgi","merch-is-allways-envelop-sender");
		CString sMASENDER = Cpilotini::GetProjectProfileString("cgi","merch-is-allways-sender");

		CString sUSEMERCHDOMAINS = (CUtil::LicenseGetMultiDomain(m_shop.WebServer,m_shop.LicenseKey) ? "1" : "0" );
		if (sUSEMERCHDOMAINS != "1") sUSEMERCHDOMAINS = "0";
		
		CString sSSLPROXYOPTION = Cpilotini::GetProjectProfileString("cgi", "sslproxyoption");
		if (sSSLPROXYOPTION == "HTTP_X_FORWARDED_SERVER") {
			sSSLPROXYOPTION = "if (length($ENV{HTTP_X_FORWARDED_SERVER})) { $bSSLProxy = 1; }";
		}
		CString sITEMSPERPAGE_DEFAULT = Cpilotini::GetProjectProfileString("cgi","itemsperpage_default");
		CString sITEMSPERPAGE_SELECTABLE = Cpilotini::GetProjectProfileString("cgi","itemsperpage_selectable");
		CString sALLOW_HTTPS_EVERYWHERE = Cpilotini::GetProjectProfileString("cgi","allow-https-everywhere");

		CString sENABLE_JSFUNCT = Cpilotini::GetProjectProfileString("content","enable_jsfunct");

		CString sMERCHANTID = Cpilotini::GetProjectProfileString("paysafecard","merchantid");
		CString sCONFIG = Cpilotini::GetProjectProfileString("paysafecard","config");
		CString sSHOPID = Cpilotini::GetProjectProfileString("iclear","shopid");
		CString sACCOUNTID = Cpilotini::GetProjectProfileString("saferpay","accountid");
		CString sDESCRIPTION = Cpilotini::GetProjectProfileString("saferpay","description");
		CString sAUTOCLOSE = Cpilotini::GetProjectProfileString("saferpay","autoclose");
		// Wert -1 wird zu Leerstring und damit im Script nicht berücksichtigt
		if (atoi(sAUTOCLOSE) < 0) {sAUTOCLOSE ="";} 
		CString sSPSTYLING = Cpilotini::GetProjectProfileString("saferpay","styling");
		CString sSPCCNAME  = Cpilotini::GetProjectProfileString("saferpay","ccname");

		// easykonto
		CString sEKURL = Cpilotini::GetProjectProfileString("easykonto","url");
		CString sEKUSER = Cpilotini::GetProjectProfileString("easykonto","user");
		CString sEKPASS = Cpilotini::GetProjectProfileString("easykonto","pass");
		CString sEKCODE = "";

		// POSH-Service
		CString sPOSH_CODE = "";
		CString sPOSH_USER = Cpilotini::GetProjectProfileString("posh", "user");
		CString sPOSH_PASS = Cpilotini::GetProjectProfileString("posh", "pass");
		CString sPOSH_LOG_CARDNUMBER = Cpilotini::GetProjectProfileString("posh", "log_cardnumber");
		
		// Saferpayhi
		CString sSPHI1CODE = "", sSPHI2CODE = "";

		// aposto
		CString sAPOSTO_CODE_CARTFORM = "";
		CString sAPOSTO_CODE_INITPAYMENT = "";
		CString sAPOSTO_CODE_CHECKCALLBACK = "";
		CString sAPOSTO_IP = Cpilotini::GetProjectProfileString("aposto", "server_ip");
		CString sAPOSTO_HID = Cpilotini::GetProjectProfileString("aposto", "merchid");
		CString sAPOSTO_COMFORTCARD_URL = Cpilotini::GetProjectProfileString("aposto", "comfortcard_url");
		CString sAPOSTO_CREDITCARD_URL = Cpilotini::GetProjectProfileString("aposto", "creditcard_url");
		CString sAPOSTO_DEBIT_URL = Cpilotini::GetProjectProfileString("aposto", "debit_url");
		CString sAPOSTO_PASSWORD = Cpilotini::GetProjectProfileString("aposto", "password");
		CString sAPOSTO_PGID_ERROR = Cpilotini::GetProjectProfileString("aposto", "pgid_error");
		CString sAPOSTO_PGID_SUCCESS = Cpilotini::GetProjectProfileString("aposto", "pgid_success");
		CString sAPOSTO_INFOTEXT = Cpilotini::GetProjectProfileString("aposto", "infotext");
		
		//Telecash
		CString sTC_CODE_INITPAYMENT = "";
		CString sTC_MERCHANTID = Cpilotini::GetProjectProfileString("telecash", "merchantid");
		CString sTC_INFOTEXT   = Cpilotini::GetProjectProfileString("telecash", "infotext");
		CString sTC_URL		   = Cpilotini::GetProjectProfileString("telecash", "url");
		CString sTC_THANKYOUPAGE = Cpilotini::GetProjectProfileString("telecash", "thankyoupage");
		CString sTC_ERRORPAGE = Cpilotini::GetProjectProfileString("telecash", "errrorpage");
		CString sTC_DELIVERYTYPE = Cpilotini::GetProjectProfileString("telecash", "deliverytype");

		//Telecash v2 (neue Schnittstelle seit 06.10.2011)
		CString sTC2_CODE_INITPAYMENT = "";
		CString sTC2_CODE_CHECKCALLBACK = "";
		CString sTC2_MERCHANTID = Cpilotini::GetProjectProfileString("telecash2", "merchantid");
		CString sTC2_INFOTEXT   = Cpilotini::GetProjectProfileString("telecash2", "infotext");
		CString sTC2_URL		   = Cpilotini::GetProjectProfileString("telecash2", "url");
		CString sTC2_THANKYOUPAGE = Cpilotini::GetProjectProfileString("telecash2", "thankyoupage");
		CString sTC2_ERRORPAGE = Cpilotini::GetProjectProfileString("telecash2", "errorpage");
		CString sTC2_SHAREDSECRET = Cpilotini::GetProjectProfileString("telecash2", "sharedsecret");
		CString sTC2_CURRENCY = Cpilotini::GetProjectProfileString("telecash2", "currency");
		CString sTC2_TXNTYPE = Cpilotini::GetProjectProfileString("telecash2", "txntype");
		
		//Sofortuberweisung
		CString sSUEW_CODE_INITPAYMENT, sSUEW_CODE_CALLBACK;


		//paymorrow 
		CString sPAYMORROW_INITPAYMENT, sPAYMORROW_CALLBACK;

		// Zahlungsarten, deren Code in ext. Modulen hinterlegt ist
		CString sEXTERNALS_INITPAYMENT = "";
		CString sEXTERNALS_CALLBACK = "";
		CString sEXTERNALS_GET_CALLBACK = "";

		//Paypal Express
		CString sPAYPAL_EXPRESS_CHECKOUT = "";
		CString sPAYPAL_EXPRESS_PAYMENT = "";

		//PayPalCheckout
		CString sPAYPAL_CHECKOUT = "";


		CString sPAYM_MERCHANTID =  Cpilotini::GetProjectProfileString("paymorrow","merchantid");
		CString sPAYM_PASSWORD =  Cpilotini::GetProjectProfileString("paymorrow","password");
		CString sPAYM_SERVERURL =  Cpilotini::GetProjectProfileString("paymorrow","serverURL");
		CString sPAYM_PATH =  Cpilotini::GetProjectProfileString("paymorrow","path");
		CString sPAYM_PORT =  Cpilotini::GetProjectProfileString("paymorrow","port");
		CString sPAYM_STDCAT =  Cpilotini::GetProjectProfileString("paymorrow","stdcategory");
		CString sPAYM_VARCAT=  Cpilotini::GetProjectProfileString("paymorrow","varcategory");
		CString sPAYM_SHIPPING=  Cpilotini::GetProjectProfileString("paymorrow","shipping");
		CString sPAYM_SHIPPING_TIME=  Cpilotini::GetProjectProfileString("paymorrow","shipping_time");
		CString sPAYM_SUCCESSPAGE=  Cpilotini::GetProjectProfileString("paymorrow","successPage");
		CString sPAYM_ERRORPAGE=  Cpilotini::GetProjectProfileString("paymorrow","errorPage");
		CString sPAYM_PMCHANGEPAGE=  Cpilotini::GetProjectProfileString("paymorrow","PMChangePage");
		CString sPAYM_IFRAMEPAGE=  Cpilotini::GetProjectProfileString("paymorrow","IFramePage");



		CString sXHTMLTAGEND = m_shop.xhtmltagend;
		CString sFUZZYSERVER = Cpilotini::GetProjectProfileString("cgi","fuzzy-server");

		{ // Falls irgendwo der korrekt Zahlungscode eingetragen ist wird der nötige Quelltext dyn. ins Script geschrieben.
			BOOL bUseEasykonto = FALSE;
			BOOL bUseEasykonto2 = FALSE;
			BOOL bUsePosh = FALSE;
			BOOL bUseSaferpayHi = FALSE;
			BOOL bUseAposto = FALSE;
			BOOL bUseTeleCash = FALSE;
			BOOL bUseSofortueberw = FALSE;
			BOOL bUsePaymorrow = FALSE;
			BOOL bUsePaypalExpress = FALSE;
			BOOL bUsePaypalCheckout = FALSE;


			POSITION pos = myaufschlaglist.GetHeadPosition();
			while (pos) { 
				CAufschlag * a = myaufschlaglist.GetAt(pos);
				
				if (a->zscode == ZS_EASYKONTO) {
					bUseEasykonto = TRUE;
				}
				if (a->zscode == ZS_EASYKONTO2) {
					bUseEasykonto2 = TRUE;
				}
				if (a->zscode == ZS_POSH) {
					bUsePosh = TRUE;
				}
				if (a->zscode == ZS_SAFERPAY_HI) {
					bUseSaferpayHi = TRUE;
				}
				if (a->zscode == ZS_APOSTO) {
					bUseAposto = TRUE;
				}
				if (a->zscode == ZS_TELECASH_CC) {
					bUseTeleCash = TRUE;
				}
				if (a->zscode == ZS_TELECASH_DC) {
					bUseTeleCash = TRUE;
				}
				if (a->zscode == ZS_TELECASH_GP) {
					bUseTeleCash = TRUE;
				}
				if (a->zscode == ZS_SOFORTUEBW) {
					bUseSofortueberw = TRUE;
				}
				if (a->zscode == ZS_PAYMORROW) {
					bUsePaymorrow = TRUE;
				}
				if (a->zscode == ZS_PAYPAL_EXPRESS) {
					bUsePaypalExpress = TRUE;
				}

				if (a->zscode == ZS_PAYPALCHECKOUT) {
					bUsePaypalCheckout = TRUE;
				}

				// Zahlungsarten, deren Code in ext. Modulen hinterlegt ist
				// Den ersten Block benutzen für die Zahlungsarten, die mit einem POST antworten,
				// den zweiten für Zahlungsarten, die mit enem GET antworten.
				// Hintergrund: die Klammerung ist an den beiden Scriptstellen nicht einheitlich.
				if (a->zscode == ZS_CIC || a->zscode == ZS_KLARNA /* || a->zscode == NAECHSTE ZAHLART ... */) {

					/*
						// Zahlungsarten, deren Code in ext. Modulen hinterlegt ist
						CUtil::ReplaceFirst(l,"!EXTERNALS_INITPAYMENT!",sEXTERNALS_INITPAYMENT);
						CUtil::ReplaceFirst(l,"!EXTERNALS_CALLBACK!",sEXTERNALS_CALLBACK);
					*/
					CString initpayment = "";
					initpayment.Format("\
						if ((!($pgid =~/^ok%d/)) && ($zahlungssystem[$gzahlungsart_index] == %d)) { \n\
							if (defined(&ExternalPaymentModule_%d::initpayment)) { return ExternalPaymentModule_%d::initpayment(); }\n\
						}\n\
					", a->zscode, a->zscode, a->zscode, a->zscode);

					CString callback = "";
					callback.Format("\
						} elsif ($pgid =~/^ok%d/) {\n\
							if (defined(&ExternalPaymentModule_%d::checkcallback)) { ExternalPaymentModule_%d::checkcallback(); }\n\
					", a->zscode, a->zscode, a->zscode);


					sEXTERNALS_INITPAYMENT += initpayment;
					sEXTERNALS_CALLBACK += callback;

				} else if (a->zscode == ZS_MULTISAFEPAY || a->zscode == ZS_SAFERPAY_HI2 || a->zscode == ZS_PAYDIREKT || a->zscode == ZS_PAYPALPLUS /* || a->zscode == NAECHSTE ZAHLART ... */) {

					/*
						// Zahlungsarten, deren Code in ext. Modulen hinterlegt ist
						CUtil::ReplaceFirst(l,"!EXTERNALS_INITPAYMENT!",sEXTERNALS_INITPAYMENT);
						CUtil::ReplaceFirst(l,"!EXTERNALS_CALLBACK!",sEXTERNALS_CALLBACK);
					*/
					CString initpayment = "";
					initpayment.Format("\
	elsif ((!($pgid =~/^ok%d/)) && ($zahlungssystem[$gzahlungsart_index] == %d)) { \n\
	plog(\"initpayment defined:\" . defined(&ExternalPaymentModule_%d::initpayment) . \"\\n\");\n\
	if (defined(&ExternalPaymentModule_%d::initpayment)) { return ExternalPaymentModule_%d::initpayment(); }\n\
						}\n\
					", a->zscode, a->zscode, a->zscode, a->zscode, a->zscode);

					CString callback = "";
					callback.Format("\
	elsif ($pgid =~/^ok%d/) {\n\
	plog (\"checkcallback defined:\" . defined(&ExternalPaymentModule_%d::checkcallback) . \"\\n\");\n\
	if (defined(&ExternalPaymentModule_%d::checkcallback)) { ExternalPaymentModule_%d::checkcallback(); }\n\
	}\n", a->zscode, a->zscode, a->zscode, a->zscode);

					sEXTERNALS_INITPAYMENT += initpayment;
					sEXTERNALS_GET_CALLBACK += callback;

				}

				
				myaufschlaglist.GetNext(pos);
			}

			if (bUseEasykonto) {
				HRSRC hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_EASYKONTO_CODE), TEXT("MYRCDATA"));
				HANDLE hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sEKCODE = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sEKCODE.Replace("\r", "");
			}
			if (bUseEasykonto2) {
				sEKCODE  = "use lib 'epms';\n";
                sEKCODE += "require ExternalPaymentModule_658463;\n";
                sEKCODE += "eval {\n";
				sEKCODE += "	if (!$main::liveview) {\n";
                sEKCODE += "		my $pRes = ExternalPaymentModule_658463::check_account($FORM{$pf_BLZ}, $FORM{$pf_Konto});\n";
                sEKCODE += "		$bIsChecked = $pRes->{isChecked};\n";
                sEKCODE += "		$zerr = $pRes->{zerr} if ($pRes->{isChecked});\n";
				sEKCODE += "	}\n";
                sEKCODE += "};\n";
                sEKCODE += "if (length($@)) { my $str = $@; $str =~ s/\\r?\\n/ \\\\n /igm; main::plog(qq|D, $str\\n|); }\n";
				sEKCODE.Replace("\r", "");
			}
			if (bUsePosh) {
				HRSRC hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_POSH_CODE), TEXT("MYRCDATA"));
				HANDLE hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sPOSH_CODE = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sPOSH_CODE.Replace("\r", "");
			}
			if (bUseSaferpayHi) {
				HRSRC hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_SAFERPAYHI1), TEXT("MYRCDATA"));
				HANDLE hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sSPHI1CODE = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sSPHI1CODE.Replace("\r", "");
				hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_SAFERPAYHI2), TEXT("MYRCDATA"));
				hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sSPHI2CODE = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sSPHI2CODE.Replace("\r", "");
			}
			if (bUseAposto) {
				HRSRC hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_APOSTO_CODE_CARTFORM), TEXT("MYRCDATA"));
				HANDLE hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sAPOSTO_CODE_CARTFORM = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sAPOSTO_CODE_CARTFORM.Replace("\r", "");

				hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_APOSTO_CODE_INITPAYMENT), TEXT("MYRCDATA"));
				hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sAPOSTO_CODE_INITPAYMENT = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sAPOSTO_CODE_INITPAYMENT.Replace("\r", "");

				hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_APOSTO_CODE_CHECKCALLBACK), TEXT("MYRCDATA"));
				hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sAPOSTO_CODE_CHECKCALLBACK = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sAPOSTO_CODE_CHECKCALLBACK.Replace("\r", "");
			}
//			if (bUseTeleCash) {
			if (TRUE) {
				HRSRC hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_TC_CODE_INITPAYMENT), TEXT("MYRCDATA"));
				HANDLE hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sTC_CODE_INITPAYMENT = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sTC_CODE_INITPAYMENT.Replace("\r", "");
			}
			if (TRUE) { // Telecash v2
				HRSRC hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_TC2_CODE_INITPAYMENT), TEXT("MYRCDATA"));
				HANDLE hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sTC2_CODE_INITPAYMENT = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sTC2_CODE_INITPAYMENT.Replace("\r", "");

				hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_TC2_CODE_CHECKCALLBACK), TEXT("MYRCDATA"));
				hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sTC2_CODE_CHECKCALLBACK = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sTC2_CODE_CHECKCALLBACK.Replace("\r", "");
				
			}
			if (bUseSofortueberw) {
				HRSRC hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_SUEW_CODE_INITPAYMENT), TEXT("MYRCDATA"));
				HANDLE hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sSUEW_CODE_INITPAYMENT = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sSUEW_CODE_INITPAYMENT.Replace("\r", "");
				hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_SUEW_CODE_CALLBACK), TEXT("MYRCDATA"));
				hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sSUEW_CODE_CALLBACK = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sSUEW_CODE_CALLBACK.Replace("\r", "");
			}
			if (bUsePaymorrow) {
				HRSRC hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_PAYMORROW_INITPAYMENT), TEXT("MYRCDATA"));
				HANDLE hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sPAYMORROW_INITPAYMENT = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sPAYMORROW_INITPAYMENT.Replace("\r", "");
				hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_PAYMORROW_CALLBACK), TEXT("MYRCDATA"));
				hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sPAYMORROW_CALLBACK = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sPAYMORROW_CALLBACK.Replace("\r", "");
			}
			if (bUsePaypalExpress) {
				HRSRC hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_PAYPAL_EXPRESS_CHECKOUT), TEXT("MYRCDATA"));
				HANDLE hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
				sPAYPAL_EXPRESS_CHECKOUT =CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
				sPAYPAL_EXPRESS_CHECKOUT.Replace("\r", "");
				sPAYPAL_EXPRESS_PAYMENT = "if (!pex::do_pex_payment($zahlungssystem[$gzahlungsart_index])) {exit;}\n"; // Da Modul pex ist in sPAYPAL_EXPRESS_CHECKOUT definiert.
			}
			if (bUsePaypalCheckout) {
				sPAYPAL_CHECKOUT = "if (defined $FORM{'xforwardpage'}) {cart_get_formvars(\"st2\");} do_step3_work(); my $step2template = get_step2template(); check_order('','','','','',$step2template,0);";
			} else { // normaler Ablauf
				sPAYPAL_CHECKOUT = "cart_get_formvars(\"st2\"); my $step3template = get_step3template(); check_order('','','','','',$step3template,0);";
			}
		}


		// MD: Code zur Bestimmung des Händlers für eine bestimmte Domain feststellen und eintragen
		CString sMD_CODE_READHAENDLER = "";
		if (CUtil::LicenseGetMultiDomain(m_shop.WebServer, m_shop.LicenseKey)) {
			HRSRC hrInfo = FindResource(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_MD_CODE_READHAENDLER), TEXT("MYRCDATA"));
			HANDLE hr = LoadResource(AfxGetInstanceHandle(), hrInfo);
			sMD_CODE_READHAENDLER = CString((char*)hr, SizeofResource(AfxGetInstanceHandle(), hrInfo));
			sMD_CODE_READHAENDLER.Replace("\r", "");
		}

		CString sINSTID = Cpilotini::GetProjectProfileString("worldpay","instid");
		CString sWPDESCRIPTION = Cpilotini::GetProjectProfileString("worldpay","description");
		CString sWPMODE = Cpilotini::GetProjectProfileString("worldpay","mode");
		CString sWPPOSTURL = Cpilotini::GetProjectProfileString("worldpay","posturl");
		CString sPPCURRENCY = Cpilotini::GetProjectProfileString("paypal","currency");
		CString sPPRETURNPGNR = Cpilotini::GetProjectProfileString("paypal","return_pgnr");
		CString sPPCANCELRETURNPGNR = Cpilotini::GetProjectProfileString("paypal","cancel_return_pgnr");
		CString sPPDESCRIPTION = Cpilotini::GetProjectProfileString("paypal","description");
		CString sPPBUSINESS = Cpilotini::GetProjectProfileString("paypal","business");
		CString sPPSANDBOX = Cpilotini::GetProjectProfileString("paypal","sandbox");


		CString sPPE_VERSION = Cpilotini::GetProjectProfileString("paypal express","version");
		CString sPPE_USER = Cpilotini::GetProjectProfileString("paypal express","user");
		CString sPPE_PWD = Cpilotini::GetProjectProfileString("paypal express","pwd");
		CString sPPE_SIGNATURE = Cpilotini::GetProjectProfileString("paypal express","signature");
		CString sPPE_RETURN_PGID =	Cpilotini::GetProjectProfileString("paypal express","return_pgid");
		CString sPPE_CANCEL_PGID =	Cpilotini::GetProjectProfileString("paypal express","cancel_pgid");
		CString sPPE_SANDBOX =	Cpilotini::GetProjectProfileString("paypal express","sandbox");
		CString sPPE_CURRENCY =	Cpilotini::GetProjectProfileString("paypal express","currency");


		CString sVOUCHERPREFIX = Cpilotini::GetProjectProfileString("voucher","prefix");
		if (sVOUCHERPREFIX.GetLength() <= 1) AfxMessageBox("Achtung!\nDer Gutscheinprefix muss mindestens 2 Zeichen lang sein",MB_ICONEXCLAMATION);
		

		// überprüfen, ob ein Artikel mit Gutschein und Autocart dabei ist
		// wenn nicht soll Funktion read_voucher deaktiviert werden
		CString sNOAUTOCARTVOUCHER = "return;";
		POSITION ip = myitems.GetHeadPosition();
		while (ip) {
			CItem* it = myitems.GetAt(ip);
			if (it->IsVoucher()) {
				if (atoi(it->getStafm4())) { // m_is_autocart
					sNOAUTOCARTVOUCHER ="";
					break;
				}
			} 	
			myitems.GetNext(ip);
		}

		CString sLOGFLOCK = Cpilotini::GetProjectProfileString("cgi","logflock");
		CString sADMINIPSTART = Cpilotini::GetProjectProfileString("admin","ipstart");
		CString sADMINIPEND = Cpilotini::GetProjectProfileString("admin","ipend");
		CString sDBEXTERNALSERVER = Cpilotini::GetProjectProfileString("database","external-server");
		CString sDBMAXSEARCHITEMS = Cpilotini::GetProjectProfileString("database","max-search-items");
		CString sDBMAXPAGEITEMS = Cpilotini::GetProjectProfileString("database","max-page-items");
		CString sDBSHOPLOGMAXLEN = Cpilotini::GetProjectProfileString("database","max-shoplog-length", "250000");

		// Es wird ein Hash angelegt, der die Modul und Dateinamen der ajax-Metoden für
		// in Online- Modulen enthält
		// Ziel ist es das alle Module den gleichen Einsprungpunkt in ajax/ajax.html nutzen.
		// Der Name der Handlerfunktion muss dem Modulnamen entsprechen
		// Der Modulname und die Handlerfunktion wird in einer Datei mit dem Namen "module_ajax_method.ipl"
		// definiert.
		CString sMODULE_AJAX_METHODS = "%module_methods = (\n";
		POSITION efp = myextfiles.GetHeadPosition();
		while (efp) {
			CExtFileObj *efo = myextfiles.GetAt(efp);
			CString filename = efo->file.GetFilename();
			if (filename.Find("module_ajax_method.ipl") >= 0) {

				/*
					Die Datei module_ajax_method.ipl definiert Funktionen, welche automatisch über das Modul ajax eingebunden werden.
					Als erste Zeile muss der Modulname kommen.
					Zb: <!--spmacro:module(IBOFormBuilder_ajax)

					Danach können optional mehrere Zeilen kommen in denen zu exportierende Funktionen aufgeführt sind.
					Diese müssen wie folgt aufgebaut sein:
					# exported ajax func: funktion1
					# exported ajax func: funktion2
					...

					Vor und zwischen diesen Zeilen dürfen Leerzeilen, Kommentare und <!--spmacro:include(...)--> kommen.
					
					Sollten keine Exporte gefunden werden, so wird (wie früher) nur der Aufruf Modulname::Modulname exportiert.
				*/

				CStdioFile *module =	new CStdioFile(m_shop.m_Catalog + "\\" + filename,CFile::modeRead| CFile::typeText);
				CString line; // etwas Buffer
				CString modulename = "";
				{
					BOOL bFoundExports = FALSE;
					BOOL bReadExports = TRUE;
					while (bReadExports) {
						bReadExports = FALSE;
						if (module->ReadString(line)) {
							//AfxTrace("%s\n", line);
							CStringArray subname;
							//# exported ajax func: check_callbacks
							if (CRegex::Match(line, "^\\b*# exported ajax func: {[a-z0-9_]+}", 0, &subname)) {
								sMODULE_AJAX_METHODS += "'" + modulename + "::" + subname[0] + "'" + " => " + "'" + filename + "'" + ",\n";
								bReadExports = TRUE;
								bFoundExports = TRUE;
							} else if (CRegex::Match(line, "^\\b*#")) {
								// Kommentare
								bReadExports = TRUE;
							} else if (line == "") {
								// Leerzeilen
								bReadExports = TRUE;
							} else if (CRegex::Match(line, "^[\\b\\n]+$")) {
								// Leerzeilen
								bReadExports = TRUE;
							} else if (CRegex::Match(line, "^\\b*<\\!--spmacro:include")) {
								// Leerzeilen
								bReadExports = TRUE;
							} else if (CRegex::Match(line, "\\b*<\\!--spmacro:module\\({[a-zA-Z0-9_]*}\\)", 0, &subname)) {
								// Kommentare
								modulename = subname[0];
								bReadExports = TRUE;
							}
						}
					}

					if (modulename != "") {
						// Keine Exporte gefunden, also die alte Logik anwenden
						if (!bFoundExports) {
							// 'modulename::modulename' => 'filename',
							sMODULE_AJAX_METHODS += "'" + modulename + "::" + modulename + "'" + " => " + "'" + filename + "'" + ",\n";
						}
					} else {
						AfxMessageBox("ungültige Ajax Modulkennung in " + filename);
					}
				}
				module->Close();
				delete module;
			}
			myextfiles.GetNext(efp);
		}
		sMODULE_AJAX_METHODS += ");\n";


		CString sFREESHIPPINGCALC = Cpilotini::GetProjectProfileString("shipping","discount_calc");
		CString sCOOKIE_BASED_SESSION = Cpilotini::GetProjectProfileString("cgi","cookie_based_session");


		int sLICENSEKEY2 = CUtil::GetOldLicenseKey(m_shop.WebServer,m_shop.LicenseKey)/31917;
		int sLICENSEKEY = CUtil::GetOldLicenseKey(m_shop.WebServer,m_shop.LicenseKey);

		CString sUSTTEXT;		CUtil::HTMLConv(m_shop.m_UstText,sUSTTEXT);
		CString sRABATTEXT;		CUtil::HTMLConv(m_shop.m_RabattText,sRABATTEXT);
		CString sVERSANDTEXT;	CUtil::HTMLConv(m_shop.m_VersandKText,sVERSANDTEXT);
		CString sMINDERKTEXT;	CUtil::HTMLConv(m_shop.m_MinderKText,sMINDERKTEXT);


		CString sSTAFFPROZENT1,sSTAFFPROZENT2;

		if (m_shop.staffel_prozent == 1) {
			sSTAFFPROZENT1 = "(100 - ";
			sSTAFFPROZENT2 = ")/100 * $PIDS_PRICE{$itid}";
		}
		CString sSTAFFVARCOLA;
		if (m_shop.staffel_varianten_prozent == 1)
			sSTAFFVARCOLA = "0";
		else
			sSTAFFVARCOLA = "1";


		CString sDBCONNECTSTRING = "";
		int sDBTYPE = 0;
		if (m_shop.m_destin && !liveview)  { //Internet
			sDBCONNECTSTRING = m_shop.m_db_name;
			sDBTYPE = m_shop.db_vend;
		} else {
			sDBCONNECTSTRING = m_shop.m_loc_db_name;
			sDBTYPE = m_shop.db_loc_vend;
		}

		CString sDBCONNSTR = CUtil::GetConnectDB(sDBCONNECTSTRING,m_shop.m_destin);
		CString sDBCONNUSERID = CUtil::GetConnectUserId(sDBCONNECTSTRING,sDBTYPE);
		CString sDBCONNPASS = CUtil::GetConnectPwd(sDBCONNECTSTRING,sDBTYPE);

		CString sSSPURLINFO;
		if (CUtil::IsStaticBuilderRegistered()) {
			sSSPURLINFO = "our %h_sdirurl;\n";
			// XSTATICDIR alle Händler ausgeben (sofern angegeben)
			if (CUtil::IsStaticBuilderMDRegistered()) {
				POSITION pos = myhaendlerlist.GetHeadPosition();
				while (pos) {
					CHaendlerData* p = myhaendlerlist.GetAt(pos);

					CString hid = p->Gethid();
					CString staticdir = p->GetDatabyName("XSTATICDIR");
					CString staticurl = "";
					if (CRegex::Match(p->GetDatabyName("XDOMAIN"), "^https?://", FALSE)) {
						staticurl = p->GetDatabyName("XDOMAIN");
					} else {
						staticurl = "http://" + p->GetDatabyName("XDOMAIN");
					}

					if (staticdir != "") {
						sSSPURLINFO += "$h_sdirurl{"+hid+"} = '"+staticurl+ '/' + staticdir+"';\n";
					}

					myhaendlerlist.GetNext(pos);
				}
			} else { //nur ein Händler
				CString s;
				if (m_shop.CatalogOnServerAsym.GetLength() > 0) {
					 s =  m_shop.WebServer + "/" + m_shop.CatalogOnServer + "_s";
				} else {
					 s =  m_shop.WebServer + "/" + m_shop.m_pStaticBuilder->getFolder();
				}
				POSITION pos = myhaendlerlist.GetHeadPosition();
				CHaendlerData* p = myhaendlerlist.GetAt(pos);
				CString hid = p->Gethid();
				sSSPURLINFO += "$h_sdirurl{"+hid+"} = '" + s + "';\n";

			}
			sSSPURLINFO += "\n";
		}
		//AfxMessageBox(sSSPURLINFO);


		CString sSBMD1 = "";
		CString sSBMD2 = "";
		CString sIDSTANDARDHAENDLER = "0";
		CHaendlerData* pStandardHaendler = myhaendlerlist.FindStandardHaendler();
		if (pStandardHaendler) sIDSTANDARDHAENDLER = pStandardHaendler->Gethid();

		// Erweiterung für Static Builder MD
		if (CUtil::IsStaticBuilderMDRegistered()) {
			sSBMD1 += "\n";
			sSBMD1 += "%hstaticdirs;\n";

			// XSTATICDIR alle Händler ausgeben (sofern angegeben)
			POSITION pos = myhaendlerlist.GetHeadPosition();
			while (pos) {
				CHaendlerData* p = myhaendlerlist.GetAt(pos);

				CString hid = p->Gethid();
				CString staticdir = p->GetDatabyName("XSTATICDIR");
				if (staticdir != "") {
					sSBMD1 += "$hstaticdirs{"+hid+"} = '"+staticdir+"';\n";
				}

				myhaendlerlist.GetNext(pos);
			}
			
			sSBMD1 += "\n";

			// Einstellung für gewünschten Händler überhaupt vorhanden?
			sSBMD2 += "if ($ENV{QUERY_STRING} =~ /\\bhid=(ID\\d{7})\\b/) {\n";
			sSBMD2 += "  my $id = $1;\n";
			sSBMD2 += "  if ($id =~ /^ID(\\d+)$/) {\n";
			sSBMD2 += "    my $dir = $hstaticdirs{$1};\n";
			sSBMD2 += "    if (length($dir) && defined($main::h_XDOMAIN)) {\n";
			
			// Händler und Subkatalog setzen
			sSBMD2 += "      $main::h_id = $1;\n";
			sSBMD2 += "      $main::userid = '';\n";
			sSBMD2 += "      if ($ENV{QUERY_STRING} =~ /\\bsubcat=(\\d+)\\b/) {\n";
			sSBMD2 += "      	$main::gsubcat_selected = $1;\n";
			sSBMD2 += "      }\n";

			// Cart-Dateien löschen damit der Händler korrekt gesetzt wird.
			sSBMD2 += "      open(CART, \">$main::temp_cart_dir/$main::key\"); print CART ''; close(CART);\n";
			sSBMD2 += "      open(CART, \">$main::temp_cart_dir/4711471147\"); print CART ''; close(CART);\n";

			sSBMD2 += "      $main::key = 4711471147;\n";
			sSBMD2 += "		undef $main::cart_prod_count;\n";

			// Warenkorb neu bilden, dabei wird dann auch der korrekte Händler eingetragen.
			sSBMD2 += "      main::get_cart();\n";
			sSBMD2 += "      main::override_domain();\n";

			// Passende Domains / Pfade setzen
			sSBMD2 += "      $g_sdirurl = $main::h_XDOMAIN . '/' . $dir;\n"; 
			sSBMD2 += "		if ($g_sdirurl !~ /^http:\\/\\//i) { $g_sdirurl = 'http://' . $g_sdirurl; }\n";

			sSBMD2 += "		if (length($CatalogOnServerAsym)) {\n";
								// # Immer in selber Ebene wie das Katalogverzeichnis
            sSBMD2 += "          $g_sdir = $CatalogOnServerAsym . '/../' . $dir\n";
			sSBMD2 += "      } else {\n";
            sSBMD2 += "          $g_sdir = $cpre . $dir;\n";
			sSBMD2 += "      }\n";

			sSBMD2 += "    }\n";
			sSBMD2 += "  }\n";
			sSBMD2 += "}\n";
			sSBMD2 += "\n";

		}

		//Leere Seiten führen nicht zu einer Fehlermeldung
		CString sEMPTYNOERR = Cpilotini::GetProjectProfileString("cgi","emptynoerr");

		for(int n = 0; n < MAX_INFILES;++n) {
			BOOL compile = TRUE;
			if (n == ESD_FILE) {
				compile = CUtil::LicenseGetESD(m_shop.WebServer,m_shop.LicenseKey);
			}
			if (! compile) continue; //überspringen

			if (n == MYTEXTS) {
				//falls schon vorhanden, nicht überschreiben
				CStdioFile mytexts;
				if (mytexts.Open(output[n],CFile::modeRead | CFile::typeText)) {
					mytexts.Close();
					continue; //überspringen
				}
			}

			CStdioFile *fr = new CStdioFile();
			if (!fr->Open(input[n],CFile::modeRead | CFile::typeText)) {
				delete fr;
				AfxMessageBox("Zugriff auf Datei\n" + input[n] + "\nnicht möglich!");
				return;
			}
			CStdioFile *fw = new CStdioFile();
			if (!fw->Open(output[n],CFile::modeCreate | CFile::modeWrite | CFile::typeText)) {
				delete fw;
				// Auch den ersten File-Stream wieder schliessen!
				// Sonst folgen Zugriffsverletzungen beim nächsten Zugriff.
				fr->Close();
				delete fr;
				m_shop.myMsgBox("Zugriff auf Datei\n" + output[n] + "\nnicht möglich!",MB_OK|MB_ICONEXCLAMATION,3);
				//AfxMessageBox("Zugriff auf Datei\n" + output[n] + "\nnicht möglich!");
				return;
			}

			//relative Pfade auf Server

			CString HTTPCgi;
			CString cpre = "../";
			if (m_shop.m_destin && !liveview) { //Internet
				 if (!m_shop.CgiOnSrvAlias.IsEmpty()) 
					HTTPCgi = m_shop.CgiOnSrvAlias;
				 else { // kein Alias
	  			    HTTPCgi = m_shop.CgiOnServer;
					if (m_shop.CgiOnServer.IsEmpty()) {
						 AfxMessageBox("Geben Sie ein Internet CGI-Verzeichnis an !\n");
						 fr->Close();fw->Close();
						 delete fr; delete fw;
						 return;
					}
				 }
				if (m_shop.CatalogOnServerAsym.GetLength() > 0) {
					for(int i=0;i < HTTPCgi.GetLength();++i) {
							if (HTTPCgi[i] == '/') 
								cpre = cpre +"../";
					}
				} else {
					// immer auf den cgi-path beziehen
 					for(int i=0;i < m_shop.CgiOnServer.GetLength();++i) {
							if (m_shop.CgiOnServer[i] == '/') 
								cpre = cpre +"../";
					}
				 }
			} else  {	 //lokal
				if (!m_shop.LocCgiOnSrvAlias.IsEmpty()) {
					HTTPCgi = m_shop.LocCgiOnSrvAlias;
					for(int i=0;i < m_shop.LocCgiOnSrvAlias.GetLength();++i) {
						if (m_shop.LocCgiOnSrvAlias[i] == '/') 
							cpre = cpre +"../";
					}
				} else {  // kein Alias
					if (m_shop.LocCgiOnServer.IsEmpty()) {
						 AfxMessageBox("Geben Sie ein lokales CGI-Verzeichnis an !\n");
						 fr->Close();fw->Close();
						 delete fr; delete fw; 
						 return;
					}
					HTTPCgi = m_shop.LocCgiOnServer;
					for(int i=0;i < m_shop.LocCgiOnServer.GetLength();++i) {
						if (m_shop.LocCgiOnServer[i] == '/') 
							cpre = cpre +"../";
					}
				}
			}
			CString spre = "../";
			for(int i=0;i < m_shop.CatalogOnServer.GetLength();++i) {
				if (m_shop.CatalogOnServer[i] == '/') 
					spre = spre +"../";
			}
				
			CString port;
			int k = m_shop.LocWebServer.Find(":",10);
			if (k >= 10) {
				port = m_shop.LocWebServer.Right(m_shop.LocWebServer.GetLength() - k - 1);
			} else port = "";

			CString res;
			GetRessources(res);

			CString scatlang;
			GetSubcatLang(scatlang);

			CString ignorebrowserstr;
			CString ignorehostsstr;
			if (!mystats.IsEmpty()) {		
				CStatObj *p = mystats.GetHead();
				ignorebrowserstr = p->mysitems.ignorebrowser;
				ignorehostsstr = p->mysitems.ignorehosts;
			}

			// 2.8
			CString sILMSG; 
			sILMSG.Format("%d",m_shop.m_bInlineMessages);
			CString sLB_FETEXT;
			sLB_FETEXT.Format("%d",m_shop.m_lb_fetext);

			CString l;
			int line  = 0;
			
			while (fr->ReadString(l)) {
				++line;
#ifndef _DEBUG
				if (!liveview) {
					if (line > 10) {
						if (l.GetLength() > 0) {
							if (l[0] =='#')     // Kommentarzeilen entfernen 
							continue;
						} else 
							continue;        //Lerrzeilen entfernen
					}
				}
#endif
				if (l.Find('!') >= 0) {
					// ABSSCRIPT_HOME wegen unterschiedlicher Behandlung von JScript frame.location
					// muß der absolute Pfad angegeben werden
					if (m_shop.m_destin && !liveview) { //Internet
						CUtil::ReplaceFirst(l,"!SERVER!",m_shop.WebServer);
						CUtil::ReplaceFirst(l,"!SECSERVER!",m_shop.SecureWebServer);
						CUtil::ReplaceFirst(l,"!ABSSECSCRIPT_HOME!",m_shop.SecureWebServer + '/' + HTTPCgi);
						CUtil::ReplaceFirst(l,"!ABSSCRIPT_HOME!",m_shop.WebServer + '/' + HTTPCgi);
					} else {  //lokal
						if (liveview)
							if (port.IsEmpty())
								CUtil::ReplaceFirst(l,"!SERVER!","http://127.0.0.1");
							else
								CUtil::ReplaceFirst(l,"!SERVER!","http://127.0.0.1:" + port);
						else
							CUtil::ReplaceFirst(l,"!SERVER!",m_shop.LocWebServer);
						CUtil::ReplaceFirst(l,"!SECSERVER!",m_shop.SecureWebServer);
						CUtil::ReplaceFirst(l,"!ABSSCRIPT_HOME!",m_shop.LocWebServer + '/' + HTTPCgi);
						CUtil::ReplaceFirst(l,"!ABSSECSCRIPT_HOME!",m_shop.SecureWebServer + '/' + HTTPCgi);
					}

					// für OL2 Version
					CUtil::ReplaceFirst(l,"!OL2_TABLEDEFS!",OL2_TABLEDEFS); 
					CUtil::ReplaceFirst(l,"!OL2_QUERIES!",OL2_QUERIES);
					CUtil::ReplaceFirst(l,"!OL2_USERQUERY!",OL2_USERQUERY);
					CUtil::ReplaceFirst(l,"!OL2_PAGEUNIONa!",OL2_PAGEUNIONa);
					CUtil::ReplaceFirst(l,"!OL2_INDEXOFFSET!",OL2_INDEXOFFSET);
					CUtil::ReplaceFirst(l,"!OL2_PAGEUNIONb!",OL2_PAGEUNIONb);
					CUtil::ReplaceFirst(l,"!OL2_ITEMUNION1!",OL2_ITEMUNION1);
					CUtil::ReplaceFirst(l,"!OL2_ITEMUNION2a!",OL2_ITEMUNION2a);
					CUtil::ReplaceFirst(l,"!OL2_ITEMUNION2b!",OL2_ITEMUNION2b);
					CUtil::ReplaceFirst(l,"!OL2_SITEMUNION1!",OL2_SITEMUNION1);
					CUtil::ReplaceFirst(l,"!OL2_SITEMUNION2!",OL2_SITEMUNION2);
					CUtil::ReplaceFirst(l,"!OL2_IS_ITEM_VALID!",OL2_IS_ITEM_VALID);

					CUtil::ReplaceFirst(l,"!STD_OR_OL2_SEARCH1!",STD_OR_OL2_SEARCH1);
					CUtil::ReplaceFirst(l,"!STD_OR_OL2_SEARCH2!",STD_OR_OL2_SEARCH2);

					{   // Layout berücksichtigen
						CString temps;
						CString cgidir;
						CString WebServer;
						if(liveview){
							cgidir = m_shop.LocCgiOnServer;
							WebServer = m_shop.LocWebServer;
						} else {
							WebServer = m_shop.WebServer;
							if (m_shop.CgiOnSrvAlias.GetLength()) {
								cgidir = m_shop.CgiOnSrvAlias; // Falls Alias gesetzt ist (asym cgi Verzeichnis)
							} else {
								cgidir = m_shop.CgiOnServer;
							}
						}
// weil Javascript in Datei jsfunct.js ausgelagert ist, wird in der HTML-Seite
// die Variable script_home_js gesetzt

						if (m_shop.ShopLayout < m_shop.LO_BOTH) {
							CUtil::ReplaceFirst(l,"!WKTARGET!","TARGET=cart");
							temps.LoadString(IDS_WKACTION);
							temps.Replace("\"$script_home","script_home_js + \""); 
							temps.Replace("\\","");
							CUtil::ReplaceFirst(temps,"iboshop.cgi",CC_iboshop); 
						} else {
							CUtil::ReplaceFirst(l,"!WKTARGET!","");
							temps.LoadString(IDS_WKACTION2);
							temps.Replace("\"$script_home","script_home_js + \""); 
							temps.Replace("\\","");
							CUtil::ReplaceFirst(temps,"iboshop.cgi",CC_iboshop);
						}
						CUtil::ReplaceFirst(l,"!WKACTION!",temps);

						temps.LoadString(IDS_FAVACTION);
						temps.Replace("\"$script_home","script_home_js + \""); 
						temps.Replace("\\","");
						CUtil::ReplaceFirst(temps,"iboshop.cgi",CC_iboshop);
						CUtil::ReplaceFirst(l,"!FAVACTION!",temps);

						temps.LoadString(IDS_DELFAVACT);
						temps.Replace("\"$script_home","script_home_js + \""); 
						temps.Replace("\\","");
						CUtil::ReplaceFirst(temps,"iboshop.cgi",CC_iboshop);
						CUtil::ReplaceFirst(l,"!DELFAVACT!",temps);

						if (m_shop.ShopLayout == m_shop.LO_BOTH) 
							CUtil::ReplaceFirst(l,"!CATTARGET!","");
						else
							CUtil::ReplaceFirst(l,"!CATTARGET!","TARGET=main");

					}
					CUtil::ReplaceFirst(l,"!CATALOG_BASE!",m_shop.CatalogOnServer);
					CUtil::ReplaceFirst(l,"!SCRIPT_HOME!",spre + HTTPCgi);

					if (m_shop.CatalogOnServerAsym.GetLength() > 0) {
						CUtil::ReplaceFirst(l,"!CATALOG_HOME!",m_shop.CatalogOnServerAsym);
						//für base-tag in den Templates
						CUtil::ReplaceFirst(l,"!BASE_PATH!",cpre + m_shop.CatalogOnServer);
					} else {
						CUtil::ReplaceFirst(l,"!CATALOG_HOME!",cpre + m_shop.CatalogOnServer);
						//für base-tag in den Templates
						CUtil::ReplaceFirst(l,"!BASE_PATH!",cpre + m_shop.CatalogOnServer);
					}
					// für Static Builder
					// Die alte Behandlung bei asym. Verzeichnis nur noch durchführen, 
					// wenn nicht die MD Version benutzt wird. 
					// Mit der neuen Behandlung für die MD-Version sollte es möglich sein
					// pro Händler einen statischen Shop zu erzeugen, auch wenn ein asym. Verzeichnisstruktur vorliegt.
					if (!CUtil::IsStaticBuilderMDRegistered() && (m_shop.CatalogOnServerAsym.GetLength() > 0)) {
						// hier muss dass Static-Verzeichnis Parallel zum Catalog liegen 
						// mit Endung "_s"
						CString s = "$g_sdirurl = '" +  m_shop.WebServer + "/" + m_shop.CatalogOnServer + "_s';\n";
						s += "$g_sdir =  '" + m_shop.CatalogOnServerAsym + "_s';\n";
						s += "my $ismd = '0';\n";
						s += "$CatalogOnServerAsym = '" + m_shop.CatalogOnServerAsym + "';\n";
						
						CUtil::ReplaceFirst(l,"!STATDIR_IBOSTATIC1!",s);
						CUtil::ReplaceFirst(l,"!STATDIR_IBOSTATIC2!","");
						CUtil::ReplaceFirst(l,"!STATDIR!",s);
					} else {
						// Url's + evtl. zus. Code für SB MultiDomain, wird weiter oben generiert.
						CString s = "$g_sdirurl = '" + m_shop.WebServer + "/" + m_shop.m_pStaticBuilder->getFolder() + "';\n";

						s += "$g_sdir = '" + cpre + m_shop.m_pStaticBuilder->getFolder() + "';\n";
						s += "$cpre = '" + cpre + "';\n";

						if (CUtil::IsStaticBuilderMDRegistered()) {
							s += "my $ismd = '1';\n";
						} else {
							s += "my $ismd = '0';\n";
						}
						s += "$CatalogOnServerAsym = '" + m_shop.CatalogOnServerAsym + "';\n";

						CUtil::ReplaceFirst(l,"!STATDIR_IBOSTATIC1!",s+sSBMD1);
						CUtil::ReplaceFirst(l,"!STATDIR_IBOSTATIC2!",sSBMD2);

						// Code für MD-Version hinzufügen
						s += sSBMD1 + sSBMD2;
						CUtil::ReplaceFirst(l,"!STATDIR!",s);
					}
                    CString sb;
                    sb.Format("$linkliste = %d;",m_shop.m_pStaticBuilder->getLinkliste());
                    CUtil::ReplaceFirst(l,"!SB_LINK!",sb);
                    CUtil::ReplaceFirst(l,"!SB_SNR!",m_shop.m_pStaticBuilder->getIndexSeitenNr());
                    CUtil::ReplaceFirst(l,"!SB_CONVERT_TO_LC!",m_shop.m_pStaticBuilder->getConvertToLC());
                    
					if (!CUtil::IsStaticBuilderMDRegistered()) {
						CUtil::ReplaceFirst(l,"!SB_AUTO2!",m_shop.m_pStaticBuilder->getAutoindex2());	
					} else {
						// Nur Standardhändler! //sIDSTANDARDHAENDLER
						if (m_shop.m_pStaticBuilder->getAutoindex2()) {
							CUtil::ReplaceFirst(l,"!SB_AUTO2!", "int($main::h_id) == int('"+sIDSTANDARDHAENDLER+"')");
						} else {
							CUtil::ReplaceFirst(l,"!SB_AUTO2!",m_shop.m_pStaticBuilder->getAutoindex2());
						}

					}
					CUtil::ReplaceFirst(l,"!SB_AUTO2DIR!",m_shop.m_pStaticBuilder->getIndexFolder());

					if (m_shop.m_pStaticBuilder->getMaxDetail()) {
						CUtil::ReplaceFirst(l,"!SB_MAXDETAILLEVEL!",2); // Für Crossartikel
					} else {

						if (m_shop.m_pStaticBuilder->getNoDetailPages()) {
							CUtil::ReplaceFirst(l,"!SB_MAXDETAILLEVEL!",0);
						} else {
							CUtil::ReplaceFirst(l,"!SB_MAXDETAILLEVEL!",1);
						}
					}
					CUtil::ReplaceFirst(l,"!SB_LINKSTARTPAGE2HTMLROOT!", m_shop.m_pStaticBuilder->getLinkStartPage2HTMLRoot() ? "1" : "0");
					
					CUtil::ReplaceFirst(l,"!SB_USEMODREWRITE!", m_shop.m_pStaticBuilder->getUseModRewrite() ? "1" : "0");
					CUtil::ReplaceFirst(l,"!SB_CATNAMESINDEEPLINKS!", m_shop.m_pStaticBuilder->getCatNamesInDeeplinks() ? "1" : "0");

					if (m_shop.m_pStaticBuilder->getUseModRewrite()) {
						CUtil::ReplaceFirst(l,"!IBOSTATIC_REQUIRE_CALLBACKS!", "require 'Ibostatic_callbacks.pm' if (-e('Ibostatic_callbacks.pm'));");	
						CUtil::ReplaceFirst(l,"!IBOSTATIC_REQUIRE!", "require Ibostatic;");	
						CUtil::ReplaceFirst(l,"!IBOSTATIC_MAKE_DYNAMIC!", "$QUERY = Ibostatic::make_dynamic($QUERY);");	
						CUtil::ReplaceFirst(l,"!IBOSTATIC_MAKE_STATIC!", "Ibostatic::make_static($_)");
					} else {
						CUtil::ReplaceFirst(l,"!IBOSTATIC_REQUIRE_CALLBACKS!", "");	
						CUtil::ReplaceFirst(l,"!IBOSTATIC_REQUIRE!", "");	
						CUtil::ReplaceFirst(l,"!IBOSTATIC_MAKE_DYNAMIC!", "");	
						CUtil::ReplaceFirst(l,"!IBOSTATIC_MAKE_STATIC!", "$_");
					}
					
					// Neu
					CUtil::ReplaceFirst(l,"!SB_SEPARATOR!", m_shop.m_pStaticBuilder->getSeparator());
					CUtil::ReplaceFirst(l,"!SB_MAXLENGTH!", m_shop.m_pStaticBuilder->getMaxLength());
					CString sb_age_of_files;
					sb_age_of_files.Format("%d",m_shop.m_pStaticBuilder->getDeleteTime());
					CUtil::ReplaceFirst(l,"!SB_AGE_OF_FILES!",sb_age_of_files);

					CUtil::ReplaceFirst(l,"!CART_TEMPL!",cart_template);
// obsolet			CUtil::ReplaceFirst(l,"!ORDER_TEMPL!",order_template);
 					CUtil::ReplaceFirst(l,"!MERCHACK!",merchack);
					CUtil::ReplaceFirst(l,"!EMAILMERCHANT!",emailmerchant);
					CUtil::ReplaceFirst(l,"!CUSTACK!",custack);
					CUtil::ReplaceFirst(l,"!EMAILMERREPLY!",emailmerreply);
					CUtil::ReplaceFirst(l,"!NAVI_TEMPL!",navi_template);
//	2.10			CUtil::ReplaceFirst(l,"!SHOWWK_TEMPL!",showwk_template);


					CUtil::ReplaceFirst(l,"!LDETAIL!",ldetail);
					CUtil::ReplaceFirst(l,"!LINHALT!",linhalt);
					CUtil::ReplaceFirst(l,"!LZURUECK!",lzurueck);
					CUtil::ReplaceFirst(l,"!LZURUECK2!",lzurueck2);
					CUtil::ReplaceFirst(l,"!LBESTELLEN!",lbestellen);
					CUtil::ReplaceFirst(l,"!LSBESTELLEN!",lsbestellen);
					CUtil::ReplaceFirst(l,"!LWARENKORB!",lwarenkorb);
					CUtil::ReplaceFirst(l,"!LWK_FORM!",lwk_form);
					CUtil::ReplaceFirst(l,"!LSHOWWK!",lshowwkorb);
					CUtil::ReplaceFirst(l,"!WKLOESCHEN!",delwk);

					CUtil::ReplaceFirst(l,"!LFAVHINZU!",favhinzu);
					CUtil::ReplaceFirst(l,"!LFAVLOESCH!",favloesch);
					CUtil::ReplaceFirst(l,"!LDELART!",delart);


					CUtil::ReplaceFirstQuote(l,"!CSUBJECT!",csubject);
					CUtil::ReplaceFirstQuote(l,"!MSUBJECT!",msubject);

					CString fstr;

					CUtil::ReplaceDecimal(l,"!SHIPLIMIT!",m_shop.m_VersandKBis);
					CUtil::ReplaceDecimal(l,"!SHIPAMMOUNT!",m_shop.m_VersandKBetrag);

					CUtil::ReplaceDecimal(l,"!MINDERLIMIT!",m_shop.m_MinderKBis);
					CUtil::ReplaceDecimal(l,"!MINDERAMMOUNT!",m_shop.m_MinderKBetrag);

					CUtil::ReplaceDecimal(l,"!DISCOUNTLIMIT!",m_shop.m_RabattAb);
					CUtil::ReplaceDecimal(l,"!DISCOUNT!",m_shop.m_RabattSatz);
					CUtil::ReplaceDecimal(l,"!UST!",m_shop.m_UstSatz);
					CUtil::ReplaceDecimal(l,"!UST2!",m_shop.m_UstSatz2);
					CUtil::ReplaceDecimal(l,"!UST3!",m_shop.m_UstSatz3);
					CUtil::ReplaceDecimal(l,"!UST4!",m_shop.m_UstSatz4);
					CUtil::ReplaceDecimal(l,"!UST5!",m_shop.m_UstSatz5);
					CUtil::ReplaceDecimal(l,"!UST6!",m_shop.m_UstSatz6);
					CUtil::ReplaceFirst(l,"!NEUEUSTDATE!",(CString) m_shop.m_neueustdate); 

					CUtil::ReplaceFirst(l,"!USTIMMERANZEIGEN!",m_shop.m_ust_immer_anz);
					
					CUtil::ReplaceFirst(l,"!USTTEXT!",sUSTTEXT);
					CUtil::ReplaceFirst(l,"!USTNETTO!",m_shop.m_ust_netto_preise);

					CUtil::ReplaceFirst(l,"!RABATTIMMERANZEIGEN!",m_shop.m_rabatt_immer_anz);
					CUtil::ReplaceFirst(l,"!RABATTTEXT!",sRABATTEXT);

					CUtil::ReplaceFirst(l,"!VERSANDIMMERANZEIGEN!",m_shop.m_versandk_immer_anz);
					CUtil::ReplaceFirst(l,"!VERSANDTEXT!",sVERSANDTEXT);

					CUtil::ReplaceFirst(l,"!MINDERIMMERANZEIGEN!",m_shop.m_minderk_immer_anz);
					CUtil::ReplaceFirst(l,"!MINDERTEXT!",sMINDERKTEXT);

					CUtil::ReplaceFirst(l,"!STAFFPROZENT1!",sSTAFFPROZENT1);
					CUtil::ReplaceFirst(l,"!STAFFPROZENT2!",sSTAFFPROZENT2);
					CUtil::ReplaceFirst(l,"!STAFFVARCOLA!",sSTAFFVARCOLA);

					CUtil::ReplaceFirst(l,"!LICENSEKEY2!",sLICENSEKEY2);
					if ( m_shop.crypt_on) {
						CUtil::ReplaceFirst(l,"!LICENSEKEY!",sLICENSEKEY);
					} else {
						CUtil::ReplaceFirst(l,"!LICENSEKEY!","0");
					}

					/*AHE_TEMP: alt*/
					//CUtil::ReplaceFirst(l,"!WFORMATSTR!",m_shop.wformatstr);
					//CUtil::ReplaceFirst(l,"!WHAUPT!",m_shop.HauptWaehrung);
					//CUtil::ReplaceFirst(l,"!WALT!",m_shop.AltWaehrung);
					//CUtil::ReplaceDecimal(l,"!WUMRECHNUNG!",m_shop.wumrechnung);
					/* alle Vorkommen der oberen Platzhalter entfernt */

					/*AHE_TEMP: neu*/
					CUtil::ReplaceFirst(l,"!CURRENCY!",waehrungen);

					CUtil::ReplaceFirst(l,"!VAKTUELL!",VERSION + CString(" ") + V_DATUM);

                    // sre Erweiterung für Logotext 17.02.2003
                    // Werte für die Shopstatistik, letzte Aktualisierung: Datum, Uhrzeit, Anzahl Artikel
                    // ermitteln und im logo-Text ersetzen
                    CTime ti = CTime::GetCurrentTime();
                    // Datum
                    CUtil::ReplaceFirst(logo_text,"$date",ti.Format("%d.%m.%y"));
                    // Uhrzeit
                    CUtil::ReplaceFirst(logo_text,"$time",ti.Format("%H:%M"));
                    // Summe: Anzahl Artikel und Varianten im Shop
                    int count = myitems.GetCount();
                    count += mysubitems.GetCount();
                    CUtil::ReplaceFirst(logo_text,"$items",count);
                    // Versionsnummer übergeben 
                    CString akt_version;
                    akt_version.Format("<a class=\"sp_version_link\" href=\"http://www.shoppilot.de\" target=\"_new\">ShopPilot Enterprise %s</a>", VERSION);
   					CUtil::ReplaceFirst(logo_text,"$version",akt_version);
                    // Fertiger Logotext
					CUtil::ReplaceFirstQuote(l,"!LOGOTEXT!",logo_text);

					CUtil::ReplaceFirst(l,"!PERL!",sPERL);
					CUtil::ReplaceFirst(l,"!SENDMAIL!",sSENDMAIL);

					CUtil::ReplaceFirst(l,"!MD5PWD!", (this->m_shop.m_bMD5PWDOnline ? "1" : "0"));
					CUtil::ReplaceFirst(l,"!MD5PWD_WC!", (this->m_shop.m_bMD5PWDWorkcenter ? "1" : "0"));
					CUtil::ReplaceFirst(l,"!MD5PWD_SALT!", MD5PWD_SALT);

					CUtil::ReplaceFirst(l,"!ALLOW_HTTPS_EVERYWHERE!", sALLOW_HTTPS_EVERYWHERE);
					CUtil::ReplaceFirst(l,"!ENABLE_JSFUNCT!", sENABLE_JSFUNCT);
// CDEnabler
				if (cdshop) {
						if (l.Find("!CARTDIR!") >= 0) {
							l = "$temp_cart_dir = $ENV{'TEMP'} || $ENV{'TMP'};"; 
						}
						if (l.Find("!LOGDIR!") >= 0) {
							l = "$shoplog = ($ENV{'TEMP'} || $ENV{'TMP'}) . '/!LOGFILE!';"; 
						}
						// festen Key erzeugen
						if (l.Find("!cdoption1!")>=0) {
							l= "return 1010101011;";		
						}
						// da nur eine Cart-Datei benutzt wird, diese löschen beim Abmelden
						if (l.Find("!cdoption2!")>=0) {
							AfxMessageBox("FOUND !cdoption2!");
							l= "if ( -e ($temp_cart_dir . \"\\\\1010101011\")) { unlink($temp_cart_dir . \"\\\\1010101011\"); }";		
						}
					} else {
						CUtil::ReplaceFirst(l,"!CARTDIR!",sCART);
						CUtil::ReplaceFirst(l,"!LOGDIR!",sLOGDIR);
					}

					CUtil::ReplaceFirst(l,"!LSUCHEN!",lsuchen); 
					CUtil::ReplaceFirst(l,"!XLSUCHEN!",xlsuchen);
					CUtil::ReplaceFirst(l,"!LLOGIN!",llogin);
					CUtil::ReplaceFirst(l,"!XLOGIN!",xlogin);
					CUtil::ReplaceFirst(l,"!XFAVAUFR!",xfavaufr);
					CUtil::ReplaceFirst(l,"!XXPATH!",xxpath);

// 2.10					CUtil::ReplaceFirst(l,"!SEARCH_TEMPL!",search_template);
// 2.10					CUtil::ReplaceFirst(l,"!NOTFOUND_TEMPL!",notfound_template);
					CUtil::ReplaceFirst(l,"!LOGOTEXT!",logo_text);
					if (m_shop.zusatzinmail) CUtil::ReplaceFirst(l,"!ZUSATZINMAIL!","1");
					else CUtil::ReplaceFirst(l,"!ZUSATZINMAIL!","0");
					CUtil::ReplaceFirst(l,"!SEARCHFLAGS!",search_text);
					CUtil::ReplaceFirst(l,"!IBOSHOP!",CC_iboshop);
					
					CUtil::ReplaceFirst(l,"!LIFEDAYS!",sLIFEDAYS);
					if (cdshop) // CDEnabler 
						CUtil::ReplaceFirst(l,"!SESSTIMEOUT!","0");
					else
						CUtil::ReplaceFirst(l,"!SESSTIMEOUT!",sSESSIONTIMEOUT);
					
					CString cookie = sUSERCOOKIEEXPIRES;
					CString session_extension = sSESSIONEXTENSION;
					if (session_extension == "0") {
						session_extension ="";
					} else {
						session_extension =" Max-Age=" + session_extension + ";";
					}


//					if (!cookie.IsEmpty()) cookie = "expires=" + cookie;
					CUtil::ReplaceFirst(l,"!EXPIRES!",cookie);

					CUtil::ReplaceFirst(l,"!EXTENSION!",session_extension);
					CUtil::ReplaceFirst(l,"!ADSOURCE_TIMEOUT!",sADSOURCETIMEOUT);


					CUtil::ReplaceFirst(l, "!ITEMSPERPAGE_DEFAULT!", sITEMSPERPAGE_DEFAULT);
					CUtil::ReplaceFirst(l, "!ITEMSPERPAGE_SELECTABLE!", sITEMSPERPAGE_SELECTABLE);

					CString t; t.Format("%d",(int) positionenzaehlen);
					CUtil::ReplaceFirst(l,"!POSITIONENZAEHLEN!",t);

					t.Format("%d",(int) reloadsperre_deaktiv);
					CUtil::ReplaceFirst(l,"!ENABLERELOAD!",t);

					t.Format("%d",(int) keinwarenkorb);
					CUtil::ReplaceFirst(l,"!KEINWARENKORB!",t);
					// zurück aus dem WK auf letzte Seite (auch bei Detail)
					CUtil::ReplaceFirst(l,"!ZWK_LETZTE_SEITE!",sCARTDETAILPAGE);
	
					CUtil::ReplaceFirst(l,"!LB_DEFAULT!",m_shop.lb_default);  // Listboxdefault					
					CUtil::ReplaceFirst(l,"!LB_FIRSTENTRYTEXT!",sLB_FETEXT);  // Listboxdefault					

					// DB Server ist nicht Web-Server
					CString ConStr = sDBCONNSTR;
					if (m_shop.m_destin && !liveview)  { //Internet
						CString  ExtServer = sDBEXTERNALSERVER;
						if (ExtServer.GetLength() > 3) ConStr = ConStr + ":" + ExtServer;
					}
// CDEnabler
					CUtil::ReplaceFirst(l,"!DB_DB!" ,ConStr);
					if ( cdshop && (l.Find("!DB_UID!") != -1) &&  (l.Find("connect") != -1)) {
						l = "$dbh = DBI->connect( 'dbi:ODBC:driver=Microsoft Access Driver (*.mdb);dbq=.\\cd.mdb;ReadOnly=1','',$ENV{'TMPP'});";
					}
					CUtil::ReplaceFirst(l,"!DB_UID!",sDBCONNUSERID);
					CUtil::ReplaceFirst(l,"!DB_PWD!",sDBCONNPASS);
					l.Replace("!PREFIX!",CUtil::GetTablePrefix(this)); //mehrfach in der Zeile ersezten
					CUtil::ReplaceFirst(l,"!DB_TABLE_CREATE_ATTRIBS!", Cpilotini::GetProjectProfileString("database","default-charset"));
					CUtil::ReplaceFirst(l,"!DB_SHOPLOG_MAXLEN!", sDBSHOPLOGMAXLEN);
					CUtil::ReplaceFirst(l,"!EXTITEMNAME!",extitemname);
					CUtil::ReplaceFirst(l,"!EXTITEMNAME_QRY!",extitemname_sql);

					if (is_ol2) {  
						CUtil::ReplaceFirst(l,"!EXTITEMOLNAME!",extitemolname);
						CUtil::ReplaceFirst(l,"!EXTITEMOLNAME_QRY!",extitemolname_sql);
					}

					CUtil::ReplaceFirst(l,"!EXTSITEMNAME!",extsitemname);
					CUtil::ReplaceFirst(l,"!EXTSITEMNAME_QRY!",extsitemname_sql);

					if (is_ol2) {
						CUtil::ReplaceFirst(l,"!EXTSITEMOLNAME!",extsitemolname);
						CUtil::ReplaceFirst(l,"!EXTSITEMOLNAME_QRY!",extsitemolname_sql);
					}

					CUtil::ReplaceFirst(l,"!EXTITEMEXNAME!",extitemexname);
					CUtil::ReplaceFirst(l,"!EXTITEMEXNAME_QRY!",extitemexname_sql);

					CUtil::ReplaceFirst(l,"!EXTUSERNAME!",extusername);
					CUtil::ReplaceFirst(l,"!EXTUSERNAME_QRY!",extusername_sql);	

					CUtil::ReplaceFirst(l,"!LIEFERZONEN!",lieferzonentext);
					CUtil::ReplaceFirst(l,"!ZAHLUNGSSYTEME!",zahlungssystemtext);

					CUtil::ReplaceFirst(l,"!EXTORDERNAME!",extordername);
					CUtil::ReplaceFirst(l,"!EXTORDERNAME_QRY!",extordername_sql);

//added 2.50
					CUtil::ReplaceFirst(l,"!EXTORDERPOSNAME!",extorderposname);
					CUtil::ReplaceFirst(l,"!EXTORDERPOSNAME_QRY!",extorderposname_sql);

					CUtil::ReplaceFirst(l,"!EXTMERCHNAME!",extmerchname);
					CUtil::ReplaceFirst(l,"!EXTMERCHNAME_QRY!",extmerchname_sql);

					CUtil::ReplaceFirst(l,"!EXTPAGENAME!",extpagename);
					CUtil::ReplaceFirst(l,"!EXTPAGENAME_QRY!",extpagename_sql);
					CUtil::ReplaceFirst(l,"!EXTPAGEEXNAME_QRY!",extpageexname_sql);

					
					// 2.10					CUtil::ReplaceFirst(l,"!FEHLERSEITE!",errmsg_templ);
// 2.10					CUtil::ReplaceFirst(l,"!OKSEITE!",okmsg_templ);

					//paysafecard
					CUtil::ReplaceFirst(l,"!PSCMERCHID!",sMERCHANTID);
					CUtil::ReplaceFirst(l,"!PSCCONFDIR!",sCONFIG);
/*					Ist am Ende der Zahlungssystem definiert
					CString psccurency = m_shop.HauptWaehrung;
					if (m_shop.HauptWaehrung == "DM") { // DM ist kein Währunszeichen
						psccurency = "DEM";
					}
					if (m_shop.HauptWaehrung == "€") { // EUROzeichen ist kein Währungszeichen
						psccurency = "EUR";
					}
					CUtil::ReplaceFirst(l,"!PSCCURENCY!",psccurency);
*/
					//IClear
					CUtil::ReplaceFirst(l,"!ICSHOPID!",sSHOPID);

					//SAFERPAY
					CUtil::ReplaceFirst(l,"!SPACCOUNTID!",sACCOUNTID);
					CUtil::ReplaceFirst(l,"!SPDESCRIPTION!",sDESCRIPTION);
					CUtil::ReplaceFirst(l,"!SPAUTOCLOSE!",sAUTOCLOSE);
					CUtil::ReplaceFirst(l,"!SPSTYLING!",sSPSTYLING);
					CUtil::ReplaceFirst(l,"!SPCCNAME!",sSPCCNAME);
				
					//WORLDPAY
					CUtil::ReplaceFirst(l,"!WPINSTID!",sINSTID);
					CUtil::ReplaceFirst(l,"!WPDESC!",sWPDESCRIPTION);
					CUtil::ReplaceFirst(l,"!WPPOSTURL!",sWPPOSTURL);
					CUtil::ReplaceFirst(l,"!WPMODE!",sWPMODE);
					//PAYPAL
					CUtil::ReplaceFirst(l,"!PPCURRENCY!"     ,sPPCURRENCY);
					CUtil::ReplaceFirst(l,"!PPRETURN!"	     ,sPPRETURNPGNR);
					CUtil::ReplaceFirst(l,"!PPCANCEL_RETURN!",sPPCANCELRETURNPGNR);
					CUtil::ReplaceFirst(l,"!PPDESCR!"		 ,sPPDESCRIPTION);
					CUtil::ReplaceFirst(l,"!PPBUSINESS!",sPPBUSINESS);
					CString temp;
					if (sPPSANDBOX ==(CString)"off")
						temp ="";
					else 
						temp = "sandbox.";
					CUtil::ReplaceFirst(l,"!PPSANDBOX!",temp);

					//EASYKONTO
					CUtil::ReplaceFirst(l,"!EKUSER!",sEKUSER);
					CUtil::ReplaceFirst(l,"!EKPASS!",sEKPASS);
					CUtil::ReplaceFirst(l,"!EKCODE!",sEKCODE);
					CUtil::ReplaceFirst(l,"!EKURL!",sEKURL);

					//POSH-Service
					if (!liveview) {
						// Kann im LiveView-Betrieb nicht benutzt werden.
						// Wegen "use Crypt::SSLeay;" dann gar nicht ausgeben,
						// da das Modul wohl lokal nirgends installiert ist.
						CUtil::ReplaceFirst(l,"!POSH_USER!", sPOSH_USER);
						CUtil::ReplaceFirst(l,"!POSH_PASS!", sPOSH_PASS);
						CUtil::ReplaceFirst(l,"!POSH_CODE!", sPOSH_CODE);
						CUtil::ReplaceFirst(l,"!POSH_LOG_CARDNUMBER!", sPOSH_LOG_CARDNUMBER);
					} else {
						CUtil::ReplaceFirst(l,"!POSH_USER!", "");
						CUtil::ReplaceFirst(l,"!POSH_PASS!", "");
						CUtil::ReplaceFirst(l,"!POSH_CODE!", "");
						CUtil::ReplaceFirst(l,"!POSH_LOG_CARDNUMBER!", "");
					}
					
					//SAFERPAYHI
					CUtil::ReplaceFirst(l,"!SAFERPAYHI1!",sSPHI1CODE);
					CUtil::ReplaceFirst(l,"!SAFERPAYHI2!",sSPHI2CODE);

					// aposto
					CUtil::ReplaceFirst(l,"!APOSTO_CODE_CARTFORM!",sAPOSTO_CODE_CARTFORM);
					CUtil::ReplaceFirst(l,"!APOSTO_CODE_INITPAYMENT!",sAPOSTO_CODE_INITPAYMENT);
					CUtil::ReplaceFirst(l,"!APOSTO_CODE_CHECKCALLBACK!",sAPOSTO_CODE_CHECKCALLBACK);
					CUtil::ReplaceFirst(l,"!APOSTO_IP!",sAPOSTO_IP);
					CUtil::ReplaceFirst(l,"!APOSTO_HID!",sAPOSTO_HID);
					CUtil::ReplaceFirst(l,"!APOSTO_COMFORTCARD_URL!",sAPOSTO_COMFORTCARD_URL);
					CUtil::ReplaceFirst(l,"!APOSTO_CREDITCARD_URL!",sAPOSTO_CREDITCARD_URL);
					CUtil::ReplaceFirst(l,"!APOSTO_DEBIT_URL!",sAPOSTO_DEBIT_URL);
					CUtil::ReplaceFirst(l,"!APOSTO_PASSWORD!",sAPOSTO_PASSWORD);
					CUtil::ReplaceFirst(l,"!APOSTO_PGID_ERROR!",sAPOSTO_PGID_ERROR);
					CUtil::ReplaceFirst(l,"!APOSTO_PGID_SUCCESS!",sAPOSTO_PGID_SUCCESS);
					CUtil::ReplaceFirst(l,"!APOSTO_INFOTEXT!",sAPOSTO_INFOTEXT);

					//telecash
					CUtil::ReplaceFirst(l,"!TC_CODE_INITPAYMENT!",sTC_CODE_INITPAYMENT);
					CUtil::ReplaceFirst(l,"!TC_MERCHANTID!",sTC_MERCHANTID);
					CUtil::ReplaceFirst(l,"!TC_INFOTEXT!",sTC_INFOTEXT);
					CUtil::ReplaceFirst(l,"!TC_URL!",sTC_URL);
					CUtil::ReplaceFirst(l,"!TC_THANKYOUPAGE!",sTC_THANKYOUPAGE);
					CUtil::ReplaceFirst(l,"!TC_ERRORPAGE!",sTC_ERRORPAGE);
					CUtil::ReplaceFirst(l,"!TC_DELIVERYTYPE!",sTC_DELIVERYTYPE);

					//telecash v2
					CUtil::ReplaceFirst(l,"!TC2_CODE_INITPAYMENT!",sTC2_CODE_INITPAYMENT);
					CUtil::ReplaceFirst(l,"!TC2_CODE_CHECKCALLBACK!",sTC2_CODE_CHECKCALLBACK);
					CUtil::ReplaceFirst(l,"!TC2_MERCHANTID!",sTC2_MERCHANTID);
					CUtil::ReplaceFirst(l,"!TC2_INFOTEXT!",sTC2_INFOTEXT);
					CUtil::ReplaceFirst(l,"!TC2_URL!",sTC2_URL);
					CUtil::ReplaceFirst(l,"!TC2_THANKYOUPAGE!",sTC2_THANKYOUPAGE);
					CUtil::ReplaceFirst(l,"!TC2_ERRORPAGE!",sTC2_ERRORPAGE);
					CUtil::ReplaceFirst(l,"!TC2_SHAREDSECRET!",sTC2_SHAREDSECRET);
					CUtil::ReplaceFirst(l,"!TC2_CURRENCY!",sTC2_CURRENCY);
					CUtil::ReplaceFirst(l,"!TC2_TXNTYPE!",sTC2_TXNTYPE);

					//Sofortüberweisung
					CUtil::ReplaceFirst(l,"!SUEW_CODE_INITPAYMENT!",sSUEW_CODE_INITPAYMENT);
					CUtil::ReplaceFirst(l,"!SUEW_CODE_CALLBACK!",sSUEW_CODE_CALLBACK);

					CUtil::ReplaceFirst(l,"!SUEW_USER_ID!",sSUEW_USER_ID);
					CUtil::ReplaceFirst(l,"!SUEW_PROJ_ID!",sSUEW_PROJ_ID);
					CUtil::ReplaceFirst(l,"!SUEW_PASSWORD!",sSUEW_PASSWORD);
					CUtil::ReplaceFirst(l,"!SOFORTUEWS_SAH1!",sSUEW_SHA1);
					CUtil::ReplaceFirst(l,"!REASONTYPE!",sSUEW_REASONTYPE);

					//paymorrow
					CUtil::ReplaceFirst(l,"!PAYMORROW_INITPAYMENT!",sPAYMORROW_INITPAYMENT);
					CUtil::ReplaceFirst(l,"!PAYMORROW_CALLBACK!",sPAYMORROW_CALLBACK);

					CUtil::ReplaceFirst(l,"!PAYM_MERCHANTID!",sPAYM_MERCHANTID);
					CUtil::ReplaceFirst(l,"!PAYM_PASSWORD!",sPAYM_PASSWORD);
					CUtil::ReplaceFirst(l,"!PAYM_SERVERURL!",sPAYM_SERVERURL);
					CUtil::ReplaceFirst(l,"!PAYM_PATH!",sPAYM_PATH);
					CUtil::ReplaceFirst(l,"!PAYM_PORT!",sPAYM_PORT);
					CUtil::ReplaceFirst(l,"!PAYM_STDCAT!",sPAYM_STDCAT);
					CUtil::ReplaceFirst(l,"!PAYM_VARCAT!",sPAYM_VARCAT);
					CUtil::ReplaceFirst(l,"!PAYM_SHIPPING!",sPAYM_SHIPPING);
					CUtil::ReplaceFirst(l,"!PAYM_SHIPPING_TIME!",sPAYM_SHIPPING_TIME);
					CUtil::ReplaceFirst(l,"!PAYM_SUCCESSPAGE!",sPAYM_SUCCESSPAGE);
					CUtil::ReplaceFirst(l,"!PAYM_ERRORPAGE!",sPAYM_ERRORPAGE);
					CUtil::ReplaceFirst(l,"!PAYM_PMCHANGEPAGE!",sPAYM_PMCHANGEPAGE);
					CUtil::ReplaceFirst(l,"!PAYM_IFRAMEPAGE!",sPAYM_IFRAMEPAGE);

					//PayPal Checkout
					CUtil::ReplaceFirst(l,"!PAYPAL_CHECKOUT!",sPAYPAL_CHECKOUT);

					//Paypal Express
					CUtil::ReplaceFirst(l,"!PAYPAL_EXPRESS_CHECKOUT!",sPAYPAL_EXPRESS_CHECKOUT);
					CUtil::ReplaceFirst(l,"!PAYPAL_EXPRESS_PAYMENT!",sPAYPAL_EXPRESS_PAYMENT);
					CUtil::ReplaceFirst(l,"!PPE_USER!",sPPE_USER);
					CUtil::ReplaceFirst(l,"!PPE_VERSION!",sPPE_VERSION);
					CUtil::ReplaceFirst(l,"!PPE_PWD!",sPPE_PWD);
					CUtil::ReplaceFirst(l,"!PPE_SIGNATURE!",sPPE_SIGNATURE);
					CUtil::ReplaceFirst(l,"!PPE_RETURN_PGID!",sPPE_RETURN_PGID);
					CUtil::ReplaceFirst(l,"!PPE_CANCEL_PGID!",sPPE_CANCEL_PGID);
					CUtil::ReplaceFirst(l,"!PPE_CURRENCY!",sPPE_CURRENCY);


					//PayPalCheckout
					CUtil::ReplaceFirst(l,"!PAYPAL_CHECKOUT!",sPAYPAL_CHECKOUT);


					if (sPPE_SANDBOX ==(CString)"off")
						temp ="";
					else 
						temp = "sandbox.";
					CUtil::ReplaceFirst(l,"!PPE_SANDBOX!",temp);


					// Zahlungsarten, deren Code in ext. Modulen hinterlegt ist
					CUtil::ReplaceFirst(l,"!EXTERNALS_INITPAYMENT!",sEXTERNALS_INITPAYMENT);
					CUtil::ReplaceFirst(l,"!EXTERNALS_CALLBACK!",sEXTERNALS_CALLBACK);
					CUtil::ReplaceFirst(l,"!EXTERNALS_GET_CALLBACK!",sEXTERNALS_GET_CALLBACK);

					// Hinter alle Zahlungssystemen, damit es für alle Zahlungsysteme nutzbar ist
					CString psccurency = m_shop.HauptWaehrung;
					if (m_shop.HauptWaehrung == "DM") { // DM ist kein Währunszeichen
						psccurency = "DEM";
					}
					if (m_shop.HauptWaehrung == "€") { // EUROzeichen ist kein Währungszeichen
						psccurency = "EUR";
					}
					if (m_shop.HauptWaehrung == "&euro;") { // EUROzeichen ist kein Währungszeichen
						psccurency = "EUR";
					}
					CUtil::ReplaceFirst(l,"!PSCCURENCY!",psccurency);


					CUtil::ReplaceFirst(l,"!JSMVARS!",jsmvars);

					//Gutschein
					CUtil::ReplaceFirst(l,"!KZGS!",sVOUCHERPREFIX);
					CUtil::ReplaceFirst(l,"!NOAUTOCARTVOUCHER!",sNOAUTOCARTVOUCHER);

					// SSL bei angegebenem HTTP_X_FORWARDED_SERVER aktivieren
					CUtil::ReplaceFirst(l, "!SSLPROXYOPTION!", sSSLPROXYOPTION);

					// Suche Preisbereich
					if (m_shop.m_destin && !liveview) { //Internet
						CUtil::ReplaceFirst(l,"!PRICERANGE!",m_shop.db_sql_pricerange[m_shop.db_vend]);
						CUtil::ReplaceFirst(l,"!PRICERANGEVARIANTS!",m_shop.db_sql_pricerange_variants[m_shop.db_vend]);
					} else {
						CUtil::ReplaceFirst(l,"!PRICERANGE!",m_shop.db_sql_pricerange[m_shop.db_loc_vend]);
						CUtil::ReplaceFirst(l,"!PRICERANGEVARIANTS!",m_shop.db_sql_pricerange_variants[m_shop.db_loc_vend]);
					} 

					// DB Vendor
					if (m_shop.m_destin && !liveview) { //Internet
						CUtil::ReplaceFirst(l,"!DBVEND!",m_shop.db_vend_name[m_shop.db_vend]);
					} else {
						CUtil::ReplaceFirst(l,"!DBVEND!",m_shop.db_vend_name[m_shop.db_loc_vend]);
					} 

					CString logstr;
					if ((sLOGFLOCK == "on") &&
						!liveview) // Kein LV
						logstr.LoadString(IDS_LOGFLOCK_ON);
					else 
						logstr.LoadString(IDS_LOGFLOCK_OFF);

					CUtil::ReplaceFirst(l,"!LOGLOCK!",logstr);
					CUtil::ReplaceFirst(l, "!CARTLOCK!", (sLOGFLOCK == "on" ? "1" : "0"));

					if (!m_shop.m_catcss) { //standardfunktion
						CUtil::ReplaceFirst(l,"!CATCSS1!","&nbsp;");
						CUtil::ReplaceFirst(l,"!CATCSS2!","<br>");
					} else { //Formatierung mit CSS
						CUtil::ReplaceFirst(l,"!CATCSS1!","");
						CUtil::ReplaceFirst(l,"!CATCSS2!","");
					}
					CUtil::ReplaceFirst(l,"!CONTENT-TYPE!",contentstr);

					CUtil::ReplaceFirst(l, "!HTTPSPROXY!", sHTTPSPROXY);
					CUtil::ReplaceFirst(l, "!CHECKIP!", sCHECKIP);
					CUtil::ReplaceFirst(l, "!CHECKIPEDN!", sCHECKIPEDN);
					CUtil::ReplaceFirst(l, "!CHECKSESSIONCOOKIE!", sCHECKSESSIONCOOKIE);
					CUtil::ReplaceFirst(l, "!MAENVELOPS!", sMAENVELOPS);
					CUtil::ReplaceFirst(l, "!MASENDER!", sMASENDER);
					CUtil::ReplaceFirst(l, "!USEMERCHDOMAINS!", sUSEMERCHDOMAINS); // "1" | "0"
					CUtil::ReplaceFirst(l, "!MD_CODE_READHAENDLER!", sMD_CODE_READHAENDLER);
					CUtil::ReplaceFirst(l, "!FREESHIPPINGCALC!", sFREESHIPPINGCALC); // Bei Versandkostengrenze Rabatte berücksichtigen 
					CUtil::ReplaceFirst(l, "!COOKIE_BASED_SESSION!", sCOOKIE_BASED_SESSION); // Bei Versandkostengrenze Rabatte berücksichtigen 

					// Definitionen für tabs im HTML
					CString tmp = (CString)"\""  + m_shop.m_fileTab_left.GetFilename() + "\",\"" +  
						m_shop.m_fileTab_left_a.GetFilename() + "\",\"" +
						m_shop.m_fileTab_topleft.GetFilename() + "\",\"" +
						m_shop.m_fileTab_topleft_a.GetFilename() + "\",\"" +
						m_shop.m_fileTab_top.GetFilename() + "\",\"" +
						m_shop.m_fileTab_top_a.GetFilename() + "\",\"" +
						m_shop.m_fileTab_topright.GetFilename() + "\",\"" +
						m_shop.m_fileTab_topright_a.GetFilename() + "\",\"" +
						m_shop.m_fileTab_right.GetFilename() + "\",\"" +
						m_shop.m_fileTab_right_a.GetFilename() + "\",\"" +
						m_shop.m_strTabBgcolor + "\",\"" +
						m_shop.m_strTabBgcolor_a + "\",\"" +
						m_shop.m_strTabFontname + "\",\"" +
						m_shop.m_strTabFontname_a + "\",\"" +
						m_shop.m_strTabFontsize + "\",\"" +
						m_shop.m_strTabFontsize_a + "\",\"" +
						m_shop.m_strTabFontcolor + "\",\"" +
						m_shop.m_strTabFontcolor_a + "\",\"" +
						// Neue Werte (height, width-left, width-right)
						m_shop.m_strTabHeight + "\",\"" +
						m_shop.m_strTabWidthLeft + "\",\"" +
						m_shop.m_strTabWidthRight + (CString)"\"";
						CUtil::ReplaceFirst(l,"!TABDEF!",tmp);

// ab hier 2.10
//						CUtil::ReplaceFirst(l,"!RESSOURCES!",res);
						CUtil::ReplaceFirst(l,"!SCATLANG!",scatlang);

						CUtil::ReplaceFirst(l,"!KUNDEAUTO!",m_shop.kundeauto?1:0);
						
						CUtil::ReplaceFirst(l,"!STARTKDNR!",m_shop.startkdnr);
						CUtil::ReplaceFirst(l,"!STARTBSTNR!",m_shop.startbstnr);
						CUtil::ReplaceFirst(l,"!HDLWERLB!",m_shop.haendlerwechsel_erlauben?1:0);

						CUtil::ReplaceFirst(l,"!DELWK!",m_shop.m_wk_loeschen?1:0);
						// IP-Adressen für Admin limitieren
						CString ipstart = sADMINIPSTART;
						CUtil::ReplaceFirst(l,"!IPSTART!",ipstart);
						CString ipend = sADMINIPEND;
						CUtil::ReplaceFirst(l,"!IPEND!",ipend);
						CUtil::ReplaceFirst(l, "!SEARCHORDER!", orderstr);
						CUtil::ReplaceFirst(l, "!IGNOREBROWSER!",ignorebrowserstr);
						CUtil::ReplaceFirst(l, "!IGNOREHOSTS!", ignorehostsstr);
// ab hier 2.80			
						// Fehlermeldung im Formular darstellen
						CUtil::ReplaceFirst(l, "!INLINEMESSAGES!", sILMSG);
						CUtil::ReplaceFirst(l, "!LOGFILE!", (liveview ? LOGFILE_LIVEVIEW : LOGFILE_SERVER));
						CUtil::ReplaceFirst(l, "!LOGFILE-TEMP!", LOGFILE_SERVER_TEMP);

						// ASN Einstellungen
						CUtil::ReplaceFirst(l, "!ASN!", (m_shop.m_bASN ? 1 : 0));
						CUtil::ReplaceFirst(l, "!ASNSUB!", (m_shop.m_bASNSub ? 1 : 0));
						CUtil::ReplaceFirst(l, "!ASNSTART!", m_shop.m_nASNStart);
						CUtil::ReplaceFirst(l, "!ASNSUBSTART!", m_shop.m_nASNSubStart);
						CUtil::ReplaceFirst(l, "!ASNSORTBYCOUNT!", (m_shop.m_bASNSortByCount ? 1 : 0));

						// Tolerante Suche
						CUtil::ReplaceFirst(l, "!SYN_SEARCH!", (m_shop.m_bSynSuche ? 1 : 0));
						CUtil::ReplaceFirst(l, "!GOG_SEARCH!", (m_shop.m_bTolSuche ? 1 : 0));
						CUtil::ReplaceFirst(l, "!FUZZYSERVER!", sFUZZYSERVER);

						//Linkliste Aufsplitten
						CUtil::ReplaceFirst(l,"!SB_SPLITLINKLIST!", (m_shop.m_pStaticBuilder->getSplitLinkList() ? 1 : 0));
						CUtil::ReplaceFirst(l,"!SB_SPLITLINKLISTINT!", m_shop.m_pStaticBuilder->getSplitLinkListVal_string());
						CUtil::ReplaceFirst(l,"!SB_OPTFILENAMES!", (m_shop.m_pStaticBuilder->getFileNameOpt() ? 1 : 0));
						CUtil::ReplaceFirst(l,"!SB_UNIQUEDEAIL!", (m_shop.m_pStaticBuilder->getUniqeDetail() ? 1 : 0));

						//Static Builder dynamisch
						CUtil::ReplaceFirst(l,"!SB_KATPFADSEITEN!", (m_shop.m_pStaticBuilder->getKatpfad_seiten() ? 1 : 0));
						CUtil::ReplaceFirst(l,"!SB_HAUPTKATARTIKEL!", (m_shop.m_pStaticBuilder->getHauptka_artikel() ? 1 : 0));

						CUtil::ReplaceFirst(l,"!XHTMLTAGEND!",sXHTMLTAGEND); 
						CUtil::ReplaceFirst(l,"!EMPTYNOERR!",sEMPTYNOERR); //Leere Verz. oder Artikelseine geben keinen Fehler 

						CUtil::ReplaceFirst(l,"!DBMAXSEARCHITEMS!",sDBMAXSEARCHITEMS);
						CUtil::ReplaceFirst(l,"!DBMAXPAGEITEMS!",sDBMAXPAGEITEMS);

						//Ajax Methodennamen für Module
						CUtil::ReplaceFirst(l,"!MODULE_AJAX_METHODS!",sMODULE_AJAX_METHODS);  
						// Infos über sbuilder Shopurls für SSP
						CUtil::ReplaceFirst(l,"!SSPURLINFO!",sSSPURLINFO);

				}
				fw->WriteString(l + "\n");

			}
			
			fr->Close();
			fw->Close();
 		    delete fr; delete fw; 
		}

		// Callback starten
		CUtil::ExecuteCallback("on_after_createscripts");

//DWORD _END = GetTickCount();
//DWORD _DIFF = _END-_START;
//CString _str;
//_str.Format("%u ms", _DIFF);
//AfxMessageBox(_str);
	}
	catch( CFileException* e )
	{
		e->ReportError();
//		CString str;
//		str.Format("Konnte Datei %s nicht erstellen\n Fehlercode: %d",e->m_strFileName,e->m_cause);
//		AfxMessageBox(str,MB_ICONEXCLAMATION);
	}

}

/*CString CIstoolDoc::Translate (CString l) {
    if (l.Find('%') >= 0) {
		POSITION p = texts.GetHeadPosition();
		while (p) {
			CTextObj* t = texts.GetAt(p);
			CUtil::ReplaceFirst(l,"%" + t->ident + "%",t->text);
			texts.GetNext(p);
		}
	}
	return l;
}*/


void CIstoolDoc::GetRessources(CString &res) {
/*	CString line;
	POSITION p = texts.GetHeadPosition();
	while (p) {
		CTextObj* t = texts.GetAt(p);
		line.Format("$RES{'%d-%s'}=\"%s\";\n",t->lang,t->ident,t->text); 
		res += line;
		texts.GetNext(p);
	}
*/
}

// Sprachliste für alle Subkataloge erstellen
// Beispeil für 6 Subkataloge und 4 Sprachen
// $SCATLANG = (1,3,2,0,0,0);
// $SCATLANGNAME  = ('deutsch,de','francais,fr','english,en','','',''); 
void CIstoolDoc::GetSubcatLang(CString &scatlang) {
	scatlang = "@SCATLANG = (";
	CString scatlangname = "@SCATLANGNAME = (";


	CString lname[MAXLANG + 1];
	m_shop.getLanglist(lname);

	// maximale Subkatalognummer
	POSITION p = mysubcatalogs.GetHeadPosition();
	int maxsub = 0;
	while (p) {
		CSubCatalog* sub = mysubcatalogs.GetAt(p);
		if (maxsub < sub->subcatid)
			maxsub = sub->subcatid;

		mysubcatalogs.GetNext(p);
	}

	int languagefound = 0;
	for (int sid = 1; sid <= maxsub; ++sid) {
		CSubCatalog* sub = NULL;
		POSITION p = mysubcatalogs.GetHeadPosition();
		// Subkatalog mit Nummer finden 
		while (p) {
			sub = mysubcatalogs.GetAt(p); 
			if (sid == sub->subcatid) break;
			mysubcatalogs.GetNext(p);
			sub = NULL;
		}
		BOOL found = FALSE;
		if (sub) {	
			for (int i=MAXLANG-1; i >= 0; i--) {
				if (lname[i].Find(sub->langname) == 0) { //Muss mit dem Sprachnamen beginnen
					CString temp;
					temp.Format("%d,",i);
					scatlang += temp;
					scatlangname += "'" + lname[i] + "',";
					languagefound++;
					found = TRUE;
					break;
				}
			}
		}
		if (!found)  {
			scatlang += "0,"; // Standardsprache
			scatlangname += "'deutsch,de',";
		}
	}

// letzes Komma wegmachen, wenn mindestens eine Sprache über Subcat eingetragen wurde
	if (languagefound > 0)	{
		scatlang = scatlang.Left(scatlang.GetLength() -1);
		scatlang += ");\n";

		scatlang += scatlangname.Left(scatlangname.GetLength() -1);
		scatlang += ");\n";
	} else { // Leere Arrays bilden
		scatlang += ");\n";
		scatlang += scatlangname  + ");\n";
	}

}




#include "SQLtoDataObj.h"

void CIstoolDoc::OnOption() 
{
	COptionTree sheet(this);
/*
	CString l = "Q,12313123123,INSERT INTO ITEM (DESCR \, PRICE \, STAFM1 \, STAFP1 \, STAFM2 \, STAFP2 \, STAFM3 \, STAFP3 \, STAFM4 \, STAFP4 \, UST \, GSORDERID \, GSVONLADEN \, AUSGESTELLT \, ITEMID \, PGID \,SID \,IMG \,ZTEXT \,ERG1 \,ERG2 \,LIST1 \,LIST2 \,TEMPL \,DIMG \,DETAIL \,ERG3 \,ERG4 \,XISLINK \,TYP \,STERNE \,JAHRGANG \,INHALT \,EINHEIT \,FASS \,LBS \,PACK \,JAHR \,BIO \,ZUTATEN1 \,ZUTATEN2 \,LAND \,GRUNDPREIS \,HERSTELLER \,ZUCKER \,SAEURE \,BESTAND \,VOL \,TEXT \,TEXT2 \,KCAL \,KJ \,FETT \,GESFETT \,KOHLENHYDRAT \,EIWEISS \,SALZ \,KATEGORIE \,REGION \,HERSTLOGO \,KATEGORIE2 \,NOXCR \,HTEXT \,AKTIPREIS \,BESTSELLER \,SAEUREARM \,NAEHRWERTE \,NWZUCKER \,EAN \,PM \,SHOPGATE \,VEGAN \,LBSAUTO \,LAEDEN \,STARTTEXT \,STOPTEXT \,AKTIONSTYP \,GKATEG \,GOOGLESHOP \,GRPREIS \,GRPREISEH \,NEU \,GSEINGELOEST \,GSNEW \,NAMEPM \,WS \,GSLADEN \,GSLADENNAME \,SHOPSUCHE \,TTEXT \,GSORDERNR \,AMPEL \,SNR \,NODISCOUNT \,UNTERARTIKEL \,CSELL \,LIMVPROD \,KEINRABATT \,KONTROLL \,ISLIMITED \,STTEXT1 \,GRUPPE \,AMAZON \,PRIME \,PR2 \,AKTIPREIGH \,AKTIMAIL \,NEMEAMAZON \,KATAMAZON \,KEYWORDS \,AINHALT \,AEINHEIT \,xcreated \,xmodified) VALUES ('Geschenk Gutschein' \, '-1' \, '0' \, '0' \, '1:0:1' \, '1' \, '1556014160' \, '1' \, '0' \, '1650708560' \, '2' \, '21125' \, 'Neuss (RPC)' \, '23.04.2019 ' \, '_GS_21125-F17KV7KE' \, 1200016129 \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'' \,'')";
	SQLtoDataObj* sdo = new SQLtoDataObj(this);
	sdo->Create(l);
	delete sdo;
*/
/*	CString l = "INSERT INTO PAYADD (PAYID ,SID ,PRICE,PRICELIMIT,PRICEAD) VALUES (343434,'eins','zwei', 'a', 56)";
	SQLtoDataObj* sdo = new SQLtoDataObj(this);
	sdo->Create(l);
	delete sdo;

	l = "UPDATE ITEM SET SID=87 , PGID= '423324', PRICE= '232.32' WHERE ITEMID = 'D34_5'";
	sdo = new SQLtoDataObj(this);
	sdo->Create(l);
	delete sdo;
*/
	
	if (sheet.DoModal(OP_ERSTELLEN) == IDOK) {
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateOption(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnInterwebsite() 
{
	OnCommonWebsite(FALSE);
	if (m_shop.m_pStaticBuilder->getAuto() && CUtil::LicenseGetStaticBuilder(m_shop.WebServer,m_shop.LicenseKey) ) {
		StartSBuilder();
	}
}

void CIstoolDoc::OnUpdateWebsite(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (!m_shop.m_destin) && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}


void CIstoolDoc::OnUpdateInterwebsite(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (m_shop.m_destin));
}

void CIstoolDoc::OnInsertfile() 
{
	CInsertFileDlg ifdlg(this);
	ifdlg.DoModal();
}

void CIstoolDoc::OnUpdateInsertfile(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

#include "UPDialog.h"
// Erstmalige Einrichtung der sqlite-DB
bool storeNewStatProc(const CUPDUPDATA* pCUPDUPData)
{
	void** pData = (void**)pCUPDUPData->GetAppData();
	CString strPath				= *(CString*)			pData[0];
	CStatObjList* mystats		= (CStatObjList*)		pData[1];
	CShop* pShop				= (CShop*)				pData[2];
	int nLimit					= *(int*)				pData[3];
	
	pCUPDUPData->SetProgress(_T("Speichere Statistikdaten... "),0);
	pCUPDUPData->AllowCancel(FALSE);

	int nTodo = mystats->GetTail()->mysitems.GetCount() + mystats->GetTail()->mysearch.GetCount();
	int nDone = 0;
	int nLastProcess = 0;
	
		try {

			DWORD dwStart = ::GetTickCount();

			CStatObj* y = mystats->GetTail();
			CSQLite sql(strPath);
			BOOL bStatus = TRUE;

			DWORD dwOpened = ::GetTickCount();

			__time64_t tLastStatitem = 0;
			__time64_t tLastStatsearch = 0;

			int nNewStatItems = 0;
			int nNewStatSearch = 0;

			// Timestamp des zuletzt eingetragenen Objektes auslesen
			CSQLite::dt_resultset rs;
			if (!sql.Select("SELECT MAX(RTIME) FROM STATITEMS", &rs)) {
				AfxMessageBox(sql.GetLastSQLError());
				return false;
			}
			if (rs.rows.GetCount()) {
				tLastStatitem = _atoi64(rs.rows[0]->GetAt(0));
			}

			DWORD dwGotMax1 = ::GetTickCount();

			if (!sql.Select("SELECT MAX(RTIME) FROM STATSEARCH", &rs)) {
				AfxMessageBox(sql.GetLastSQLError());
				return false;
			}
			if (rs.rows.GetCount()) {
				tLastStatsearch = _atoi64(rs.rows[0]->GetAt(0));
			}

			DWORD dwGotMax2 = ::GetTickCount();

			sql.FreeResultset(&rs);

			DWORD dwFreedResultset = ::GetTickCount();

			if (!sql.Exec("BEGIN;")) {
				AfxMessageBox(sql.GetLastSQLError());
				return false;
			}

			if (!sql.Prepare("INSERT INTO STATITEMS (REQUEST,SESSIONID,PRODUCTID, CLIENT,BROWSER, TYPE,RTIME,HAENDLERID,KUNDENNR,WKPRODSUM,ADSOURCE) VALUES (?,?,?,?,?,?,?,?,?,?,?)")) { 
				AfxMessageBox(sql.GetLastSQLError()); 
				return false;
			}

			POSITION pos = y->mysitems.GetHeadPosition();
			while (pos) {
				CStatItem* pStatItem = y->mysitems.GetAt(pos);
				
				if (pStatItem) {
					if (pStatItem->rtime.GetTime() > tLastStatitem) {
						nNewStatItems++;
						
						if (!sql.BindText(1, (pStatItem->request))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(2, (pStatItem->sessionid))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(3, (pStatItem->productid))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(4, (pStatItem->client))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(5, (pStatItem->browser))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(6, (pStatItem->type))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindInt64(7, pStatItem->rtime.GetTime())) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindInt(8, atoi(pStatItem->haendlerid))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(9, (pStatItem->kundennr))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(10, (pStatItem->wkprodsum != "" ? pStatItem->wkprodsum : "0" ))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(11, (pStatItem->adsource))) { AfxMessageBox(sql.GetLastSQLError()); return false; }

						if (!sql.Step()) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.Reset()) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						
					}
				}

				nDone++;
				int nProcess = (int)((float)nDone / (float)nTodo * 100.);
				if (nProcess > nLastProcess) {
					CString strProcess = "";
					strProcess.Format("Speichere Statistikdaten... (%d %%)", nProcess);
					pCUPDUPData->SetProgress(strProcess, nProcess);
				}
				nLastProcess = nProcess;

				y->mysitems.GetNext(pos);
			}

			sql.Finalize();

			if (!sql.Prepare("INSERT INTO STATSEARCH (BROWSER,CLIENT,FOUNDCNT,HAENDLERID,KUNDENNR,REQUEST,RTIME,SEARCHWORD,SESSIONID,STATUS,TYPE) VALUES (?,?,?,?,?,?,?,?,?,?,?)")) { 
				AfxMessageBox(sql.GetLastSQLError()); 
				return false;
			}
			
			DWORD dwStatItems = ::GetTickCount();

			pos = y->mysearch.GetHeadPosition();
			while (pos) {
				CStatSearch* pStatSearch = y->mysearch.GetAt(pos);
				
				if (pStatSearch) {
					if (pStatSearch->rtime.GetTime() > tLastStatsearch) {
						nNewStatSearch++;

						if (!sql.BindText(1, (pStatSearch->browser))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(2, (pStatSearch->client))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindInt(3, atoi(pStatSearch->foundcnt))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindInt(4, atoi(pStatSearch->haendlerid))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(5, (pStatSearch->kundennr))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(6, (pStatSearch->request))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindInt64(7, pStatSearch->rtime.GetTime())) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(8, (pStatSearch->searchword))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(9, (pStatSearch->sessionid))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(10, (pStatSearch->status))) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.BindText(11, (pStatSearch->type))) { AfxMessageBox(sql.GetLastSQLError()); return false; }

						if (!sql.Step()) { AfxMessageBox(sql.GetLastSQLError()); return false; }
						if (!sql.Reset()) { AfxMessageBox(sql.GetLastSQLError()); return false; }
					}
				}

				nDone++;
				int nProcess = (int)((float)nDone / (float)nTodo * 100.);
				if (nProcess > nLastProcess) {
					CString strProcess = "";
					strProcess.Format("Speichere Statistikdaten... (%d %%)", nProcess);
					pCUPDUPData->SetProgress(strProcess, nProcess);
				}
				nLastProcess = nProcess;

				y->mysearch.GetNext(pos);
			}	

			sql.Finalize();

			DWORD dwStatSearch = ::GetTickCount();

			// Auf n Monate begrenzen
			if (nLimit > 0) {
				CTime tNow = CTime::GetCurrentTime();
				CTimeSpan ts(nLimit, 0, 0, 0);
				CTime tMin = tNow - ts;

				__time64_t dMin = tMin.GetTime();
				CString strMin = "";
				strMin.Format("%u", dMin);

				pCUPDUPData->SetProgress("Lösche alte Statistikdaten... (1/2)", 100);
				if (!sql.Exec("DELETE FROM STATITEMS WHERE RTIME < " + strMin)) { AfxMessageBox(sql.GetLastSQLError()); return false; }

				pCUPDUPData->SetProgress("Lösche alte Statistikdaten... (2/2)", 100);
				if (!sql.Exec("DELETE FROM STATSEARCH WHERE RTIME < " + strMin)) { AfxMessageBox(sql.GetLastSQLError()); return false; }
			}

			DWORD dwStatDel = ::GetTickCount();

			if (!sql.Exec("END;")) {
				AfxMessageBox(sql.GetLastSQLError());
				return false;
			}

			DWORD dwEnd = ::GetTickCount();

			/*
				dwStart
				dwOpened
				dwGotMax1
				dwGotMax2
				dwStatItems
				dwStatSearch
				dwEnd
			*/

			TRACE("\n*** Onlinedaten einlesen abgeschlossen.\n");
			TRACE("   Open:       %7.02f s\n", (dwOpened - dwStart) / 1000.);
			TRACE("   MaxStat:    %7.02f s\n", (dwGotMax1 - dwOpened) / 1000.);
			TRACE("   MaxSearch:  %7.02f s\n", (dwGotMax2 - dwGotMax1) / 1000.);
			TRACE("   StatItems:  %7.02f s für %d Datensätze\n", (dwStatItems - dwGotMax2) / 1000., nNewStatItems);
			TRACE("   StatSearch: %7.02f s für %d Datensätze\n", (dwStatSearch - dwStatItems) / 1000., nNewStatSearch);
			TRACE("   Delold:     %7.02f s\n", (dwStatDel - dwStatSearch) / 1000., nNewStatSearch);
			TRACE("   EndTrans:   %7.02f s\n", (dwEnd - dwStatDel) / 1000.);
			TRACE("   Gesamt:     %7.02f s\n", (dwEnd - dwStart) / 1000.);

			/*CString debug = "";
			debug.Format("*** Onlinedaten einlesen abgeschlossen.\n   Open:       %7.02f s\n   MaxStat:    %7.02f s\n   MaxSearch:  %7.02f s\n   StatItems:  %7.02f s für %d Datensätze\n   StatSearch: %7.02f s für %d Datensätze\n   Delold:     %7.02f s\n   EndTrans:   %7.02f s\n   Gesamt:     %7.02f s\n",
					(dwOpened - dwStart) / 1000.,
					(dwGotMax1 - dwOpened) / 1000.,
					(dwGotMax2 - dwGotMax1) / 1000.,
					(dwStatItems - dwGotMax2) / 1000., nNewStatItems,
					(dwStatSearch - dwStatItems) / 1000., nNewStatSearch,
					(dwStatDel - dwStatSearch) / 1000.,
					(dwEnd - dwStatDel) / 1000.,
					(dwEnd - dwStart) / 1000.
				);
			pShop->myMsgBox(debug, 0, 99);*/
		} catch (CString err) {
			AfxMessageBox(err);
		}

	pCUPDUPData->SetProgress(_T("Fertig!"),100);	//Set Both Progress Text and Bar*/
	
	return true;	// Return true to indicate everything has completed successfully
}

// OnlineDaten einlesen
// nur ein StatObj
void CIstoolDoc::OnNewStat() 
{
	//DWORD dwS0 = ::GetTickCount();
	InvalidateSheets();
	//DWORD dwS1 = ::GetTickCount();
	BOOL bRes = FALSE;
	
	if (mystats.IsEmpty()) { 
		CStatObj* x = new CStatObj();
		bRes = x->Create(this);
		mystats.AddTail(x);
	}
	else { //aktualisieren
 		CStatObj* y = mystats.GetTail();

		bRes = y->Create(this);
	}

	//DWORD dwS2 = ::GetTickCount();

	//storeNewStatProc

	if (bRes) {
		CString strPath = GetSQLiteDBFile();
		int nLimitStats = -1;

		{
			CSQLite sql(strPath);
			// Timestamp des zuletzt eingetragenen Objektes auslesen
			CSQLite::dt_resultset rs;
			if (!sql.Select("SELECT MYVAL FROM SETTINGS WHERE MYKEY='LIMIT_STATS'", &rs)) {
				AfxMessageBox(sql.GetLastSQLError());
				return;
			}
			if (rs.rows.GetCount()) {
				nLimitStats = atoi(rs.rows[0]->GetAt(0));
			}

		}

		// Entweder -1 (keine Begrenzung) oder n (n Monate)
		if (nLimitStats) {
			void* CUPParams[4] = { &strPath, &mystats, &this->m_shop, &nLimitStats };
			CUPDialog dlg(AfxGetMainWnd()->GetSafeHwnd(), storeNewStatProc, &CUPParams, "Bitte warten...", TRUE /* Abbruch erlaubt? */);
			dlg.DoModal();
		}		
	}
	
	//DWORD dwS3 = ::GetTickCount();
	
	SetModifiedFlag(TRUE);
	UpdateAllViews(NULL);

	//DWORD dwS4 = ::GetTickCount();
		
	/*CString debug = "";
	debug.Format("   OUTER1: %7.02f s\n   OUTER2: %7.02f s\n   OUTER3: %7.02f s\n   OUTER4: %7.02f s\n   OUTERG: %7.02f s\n\n", 
			(dwS1-dwS0) / 1000.,
			(dwS2-dwS1) / 1000.,
			(dwS3-dwS2) / 1000.,
			(dwS4-dwS3) / 1000.,
			(dwS4-dwS0) / 1000.
		);

	m_shop.myMsgBox(debug, 0, 99);*/
}

void CIstoolDoc::OnUpdateNewStat(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (m_shop.m_destin)&& HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
// Einlesen im Lokalen Modus
//	pCmdUI->Enable(m_DocIsOpen &&  HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnHFaq() 
{
	CString doc = "http://www.shoppilot.de/service_faq_technisch.html";
	m_pHTMLView->navigate(doc);
	
}

void CIstoolDoc::OnHLizenzeingeben() 
{
	CLizenzDlg dlg;
	CString tmp = m_shop.WebServer;
	tmp.MakeLower();
	if (!tmp.Find("http://")) //http am Anfang
		tmp = tmp.Right(tmp.GetLength() -7);
	dlg.m_domain = tmp;
	dlg.m_lizenzschluessel = m_shop.LicenseKey;
	if (dlg.DoModal() == IDOK) {
		m_shop.LicenseKey = dlg.m_lizenzschluessel;
		CUtil::m_isdecode = FALSE; // noch nicht decodiert
	}
}

void CIstoolDoc::OnHlizenzkeyAnfordern() 
{
	CString doc = "http://www.shoppilot.de/cgi-bin/sp17/iboshop.cgi?show1300000710,0";
	m_pHTMLView->navigate(doc);
	
}

void CIstoolDoc::OnUpdateHLizenzeingeben(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnDelStat() 
{
	if (mystats.IsEmpty()) return;
	CStatObj* so = mystats.GetHead();
	if (so->mysitems.IsEmpty()) return;
	CString s;
	s.Format("%d",so->mysitems.GetCount());
	if (IDYES ==AfxMessageBox("Sind Sie sicher, dass Sie\n alle Statistikdaten (" + s 
		+ " Einträge)\n löschen wollen ?",
			MB_YESNO| MB_ICONQUESTION)) {
		CWaitCursor cur;
		
		// CStatItem's löschen
		POSITION i = so->mysitems.GetHeadPosition();
		while (i) {
			CStatItem* si = so->mysitems.GetAt(i);
			delete si;
			so->mysitems.GetNext(i);
		}
		so->mysitems.RemoveAll();

		// CStatUser's löschen
		while (so->myuser.GetSize()) delete so->myuser.RemoveHead();
		

		// Alle Listen löschen
		m_pMListView->m_StatView.deleteAllItems();
		m_pMListView->m_StatViewDownload.DeleteAllItems();
		m_pMListView->m_StatViewCustomer.deleteAllItems();
		m_pMListView->m_StatViewOrder.deleteAllItems();
		
		UpdateAllViews(NULL);
//		AfxMessageBox("Update Views",MB_YESNO);
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateDelStat(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
	
}

void CIstoolDoc::OnDelOrder() 
{
	if (mystats.IsEmpty()) return;
	CStatObj* so = mystats.GetHead();
	if (so->myorders.IsEmpty()) return;
	if (IDYES ==AfxMessageBox("Sind Sie sicher, dass Sie\n alle Aufträge löschen wollen ?",
			MB_YESNO| MB_ICONQUESTION)) {

		// Wenn im rechten View ein Auftrag angezeigt wird, 
		// müssen die Daten dort erst resettet werden
		CIstoolRVOrder *rv_order = (CIstoolRVOrder*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWORDER); 
		rv_order->ResetSheet();

		POSITION i = so->myorders.GetHeadPosition();
		while (i) {
			COrderItem* oi = so->myorders.GetAt(i);
			delete oi;
			so->myorders.GetNext(i);
		}
		so->myorders.RemoveAll();
		m_pMListView->m_StatViewOrder.deleteAllItems();
		UpdateAllViews(NULL);
		SetModifiedFlag(TRUE);
	}	
}

void CIstoolDoc::OnUpdateDelOrder(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnWaehrung() 
{
	CWaehrungenDlg dlg(&m_shop);
	if (dlg.DoModal() == IDOK) {
		CWaitCursor w;
		WriteCgi(m_shop.logotext);  //Aktualisieren
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateWaehrung(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnEditlist() 
{
	//CEditList dlg(this);
	//dlg.DoModal();
	CAListEditSheet sheet(this,"Listen bearbeiten");
	if (sheet.DoModal() == IDOK) {
		SetModifiedFlag();	
	}
}	

void CIstoolDoc::OnUpdateEditlist(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
	
}

void CIstoolDoc::OnFileImport() 
{
	InvalidateSheets();
	FileImport dlg(this);
	if (dlg.DoModal() == IDOK) {
		InitDataLinks();
		WriteCgi(m_shop.logotext);	// das erste CGI für Schnellansicht erzeugen
		m_DocIsOpen=TRUE;
		UpdateAllViews(NULL);
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateFileImport(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && !m_is_ep_basic && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnProjeigen() 
{
	CProjekteigenschaften dlg(this);
	dlg.DoModal();
}

void CIstoolDoc::OnUpdateProjeigen(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

/*
void CIstoolDoc::OnSprache() 
{
	CSprache dlg(this);
	if (dlg.DoModal() == IDOK) {
		

	}
}*/

/*
void CIstoolDoc::OnUpdateSprache(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}*/

void CIstoolDoc::OnShopdatenExportAuftrag() 
{
	if (mystats.IsEmpty()) return;
	CStatObj* y = mystats.GetTail();
	y->ExportAuftrag(this);
}

void CIstoolDoc::OnShopdatenExportStatistik() 
{
	if (mystats.IsEmpty()) return;
	CStatObj* y = mystats.GetTail();
	y->ExportStatistik(this);
}

void CIstoolDoc::OnUpdateShopdatenExportAuftrag(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnUpdateShopdatenExportStatistik(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}


void CIstoolDoc::OnDateiImportdatenbankImport() 
{
// zusatzinfos in m_shop.m_cat_import_mode
#define IMPORT_MODE_MASK 255 // untersten 8 bit
#define IMPORT_MODE_VARIANTENIMPORT 256 // bit 9
#define IMPORT_MODE_NVERKNPFLOESCHEN 512 // bit 10
#define IMPORT_MODE_VERKNPFAUTO 1024 // bit 11
#define IMPORT_MODE_ORDERBYIMPORT 2048 // bit 12
#define IMPORT_MODE_ADDROOT 4096 // bit 13


	InvalidateSheets();

	od_tabselect dlg(this);
	dlg.m_art =	 m_shop.od_table_artikel;
	dlg.m_kat =	 m_shop.od_table_seiten;
	dlg.m_lis =	 m_shop.od_table_listen;
	dlg.m_db_name = m_shop.od_database;
	dlg.m_loeschen = m_shop.artikel_bei_import_loeschen;
	dlg.m_radio = m_shop.m_cat_import_mode  & IMPORT_MODE_MASK;
	dlg.m_variantenimport = ((m_shop.m_cat_import_mode & IMPORT_MODE_VARIANTENIMPORT) > 0);
	dlg.m_nverknpfloeschen = ((m_shop.m_cat_import_mode & IMPORT_MODE_NVERKNPFLOESCHEN) > 0);
	dlg.m_verknpfauto = ((m_shop.m_cat_import_mode & IMPORT_MODE_VERKNPFAUTO) > 0);
	dlg.m_orderbyimport = ((m_shop.m_cat_import_mode & IMPORT_MODE_ORDERBYIMPORT) > 0);
	dlg.m_addroot = ((m_shop.m_cat_import_mode & IMPORT_MODE_ADDROOT) > 0);

	dlg.m_izu = m_shop.m_zeilenumbruch;

	int result = dlg.DoModal();
	if ((result == IDOK) || (result == IDIMPORT_DONE)) {
		m_shop.od_table_artikel = dlg.m_art;
		m_shop.od_table_seiten  = dlg.m_kat;
		m_shop.od_table_listen  = dlg.m_lis;
		m_shop.od_database = dlg.m_db_name;
		m_shop.artikel_bei_import_loeschen = dlg.m_loeschen;
		m_shop.m_cat_import_mode = dlg.m_radio;
		if (dlg.m_variantenimport) 
			m_shop.m_cat_import_mode += IMPORT_MODE_VARIANTENIMPORT;
		if (dlg.m_nverknpfloeschen) 
			m_shop.m_cat_import_mode += IMPORT_MODE_NVERKNPFLOESCHEN;
		if (dlg.m_verknpfauto) 
			m_shop.m_cat_import_mode += IMPORT_MODE_VERKNPFAUTO;
		if (dlg.m_orderbyimport) 
			m_shop.m_cat_import_mode += IMPORT_MODE_ORDERBYIMPORT;
		if (dlg.m_addroot) 
			m_shop.m_cat_import_mode += IMPORT_MODE_ADDROOT;

		m_shop.m_zeilenumbruch = dlg.m_izu;
		if (result == IDIMPORT_DONE) {
			pMFRAME->inactivate_sheet_views();
			ReadjustSubkatalog(); // Andernfalls scheint die itemexroot-Verpointerung nicht so ganz zu stimmen
			InitDataLinks();
			WriteCgi(m_shop.logotext);	// das erste CGI für Schnellansicht erzeugen
			m_DocIsOpen=TRUE;
			UpdateAllViews(NULL);
		}
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnDateiImportdatenbankImport_User() 
{
	InvalidateSheets();

	od_tabselect_user dlg(this);
	dlg.m_userrec =	 m_shop.od_table_userrec;
	dlg.m_db_name =  m_shop.od_database;
	dlg.m_radio   =  m_shop.m_user_import_mode;
	dlg.m_izu  =	 m_shop.m_zeilenumbruch;
	int result = dlg.DoModal();
	if ((result == IDOK) || (result == IDIMPORT_DONE)) {
		m_shop.od_table_userrec = dlg.m_userrec;
		m_shop.od_database = dlg.m_db_name;
		m_shop.m_user_import_mode = dlg.m_radio; 
		m_shop.m_zeilenumbruch = dlg.m_izu;
		if (result == IDIMPORT_DONE) {
			m_DocIsOpen=TRUE;
			UpdateAllViews(NULL);
		}
		SetModifiedFlag(TRUE);
	}
}


void CIstoolDoc::OnDateiImportdatenbankImport_Address() 
{
	InvalidateSheets();

	od_tabselect_address dlg(this);
	dlg.m_addressrec =	 m_shop.od_table_addressrec;
	dlg.m_db_name =  m_shop.od_database;
	dlg.m_radio   =  m_shop.m_address_import_mode;
	dlg.m_izu  =	 m_shop.m_zeilenumbruch;
	int result = dlg.DoModal();
	if ((result == IDOK) || (result == IDIMPORT_DONE)) {
		m_shop.od_table_addressrec = dlg.m_addressrec;
		m_shop.od_database = dlg.m_db_name;
		m_shop.m_address_import_mode = dlg.m_radio; 
		m_shop.m_zeilenumbruch = dlg.m_izu;
		if (result == IDIMPORT_DONE) {
			m_DocIsOpen=TRUE;
			UpdateAllViews(NULL);
		}
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnDateiImportdatenbankImport_Kip() 
{
	InvalidateSheets();

	od_tabselect_kip dlg(this);
	dlg.m_kiprec =	 m_shop.od_table_kiprec;
	dlg.m_db_name =  m_shop.od_database;
	dlg.m_radio   =  m_shop.m_kip_import_mode;
	dlg.m_izu  =	 m_shop.m_zeilenumbruch;
	int result = dlg.DoModal();
	if ((result == IDOK) || (result == IDIMPORT_DONE)) {
		m_shop.od_table_kiprec = dlg.m_kiprec;
		m_shop.od_database = dlg.m_db_name;
		m_shop.m_kip_import_mode = dlg.m_radio; 
		m_shop.m_zeilenumbruch = dlg.m_izu;
		if (result == IDIMPORT_DONE) {
			m_DocIsOpen=TRUE;
			UpdateAllViews(NULL);
		}
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateDateiImportausdatenbankImport_Kip(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen && !m_is_ep_basic && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnDateiSubkatImport() 
{

	InvalidateSheets();

	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	CSubCatalog* subcat = (CSubCatalog*) d->GetSubCatPtr();
	if (subcat) {
		od_tabselect_subcat dlg(this,subcat);
		dlg.m_subcattab = subcat->od_table_subcat;
		dlg.m_db_name =  m_shop.od_database;
		dlg.m_radio = subcat->m_subcat_import_mode;
		dlg.m_izu = subcat->m_zeilenumbruch;

		dlg.m_subcattab_pages = subcat->od_table_subcat_pages;
		dlg.m_radio_pages = subcat->m_subcat_pages_import_mode;

		int result = dlg.DoModal();
		if ((result == IDOK) || (result == IDIMPORT_DONE)) {
			subcat->m_subcat_import_mode = dlg.m_radio;
			subcat->od_table_subcat = dlg.m_subcattab;
			subcat->m_subcat_import_mode = dlg.m_radio;
			subcat->m_zeilenumbruch = dlg.m_izu;

			subcat->od_table_subcat_pages = dlg.m_subcattab_pages;
			subcat->m_subcat_pages_import_mode = dlg.m_radio_pages;

			if (result == IDIMPORT_DONE) {
				UpdateAllViews(NULL);
			}
			SetModifiedFlag(TRUE);
		}
	}
}



void CIstoolDoc::OnDateiImportdatenbankImport_Auftrag()
{
	InvalidateSheets();

	od_tabselect_order dlg(this);
	dlg.m_order =	 m_shop.od_table_order;
	dlg.m_opos =	 m_shop.od_table_opos;
	dlg.m_db_name = m_shop.od_database;
	dlg.m_radio = m_shop.m_order_import_mode;
	dlg.m_izu = m_shop.m_zeilenumbruch; 

	int result = dlg.DoModal();
	if ((result == IDOK) || (result == IDIMPORT_DONE)) {
		m_shop.od_table_order = dlg.m_order;
		m_shop.od_table_opos  = dlg.m_opos;
		m_shop.od_database = dlg.m_db_name;
		m_shop.m_order_import_mode = dlg.m_radio;
		m_shop.m_zeilenumbruch = dlg.m_izu;
		if (result == IDIMPORT_DONE) {
			UpdateAllViews(NULL);
		}
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateDateiSubkatImport(CCmdUI* pCmdUI) {
	CSubCatalog* subcat = GetCurrentSubcat();
	pCmdUI->Enable((subcat==NULL ? false : true) && !m_is_ep_basic  && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}


void CIstoolDoc::OnUpdateDateiSubkatLoeschen(CCmdUI* pCmdUI) {
	CSubCatalog* subcat = GetCurrentSubcat();
	pCmdUI->Enable((subcat==NULL ? false : true)  && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnUpdateDateiImportdatenbankImport(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && !m_is_ep_basic && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnUpdateDateiImportdatenbankImport_User(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && !m_is_ep_basic && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnUpdateDateiImportdatenbankImport_Address(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && !m_is_ep_basic && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnUpdateDateiImportdatenbankImport_Auftrag(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && !m_is_ep_basic && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnDateiImportdatenbankNeuedatenquelle() 
{
	CDBDef Database;
	if (Database.Open(NULL,FALSE,TRUE)) {
			m_shop.od_database = Database.GetConnectEx();
			//AfxTrace("db=%s\n", m_shop.od_database);
	}
	Database.Close();
}

void CIstoolDoc::OnUpdateDateiImportdatenbankNeuedatenquelle(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && !m_is_ep_basic && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}


void CIstoolDoc::OnBearbeitenEinstellung() 
{
	COptionTree EinstSheet(this);
	if (EinstSheet.DoModal(OP_SONSTIGE) == IDOK) {

	}
}

void CIstoolDoc::OnUpdateBearbeitenEinstellung(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnProjektLogo() 
{

	COptionTree sheet(this);
	if (sheet.DoModal(OP_PROJEKT) == IDOK) {
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateProjektLogo(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));	
}

void CIstoolDoc::OnDateiNeueslayout() 
{
	NeuesLayoutDlg dlg(this);
	if (dlg.DoModal() == IDOK) {
		UpdateAllViews(NULL);
	}	
}

void CIstoolDoc::OnUpdateDateiNeueslayout(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));	
}

BOOL CIstoolDoc::myfilesaveas()
{
	return DoSave(NULL);
}

void CIstoolDoc::UpdateLinkData()
{
	POSITION i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		if (it->GetLink()){
			CItem *si = FindSourceItem(it);
			CString str = (CString)"Artikel" + si->GetIdNr() + "\n";
			int i = AfxMessageBox(str,MB_ICONEXCLAMATION|MB_YESNO);
			if (i == IDYES) {
				// Eigenschaften kopieren
			}
		} 	
		myitems.GetNext(i);
	}
}

//Items suchen die Quelle eines Links sind
CItem* CIstoolDoc::FindSourceItem(CItem *ti)
{
	POSITION i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		if ((strcmp(it->GetIdNr(),ti->GetIdNr()) == 0) && !it->GetLink()){
			return(it);
		} 	
		myitems.GetNext(i);
	}
	return NULL;
}

void CIstoolDoc::OnIdErstellenLive() 
{
	// Neu seit: HTMLEditor
	pMFRAME->SetFocus();
	
	// Ende neu
	if (OnCommonWebsite(TRUE)) {
		CString doc = m_shop.GetStartupString(m_shop.lv_index_datei, m_shop.lv_logoff, atoi(m_shop.lv_haendler));

#ifdef _DEBUG
		AfxMessageBox(doc);
#endif
		// Durch setzten des Flags wird -nachedem die Seite geladen wurde-
		// ein Refresh durchgeführt, der dem mittels Strg+F5 entspricht!
		m_pHTMLView->bFullRefresh = TRUE;
		m_pHTMLView->navigate(doc);
	}
	pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
}

void CIstoolDoc::OnUpdateIdErstellenLive(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (!m_shop.m_destin) && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnShopdatenExportSuch() 
{
	if (mystats.IsEmpty()) return;
	CStatObj* y = mystats.GetTail();
	y->ExportSuch(this);
}

void CIstoolDoc::OnUpdateShopdatenExportSuch(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnDelSearch() 
{
	if (mystats.IsEmpty()) return;
	CStatObj* so = mystats.GetHead();
	if (so->mysearch.IsEmpty()) return;
	CString s;
	s.Format("%d",so->mysearch.GetCount());
	if (IDYES ==AfxMessageBox("Sind Sie sicher, dass Sie\n alle Suchdaten (" + s 
		+ " Einträge)\n löschen wollen ?",
			MB_YESNO| MB_ICONQUESTION)) {
		CWaitCursor cur;
		POSITION i = so->mysearch.GetHeadPosition();
		while (i) {
			CStatSearch *si = so->mysearch.GetAt(i);
			delete si;
			so->mysearch.GetNext(i);
		}
		so->mysearch.RemoveAll();

		// Liste aktualisieren
		m_pMListView->m_StatViewSearch.deleteAllItems();
		
		UpdateAllViews(NULL);
		SetModifiedFlag(TRUE);
	}

}

void CIstoolDoc::OnUpdateDelSearch(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnUpdateStartBrowser(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));	
}

void CIstoolDoc::OnStartBrowser() 
{
	CString cmd = CUtil::GetHTMLBrowser();
	CString url = m_pHTMLView->GetLocationURL();  
	CUtil::StartProgram(cmd, "", url);
}

void CIstoolDoc::OnErstellenDatenbank() 
{
	if (m_shop.online_daten_einlesen) {
		OnNewStat();
	}
	CDatenbankErstellen dlg(this,&m_shop.m_db_name,m_shop.db_vend);
	dlg.m_sqlfile = m_shop.m_sqlscript;
	if (dlg.DoModal() == IDOK) {;
		DelReset(); // Del Statements löschen
		m_shop.LastSaved = 0;
		SetModifiedFlag(TRUE);
		m_shop.resetDatenbankschema_veraendert_remote();
	}	
	m_shop.m_sqlscript = dlg.m_sqlfile;
}


void CIstoolDoc::DelReset() {
	POSITION p1,p2;
	p1 = CDelItem::mydellist.GetHeadPosition();
    while (p1) {
		CDelItem *i = CDelItem::mydellist.GetAt(p1);
		p2 = p1;
		i->remote = 0;
		CDelItem::mydellist.GetNext(p1);
		if (!i->local) {
			CDelItem::mydellist.RemoveAt(p2);
			delete i;
		}
	}
	p1 = CDelItemEx::mydellist.GetHeadPosition();
    while (p1) {
		CDelItemEx *i = CDelItemEx::mydellist.GetAt(p1);
		p2 = p1;
		i->remote = 0;
		CDelItemEx::mydellist.GetNext(p1);
		if (!i->local) {
			CDelItemEx::mydellist.RemoveAt(p2);
			delete i;
		}
	}
	p1 = CDelSItem::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelSItem *i = CDelSItem::mydellist.GetAt(p1);
		i->remote = 0;
 		p2 = p1;
		CDelSItem::mydellist.GetNext(p1);
		if (!i->local) {
			CDelSItem::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelSItemEx::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelSItemEx *i = CDelSItemEx::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelSItemEx::mydellist.GetNext(p1);
		if (!i->local) {
			CDelSItemEx::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelUser::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelUser *i = CDelUser::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelUser::mydellist.GetNext(p1);
		if (!i->local) {
			CDelUser::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelKip::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelKip *i = CDelKip::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelKip::mydellist.GetNext(p1);
		if (!i->local) {
			CDelKip::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelAddress::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelAddress *i = CDelAddress::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelAddress::mydellist.GetNext(p1);
		if (!i->local) {
			CDelAddress::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelFormObj::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelFormObj *i = CDelFormObj::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelFormObj::mydellist.GetNext(p1);
		if (!i->local) {
			CDelFormObj::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelHaendler::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelHaendler *i = CDelHaendler::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelHaendler::mydellist.GetNext(p1);
		if (!i->local) {
			CDelHaendler::mydellist.RemoveAt(p2);
			delete i;
		}	
	}

	p1 = CDelAufschlag::mydellist.GetHeadPosition();
	while (p1) 
	{
	CDelAufschlag *i = CDelAufschlag::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelAufschlag::mydellist.GetNext(p1);
		if (!i->local) {
			CDelAufschlag::mydellist.RemoveAt(p2);
			delete i;
		}	
	}

	p1 = CDelOrderItem::mydellist.GetHeadPosition();
	while (p1) 
	{
	CDelOrderItem *i = CDelOrderItem::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelOrderItem::mydellist.GetNext(p1);
		if (!i->local) {
			CDelOrderItem::mydellist.RemoveAt(p2);
			delete i;
		}	
	}

	p1 = CDelHaendlerAufschlag::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelHaendlerAufschlag *i = CDelHaendlerAufschlag::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelHaendlerAufschlag::mydellist.GetNext(p1);
		if (!i->local) {
			CDelHaendlerAufschlag::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelPage::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelPage *i = CDelPage::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelPage::mydellist.GetNext(p1);
		if (!i->local) {
			CDelPage::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelPageEx::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelPageEx *i = CDelPageEx::mydellist.GetAt(p1);
		i->remote = 0;
		p2 = p1;
		CDelPageEx::mydellist.GetNext(p1);
		if (!i->local) {
			CDelPageEx::mydellist.RemoveAt(p2);
			delete i;
		}	
	}
	p1 = CDelSynonym::mydellist.GetHeadPosition();
	while(p1)
	{
		CDelSynonym *i = CDelSynonym::mydellist.GetAt(p1);
		i->remote = 0;
		p2 =p1;
		CDelSynonym::mydellist.GetNext(p1);
		if (!i->local)
		{
			CDelSynonym::mydellist.RemoveAt(p2);
			delete i;
		}
	}

	p1 = myDelAListList.GetHeadPosition();
	while(p1)
	{
		CDelAList *i = myDelAListList.GetAt(p1);
		i->remote = 0;
		p2 =p1;
		myDelAListList.GetNext(p1);
		if (!i->local)
		{
			myDelAListList.RemoveAt(p2);
			delete i;
		}
	}
	SetModifiedFlag(TRUE);
}

void CIstoolDoc::DelResetLokal() {
	POSITION p1,p2;
	p1 = CDelItem::mydellist.GetHeadPosition();
    while (p1) {
		CDelItem *ix = CDelItem::mydellist.GetAt(p1);
		p2 = p1;
		ix->local = 0;
		CDelItem::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelItem::mydellist.RemoveAt(p2);
			delete ix;
		}
	}
	p1 = CDelItemEx::mydellist.GetHeadPosition();
    while (p1) {
		CDelItemEx *ix = CDelItemEx::mydellist.GetAt(p1);
		p2 = p1;
		ix->local = 0;
		CDelItemEx::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelItemEx::mydellist.RemoveAt(p2);
			delete ix;
		}
	}
	p1 = CDelSItem::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelSItem *ix = CDelSItem::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelSItem::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelSItem::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}

	p1 = CDelSItemEx::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelSItemEx *ix = CDelSItemEx::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelSItemEx::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelSItemEx::mydellist.RemoveAt(p2);
			delete ix;
		}	
	} 
	p1 = CDelUser::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelUser *ix = CDelUser::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelUser::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelUser::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelKip::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelKip *ix = CDelKip::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		 CDelKip::mydellist.GetNext(p1);
		if (!ix->remote) {
			 CDelKip::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelAddress::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelAddress *ix = CDelAddress::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelAddress::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelAddress::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelFormObj::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelFormObj *ix = CDelFormObj::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelFormObj::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelFormObj::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelHaendler::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelHaendler *ix = CDelHaendler::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelHaendler::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelHaendler::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelAufschlag::mydellist.GetHeadPosition();
	while (p1) 
	{
	CDelAufschlag *ix = CDelAufschlag::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelAufschlag::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelAufschlag::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}

	p1 = CDelOrderItem::mydellist.GetHeadPosition();
	while (p1) 
	{
	CDelOrderItem *ix = CDelOrderItem::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelOrderItem::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelOrderItem::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}

	p1 = CDelHaendlerAufschlag::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelHaendlerAufschlag *ix = CDelHaendlerAufschlag::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelHaendlerAufschlag::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelHaendlerAufschlag::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelPage::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelPage *ix = CDelPage::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelPage::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelPage::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelPageEx::mydellist.GetHeadPosition();
	while (p1) 
	{
		CDelPageEx *ix = CDelPageEx::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelPageEx::mydellist.GetNext(p1);
		if (!ix->remote) {
			CDelPageEx::mydellist.RemoveAt(p2);
			delete ix;
		}	
	}
	p1 = CDelSynonym::mydellist.GetHeadPosition();
	while (p1)
	{
		CDelSynonym *ix = CDelSynonym::mydellist.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		CDelSynonym::mydellist.GetNext(p1);
		if (!ix->remote)
		{
			CDelSynonym::mydellist.RemoveAt(p2);
			delete ix;
		}
	}

	p1 = myDelAListList.GetHeadPosition();
	while (p1)
	{
		CDelAList *ix = myDelAListList.GetAt(p1);
		ix->local = 0;
		p2 = p1;
		myDelAListList.GetNext(p1);
		if (!ix->remote)
		{
			myDelAListList.RemoveAt(p2);
			delete ix;
		}
	}


}

void CIstoolDoc::OnUpdateErstellenDatenbank(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (m_shop.m_destin) && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnErstellenDatenbankLokal() 
{
	CDatenbankErstellen dlg(this,&m_shop.m_loc_db_name,m_shop.db_loc_vend);
	dlg.m_sqlfile = m_shop.m_sqlscript;
	if (dlg.DoModal() == IDOK) {;
		m_shop.LastSavedLoc = 0;
		DelResetLokal(); // Del Statements löschen
		SetModifiedFlag(TRUE);
		m_shop.resetDatenbankschema_veraendert_local();
	}	
	m_shop.m_sqlscript = dlg.m_sqlfile;
}

void CIstoolDoc::OnUpdateErstellenDatenbankLokal(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (!m_shop.m_destin) && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));	
}

void CIstoolDoc::OnDatenbankOptionen() 
{
	COptionTree	dlg(this);
	
	if (dlg.DoModal(OP_DATENBANK) == IDOK) {
		SetModifiedFlag(TRUE);
	}	
}

void CIstoolDoc::OnUpdateDatenbankOptionen(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));	
}


void CIstoolDoc::ReadjustSubkatalog() { //richtige Reihenfolge erzwingen

	CSubCatalog* subcat = GetCurrentSubcat();
	if (!subcat) return;
	
	int subcount = mysubcatalogs.GetCount();

	POSITION p = myitems.GetHeadPosition();
	while (p) {
		CItem* it = myitems.GetAt(p);
		CItemEx* nextex = it->itemexroot;
		CItemEx* new_nextex = NULL;
//		if (it->GetLink()) goto nextitem;
		int k = 0;
		while (nextex && (k < subcount)) { // an den Anfang setzen
			new_nextex =  nextex->next;
			if (nextex->subcatid == subcat->subcatid) {
				if (nextex != it->itemexroot) { //steht schon vorne ?
					if (nextex->prev) 
						nextex->prev->next = nextex->next; // ausketten
					if (nextex->next) 
						nextex->next->prev = nextex->prev; // ausketten
					// einketten
					nextex->prev = NULL;
					nextex->next = it->itemexroot;
					nextex->next->prev = nextex;
					it->itemexroot = nextex;
				}
			}
			nextex = new_nextex;
			++k;
		}
//nextitem:
		myitems.GetNext(p);
	}


	p = mypages.GetHeadPosition();
	while (p) {
		CPage* pg = mypages.GetAt(p);
		CPageEx* nextex = pg->pageexroot;
		CPageEx* new_nextex = NULL;
		int k = 0;
		while ( nextex && (k < subcount)) { // an den Anfang setzen
			new_nextex =  nextex->next;
			if (nextex->subcatid == subcat->subcatid) {
				if (nextex != pg->pageexroot) { //steht schon vorne ?
					if (nextex->prev) 
						nextex->prev->next = nextex->next; // ausketten
					if (nextex->next) 
						nextex->next->prev = nextex->prev; // ausketten
					// einketten
					nextex->prev = NULL;
					nextex->next = pg->pageexroot;
					nextex->next->prev = nextex;
					pg->pageexroot = nextex;
				}
			}
			nextex = new_nextex;
			++k;
		}
		mypages.GetNext(p);
	}

	p = mysubitems.GetHeadPosition();
	while (p) {
		CSubItem* su = mysubitems.GetAt(p);
		CSubItemEx* nextex = su->subitemexroot;
		CSubItemEx* new_nextex = NULL;
		int k = 0;
		while (nextex && (k < subcount)) { // an den Anfang setzen
			new_nextex =  nextex->next;
			if (nextex->subcatid == subcat->subcatid) {
				if (nextex != su->subitemexroot) { //steht schon vorne ?
					if (nextex->prev) 
						nextex->prev->next = nextex->next; // ausketten
					if (nextex->next) 
						nextex->next->prev = nextex->prev; // ausketten
					// einketten
					nextex->prev = NULL;
					nextex->next = su->subitemexroot;
					nextex->next->prev = nextex;
					su->subitemexroot = nextex;
				}
			}
			nextex = new_nextex;
			++k;
		}
		mysubitems.GetNext(p);
	}
}

void CIstoolDoc::OnSelchangeSubkatalog() 
{
	// Einlesen der Selektionen und Anzeigen
	CSelObCache c(this);
	// Abspeichern der aktuellen Daten
	c.SaveSheets();
	ReadjustSubkatalog();
	// Neu darstellen und alle Daten wiederherstellen
	UpdateAllViews(NULL, 0, (CObject*)&c);
}

void CIstoolDoc::OnDateiSubkatalogLoeschen() 
{
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	CSubCatalog* subcat = (CSubCatalog*) d->GetSubCatPtr();
	if (!subcat) return;
	int scatId = subcat->subcatid;
	if (AfxMessageBox("Sind Sie sicher, dass Sie den Subkatalog \"" + subcat->name +
					"\" löschen wollen",MB_YESNO | MB_ICONQUESTION) != IDYES) return;

	POSITION p = myitems.GetHeadPosition();
	while (p) {
		CItem* it = myitems.GetAt(p);
		CItemEx* nextex = it->itemexroot; 
		nextex->Delete(&(it->itemexroot),it->GetIdNr(),it->GetPageRef());
		delete nextex;
		myitems.GetNext(p);
	}

	p = mypages.GetHeadPosition();
	while (p) {
		CPage* pg = mypages.GetAt(p);
		CPageEx* nextex = pg->pageexroot;
		if (nextex) {  nextex->Delete(&(pg->pageexroot),pg->GetIdNr());
					   delete nextex;
					}
		mypages.GetNext(p);
	}

	p = mysubitems.GetHeadPosition();
	while (p) {
		CSubItem* si = mysubitems.GetAt(p);
		CSubItemEx* nextex = si->subitemexroot;
		nextex->Delete(&(si->subitemexroot),si->GetIdNr());
		delete nextex;
		mysubitems.GetNext(p);
	}
	
	d->RemoveSubcat((void*) subcat);

	p = mysubcatalogs.Find(subcat);
	delete subcat;
	subcat = NULL;
	mysubcatalogs.RemoveAt(p);
	p = myitems.GetHeadPosition();
	if (p) {
		CItem* it =  myitems.GetAt(p);
		// nächsten Subcat selektieren
		if (it->itemexroot) { 
			p = mysubcatalogs.GetHeadPosition();
			while (p) {
				CSubCatalog* s = mysubcatalogs.GetAt(p);
				if (s->subcatid == it->itemexroot->subcatid) {
					 d->SetSelect((void*) s);
					 break;
				}
				mysubcatalogs.GetNext(p);
			}
		}
	}

	p = myhaendlerlist.GetHeadPosition();
	while(p) {
		CHaendlerData* hl = myhaendlerlist.GetAt(p);
		for (int i = 0; i < hl->subcatids.GetCount(); ++i) {
			if (hl->subcatids[i] == scatId) {
				hl->subcatids.RemoveAt(i);
				break;
			}
		}
		myhaendlerlist.GetNext(p);
	}

	SetModifiedFlag(TRUE);
	UpdateAllViews(NULL);
}


void CIstoolDoc::OnDateiSubkatalogUmbenenne() 
{
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	CSubCatalog* subcat = (CSubCatalog*) d->GetSubCatPtr();
	if (!subcat) return;

	CSubCatalogNeuDlg dlg(this,subcat,"Subkatalog ändern");
	dlg.m_name = subcat->name;
	dlg.m_auto_active_newitem = subcat->auto_active_newitem;
	dlg.m_auto_hide_page = subcat->auto_hide_page;
	dlg.m_auto_active_newpage = subcat->auto_active_newpage;

	if (dlg.DoModal() != IDOK) return; 

	// Prüfen, ob Name und Sprache frei
	CString lang, name;
	lang = dlg.m_strSprache;
	name = dlg.m_name;
	// Auf Eindeutigkeit nur prüfen, wenn Name oder Sprache geändert wurden
	if ((lang != subcat->langname) || (name != subcat->name)) {
		POSITION pos = mysubcatalogs.GetHeadPosition();
		while (pos) {
			CSubCatalog* sub = mysubcatalogs.GetAt(pos);
			// Fehler wenn SC-Name mehrfach verwendet wird!
			if ((sub->name == name) && (sub->langname == lang))
			{
				m_shop.myMsgBox("Subkatalog:" + sub->name + "\nSpache: " + sub->langname + "\nexistiert schon!");
				return;
			}
			mysubcatalogs.GetNext(pos);
		}
	}

	subcat->name = name;
	subcat->langname = lang;
	subcat->auto_active_newitem = dlg.m_auto_active_newitem;
	subcat->auto_hide_page = dlg.m_auto_hide_page;
	subcat->auto_active_newpage = dlg.m_auto_active_newpage;

	UpdateSubcatOptions();
	d->RenameSubcat(subcat);
	SetModifiedFlag(TRUE);
	UpdateAllViews(NULL);

}

// Wenn Subcat übergeben wird, muss langname gültig sein!
BOOL CIstoolDoc::SubkatNeu(CSubCatalog* pSCat, CString strSubcatname, CString langname,
						   BOOL auto_active_newitem, BOOL auto_active_newpage, 
						   BOOL auto_hide_page, BOOL hide_pages_and_items) {
    if (mysubcatalogs.GetCount() >= CUtil::LicenseGetSubCats(m_shop.WebServer,m_shop.LicenseKey))  {
		// Bis 5 ist ok für offline
		if (mysubcatalogs.GetCount() >= 5) {
			CUtil::ShowInvalidLicense("LE1004");
			return FALSE;
		}
	}
	
	if (!pSCat) 
	{
		if (strSubcatname.IsEmpty()) return FALSE;
		if (langname.IsEmpty()) return FALSE;
		pSCat = new CSubCatalog();
		// Würde sonst über den Dialog gesetzt werden
		// Standardmässig ersten Eintrag nehmen...
		//if (langname.IsEmpty()) langname = Cpilotini::GetProjectProfileString("language","lang1");
		pSCat->langname = langname;
		// Subcat-Name muss gesetzt sein!
		VERIFY(strSubcatname.GetLength());
		pSCat->name		= strSubcatname;
		pSCat->auto_active_newitem = auto_active_newitem;
		pSCat->auto_active_newpage = auto_active_newpage;
		//pSCat->auto_active_newpage = auto_hide_page;
		pSCat->auto_hide_page = auto_hide_page;
	}

	// neue Subcat id als Maximum bestimmen
	POSITION i = mysubcatalogs.GetHeadPosition();
	BOOL bNameOK = TRUE;
	int maxid = 0;
	while (i) {
		CSubCatalog* sub = mysubcatalogs.GetAt(i);
		if (maxid < sub->subcatid) { //Subcat als Identifikation
			maxid = sub->subcatid; }
		// Fehler wenn SC-Name mehrfach verwendet wird!
		if ((sub->name == pSCat->name) && (sub->langname == pSCat->langname))
		{
			delete pSCat;
			m_shop.myMsgBox("Subkatalog:" + sub->name + "\nSpache: " + sub->langname + "\nexistiert schon!");
			return FALSE;
		}
		mysubcatalogs.GetNext(i);
	}

	
	++maxid;
	pSCat->subcatid = maxid;
	mysubcatalogs.AddTail(pSCat);


	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	CString nr;
	nr.Format("%2d - %s (%s)",pSCat->subcatid,pSCat->name,pSCat->langname);
	d->insertCombo((void*)pSCat,nr);
	// für alle Pages und Items Ex Hinzufügen
	i = myitems.GetHeadPosition();
	while (i) {
		CItem* it = myitems.GetAt(i);
		CItemEx* ex = new CItemEx(&(it->itemexroot));
		ex->subcatid = maxid; //Identifikation
		if (hide_pages_and_items) ex->hidden = TRUE;
		myitems.GetNext(i);
	}
	POSITION p = mypages.GetHeadPosition();
	while (p) {
		CPage* pg = mypages.GetAt(p);
		CPageEx* ex = new CPageEx(&(pg->pageexroot));
		//sollen auf jeden Fall sichtbar sein
		if ((pg->GetType() == CPage::DPT_CART) ||
			(pg->GetType() == CPage::DPT_MESSAGE) ||
			(pg->GetType() == CPage::DPT_SEARCH))
		{
		     ex->Sethidden(FALSE,pg->GetIdNr());
		}
		if (hide_pages_and_items) ex->SethiddenInstall(TRUE); 
		ex->subcatid = maxid; //Identifikation

		// Benutzerdefinierte Felder für Subkatalog eintragen
		POSITION b = CPage::extra_attrib_name.GetHeadPosition();
		while (b) { 
			CCatAttribName *an = CPage::extra_attrib_name.GetAt(b);
			CCatAttribData *ad	= new CCatAttribData(an);
			ad->np =an;
			pg->pageexroot->extra_attrib_data.AddTail(ad); //geändert Schulz
			CPage::extra_attrib_name.GetNext(b);
		}
		mypages.GetNext(p);
	}

	p = mysubitems.GetHeadPosition();
	while (p) {
		CSubItem* si = mysubitems.GetAt(p);
		CSubItemEx* ex = new CSubItemEx(&(si->subitemexroot));
		ex->subcatid = maxid; //Identifikation
		mysubitems.GetNext(p);
	}

	// Benutzerdefinierten datenfelder hinzufügen
	i = myitems.GetHeadPosition();
	while(i) {
 		CItem *it = myitems.GetAt(i);
		CItemEx* ie = it->itemexroot;
		POSITION pan = CItemEx::extra_attrib_name.GetHeadPosition();
		while (pan) {
			CCatAttribName *an = CItem::extra_attrib_name.GetAt(pan);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				CCatAttribData *ad	= new CCatAttribData(an);
				ad->np =an;
				ie->extra_attrib_data.AddTail(ad); //geändert Schulz
			}
			CItem::extra_attrib_name.GetNext(pan);
		}
		myitems.GetNext(i);
	}


	// Benutzerdefinierte Felder für Subkatalog eintragen
	POSITION a = CItemEx::extra_attrib_name.GetHeadPosition();
	while (a) { 
		CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(a);
		od_selected_attrib* pnew = new od_selected_attrib;
	    pnew->description = an->name;
		pSCat->subcat_extra_attribs.AddTail(pnew);
		CItemEx::extra_attrib_name.GetNext(a);
	}

	SetModifiedFlag(TRUE);
	UpdateSubcatOptions();
	return TRUE;
}

void CIstoolDoc::OnDateiSubkatNeu() 
{
	if (mysubcatalogs.GetCount() >= CUtil::LicenseGetSubCats(m_shop.WebServer,m_shop.LicenseKey))  {
		// Bis zu 5 Subkats kann man immer anlegen
		if ((mysubcatalogs.GetCount() >= 5) ||  (CUtil::LicenseGetSubCats(m_shop.WebServer,m_shop.LicenseKey) == 0)){
			CUtil::ShowInvalidLicense("LE1005");
			return;
		}
	}
	CSubCatalog* s = new CSubCatalog();
	CSubCatalogNeuDlg dlg(this,s,"Neuen Subkatalog anlegen");
	if (dlg.DoModal() != IDOK) return; 
	s->name = dlg.m_name;
	s->langname = dlg.m_strSprache;
	s->auto_active_newitem = dlg.m_auto_active_newitem;
	s->auto_active_newpage = dlg.m_auto_active_newpage;
	s->auto_hide_page = dlg.m_auto_hide_page;
	SubkatNeu(s);
}

//Eingabe der benutzerdefinierten Felder für Artikel
void CIstoolDoc::OnProjBddArtikel() 
{
	CBddDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;
}


void CIstoolDoc::OnUpdateProjBddArtikel(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

//Eingabe der benutzerdefinierten Felder für Subkatalog Artikel
void CIstoolDoc::OnProjBddSubcArtikel() 
{
	CBddExDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;	
}

void CIstoolDoc::OnUpdateProjBddSubcArtikel(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

//Eingabe der benutzerdefinierten Felder für Benutzer
void CIstoolDoc::OnProjBddUser() 
{
	CBddUsrDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;	
}

void CIstoolDoc::OnUpdateProjBddUser(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

//Eingabe der benutzerdefinierten Felder für Benutzer
void CIstoolDoc::OnProjBddAdr() 
{
	CBddAdrDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;	
}

void CIstoolDoc::OnUpdateProjBddAdr(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

//Eingabe der benutzerdefinierten Felder für Händler
void CIstoolDoc::OnProjBddMerch() 
{
	// Sheet deaktivieren und vorher Änderungen speichern
	CIstoolRVMerch *pView = (CIstoolRVMerch*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWMERCH);
	pView->SaveSheet();
	pView->UpdatePropSheet(0,0,EDIT_NO_OPERATION,0);

	CBddMerchDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;	
}

void CIstoolDoc::OnUpdateProjBddMerch(CCmdUI* pCmdUI) 
{
	// Nur aktivieren wenn Lizenz für >= 10 Händler
	int nMaxMerchs = CUtil::LicenseGetHaendler(m_shop.WebServer,m_shop.LicenseKey);
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID) && (nMaxMerchs >= 10));
}


// wird aus istoolapp bei entsprechenden Cmdln switches augerufen
BOOL CIstoolDoc::AutoHandler(int mode, CMyCmdLineInfo* pCmdLineInfo) {
	// Import aus Importprofil
	BOOL bAutoImportProfile = FALSE;
	CString strAutoImportProfile = "";		// Zu benutzende Einstellungen
	CString strAutoImportProfileBak = "";	// Ursprüngliche Einstellungen
	CString strAutoLockTarget = "";			// 'dynamic' || 'static' || 'both' (gibt an, welcher Shop gesperrt werden soll)
	CString strAutoUnlockTarget = "";		// 'dynamic' || 'static' || 'both' (gibt an, welcher Shop entsperrt werden soll)

	int temp_destin = m_shop.m_destin;      // online/offline zwischenspeichern
	m_shop.m_destin = 1;					// online gehen

	// Shop sperren
	if (mode & CMyCmdLineInfo::AutoLock) {
		if (pCmdLineInfo->extraParams.Lookup(CMyCmdLineInfo::AutoLock, strAutoLockTarget)) {
			strAutoLockTarget = strAutoLockTarget.MakeLower();
			m_shop.myMsgBox("start lock (" + strAutoLockTarget + ")");
			if (!((strAutoLockTarget == "dynamic") || (strAutoLockTarget == "static") || (strAutoLockTarget == "both"))) {
				m_shop.myMsgBox("start lock: invalid target (" + strAutoLockTarget + ")!");
			} else {
				try {
					CShopAccessControlDlg dlg;
					if ((strAutoLockTarget == "dynamic") || (strAutoLockTarget == "both"))
						dlg.SetLock_Dyn(TRUE);
					if ((strAutoLockTarget == "static") || (strAutoLockTarget == "both"))
						dlg.SetLock_Stat(TRUE);
				} catch (CString err) {
					m_shop.myMsgBox(err);
				}
			}
		} else {
			m_shop.myMsgBox("start lock: missing target!");
		}
	}
	
	// Angegebenes Profil laden
	if (mode & CMyCmdLineInfo::AutoImportProfile) {
		bAutoImportProfile = TRUE;
		if (pCmdLineInfo->extraParams.Lookup(CMyCmdLineInfo::AutoImportProfile, strAutoImportProfile)) {
			m_shop.myMsgBox("loading import profile: " + strAutoImportProfile + ")");
			// Datei vorhanden?
			CFileFind ff;
			if (ff.FindFile(strAutoImportProfile)) {
				CImportProfile ip(&m_shop);
				// Aktuelle Einstellungen in temp. Profil sichern
				strAutoImportProfileBak = CUtil::GetSystemTempDir() + "\\" + "_tempprofile.iprof";
				ip.SaveImportProfile(strAutoImportProfileBak);
				
				// Angegebenes Profil laden
				ip.RestoreImportProfile(strAutoImportProfile);

				m_shop.myMsgBox("import profile loaded");
			} else {
				m_shop.myMsgBox("import profile not found!");
			}
		} else {
			m_shop.myMsgBox("missing filename!");
		}
	}


	// Datenbank Import
	if (mode & CMyCmdLineInfo::AutoImport) {
		m_shop.myMsgBox("start import from external database");
		auto_import = true;
		OnDateiImportdatenbankImport();
		auto_import = false;
	}
	// Datenbank Import mit Löschen
	if (mode & CMyCmdLineInfo::AutoImportSubcats) {
		m_shop.myMsgBox("start import subcats from external database");
		auto_import = true;
		OnDateiSubkatAllImport();
		auto_import = false;
	}
	// Kunden Import
	if (mode & CMyCmdLineInfo::AutoImportUser) {
		m_shop.myMsgBox("start import user from external database");
		auto_import = true;
		OnDateiImportdatenbankImport_User();
		auto_import = false;
	}
	// Adressen Import
	if (mode & CMyCmdLineInfo::AutoImportAddress) {
		m_shop.myMsgBox("start import address from external database");
		auto_import = true;
		OnDateiImportdatenbankImport_Address();
		auto_import = false;
	}
	// Kip Import
	if (mode & CMyCmdLineInfo::AutoImportKip) {
		m_shop.myMsgBox("start import KIP from external database");
		auto_import = true;
		OnDateiImportdatenbankImport_Kip();
		auto_import = false;
	}
	//Auftragsdaten importieren
	if (mode & CMyCmdLineInfo::AutoImportOrder) {
		m_shop.myMsgBox("start import order data");
		auto_import = true;
		OnDateiImportdatenbankImport_Auftrag();
		auto_import = false;
	}
	// Datenbank Neuanlegen 
	if (mode & CMyCmdLineInfo::AutoNewDB) {
		m_shop.myMsgBox("start create database");
		OnErstellenDatenbank();
	}
	// nach Produktions Datenbank replizieren
	if (mode & CMyCmdLineInfo::AutoUpdate) {
		m_shop.myMsgBox("start production database update");
		OnWebsite();
	}
	// Logfile einlesen
	if (mode & CMyCmdLineInfo::AutoDownload) {
		m_shop.myMsgBox("start download shop data");
		OnNewStat();
	}
	//Auftragsdaten exportieren
	if (mode & CMyCmdLineInfo::AutoExport) {
		m_shop.myMsgBox("start export order data");
		OnShopdatenExportAuftrag();
	}
	


	// Müssen alte Importeinstellungen wiederhergestellt werden?
	if (bAutoImportProfile) {
		if (strAutoImportProfileBak) { // Backup wurde angelegt
			// Alte Einstellungen wiederherstellen
			CImportProfile ip(&m_shop);
			ip.RestoreImportProfile(strAutoImportProfileBak);
			m_shop.myMsgBox("restored old import settings");
		}
	}



	//Datei sichern
	if (mode & CMyCmdLineInfo::AutoSave) {
		m_shop.m_destin = temp_destin; // alten Zustand abspeichern
		OnFileSave();
		m_shop.myMsgBox("start save project data");
	}

	//////////////// INTERNE PARAMETER ////////////////////
	// Shop für LiveView erzeugen (wegen Setup)
	if (mode & CMyCmdLineInfo::_BuildLocalShop) {
		m_shop.m_destin = 0;
		OnCommonWebsite(TRUE);
		m_shop.m_destin = temp_destin; // alten Zustand abspeichern
		OnFileSave();
		return true;
	}

	//OnlineShop für automatisierte Tests erzeugen
	if (mode & CMyCmdLineInfo::_BuildOnlineShop) {
		m_shop.m_destin = 1;
		OnCommonWebsite(FALSE);
		m_shop.m_destin = 0;
		OnFileSave();
		return true;
	}

	// Shop sperren
	if (mode & CMyCmdLineInfo::AutoUnlock) {
		if (pCmdLineInfo->extraParams.Lookup(CMyCmdLineInfo::AutoUnlock, strAutoUnlockTarget)) {
			strAutoUnlockTarget = strAutoUnlockTarget.MakeLower();
			m_shop.myMsgBox("start unlock (" + strAutoUnlockTarget + ")");
			if (!((strAutoUnlockTarget == "dynamic") || (strAutoUnlockTarget == "static") || (strAutoUnlockTarget == "both"))) {
				m_shop.myMsgBox("start unlock: invalid target (" + strAutoUnlockTarget + ")!");
			} else {
				try {
					CShopAccessControlDlg dlg;
					if ((strAutoUnlockTarget == "dynamic") || (strAutoUnlockTarget == "both"))
						dlg.SetLock_Dyn(FALSE);
					if ((strAutoUnlockTarget == "static") || (strAutoUnlockTarget == "both"))
						dlg.SetLock_Stat(FALSE);
				} catch (CString err) {
					m_shop.myMsgBox(err);
				}
			}
		} else {
			m_shop.myMsgBox("start unlock: missing target!");
		}
	}

	m_shop.myMsgBox("end of auto mode");
	return true;
};


void CIstoolDoc::OnFileSave() 
{
	m_pMListView->saveListHeader();
	{
		CIstoolKundenSView *view = (CIstoolKundenSView*) pMFRAME->GetView(MF_VIEW_ISTOOLKUNDENSVIEW);
		view->m_pIstoolKundenListView->saveListHeader();
	}
	{
		CIstoolAuftrListView_Std *view = (CIstoolAuftrListView_Std*) pMFRAME->GetView(MF_VIEW_ISTOOLAUFTRSVIEW);
		view->saveListHeader();
	}
	SaveSheets();
	CDocument::OnFileSave();

	ThreadMakeBackupData *data = new ThreadMakeBackupData;
	CUtil::GetThreadMakeBackupData(data, TRUE);
	
	if (data->nMaxBackups > 0) {
		// Backuperstellung in eigenem Thread nur verwenden, wenn SP nicht per Kommandozeile gestartet wurde.
		// Andernfalls kann es u.U. vorkommen, dass eine grosse Projektdatei noch per CopyFile kopiert wird,
		// während das Projekt schon gespeichert wird. 
		// Dabei würde dann eine Zugriffsverletzung auftreten, da CopyFile die Datei exklusiv öffnet.
		if (((CIstoolApp*) AfxGetApp())->AutoFlag) {
			ThreadMakeBackup((LPVOID)data); // Direktaufruf, Rücksprung erfolgt erst, wenn alle Backups angelegt wurden.
		} else {
			AfxBeginThread(ThreadMakeBackup,data);
		}
	}
}

void CIstoolDoc::OnFileSaveAs() 
{
	m_pMListView->saveListHeader();

	CIstoolKundenSView *view = (CIstoolKundenSView*) pMFRAME->GetView(MF_VIEW_ISTOOLKUNDENSVIEW);
	view->m_pIstoolKundenListView->saveListHeader();
	SaveSheets();

	CDocument::OnFileSaveAs();
}

// für Versionsupdate
void CIstoolDoc::AddSubItemEx() {
	POSITION p = mysubcatalogs.GetHeadPosition();
	while (p) 
	{
		CSubCatalog *s = (CSubCatalog*) mysubcatalogs.GetAt(p);
		POSITION sp = mysubitems.GetHeadPosition();
		while (sp) 
		{
			CSubItem *su = mysubitems.GetAt(sp);
			CSubItemEx* ex = new CSubItemEx(&(su->subitemexroot));
			ex->subcatid = s->subcatid; //Identifikation
			mysubitems.GetNext(sp);
		}
		mysubcatalogs.GetNext(p);
	}
}

//Verknüpfung zu Artikel vorhanden ?
BOOL CIstoolDoc::isLinkToItem(CItem* x) {
	//Verknüpfungen selbst nicht berücksichtigen
	if (x->GetLink()) return false;

	POSITION sp = myitems.GetHeadPosition();
	CString Id = x->GetIdNr();
	while (sp) 
	{
		CItem *it = myitems.GetAt(sp);
		if ((Id == (CString) it->GetIdNr()) && (it->GetLink())) {
			return true;
		}
		myitems.GetNext(sp);
	}
	return false;
}

//Konfiguration und Aufruf des SBuilders
void CIstoolDoc::OnSBuilder() 
{
	CStaticBuilderSheet sheet("Static Builder", m_shop.m_pStaticBuilder);
	if (sheet.DoModal() != IDOK) return;
	SetModifiedFlag(TRUE);
	
	if (IDYES == AfxMessageBox("Static Builder jetzt starten ?",MB_YESNO)) {
		OnCommonWebsite(FALSE);
		StartSBuilder();
	}
}

void CIstoolDoc::StartSBuilder() {
	if (!CUtil::IsStaticBuilderMDRegistered()) {
		CString execLink = m_shop.m_pStaticBuilder->StartSB();

		if (!execLink.IsEmpty()) {
			// Timestamp hinzufügen, damit Seite unabhängig von der 
			// Caching-Einstellung des IEs neu aufgerufen wird und
			// somit der SB auf jeden Fall ausgeführt wird.
			CTime time = CTime::GetCurrentTime();
			CString strTimeStmp;
			strTimeStmp.Format("%04d%02d%02d%02d%02d%02d",
				time.GetYear(), time.GetMonth(), time.GetDay(),
				time.GetHour(), time.GetMinute(), time.GetSecond());
			m_pHTMLView->navigate(execLink + ",,," + strTimeStmp);
		}
	} else {
		// Static Builder MD verfügbar
		CStringList urls;
		m_pHTMLView->stack_reset();

		if (m_shop.m_pStaticBuilder->StartSBMD(urls)) {
			POSITION pos = urls.GetHeadPosition();
			while (pos) {
				CString url = urls.GetAt(pos);
				// Timestamp hinzufügen, damit Seite unabhängig von der 
				// Caching-Einstellung des IEs neu aufgerufen wird und
				// somit der SB auf jeden Fall ausgeführt wird.
				CTime time = CTime::GetCurrentTime();
				CString strTimeStmp;
				strTimeStmp.Format("%04d%02d%02d%02d%02d%02d%d",
					time.GetYear(), time.GetMonth(), time.GetDay(),
					time.GetHour(), time.GetMinute(), time.GetSecond(), (int)pos);

				m_pHTMLView->stack_push(url + "&mytime=" + strTimeStmp);

				//m_pHTMLView->navigate(url + "&mytime=" + strTimeStmp);

				// Pause
				// Nächster...

				urls.GetNext(pos);
			}

			// Ok, alle Links in den Stack geschrieben -> Los
			m_pHTMLView->stack_process_start(TRUE);

		} else {
			AfxMessageBox("Es können keine Händlershops erzeugt werden!\n\
Bitte prüfen Sie, ob \n\
\t1. die korrekten Händler Homepages und\n\
\t2. die korrekten Verzeichnisangaben in das benutzerdefinierte Feld 'XSTATICDIR'\n\
\t3. die korrekten Händlerdomains in das benutzerdefinierte Feld 'XDOMAIN'\n\
eingetragen sind.");
		}
	}
}

void CIstoolDoc::OnUpdateSBuilder(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && (m_shop.m_destin) && CUtil::LicenseGetStaticBuilder(m_shop.WebServer,m_shop.LicenseKey)
		&& HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnViewFormatToolbar() {
	CIstoolApp* a = (CIstoolApp*)AfxGetApp();
	ASSERT(a);
	if (a->m_toolbarStates.HTMLToolbar) {
		((CMainFrame*)AfxGetMainWnd())->EnableFormatToolbar(false);
		a->m_toolbarStates.HTMLToolbar = false;
	} else {
		((CMainFrame*)AfxGetMainWnd())->EnableFormatToolbar(true);
		a->m_toolbarStates.HTMLToolbar = true;
	}
}

void CIstoolDoc::OnUpdateViewFormatToolbar(CCmdUI* pCmdUI) {
	pCmdUI->SetCheck((int) ((CIstoolApp*)AfxGetApp())->m_toolbarStates.HTMLToolbar);
}


void CIstoolDoc::OnViewToolbar() 
{
	CIstoolApp* a = (CIstoolApp*)AfxGetApp();
	ASSERT(a);
	if (a->m_toolbarStates.MainToolbar) {
		((CMainFrame*)AfxGetMainWnd())->EnableMainToolbar(false);
		a->m_toolbarStates.MainToolbar = false;
	} else {
		((CMainFrame*)AfxGetMainWnd())->EnableMainToolbar(true);
		a->m_toolbarStates.MainToolbar = true;
	}
}

void CIstoolDoc::OnUpdateViewToolbar(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck((int) ((CIstoolApp*)AfxGetApp())->m_toolbarStates.MainToolbar);
}

void CIstoolDoc::OnViewStatusBar() 
{
	CIstoolApp* a = (CIstoolApp*)AfxGetApp();
	ASSERT(a);
	if (a->m_toolbarStates.Statusleiste) {
		((CMainFrame*)AfxGetMainWnd())->EnableStatusBar(false);
		a->m_toolbarStates.Statusleiste = false;
	} else {
		((CMainFrame*)AfxGetMainWnd())->EnableStatusBar(true);
		a->m_toolbarStates.Statusleiste = true;
	}
}

void CIstoolDoc::OnUpdateViewStatusBar(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck((int) ((CIstoolApp*)AfxGetApp())->m_toolbarStates.Statusleiste);
}

// noch nicht abgespeicherte Änderungen sichern
void CIstoolDoc::SaveSheets() {

	CView *view = pMFRAME->GetView(MF_VIEW_RIGHTVIEWKUNDEN);
	((CIstoolRVKunden*) view)->SaveSheet();

	view = pMFRAME->GetView(MF_VIEW_RIGHTVIEW);
	((CIstoolRightView*) view)->m_pArtikelView->SaveSheet();

	view = pMFRAME->GetView(MF_VIEW_RIGHTVIEWSUBKAT);
	((CIstoolRVSubkat*) view)->SaveSheet();

	view = pMFRAME->GetView(MF_VIEW_RIGHTVIEWMERCH);
	((CIstoolRVMerch*) view)->SaveSheet();

	view = pMFRAME->GetView(MF_VIEW_RIGHTVIEWKIP);
	((CIstoolRVKip*) view)->SaveSheet();
}

// keine Objekte mher in den Sheets
void CIstoolDoc::InvalidateSheets() {

	CView *view = pMFRAME->GetView(MF_VIEW_RIGHTVIEWKUNDEN);
	((CIstoolRVKunden*) view)->UpdatePropSheet(NULL);

	view = pMFRAME->GetView(MF_VIEW_RIGHTVIEW);
	((CIstoolRightView*) view)->m_pArtikelView->UpdatePropSheet(NULL);

	view = pMFRAME->GetView(MF_VIEW_RIGHTVIEWSUBKAT);
	((CIstoolRVSubkat*) view)->UpdatePropSheet(NULL);

	view = pMFRAME->GetView(MF_VIEW_RIGHTVIEWMERCH);
	((CIstoolRVMerch*) view)->UpdatePropSheet(NULL);

	view = pMFRAME->GetView(MF_VIEW_RIGHTVIEWKIP);
	((CIstoolRVKip*) view)->UpdatePropSheet(NULL);
}


void CIstoolDoc::OnDateiSubkatAllImport() 
{
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;

	CSubCatalog *subc_save, *subcat;
	subc_save = (CSubCatalog *) d->GetSubCatPtr();
	subcat = subc_save;
	
	POSITION p = mysubcatalogs.Find(subc_save);

	InvalidateSheets();

	while (true)   
	{
		if (subcat) {
			od_tabselect_subcat dlg(this,subcat);
			dlg.m_subcattab = subcat->od_table_subcat;
			dlg.m_db_name =  m_shop.od_database;
			dlg.m_radio = subcat->m_subcat_import_mode;
			dlg.m_subcattab_pages = subcat->od_table_subcat_pages;
			dlg.m_radio_pages = subcat->m_subcat_pages_import_mode;
			dlg.m_izu = subcat->m_zeilenumbruch;

			int result = dlg.DoModal();

			if ((result == IDOK) || (result == IDIMPORT_DONE)) {
				subcat->m_subcat_import_mode = dlg.m_radio;
				subcat->od_table_subcat = dlg.m_subcattab;
				subcat->m_subcat_import_mode = dlg.m_radio;
				subcat->m_zeilenumbruch = dlg.m_izu;

				subcat->od_table_subcat_pages = dlg.m_subcattab_pages;
				subcat->m_subcat_pages_import_mode = dlg.m_radio_pages;

				if (result == IDIMPORT_DONE) {
					UpdateAllViews(NULL);
				}
				SetModifiedFlag(TRUE);
			}

		}
		mysubcatalogs.GetNext(p);
		if (p) {
			subcat = (CSubCatalog*) mysubcatalogs.GetAt(p);		
			d->SetSelect(subcat);
		} else {
			p = mysubcatalogs.GetHeadPosition();
			subcat = (CSubCatalog*) mysubcatalogs.GetAt(p);		
			d->SetSelect(subcat);
		}
		ReadjustSubkatalog();
		if (subcat == subc_save) {
			break;
		}

	}
	
	UpdateAllViews(NULL);
	SetModifiedFlag(TRUE);	
}

void CIstoolDoc::OnUpdateDateiSubkatAllImport(CCmdUI* pCmdUI) 
{
	CSubCatalog* subcat = GetCurrentSubcat();
	pCmdUI->Enable((subcat==NULL ? false : true) && !m_is_ep_basic && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}
CSubCatalog* CIstoolDoc::GetCurrentSubcat() {
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	return (CSubCatalog*) d->GetSubCatPtr();
}


void CIstoolDoc::SetTitle(LPCTSTR s) {
	CString t = s;


#ifdef _DEBUG
	if (t.GetLength() > 4) {
		if (t.Mid(t.GetLength()-4, 4).CompareNoCase(".ist") == 0) {
			t = m_shop.m_Catalog + "\\" + t;
		}
	}

	CString debugstr = "";
	char buf[256];
	GetModuleFileName(NULL,buf,255);

	int l = strlen(buf);
    for (int s1 = l-1; s1 > 0;  --s1) {
		if (buf[s1] == '\\') {
			buf[s1] = NULL;
			break;
		}
    }
    CString progdir = (CString) buf;
	CFileFind ff;
	CTime time = 0;
	ff.FindFile(progdir + "\\*.*");
	while (ff.FindNextFile()) {
		if (ff.GetFileName() == "spilot.exe") {
			ff.GetLastWriteTime(time);
			break;
		}
	}
	CString str1;
	if (time != 0) 
		str1.Format("%02d.%02d.%4d | %02d:%02d:%02d", time.GetDay(), time.GetMonth(), time.GetYear(), time.GetHour(), time.GetMinute(), time.GetSecond());
	else 
		str1 = "";
	debugstr.Format(" *** Debug (V: %s, S: %d, D: %s) ***", VERSION , SCHEMA, str1);
	t += debugstr;
#endif
	pMFRAME->m_wndStatusBar.SetPaneInfo(3,ID_INDICATOR_SCRL,NULL,150);
	pMFRAME->m_wndStatusBar.SetPaneInfo(4,0,0,100);
	CString str = CAdmin::GetUserGroupsString();
	CString Mode = Cpilotini::GetProjectProfileString("multiuser","share");
	if (Mode == "exclusive")
		str += Mode;
	if (Mode == "default")
		str += Mode;
	pMFRAME->m_wndStatusBar.SetPaneText(3,str);
	CString version;
	if (CUtil::LicenseGetOL2(m_shop.WebServer,m_shop.LicenseKey)) {
		version = " - OL2";
	}
	if (CUtil::LicenseGetOL2x(m_shop.WebServer,m_shop.LicenseKey)) {
		version = " - OL2x";
	}
	CDocument::SetTitle(t + version);
}


// __tab__ -Funktion für Shop
#include "tabdlg.h"
#include ".\istooldoc.h"
void CIstoolDoc::OnTabs()
{
	
	CTabDlg dlg(&m_shop, this);
	if (IDOK==dlg.DoModal()) {
	//Aktualisieren
		//OnCommonWebsite(TRUE);
		OnIdErstellenLive();
		SetModifiedFlag(TRUE);
	}
	return;

}

void CIstoolDoc::OnUpdateTabs(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnProjBddAuftrag()
{
	CBddOrderDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;
}

void CIstoolDoc::OnUpdateProjBddAuftrag(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::UpdateSubcatOptions() {
		// Liste der Subcat Optionen erstellen
		POSITION sp = mysubcatalogs.GetHeadPosition();
		while (sp) {
			CSubCatalog *s = mysubcatalogs.GetAt(sp);
			subcat_opt_auto_hide_page.SetAtGrow(s->subcatid,s->auto_hide_page) ;
			mysubcatalogs.GetNext(sp);
		}
}

#include "modulverwaltung.h"
void CIstoolDoc::OnModulverwaltung()
{
	CModulverwaltung dlg(this);
	dlg.DoModal();
}

void CIstoolDoc::OnUpdateModulverwaltung(CCmdUI *pCmdUI)
{
	// Forms gültig?
	// BOOL bForms = CUtil::LicenseGetOptionb(m_shop.WebServer, m_shop.LicenseKey);
	// auch ohne Forms
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnProfilLaden()
{
	CImportProfile ip(&m_shop);
	ip.RestoreImportProfile();
}

void CIstoolDoc::OnProfilSpeichern()
{
	CImportProfile ip(&m_shop);
	ip.SaveImportProfile();
}

void CIstoolDoc::OnUpdateProfilSpeichern(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen && !m_is_ep_basic && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnUpdateProfilLaden(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen && !m_is_ep_basic && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

#include "importassdlg.h"
#include "doimport.h"
void CIstoolDoc::OnDateiImporttextdateiassistent()
{
	CImportAssDlg dlg;
	if (dlg.DoModal() != IDOK) { return; }
	// Standards:
	CString trenner = "!_!";
	CString dateiname = "_import_assistent.dbs";

	CWaitCursor wc;

	// DatenImport.exe /out bla.txt
	CString di = CUtil::GetProgDir();
	di += "\\datenimport.exe";
	CFileFind ff;
	if (!ff.FindFile(di)) {
		AfxMessageBox("Datenimport-Assistent nicht installiert!\nAbbruch.");
		return;
	}

	CString projdir = GetPathName();
	projdir = projdir.Left(projdir.ReverseFind('\\'));

	CString target = "";
	target.Format("/out \"%s\\%s\"", projdir, dateiname);

	// Datei muss gelöscht werden, da sonst beim nächsten Import die 
	// Datei gefunden und wieder importiert wird, obwohl der Assistent
	// vielleicht abgebrochen wurde...
	DeleteFile(target);

	/* DatenImport.exe /out ausgabedatei.txt */
	CUtil::StartProgram(di, "", target, TRUE /*auf beenden von datenimport warten*/);

	target = projdir + "\\" + dateiname;
	if (!ff.FindFile(target)) {
		AfxMessageBox("Assistent wurde abgebrochen oder\nnicht korrekt beendet.");
		return;
	}

	CDoImport import(this);
	if (dlg.m_mode == 1) { // Update
		if (0 == import.TestFile(target,trenner,CDoImport::IMPORT_UPDATE)) {return;}
		if (0 == import.Import(target,trenner,CDoImport::IMPORT_UPDATE)) {return;}
	} else { // Neu anlegen
		int select_deletable_parts;
		if (!(select_deletable_parts = import.TestFile(target,trenner))) {return;}

		CString notification;

		if (select_deletable_parts & IMP_ITEMS) notification += "ARTIKEL ";
		if (select_deletable_parts & IMP_PAGES) notification += "SEITEN ";
		if (select_deletable_parts & IMP_LISTS) notification += "LISTEN ";
		if (select_deletable_parts & IMP_SITEMS) notification += "VARIANTEN ";

		if (IDNO == AfxMessageBox("Diese Funktion löscht Daten ("\
	+ notification + ") und importiert sie erneut.\n" +
		(CString)"Für die Aktualisierung der Daten sollten Sie die Funktion \"Aktualisieren\" wählen.\n" +
		(CString)"Sind Sie sicher, dass Sie fortfahren wollen ?",MB_YESNO|MB_ICONQUESTION)) return;
	    
		import.DeleteCatalog(select_deletable_parts);

		if (!import.Import(target,trenner)) {return;}
	}


	// Shop aktualisieren
	InitDataLinks();
	WriteCgi(m_shop.logotext);	// das erste CGI für Schnellansicht erzeugen
	m_DocIsOpen=TRUE;
	UpdateAllViews(NULL);
	SetModifiedFlag(TRUE);
}

void CIstoolDoc::OnUpdateDateiImporttextdateiassistent(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen && !m_is_ep_basic &&  HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

// Offline shoplog.txt Daten Einlesen Debuggen
void CIstoolDoc::OnNewStatDebug()
{
	OnNewStat();
}

void CIstoolDoc::OnCbnSelchangeOnoffline()
{
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	if (d->getOnOffline())
		m_shop.m_destin = 1;
	else {
		m_shop.m_destin = 0;
		cdenabler = unknown; // testen ob cdenabler vorhanden
	}
	SetModifiedFlag(TRUE);
}

void CIstoolDoc::OnErsetllenCdshop()
{
	CCDShop_Dlg dlg;

	CString progdir;
	progdir = ((CIstoolApp*)AfxGetApp())->m_ProgDir;

	//test ob cdstart im bin existiert, wenn nein
	//beenden
	if (cdenabler != enabled) { 
		AfxMessageBox("Mindestens eine Komponente für den CD-Enabler wurde nicht gefunden\nOder keine Lizenz vorhanden.");
		return;
	}
	if (dlg.DoModal() != IDOK) { return; }
}

void CIstoolDoc::OnUpdateErsetllenCdshop(CCmdUI *pCmdUI)
{
	if (cdenabler == unknown) {
		CString progdir;
		progdir = ((CIstoolApp*)AfxGetApp())->m_ProgDir;
		if ( (CUtil::FileExists(progdir + "\\CDStart.exe"))
			|| (CUtil::FileExists(progdir + "\\CDEnable.exe")) ) { 
	
			cdenabler = enabled;
			
		} else 
	 		cdenabler = disabled;
	}
	pCmdUI->Enable((cdenabler == enabled) && m_DocIsOpen && (!m_shop.m_destin) && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

#include "Auftraege_bis_loeschen_dlg.h"

void CIstoolDoc::OnOdAlteAuftraegeLoeschen()
{
	CAuftraege_bis_loeschen_dlg dlg;
	if (IDOK == dlg.DoModal()) { //gelöschte Aufträge
		CIstoolRVOrder* pView = (CIstoolRVOrder*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWORDER);
		pView->UpdatePropSheet(NULL);
		SetModifiedFlag(TRUE);
		UpdateAllViews(NULL);
	}
}

void CIstoolDoc::OnUpdateOdAlteAuftraegeLoeschen(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnDevtools()
{
	if (!this->m_DocIsOpen) { AfxMessageBox("Kein Projekt geöffnet!"); return; }
	CDevTools dlg(this);
	dlg.m_conlocal = m_shop.m_loc_db_name;
	dlg.m_conremote = m_shop.m_db_name;
	dlg.m_conimport = m_shop.od_database;
	if (IDOK ==dlg.DoModal()) {
		m_shop.m_loc_db_name = dlg.m_conlocal;
		m_shop.m_db_name = dlg.m_conremote;
		m_shop.od_database = dlg.m_conimport;
	}
}


void CIstoolDoc::OnProjBddAuftragpos()
{
	CBddOrderPosDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;
}

void CIstoolDoc::OnUpdateProjBddAuftragpos(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

BOOL CIstoolDoc::CanCloseFrame(CFrameWnd* pFrame)
{
	// Wird aufgerufen wenn Anwendung geschlossen wird, aber BEVOR
	// DeleteContents aufgerufen wird.
	bClosingApp = TRUE;

	CRect rect;

	// Fenstergrössen zur Wiederherstellung beim Neustart speichern
	
	/* Mainframe / Hauptfenster */
	CUtil::WindowPosStore(AfxGetMainWnd(), _T("main"));
	
	/* TabView */
	m_pTabView->GetWindowRect(&rect);
	Cpilotini::WriteSPilotProfileString(_T("windowpos"),_T("catx"),rect.Width());
	Cpilotini::WriteSPilotProfileString(_T("windowpos"),_T("caty"),rect.Height());

	/* IstoolMView */
	m_pMListView->GetWindowRect(&rect);
	Cpilotini::WriteSPilotProfileString(_T("windowpos"),_T("articlex"),rect.Width());
	Cpilotini::WriteSPilotProfileString(_T("windowpos"),_T("articley"),rect.Height());

	/* HTMLView */
	m_pHTMLView->GetWindowRect(&rect);
	Cpilotini::WriteSPilotProfileString(_T("windowpos"),_T("htmlx"),rect.Width());
	Cpilotini::WriteSPilotProfileString(_T("windowpos"),_T("htmly"),rect.Height());

	return CDocument::CanCloseFrame(pFrame);
}

void CIstoolDoc::OnProjectNotes() 
{
	CFileStatus fs;

	CString path = m_shop.m_Catalog + "\\pnotes\\index.html";
	if (!CFile::GetStatus(path,fs)) { //falls pnotes nicht vorhanden
		path = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\..\\doc\\index.html";
	}
	pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
	m_pHTMLView->navigate(path);		
}

void CIstoolDoc::OnUpdateProjectNotes(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnHilfeStart() 
{
	CString	path = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\..\\doc\\index.html";
	pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
	m_pHTMLView->navigate(path);		
}

void CIstoolDoc::OnUpdateHilfeStart(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}


#include "dlgsubcattemplatesfromdir.h"
void CIstoolDoc::OnSubkatalogTemplatesFromDir()
{
	CDlgSubcatTemplatesFromDir dlg(this);
	dlg.DoModal();
}

void CIstoolDoc::OnUpdateSubkatalogTemplatesFromDir(CCmdUI *pCmdUI)
{
	CSubCatalog* subcat = GetCurrentSubcat();
	pCmdUI->Enable((subcat==NULL ? false : true) && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnProjektBildverarbeitung()
{
	CAutoGenImage_ManageDlg dlg;
	dlg.m_pdoc = this;
	myautogenimages.copyElementsByVal(&dlg.m_listAutoGenImagesWork);
	if (dlg.DoModal() == IDOK) {
		
	}

}

void CIstoolDoc::OnUpdateProjektBildverarbeitung(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

#include "managebrowsers.h"
void CIstoolDoc::OnToolbarDropDown(NMHDR* header, LRESULT *plr)
{
	NMTOOLBAR* pnmtb = (NMTOOLBAR*) header;

	if (pnmtb->iItem != ID_START_BROWSER) return;
	if (!HAS_ACCESS_TO_CMD(ID_START_BROWSER)) return;	
		
	// load and display popup menu
	CMenu menu;

	CArray<CString, CString> browser;

	for (int i = 0; i < 10; i++) {
		CString name = "";
		name.Format("browser%d", i);
		CString x = Cpilotini::GetSPilotProfileString("browsers", name);
		if (x != "") browser.Add(x);
	}

	if (!browser.GetCount()) {
		browser.Add(CUtil::GetHTMLBrowser());
		Cpilotini::WriteSPilotProfileString("browsers", "browser0", browser.GetAt(0));
	}

	menu.CreatePopupMenu();
	for (int i = 1; i <= browser.GetCount(); i++) {
		menu.AppendMenu(MF_STRING, i, (LPCTSTR)browser.GetAt(i-1));
	}
	menu.AppendMenu(MF_SEPARATOR, browser.GetCount()+1); 
	menu.AppendMenu(MF_STRING, browser.GetCount()+2, "Browserliste bearbeiten..."); 

	CRect rc;
	pMFRAME->m_wndToolBar.SendMessage(TB_GETRECT, pnmtb->iItem, (LPARAM)&rc);
	pMFRAME->m_wndToolBar.ClientToScreen(&rc);

	DWORD sel = menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON | TPM_VERTICAL | TPM_NONOTIFY | TPM_RETURNCMD,
		rc.left, rc.bottom, pMFRAME, &rc);

	if (sel > 0) {
		if (sel <= (DWORD)browser.GetCount()) {
			CString cmd = browser.GetAt(sel-1);
			CString url = m_pHTMLView->GetLocationURL();  
			CUtil::StartProgram(cmd, "", url);
		} else if (sel == browser.GetCount()+2) {
			// Verwalten
			CManageBrowsers dlg;
			dlg.DoModal();
		}
	}
}

#include "HTMLEditor/crtview.h"
void CIstoolDoc::OnAnsichtHtml()
{
	if (!m_pRightView->m_pEditView->m_pSite) { return; }
	CString strActivate = "no";
	if (Cpilotini::GetSPilotProfileString("application","htmleditor") == "no") {
		strActivate = "yes";
	}
	Cpilotini::WriteSPilotProfileString("application","htmleditor", strActivate);
	m_pRightView->m_pEditView->enable(strActivate == "yes");
	CIstoolApp* a = (CIstoolApp*)AfxGetApp();
	ASSERT(a);
	a->m_toolbarStates.HTMLToolbar = (strActivate != "yes");
	OnViewFormatToolbar();
}

void CIstoolDoc::OnUpdateAnsichtHtml(CCmdUI *pCmdUI)
{
	//if (Cpilotini::GetSPilotProfileString("application","htmleditor") == "no")
	pCmdUI->SetCheck((Cpilotini::GetSPilotProfileString("application","htmleditor") == "no" ? 0 : 1));
}

void CIstoolDoc::OnImportausdatenbankImportmerch()
{
	InvalidateSheets();

	od_tabselect_merch dlg(this);
	dlg.m_merchrec = m_shop.od_table_merch;
	dlg.m_db_name =  m_shop.od_database;
	dlg.m_radio   =  m_shop.m_merch_import_mode;
	dlg.m_izu  =	 m_shop.m_zeilenumbruch;
	int result = dlg.DoModal();
	if ((result == IDOK) || (result == IDIMPORT_DONE)) {
		m_shop.od_table_merch = dlg.m_merchrec;
		m_shop.od_database = dlg.m_db_name;
		m_shop.m_merch_import_mode = dlg.m_radio; 
		m_shop.m_zeilenumbruch = dlg.m_izu;
		if (result == IDIMPORT_DONE) {
			pMFRAME->inactivate_sheet_views();
			ReadjustSubkatalog(); // Andernfalls scheint die itemexroot-Verpointerung nicht so ganz zu stimmen
			InitDataLinks();
			m_DocIsOpen=TRUE;
			UpdateAllViews(NULL);
		}
		SetModifiedFlag(TRUE);
	}
}

void CIstoolDoc::OnUpdateImportausdatenbankImportmerch(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen && !m_is_ep_basic && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnSubkatalogId()
{

		CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
		CSubCatalog* subcat = (CSubCatalog*) d->GetSubCatPtr();
	
	    CSubcatIDChange subcatidchange;
		int oldsubcatid = subcat->subcatid;
		subcatidchange.m_subcatid = oldsubcatid;

		CArray<int,int> subcats;

		POSITION p = mysubcatalogs.GetHeadPosition();
		while (p) {
			CSubCatalog *sc = mysubcatalogs.GetAt(p);
			subcats.Add(sc->subcatid);	
			mysubcatalogs.GetNext(p);
		}
		
		if (subcatidchange.DoModal() != IDOK) return;
		int newsubcatid = subcatidchange.m_subcatid;

		int count = subcats.GetCount();
		for (int i=0; i < count; ++i) {
			if (newsubcatid == subcats[i]) {
				AfxMessageBox("Subkatalog-ID ist bereits vergeben!");
				return;
			}
		}
		subcat->subcatid = newsubcatid;

		m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_SUBCATNR,DBX_BOTH);

		{ // An der richtigen Stelle einfügen
			POSITION p;
			p = mysubcatalogs.Find(subcat); // umnummeriertes Element entfernen
			mysubcatalogs.RemoveAt(p);

			p = mysubcatalogs.GetHeadPosition();
			CSubCatalog *firstsubcat = NULL;
			BOOL insertdone = FALSE;
			while (p) 
			{
				CSubCatalog *s = (CSubCatalog*) mysubcatalogs.GetAt(p);
				if (s->subcatid > newsubcatid) {
					mysubcatalogs.InsertBefore(p,subcat);
					insertdone = TRUE;
					break;
				}
				mysubcatalogs.GetNext(p);
			}
			if (!insertdone) {
				mysubcatalogs.AddTail(subcat);
			}
		}


		UpdateSubcatOptions(); // Array subcat_opt_auto_hide_page

		{	// CMyDialog Box aktualisieren
	
			d->RemoveAll(); //löschen

			POSITION p = mysubcatalogs.GetHeadPosition();
			CSubCatalog *firstsubcat = NULL;
			while (p) 
			{
				CSubCatalog *s = (CSubCatalog*) mysubcatalogs.GetAt(p);
				// index merken
				if (s->subcatid == newsubcatid) {
					CString nr;
					nr.Format("%2d - %s (%s)",s->subcatid,s->name,s->langname);
					firstsubcat = s; d->insertCombo((void*)s,nr);
				}
				else {
					CString nr;
					nr.Format("%2d - %s (%s)",s->subcatid,s->name,s->langname);
					d->insertCombo((void*) s,nr);
				}
				mysubcatalogs.GetNext(p);
			}
			d->SetSelect((void*) firstsubcat);
		}

		//CDelXXXX braucht nicht behandelt zu werden, da DB neu angelegt werden muss

		//CPAgeEx
		{
			CPage *page;	
			POSITION p;
			p = mypages.GetHeadPosition();
			while (p) {
				page = (CPage*) mypages.GetAt(p);
				page->pageexroot->subcatid = newsubcatid; 
				mypages.GetNext(p);
			}
		}

		//CItemEx
		{
			CItem *item;	
			POSITION p;
			p = myitems.GetHeadPosition();
			while (p) {
				item = (CItem*) myitems.GetAt(p);
				item->itemexroot->subcatid = newsubcatid; 
				myitems.GetNext(p);
			}
		}


		//CSubItemEx
		{
			CSubItem* sit;	
			POSITION p;
			p = mysubitems.GetHeadPosition();
			while (p) {
				sit = (CSubItem*) mysubitems.GetAt(p);
				sit->subitemexroot->subcatid = newsubcatid; 
				mysubitems.GetNext(p);
			}
		}

		//CHaendlerData Array
		{
			CHaendlerData* merch;	
			POSITION p;
			p = myhaendlerlist.GetHeadPosition();
			while (p) {
				merch = myhaendlerlist.GetAt(p);
				int count = merch->subcatids.GetCount();
				for (int i=0; i < count; ++i) {
					if (merch->subcatids[i] == oldsubcatid)
						merch->subcatids[i]= newsubcatid;
				}
				myhaendlerlist.GetNext(p);
			}
		}

		//CUserData subcatids Array
		{
			CUserData* user;	
			POSITION p;
			p = myuserlist.GetHeadPosition();
			while (p) {
				user = myuserlist.GetAt(p);
				int count = user->subcatids.GetCount();
				for (int i=0; i < count; ++i) {
					if (user->subcatids[i] == oldsubcatid)
						user->subcatids[i]= newsubcatid;
				}
				myuserlist.GetNext(p);
			}
		}
	
}

void CIstoolDoc::OnUpdateSubkatalogId(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void CIstoolDoc::OnUpdateAccErstellen(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen);
}

// F8 mit Doppelbelegung (LiveView starten oder Veröffentlichen starten)
void CIstoolDoc::OnAccErstellen()
{
	CComboBox* co = (CComboBox*) pMFRAME->m_wndDlgBar.GetDlgItem(IDC_ONOFFLINE);
	if (co->GetCurSel() == 0) {
		// Liveview
		OnIdErstellenLive();
	} else {
		// Online nochmal nachfragen
		if (IDYES == AfxMessageBox("Website für Internet erstellen?", MB_YESNO)) 
			OnInterwebsite(); 
	}
}

void CIstoolDoc::OnUpdateAccDbanlegen(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen);
}

// F11 mit Doppelbelegung (Lokale oder Online DB anlegen)
void CIstoolDoc::OnAccDbanlegen()
{
	CComboBox* co = (CComboBox*) pMFRAME->m_wndDlgBar.GetDlgItem(IDC_ONOFFLINE);
	if (co->GetCurSel() == 0) {
		// Liveview
		OnErstellenDatenbankLokal();
	} else {
		// Online
		if (IDYES == AfxMessageBox("Online-Datenbank neu anlegen?", MB_YESNO)) 
			OnErstellenDatenbank();
	}
}

void CIstoolDoc::OnUpdateShopLock(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnShopLock()
{
	try {
		CShopAccessControlDlg dlg;
		dlg.DoModal();
	} catch (CString err) {
		m_shop.myMsgBox(err);
	}
}

CString CIstoolDoc::GetSQLiteDBFile() {
	if (!m_DocIsOpen) return "";
	CString strPath = this->GetPathName();
	int index = strPath.ReverseFind('.');
	strPath.Delete(index, strPath.GetLength()-index); 
	strPath += ".sqlite";
	return strPath;
}

void CIstoolDoc::OnLangzeitstatistikEinstellungen()
{
	try {
		CSQLite sql(GetSQLiteDBFile());
		CSQLite::dt_resultset rs;
		int nLimit = -1;
		
		if (!(sql.Select("SELECT MYVAL FROM SETTINGS WHERE MYKEY='LIMIT_STATS'", &rs))) throw sql.GetLastSQLError();
		if (rs.rows.GetCount()) {
			nLimit = atoi(rs.rows.GetAt(0)->GetAt(0));
		}

		int nLastLimit = nLimit;
	
		CLongTermStatDlg dlg(&nLimit);
		if (dlg.DoModal() == IDOK) {
			CString stmt = "";
			stmt.Format("REPLACE INTO SETTINGS (MYKEY, MYVAL) VALUES ('LIMIT_STATS', '%d')", nLimit);
			if (!sql.Exec(stmt)) throw sql.GetLastSQLError();
		}
	} catch (CString err) {
		AfxMessageBox(err);
	}
}

void CIstoolDoc::OnUpdateLangzeitstatistikEinstellungen(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen);
}

void CIstoolDoc::OnBenutzerdefiniertedatenfelderOl2upgrade()
{
	COL2Upgrade dlg;
	dlg.DoModal();
}

void CIstoolDoc::OnUpdateBenutzerdefiniertedatenfelderOl2upgrade(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen && CUtil::LicenseGetOL2(m_shop.WebServer,m_shop.LicenseKey) );
}


void CIstoolDoc::OnProjBendefPage()
{
	CBddPageDlg dlg(this);
	if (dlg.DoModal() != IDOK) return;	
}


void CIstoolDoc::OnProjektDesignanpassen()
{
	DesignAnpassen mydialog;
	mydialog.DoModal();
}


void CIstoolDoc::OnUpdateProjektDesignanpassen(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_DocIsOpen && (!m_shop.m_destin));
}
