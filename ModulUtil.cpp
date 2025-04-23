#include "stdafx.h"
#include "modulutil.h"
#include "util.h"
#include "istool.h"
#include "istooldoc.h"
#include "Regex.h"
#include "MD5Checksum.h"



CIstoolDoc *CModulUtil::m_pdoc;
CModulInfoList CModulUtil::m_infoList;




CModulUtil::CModulUtil(void)
{
}

CModulUtil::~CModulUtil(void)
{
}

BOOL CModulUtil::GetModuleInfo(CString filename, CModulInfo* pInfo) 
{
	CString modulname = "";
	CString version = "";
	CString beschreibung = "";
	CString seiten = "";
	CString outdir = "";
	int module_script_version=1;

	CStdioFile f;
	CString line = "";

	if (!f.Open(filename, CFile::modeRead)) return FALSE;

	// Infobereich auslesen!
	if (!f.ReadString(line)) return FALSE;		// 1. Zeile --> Trenner

	if (line == "; mod file v2 - do not change this line!") {
		// Neues Dateiformat
		module_script_version=2;
		CString curSection = "";

		while (f.ReadString(line))
		{
			CStringArray matches;
			if (CRegex::Match(line, "^\\b*;")) {
				// Kommentar
			} else if (line == "") {
				// Leerzeile
			} else if (CRegex::Match(line, "^\\b*\\[{.+?}\\]", 0, &matches)) {
				// Sektion
				curSection = matches[0];
			} else if (CRegex::Match(line, "^\\b*{[a-z0-9\\-_]+}={.*}$", 0, &matches)) {
				// Key/Val
				CString key = matches[0];
				CString val = matches[1];

				if (curSection == "startinfo") {
					if (key == "module") modulname = val;
					else if (key == "version") { version = val; }
					else if (key == "reserved_pages") { seiten = val; }
					else if (key == "description") { beschreibung = val; beschreibung.Replace("\\n", "\n"); }
					else if (key == "targetdir") { outdir = val; }
				} else if (curSection == "required_modules") {
					if (key == "module") { 
						CStringArray version;
						if (CRegex::Match(val, "{[^\\[]+}\\[{.+?}\\]", 0, &version)) {
							pInfo->requiredModules.AddTail(new CModulRequired(version[0], version[1])); 
						} else {
							pInfo->requiredModules.AddTail(new CModulRequired(val, "")); 
						}
					}	
				} else if (curSection == "editable_files") {
					if (key == "file") { pInfo->editablefiles.AddTail(val); }
				} else if (curSection == "additional_files") {
					if (key == "file") { pInfo->additionalFiles.AddTail(val); }
				} else if (curSection == "install") {
					if (key == "info") pInfo->install_title = val;
					else if (key == "description") { pInfo->install_description = val; pInfo->install_description.Replace("\\n", "\n"); }
					else if (key == "cmd") { pInfo->install_operations.AddTail(val); }
					else if (key == "final_message") { pInfo->install_final_description = val; pInfo->install_final_description.Replace("\\n", "\n"); }
				} else if (curSection == "uninstall") {
					if (key == "info") pInfo->uninstall_title = val;
					else if (key == "description") { pInfo->uninstall_description = val; pInfo->uninstall_description.Replace("\\n", "\n"); }
					else if (key == "cmd") { pInfo->uninstall_operations.AddTail(val); }
					else if (key == "final_message") { pInfo->uninstall_final_description = val; pInfo->uninstall_description.Replace("\\n", "\n"); }
				}
			}
		}
	} else {
		// Altes Dateiformat
		module_script_version=1;
		if (!f.ReadString(modulname)) return FALSE;	// 2. Zeile --> Modulname
		if (!f.ReadString(version)) return FALSE;	// 3. Zeile --> Versionsnummer
		if (!f.ReadString(seiten)) return FALSE;	// 3. Zeile --> Versionsnummer

		while (f.ReadString(line))	// ab 5. Zeile --> Modulbeschreibung
		{
			int iPos = line.Find("---", 0);
			if (iPos == 0)
			{ 
				int iPos2 = line.Find("---", iPos+1); //Section suchen
				CString sectionname = line.Mid(iPos+3, iPos2-3); //Namen der Section holen
				CString endsectionname = "---END_" + sectionname + "---";
				if (sectionname == "EDITABLEFILES") { //Section EDITABLEFILES
					do {
						f.ReadString(line);
						if (line != endsectionname) {
							line.Replace("/", "\\");
							pInfo->editablefiles.AddTail(line); 
						}
					} while (line != endsectionname);
				}
				if (sectionname == "TARGETDIR") { //Section EDITABLEFILES
					do {
						f.ReadString(line);
						if (line != endsectionname) {
							line.Replace("/", "\\");
							outdir = line; 
						}
					} while (line != endsectionname);
				}
			} else {
				if (line.CompareNoCase("___endinfo___")  == 0){ 
					break;	
				}
				beschreibung += line + "\n";
			}
		}

		// Erst alle Zeilen innerhalb eines __install__/__endinstall__
		// bzw __uninstall__/__enduninstall__ -Blocks in Liste einlesen
		BOOL inBlock = FALSE;
		int nSubBlock = 0;
		while (f.ReadString(line))
		{
			if (inBlock)
			{
				if (line != "___endinstall___") {
					if (line == "---") {
						nSubBlock++;
					} else if (line == "") {
					} else if (CRegex::Match(line, "^\\b*#")) {
					} else {
						if (nSubBlock == 0) {
							pInfo->install_title = line;
						} else if (nSubBlock == 1) {
							pInfo->install_description += line + "\n";
						} else if (nSubBlock == 2) {
							pInfo->install_operations.AddTail(line);
						} else if (nSubBlock == 3) {
							pInfo->install_final_description += line + "\n";
						}
					}
				}
				else break;
			} else if (line == "___install___") {
				inBlock = TRUE;
			}
		}

		inBlock = FALSE;
		nSubBlock = 0;
		while (f.ReadString(line))
		{
			if (inBlock)
			{
				if (line != "___enduninstall___") {
					if (line == "---") {
						nSubBlock++;
					} else if (line == "") {
					} else if (CRegex::Match(line, "^\\b*#")) {
					} else {
						if (nSubBlock == 0) {
							pInfo->uninstall_title = line;
						} else if (nSubBlock == 1) {
							pInfo->uninstall_description += line + "\n";
						} else if (nSubBlock == 2) {
							pInfo->uninstall_operations.AddTail(line);
						} else if (nSubBlock == 3) {
							pInfo->uninstall_final_description += line + "\n";
						}
					}
				}
				else break;
			} else if (line == "___uninstall___") {
				inBlock = TRUE;
			}
		}
		// falls bei v1 kein Targtdir angegeben ist ist der Modulname das Targetdir
		if (!outdir.GetLength()) {
			outdir = filename.Right(filename.GetLength() - filename.ReverseFind('\\') - 1);;
			outdir = outdir.Left(outdir.ReverseFind('.'));
		}
	}
	
	f.Close();

	pInfo->name = modulname;
	pInfo->version = version;
	pInfo->beschreibung = beschreibung;
	pInfo->seiten = seiten;
	pInfo->datei_abs = filename;
	pInfo->datei_rel = filename.Right(filename.GetLength() - filename.ReverseFind('\\') - 1);
	pInfo->outdir = outdir;

	// Seitenbereiche zuordnen
	int i = 0;
	CString cur = "";
	seiten.Remove(' '); seiten.Remove('\r'); seiten.Remove('\n');
	while (i != -1) {
		cur = seiten.Tokenize(",", i);
		int ipos = cur.Find("-", 0);
		if (ipos > -1) {	// Seitenbereich
			int iVon = atoi(cur.Left(ipos));
			int iBis = atoi(cur.Mid(ipos+1,cur.GetLength()-ipos));
			for (int j=iVon; j<=iBis; j++) { 
				pInfo->AddReservedPageID(j); 
			}
		} else {			// einzelne Seite
			pInfo->AddReservedPageID(atoi(cur));
		}
	}

	return TRUE;
}

