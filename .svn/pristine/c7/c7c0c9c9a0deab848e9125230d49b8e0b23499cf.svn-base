#include "stdafx.h"
#include ".\autogenimage.h"
#include "istooldoc.h"
#include "dbstatusdlg.h"
#include "md5checksum.h"
#include "filedialogs.h"
#include "istool.h"
#include "catattrib.h"
#include "util.h"

CAutoGenImage::CAutoGenImage() {
	m_strField = "";
	m_strSrc = "";
	m_nWidth = 0;
	m_nHeight = 0;
	m_bOverwriteAll = FALSE;
	m_bAskForMissingFiles = FALSE;

	m_strBrandingFile = "";
	m_nBrandingTransparency = 0;
	m_BrandingPosition = CUtilImage::Position::middlecenter;

	m_strImageDirPrefix = "";
	m_strImageDirPostfix = "";
	m_strImageDir = "";

	m_strFileTypeOut = "";

	m_crFillUpColor = -1; // nicht auffüllen
}

CAutoGenImage::CAutoGenImage(CAutoGenImage *p) {
	m_strField = p->getField();
	m_strSrc = p->getSrc();
	m_nWidth = p->getWidth();
	m_nHeight = p->getHeight();
	m_bOverwriteAll = p->getOverwriteAll();
	m_bAskForMissingFiles = p->getAskForMissingFiles();
	
	m_strBrandingFile = p->getBrandingFile();
	m_nBrandingTransparency = p->getBrandingTransparency();
	m_BrandingPosition = p->getBrandingPosition();

	m_strImageDirPrefix = p->getImageDirPrefix();
	m_strImageDirPostfix = p->getImageDirPostfix();
	m_strImageDir = p->getImageDir();

	m_strFileTypeOut = p->getFileTypeOut();

	m_crFillUpColor = p->getFillUpColor();
}

CAutoGenImage::~CAutoGenImage(void)
{
}

void CAutoGenImage::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << m_strField;
		ar << m_strSrc;
		ar << m_nWidth;
		ar << m_nHeight;
		ar << m_bOverwriteAll;
		ar << m_strBrandingFile;
		ar << (int)m_nBrandingTransparency;
		ar << m_BrandingPosition;
		ar << m_strImageDirPrefix;
		ar << m_strImageDirPostfix;
		ar << m_strImageDir;
		ar << m_strFileTypeOut;
		ar << m_bAskForMissingFiles;

		// Wird erst ab SCHEMA 169 serialisiert!
		if (SCHEMA >= 169) {
			ar << (int)m_crFillUpColor;
		}
	}
	else
	{	// loading code
		ar >> m_strField;
		ar >> m_strSrc;
		ar >> m_nWidth;
		ar >> m_nHeight;
		ar >> m_bOverwriteAll;
		ar >> m_strBrandingFile;
		ar >> m_nBrandingTransparency;
		int tmp = 0;
		ar >> tmp; m_BrandingPosition = (CUtilImage::Position)tmp;
		ar >> m_strImageDirPrefix;
		ar >> m_strImageDirPostfix;
		ar >> m_strImageDir;
		ar >> m_strFileTypeOut;
		ar >> m_bAskForMissingFiles;

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 169) { // Wird erst mit SCHEMA 169 serialisiert
			ar >> m_crFillUpColor;
		} else {
			m_crFillUpColor = -1; // nicht auffüllen
		}		
	}
}

