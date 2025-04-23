#include "stdafx.h"
#include ".\autoscaleimage.h"
#include "istooldoc.h"
#include "dbstatusdlg.h"
#include "md5checksum.h"

CAutoScaleImage::CAutoScaleImage() {
	m_strField = "";
	m_strSrc = "";
	m_nWidth = 0;
	m_nHeight = 0;
	m_bOverwriteAll = FALSE;

	m_strBrandingFile = "";
	m_nBrandingTransparency = 0;
	m_BrandingPosition = CUtilImage::Position::middlecenter;

	m_strImageDirPrefix = "";
	m_strImageDirPostfix = "";
	m_strImageDir = "";
}

CAutoScaleImage::CAutoScaleImage(CAutoScaleImage *p) {
	m_strField = p->getField();
	m_strSrc = p->getSrc();
	m_nWidth = p->getWidth();
	m_nHeight = p->getHeight();
	m_bOverwriteAll = p->getOverwriteAll();
	
	m_strBrandingFile = p->getBrandingFile();
	m_nBrandingTransparency = p->getBrandingTransparency();
	m_BrandingPosition = p->getBrandingPosition();

	m_strImageDirPrefix = p->getImageDirPrefix();
	m_strImageDirPostfix = p->getImageDirPostfix();
	m_strImageDir = p->getImageDir();
}

CAutoScaleImage::~CAutoScaleImage(void)
{
}

void CAutoScaleImage::Serialize(CArchive& ar)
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
		int pos = 0;
		ar >> pos; m_BrandingPosition = (CUtilImage::Position)pos;
		ar >> m_strImageDirPrefix;
		ar >> m_strImageDirPostfix;
		ar >> m_strImageDir;
	}
}

BOOL CAutoScaleImage::compareObjects(CAutoScaleImage *pCompareWith) {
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
		(m_BrandingPosition == pCompareWith->getBrandingPosition()) ) 
		return TRUE;
	return FALSE;
}

