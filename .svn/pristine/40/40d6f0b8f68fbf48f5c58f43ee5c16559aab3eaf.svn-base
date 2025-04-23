// CopyfilesDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CopyfilesDlg.h"
#include "CatObj.h"
#include "Util.h"
#include "FtpUtils.h"
#include "CopyFilesContinue.h"
#include "IstoolDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CCopyfilesDlg 


CCopyfilesDlg::CCopyfilesDlg(CShop *s, CWnd* pParent /*=NULL*/)
{
	count = 0;
	done = 0;
	timerID = 0;
	shop = s;
	pf = 0;
	pre = TRUE;
	myftpc = NULL;
	dlg = new CProgressDlg(IDS_PRG_WRITEFILES);
	pInetSession = NULL;
	m_nReconnectAfter = 0;
}


/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CCopyfilesDlg 
#include "filesmissingdlg.h"
int CCopyfilesDlg::DoModal(BOOL cgionly) 
{
	m_cgionly = cgionly;
	dlg->Create();  //progress Dialog

	CStringList missingfiles;

	m_nReconnectAfter = 200; // Nach 200 sec neu verbinden
	
	DoCopy(missingfiles);
	
	if (missingfiles.GetCount() && !(((CIstoolApp*) AfxGetApp())->AutoFlag) && !shop->m_noerrmsg) {

		CFilesMissingDlg fmd(&missingfiles);
		fmd.DoModal();
	}

	return IDOK;
}


