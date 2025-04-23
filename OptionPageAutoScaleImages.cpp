// OptionPageAutoScaleImages.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OptionPageAutoScaleImages.h"
#include ".\optionpageautoscaleimages.h"
#include "istooldoc.h"
#include "catattrib.h"
#include "autoscaleimage.h"


// COptionPageAutoScaleImages-Dialogfeld

IMPLEMENT_DYNAMIC(COptionPageAutoScaleImages, CDialog)
COptionPageAutoScaleImages::COptionPageAutoScaleImages()
	: CDialog(COptionPageAutoScaleImages::IDD)
{
	m_pdoc = NULL;
	index = -1;
}

COptionPageAutoScaleImages::~COptionPageAutoScaleImages()
{
}

void COptionPageAutoScaleImages::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_SETTINGS, m_list);
}


BEGIN_MESSAGE_MAP(COptionPageAutoScaleImages, CDialog)
	ON_BN_CLICKED(IDC_BTN_EDIT, OnBnClickedBtnEdit)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_SETTINGS, OnLvnItemchangedListSettings)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_SETTINGS, OnNMDblclkListSettings)
	ON_BN_CLICKED(IDC_BTN_EXPORT_DIMGS, OnBnClickedBtnExportDimgs)
END_MESSAGE_MAP()


// COptionPageAutoScaleImages-Meldungshandler
#include "utilimage.h"
#include "dbstatusdlg.h"
void COptionPageAutoScaleImages::OnOK()
{
	if (!m_pdoc->myscaleimages.compareLists(&m_listAutoScaleImagesWork)) {

		// Prüfen, ob etwas eingetragen wurde
		{
			bool abort = true;
			POSITION pos = m_listAutoScaleImagesWork.GetHeadPosition();
			while (pos) {
				CAutoScaleImage* p = m_listAutoScaleImagesWork.GetAt(pos);
				if (p->getSrc() != "") {
					abort = false;
					break;
				}
				m_listAutoScaleImagesWork.GetNext(pos);
			}
			if (abort) {
				CDialog::OnOK();
				return;
			}
		}

		int nErrors = 0;
		int nWarnings = 0;
		int nOk = 0;
		m_pdoc->InvalidateSheets();
		// Erst mal alle Elemente entfernen
		while (m_pdoc->myscaleimages.GetCount()) delete m_pdoc->myscaleimages.RemoveHead();
		// Und dann umkopieren (ByReference)
		m_listAutoScaleImagesWork.copyElementsByRef(&m_pdoc->myscaleimages);
		m_pdoc->SetModifiedFlag();

		if (m_listAutoScaleImagesWork.GetCount()) {
			CDBStatusDlg* dlg = new CDBStatusDlg(NULL, "Bildverarbeitung", TRUE);
			// Verhindert Absturz durch den möglichen Fokus im VPEEdit 
			dlg->SetActiveWindow();
			dlg->m_CancelButton.ShowWindow(SW_HIDE);
			dlg->m_WeiterButton.SetWindowText("OK");
			dlg->m_WeiterButton.EnableWindow(0);
			dlg->m_ClearButton.ShowWindow(SW_HIDE);
			dlg->m_WiederhButton.ShowWindow(SW_HIDE);

			dlg->Display("Die Bildverarbeitung wird durchgeführt...\r\n");    
			
			// Ausgabeverzeichnis
			CString outdir = AUTOSCALE_OUTDIR;
			CString outdirabs = m_pdoc->m_shop.m_Catalog + "\\" + outdir;
			
			dlg->Display("Suche Ausgabeverzeichnis... ");
			///  DAS MUSS HIER GESCHEHEN (EINMALIG)!!! ///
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
				// Verzeichnisse anlegen
				POSITION pos = m_listAutoScaleImagesWork.GetHeadPosition();
				while (pos) {
					CAutoScaleImage *p = m_listAutoScaleImagesWork.GetAt(pos);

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

					m_listAutoScaleImagesWork.GetNext(pos);
				}
			}

			dlg->Display("\r\nDurchlaufe Artikel...\r\n");
			int nItems = m_pdoc->myitems.GetCount();
			int nDone = 0;
			dlg->SetRange(0, nItems);
			dlg->UpdateWindow();
			// Jetzt die Bilder neu erzeugen
			POSITION pos = m_pdoc->myitems.GetHeadPosition(); 
			while (pos) {
				CItem *pItem = m_pdoc->myitems.GetAt(pos);
				// LINKOBJ!!!

				dlg->Display("\r\nArtikel " + CString(pItem->GetIdNr()), 1, 1, 0);

				POSITION pos2 = m_listAutoScaleImagesWork.GetHeadPosition();
				while (pos2) {
					CAutoScaleImage *p = m_listAutoScaleImagesWork.GetAt(pos2);

					// Flag schon gesetzt oder Feld leer:
					// Neu skalieren

					CString srcfield = p->getSrc();
					CString targetfield = p->getField();
					CFileObj *pTargetFile = pItem->getFileObjByName(targetfield);

					CString targetVal = pItem->GetDatabyName(targetfield);

					if (pTargetFile) {
						if ((targetVal.GetLength() < 3) || p->getOverwriteAll()) {
							pTargetFile->setAutoScaled(TRUE);
						}
					}

					CStringList statsout;
					COLORREF color = RGB(0,0,0);
					bool bold = false;
					// Skalierung durchführen, Test ob skaliert werden muss, 
					// wird dort durchgeführt.
					switch (CAutoScaleImageUtil::scaleImage(pItem, p, m_pdoc, statsout)) {
						case CUtilImage::ScaleResult::resOk: 
						{
							nOk++;
							break;
						}
						case CUtilImage::ScaleResult::resError: 
						{
							color = RGB(255,0,0);
							bold = true;
							nErrors++; 
							break;
						}
						case CUtilImage::ScaleResult::resWarning: 
						{
							color = RGB(255,0,0);
							nWarnings++; 
							break;
						}
					}
					
					{
						CString msg = "";
						POSITION pos = statsout.GetHeadPosition();
						while (pos) {
							msg += statsout.GetAt(pos) + "\n";
							statsout.GetNext(pos);
						}

						dlg->Display(msg, bold, 0, 0, color);
						dlg->UpdateWindow();
					}

					m_listAutoScaleImagesWork.GetNext(pos2);
				}
				nDone++;
				dlg->SetPos(nDone);
				m_pdoc->myitems.GetNext(pos);
			}

			dlg->Display("\r\n\r\nBildverarbeitung erfolgreich durchgeführt", 1, 0, 0, RGB(0,0,255));
			CString stats = "";
			stats.Format("(%d Ok, %d Warnungen, %d Fehler)", nOk, nWarnings, nErrors);
			dlg->Display(stats, 1, 0, 0, RGB(0,0,255));
			dlg->UpdateWindow();
			
			dlg->m_WeiterButton.EnableWindow(1);
		}
	}

	CDialog::OnOK();
}