void CModulUtil::GetInstalledModules(CIstoolDoc* pdoc, CModulInfoList* pOut) 
{
	VERIFY(pOut && pdoc);
	while (pOut->GetCount() > 0) delete pOut->RemoveTail();

	CString modul = "";
	CString projdir = pdoc->GetPathName();
	projdir = projdir.Left(projdir.ReverseFind('\\'));
    //"d:\\work\\tabshop_news\\wa_modul_0_1.mod";

	// Mehrfach auftretende Module zusammenfassen
	// Fehler trat aus irgendeinem Grunde damals auf: 
	// Bei Installation eines Moduls war es mehrmals gespeichert
	{
		// Temp. Liste erzeugen
		CStringList lOut;
		POSITION pos = pdoc->m_module.GetHeadPosition();
		while (pos) {
			CString modul = pdoc->m_module.GetAt(pos);
			if (!lOut.Find(modul)) {
				lOut.AddTail(modul);				
			}
			pdoc->m_module.GetNext(pos);
		}

		// Temp. Liste speichern
		pdoc->m_module.RemoveAll();
		pos = lOut.GetHeadPosition();
		while (pos) {
			pdoc->m_module.AddTail(lOut.GetAt(pos));
			lOut.GetNext(pos);
		}
	}
	
	POSITION pos = pdoc->m_module.GetHeadPosition();
	while (pos) 
	{
		modul = projdir + "\\" + pdoc->m_module.GetAt(pos);
		
		if (CUtil::FileExists(modul)) {
			CModulInfo* pInfo = new CModulInfo;
			if (CModulUtil::GetModuleInfo(modul, pInfo))
				pOut->AddTail(pInfo);
			else 
				AfxMessageBox("Fehler im Modul:\n" + modul);
		}
		
		pdoc->m_module.GetNext(pos);
	}
}

