// Modulverwaltung.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolDoc.h"
#include ".\modulverwaltung.h"
#include "modulutil.h"
#include "util.h"
#include "MD5Checksum.h"
// CModulverwaltung-Dialogfeld

//IMPLEMENT_DYNAMIC(CModulverwaltung, CResizeDialog)
CModulverwaltung::CModulverwaltung(CIstoolDoc* pdoc, CWnd* pParent /*=NULL*/)
	: CResizeDialog(CModulverwaltung::IDD, pParent)
{
	VERIFY(pdoc);
	m_pdoc = pdoc;
}

CModulverwaltung::~CModulverwaltung()
{
}

void CModulverwaltung::DoDataExchange(CDataExchange* pDX)
{
	CResizeDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_MODULE, m_list);
	DDX_Control(pDX, IDC_MODUL_INFO_BOX, m_infoBox);
}


BEGIN_MESSAGE_MAP(CModulverwaltung, CResizeDialog)
	ON_BN_CLICKED(IDC_MODULE_ADD, OnBnClickedModuleAdd)
	ON_BN_CLICKED(IDC_MODULE_DEL, OnBnClickedModuleDel)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_MODULE, OnLvnItemchangedListModule)
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CModulverwaltung-Meldungshandler

BOOL CModulverwaltung::OnInitDialog()
{
	CResizeDialog::OnInitDialog();

	// Resize Verhalten der einzelnen Ctrls festlegen
	//#define SZ_RESIZE(x)		CRealRect(0,0,x,x) // resize 
	//#define SZ_REPOS(x)		CRealRect(x,x,x,x) // reposition 
	//#define SZ_HORRESIZE(x)	CRealRect(0,0,x,0) // horizontal resize
	//#define SZ_HORREPOS(x)	CRealRect(x,0,x,0) // horizontal reposition
	//#define SZ_VERRESIZE(x)	CRealRect(0,0,0,x) // vertical resize
	//#define SZ_VERREPOS(x)	CRealRect(0,x,0,x) // vertical reposition
	
	SetResize(IDC_STATIC2, 0,0,0,0);
	SetResize(IDC_LIST_MODULE, SZ_RESIZE(1));
	SetResize(IDC_STATIC, 0,1,0,1);
	SetResize(IDC_MODUL_INFO_BOX,0,1,1,1);
	SetResize(IDC_MODULE_ADD, SZ_HORREPOS(1));
	SetResize(IDC_MODULE_DEL, SZ_HORREPOS(1));
	SetResize(IDOK, SZ_REPOS(1));

	CRect rect;
	m_list.GetWindowRect(&rect);
	m_list.ModifyStyle(0, LVS_SHOWSELALWAYS);
	m_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_FLATSB);

	m_list.InsertColumn(0, "Modul", LVCFMT_LEFT, 300);
	m_list.InsertColumn(1, "Version", LVCFMT_LEFT, 50);
	m_list.InsertColumn(2, "Reservierte Seiten", LVCFMT_LEFT, rect.Width() - 50 - 300 - 4);

	m_infoBox.SetOptions(ECOOP_OR, ECO_AUTOVSCROLL | ECO_AUTOHSCROLL);
	//m_infoBox.SetBackgroundColor(FALSE, RGB(214,211,206));

	PrintModules();
	if (m_list.GetItemCount() == 0) GetDlgItem(IDC_MODULE_DEL)->EnableWindow(FALSE);
	
	CUtil::WindowPosRestore(this, "modulverwaltung");

	return TRUE;  
}

#include "util.h"
#include "modulinstallation.h"
void CModulverwaltung::OnBnClickedModuleAdd()
{
	CModulinstallation dlg(m_pdoc);
	if (dlg.DoModal() == IDOK) 
	{
		CModulInfo* pinfo = dlg.m_pselInfo;
		if (!pinfo) return;
		if (ModuleInstall(pinfo->datei_abs))
		{
			m_pdoc->m_module.AddTail(pinfo->datei_rel);
			PrintModules();
		}
		delete pinfo;
		m_pdoc->SetModifiedFlag();
	}
}