BOOL CAutoGenImage::compareObjects(CAutoGenImage *pCompareWith) {
	if ((m_strField == pCompareWith->getField()) &&
		(m_strSrc == pCompareWith->getSrc()) &&
		(m_nWidth == pCompareWith->getWidth()) &&
		(m_nHeight == pCompareWith->getHeight()) &&
		(m_bOverwriteAll == pCompareWith->getOverwriteAll()) && 
		(m_strBrandingFile == pCompareWith->getBrandingFile()) &&
		(m_nBrandingTransparency == pCompareWith->getBrandingTransparency()) && 
		(m_strImageDir == pCompareWith->getImageDir()) &&
		(m_strImageDirPrefix == pCompareWith->getImageDirPrefix()) &&
		(m_strImageDirPostfix == pCompareWith->getImageDirPostfix()) && 
		(m_BrandingPosition == pCompareWith->getBrandingPosition()) &&
		(m_strFileTypeOut == pCompareWith->getFileTypeOut()) &&
		(m_bAskForMissingFiles == pCompareWith->getAskForMissingFiles()) &&
		(m_crFillUpColor == pCompareWith->getFillUpColor())) 
		return TRUE;
	return FALSE;
}

BOOL CAutoGenImage::getFillUpEnabled() {
	return ((int)m_crFillUpColor != -1); // -1: nicht auffüllen
}

COLORREF CAutoGenImage::getFillUpColor() {
	return m_crFillUpColor;
}

void CAutoGenImage::setFillUpColor(COLORREF crRGB) {
	m_crFillUpColor = crRGB;
}



