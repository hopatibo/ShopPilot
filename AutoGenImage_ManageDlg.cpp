// OptionPageAutoScaleImages.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "AutoGenImage_ManageDlg.h"
#include "istooldoc.h"
#include "catattrib.h"
#include "autogenimage.h"
#include "AutoGenImages_ExternalImages_Sheet.h"


// COptionPageAutoScaleImages-Dialogfeld

IMPLEMENT_DYNAMIC(CAutoGenImage_ManageDlg, CDialog)
CAutoGenImage_ManageDlg::CAutoGenImage_ManageDlg()
	: CDialog(CAutoGenImage_ManageDlg::IDD)
	, m_bSyncOnReplication(FALSE)
{
	m_pdoc = NULL;
	index = -1;
	m_bForceOverwriteAllOnClose = FALSE;
}

CAutoGenImage_ManageDlg::~CAutoGenImage_ManageDlg()
{
}

void CAutoGenImage_ManageDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_SETTINGS, m_list);
	DDX_Check(pDX, IDC_CHK_SYNC_ON_REPLICATION, m_bSyncOnReplication);
}


BEGIN_MESSAGE_MAP(CAutoGenImage_ManageDlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_EDIT, OnBnClickedBtnEdit)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_SETTINGS, OnLvnItemchangedListSettings)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_SETTINGS, OnNMDblclkListSettings)
	ON_BN_CLICKED(IDC_BTN_EXPORT_DIMGS, OnBnClickedBtnExportDimgs)
	ON_BN_CLICKED(IDC_BTN_SCALE_EXTERNAL_IMAGES, OnBnClickedBtnScaleExternalImages)
	ON_BN_CLICKED(IDC_BTN_FORCE_AUTOSCALE, OnBnClickedBtnForceAutoscale)
END_MESSAGE_MAP()


