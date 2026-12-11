// FilesTreeCtrl.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "FilesTreeCtrl.h"
#include "util.h"

#include "filesmview.h"
#include "istooldoc.h"
#include "filepropsdlg.h"
//#include "catobj.h"
#include "mainfrm.h"
#include "htmlview.h"
#include "CopyfilesDlg.h"
#include "FtpUtils.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFilesTreeCtrl

CFilesTreeCtrl::CFilesTreeCtrl()
{
	m_bFirstStart = true;
	m_pDoc = NULL;
	m_pDataList = new CObList;
}

CFilesTreeCtrl::~CFilesTreeCtrl()
{
	ClearDataList();
	delete m_pDataList;
}

BEGIN_MESSAGE_MAP(CFilesTreeCtrl, CTreeCtrl)
	//{{AFX_MSG_MAP(CFilesTreeCtrl)
	ON_COMMAND(IDM_FILES_EDIT, OnFilesEdit)
	ON_COMMAND(IDM_FILES_DELETE, OnFilesDelete)
	ON_COMMAND(IDM_FILES_SEARCH, OnFilesSearch)
	ON_COMMAND(IDM_UPDATE_PREVIEW, OnUpdatePreview)
	ON_COMMAND(IDM_FILES_PROPS, OnFileProps)
	ON_COMMAND(IDM_FILES_ADDEXTFILE, OnAddToExtFiles)
	ON_COMMAND(IDM_FILES_REMEXTFILE, OnRemFromExtFiles)
	ON_NOTIFY_REFLECT(NM_RCLICK, OnRclick)
	ON_NOTIFY_REFLECT(NM_CLICK, OnClick)
	ON_NOTIFY_REFLECT(TVN_SELCHANGED, OnSelchanged)
	ON_NOTIFY_REFLECT(NM_DBLCLK, OnDblclk)
	ON_NOTIFY_REFLECT(TVN_ITEMEXPANDED, OnItemexpanded)
	ON_NOTIFY_REFLECT(TVN_ITEMEXPANDING, OnItemexpanding)
	//}}AFX_MSG_MAP
	ON_COMMAND(ID_EDIT_DELETE, OnEditDelete)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DELETE, OnUpdateEditDelete)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DELETE, OnUpdateFilesDelete)
	ON_COMMAND(ID_FILES_PERFTPAUFSERVER, OnFilesPerFtpaufServer)
	ON_UPDATE_COMMAND_UI(ID_FILES_PERFTPAUFSERVER, OnUpdateFilesPerFtpaufServer)

	ON_COMMAND(IDM_FILES_REMEXTFILE_TREE, OnFilesRemextfileTree)
	ON_UPDATE_COMMAND_UI(IDM_FILES_REMEXTFILE_TREE, OnUpdateFilesRemextfileTree)


	ON_COMMAND(IDM_ADD_FILES_TREE, OnFilesAddextfileTree)
	ON_UPDATE_COMMAND_UI(IDM_ADD_FILES_TREE, OnUpdateFilesAddextfileTree)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CFilesTreeCtrl 

CString CFilesTreeCtrl::GetFilePath(HTREEITEM ht) {
	CString res = GetItemText(ht);
	while ((ht = GetParentItem(ht)) != NULL)  {
		//if (ht == NULL) break;
		res = GetItemText(ht) + "\\" + res;
	}
	return res;
}

// Parameter:
// hParent: Handle des übergeordneten Zweiges
// dir: Zu durchsuchendes Verzeichnis
// pList: Hier werden die Ergebnisse gespeichert
void CFilesTreeCtrl::BuildFileTree(HTREEITEM hParent, CString dir, CList<TFileTreeItem,TFileTreeItem>* pList) {
	CFileFind ff;
	//AfxMessageBox("Anfang");
	if (ff.FindFile(dir + "\\*.*")) {
		while (ff.FindNextFile()) {
			if (!ff.IsDots()) {
				if (ff.IsDirectory()) {
					// Verzeichnisse direkt einfügen und nicht mit Daten versehen
					HTREEITEM hNew = InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, 
						ff.GetFileName(), 0, 0, 0, 0, (long)0, hParent, TVI_LAST);

					CFileData* pData = new CFileData;
					pData->filePath = ff.GetFilePath();
					pData->fileType = pData->FILETYPE_DIRECTORY;
					POSITION pos = m_pDataList->AddTail((CObject*)pData);
					SetItemData(hNew, (DWORD)pos);

					//SetItemData(hNew, 0);
					InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, 
						"", 0, 0, 0, 0, (long)0, hNew, TVI_LAST);
					//BuildFileTree(hNew, ff.GetFilePath(), pList);
					
				} else {
					// Dateien erst mal in der Liste zwischenspeichern
					TFileTreeItem ti;
					ti.hParent = hParent;
					ti.name = ff.GetFileName();
					ti.fullName = ff.GetFilePath();
					pList->AddTail(ti);
				}
			}
		}
		if (!ff.IsDots()) {
				if (ff.IsDirectory()) {
					// Verzeichnisse direkt einfügen und nicht mit Daten versehen
					HTREEITEM hNew = InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, 
						ff.GetFileName(), 0, 0, 0, 0, (long)0, hParent, TVI_LAST);
					
					CFileData* pData = new CFileData;
					pData->filePath = ff.GetFilePath();
					pData->fileType = pData->FILETYPE_DIRECTORY;
					POSITION pos = m_pDataList->AddTail((CObject*)pData);
					SetItemData(hNew, (DWORD)pos);
					
					InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, 
						"", 0, 0, 0, 0, (long)0, hNew, TVI_LAST);
					//BuildFileTree(hNew, ff.GetFilePath(), pList);
					
				} else {
					// Dateien erst mal in der Liste zwischenspeichern
					TFileTreeItem ti;
					ti.hParent = hParent;
					ti.name = ff.GetFileName();
					ti.fullName = ff.GetFilePath();
					pList->AddTail(ti);
				}
			}
	} 
	ff.Close();
	//AfxMessageBox("Ende");
}