#include "math.h"
CUtilImage::ScaleResult CAutoScaleImageUtil::scaleImage(CItem* pItem, CAutoScaleImage* pScale, CIstoolDoc *pDoc, CStringList &statsout) {
	CUtilImage::ScaleResult status = CUtilImage::ScaleResult::resError;

	CString targetField = pScale->getField();
	CString srcField = pScale->getSrc();

	BOOL bUseDir = (srcField == "(Verzeichnis)");
	
	CFileObj *pTargetFile = pItem->getFileObjByName(targetField);
	CFileObj *pSrcFile = pItem->getFileObjByName(srcField);
	BOOL bAbort = FALSE;
	
	if (srcField == "") return CUtilImage::ScaleResult::resNone;
	
	statsout.AddTail("Feld '" + targetField + "' ");

	if (!bAbort && pItem->GetLink()) {
		statsout.AddTail("übersprungen (Artikelverknüpfung)");
		status = CUtilImage::ScaleResult::resOk;
		bAbort = TRUE;
	}

	if (!bAbort && !bUseDir) { // Normale Behandlung (Bild kommt aus einem Feld)
		if (!bAbort && !pSrcFile) {
#ifdef _DEBUG
			statsout.AddTail("übersprungen (pSrcFile == NULL)");
#endif
			bAbort = TRUE;
		}

		if (!bAbort && (pSrcFile->GetFilename().GetLength() < 3)) {
			statsout.AddTail("übersprungen (Name des Quellbildes ["+pSrcFile->GetFilename()+"] ungültig)");
			status = CUtilImage::ScaleResult::resError;
			bAbort = TRUE;
		}

		if (!bAbort && (!pSrcFile->Modified && !pScale->getOverwriteAll())) {
			statsout.AddTail("übersprungen (Quellbild wurde nicht geändert)");
			status = CUtilImage::ScaleResult::resOk;
			bAbort = TRUE;
		}
	}	

	if (!bAbort && !pTargetFile) {
#ifdef _DEBUG
		statsout.AddTail("übersprungen (pTargetFile == NULL)");
#endif
		status = CUtilImage::ScaleResult::resError;
		bAbort = TRUE;
	}

	if (!bAbort && !pTargetFile->getAutoScaled()) {
		statsout.AddTail("übersprungen (manuell eingetragenes Bild nicht überschreiben)");
		status = CUtilImage::ScaleResult::resOk;
		bAbort = TRUE;
	}

	CString srcfile = "";
	CString srcfilename = "";

	if (!bAbort && bUseDir) {
		// Datei suchen
		CFileFind ff;
		
		CString searchpattern = pDoc->m_shop.m_Catalog + "\\";
		if (pScale->getImageDir() != "") {
			searchpattern += pScale->getImageDir() + "\\";
		}
		searchpattern += pScale->getImageDirPrefix() + CString(pItem->GetIdNr()) + pScale->getImageDirPostfix() + ".*";

		if (ff.FindFile(searchpattern)) {
			ff.FindNextFile();
			srcfile = ff.GetFilePath();
			srcfile.Delete(0, pDoc->m_shop.m_Catalog.GetLength() + 1); // relativen Pfad bilden
			srcfile.Replace("\\", "/"); // SP-Standard
		} else {
			// TODO: Möglichkeit bieten, Datei manuell auszuwählen!
			statsout.AddTail("übersprungen (Kein Bild für diesen Artikel im Bildverzeichnis gefunden)");
			status = CUtilImage::ScaleResult::resError;
			bAbort = TRUE;
		}
	}

	if (bAbort) {
		return status;
	}

	pTargetFile->setAutoScaledSrcFile(srcfile);
	// Hierbei wird auch die MD5 zurückgesetzt, falls eine andere Datei eingetragen wurde
	
	
	{ /*** Alles OK, Skalierung durchführen ***/
		unsigned int w = pScale->getWidth();
		unsigned int h = pScale->getHeight();

		if (!bUseDir) {
			srcfile = pItem->GetDatabyName(srcField);
		}
		
		CParsedFilepath fileinfo;
		if (!CUtilImage::parseFilepath(srcfile, pDoc->m_shop.m_Catalog, fileinfo)) {
			statsout.AddTail("übersprungen (ungültiger Bildpfad)");
			return CUtilImage::ScaleResult::resError;
		}
		
		CString newfile = "";
			
		newfile.Format("%s\\%dx%d\\%s.%s", AUTOSCALE_OUTDIR, w, h, fileinfo.strName, fileinfo.strExt);

		//TRACE("FILE: name=%s\text=%s\n\tnew=%s\n", name, ext, newfile);
		CStringList errors;
		if (pScale->getBrandingFile() != "") {

			status = CUtilImage::copyResized(
				pDoc->m_shop.m_Catalog + "\\" + srcfile, 
				pDoc->m_shop.m_Catalog + "\\" + newfile,
				w, h, pDoc, &statsout,
				pDoc->m_shop.m_Catalog + "\\" + pScale->getBrandingFile(),
				pScale->getBrandingTransparency(),
				pScale->getBrandingPosition()
				);
		} else {
			status = CUtilImage::copyResized(
				pDoc->m_shop.m_Catalog + "\\" + srcfile, 
				pDoc->m_shop.m_Catalog + "\\" + newfile,
				w, h, pDoc, &statsout);
		}

			
		if (status != CUtilImage::ScaleResult::resError) {
			newfile.Replace("\\", "/");

			CString dbfield = CItem::GetDBColnameByName(targetField);

			pItem->SetDatabyDBName(dbfield, newfile);
			CString newMD5 = CMD5Checksum::GetMD5(pDoc->m_shop.m_Catalog +"\\" + srcfile);
			pTargetFile->setAutoScaledSrcMD5(newMD5);

			statsout.AddTail("erzeugt und eingetragen");
		} else {
			statsout.AddTail("übersprungen (Bild konnte nicht erzeugt werden)");
		}
	}

	return status;
}

int CAutoScaleImageUtil::updateAutoScaledImages(CItem *pItem, CIstoolDoc *pDoc) {
	int nUpdated = 0;

	POSITION pos = pDoc->myscaleimages.GetHeadPosition();
	while (pos) {
		CAutoScaleImage *pScale = pDoc->myscaleimages.GetAt(pos);
		
		CString srcField = pScale->getSrc();
		CString targetField = pScale->getField();
		CFileObj* pSrcFileObj = pItem->getFileObjByName(srcField);
		CFileObj* pTargetFileObj = pItem->getFileObjByName(targetField);
		CStringList statsout;

		CUtilImage::ScaleResult res = CAutoScaleImageUtil::scaleImage(pItem, pScale, pDoc, statsout);
		if (res == CUtilImage::ScaleResult::resOk) nUpdated++;
		
		pDoc->myscaleimages.GetNext(pos);
	}

	return nUpdated;
}