// COptionPageAutoScaleImages-Meldungshandler
#include "utilimage.h"
#include "dbstatusdlg.h"
void CAutoGenImage_ManageDlg::OnOK()
{
	UpdateData();
	if (m_pdoc->m_shop.m_bSyncAutoGenImagesOnReplication != m_bSyncOnReplication) {
		m_pdoc->m_shop.m_bSyncAutoGenImagesOnReplication = m_bSyncOnReplication;
		m_pdoc->SetModifiedFlag();
	}

	{
		BOOL bCheck = TRUE;
		while (bCheck) {
			bCheck = FALSE;
			POSITION pos = m_listAutoGenImagesWork.GetHeadPosition();
			while (pos) {
				CAutoGenImage* p = m_listAutoGenImagesWork.GetAt(pos);
				if (p->getSrc() == "") {
					m_listAutoGenImagesWork.RemoveAt(pos);
					bCheck = TRUE;
					break; // Wieder von vorne
				}
				m_listAutoGenImagesWork.GetNext(pos);
			}
		}

		// Jetzt sollten nur noch zu erzeugende Objekte enthalten sein.
	}

	if (!m_pdoc->myautogenimages.compareLists(&m_listAutoGenImagesWork) ||
		this->m_bForceOverwriteAllOnClose) {

		// Prüfen, ob etwas eingetragen wurde
		{
			bool abort = true;
			POSITION pos = m_listAutoGenImagesWork.GetHeadPosition();
			while (pos) {
				CAutoGenImage* p = m_listAutoGenImagesWork.GetAt(pos);
				if (p->getSrc() != "") {
					abort = false;
					break;
				}
				m_listAutoGenImagesWork.GetNext(pos);
			}

			m_pdoc->InvalidateSheets();
			// Erst mal alle Elemente entfernen
			while (m_pdoc->myautogenimages.GetCount()) delete m_pdoc->myautogenimages.RemoveHead();
			// Und dann umkopieren (ByReference)
			m_listAutoGenImagesWork.copyElementsByRef(&m_pdoc->myautogenimages);
			m_pdoc->SetModifiedFlag();

			if (abort) {
				// Falls überall "nicht autom. erzeugen" ausgewählt ist, kann hier zurückgesprungen werden
				CDialog::OnOK();
				return;
			}
		}

		CStringList varAutoscaleFields;
		// Prüfen, ob Varianten auch verarbeitet werden müssen
		BOOL bProcessVariants = FALSE;
		{
			POSITION pos = m_pdoc->myautogenimages.GetHeadPosition();
			while (pos) {
				CAutoGenImage *p = m_pdoc->myautogenimages.GetAt(pos);
				
				if (p->getSrc() != "") {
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
				}
				
				m_pdoc->myautogenimages.GetNext(pos);
			}

		}

		int nErrors = 0;
		int nWarnings = 0;
		int nOk = 0;
		int nNoSrc = 0;
		BOOL bOutputDisabled = FALSE;

		if (m_pdoc->myautogenimages.GetCount()) {
			CDBStatusDlg* dlg = new CDBStatusDlg(NULL, "Bildverarbeitung", TRUE);
			// Verhindert Absturz durch den möglichen Fokus im VPEEdit 
			dlg->SetActiveWindow();
			dlg->m_CancelButton.ShowWindow(SW_HIDE);
			dlg->m_WeiterButton.SetWindowText("OK");
			dlg->m_WeiterButton.EnableWindow(0);
			dlg->m_ClearButton.ShowWindow(SW_HIDE);
			dlg->m_WiederhButton.ShowWindow(SW_HIDE);

			dlg->Display("Die Bildverarbeitung wird durchgeführt...\r\n");    
			m_pdoc->m_shop.myLogLine("create_generatedimgs", "Starte Bildverarbeitung");
			
			// Ausgabeverzeichnis
			CString outdir = AUTOSCALE_OUTDIR;
			CString outdirabs = m_pdoc->m_shop.m_Catalog + "\\" + outdir;
			
			dlg->Display("Suche Ausgabeverzeichnis... ");
			
			// Falls nicht vorhanden: AUTOSCALE_OUTDIR anlegen
			CFileFind ff;
			if (!ff.FindFile(outdirabs)) {
				dlg->Display("nicht gefunden\r\nLege Verzeichnis an... ");
				if (!CreateDirectory(outdirabs, NULL)) {
					dlg->Display("Fehler\r\n");
					return;
				} else {
					dlg->Display("ok\r\n");
				}
			} else {
				dlg->Display("ok\r\n");
			}

			{
				// Ausgabeverzeichnisse pro Bildgrösse anlegen (AUTOSCALE_OUTDIR\\[BREITE]x[HÖHE]\\)
				POSITION pos = m_pdoc->myautogenimages.GetHeadPosition();
				while (pos) {
					CAutoGenImage *p = m_pdoc->myautogenimages.GetAt(pos);

					if (p->getSrc() != "") {
						CString tmp = ""; tmp.Format("%dx%d", p->getWidth(), p->getHeight());
						CString tmpoutdirabs = outdirabs + "\\" + tmp;

						if (!ff.FindFile(tmpoutdirabs)) {
							if (!CreateDirectory(tmpoutdirabs, NULL)) {
								AfxMessageBox("Konnte Verzeichnis nicht anlegen: " + tmpoutdirabs);
								return;
							}
						}
					}

					m_pdoc->myautogenimages.GetNext(pos);
				}
			}

			dlg->Display("---------------- start ------------------\r\n\r\n");
			int nItems = m_pdoc->myitems.GetCount();
			int nDone = 0;
			dlg->SetRange(0, nItems);
			dlg->UpdateWindow();
			DWORD dwStart = ::GetTickCount();
			// Jetzt die Bilder neu erzeugen
			POSITION pos = m_pdoc->myitems.GetHeadPosition(); 
			while (pos) {
				CItem *pItem = m_pdoc->myitems.GetAt(pos);
				
				POSITION pos2 = m_pdoc->myautogenimages.GetHeadPosition();
				while (pos2) {
					CAutoGenImage *p = m_pdoc->myautogenimages.GetAt(pos2);

					CObList autoscaleObjs;
					autoscaleObjs.AddTail(pItem);

					CString srcfield = p->getSrc();
					CString targetfield = p->getField();
					CFileObj *pTargetFile = pItem->getFileObjByName(targetfield);
					CString targetVal = pItem->GetDatabyName(targetfield);

					if (pTargetFile) {
						// Falls Bildname leer oder "-", oder Flag "manuell eingetragene Bilder überschreiben" gesetzt
						if ((targetVal.GetLength() < 3) || p->getOverwriteAll() || m_bForceOverwriteAllOnClose) {
							// Markiere das File als AutoScaled
							pTargetFile->setAutoGenImg(TRUE);
						}
					}

					// Falls auch benutzerdef. Felder in Varianten dasselbe Spiel hier nochmal
					if (bProcessVariants && varAutoscaleFields.Find(p->getField())) {
						CSubItem* pVar = pItem->GetSubItem();
						while (pVar) {
							autoscaleObjs.AddTail(pVar);
							CFileObj *pTargetFile = pVar->getFileObjByName(targetfield);
							CString targetVal = pVar->GetDatabyName(targetfield);

							if (pTargetFile) {
								// Falls Bildname leer oder "-", oder Flag "manuell eingetragene Bilder überschreiben" gesetzt
								if ((targetVal.GetLength() < 3) || p->getOverwriteAll() || m_bForceOverwriteAllOnClose) {
									// Markiere das File als AutoScaled
									pTargetFile->setAutoGenImg(TRUE);
								}
							}
							pVar = pVar->GetNext();
						}
					}

					POSITION posasobj = autoscaleObjs.GetHeadPosition();
					while (posasobj) {
						CObject *pObj = autoscaleObjs.GetAt(posasobj);
						CStringList statsout;
						COLORREF color = RGB(0,0,0);
						bool bold = false;
						// Skalierung durchführen, Test ob skaliert werden muss, wird dort durchgeführt.
						BOOL curstate = CAutoGenImageUtil::generateImage(pObj, bProcessVariants, p, m_pdoc, statsout);
						switch (curstate) {
							case CUtilImage::ScaleResult::resOk: 
							{
								nOk++;

								// Status-Infos eintragen
								CFileStatus srcStatusCur;
								if (pTargetFile) {
									if (CFile::GetStatus(pISTOOLDOC->m_shop.m_Catalog +"\\" + pTargetFile->getAutoGenImgSrcFile(),srcStatusCur)) {
										pTargetFile->setAutoGenImgSrcStatus(&srcStatusCur);
									}
								}

								break;
							}
							case CUtilImage::ScaleResult::resError: 
							{
								color = RGB(255,0,0);
								//bold = true;
								nErrors++; 
								break;
							}
							case CUtilImage::ScaleResult::resWarning: 
							{
								//color = RGB(255,0,0);
								nWarnings++; 
								break;
							}
							case CUtilImage::ScaleResult::resNone:
							{
								nNoSrc++;
								break;
							}
						}
						
						// Nur Fehler ausgeben
						if ((curstate == CUtilImage::ScaleResult::resError) ||
							(curstate == CUtilImage::ScaleResult::resWarning)) {
							CString msg = "";
							CString msgnonewline = "";
							POSITION pos = statsout.GetHeadPosition();
							while (pos) {
								msg += statsout.GetAt(pos) + "\n";
								msgnonewline += statsout.GetAt(pos) + "; ";
								statsout.GetNext(pos);
							}

							// Alles ausgeben, ausser Erfolgsmeldungen
							CString itemid = CString(pItem->GetIdNr());
							CString itemtitle = "\r\nArtikelnummer: " + itemid;
							if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) {
								itemid = CString(((CSubItem*)pObj)->GetIdNr());
								itemtitle = "\r\nVariantenartikelnummer: " + itemid;
							}
							
							if (!bOutputDisabled) {
								if (dlg->m_nPrintedLines < 100) {
									dlg->Display(itemtitle);
									dlg->Display(msg, bold, 0, 0, color);
								} else {
									dlg->Display("\r\n*** zu viele Ausgaben ***\r\nalle weiteren Ausgaben finden Sie in der pilotlog.txt im Projektverzeichnis. ", bold, 0, 0, color);
									bOutputDisabled = TRUE;
								}
							}
							
							if (curstate == CUtilImage::ScaleResult::resError)
								m_pdoc->m_shop.myLogLine("create_generatedimgs", "Fehler Artikel " + itemid + ": " + msgnonewline);
							dlg->UpdateWindow();
						}

						autoscaleObjs.GetNext(posasobj);
					}

					m_pdoc->myautogenimages.GetNext(pos2);
				}
				nDone++;
				if (!(nDone % 5)) {
					DWORD dwCur = ::GetTickCount();
					
					double fTimePerItem = (double)(dwCur - dwStart) / (double)nDone;
					double fToRun = (double)(nItems-nDone) * fTimePerItem / 1000.;

					CTime t = CTime::GetCurrentTime();
					t += CTimeSpan(0, 0, 0, (int)fToRun);
					CString strEnd = t.Format("%H:%M Uhr");

					CString str = ""; str.Format("[%d/%d] geschätzte Fertigstellungszeit: %s", nDone, nItems, strEnd);
					dlg->Display(str);
					dlg->UpdateWindow();
				}
				dlg->SetPos(nDone);
				m_pdoc->myitems.GetNext(pos);
				dlg->PeekAndPump();
			}

			CString end;
			end.Format("\r\n---------------- fertig --------------------\r\nZusammenfassung Bildverarbeitung:\r\n%5d ok\r\n%5d Warnungen\r\n%5d erfolglos\r\n%5d ohne Quellbild\r\n%5d gesamt\r\n\r\n",
			    nOk, nWarnings, nErrors, nNoSrc,nOk + nErrors + nWarnings);
	
			dlg->Display(end);

			dlg->UpdateWindow();
			
			dlg->m_WeiterButton.EnableWindow(1);
		}
	}

	CDialog::OnOK();
}