void CModulverwaltung::OnBnClickedModuleDel()
{
	CModulInfo* pinfo = m_infoList.GetAt((POSITION) m_list.GetItemData(index));
	if (ModuleInstall(pinfo->datei_abs, 0))
	{
		while (POSITION pos = m_pdoc->m_module.Find(pinfo->datei_rel)) {
			m_pdoc->m_module.RemoveAt(pos);
		}
		PrintModules();	
		m_pdoc->SetModifiedFlag();
	}
}

#include "fileoverwritebox.h"
#include <direct.h>
// Overwritemode: -1 undef ansonsten
// OVERWRITE_YES || OVERWRITE_NO || OVERWRITE_ALL || OVERWRITE_NONE
int CModulverwaltung::CopyDirRecursive(CString source, CString dest, CString root, BOOL bCopyAll, 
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
			iCount += CopyDirRecursive(path,newdest,root, bCopyAll, bAskOverwrite, overwritemode, mapping);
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

#include "dbstatusdlg.h"
#include "sqltodataobj.h"
BOOL CModulverwaltung::ModuleInstall(CString filename, BOOL bInstall)
{
	CString source_dir			= ""; // Quellverz. (d:\test)
	CString target_dir			= ""; // Zielverz.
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
	target_dir			= m_pdoc->GetPathName();
	target_dir			= target_dir.Left(target_dir.ReverseFind('\\'));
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
			AfxMessageBox("Moduldatei konnte nicht korrekt verarbeitet werden!");
			delete pinfo;
			return FALSE;
		}
		if (!IsInstallationAllowed(pinfo)) { delete pinfo; return FALSE; }
	} else {
		pinfo = m_infoList.GetAt((POSITION) m_list.GetItemData(index));
	}
	// Forms registriert?
	BOOL bForms = CUtil::LicenseGetOptionb(m_pdoc->m_shop.WebServer, m_pdoc->m_shop.LicenseKey);
	if (bInstall) {
		// Testen ob eine Seite im reservierten Bereich schon belegt ist
		CString resPagesErr = "";
		for (int iCheck = 0; iCheck < MODUL_PAGE_RANGE; iCheck++) {
			int iPagenr = pinfo->seiten_arr[iCheck];
			// Forms nötig?
			if ((iPagenr > START_FORM_PAGE) && (iPagenr < END_FORM_PAGE)) { 
				// Wenn nicht registriert: Modulinstallation abbrechen!
				if (!bForms) {
					/*resPagesErr = "Installation kann nicht durchgeführt werden!\n\
ShopPilot Forms werden benötigt.\n" + resPagesErr;
					AfxMessageBox(resPagesErr);*/
					CUtil::ShowInvalidLicense("LE1000");
					delete pinfo;
					return FALSE;
				}
			}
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

		// Abhängigkeiten erfüllt?
		//pinfo = m_infoList.GetAt((POSITION) m_list.GetItemData(index));
		{
			CList<CModulRequired*, CModulRequired*> missingModules;
			CList<CModulRequired*, CModulRequired*> outdatedModules;

			POSITION pos1 = pinfo->requiredModules.GetHeadPosition();
			while (pos1) {
				CModulRequired* pRequiredModule = pinfo->requiredModules.GetAt(pos1);
				BOOL bFound = FALSE;
				BOOL bNeedNewerModule = FALSE;
				
				POSITION pos2 = m_infoList.GetHeadPosition();
				while (pos2) {
					CModulInfo* pTmp = m_infoList.GetAt(pos2);
					if (pTmp->name == pRequiredModule->m_strModulName) {
						if (pRequiredModule->m_nVersionMin > 0) {
							unsigned int nVer = CModulLib::ConvertVersionStringToNumber(pTmp->version);
							if (pRequiredModule->m_nVersionMin > nVer) {
								bNeedNewerModule = TRUE;
							}
						}
						bFound = TRUE;
						break;
					}
					m_infoList.GetNext(pos2);
				}

				if (!bFound) {
					missingModules.AddTail(pRequiredModule);
				} else {
					if (bNeedNewerModule) {
						outdatedModules.AddTail(pRequiredModule);
					}
				}

				pinfo->requiredModules.GetNext(pos1);
			}

			if (missingModules.GetCount() || outdatedModules.GetCount()) {
				CString msg = "Nicht erfüllte Abhängigkeiten!\n\n";
				
				if (missingModules.GetCount()) {
					msg += "Folgende Module müssen installiert werden bevor Sie dieses Modul installieren können:\n\n";
					POSITION pos = missingModules.GetHeadPosition();
					while (pos) {
						CModulRequired* pRequiredModule = missingModules.GetAt(pos);
						msg += "- " + pRequiredModule->m_strModulName + (pRequiredModule->m_nVersionMin > 0 ? " (Version >= " + pRequiredModule->m_strModulVersionMin + ")" : "" ) + "\n";
						missingModules.GetNext(pos);
					}
					msg += "\n";
				}

				if (outdatedModules.GetCount()) {
					msg += "Folgende Module müssen aktualisiert werden bevor Sie dieses Modul installieren können:\n\n";
					POSITION pos = outdatedModules.GetHeadPosition();
					while (pos) {
						CModulRequired* pRequiredModule = outdatedModules.GetAt(pos);
						msg += "- " + pRequiredModule->m_strModulName + (pRequiredModule->m_nVersionMin > 0 ? " (Version >= " + pRequiredModule->m_strModulVersionMin + ")" : "" ) + "\n";
						outdatedModules.GetNext(pos);
					}
					msg += "\n";
				}

				AfxMessageBox(msg);
				delete pinfo;
				return FALSE;
			}
		}
	} else {
		// Bei Deinstallation prüfen, ob ein Modul aktiv ist, das dieses Modul benötigt!

		// Abhängigkeiten erfüllt?
		//pinfo = m_infoList.GetAt((POSITION) m_list.GetItemData(index));
		{
			CStringList dependingModules;

			POSITION pos1 = m_infoList.GetHeadPosition();
			while (pos1) {
				CModulInfo* pTmp = m_infoList.GetAt(pos1);
				if (pTmp != pinfo) {
					POSITION pos2 = pTmp->requiredModules.GetHeadPosition();
					while (pos2) {
						CModulRequired* pRequiredModule = pTmp->requiredModules.GetAt(pos2);
						
						if (pRequiredModule->m_strModulName == pinfo->name) {
							dependingModules.AddTail(pTmp->name);
						}

						pTmp->requiredModules.GetNext(pos2);
					}

					if (dependingModules.GetCount()) {
						CString msg = "Dieses Modul wird von den folgenden Modulen benötigt und kann deshalb nicht deinstalliert werden!\n\n";
				
						POSITION pos = dependingModules.GetHeadPosition();
						while (pos) {
							msg += "- " + dependingModules.GetAt(pos) + "\n";
							dependingModules.GetNext(pos);
						}
						
						AfxMessageBox(msg);
						delete pinfo;
						return FALSE;
					}
				}
				m_infoList.GetNext(pos1);
			}
		}
	}

	


	BOOL bDontAutoaddModuleNameToTargetDir = FALSE;
	if (pinfo->outdir.GetLength()) {
		target_dir += "\\" + pinfo->outdir;
		bDontAutoaddModuleNameToTargetDir = TRUE;
	}
	
	// Nachfrage ob wirklich installiert werden soll
	CString hinweis = "";
	hinweis +=   "Modul: " + pinfo->name;
	hinweis += "\nVersion: " + pinfo->version;
	hinweis += "\nBeschreibung:\n" + pinfo->beschreibung;
	if (bInstall)
		hinweis += "\n\nSoll dieses Modul installiert werden?";
	else
		hinweis += "\n\nSoll dieses Modul deinstalliert werden?";
	if (AfxMessageBox(hinweis, MB_YESNO) == IDNO) {
		if (bInstall) delete pinfo;
		return FALSE;
	}
	
	if (bInstall) // Prüfen ob bearbeitbare Dateien vorhanden
	{
		POSITION pos = pinfo->editablefiles.GetHeadPosition();
		CString editable = "";
		CString checkdir = source_dir;
		if (bDontAutoaddModuleNameToTargetDir) {
			checkdir += "\\" + modulname;
		}
		while (pos)
		{
			CString file = pinfo->editablefiles.GetAt(pos);
			CFileFind ff;
			if (ff.FindFile(target_dir + "\\" + file)) //Datei suchen
			{
				CString MD5old = CMD5Checksum::GetMD5(target_dir + "\\" + file);
				CString MD5new = CMD5Checksum::GetMD5(checkdir + "\\" + file);
				
				if (MD5old != MD5new){
					//Vorhandene geänderte bearbeitbare Dateien in Liste schreiben
					editable += file + "\n";
				}
			}
			pinfo->editablefiles.GetNext(pos);
		}
		if (editable != "")
		{
			if(AfxMessageBox("Folgende bearbeitbare Dateien sind von Ihnen verändert worden: \n\n" + editable + "\n\nNachfolgend können Sie für jede einzelne Datei auswählen, ob Sie diese beibehalten oder überschreiben wollen.\nKlicken Sie auf \"nein\" wenn Sie die Installation abbrechen wollen, um die Dateien vorher zu sichern. \n\nFortfahren?", MB_YESNO|MB_ICONINFORMATION
							)== IDNO)
			{
				delete pinfo;
				return FALSE;
			}
			else
			{
				POSITION pos = pinfo->editablefiles.GetHeadPosition();
				
				while (pos)
				{
					CString file = pinfo->editablefiles.GetAt(pos);
					CString MD5old = CMD5Checksum::GetMD5(target_dir + "\\" + file);
					CString MD5new = CMD5Checksum::GetMD5(checkdir + "\\" + file);

					if (MD5old != MD5new){
					
						CString file = pinfo->editablefiles.GetAt(pos);
						if (AfxMessageBox("Soll die bearbeitbare Datei: \n\n" + file+ "\n\nüberschrieben werden?", MB_YESNO)== IDYES)
						{
							mapping.SetAt(target_dir + "\\" + file, "1");
						}
						else
						{
							mapping.SetAt(target_dir + "\\" + file, "0");	
						}
					}

				pinfo->editablefiles.GetNext(pos);
				}
			}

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

		// Kopieren der fürs Modul benötigten Files (nur Installation)
		CString source = source_dir + "\\" + modulname;
		CString target = target_dir;
		if (!bDontAutoaddModuleNameToTargetDir) {
			target += "\\" + modulname;
		}
		int overwritemode = -1;
		BOOL askoverwrite = TRUE;
		TRACE("source: %s target: %s\n",source,target);
		CopyDirRecursive(source, target, target, TRUE, &askoverwrite, &overwritemode, &mapping);
	}
	CDBStatusDlg* dlg = new CDBStatusDlg(NULL, "Modul installieren", TRUE);
	// Verhindert Absturz durch den möglichen Fokus im VPEEdit 
	dlg->SetActiveWindow();
	dlg->m_CancelButton.ShowWindow(SW_HIDE);
	dlg->m_WeiterButton.SetWindowText("OK");
	dlg->m_WeiterButton.EnableWindow(0);
	dlg->m_ClearButton.ShowWindow(SW_HIDE);
	dlg->m_WiederhButton.ShowWindow(SW_HIDE);

	dlg->Display("Öffne Modul ...\r\n");    
	dlg->Display("Modul:", 0, 1);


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
	dlg->SetRange(0, curAdditionalFiles->GetCount() + curOps->GetCount() + 3);
	int idone = 1;

	dlg->Display(curTitle, TRUE, 0, 1, RGB(0,0,255));
	dlg->UpdateWindow();
	dlg->SetPos(idone++);
	
	dlg->Display("\r\nBeschreibung:", 0, 1);
	dlg->UpdateWindow();
	dlg->Display(curDescription);
	dlg->SetPos(idone++);

	dlg->Display("\r\nInstallation:", 0, 1);
	dlg->UpdateWindow();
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
			if (sdo->Create("Q,0," + quotedline)) 
			{
				dlg->Display("ok: " + line);
				if (err.GetCount())
					dlg->Display(err.GetHead(), 0, 0, 1, RGB(0,0,255));
				m_pdoc->SetModifiedFlag();
			} else {
				dlg->Display(line, 0, 0, 0, RGB(255,0,0));
				if (err.GetCount())
					dlg->Display(err.GetHead(), TRUE, 0, 0, RGB(255,0,0));
			}
			delete sdo;
		}

		dlg->UpdateWindow();
		dlg->SetPos(idone++);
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
				dlg->Display("ok: " + line);
				if (err.GetCount())
					dlg->Display(err.GetHead(), 0, 0, 1, RGB(0,0,255));
				m_pdoc->SetModifiedFlag();
			} else {
				dlg->Display(line, 0, 0, 0, RGB(255,0,0));
				if (err.GetCount())
					dlg->Display(err.GetHead(), TRUE, 0, 0, RGB(255,0,0));
			}
			delete sdo;
		}

		dlg->UpdateWindow();
		dlg->SetPos(idone++);
		curOps->GetNext(opos);
	}

	dlg->Display("\r\nHinweise:", 0, 1);
	dlg->UpdateWindow();
	dlg->Display(line, TRUE, 0, 0, RGB(255,0,0));
	dlg->SetPos(idone++);


	
	dlg->Display("\r\n\r\nVerarbeitung beendet!\r\n");
	dlg->Display("Projekt wird aktualisiert...");
	dlg->UpdateWindow();
	dlg->Display("Aktualisierung abgeschlossen!\r\n");
	dlg->Display("Modulinstallation erfolgreich durchgeführt", 1, 0, 0, RGB(0,0,255));
	
	// Neue Daten in SP einbinden
	m_pdoc->InitDataLinks();
	m_pdoc->WriteCgi(m_pdoc->m_shop.logotext);	// das erste CGI für Schnellansicht erzeugen
	m_pdoc->m_DocIsOpen=TRUE;
	m_pdoc->UpdateAllViews(NULL);
	if (bInstall) delete pinfo;
	dlg->m_WeiterButton.EnableWindow(1);
	return TRUE;
}