void CCopyfilesDlg::DoCopy(CStringList& missingfiles)
{
	CIstoolDoc* pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument(); 
	CString strLog;
	DWORD dwStartFunc = ::GetTickCount();

	DWORD dwDiffModifiedCheck = 0;
	DWORD dwDiffFTPTransfer = 0;
    int nMissingFiles = 0;
	
	strLog.Format("incr_save=%d nopics=%d noerrormsg=%d nomd5=%d nomd5size=%d\n",
		pdoc->m_shop.incr_save,
		pdoc->m_shop.m_nopics,
		pdoc->m_shop.m_noerrmsg,
		pdoc->m_shop.m_bNoMD5,
		pdoc->m_shop.m_nNoMD5Size
	);

	// 1. Durchlauf
	dlg->SetStatus(_T("Initialisierung"));
	m_pcfo = CFileObj::root;
	CMap< CString, LPCSTR, CUniqueFile*, CUniqueFile*> ufilemap;
	ufilemap.InitHashTable(31212);
	// map füllen mit allen bekannten Filenamen

	POSITION pos = pdoc->myufiles.GetHeadPosition();
	while (pos) {
		CUniqueFile* u = pdoc->myufiles.GetAt(pos);
		CUniqueFile* utemp;
		if (!ufilemap.Lookup(u->pathname,utemp)) {
			ufilemap.SetAt(u->pathname,u);
			u->nRefs = 0;
		} else {
			utemp->nRefs = 0;
		}
		pdoc->myufiles.GetNext(pos);
	}	
	
	// myufiles mii CFileObj Liste abgleichen
	while (m_pcfo) {
		//index2 bei basic-layout nicht übertragen
		if (
			(m_pcfo->enabled && !(m_pcfo->GetFilename()).IsEmpty() && (m_pcfo->GetFilename()).Compare("-") )
			&& 
		    !((shop->ShopLayout == CShop::LO_BOTH) && (m_pcfo->GetFilename() == "index2.html"))
			)
		{
			//TRACE("new m_pcfo: %p\t", m_pcfo);
			CUniqueFile* u;
			if (ufilemap.Lookup(m_pcfo->GetFilename(),u)) {
				//TRACE("already created\n");
				// Dieses CFileObj ist in jedem Fall gültig, also setzen.
				// Andernfalls könnte ein altes ungültiges eingetragen sein (Artikel wurde zwischenzeitlich gelöscht).
				u->pcfile = m_pcfo;
				u->nRefs++;
			} else {
				u = new CUniqueFile();
				u->pathname = m_pcfo->GetFilename();
				u->nRefs = 1;
				pdoc->myufiles.AddHead(u);
				ufilemap.SetAt(u->pathname, u);
				//TRACE("added!\n");
			}

			u->pcfile = m_pcfo;
			u->transfer_file = TRUE;
			if (m_pcfo->cgi) {
				// Lizenzschlüsselprüfung für Zusatzmodule, evtl. nicht übertragen
				// 1. ESD-Modul
				if ( u->pathname == CC_iboesd ) {
					  u->transfer_file = CUtil::LicenseGetESD(shop->WebServer,shop->LicenseKey);
					}
				// 2. StaticBuilder
				if ( u->pathname == CC_ibosb ) {
					  u->transfer_file = CUtil::LicenseGetStaticBuilder(shop->WebServer,shop->LicenseKey);
				}
			} 
		}
	    m_pcfo = m_pcfo->next;
	}

	CUniqueFile* u;
	// Anzahl bestimmen
	pos = pdoc->myufiles.GetHeadPosition();
	while (pos) {
		u = pdoc->myufiles.GetAt(pos);
	    if (u->transfer_file){ 
				++count;
		}
		pdoc->myufiles.GetNext(pos);
	}

	dlg->SetRange( 1,count);
	if (shop->m_destin) { // FTP Einrichten
        if (!CFtpUtils::GetConnection(FALSE, shop, &pInetSession, dlg, &myftpc)) goto abort;   //sre
		m_dwFtpConnected = ::GetTickCount();
    }
	pre = FALSE;
	
	pos = pdoc->myufiles.GetHeadPosition();
	while (pos) {
		u = pdoc->myufiles.GetAt(pos);

		CString file = u->pathname;
		CFileObj *pfo = u->pcfile;
		
		if (file.GetLength() < 3) {
			pdoc->myufiles.GetNext(pos);
			continue;
		}

		/*
			(ahe) Beobachtung bzgl. der Geschwindigkeit beim Veröffentlichen:

			Bei grossen Shops (viele Dateien) dauert der erste Transfervorgang teilweise extrem lange.
			Auch wenn keine geänderten Dateien vorliegen.
			Wird das Projekt geschlossen ohne zu speichern, dann erneut geöffnet und wieder veröffentlicht,
			geht der ganze Vorgang in einem Bruchteil der Zeit vonstatten.
			Grund dafür scheint ein Dateizugriffs-Caching von Windows zu sein.
			Shoppilot verursacht die lange Laufzeit NICHT!
			In diesem Bereich sind also auch keine programmtechnischen Optimierungen möglich.
			Evtl. könnte man über externe Tools ein Caching erwzingen bevor der Shop geöffnet wird.
			(Zb einmal auf alle Bilder zugreifen per CFile::GetStatus())
			Aufwand und Nutzen stehen aber meist in keiner vernünftigen Relation.
		*/

		/*	Fehlerbehandlung: Absturz wenn FileObj schon gelöscht, aber Verweis in
			UFileList noch existierte.
			Kommt vor, wenn nach löschen einer zus. Datei (zb) direkt gespeichert wird.
			Dann wird das Fileobj nicht mitserialisiert, jedoch der entsprechende Eintrag 
			der myufiles.

			Nachtrag (!u->nRefs): Absturz trat folgendermassen auf:
			[Einstellung "nur geänderte Dateien übertragen" NICHT aktiviert!]
			1.) Shop veröffentlichen
			2.) Einen beliebigen Artikel löschen
			3.) Shop erneut veröffentlichen
			Fehler: Das CUniqueFile exist. noch, jedoch das dazugehörige CFileObj nicht mehr.
			Der Pointer u->pcfile war auch nicht NULL sondern ungültig, da das ganze CCatObj 
			deleted wurde.
		*/
		if (!pfo) { 
			pdoc->myufiles.GetNext(pos);
			continue;
		}
		if (!u->nRefs) { 
			TRACE("Deleting unreferenced UniqueFile (%p)! Referenced CFileObj: %p, Refs: %d, File: %s\n", u, pfo, u->nRefs, u->pathname);
			POSITION delpos = pos;
			pdoc->myufiles.GetNext(pos);
			// Objekt nicht mehr refenziert -> löschen!
			delete u;
			pdoc->myufiles.RemoveAt(delpos);
			continue;
		}

		if (dlg->CheckCancelButton()) { // abbrechen ?
			// evtl. keine Bilder übertragen
			CCopyFilesContinue *cdlg = new CCopyFilesContinue;

			cdlg->m_nopics = shop->m_nopics;
			cdlg->m_incrsave = shop->incr_save;
			cdlg->m_noerrmsg = shop->m_noerrmsg;
			if (IDOK == cdlg->DoModal()) {
				shop->m_nopics = cdlg->m_nopics;
				shop->incr_save = cdlg->m_incrsave;
				shop->m_noerrmsg = cdlg->m_noerrmsg;
				delete cdlg;
			}
			else {
				delete cdlg;
				goto abort;
			}
		}

		DWORD dwStart = ::GetTickCount();

		if (!u->transfer_file) {
			++done;
			goto nosave;
		}

//			shop->myMsgBox("Übertragungsversuch: " + file , MB_OK);

		/* ahe
			Falls Bildübertragung deaktiviert ist, hier schon weiterspringen und 
			nicht erst nachdem unten CFileStatus::GetStatus() aufgerufen wird. 
			
			Hintergrund:
			Bei jedem Zugriff auf die Datei muss das Betriebssystem diese scheinbar erst mal suchen.
			Ausser diese Datei wurde vor kurzem schonmal gesucht, dann wird die "Position" scheinbar gecached.
			Der erste (nicht-gecachte) Zugriff dauert allerdings wesentlich länger.
			Was dann letztlich bei grossen Projekten (mehrere 10k Bilder) zu Wartezeiten 
			im Bereich von mehreren Minuten führen kann (esska); selbst hier im LAN!
			Ausserdem ist nicht klar, wie lange die Cache-Info im Speicher gehalten wird.
			Bei grossen Projekten scheint das zeitlich tw nur eine Stunde zu sein,
			wenn überhaupt (abhängig vom RAM???).
		*/
		if (IsPicture(pfo)) {
			if (shop->m_nopics) {
				//pfo->Modified = FALSE; // auch später nicht mehr übertragen
				++done;	
				goto nosave;
			}
		}

		{   // cf wird bei Blockende deleted
			CFile* cf;
			try
			{
				cf = (CFile*) new CFile(shop->m_Catalog +"\\"+ file,CFile::modeRead);
			}
			catch (CFileException* pEx)	{
				int e = pEx->m_cause; 
				if ((e == 2) && IsPicture(pfo)) { // lokal nicht vorhanden
					if (!shop->m_nopics){ // nur wenn Bilder nicht abgeschaltet
						// Versuche Bilder vom Server zu lesen
						e = FtpGetServerFile(shop->m_Catalog +"\\"+ file,
						shop->m_ftpwwwroot + "/" + shop->CatalogOnServer + "/" + file,FTP_TRANSFER_TYPE_BINARY);
					}
				}
				CString nr;
				nr.Format("Windows-Fehlernummer: %d",e);
				if (e) {
					if (!(((CIstoolApp*) AfxGetApp())->AutoFlag) && !shop->m_noerrmsg) {
                        if (nMissingFiles < 20) {
                            missingfiles.AddTail(file);
                        } 
                        nMissingFiles++;
                    }
					if (shop->myMsgBox(nr + "\n" + shop->m_Catalog +"\\"+ file + " Datei nicht gefunden \n",MB_OKCANCEL|MB_ICONEXCLAMATION,3)//(int) shop->m_noerrmsg * 10)
						!= IDOK) goto abort; else { ++done;	goto nosave; }
				} else {
					shop->myMsgBox("\n" + shop->m_Catalog +"\\"+ file + "\nDatei konnte vom Server geladen werden\n",MB_OKCANCEL|MB_ICONEXCLAMATION,999 /* Nur loggen, nicht per MsgBox ausgeben! */);
					++done; goto nosave;
				}
			}
			CFileStatus status;
			cf->GetStatus(status);
			delete cf;

			if (shop->m_destin) { // FTP Kopieren
				if (IsPicture(pfo)) {
					if (shop->m_nopics) {
						pfo->Modified = FALSE; // auch später nicht mehr übertragen
						++done;	
						goto nosave;
					}
				}
				if (shop->incr_save) {
					DWORD dwStart = ::GetTickCount();
					BOOL bModified = u->isContentModified(shop);
					dwDiffModifiedCheck = ::GetTickCount() - dwStart;
					if (! // nicht übertragen
						 (bModified) // wenn unverändert 
						 ) {
							 if ( !((shop->LastSaved == 0) && pfo->cgi) ){  //cgi-files immer nach DB anlegen übertragen   
								++done;	
								goto nosave;
							 }
					}
				}
				
			} else {
				if ((status.m_mtime < shop->LastSavedLoc)) { //lokal alle Dateien
					++done;	
					goto nosave;
				}
			}
		}
		if (shop->m_destin) { // FTP Kopieren
			int ttype;
			if (CUtil::IsAscii(file))  // A oder I  übertragung 
				ttype = FTP_TRANSFER_TYPE_ASCII;
			else
				ttype = FTP_TRANSFER_TYPE_BINARY;
			dlg->SetStatus("übertrage "+ file);
			// ins cgi Verzeichnis ?
			if ((pfo->cgi) || CFtpUtils::isCgiTarget(file))
				// *.pm/pl/ipl/cgi auch ins cgi
			{
				int e;
				if ( e = FtpTransferFile(shop->m_Catalog +"\\"+ file,
					shop->m_ftpwwwroot + "/" + shop->CgiOnServer + "/" +file,ttype,dwDiffFTPTransfer))
					{
						CString adde;
//							shop->myMsgBox(shop->m_ftpwwwroot + "/" + shop->CgiOnServer + "/" +file + "\n");
						if (e==12003) {
                            int verz_anlegen = FALSE;
                            if (shop->m_afe == 0) { //  nachfragen! Bei m_afe > 0 werden Verzeichnisse automatisch angelegt
							    verz_anlegen = ( shop->myMsgBox("Die Datei \"" + file + "\" kann nicht ins CGI-Verzeichnis übertragen werden:\n" +
								    shop->m_ftpwwwroot + "/" + shop->CgiOnServer + "\n" + "möglicherweise existiert das Verzeichnis noch nicht\n"
								    + "Soll ShopPilot versuchen, das Verzeichnis anzulegen ?\n\n"
								    + "Hinweis: ShopPilot kann nicht für alle WebServer Konfigurationen die\n"
								    + "Dateiatribute setzen, diese müssen Sie anschliessend  einmalig von Hand\n "
								    + "z.Bsp. mit WS_FTP setzen. Das ist im Handbuch ausführlich beschrieben.",MB_YESNO|MB_ICONQUESTION,(int) shop->m_noerrmsg * 10)
									== IDOK);
                            }
                            else
                            {
                                verz_anlegen = IDYES;  // über Option bereits festgelegt, dass Verzeichnisse automatisch angelegt werden sollen
                            }
                            if (verz_anlegen == IDYES) {
								CString p = CFtpUtils::GetParentDirectory(shop->CgiOnServer + "/" +file);
								if (CFtpUtils::MakeFTPDir(p,myftpc,shop)) { //anlegen versuchen
										if (e = FtpTransferFile(shop->m_Catalog +"\\"+ file,
												shop->m_ftpwwwroot + "/" + shop->CgiOnServer + "/" +file,ttype,dwDiffFTPTransfer))
                                        {;}
										else goto cgiftpok;
								}
                                else
                                {
                                    adde = "\nDas Anlegen des Verzeichnisses " + p + " auf dem Server ist misslungen!\n";
                                }
                            }
                        }
                        if (e==12031 || e==12030) {
                            // Erneuter Verbindungsaufbau bitte
                            if (!CFtpUtils::GetConnection(TRUE, shop, &pInetSession, dlg, &myftpc)) {  
                                shop->myMsgBox("Wiederholt Verbindungsprobleme mit dem Server!\nDie Übertragung wird abgebrochen.",MB_OK|MB_ICONEXCLAMATION);
                                goto abort;
                            }
                            else {
                              // letzter Versuch
                              if (e = FtpTransferFile(shop->m_Catalog +"\\"+ file,
                                  shop->m_ftpwwwroot + "/" + shop->CatalogOnServer + "/" +file,ttype,dwDiffFTPTransfer)) {;}
                              else goto cgiftpok;
                            }
                        }
                        if (e==12007 || e==-1) goto abort;
						CString s; s.Format("%d",e);
						if (shop->myMsgBox("Datei kann nicht ins CGI-Verzeichnis übertragen werden:\n" +
						shop->m_Catalog +"\\"+ file+"\nFehler:" + s + adde,MB_OKCANCEL|MB_ICONEXCLAMATION)
						!= IDOK) goto abort;
						else u->md5 = ""; //später noch mal

					}
cgiftpok:			// Datieattribute setzen
 					if (file== shop->iboshop.GetFilename()) {
 						if (!CFtpUtils::SetCgiMode(shop->m_ftpwwwroot + "/" + shop->CgiOnServer + "/" + file,shop))
 							shop->myMsgBox("Dateiattribute von " +  file + " konnten nicht gesetzt werden",MB_OKCANCEL|MB_ICONEXCLAMATION,(int) shop->m_noerrmsg * 10);
 						// auch bei existierendem Verzeichnis
                        CString p = CFtpUtils::GetParentDirectory(shop->CgiOnServer + "/" +file);
 						CString px = CFtpUtils::GetParentDirectory(p);
 						if (px.FindOneOf("/\\") < 0) // letztes Verzeichnis
 							if (!CFtpUtils::SetCgiDirMode(shop->m_ftpwwwroot + "/" + p,shop)) 
 							    shop->myMsgBox("Dateiattribute von " +  file + " konnten nicht gesetzt werden");
 					}
					++done;	
					pfo->Modified = FALSE;
			} else {
				if (!m_cgionly) {  // evtl nur cgi-Dateien übertragen
					int e;
					if (e = FtpTransferFile(shop->m_Catalog +"\\"+ file,
						shop->m_ftpwwwroot + "/" + shop->CatalogOnServer + "/" + file,ttype,dwDiffFTPTransfer))
						{
							CString adde;
    						//	shop->myMsgBox(shop->m_ftpwwwroot + "/" + shop->CatalogOnServer + "/" +file + "\n");
							if (e==12003) {
								int verz_anlegen = FALSE;
								if (shop->m_afe == 0) { //  nachfragen! Bei m_afe > 0 werden Verzeichnisse automatisch angelegt
									verz_anlegen = AfxMessageBox("Die Datei \"" + file + "\" kann nicht ins Shop-Verzeichnis übertragen werden:\n" +
									shop->m_ftpwwwroot + "/" + shop->CatalogOnServer + "\n" + "möglicherweise existiert das Verzeichnis noch nicht\n"
									+ "Soll ShopPilot versuchen das Verzeichnis anzulegen ?",MB_YESNO|MB_ICONQUESTION);
								}
								else
								{
									verz_anlegen = IDYES;  // über Option bereits festgelegt, dass Verzeichnisse automatisch angelegt werden sollen
								}
								if (verz_anlegen == IDYES) {
									CString p = CFtpUtils::GetParentDirectory(shop->CatalogOnServer + "/" +file);
									if (CFtpUtils::MakeFTPDir(p,myftpc,shop)) { //anlegen versuchen
										if (e = FtpTransferFile(shop->m_Catalog +"\\"+ file,
											shop->m_ftpwwwroot + "/" + shop->CatalogOnServer + "/" +file,ttype,dwDiffFTPTransfer)) 
										{;}
										else goto shopftpok; // Datei erfolgreich übertragen
									}
									else
									{
										adde = "\nDas Anlegen des Verzeichnisses " + p + " auf dem Server ist misslungen!\n";
									}
								}
							}
							if (e==12031 || e==12030) {
								// Erneuter Verbindungsaufbau bitte
								if (!CFtpUtils::GetConnection(TRUE, shop, &pInetSession, dlg, &myftpc)) {   
									shop->myMsgBox("Wiederholt Verbindungsprobleme mit dem Server!\nDie Übertragung wird abgebrochen.",MB_OK|MB_ICONEXCLAMATION);
									goto abort;
								}
								else {
								// letzter Versuch
								if (e = FtpTransferFile(shop->m_Catalog +"\\"+ file,
									shop->m_ftpwwwroot + "/" + shop->CatalogOnServer + "/" +file,ttype,dwDiffFTPTransfer)) {;}
								else goto shopftpok;
								}
							}
							if (e==12007 || e==-1) goto abort;

							CString s; s.Format("%d",e);
							if (shop->myMsgBox("Datei kann nicht ins Shop-Verzeichnis übertragen werden:\n" +
							shop->m_Catalog +"\\"+ file +"\nFehler:" + s,MB_OKCANCEL|MB_ICONEXCLAMATION,(int) shop->m_noerrmsg * 10)
							!= IDOK) goto abort;
							else u->md5 = ""; //später noch mal
						}
		shopftpok:
						++done;
						pfo->Modified = FALSE;
				} else {
					u->md5 = ""; // Später erneut übertragen!
					done++;
				}
			}
		} else  {// lokal kopieren
            CString dest = shop->m_LocalWeb + "\\" + shop->CatalogOnServer;

			if (shop->m_LocalWeb.IsEmpty()) {
 				shop->myMsgBox("Kann nicht Erstellen!\nEs ist kein Verzeichnis für den lokalen Web-Server angegeben (unter Erstellen|Optionen).\nLegen Sie das Shop-Verzeichnis und das CGI-BIN-Verzeichnis lokal an.\nSiehe auch Hilfe zu \"Web Server einrichten\" und \"Shop generieren\".",
				MB_ICONEXCLAMATION);
				goto abort;
			}
			if (shop->m_Catalog.CompareNoCase(dest)	|| pfo->cgi) {
				// CGI trotzdem kopieren
				dlg->SetStatus("kopiere "+ file);
				if (pfo->cgi) { // ins cgi Verzeichnis ?
					CString s1;
					s1 = shop->m_LocalWeb + "\\" + shop->LocCgiOnServer;
					if (!CUtil::DirExists(s1)) 	goto abort;
					if(!CopyFile(shop->m_Catalog +"\\"+ file,s1 +"\\"+ file, FALSE)) {
							CString s; s.Format("%d",GetLastError());
		 					if (shop->myMsgBox("Datei kann nicht ins CGI-Verzeichnis kopiert werden:\n" +
							shop->m_Catalog +"\\"+ file +"\nFehler:" + s,MB_OKCANCEL|MB_ICONEXCLAMATION,(int) shop->m_noerrmsg * 10)
								!= IDOK) goto abort;
							else u->md5 = ""; //später noch mal
						}
						++done;	
				} else {
					CString s1;
					s1 = shop->m_LocalWeb + "\\" + shop->CatalogOnServer; 
					if (!CUtil::DirExists(s1)) 	goto abort;
					if(!CopyFile(shop->m_Catalog +"\\"+ file,
						s1 + "\\"+ file,FALSE)) {
							CString s; s.Format("%d",GetLastError());
			 				if (shop->myMsgBox("Datei kann nicht ins Shop-Verzeichnis kopiert werden:\n" +
							shop->m_Catalog +"\\"+ file +"\nFehler:" + s,MB_OKCANCEL|MB_ICONEXCLAMATION,(int) shop->m_noerrmsg * 10)
								!= IDOK) goto abort;
							else u->md5 = ""; //später noch mal
						}
						++done;
				}
			}
		}

		nosave:			
		dlg->SetPos(done);
		pdoc->myufiles.GetNext(pos);

		DWORD dwEnd = ::GetTickCount();
		// Nur relevante Zeitspannen ausgeben (> 1 sec)
		if (dwEnd-dwStart > 1000) { 
			CString tmp;
			tmp.Format("file processed in %.1f s (modify-check: %.1f s, transfer: %.1f s) (file: %s)\n", 
				(dwEnd-dwStart)/1000., 
				dwDiffModifiedCheck / 1000.,
				dwDiffFTPTransfer / 1000.,
				file
			);
			strLog += tmp;
		}
	}

	abort:
	    // bei Fehlerabbruch
		if (pos) u->md5 = ""; //ist nicht üebrtragen worden

	    // Liste updaten
		pos = pdoc->myufiles.GetHeadPosition();
		while (pos) {
			CUniqueFile* u = pdoc->myufiles.GetAt(pos);
			if (!u->pcfile) { // Datei nicht mehr vorhanden
				delete u;
				POSITION delpos = pos;
				pdoc->myufiles.GetNext(pos);
				pdoc->myufiles.RemoveAt(delpos);
			} else {
				pdoc->myufiles.GetNext(pos);
			}
		}
		
		if (pInetSession) 
			delete pInetSession;
		if (myftpc)	
			delete myftpc;
		delete dlg;

		
		{
			CString tmp;
			tmp.Format("*** DONE IN %.1f s ***", (::GetTickCount() - dwStartFunc) / 1000.);
			strLog += tmp;
		}

		pdoc->m_shop.myLogLine("ftp transfer", "\n[\n"+strLog+"\n]\n");
}