BOOL COptionPageAutoScaleImages::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_list.ModifyStyle(0, LVS_SHOWSELALWAYS);
	m_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_FLATSB);

	/* Einrichten der Liste falls noch nicht geschehen */
	if (!m_listAutoScaleImagesWork.GetCount()) {
		// IMMER: DN_BILD
		// IMMER: DN_DETAILBILD
		// Benutzerdef. Felder später
		CAutoScaleImage* p = new CAutoScaleImage();
		p->setField(DN_BILD);
		m_listAutoScaleImagesWork.AddTail(p);
		p = new CAutoScaleImage();
		p->setField(DN_DETAILBILD);
		m_listAutoScaleImagesWork.AddTail(p);
		//m_pdoc->SetModifiedFlag();
	}

	// Falls Einträge für die benutzerdef. Felder nicht existieren, hier anlegen
	POSITION pos = CItem::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName* p = CItem::extra_attrib_name.GetAt(pos);
		if (p->datatype == CCatAttribName::BDD_FILEIMG) {	// Feldtyp: Datei/Bild
			if (!m_pdoc->myscaleimages.findByFieldName(p->name)) { // Noch nicht eingetragen?
				CAutoScaleImage* ps = new CAutoScaleImage();
				ps->setField(p->name);
				m_listAutoScaleImagesWork.AddTail(ps);
				//m_pdoc->SetModifiedFlag();
			}
		}
		CItem::extra_attrib_name.GetNext(pos);
	}

	CRect rect;
	m_list.GetWindowRect(&rect);

	m_list.InsertColumn(0, "Feld", LVCFMT_LEFT, 80);
	m_list.InsertColumn(1, "Quelle", LVCFMT_LEFT, 80);
	m_list.InsertColumn(2, "Breite", LVCFMT_LEFT, 40);
	m_list.InsertColumn(3, "Höhe", LVCFMT_LEFT, 40);

	rebuildList();

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void COptionPageAutoScaleImages::rebuildList() {
	m_list.DeleteAllItems();

	int index = 0;

	POSITION pos = m_listAutoScaleImagesWork.GetHeadPosition();
	while (pos) {
		CAutoScaleImage* p = m_listAutoScaleImagesWork.GetAt(pos);

		index = m_list.InsertItem(index, p->getField());
		m_list.SetItemText(index, 1, p->getSrc());
		CString tmp = ""; tmp.Format("%d", p->getWidth());
		m_list.SetItemText(index, 2, tmp);
		tmp.Format("%d", p->getHeight());
		m_list.SetItemText(index, 3, tmp);

		m_list.SetItemData(index, (DWORD_PTR)p);

		index++;

		m_listAutoScaleImagesWork.GetNext(pos);
	}
}

#include "autoscaleimage_editdlg.h"
void COptionPageAutoScaleImages::OnBnClickedBtnEdit()
{
	CAutoScaleImage_EditDlg dlg((CAutoScaleImage*)m_list.GetItemData(index), &m_listAutoScaleImagesWork, m_pdoc);
	if (dlg.DoModal() == IDOK) {
		rebuildList();
		if (!m_listAutoScaleImagesWork.compareLists(&m_pdoc->myscaleimages)) {
			GetDlgItem(IDC_STATIC_AUTOSCALE_INFO)->ShowWindow(SW_SHOW);
		} else {
			GetDlgItem(IDC_STATIC_AUTOSCALE_INFO)->ShowWindow(SW_HIDE);
		}
	}
}

void COptionPageAutoScaleImages::OnLvnItemchangedListSettings(NMHDR *pNMHDR, LRESULT *pResult)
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

void COptionPageAutoScaleImages::OnNMDblclkListSettings(NMHDR *pNMHDR, LRESULT *pResult)
{
	OnLvnItemchangedListSettings(pNMHDR, pResult);

	if (index >= 0) OnBnClickedBtnEdit();

	*pResult = 0;
}

void COptionPageAutoScaleImages::OnBnClickedBtnExportDimgs()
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
					CopyFile(fileinfo.strAbsFilePath, m_pdoc->m_shop.m_Catalog + "\\" + outdir + "\\" + CString(p->GetIdNr()) + "." + fileinfo.strExt, false);
				}
			}
		}
		m_pdoc->myitems.GetNext(pos);
	}
}