// wird aus Tree Make aufegrufen, um die Datei zum ExtFileObj zu machen
void MakeExtFileObj(CString out, CIstoolDoc* pDoc) {
	out.Replace(pDoc->m_shop.m_Catalog + "\\", "");
	out.Replace("\\", "/");
	POSITION pos = pDoc->myextfiles.GetHeadPosition();
	while (pos) {
		CExtFileObj* pObj = pDoc->myextfiles.GetAt(pos);
		if (!pObj->GetFile().IsEmpty()) {
			CString temp = pObj->GetFile();
			if (temp.CompareNoCase(out) == 0)
				return; // ExtFile schon voranden 
		}
		pDoc->myextfiles.GetNext(pos);
	}
	CExtFileObj * efo = new CExtFileObj();
	efo->SetFile(out);
	pDoc->myextfiles.AddHead(efo);
}
// wird aus Tree Make aufegrufen, um ein ExtFileObj zu entfernen
void RemoveExtFileObj(CString out, CIstoolDoc* pDoc) {
	out.Replace(pDoc->m_shop.m_Catalog + "\\", "");
	out.Replace("\\", "/");
	CExtFileObj::RemoveExtFile(out);
}

//arbeitet ab dem Startordner rekursiv und führt die übergeben Funktion auf alle
//Dateien aus
void CFilesTreeCtrl::TreeMake(CString dir, void (*func) (CString, CIstoolDoc*)) {
	CFileFind ff;
	BOOL bworking;
	if ( bworking = ff.FindFile(dir + "\\*.*")) {
		while (bworking) {
			bworking=ff.FindNextFile();
			CString file = ff.GetFilePath();
			if (!ff.IsDots()) {
				if (ff.IsDirectory()) {
					CString newdir = ff.GetFilePath();
					TreeMake(newdir,func);
				} else { 			
					func(file,m_pDoc);
				}
			}
		}
	}
}



#include "catobj.h"
#include ".\filestreectrl.h"
BOOL CFilesTreeCtrl::IsExtFileObj(CString str) {
	ASSERT (m_pDoc);
	POSITION pos = m_pDoc->myextfiles.GetHeadPosition();
	while (pos) {
		CExtFileObj* pObj = m_pDoc->myextfiles.GetAt(pos);
		ASSERT(pObj);
		if (!pObj->GetFile().IsEmpty()) {
			CString temp = pObj->GetFile();
			temp.Replace("/", "\\");
			
			temp = m_pDoc->m_shop.m_Catalog + "\\" + temp;
			if (temp.CompareNoCase(str) == 0) return TRUE; 
		}
		m_pDoc->myextfiles.GetNext(pos);
	}
	return FALSE;
}

BOOL CFilesTreeCtrl::IsFileObj(CString str) {
	ASSERT(m_pDoc);
	CFileObj* pF = CFileObj::root;
	while (pF) {
		if (!pF->GetFilename().IsEmpty()) {
			CString temp = pF->GetFilename();
			temp.Replace("/", "\\");
			CString fn = m_pDoc->m_shop.m_Catalog + "\\" + temp;
			if (fn.CompareNoCase(str) == 0) return TRUE; 
		}
		pF = pF->next;
	}
	return FALSE;
}

// Öffnen der markierten Datei mit dem eingetragenen Programm oder Ausgabe 
// der Standardmeldung (Anwendungen festlegen...)
void CFilesTreeCtrl::OnFilesEdit() 
{
	HTREEITEM hti = GetSelectedItem();
	if (hti) {
		CString a = GetFilePath(GetSelectedItem());
		int p1 = a.ReverseFind('\\');
		int p2 = a.ReverseFind('/');
		if (p2 > p1) p1 = p2;
		CString dir = a.Left(p1+1);
		CUtil::EditFile(a, dir, FALSE);
	}
}

void CFilesTreeCtrl::OnFilesDelete() 
{
	ASSERT(m_pDoc);
	CString fn = GetFilePath(GetSelectedItem());
 	CString msg;
 	msg.Format("Datei:\n%s\nwirklich löschen?", fn);
 	if (AfxMessageBox(msg, MB_YESNO) == IDYES) {
 		if (DeleteFile(fn)) {
			HTREEITEM hti = GetSelectedItem();
			VERIFY(hti);
			DeleteItem(hti);
 			m_pDoc->UpdateAllViews(0, 0, 0);
 		} else {
 			AfxMessageBox("Fehler beim Löschen!\nDatei ist möglicherweise schreibgeschützt.");
 		}
 	}
}