// Funktion misst die Zeit, die beim FTP-Transfer benötigt wird und 
// schreibt die Zeit in den Parameter dwNeededTime
int CCopyfilesDlg::FtpTransferFile(CString local, CString remote, DWORD ttype, DWORD &dwNeededTime) {
	DWORD dwStart = ::GetTickCount();
	int res = FtpTransferFile(local, remote, ttype);
	dwNeededTime = ::GetTickCount() - dwStart;
	return res;
}


int CCopyfilesDlg::FtpTransferFileExt(CString local, CString remote, DWORD ttype)
{
	return CFtpUtils::PutFileExt(local, remote, ttype);
}

//sre neu 17.02.2003
int CCopyfilesDlg::FtpTransferFile(CString local, CString remote, DWORD ttype)
{
/*
	CString progdir = CUtil::GetProgDir() + "\\winscp.com";
	//CString params = " /command \"open sftp://web4:Kxzu2Tee@shoppilot.de\" \"put " + local + " " + remote + " -transfer=ascii\" & pause";

	CString params = " /command \"open sftp://web4:Kxzu2Tee@shoppilot.de\" \"ls\"";


	CUtil::StartProgram(progdir, CString(""), params , TRUE, FALSE);
	return 0;
*/

   if (pISTOOLDOC->m_shop.m_usesftp) {
	   return FtpTransferFileExt(local, remote, ttype);
   } else {
		BOOL reconnect = FALSE;
		if (m_nReconnectAfter) {
			DWORD dwNow = ::GetTickCount();
			if ((dwNow - m_dwFtpConnected) > (DWORD)(m_nReconnectAfter * 1000)) {
				reconnect = TRUE;
			}
		}

		if (CFtpUtils::GetConnection(reconnect, shop, &pInetSession, dlg, &myftpc)) {
			// Falls Neuverbindung erzwungen wurde hier die neue Connection-Time speichern
			if (reconnect) m_dwFtpConnected = ::GetTickCount();
			CString status1, status2;
			status1 = local;
			status2 = remote;
			if (local.GetLength() > 60) {  // String sollte wenigstens 60 Zeichen lang sein, dann sehen wir weiter
				int pos;
            
				if ( ( pos = local.Find("\\",55) ) == -1)      // Nach Backslash suchen
					pos = local.Find("/",55);                  // nix, weiter nach Slash suchen

				if ( pos > -1 )
					status1 = local.Left(pos+1) + " " + local.Mid(pos+1);
			}

			if (remote.GetLength() > 60) {  // String sollte wenigstens 60 Zeichen lang sein, dann sehen wir weiter
				int pos;
				if ( ( pos = remote.Find("/",55) ) > -1 )  // remote nur nach "/" suchen
					status2 = remote.Left(pos+1) + " " + remote.Mid(pos+1);
			}

			dlg->SetStatus("übertrage " + status1);
			dlg->SetStatus2("nach " + status2);
			if (!myftpc->PutFile(local,remote,ttype)) 
			{
				int e = GetLastError();
				if ((e==12031) || (e==12030) )  {
					 // Verbindung neu aufbauen
					if (CFtpUtils::GetConnection(TRUE, shop, &pInetSession, dlg, &myftpc))  {  //2. Versuch
						dlg->SetStatus("2. Versuch " + local);
						if (!myftpc->PutFile(remote,local,ttype))  
						{
							int e = GetLastError();
							return e;
						}
						return 0; //ok im 2. Versuch
					}
					return -1; //kein Verbindunbgsaufbau
				} else if (e == 12003) { // Extended Error Msg available
					DWORD dwError = 0;
					TCHAR buffer[50000] = "";
					DWORD dwBufferLength = 50000;
					if (InternetGetLastResponseInfo(&dwError, (LPSTR)&buffer, &dwBufferLength)) {
						CString msg = "";
						msg.Format("Erweiterte Fehlermeldung:\ndwError: %d\nErrMsg\n-------\n%s\n", dwError, buffer);
						/* 
							Evtl. muss nur das Verzeichnis angelegt werden,
							was allerdings auch wieder von den Benutzereinstellungen abhängt.
							Dann wäre die Fehlermeldung nicht anzuzeigen.
							Bei allen anderen Fehlern aber schon...
							Also: Erweiterte Meldung gar nicht anzeigen, sondern nur im Log ausgeben.
						*/
						pISTOOLDOC->m_shop.myLogLine("ftp transfer", "\n[\n"+msg+"\n]\n");
					}
				}
				if (e==2) { //lokale Datei existiert nicht
					// versuche das file remote zu laden
					if (myftpc->GetFile(local,remote,ttype)) 
					{
						e=0;
						dlg->SetStatus2("Datei vom Server herunterladen...");
					}
				}
				return e; //anderer Fehler	
			} 
			return 0; //ok
		}
		return -1; //kein Verbindunbgsaufbau
   }
}