void CModulverwaltung::OnLvnItemchangedListModule(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: Fügen Sie hier Ihren Kontrollbehandlungscode für die Benachrichtigung ein.
	index = pNMLV->iItem;
	if ((index >= 0) && (pNMLV->uNewState != 0)) {
		CModulInfo* pinfo = m_infoList.GetAt((POSITION) m_list.GetItemData(index));
		m_infoBox.SetSel(0, -1);
		m_infoBox.ReplaceSel(pinfo->beschreibung);
		GetDlgItem(IDC_MODULE_DEL)->EnableWindow(TRUE);
	} else {
		m_infoBox.SetSel(0, -1);
		m_infoBox.ReplaceSel("");
		GetDlgItem(IDC_MODULE_DEL)->EnableWindow(FALSE);
	}
	*pResult = 0;
}

void CModulverwaltung::PrintModules(void)
{
	m_list.DeleteAllItems();

	CModulUtil::GetInstalledModules(m_pdoc, &m_infoList);

	POSITION pos = m_infoList.GetHeadPosition();
	while (pos)
	{
		CModulInfo* pinfo = m_infoList.GetAt(pos);
		int i = m_list.GetItemCount();
		m_list.InsertItem(i, pinfo->name);
		m_list.SetItemText(i, 1, pinfo->version);
		m_list.SetItemText(i, 2, pinfo->seiten);
		m_list.SetItemData(i, (DWORD) pos);
		m_infoList.GetNext(pos);
	}
}

BOOL CModulverwaltung::IsInstallationAllowed(CModulInfo* pInfo)
{
	// Wenn Modul mit demselben Modulnamen schon installiert ist,
	// muss es erst deinstalliert werden
	for (int i = 0; i < m_list.GetItemCount(); i++)
	{
		CModulInfo* ptest = m_infoList.GetAt((POSITION) m_list.GetItemData(i));
		if (ptest->name == pInfo->name)
		{
			AfxMessageBox("Modul schon installiert!\n\
Vorhandene Versionen müssen zuerst deinstalliert werden");
			return 0;	
		}
	}
	return 1;
}

void CModulverwaltung::OnCancel()
{
	CUtil::WindowPosStore(this, "modulverwaltung");
	CResizeDialog::OnCancel();
}

void CModulverwaltung::OnOK()
{
	CUtil::WindowPosStore(this, "modulverwaltung");
	CResizeDialog::OnOK();
}

void CModulverwaltung::OnClose()
{
	CUtil::WindowPosStore(this, "modulverwaltung");
	CResizeDialog::OnClose();
}