#include "math.h"
CUtilImage::ScaleResult CAutoGenImageUtil::generateImage(CObject* pObj, BOOL bProcessVariants, CAutoGenImage* pScale, CIstoolDoc *pDoc, CStringList &statsout) {
	CUtilImage::ScaleResult status = CUtilImage::ScaleResult::resError;

	// Daten: Zielfeld
	CString targetField = pScale->getField();
	// Daten: Quell(feld)
	CString srcField = pScale->getSrc();
	BOOL bUseDir = (srcField == "(Verzeichnis)");

	
	CFileObj *pTargetFile = NULL;
	CFileObj *pSrcFile = NULL;

	if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CItem)) {
		if (((CItem*)pObj)->GetLink()) {
			statsout.AddTail("übersprungen (Artikelverknüpfung)");
			return CUtilImage::ScaleResult::resOk;
		}
		
		pTargetFile = ((CItem*)pObj)->getFileObjByName(targetField);
		pSrcFile = ((CItem*)pObj)->getFileObjByName(srcField);
	} else if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) {
		if (((CSubItem*)pObj)->GetLink()) {
			statsout.AddTail("übersprungen (Artikelverknüpfung)");
			return CUtilImage::ScaleResult::resOk;
		}

		pTargetFile = ((CSubItem*)pObj)->getFileObjByName(targetField);
		pSrcFile = ((CSubItem*)pObj)->getFileObjByName(srcField);
	} else {
		ASSERT(0); // Darf nie auftreten
	}
	

	
	BOOL bAbort = FALSE;
	
	// Keine Quelle ausgewählt
	if (srcField == "") {
		// Flag im CFileObj setzen
		if (pTargetFile) pTargetFile->setAutoGenImg(FALSE);
		return CUtilImage::ScaleResult::resNone;
	}
	
	if (!bAbort && !bUseDir) { // Normale Behandlung (Bild kommt aus einem Feld)
		if (!bAbort && !pSrcFile) {
			// Dieser Fehler sollte niemals auftreten
#ifdef _DEBUG
			//statsout.AddTail("übersprungen (pSrcFile == NULL)");
#endif
			bAbort = TRUE;
		}

		if (!bAbort && (pSrcFile->GetFilename().GetLength() < 3)) {
			//statsout.AddTail("übersprungen (kein Quellbild im Feld "+srcField+" angegeben)");
			//status = CUtilImage::ScaleResult::resError;
			if (pSrcFile->GetFilename().GetLength() < 3) {
				// Alte Datei bestimmen
				CString oldfile = "";
				if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CItem)) {
					oldfile = ((CItem*)pObj)->GetDatabyName(targetField);
				} else if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) {
					oldfile = ((CSubItem*)pObj)->GetDatabyName(targetField);
				} else {
					ASSERT(0); // Darf nie auftreten
				}

				CString dbfield = CItem::GetDBColnameByName(targetField);
				bool bDeleted = false;
				if (oldfile.GetLength() >= 3) {
					if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CItem)) {
						((CItem*)pObj)->SetDatabyDBName(dbfield, "-");
						bDeleted = true;
					} else if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) {
						((CSubItem*)pObj)->SetDatabyDBName(dbfield, "-");
						bDeleted = true;
					} else {
						ASSERT(0); // Darf nie auftreten
					}
				}

				if (bDeleted) {
					statsout.AddTail("Feld '" + targetField + "' gelöscht");
					status = CUtilImage::ScaleResult::resDeleted;
				} else {
					status = CUtilImage::ScaleResult::resNone;
				}
				return status;
			} else {
				status = CUtilImage::ScaleResult::resNone;
				bAbort = TRUE;
			}
		}

		if (!bAbort && (!pSrcFile->Modified && !pScale->getOverwriteAll())) {
			//statsout.AddTail("übersprungen (Quellbild wurde nicht geändert)");
			status = CUtilImage::ScaleResult::resOk;
			bAbort = TRUE;
		}
	}	

	statsout.AddTail("Feld '" + targetField + "' ");

	if (!bAbort && !pTargetFile) {
		// Dieser Fehler sollte niemals auftreten
#ifdef _DEBUG
		statsout.AddTail("übersprungen (pTargetFile == NULL)");
#endif
		status = CUtilImage::ScaleResult::resError;
		bAbort = TRUE;
	}

	if (!bAbort && !pTargetFile->getAutoGenImg() && !pScale->getOverwriteAll()) {
		statsout.AddTail("übersprungen (manuell eingetragenes Bild nicht überschreiben)");
		status = CUtilImage::ScaleResult::resOk;
		bAbort = TRUE;
	}

	CString srcfile = "";
	CString srcfilename = "";

	if (!bAbort && bUseDir) {
		// Datei in Verzeichnis suchen
		CFileFind ff;

		CString searchdir = pDoc->m_shop.m_Catalog + "\\";
		CString searchpattern = "";
		
		if (pScale->getImageDir() != "") {
			searchdir += pScale->getImageDir() + "\\";
		}
		
		searchpattern = searchdir + pScale->getImageDirPrefix() + CString(((CCatObj*)pObj)->GetIdNr()) + pScale->getImageDirPostfix() + ".*";
		srcfile = searchdir + pScale->getImageDirPrefix() + CString(((CCatObj*)pObj)->GetIdNr()) + pScale->getImageDirPostfix() + ".jpg";
		BOOL bFileFound = FALSE;

		if (ff.FindFile(searchpattern)) {
			ff.FindNextFile();
			srcfile = ff.GetFilePath();
			bFileFound = TRUE;
		}
		
		if (bFileFound) {
			srcfile.Delete(0, pDoc->m_shop.m_Catalog.GetLength() + 1); // relativen Pfad bilden
			srcfile.Replace("\\", "/"); // SP-Standard
		} else {
			srcfile = "";

			if (pScale->getAskForMissingFiles()) {
				// Möglichkeit bieten, Datei manuell auszuwählen falls noch nicht geschehen
				CString temp = "";
				CFileDialogs fd;

				CString strText = "Artikel ";
				if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) strText = "Artikelvariante ";
				fd.DoDlgImg(searchdir,&temp, strText + CString(((CCatObj*)pObj)->GetIdNr()) + ": Bitte wählen Sie ein Bild für das Feld '"+targetField+"'");

				if (temp != "") {
					srcfile = temp;
					if (pScale->getImageDir() != "") srcfile = pScale->getImageDir() + "\\" + srcfile;
					statsout.AddTail("manuell ausgewähltes Bild wird verwendet");
					status = CUtilImage::ScaleResult::resWarning;
				}
			}
			
			if (srcfile == "") {
				statsout.AddTail("übersprungen (Kein Bild für diesen Artikel im Bildverzeichnis ["+pScale->getImageDir()+"] gefunden)");
				status = CUtilImage::ScaleResult::resError;
				bAbort = TRUE;
			}
		}
	}

	if (bAbort) {
		return status;
	}

	{ /*** Alles OK, Skalierung durchführen ***/
		unsigned int w = pScale->getWidth();
		unsigned int h = pScale->getHeight();

		if (!bUseDir) {
			if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CItem)) {
				srcfile = ((CItem*)pObj)->GetDatabyName(srcField);
			} else if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) {
				srcfile = ((CSubItem*)pObj)->GetDatabyName(srcField);
			} else {
				ASSERT(0); // Darf nie auftreten
			}
		}

		// Hierbei wird auch die MD5 zurückgesetzt, falls eine andere Datei eingetragen wurde
		pTargetFile->setAutoGenImgSrcFile(srcfile);
		
		// Dateipfad parsen
		CParsedFilepath fileinfo;
		if (!CUtilImage::parseFilepath(srcfile, pDoc->m_shop.m_Catalog, fileinfo)) {
			statsout.AddTail("übersprungen (ungültiger Bildpfad)");
			return CUtilImage::ScaleResult::resError;
		}

		// Ein bestimmtes Ausgabeformat erzwingen?
		if (pScale->getFileTypeOut() != "") {
			fileinfo.strExt = pScale->getFileTypeOut();
		}
		
		// Ausgabedatei
		CString newfile = "";
		newfile.Format("%s\\%dx%d\\%s.%s", AUTOSCALE_OUTDIR, w, h, fileinfo.strName, fileinfo.strExt);

		CStringList errors;
		if (pScale->getBrandingFile() != "") {
			// mit Branding erzeugen
			status = CUtilImage::copyResized(
				pDoc->m_shop.m_Catalog + "\\" + srcfile, 
				pDoc->m_shop.m_Catalog + "\\" + newfile,
				w, h, pDoc, &statsout,
				pDoc->m_shop.m_Catalog + "\\" + pScale->getBrandingFile(),
				pScale->getBrandingTransparency(),
				pScale->getBrandingPosition(),
				pScale->getFillUpColor()
				);
		} else {
			// ohne Branding erzeugen
			status = CUtilImage::copyResized(
				pDoc->m_shop.m_Catalog + "\\" + srcfile, 
				pDoc->m_shop.m_Catalog + "\\" + newfile,
				w, h, pDoc, &statsout,
				"",
				0,
				CUtilImage::Position::middlecenter,
				pScale->getFillUpColor()
				);
		}

		if (status != CUtilImage::ScaleResult::resError) {
			// Ok, Bild wurde erzeugt; nun korrekt eintragen
			newfile.Replace("\\", "/");

			CString dbfield = CItem::GetDBColnameByName(targetField);

			if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CItem)) {
				((CItem*)pObj)->SetDatabyDBName(dbfield, newfile);
			} else if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) {
				((CSubItem*)pObj)->SetDatabyDBName(dbfield, newfile);
			} else {
				ASSERT(0); // Darf nie auftreten
			}

			//CString newMD5 = CMD5Checksum::GetMD5(pDoc->m_shop.m_Catalog +"\\" + srcfile);
			//pTargetFile->setAutoGenImgSrcMD5(newMD5);

			statsout.AddTail("erzeugt und eingetragen");
		} else {
			statsout.AddTail("übersprungen (Bild konnte nicht erzeugt werden)");
		}
	}

	return status;
}