int CCopyfilesDlg::FtpGetServerFile(CString local, CString remote, DWORD ttype)
{
	if(pISTOOLDOC->m_shop.m_usesftp)
		return 0; //bei SFTP nicht möglich

	if (CFtpUtils::GetConnection(FALSE, shop, &pInetSession, dlg, &myftpc)) {
        CString status1, status2;
        status1 = local;
        status2 = remote;

        dlg->SetStatus("übertrage " + status2);
        dlg->SetStatus2("nach " + status1);
		if (!myftpc->GetFile(remote,local,ttype)) 
		{
			int e = GetLastError();
			if ((e==12031) || (e==12030) )  {
				 // Verbindung neu aufbauen
				if (CFtpUtils::GetConnection(TRUE, shop, &pInetSession, dlg, &myftpc))  {  //2. Versuch
                    dlg->SetStatus("2. Versuch " + local);
					if (!myftpc->GetFile(remote,local,ttype))  
					{
						int e = GetLastError();
						return e;
					}
					return 0; //ok im 2. Versuch
				}
				return -1; //kein Verbindunbgsaufbau
			}
			return e; //anderer Fehler	
		} 
		return 0; //ok
	}
    return -1; //kein Verbindunbgsaufbau
}

BOOL  CCopyfilesDlg::IsPicture(CFileObj *pfo) {
	if	(
		(!pfo->GetExtension().CompareNoCase("zip")) ||
		(!pfo->GetExtension().CompareNoCase("exe")) ||
		(!pfo->GetExtension().CompareNoCase("gif")) ||
		(!pfo->GetExtension().CompareNoCase("jpg")) ||
		(!pfo->GetExtension().CompareNoCase("png")) ||
		(!pfo->GetExtension().CompareNoCase("pdf")) ||
		(!pfo->GetExtension().CompareNoCase("jpeg"))
		)
		return true;
	return false;
}