void CAutoGenImage_ManageDlg::Setup(CIstoolDoc* pdoc) {
	/* Einrichten der Liste falls noch nicht geschehen */
	
	if (!pdoc->myautogenimages.findByFieldName(DN_BILD)) {
		CAutoGenImage* p = new CAutoGenImage();
		p->setField(DN_BILD);
		pdoc->myautogenimages.AddTail(p);
	}

	if (!pdoc->myautogenimages.findByFieldName(DN_DETAILBILD)) {
		CAutoGenImage* p = new CAutoGenImage();
		p->setField(DN_DETAILBILD);
		pdoc->myautogenimages.AddTail(p);
	}
	


	// Falls Einträge für die benutzerdef. Felder nicht existieren, hier anlegen
	POSITION pos = CItem::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName* p = CItem::extra_attrib_name.GetAt(pos);
		if (p->datatype == CCatAttribName::BDD_FILEIMG) {	// Feldtyp: Datei/Bild
			if (!pdoc->myautogenimages.findByFieldName(p->name)) { // Noch nicht eingetragen?
				CAutoGenImage* ps = new CAutoGenImage();
				ps->setField(p->name);
				pdoc->myautogenimages.AddTail(ps);
			}
		}
		CItem::extra_attrib_name.GetNext(pos);
	}
}