void CFilesTreeCtrl::OnClick(NMHDR* pNMHDR, LRESULT* pResult) {
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;

	//done TODO: switchviews
	*pResult = 0;
	SetFocus();
	pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
	
	ASSERT(m_pDoc);
	
	CPoint point;
	if (!::GetCursorPos(&point)) return;

	ScreenToClient(&point);
	
	HTREEITEM t = HitTest(point);
	//if (t == GetSelectedItem()) return;
	ASSERT(t);
	SelectItem(t);

	m_pDoc->m_pFilesMView->m_ListCtrl.DeleteAllItems();
	OnFilesSearch();
}

void CFilesTreeCtrl::OnRclick(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CMenu popMenu;
 	popMenu.LoadMenu(IDR_TREEMENU_FILES);
 	
 	CPoint posMouse,posMouseClient;
 	GetCursorPos(&posMouse);
 	posMouseClient = posMouse;
 	ScreenToClient(&posMouseClient);
 
 	// Select the item that is at the point myPoint.
 	UINT uFlags;
 	HTREEITEM hItem = HitTest(posMouseClient, &uFlags);
 
 	if ((hItem != NULL) && (TVHT_ONITEM & uFlags))
 	{
 	    Select(hItem, TVGN_CARET);
		POSITION pos = (POSITION)GetItemData(hItem);
		if (pos) { // Datei
			CFileData* data = (CFileData*)m_pDataList->GetAt(pos);
			ASSERT(data);
			if (data->fileType != data->FILETYPE_NONE) {
				popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_DELETE, MF_BYCOMMAND | MF_GRAYED);
			}
			if (CUtil::CheckFileExtension(data->filePath, "ist")) 
				popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_DELETE, MF_BYCOMMAND | MF_GRAYED);

			if ((!pISTOOLDOC->m_shop.m_destin) || (data->fileType == data->FILETYPE_DIRECTORY)) // LiveView
				popMenu.GetSubMenu(0)->EnableMenuItem(ID_FILES_PERFTPAUFSERVER, MF_BYCOMMAND | MF_GRAYED);

			CString itext = data->filePath;
			itext = itext.Right(itext.GetLength() - itext.ReverseFind('.'));
	
			// Kein unterstützter Dateityp?
			if (!IsKnownFiletype(itext)) {
					popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_EDIT, MF_BYCOMMAND | MF_GRAYED);
					popMenu.GetSubMenu(0)->EnableMenuItem(IDM_UPDATE_PREVIEW, MF_BYCOMMAND | MF_GRAYED);
			}

			if (data->fileType != data->FILETYPE_DIRECTORY)  {
					popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_ADDEXTFILE_TREE, MF_BYCOMMAND | MF_GRAYED);
					popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_REMEXTFILE_TREE, MF_BYCOMMAND | MF_GRAYED);
			}
			//if (IDM_FILES_ADDEXTFILE
			if (data->fileType == data->FILETYPE_EXT) {
				popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_ADDEXTFILE, MF_BYCOMMAND | MF_GRAYED);
			} else {
				// Aber nur wenn es eine bisher unbenutzte Datei ist!!!
				if (data->fileType == data->FILETYPE_NONE) {
					popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_REMEXTFILE, MF_BYCOMMAND | MF_GRAYED);	
				} else {
					popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_ADDEXTFILE, MF_BYCOMMAND | MF_GRAYED);
					popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_REMEXTFILE, MF_BYCOMMAND | MF_GRAYED);
				}
			}


		} else { // Verzeichnis
			popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_EDIT, MF_BYCOMMAND | MF_GRAYED);
			popMenu.GetSubMenu(0)->EnableMenuItem(IDM_UPDATE_PREVIEW, MF_BYCOMMAND | MF_GRAYED);
			popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_DELETE, MF_BYCOMMAND | MF_GRAYED);
			popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_PROPS, MF_BYCOMMAND | MF_GRAYED);
			popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_ADDEXTFILE, MF_BYCOMMAND | MF_GRAYED);
			popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_REMEXTFILE, MF_BYCOMMAND | MF_GRAYED);
//			popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_ADDEXTFILE_TREE, MF_BYCOMMAND | MF_GRAYED);
//			popMenu.GetSubMenu(0)->EnableMenuItem(IDM_FILES_REMEXTFILE_TREE, MF_BYCOMMAND | MF_GRAYED);
		}

		 popMenu.GetSubMenu(0)->TrackPopupMenu(TPM_RIGHTBUTTON| TPM_LEFTBUTTON ,posMouse.x,posMouse.y,this);
	}
 	
 	*pResult = 0;
}