int CAutoGenImageUtil::updateAutoGenImages(CItem *pItem, CIstoolDoc *pDoc) {
	int nUpdated = 0;

	// Alle zu generierenden Felder durchlaufen und Bilder neu erzeugen
	POSITION pos = pDoc->myautogenimages.GetHeadPosition();
	while (pos) {
		CAutoGenImage *pScale = pDoc->myautogenimages.GetAt(pos);

		CString srcField = pScale->getSrc();
		CString targetField = pScale->getField();

		if ((srcField != "") && (srcField != "(Verzeichnis)")) {
			CFileObj* srcFile = pItem->getFileObjByName(srcField);
			CFileObj* targetFile = pItem->getFileObjByName(targetField);
			if (targetFile && srcFile) {
				if (targetFile->getAutoGenImg()) {
					targetFile->setAutoGenImgSrcFile(srcFile->GetFilename());
				}
			}
		}
		
		pDoc->myautogenimages.GetNext(pos);
	}

	return nUpdated;
}

int CAutoGenImageUtil::updateAutoGenImages(CSubItem *pSubItem, CIstoolDoc *pDoc) {
	int nUpdated = 0;

	// Alle zu generierenden Felder durchlaufen und Bilder neu erzeugen
	POSITION pos = pDoc->myautogenimages.GetHeadPosition();
	while (pos) {
		CAutoGenImage *pScale = pDoc->myautogenimages.GetAt(pos);

		CString srcField = pScale->getSrc();
		CString targetField = pScale->getField();

		if ((srcField != "") && (srcField != "(Verzeichnis)")) {
			CFileObj* srcFile = pSubItem->getFileObjByName(srcField);
			CFileObj* targetFile = pSubItem->getFileObjByName(targetField);
			if (targetFile && srcFile) {
				if (targetFile->getAutoGenImg()) {
					targetFile->setAutoGenImgSrcFile(srcFile->GetFilename());
				}
			}
		}
		
		pDoc->myautogenimages.GetNext(pos);
	}

	return nUpdated;
}