void CAutoScaleImageUtil::synchronizeScaledFilesWithSrcs(CIstoolDoc* pdoc) {

	{
		// Wird überhaupt etwas autom. erzeugt?
		// Falls nicht, braucht der Dialog gar nicht erst angezeigt zu werden
		BOOL bBreak = TRUE;

		POSITION pos2 = pdoc->myscaleimages.GetHeadPosition();
		while (pos2) {
			CAutoScaleImage *pScale = pdoc->myscaleimages.GetAt(pos2);
			if (pScale->getSrc() != "") {
				bBreak = FALSE;
				break;
			}
			pdoc->myscaleimages.GetNext(pos2);
		}

		if (bBreak) return;
	}

	int nOk = 0, nError = 0, nWarning = 0;

	CDBStatusDlg* dlg = new CDBStatusDlg(NULL, "Bildverarbeitung", TRUE);
	// Verhindert Absturz durch den möglichen Fokus im VPEEdit 
	dlg->SetActiveWindow();
	dlg->m_CancelButton.ShowWindow(SW_HIDE);
	dlg->m_WeiterButton.SetWindowText("Weiter");
	dlg->m_WeiterButton.EnableWindow(0);
	dlg->m_ClearButton.ShowWindow(SW_HIDE);
	dlg->m_WiederhButton.ShowWindow(SW_HIDE);
	dlg->m_bweiter = FALSE;

	dlg->Display("Starte Bildverarbeitung...\r\n");

	POSITION pos = pdoc->myitems.GetHeadPosition();
	while (pos) {
		BOOL tmp = FALSE;
		CItem *pItem = pdoc->myitems.GetAt(pos);
		if (!pItem->GetLink()) {
			POSITION pos2 = pdoc->myscaleimages.GetHeadPosition();
			while (pos2) {
				CAutoScaleImage *pScale = pdoc->myscaleimages.GetAt(pos2);
				CString targetField = pScale->getField();
				CFileObj *pFile = pItem->getFileObjByName(targetField);
				if (pFile) {
					if (pFile->getAutoScaled()) {
						if (pFile->getAutoScaledSrcFile() != "") {
							if (pFile->getAutoScaledSrcMD5()) {
								// Beim ersten Erzeugen sind die MD5's leer
								// Also muss ein neues Bild eingetragen sein.
								// Das wird dann sowieso in DoCopy übertragen
								CString newMD5 = CMD5Checksum::GetMD5(pdoc->m_shop.m_Catalog +"\\" + pFile->getAutoScaledSrcFile());
								if (newMD5 != pFile->getAutoScaledSrcMD5()) {
									//TRACE("%s\t%s\n", pItem->GetIdNr(), pFile->GetFilename());
									dlg->Display("\r\nArtikel " + CString(pItem->GetIdNr()), 1, 1, 0);

									CStringList stats;
									COLORREF color = RGB(0,0,0);
									bool bold = false;

									switch (CAutoScaleImageUtil::scaleImage(pItem, pScale, pdoc, stats)) {
										case CUtilImage::ScaleResult::resOk: 
										{
											pFile->setAutoScaledSrcMD5(newMD5);
											nOk++;
											break;
										}
										case CUtilImage::ScaleResult::resError: 
										{
											color = RGB(255,0,0);
											bold = true;
											nError++;
											break;
										}
										case CUtilImage::ScaleResult::resWarning: 
										{
											color = RGB(255,0,0);
											pFile->setAutoScaledSrcMD5(newMD5);
											nWarning++;
											break;
										}
									}

									{
										CString msg = "";
										POSITION pos = stats.GetHeadPosition();
										while (pos) {
											msg += stats.GetAt(pos) + "\n";
											stats.GetNext(pos);
										}

										dlg->Display(msg, bold, 0, 0, color);
										dlg->UpdateWindow();
									}
								}
							}
						}
					}
				}
				pdoc->myscaleimages.GetNext(pos2);
			}

		}
		pdoc->myitems.GetNext(pos);
	}
	dlg->Display("\r\n\r\nBildverarbeitung erfolgreich durchgeführt", 1, 0, 0, RGB(0,0,255));
	CString stats = "";
	stats.Format("(%d Ok, %d Warnungen, %d Fehler)", nOk, nWarning, nError);
	dlg->Display(stats, 1, 0, 0, RGB(0,0,255));
	dlg->UpdateWindow();

	dlg->m_WeiterButton.EnableWindow(1);

	while (!dlg->m_bweiter) {
		dlg->PeekAndPump();
		Sleep(20);
	}
}