void CFilesTreeCtrl::OnSelchanged(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;

	//done TODO: switchviews
	*pResult = 0;
	SetFocus();
	pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
	
	m_pDoc->m_pFilesMView->m_ListCtrl.DeleteAllItems();
	OnFilesSearch();

	*pResult = 0;
}

int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort) {
	if (!lParamSort) return 0;
	VERIFY(lParam1 && lParam2);
	
	CObList* dataList = (CObList*) lParamSort;
	CFileData* pData1 = NULL;
	CFileData* pData2 = NULL;
	BOOL bDir1 = false;
	BOOL bDir2 = false;
	CString s1 = "";
	CString s2 = "";

	pData1 = (CFileData*)dataList->GetAt((POSITION)lParam1);
	pData2 = (CFileData*)dataList->GetAt((POSITION)lParam2);

	if (pData1->fileType == pData1->FILETYPE_DIRECTORY) bDir1 = true;
	if (pData2->fileType == pData2->FILETYPE_DIRECTORY) bDir2 = true;

	s1 = (CString)pData1->filePath;
	s2 = (CString)pData2->filePath;
	
	if ((bDir1 && bDir2) || (!bDir1 && !bDir2)) { // beides Verz oder beides keine Verz!
		if (s1.CompareNoCase(s2) < 0) return -1;
		if (s1.CompareNoCase(s2) > 0) return 1;
		return 0;
	} else if (bDir1 && !bDir2) {
		return -1;
	} else if (!bDir1 && bDir2) {
		return 1;
	}

	return 0;
}


void CFilesTreeCtrl::ShowTree(HTREEITEM hStart)
{
	if (!hStart && !m_bFirstStart) return;
	if (!m_pDoc->m_DocIsOpen) return;
	m_bFirstStart = false;
	CWaitCursor w;
	ASSERT(m_pDoc);

	// Hash Table für ExtFileObj's anlegen
	CMap< CString, LPCSTR, BOOL, BOOL > ef;								
	ef.InitHashTable(m_pDoc->myextfiles.GetCount() + 50);				
	POSITION pos = m_pDoc->myextfiles.GetHeadPosition();				
	while (pos) {														
		CString temp = m_pDoc->myextfiles.GetAt(pos)->GetFile();
		temp.Replace("/", "\\");										
		temp = m_pDoc->m_shop.m_Catalog + "\\" + temp;	
		temp.MakeLower();
		ef.SetAt(temp, 1);												
		m_pDoc->myextfiles.GetNext(pos);
	}

	// Hash Table für FileObj's anlegen
	CFileObj* pF = CFileObj::root;
	CMap< CString, LPCSTR, BOOL, BOOL > f;
	f.InitHashTable(pF->GetCount() + 50);
	while (pF) {
		if (!pF->GetFilename().IsEmpty()) {
			CString temp = pF->GetFilename();
			temp.Replace("/", "\\");
			CString fn = m_pDoc->m_shop.m_Catalog + "\\" + temp;
			fn.MakeLower();
			f.SetAt(fn, 1);
		}
		pF = pF->next;
	}

	CList<TFileTreeItem,TFileTreeItem> flist;	// Liste mit den Dateieinträgen
	int image = 0;
	BOOL bReadDir = false;						// Verzeichnis neu lesen?
	
	HTREEITEM parent = hStart;
	CString dir = m_pDoc->m_shop.m_Catalog;
	if (hStart == NULL) {						// Katalogverz. einlesen?
		DeleteAllItems();
		ClearDataList();
		bReadDir = true;
		parent = InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE,
			dir, image, 0, 0, 0, (long)0, 0, TVI_ROOT);
		CFileData* pData = new CFileData;
		pData->filePath = dir;
		pData->fileType = pData->FILETYPE_DIRECTORY;
		POSITION pos = m_pDataList->AddTail((CObject*)pData);
		SetItemData(parent, (DWORD)pos);
	} else {									// Untere Ebenen einlesen
		HTREEITEM temp = hStart;
		CString d;
		while ((temp = this->GetParentItem(temp)) != NULL) {
			d = GetItemText(temp) + "\\" + d;
		}
		dir = GetItemText(hStart);
		if (!d.IsEmpty()) 
			dir = d + dir;

		// Dummy entfernen
		temp = hStart;
		HTREEITEM hNextItem;
		HTREEITEM hChildItem = GetChildItem(hStart);
		while (hChildItem != NULL)
		{
			hNextItem = GetNextItem(hChildItem, TVGN_NEXT);
			if (GetItemText(hChildItem).IsEmpty()) {
				DeleteItem(hChildItem);
				bReadDir = true;
			}
			break;
		}
	}

	if (bReadDir)	// Dateiliste auslesen
		BuildFileTree(parent, dir, &flist);
	
	// Jetzt die Files abarbeiten und ebenfalls in den Tree eintragen
	pos = flist.GetHeadPosition();
	while (pos) {
		// Daten einer Datei holen und in Datenstruktur eintrage, die als ItemData 
		// hinterlegt wird
		TFileTreeItem ti = flist.GetAt(pos);
		CFileData* pData = new CFileData;
		pData->filePath = ti.fullName;
		pData->fileType = pData->FILETYPE_NONE;
		int image = 7;

		BOOL res;
		// Typ und zugehöriges Bild festlegen
		CString searchString = ti.fullName;
		searchString.MakeLower();
		if (ef.Lookup(searchString, res)) {
			image = 8;
			pData->fileType = pData->FILETYPE_EXT;
		} else if (f.Lookup(searchString, res)) {
			image = 9;
			pData->fileType = pData->FILETYPE_INT;
		} else if (ti.name == "captcha.bin") {
			// Sonderbehandlung, da Datei sonst erst nach dem ersten Veröffentlichen als intern bekannt.
			image = 9;
			pData->fileType = pData->FILETYPE_INT;
		} else {
			if (	(ti.name == "shoplog.txt") ||
					(ti.name == "project.ini") ||
					(ti.name == "liveview.txt") ||
					(ti.name == "pilotlog.txt")) {
				image = 13;
				pData->fileType = pData->FILETYPE_LOG;
			}
		}

		if ((CUtil::CheckFileExtension(pData->filePath, "ist")) || 
			(CUtil::CheckFileExtension(pData->filePath, "istc")) ||
			(CUtil::CheckFileExtension(pData->filePath, "istl")) ||
			(CUtil::CheckFileExtension(pData->filePath, "istlo")) ||
			(CUtil::CheckFileExtension(pData->filePath, "isto")) ||
			(CUtil::CheckFileExtension(pData->filePath, "istu")) ) {
			image = 1;
			pData->fileType = pData->FILETYPE_IST;
		} else if (!pData->filePath.IsEmpty()) {
			if (GetFileAttributes(pData->filePath) & FILE_ATTRIBUTE_READONLY)
				image += 3;	
		}
	
		// Die dahinterliegenden Daten in die Datenlist eintragen
		POSITION pos2 = m_pDataList->AddTail((CObject*)pData);
		// In Tree eintragen
		HTREEITEM hNew = InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, 
			ti.name, image, image, 0, 0, (long)0, ti.hParent, TVI_LAST);
		SetItemData(hNew, (DWORD)pos2);
		flist.GetNext(pos);		
	}
	