void CModulUtil::GetAvailableModules(CModulInfoList* pOut)
{
	VERIFY(pOut);
	while (pOut->GetCount() > 0) delete pOut->RemoveTail();

	CString modul = "";
	CString dir = CUtil::GetProgDir();
	dir += "\\..\\ep-modules";	// Hier liegen die Module
    
	// Alle Dateien *.mod dort suchen
	CFileFind ff;
	if (ff.FindFile(dir + "\\*.mod"))
	{
		while (ff.FindNextFile())
		{
			CString ext = ff.GetFilePath();
			ext = ext.Right(ext.GetLength() - ext.ReverseFind('.') - 1);
			if (ext.CompareNoCase("mod") != 0) continue;
			CModulInfo* pinfo = new CModulInfo;
			if (CModulUtil::GetModuleInfo(ff.GetFilePath(), pinfo)) 
			{
				//// Modul eintragen
				//int i = m_list.GetItemCount();
				//m_list.InsertItem(i, pinfo->name);
				//m_list.SetItemText(i, 1, pinfo->version);
				//m_list.SetItemData(i, (DWORD) pinfo);
				pOut->AddTail(pinfo);
			} else delete pinfo;
		}
		CString ext = ff.GetFilePath();
		ext = ext.Right(ext.GetLength() - ext.ReverseFind('.') - 1);
		if (ext.CompareNoCase("mod") != 0) return;
		CModulInfo* pinfo = new CModulInfo;
		if (CModulUtil::GetModuleInfo(ff.GetFilePath(), pinfo)) 
		{
			// Modul eintragen
			/*int i = m_list.GetItemCount();
			m_list.InsertItem(i, pinfo->name);
			m_list.SetItemText(i, 1, pinfo->version);
			m_list.SetItemData(i, (DWORD) pinfo);*/
			pOut->AddTail(pinfo);
		} else delete pinfo;
	}
	return;
}

void CModulUtil::ModuleInit() {
	m_pdoc = pISTOOLDOC;
	GetInstalledModules(m_pdoc, &m_infoList);
}