CAutoGenImage* CAutoGenImageUtil::getAutoGenImageByName(CString name) {
	POSITION pos2 = pISTOOLDOC->myautogenimages.GetHeadPosition();
	while (pos2) {
		CAutoGenImage *pScale = pISTOOLDOC->myautogenimages.GetAt(pos2);
		if (pScale->getField() == name) {
			return pScale;
		}
		pISTOOLDOC->myautogenimages.GetNext(pos2);
	}
	return NULL;
}

void CAutoGenImageUtil::synchronizeGeneratedFilesWithSrcs(CIstoolDoc* pdoc, CDBStatusDlg* pDlg) {
	{
		// Wird überhaupt etwas autom. erzeugt?
		// Falls nicht, braucht der Dialog gar nicht erst angezeigt zu werden
		BOOL bBreak = TRUE;

		POSITION pos2 = pdoc->myautogenimages.GetHeadPosition();
		while (pos2) {
			CAutoGenImage *pScale = pdoc->myautogenimages.GetAt(pos2);
			if (pScale->getSrc() != "") {
				bBreak = FALSE;
				break;
			}
			pdoc->myautogenimages.GetNext(pos2);
		}

		if (bBreak) return;
	}

	int nOk = 0, nError = 0, nWarning = 0, nDeleted = 0;
	pdoc->InvalidateSheets();

	pDlg->Display("Starte Bildverarbeitung...\r\n");

	pdoc->m_shop.myLogLine("synchronize_generatedimgs", "Starte Bildverarbeitung");

	pDlg->Display("---------------- start ------------------\r\n\r\n");

	int nHiddenLines = 0;
	BOOL bShowInfoText = TRUE;
	int nMaxLines = 250;
	int nDotsAfterLines = 100;


	CStringList varAutoscaleFields;
	// Prüfen, ob Varianten auch verarbeitet werden müssen
	BOOL bProcessVariants = FALSE;
	{
		POSITION pos = pdoc->myautogenimages.GetHeadPosition();
		while (pos) {
			CAutoGenImage *p = pdoc->myautogenimages.GetAt(pos);
			
			POSITION posf = CItem::extra_attrib_name.GetHeadPosition();
			while (posf) {
				CCatAttribName* pan = CItem::extra_attrib_name.GetAt(posf);
				if (pan->name == p->getField()) {
					if (pan->datatype == CCatAttribName::BDD_FILEIMG) {	// Feldtyp: Datei/Bild
						if (pan->use_in_subitems) {
							bProcessVariants = TRUE;
							varAutoscaleFields.AddTail(pan->name);
						}
					}
				}
				CItem::extra_attrib_name.GetNext(posf);
			}
			
			pdoc->myautogenimages.GetNext(pos);
		}

	}


	//DWORD dwTicks_T1 = 0;
	//DWORD dwTicks_T2 = 0;
	//DWORD dwTicks_MD5 = 0;

	BOOL bDEBUG = false;
	CString filename = "";
	filename.Format("dbg_%i64.txt", ::GetTickCount());
	CStdioFile *fDBG = NULL;
	if (bDEBUG) fDBG = new CStdioFile(filename, CFile::modeCreate | CFile::modeWrite);
	
	// Alle Artikel durchlaufen
	POSITION pos = pdoc->myitems.GetHeadPosition();
	while (pos) {
		BOOL tmp = FALSE;
		CItem *pItem = pdoc->myitems.GetAt(pos);
		if (!pItem->GetLink()) {
			// Alle zu generierenden Felder durchlaufen
						
			POSITION pos2 = pdoc->myautogenimages.GetHeadPosition();
			while (pos2) {
				CAutoGenImage *pScale = pdoc->myautogenimages.GetAt(pos2);
				CObList autoscaleObjs;
				autoscaleObjs.AddTail(pItem);

				CString targetField = pScale->getField();
				
				// Falls auch benutzerdef. Felder in Varianten dasselbe Spiel hier nochmal
				if (bProcessVariants && varAutoscaleFields.Find(targetField)) {
					CSubItem* pVar = pItem->GetSubItem();
					while (pVar) {
						autoscaleObjs.AddTail(pVar);
						pVar = pVar->GetNext();
					}
				}

				POSITION posasobj = autoscaleObjs.GetHeadPosition();
				while (posasobj) {
					CObject *pObj = autoscaleObjs.GetAt(posasobj);

					CFileObj *pFile = NULL;
					if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) {
						pFile = ((CSubItem*)pObj)->getFileObjByName(targetField);
					} else {
						pFile = ((CItem*)pObj)->getFileObjByName(targetField);
					}

					if (pFile) {
						if (pFile->getAutoGenImg() || (!pFile->getAutoGenImg() && pScale->getOverwriteAll())) {
							CString newMD5 = "";
							BOOL bDoScale = FALSE;
							CFileStatus srcStatusCur;
							CFileStatus srcStatusOld;
							BOOL bSrcStatusCurValid = FALSE;
							BOOL bSrcStatusOldValid = FALSE;

							if (bDEBUG) fDBG->WriteString("-> " + pFile->getAutoGenImgSrcFile() + "\n");

							if (pFile->getAutoGenImgSrcFile().GetLength() < 3) {
								// Neu suchen wenn aus Verz. gelesen wurde
								// (denn nur dann kann die Quelldatei leer sein)
								bDoScale = TRUE; 
							} else {
								try {
									//DWORD dwTick1 = GetTickCount();

									// Letzten gespeicherten Stand der Quelldatei holen und 
									// vergleichen mit dem aktuellen Stand.
									// Dazu werden die Dateigrösse und das Änderungsdatum benutzt.

									if (pFile->getAutoGenImgSrcStatus(&srcStatusOld)) {
										bSrcStatusOldValid = TRUE;
										if (bDEBUG) fDBG->WriteString("    status old ok\n");
										if (bDEBUG) fDBG->WriteString("      mtime: " + CUtil::d2s(srcStatusOld.m_mtime) + "\n");
										CString tmp = ""; tmp.Format("%I64u", srcStatusOld.m_size);
										if (bDEBUG) fDBG->WriteString("      size:  " + tmp + "\n");
									} else {
										// Es war noch kein Status gespeichert.
										// Dh es ist eine Datei eingetragen, aber die Bildverarbeitung dafür wurde noch niemals durchgeführt.
										bDoScale = TRUE;
										if (bDEBUG) fDBG->WriteString("    status old ERR\n");
									}


									if (CFile::GetStatus(pdoc->m_shop.m_Catalog +"\\" + pFile->getAutoGenImgSrcFile(),srcStatusCur)) {
										bSrcStatusCurValid = TRUE;
										if (bSrcStatusOldValid) {
											if (srcStatusOld.m_mtime != srcStatusCur.m_mtime ||
												srcStatusOld.m_size  != srcStatusCur.m_size) {
												bDoScale = TRUE;
											}
										}
									}

									
									//DWORD dwTick2 = GetTickCount();
									//dwTicks_MD5 += (dwTick2 - dwTick1);
								} catch (CException* e) {
									TCHAR   szCause[1023];
									e->GetErrorMessage(szCause, 1023);
									/*pDlg->Display("ERROR " + pdoc->m_shop.m_Catalog +"\\" + pFile->getAutoGenImgSrcFile());*/
									bDoScale = TRUE;
								}
							}

							if (bDoScale) {
								try {
									CStringList stats;
									COLORREF color = RGB(0,0,0);
									bool bold = false;
									//DWORD dwTest = ::GetTickCount();
									BOOL curstate = CAutoGenImageUtil::generateImage(pObj, bProcessVariants, pScale, pdoc, stats);
									//dwTicks_T1 += (::GetTickCount() - dwTest);
									switch (curstate) {
										case CUtilImage::ScaleResult::resOk: 
										{
											// Aktuelle Statusinfos abspeichern
											CString tmp = "";
											if (bDEBUG) fDBG->WriteString("    SCALING DONE\n");
											tmp.Format("%d", bSrcStatusCurValid);
											if (bDEBUG) fDBG->WriteString("      bSrcStatusCurValid: " + tmp + "\n");


											if (bSrcStatusCurValid) {
												if (bDEBUG) fDBG->WriteString("    STORE INFO\n");
												if (bDEBUG) fDBG->WriteString("      mtime: " + CUtil::d2s(srcStatusCur.m_mtime) + "\n");
												CString tmp = ""; tmp.Format("%I64u", srcStatusCur.m_size);
												if (bDEBUG) fDBG->WriteString("      size:  " + tmp + "\n");
												pFile->setAutoGenImgSrcStatus(&srcStatusCur);
												pISTOOLDOC->SetModifiedFlag();
											}

											nOk++;
											break;
										}
										case CUtilImage::ScaleResult::resError: 
										{
											color = RGB(255,0,0);
											//bold = true;
											nError++;
											break;
										}
										case CUtilImage::ScaleResult::resWarning: 
										{
											// Aktuelle Statusinfos abspeichern
											if (bSrcStatusCurValid) {
												pFile->setAutoGenImgSrcStatus(&srcStatusCur);
												pISTOOLDOC->SetModifiedFlag();
											}

											nWarning++;
											break;
										}
										case CUtilImage::ScaleResult::resDeleted: 
										{
											nDeleted++;
											break;
										}
										case CUtilImage::ScaleResult::resNone: 
										{
											break;
										}
									}

									// Nur Fehler ausgeben
									if ((curstate == CUtilImage::ScaleResult::resError) ||
										(curstate == CUtilImage::ScaleResult::resWarning) ||
										(curstate == CUtilImage::ScaleResult::resDeleted)) {
										
										CString msg = "";
										CString msgnonewline = "";
										POSITION pos = stats.GetHeadPosition();
										while (pos) {
											msg += stats.GetAt(pos) + "\n";
											msgnonewline += stats.GetAt(pos) + "; ";
											stats.GetNext(pos);
										}
										
										CString itemid = CString(pItem->GetIdNr());
										CString itemtitle = "\r\nArtikelnummer: " + itemid;
										if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) {
											itemid = CString(((CSubItem*)pObj)->GetIdNr());
											itemtitle = "\r\nVariantenartikelnummer: " + itemid;
										}

										if (pDlg->GetInfoCtrl()->GetLineCount() < nMaxLines) {
											pDlg->Display(itemtitle);
											pDlg->Display(msg, 0, 0, 0, color);
										} else {
											if (bShowInfoText) {
												bShowInfoText = FALSE;
												pDlg->Display("\r\n**********\r\nZu viele Meldungen. Ausgabe wird unterdrückt.");
												pDlg->Display("Sie finden alle bisherigen und neuen Meldungen in der 'pilot.log'\r\n**********");
											}
											nHiddenLines++;
											if (nHiddenLines >= nDotsAfterLines) {
												nHiddenLines = 0;
												//CString tmp = ""; tmp.Format("ok %d (w %d e %d | md5: %f | gi: %f)", nOk, nWarning, nError, dwTicks_MD5 / 1000., dwTicks_T1 / 1000.);
												CString tmp = ""; tmp.Format("ok %d (w %d e %d)", nOk, nWarning, nError);
												pDlg->Display(tmp);
											}
										}
										if (curstate == CUtilImage::ScaleResult::resError) 
											pdoc->m_shop.myLogLine("synchronize_generatedimgs", "Fehler " + itemtitle + ": " + msgnonewline);
										//pDlg->UpdateWindow();
									}
								} catch (CException* e) {
									TCHAR   szCause[1023];
									e->GetErrorMessage(szCause, 1023);
									CString itemid = CString(pItem->GetIdNr());
									CString itemtitle = "\r\nArtikelnummer: " + itemid;
									if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) {
										itemid = CString(((CSubItem*)pObj)->GetIdNr());
										itemtitle = "\r\nVariantenartikelnummer: " + itemid;
									}
									if (pDlg->GetInfoCtrl()->GetLineCount() < nMaxLines) {
										pDlg->Display("Fehler " + itemtitle + ": " + CString(szCause));
									} else {
										nHiddenLines++;
										if (bShowInfoText) {
											bShowInfoText = FALSE;
											pDlg->Display("\r\n**********\r\nZu viele Meldungen. Ausgabe wird unterdrückt.");
											pDlg->Display("Sie finden alle bisherigen und neuen Meldungen in der 'pilot.log'\r\n**********");
										}
										if (nHiddenLines >= nDotsAfterLines) {
											nHiddenLines = 0;
											//CString tmp = ""; tmp.Format("ok %d (w %d e %d | md5: %f | gi: %f)", nOk, nWarning, nError, dwTicks_MD5 / 1000., dwTicks_T1 / 1000.);
											CString tmp = ""; tmp.Format("Bildverarbeitung ok %d (w %d e %d)", nOk, nWarning, nError);
											pDlg->Display(tmp);
										}
									}
									pdoc->m_shop.myLogLine("synchronize_generatedimgs", "Fehler " + itemtitle + ": " + CString(szCause));
									nError++;
								}
							}
							pDlg->PeekAndPump();
							if (pDlg->m_cancel) {
								pDlg->Display("Abbruch!");
								return;
							}
						}
					}
					autoscaleObjs.GetNext(posasobj);
				}
				pdoc->myautogenimages.GetNext(pos2);
			}

		}
		pdoc->myitems.GetNext(pos);

		pDlg->StepIt();
	}
	
	CString end;
	if (pDlg->m_cancel)
		end.Format("\r\n---------------- abbruch --------------------\r\nZusammenfassung Bildverarbeitung:\r\n%5d ok\r\n%5d Warnungen\r\n%5d Gelöscht\r\n%5d erfolglos\r\n%5d gesamt\r\n\r\n",
		nOk, nWarning, nDeleted, nError, nOk + nError + nWarning + nDeleted);
	else
		end.Format("\r\n---------------- fertig --------------------\r\nZusammenfassung Bildverarbeitung:\r\n%5d ok\r\n%5d Warnungen\r\n%5d Gelöscht\r\n%5d erfolglos\r\n%5d gesamt\r\n\r\n",
		nOk, nWarning, nDeleted, nError, nOk + nError + nWarning + nDeleted);
	
	if (bDEBUG) fDBG->Close();

	pDlg->Display(end);
	pDlg->UpdateWindow();
}