/*	
	DWORD diff = ::GetTickCount() - starttick;	
	CString temp;
	temp.Format("%d", diff);
	AfxMessageBox(temp);
*/		
	//AfxMessageBox(out);
		TVSORTCB sortcb;
		sortcb.hParent = parent;
		sortcb.lpfnCompare = &CompareFunc;
		sortcb.lParam = (LPARAM)m_pDataList;

		SortChildrenCB(&sortcb);
	if (!hStart) {
		Expand(parent, TVE_EXPAND);	// Ersten Knoten ausklappen
	}
}

// Korrektes löschen der Datenliste, inklusive Löschen der Datenobjekte
void CFilesTreeCtrl::ClearDataList()
{
	POSITION pos = m_pDataList->GetHeadPosition();
	while (pos) {
		CFileData* pObj = (CFileData*)m_pDataList->GetAt(pos);
		delete pObj;
		pObj = NULL;
		m_pDataList->GetNext(pos);
	}
	m_pDataList->RemoveAll();
}

void CFilesTreeCtrl::OnFilesSearch() {
	
	// Artikel durchsuchen...
	HTREEITEM hti = GetSelectedItem();
	if (!hti) {
		//TRACE("Aborted: hti\n");
		return;
	}
	POSITION pos = (POSITION)GetItemData(hti);
	if (!pos) {
		//TRACE("Aborted: pos\n");
		return;
	}

	CFileData* ptData = (CFileData*)m_pDataList->GetAt(pos);
	ASSERT(ptData);
	CString toSearch = ptData->filePath;
	//TRACE("ToSearch: %s | %d\n", toSearch, ptData);
	toSearch.Delete(0, m_pDoc->m_shop.m_Catalog.GetLength() + 1);

	if (hti == GetRootItem()) {
		//TRACE("Aborted: rootitem\n");
		return;
	}
	if (ptData->fileType == ptData->FILETYPE_DIRECTORY) {
		//TRACE("Aborted: dir\n");
		return;
	}
	FindObjWithFile(toSearch);
}

void CFilesTreeCtrl::FindObjWithFile(CString toSearch) {
	CFilesFlatListCtrl* pList = &(m_pDoc->m_pFilesMView->m_ListCtrl);
	ASSERT (pList);
	pList->DeleteAllItems();
	pList->FindObjWithFile(toSearch);
}

void CFilesTreeCtrl::OnDblclk(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;

	//done TODO: switchviews
	*pResult = 0;
	SetFocus();
	pMFRAME->SwitchViews(MF_VIEW_HTMLVIEW);
	
	ASSERT(m_pDoc);
	
	CPoint point;
	if (!::GetCursorPos(&point)) return;

	ScreenToClient(&point);
	
	HTREEITEM t = HitTest(point);
	//if (t == GetSelectedItem()) return;
	ASSERT(t);
	SelectItem(t);

	CString itext = GetItemText(t);
	itext = itext.Right(itext.GetLength() - itext.ReverseFind('.'));
	if (IsViewableFiletype(itext)) {
		CString fn = GetFilePath(t);
		m_pDoc->m_pHTMLView->navigate("file://" + fn);
	} else {
		m_pDoc->m_pHTMLView->navigate("about:blank");
	}
	
	m_pDoc->m_pFilesMView->m_ListCtrl.DeleteAllItems();
	OnFilesSearch();

	*pResult = 0;
}