#include "dbstatusdlg.h"
#include "sqltodataobj.h"
BOOL CModulUtil::ModuleInstall(CString filename, CString target_dir, BOOL bInstall)
{
	CString source_dir			= ""; // Quellverz. (d:\test)
//	CString target_dir			= ""; // Zielverz.
	CString modulfile_source	= ""; // Dateiname inkl. Pfad (d:\test\xxx.mod)
	CString modulfile_target	= ""; // "
	CString modulfile_name		= ""; // xxx.mod
	CString modulname			= ""; // xxx
	CString version				= "";		
	CString beschreibung		= "";
	CWaitCursor w;
	CStdioFile f;
	CString line;

	// Verzeichnisse und Dateinamen bestimmen
	source_dir			= filename.Left(filename.ReverseFind('\\'));
//	target_dir			= p->GetPathName();
//	target_dir			= target_dir.Left(target_dir.ReverseFind('\\'));
	modulfile_source	= filename;
	modulfile_name		= filename.Right(filename.GetLength() - filename.ReverseFind('\\') - 1);
	modulname			= modulfile_name.Left(modulfile_name.ReverseFind('.'));
	modulfile_target	= target_dir + "\\" + modulfile_name;
	CMapStringToString mapping; // Speichern der zu überschreibenden bzw. nicht zu überschreibenden Dateien in einem Hash
	CModulInfo* pinfo = NULL;
	// Info des Moduls auslesen
	if (bInstall) 
	{
		pinfo = new CModulInfo;
		if (!CModulUtil::GetModuleInfo(filename, pinfo))
		{
			AfxMessageBox("Moduldatei" + filename + " konnte nicht korrekt verarbeitet werden!");
			delete pinfo;
			return FALSE;
		}
//		if (!IsInstallationAllowed(pinfo)) { delete pinfo; return FALSE; }
	}

	if (bInstall) {
		// Testen ob eine Seite im reservierten Bereich schon belegt ist
		CString resPagesErr = "";
		for (int iCheck = 0; iCheck < MODUL_PAGE_RANGE; iCheck++) {
			int iPagenr = pinfo->seiten_arr[iCheck];
			// Forms nötig?
			if (iPagenr) {
				POSITION i = m_pdoc->mypages.GetHeadPosition();
				while (i) {
					CPage* pg = m_pdoc->mypages.GetAt(i);
					if (atoi(pg->GetIdNr()) == iPagenr) { // Schon vorhanden!
						resPagesErr += CString(pg->GetIdNr()) + " (" + pg->GetTitleText() + ")\n";
					}
					
					m_pdoc->mypages.GetNext(i);
				}
			}
		}
		if (!resPagesErr.IsEmpty()) {
			resPagesErr = "Installation kann nicht durchgeführt werden!\n\
Folgende für das Modul reservierte Seitennummern sind schon belegt:\n" + resPagesErr;
			AfxMessageBox(resPagesErr);
			delete pinfo;
			return FALSE;
		}

	} 

	if (bInstall) // Wenn installiert wird müssen erst alle Files kopiert werden
	{	
		// Kopieren der Moduldateien
		CFileFind ff;
		if (ff.FindFile(modulfile_target))
		{ 
			// Moduldatei schon vorhanden
			if (AfxMessageBox("Datei\n" + modulfile_target + "\nüberschreiben?", MB_YESNO) == IDNO) {
				delete pinfo;
				return FALSE;
			}
		}

		// Kopieren durchführen
		DWORD dwAttrs = GetFileAttributes(modulfile_target); 
        if (dwAttrs & FILE_ATTRIBUTE_READONLY) 
        { 
            SetFileAttributes(modulfile_target, 
                dwAttrs - FILE_ATTRIBUTE_READONLY); 
        } 

		BOOL bState = CopyFile(modulfile_source, modulfile_target, FALSE);
		if (!bState)
		{ 
			// Fehler: Moduldatei konnte nicht kopiert werden!
			DWORD dw = GetLastError();
			CString err = "";
			if (FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | 
				FORMAT_MESSAGE_IGNORE_INSERTS, NULL, dw, 
				MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR) &err, 0, NULL ))
			{
				// Fehlermeldung erzeugen
				AfxMessageBox(err);
			}
			delete pinfo;
			ff.Close();
			return FALSE;
		}


		POSITION pos = pinfo->editablefiles.GetHeadPosition();
				
		while (pos)
		{
			CString file = pinfo->editablefiles.GetAt(pos);
			mapping.SetAt(target_dir + "\\" + file, "0");	 // nicht überschreiben
			pinfo->editablefiles.GetNext(pos);
		}
			


		BOOL bDontAutoaddModuleNameToTargetDir = FALSE;
		if (pinfo->outdir.GetLength()) {
			target_dir += "\\" + pinfo->outdir;
			bDontAutoaddModuleNameToTargetDir = TRUE;
		}

		// Kopieren der fürs Modul benötigten Files (nur Installation)
		CString source = source_dir + "\\" + modulname;
		CString target = target_dir;
		if (!bDontAutoaddModuleNameToTargetDir) {
			target += "\\" + modulname;
		}
		int overwritemode = -1;
		BOOL askoverwrite = TRUE;
		TRACE("source: %s target: %s\n",source,target);
		CopyDirRecursiveSilent(source, target, target, TRUE, &askoverwrite, &overwritemode, &mapping);
	}


	// Alle Daten stehen ab jetzt in pinfo!
	CString curTitle = "";
	CString curDescription = "";
	CStringList* curAdditionalFiles = &pinfo->additionalFiles;
	CStringList* curOps = 0;
	CString curFinalDescription = "";

	if (bInstall)
	{
		curTitle = pinfo->install_title;
		curDescription = pinfo->install_description;
		curOps = &pinfo->install_operations;
		curFinalDescription = pinfo->install_final_description;
	} else {
		curTitle = pinfo->uninstall_title;
		curDescription = pinfo->uninstall_description;
		curOps = &pinfo->uninstall_operations;
		curFinalDescription = pinfo->uninstall_final_description;
	}
	
	// Zeilen aus der Liste abarbeiten
	POSITION opos = curAdditionalFiles->GetHeadPosition();
	while (opos)
	{
		CString file = curAdditionalFiles->GetAt(opos);

		{
			CStringList err;
			SQLtoDataObj* sdo = new SQLtoDataObj(m_pdoc, &err, SQLtoDataObj::CalledBy::modulinstallation);		
			CString line = "";
			if (bInstall) {
				line = "INSERT INTO EXTFILES (FILE) VALUES ('"+file+"')";
			} else {
				line = "DELETE FROM EXTFILES WHERE FILE = '"+file+"'";
			}
			CString quotedline = line;
			quotedline.Replace(",","\\,");
			sdo->Create("Q,0," + quotedline); 

			delete sdo;
		}
		curAdditionalFiles->GetNext(opos);
	}
	
	opos = curOps->GetHeadPosition();
	while (opos)
	{
		CString line = curOps->GetAt(opos);

		{
			CStringList err;
			SQLtoDataObj* sdo = new SQLtoDataObj(m_pdoc, &err, SQLtoDataObj::CalledBy::modulinstallation);		
			CString quotedline = line;
			quotedline.Replace(",","\\,");
			if (sdo->Create("Q,0," + quotedline)) 
			{
				if (err.GetCount())
				m_pdoc->SetModifiedFlag();
			} else {
			}
			delete sdo;
		}

		curOps->GetNext(opos);
	}

	
	// Neue Daten in SP einbinden