BOOL CAutoGenImage_ManageDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_list.ModifyStyle(0, LVS_SHOWSELALWAYS);
	m_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_FLATSB);

	/* Einrichten der Liste falls noch nicht geschehen */
	
	if (!m_pdoc->myautogenimages.findByFieldName(DN_BILD)) {
		CAutoGenImage* p = new CAutoGenImage();
		p->setField(DN_BILD);
		m_listAutoGenImagesWork.AddTail(p);
	}

	if (!m_pdoc->myautogenimages.findByFieldName(DN_DETAILBILD)) {
		CAutoGenImage* p = new CAutoGenImage();
		p->setField(DN_DETAILBILD);
		m_listAutoGenImagesWork.AddTail(p);
	}
	


	// Falls Einträge für die benutzerdef. Felder nicht existieren, hier anlegen
	POSITION pos = CItem::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName* p = CItem::extra_attrib_name.GetAt(pos);
		if (p->datatype == CCatAttribName::BDD_FILEIMG) {	// Feldtyp: Datei/Bild
			if (!m_pdoc->myautogenimages.findByFieldName(p->name)) { // Noch nicht eingetragen?
				CAutoGenImage* ps = new CAutoGenImage();
				ps->setField(p->name);
				m_listAutoGenImagesWork.AddTail(ps);
				//m_pdoc->SetModifiedFlag();
			}
		}
		CItem::extra_attrib_name.GetNext(pos);
	}

	CRect rect;
	m_list.GetWindowRect(&rect);

	int nLine = 0;
	m_list.InsertColumn(nLine++, "Feld", LVCFMT_LEFT, 80);
	m_list.InsertColumn(nLine++, "Quelle", LVCFMT_LEFT, 80);
	m_list.InsertColumn(nLine++, "Manuell eingetr.", LVCFMT_LEFT, 110);
	m_list.InsertColumn(nLine++, "Breite", LVCFMT_LEFT, 40);
	m_list.InsertColumn(nLine++, "Höhe", LVCFMT_LEFT, 40);
	m_list.InsertColumn(nLine++, "Branding", LVCFMT_LEFT, 80);

	rebuildList();

	m_bSyncOnReplication = m_pdoc->m_shop.m_bSyncAutoGenImagesOnReplication;
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CAutoGenImage_ManageDlg::rebuildList() {
	m_list.DeleteAllItems();

	int index = 0;

	POSITION pos = m_listAutoGenImagesWork.GetHeadPosition();
	while (pos) {
		CAutoGenImage* p = m_listAutoGenImagesWork.GetAt(pos);
		BOOL bGenerated = p->getSrc().GetLength() > 0;

		index = m_list.InsertItem(index, p->getField());
		
		if (bGenerated) {
			m_list.SetItemText(index, 1, p->getSrc());

			CString tmp = (p->getOverwriteAll() ? "überschreiben" : "nicht überschreiben");
			m_list.SetItemText(index, 2, tmp);
			
			tmp = ""; tmp.Format("%d", p->getWidth());
			m_list.SetItemText(index, 3, tmp);

			tmp.Format("%d", p->getHeight());
			m_list.SetItemText(index, 4, tmp);

			tmp = (p->getBrandingFile().GetLength() ? "aktiviert" : "-");
			m_list.SetItemText(index, 5, tmp);
		}

		m_list.SetItemData(index, (DWORD_PTR)p);

		index++;

		m_listAutoGenImagesWork.GetNext(pos);
	}
}