// Browser refreshen / Vorschau neu laden
void CFilesTreeCtrl::OnUpdatePreview() {
	ASSERT(m_pDoc);
	m_pDoc->m_pHTMLView->OnRefresh();
}

void CFilesTreeCtrl::OnAddToExtFiles() {
	HTREEITEM hti = GetSelectedItem();
	if (!hti) return;
	POSITION pos = (POSITION)GetItemData(hti);
	if (!pos) return;

	CFileData* ptData = (CFileData*)m_pDataList->GetAt(pos);
	ASSERT(ptData);

	CString out = CUtil::xGetFile(ptData->filePath, m_pDoc->m_shop.m_Catalog);
	ASSERT(!out.IsEmpty());
	CExtFileObj * efo = new CExtFileObj();
	efo->SetFile(out);
	m_pDoc->myextfiles.AddHead(efo);

	ptData->fileType = ptData->FILETYPE_EXT;

	HTREEITEM hParent = GetParentItem(hti);
	
	HTREEITEM hPrev = GetNextItem(hti, TVGN_PREVIOUS);
	if (!hPrev) hPrev = TVI_FIRST;

	int image = 8;
	if (GetFileAttributes(ptData->filePath) & FILE_ATTRIBUTE_READONLY)
		image += 3;	

	CString caption = GetItemText(hti);

	DeleteItem(hti);

	HTREEITEM hNew = InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, 
		caption, image, image, 0, 0, (long)0, hParent, hPrev);
	SetItemData(hNew, (DWORD)pos);	

	m_pDoc->SetModifiedFlag(TRUE);
}

void CFilesTreeCtrl::OnRemFromExtFiles() {
	HTREEITEM hti = GetSelectedItem();
	if (!hti) return;
	POSITION pos = (POSITION)GetItemData(hti);
	if (!pos) return;

	CFileData* ptData = (CFileData*)m_pDataList->GetAt(pos);
	ASSERT(ptData);

	/////////////////////////////////////////////////////////////////
	// EXT FILE OBJ LÖSCHEN
	CString filename = ptData->filePath;
	filename.Replace(m_pDoc->m_shop.m_Catalog + "\\", "");
	filename.Replace("\\", "/");
	CExtFileObj::RemoveExtFile(filename);
	/////////////////////////////////////////////////////////////////

	ptData->fileType = ptData->FILETYPE_NONE;

	HTREEITEM hParent = GetParentItem(hti);
	
	HTREEITEM hPrev = GetNextItem(hti, TVGN_PREVIOUS);
	if (!hPrev) hPrev = TVI_FIRST;

	int image = 7;
	if (GetFileAttributes(ptData->filePath) & FILE_ATTRIBUTE_READONLY)
		image += 3;	

	CString caption = GetItemText(hti);

	DeleteItem(hti);

	HTREEITEM hNew = InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, 
		caption, image, image, 0, 0, (long)0, hParent, hPrev);
	SetItemData(hNew, (DWORD)pos);	

	m_pDoc->SetModifiedFlag(TRUE);
}

// Datei-Eigenschaften Dialog aufrufen
void CFilesTreeCtrl::OnFileProps() {
	HTREEITEM hti = GetSelectedItem();
	if (!hti) return;
	POSITION pos = (POSITION)GetItemData(hti);
	if (!pos) return;

	CFileData* ptData = (CFileData*)m_pDataList->GetAt(pos);
	ASSERT(ptData);

	CFilePropsDlg dlg(ptData);
	dlg.DoModal();
}

void CFilesTreeCtrl::Refresh() {
	CWaitCursor w;
	ASSERT(m_pDoc);
	m_pDoc->m_pFilesMView->m_ListCtrl.DeleteAllItems();
	m_pDoc->m_pFilesMView->RedrawWindow();
	ShowTree();
}

BOOL CFilesTreeCtrl::Expand( HTREEITEM hItem, UINT nCode ) {
	if (nCode == TVE_COLLAPSE ||
		nCode == TVE_COLLAPSERESET) {
		SetItemImage(hItem, 0, 0);
	} else if (nCode == TVE_EXPAND) {
		SetItemImage(hItem, 3, 3);
	} else {
		int i = 1;
	}
	return CTreeCtrl::Expand(hItem, nCode);
}

void CFilesTreeCtrl::OnItemexpanded(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	// TODO: Code für die Behandlungsroutine der Steuerelement-Benachrichtigung hier einfügen
	ASSERT(pNMTreeView->itemNew.hItem);
	if (pNMTreeView->action == 2) {
		SetItemImage(pNMTreeView->itemNew.hItem, 3, 3);
		ShowTree(pNMTreeView->itemNew.hItem);
	} else if (pNMTreeView->action == 1) {
		SetItemImage(pNMTreeView->itemNew.hItem, 0, 0);
	}


	*pResult = 0;
}