//	m_pdoc->InitDataLinks();
//	m_pdoc->WriteCgi(m_pdoc->m_shop.logotext);	// das erste CGI für Schnellansicht erzeugen

	m_pdoc->m_module.AddTail(pinfo->datei_rel);

	if (bInstall) delete pinfo;
	return TRUE;
}



#include "fileoverwritebox.h"
#include <direct.h>
// Overwritemode: -1 undef ansonsten
// OVERWRITE_YES || OVERWRITE_NO || OVERWRITE_ALL || OVERWRITE_NONE
int CModulUtil::CopyDirRecursiveSilent(CString source, CString dest, CString root, BOOL bCopyAll, 
							BOOL* bAskOverwrite, int* overwritemode, CMapStringToString* mapping)
{ 
		
	CFileFind finder;
	int iCount = 0;
	_mkdir(dest);
	BOOL bWorking = finder.FindFile(source + "\\*.*");
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		CString path=finder.GetFilePath();
		if (finder.IsDirectory() && !finder.IsDots()) {
			CString newdest;
			newdest   = dest + "\\" + finder.GetFileName();
			//_mkdir(newdest); //createdir
			iCount += CopyDirRecursiveSilent(path,newdest,root, bCopyAll, bAskOverwrite, overwritemode, mapping);
		} else {
			//CopyFile with new date (nur erste Ebene)
			CString filename = dest + "\\" + finder.GetFileName();
		    filename.Replace(root + "\\","");
			
			if (!finder.IsDots())
			{
			//if ((CFileObj::IsFileInProjekt(filename) || bCopyAll) && !finder.IsDots()) {
				CString destfile = "";
				CString filename = finder.GetFileName();
				if (filename.Find(".dwt") == filename.GetLength() - 4) {
					destfile   = root + "\\..\\Templates\\" + finder.GetFileName();
				} else {
					destfile   = dest + "\\" + finder.GetFileName();
				}
				BOOL bCopy = TRUE;
				CFileFind fftemp;
				
				//hash auf bearbeitbare Dateien prüfen 
				CString overwrite;
				if (mapping->Lookup(dest + "\\" + filename, overwrite)) // wenn bearbeitbare Dateien vorhanden,
				{
					if (overwrite == "1") 
					{
						bCopy = TRUE; 
						CopyFile(destfile,destfile + ".bak" ,FALSE);
					}
					if (overwrite == "0")
					{
						bCopy = FALSE;
					}
				}
				else
				{
					if (fftemp.FindFile(destfile)) 
					{
						bCopy = FALSE;
						if (*bAskOverwrite && !(
							(*overwritemode == OVERWRITE_ALL) || (*overwritemode == OVERWRITE_NONE))) 
						{
							CFileOverwriteBox box("Datei überschreiben?", "Datei überschreiben?", destfile, overwritemode);
							int i = box.DoModal();
						}
						if ((*overwritemode == OVERWRITE_ALL) || (*overwritemode == OVERWRITE_YES)) 
							bCopy = TRUE;
						else
							bCopy = FALSE;
					}	
				}
				if (bCopy)
				{
					DWORD dwAttrs = GetFileAttributes(destfile); 
					if (dwAttrs & FILE_ATTRIBUTE_READONLY) 
					{ 
						SetFileAttributes(destfile, 
							dwAttrs - FILE_ATTRIBUTE_READONLY); 
					} 
					CopyFile(path,destfile,FALSE);
					iCount++;
				}
			} 
		}
	}
	return iCount;
}