#include "autogenimage_editdlg.h"
#include ".\autogenimage_managedlg.h"
void CAutoGenImage_ManageDlg::OnBnClickedBtnEdit()
{
	CAutoGenImage_EditDlg dlg((CAutoGenImage*)m_list.GetItemData(index), &m_listAutoGenImagesWork, m_pdoc);
	if (dlg.DoModal() == IDOK) {
		rebuildList();
		if (!m_listAutoGenImagesWork.compareLists(&m_pdoc->myautogenimages)) {
			GetDlgItem(IDC_STATIC_AUTOSCALE_INFO)->ShowWindow(SW_SHOW);
		} else {
			GetDlgItem(IDC_STATIC_AUTOSCALE_INFO)->ShowWindow(SW_HIDE);
		}
	}
}

void CAutoGenImage_ManageDlg::OnLvnItemchangedListSettings(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	
	index = pNMLV->iItem;
	if ((index >= 0) && (pNMLV->uNewState != 0)) {
		 (CButton*)	GetDlgItem(IDC_BTN_EDIT)->EnableWindow(TRUE);
	} else {
		 (CButton*)	GetDlgItem(IDC_BTN_EDIT)->EnableWindow(FALSE);
	}
	
	*pResult = 0;
}

void CAutoGenImage_ManageDlg::OnNMDblclkListSettings(NMHDR *pNMHDR, LRESULT *pResult)
{
	OnLvnItemchangedListSettings(pNMHDR, pResult);

	if (index >= 0) OnBnClickedBtnEdit();

	*pResult = 0;
}

void CAutoGenImage_ManageDlg::OnBnClickedBtnExportDimgs()
{
	CString outdir = AUTOSCALE_OUTDIR;
	CString msg = "Alle verwendeten Detailbilder werden als Kopie im Ordner '" + outdir + "\\exported\\' abgelegt.";
	msg += "\nDie Dateinamen werden dabei aus der Artikelnummer erzeugt.\n\nMöchten Sie Fortfahren?";
	if (AfxMessageBox(msg, MB_YESNO) != IDYES) return;

	CWaitCursor w;
	
	CFileFind ff;
	if (!ff.FindFile(m_pdoc->m_shop.m_Catalog + "\\" + outdir)) {
		CreateDirectory(m_pdoc->m_shop.m_Catalog + "\\" + outdir, NULL);
	}

	outdir += "\\exported";
	if (!ff.FindFile(m_pdoc->m_shop.m_Catalog + "\\" + outdir)) {
		CreateDirectory(m_pdoc->m_shop.m_Catalog + "\\" + outdir, NULL);
	}

	POSITION pos = m_pdoc->myitems.GetHeadPosition();
	while (pos) {
		CItem *p = m_pdoc->myitems.GetAt(pos);
		if (!p->GetLink()) {
			CString img = p->GetDetailPicture();
			if (img.GetLength() > 3) {
				CParsedFilepath fileinfo;
				if (!CUtilImage::parseFilepath(img, m_pdoc->m_shop.m_Catalog, fileinfo)) {
					AfxMessageBox("Dateiname " + img + " ungültig");
				} else {
					// Ausgabedatei anlegen
					CopyFile(fileinfo.strAbsFilePath, m_pdoc->m_shop.m_Catalog + "\\" + outdir + "\\" + CString(p->GetIdNr()) + "." + fileinfo.strExt, false);
				}
			}
		}
		m_pdoc->myitems.GetNext(pos);
	}
}

void CAutoGenImage_ManageDlg::OnBnClickedBtnScaleExternalImages()
{
	CAutoGenImages_ExternalImages_Sheet sheet("Bildverarbeitung für externe Bild-Dateien");
	sheet.DoModal();
}

void CAutoGenImage_ManageDlg::OnBnClickedBtnForceAutoscale()
{
	if (AfxMessageBox("Möchten Sie wirklich ALLE Bilder neu erzeugen lassen?\n\
Dieser Vorgang kann einige Zeit in Anspruch nehmen.\n\
Ausserdem werden beim nächsten Veröffentlichen alle neu erzeugten Bilder zum Server übertragen.", MB_YESNO) == IDYES) 
	{
		 m_bForceOverwriteAllOnClose = TRUE;
		 GetDlgItem(IDC_STATIC_AUTOSCALE_INFO)->ShowWindow(SW_SHOW);
	}
}