void CFilesTreeCtrl::OnItemexpanding(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	// TODO: Code für die Behandlungsroutine der Steuerelement-Benachrichtigung hier einfügen
	ASSERT(pNMTreeView->itemNew.hItem);
	if (pNMTreeView->action == 2) {
		
		//SetItemImage(pNMTreeView->itemNew.hItem, 3, 3);
	} else if (pNMTreeView->action == 1) {
		//SetItemImage(pNMTreeView->itemNew.hItem, 0, 0);
	}

	*pResult = 0;
}


// ext muss von einem . angeführt werden
BOOL CFilesTreeCtrl::IsKnownFiletype(CString ext)
{
	if ((ext.CompareNoCase(".html") == 0) ||
		(ext.CompareNoCase(".htm") == 0) ||
		(ext.CompareNoCase(".dwt") == 0) ||
		(ext.CompareNoCase(".lbi") == 0) ||
		(ext.CompareNoCase(".txt") == 0) ||
		(ext.CompareNoCase(".jpg") == 0) ||
		(ext.CompareNoCase(".jpeg") == 0) ||
		(ext.CompareNoCase(".gif") == 0) ||
		(ext.CompareNoCase(".ipl") == 0) ||

		(ext.CompareNoCase(".css") == 0) ||
		(ext.CompareNoCase(".ini") == 0) ||
		(ext.CompareNoCase(".js") == 0) ||
		(ext.CompareNoCase(".pm") == 0) ||
		(ext.CompareNoCase(".pl") == 0) ||
		(ext.CompareNoCase(".cgi") == 0) ||
		(ext.CompareNoCase(".ilk") == 0) ||
		(ext.CompareNoCase(".mod") == 0) ||
		(ext.CompareNoCase(".csv") == 0) ||
		(ext.CompareNoCase(".dbs") == 0) ||
		
		(ext.CompareNoCase(".xml") == 0) ||
		(ext.CompareNoCase(".png") == 0) ||
		//itext.CompareNoCase(".css") == 0 ||	// Wird zum Bearbeiten geöffnet
		
		(ext.CompareNoCase(".bmp") == 0)) return TRUE;
	return FALSE;
}

// ext muss von einem . angeführt werden
BOOL CFilesTreeCtrl::IsViewableFiletype(CString ext)
{
	if ((ext.CompareNoCase(".html") == 0) ||
		(ext.CompareNoCase(".htm") == 0) ||
		(ext.CompareNoCase(".txt") == 0) ||
		(ext.CompareNoCase(".ipl") == 0) ||
		(ext.CompareNoCase(".jpg") == 0) ||
		(ext.CompareNoCase(".jpeg") == 0) ||
		(ext.CompareNoCase(".gif") == 0) ||
		(ext.CompareNoCase(".css") == 0) ||
		(ext.CompareNoCase(".ini") == 0) ||
		(ext.CompareNoCase(".cgi") == 0) ||
		(ext.CompareNoCase(".xml") == 0) ||
		(ext.CompareNoCase(".png") == 0)) return TRUE;
	return FALSE;
}



void CFilesTreeCtrl::OnEditDelete()
{
	OnFilesDelete();
}

void CFilesTreeCtrl::OnUpdateEditDelete(CCmdUI *pCmdUI)
{
	BOOL bEnable = TRUE;
	HTREEITEM hti = GetSelectedItem();
	if (hti) {
		POSITION pos = (POSITION)GetItemData(hti);
		if (pos) { // Datei
			CFileData* data = (CFileData*)m_pDataList->GetAt(pos);
			ASSERT(data);
			if (data->fileType != data->FILETYPE_NONE) {
				bEnable = FALSE;
			}
			if (CUtil::CheckFileExtension(data->filePath, "ist")) 
				bEnable = FALSE;

		} else { // Verzeichnis
			bEnable = FALSE;
		}
	}
	pCmdUI->Enable(bEnable);
}
void CFilesTreeCtrl::OnUpdateFilesDelete(CCmdUI *pCmdUI)
{
	OnUpdateEditDelete(pCmdUI);
}

CFileData* CFilesTreeCtrl::GetSelectedFile() {
	HTREEITEM hti = GetSelectedItem();
	if (hti) {
		POSITION pos = (POSITION)GetItemData(hti);
		if (pos) { // Datei
			return (CFileData*)m_pDataList->GetAt(pos);
		}
	}
	return NULL;
}

BOOL CFilesTreeCtrl::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYUP) {
		if ((pMsg->wParam == VK_ADD) ||						// + (Numpad)
			(pMsg->wParam == VK_OEM_PLUS)) {				// + (normal)
			CFileData* pFile = GetSelectedFile();
			if (pFile) {
				if (pFile->fileType == CFileData::FILETYPE_NONE) {
					OnAddToExtFiles();
				}
			}
			return TRUE;
		} else if ((pMsg->wParam == VK_SUBTRACT) ||			// - (Numpad)
			(pMsg->wParam == VK_OEM_MINUS)) {				// - (normal)
			CFileData* pFile = GetSelectedFile();
			if (pFile) {
				if (pFile->fileType & CFileData::FILETYPE_EXT) {
					OnRemFromExtFiles();
				}
			}
			return TRUE;
		}

	}

	return CTreeCtrl::PreTranslateMessage(pMsg);
}


void CFilesTreeCtrl::OnFilesPerFtpaufServer() {

	HTREEITEM hti = GetSelectedItem();
	if (hti) {
		CProgressCtrl*	pCtrlProgress = new CProgressCtrl();		// Fortschrittsanzeige
		pCtrlProgress->Create(WS_CHILD|WS_VISIBLE|PBS_SMOOTH, CRect(10,10,200,30), this, IDC_PROGRESSBAR);   
		pCtrlProgress->SetRange(0,100);

		POSITION pos = (POSITION)GetItemData(hti);
		if (pos) { // Datei
			pCtrlProgress->SetPos(10);

			CFileData* data = (CFileData*)m_pDataList->GetAt(pos);

			CString file = data->filePath;
			file.Replace(pISTOOLDOC->m_shop.m_Catalog + "\\","");
			file.Replace("\\","/");

			int ttype;
			if (CUtil::IsAscii(file))  // A oder I  übertragung 
				ttype = FTP_TRANSFER_TYPE_ASCII;
			else
				ttype = FTP_TRANSFER_TYPE_BINARY;

			CWaitCursor wc;
			int result;
			CString ftpExtroot = pISTOOLDOC->m_shop.m_ftpwwwroot;
			ftpExtroot.TrimLeft('/'); // ohne '/' am Anfang
			if (CFtpUtils::isCgiTarget(file)) {
				// script ins cgi
				if (pISTOOLDOC->m_shop.m_usesftp) {
					result =~ CFtpUtils::SimpleFtpTransferFileExt(data->filePath,
						ftpExtroot + "/" + pISTOOLDOC->m_shop.CgiOnServer + "/" + file, ttype);
				} else {
					result = CFtpUtils::SimpleFtpTransferFile(data->filePath,
					pISTOOLDOC->m_shop.m_ftpwwwroot + "/" + pISTOOLDOC->m_shop.CgiOnServer + "/" +file,ttype);
				}
			} else {
				// sonstige Datein in den Catalog
				if (pISTOOLDOC->m_shop.m_usesftp) {
					result =~ CFtpUtils::SimpleFtpTransferFileExt(data->filePath,
						ftpExtroot + "/" + pISTOOLDOC->m_shop.CatalogOnServer + "/" + file, ttype);
				}
				else {
					result = CFtpUtils::SimpleFtpTransferFile(data->filePath,
						pISTOOLDOC->m_shop.m_ftpwwwroot + "/" + pISTOOLDOC->m_shop.CatalogOnServer + "/" + file, ttype);
				}
			}
	
			if (result) {
				pCtrlProgress->SetPos(50);
				Sleep(300);
				pCtrlProgress->SetPos(100);
				Sleep(300);
/*				pISTOOLDOC->m_shop.myMsgBox("FTP Übertragung ok"); */
			} else 
				pISTOOLDOC->m_shop.myMsgBox("FTP Übertragung fehlgeschlagen!");
	
		} else { // Verzeichnis
		}
		pCtrlProgress->DestroyWindow();
		delete pCtrlProgress;
	}
}

void CFilesTreeCtrl::OnUpdateFilesPerFtpaufServer(CCmdUI *pCmdUI)
{
	BOOL bEnable = pISTOOLDOC->m_shop.m_destin;
	pCmdUI->Enable(bEnable); // nicht fü LiveView
}


void CFilesTreeCtrl::OnFilesRemextfileTree()
{
	HTREEITEM hti = GetSelectedItem();
	if (hti) {
		POSITION pos = (POSITION)GetItemData(hti);
		if (pos) { // Datei

			CFileData* data = (CFileData*)m_pDataList->GetAt(pos);
			CString dir = data->filePath;
			TreeMake(dir,&RemoveExtFileObj);
		}
	}
}

void CFilesTreeCtrl::OnUpdateFilesRemextfileTree(CCmdUI *pCmdUI)
{
	HTREEITEM hti = GetSelectedItem();
	if (hti) {
		POSITION pos = (POSITION)GetItemData(hti);
		if (pos) { // Datei

			CFileData* data = (CFileData*)m_pDataList->GetAt(pos);
			if (data->fileType == data->FILETYPE_DIRECTORY) {
				pCmdUI->Enable(true);
				return;
			}
		}
	}
	pCmdUI->Enable(false);
}

void CFilesTreeCtrl::OnFilesAddextfileTree()
{
	HTREEITEM hti = GetSelectedItem();
	if (hti) {
		POSITION pos = (POSITION)GetItemData(hti);
		if (pos) { // Datei

			CFileData* data = (CFileData*)m_pDataList->GetAt(pos);
			CString dir = data->filePath;
			TreeMake(dir,&MakeExtFileObj);
		}
	}
}

void CFilesTreeCtrl::OnUpdateFilesAddextfileTree(CCmdUI *pCmdUI)
{
	OnUpdateFilesRemextfileTree(pCmdUI);
}
