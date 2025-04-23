// ItemSheet.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "resource.h"
#include "ItemSheet.h"
#include "CatObj.h"
#include "vpelistctrl.h"
#include "IStoolDoc.h"
#include "FlatListCtrl.h"
#include "IstoolMView.h"
#include "IstoolRightView.h"
#include "ArtikelOptionenView.h"
#include "HTMLEditor/crtview.h"
#include "TabView.h"
#include "MainFrm.h"
#include "Util.h"
#include "pilotini.h"
#include "AutoGenImage.h"


#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CItemSheet

IMPLEMENT_DYNAMIC(CItemSheet, CPropertySheetExt)

CItemSheet::CItemSheet(CIstoolDoc *d, CWnd* pWndParent)
	 : CPropertySheetExt(IDS_PROPSHT_CAPTION1, pWndParent)
{
	m_pdoc=d;
	m_itemtype = 0; //Default sind Artikel

	AddPage(&m_Page1);
	AddPage(&m_Page2);
	AddPage(&m_Page3);
	AddPage(&m_Page4);
	AddPage(&m_Page5);
	AddPage(&m_Page6);

	m_Page1.m_ps = this;
	m_Page2.m_ps = this;
	m_Page3.m_ps = this;
	m_Page4.m_ps = this;
	m_Page5.m_ps = this;
	m_Page6.m_ps = this;
}

CItemSheet::~CItemSheet()
{
}


BEGIN_MESSAGE_MAP(CItemSheet, CPropertySheetExt)
	//{{AFX_MSG_MAP(CItemSheet)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// Werte vom CItem ins Sheet eintragen
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		update						wenn true wird CCEditView gesetzt
/////////////////////////////////////////////////////////////////////////////
void CItemSheet::setData(BOOL update, BOOL init) {
	if (!m_pdoc) return;
		
	if (item) {
		
		m_VorlagenVerz = m_pdoc->m_shop.m_Catalog;
		if (m_itemtype == 0) { // Artikel 
			m_Page1.BuilSteuersatzCombo();
			m_Page1.m_description = item->GetDescription();
			m_Page1.m_idnr = item->GetIdNr();
			m_Page1.m_picture = item->GetPicture();
			m_Page1.m_price = item->GetPrice();
			m_Page1.m_ergaenz1 =  item->GetErgaenz1();
			m_Page1.m_ergaenz2 =  item->GetErgaenz2();
			m_Page1.m_VorlagenVerz = m_VorlagenVerz;
			m_Page1.m_pdoc = m_pdoc;
			m_Page1.selectedSteuersatz = item->GetSteuersatz();
			CFileObj* pFileObj = item->getPictureObj();
			m_Page1.m_bPictureAutoGenImg = (pFileObj ? pFileObj->getAutoGenImg() : FALSE);
			m_Page1.updateAutoGenImageCtrls();

			m_Page1.showPreviewImage();
		
			m_Page2.m_detailtext = item->GetDetailText();
			m_Page2.m_dpicture = item->GetDetailPicture();
			m_Page2.m_template = item->GetTemplate();
			m_Page2.m_VorlagenVerz = m_VorlagenVerz;
			pFileObj = item->getDetailPictureObj();
			m_Page2.m_bDPictureAutoGenImg = (pFileObj ? pFileObj->getAutoGenImg() : FALSE);
			m_Page2.updateAutoGenImageCtrls();

			m_Page3.m_listbox1 = item->GetListbox1();
			m_Page3.m_listbox2 = item->GetListbox2();

			m_Page3.m_ztext = item->GetZText();
			m_Page3.m_seo_url = item->GetSeoUrl();
			m_Page3.m_pdoc = m_pdoc;

			m_Page4.m_pdoc = m_pdoc;

			m_Page5.m_ergaenz3 = item->GetErgaenz3();
			m_Page5.m_ergaenz4 = item->GetErgaenz4();
			m_Page5.m_stafp1 = item->getStafp1();
			m_Page5.m_stafm1 = item->getStafm1();
			m_Page5.m_stafp2 = item->getStafp2();
			m_Page5.m_stafm2 = item->getStafm2();
			m_Page5.m_stafp3 = item->getStafp3();
			m_Page5.m_stafm3 = item->getStafm3();
			m_Page5.m_stafp4 = item->getStafp4();
			m_Page5.m_stafm4 = item->getStafm4();
			m_Page5.m_pdoc = m_pdoc;

			m_Page6.item = item;
			m_Page6.m_ps = this;
			m_Page6.m_VorlagenVerz = m_VorlagenVerz;
			m_Page6.SetInitialBuffer();
		}
		if (m_itemtype == 1) { // Gutschein
			CString t1 = item->GetIdNr();
			t1 = t1.Right(t1.GetLength() - CItem::VoucherPrefix.GetLength());
			m_GSPage1.m_idnr = t1;
			m_GSPage1.m_price = item->GetPrice();
			m_GSPage1.m_pdoc = m_pdoc;

			if (!item->getStafp1().IsEmpty()) 
				m_GSPage1.m_min_order_value = CUtil::cents2c(item->getStafp1());
			else {
				CString gutschein_minwert = Cpilotini::GetProjectProfileString("voucher","min-order-value");
				int i = atoi(gutschein_minwert); 
				CString s;
				s.Format("%d",i*100);
				m_GSPage1.m_min_order_value = CUtil::cents2c(s);
			}			
			if (atoi(item->getStafm1()) > 0) m_GSPage1.m_is_percent = true;
			else m_GSPage1.m_is_percent = false;
			m_GSPage1.m_gs_count = atoi(item->getStafp2());

			m_GSPage1.selectedSteuersatz = item->GetSteuersatz();
//			m_GSPage1.BuilSteuersatzCombo();

			CString temp = item->getStafm2();
			int i = 0;
			int cnt = 0;
			m_GSPage1.m_is_limited = FALSE;
			m_GSPage1.m_productvisiable = FALSE;
			m_GSPage1.m_combineable = FALSE;
			do {
			   CString s = temp.Tokenize(":",i);
			   if (cnt == 0)
					if (s == "1") m_GSPage1.m_is_limited = TRUE;
			   if (cnt == 1)
					if (s == "1") m_GSPage1.m_productvisiable = TRUE;
			   if (cnt == 2)
					if (s == "1") m_GSPage1.m_combineable = TRUE;
			   ++cnt;
			} while (i >= 0);

			if (atoi(item->getStafp3()) > 0) m_GSPage1.m_is_interval = true;
			else m_GSPage1.m_is_interval = false;

			if (!item->getStafm3().IsEmpty())
				m_GSPage1.m_startguelt = atoi(item->getStafm3());
			else
				m_GSPage1.m_startguelt = CTime::GetCurrentTime();

 
			if (!item->getStafp4().IsEmpty())
				m_GSPage1.m_endguelt = atoi(item->getStafp4());
			else
				m_GSPage1.m_endguelt = CTime::GetCurrentTime();
	
			if (atoi(item->getStafm4()) > 0) m_GSPage1.m_is_autocart = true;
			else m_GSPage1.m_is_autocart = false;
			if (!init) {	
				m_GSPage1.OnSetActive(); //Window muss existieren 
			}
			m_GSPage4.m_description = item->GetDescription();
			m_GSPage4.m_picture = item->GetPicture();
			m_GSPage4.m_ergaenz1 =  item->GetErgaenz1();
			m_GSPage4.m_ergaenz2 =  item->GetErgaenz2();
			m_GSPage4.m_VorlagenVerz = m_VorlagenVerz;
			m_GSPage4.m_pdoc = m_pdoc;

			m_GSPage2.m_detailtext = item->GetDetailText();
			m_GSPage2.m_dpicture = item->GetDetailPicture();
			m_GSPage2.m_template = item->GetTemplate();
			m_GSPage2.m_VorlagenVerz = m_VorlagenVerz;

			m_GSPage3.m_listbox1 = item->GetListbox1();
			m_GSPage3.m_listbox2 = item->GetListbox2();

			m_GSPage3.m_ztext = item->GetZText();
			m_GSPage3.m_seo_url = item->GetSeoUrl();
			m_GSPage3.m_pdoc = m_pdoc;

			m_GSPage4.m_pdoc = m_pdoc;

			m_GSPage5.m_ergaenz3 = item->GetErgaenz3();
			m_GSPage5.m_ergaenz4 = item->GetErgaenz4();
			m_GSPage5.m_pdoc = m_pdoc;

			m_GSPage6.item = item;
			m_GSPage6.m_ps = this;
			m_GSPage6.m_VorlagenVerz = m_VorlagenVerz;
			m_GSPage6.SetInitialBuffer();
		}
	}
	if (update && !init) {
		CPropertyPageExt *p = (CPropertyPageExt*) GetActivePage();
		//Refresh nur für sichtbare Seite
		if (item) {
			p->EnableDialog(!item->GetLink());
			p->UpdateData(FALSE);
		}
		else  // kein Item 
		{
			p->EnableDialog(FALSE);
			m_Page6.m_bLoaded = FALSE;
			m_GSPage6.m_bLoaded = FALSE;
		}

		//Text des aktiven Dialogfeldes holen
		CString txt = GetText();
		m_pdoc->m_pRightView->m_pEditView->m_setback = false;
		m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
	} 
	if (item == NULL) { // wg. kein Artikel selektiert
		m_Page6.item =  NULL;
		m_GSPage6.item =  NULL;
	}
}

/////////////////////////////////////////////////////////////////////////////
//	Daten ins Item schreiben
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		---
/////////////////////////////////////////////////////////////////////////////
BOOL CItemSheet::saveData() {

	if (!item) return FALSE;

	BOOL retval;

	// geänderte Werte holen
	CPropertyPageExt* pp = GetActivePage();
	if (retval = pp->UpdateData(TRUE)) {
		CString t1,t2;
		if (m_itemtype == 0) { // Artikel 
			t1 = m_Page1.m_idnr;
		}
		if (m_itemtype == 1) { // Gutschein
			t1 = m_GSPage1.m_idnr;
			t1 = CItem::VoucherPrefix + t1;
		}

		t2 = item->GetIdNr();
		if ((t1.CompareNoCase(t2) != 0) && !item->notstored) {
			if (IDOK ==AfxMessageBox("Sie haben den Primärschlüssel (Artikel-Nr) verändert\n\
dies erfordert die Neuanlage der Datenbank\n\
Wollen Sie die Änderungen trotzdem übernehmen ?",
					MB_OKCANCEL | MB_ICONEXCLAMATION | MB_DEFBUTTON2 )) {

				POSITION p = m_pdoc->myitems.GetHeadPosition();
				while(p) {
					CItem*  x = m_pdoc->myitems.GetAt(p); 
					// doppelte Artikelnummern finden
					if ( (t1 == x->GetIdNr()) && (x != item) &&
						!(x->GetLink() || item->GetLink())) {
						AfxMessageBox("Artikel-Nr \"" +  t1 + "\" wird mehrfach benutzt.\nDoppelte Artikel-Nr können zu unerwünschten Ergebnissen führen.",MB_OK | MB_ICONEXCLAMATION);
					}
					if (((CString) item->GetIdNr() == (CString) x->GetIdNr()) && (x != item) && x->GetLink()) {
						x->setIdNr(t1); // neue IdNr bei Links setzen
					}
					m_pdoc->myitems.GetNext(p);
				}
			}
			else return FALSE;
		}
		item->setIdNr(t1);

		if (m_itemtype == 0) { // Artikel 
			item->setDescription(m_Page1.m_description);
			item->setPicture(m_Page1.m_picture);
			item->setPrice(m_Page1.m_price);
			item->SetErgaenz1(m_Page1.m_ergaenz1);
			item->SetErgaenz2(m_Page1.m_ergaenz2);

			item->SetSteuersatz(m_Page1.selectedSteuersatz);
			CFileObj *pFileObj = item->getPictureObj();
			if (pFileObj) {
				pFileObj->setAutoGenImg(m_Page1.m_bPictureAutoGenImg);
				if (!m_Page1.m_bPictureAutoGenImg) {
					// OverwriteAll-Flag löschen
					CAutoGenImage *pScale = CAutoGenImageUtil::getAutoGenImageByName(DN_BILD);
					if (pScale) {
						if (pScale->getOverwriteAll()) {
							pScale->setOverwriteAll(FALSE);
							m_pdoc->SetModifiedFlag();
						}
					}
				}
			}

			// Seite 2
			item->SetDetailText(m_Page2.m_detailtext);
			item->SetDetailPicture(m_Page2.m_dpicture);
			item->SetTemplate(m_Page2.m_template);
			pFileObj = item->getDetailPictureObj();
			if (pFileObj) {
				pFileObj->setAutoGenImg(m_Page2.m_bDPictureAutoGenImg);
				if (!m_Page2.m_bDPictureAutoGenImg) {
					// OverwriteAll-Flag löschen
					CAutoGenImage *pScale = CAutoGenImageUtil::getAutoGenImageByName(DN_DETAILBILD);
					if (pScale) {
						if (pScale->getOverwriteAll()) {
							pScale->setOverwriteAll(FALSE);
							m_pdoc->SetModifiedFlag();
						}
					}
				}
			}

			// Seite 3
			item->SetListbox1(m_Page3.m_listbox1);
			item->SetListbox2(m_Page3.m_listbox2);
			item->SetZText(m_Page3.m_ztext);
			item->SetSeoUrl(m_Page3.m_seo_url);

			// Seite 5
			item->SetErgaenz3(m_Page5.m_ergaenz3);
			item->SetErgaenz4(m_Page5.m_ergaenz4);

			item->setStafp1(m_Page5.m_stafp1);
			item->setStafm1(m_Page5.m_stafm1);
			item->setStafp2(m_Page5.m_stafp2);
			item->setStafm2(m_Page5.m_stafm2);
			item->setStafp3(m_Page5.m_stafp3);
			item->setStafm3(m_Page5.m_stafm3);
			item->setStafp4(m_Page5.m_stafp4);
			item->setStafm4(m_Page5.m_stafm4);

			// ItemId in SubItems eintragen
			CSubItem* si = item->GetSubItem();
			while (si) {
				si->SetItemRef(m_Page1.m_idnr);
				si=si->GetNext();
			}

			m_Page6.SaveData();

			// Abgleichen der autom. skalierten Bilder
			CAutoGenImageUtil::updateAutoGenImages(item, m_pdoc);
		}
		if (m_itemtype == 1) { // Gutschein

			item->setPrice(m_GSPage1.m_price);

			item->setStafp1(CUtil::c2cents(m_GSPage1.m_min_order_value));

			item->setStafm1((m_GSPage1.m_is_percent?"1":"0"));

			item->SetSteuersatz(m_GSPage1.selectedSteuersatz);

			CString temp;
			temp.Format("%d",m_GSPage1.m_gs_count);
			item->setStafp2(temp);

			temp = "";
			item->setStafm2((m_GSPage1.m_is_limited?"1":"0"));
			if (m_GSPage1.m_is_limited) 
				temp += "1:";
			else {
				temp += "0:";
				item->setStafp2(""); // Leerstring damit Limit in is_item_valid() nicht beachtet wird
			}
			if (m_GSPage1.m_productvisiable) 
				temp += "1:";
			else
				temp += "0:";

			if (m_GSPage1.m_combineable) 
				temp += "1";
			else
				temp += "0";

			item->setStafm2(temp);
			item->setStafp3((m_GSPage1.m_is_interval?"1":"0"));

			// Korrektur der Zeiten
			// Beginn immer ab 00:00:00 und Ende um 23:59:59
			int nYear = m_GSPage1.m_startguelt.GetYear();
			int nMonth = m_GSPage1.m_startguelt.GetMonth();
			int nDay = m_GSPage1.m_startguelt.GetDay();
			if (m_GSPage1.m_startguelt.GetTime()) m_GSPage1.m_startguelt = CTime(nYear, nMonth, nDay, 1, 0, 1);

			nYear = m_GSPage1.m_endguelt.GetYear();
			nMonth = m_GSPage1.m_endguelt.GetMonth();
			nDay = m_GSPage1.m_endguelt.GetDay();
			if (m_GSPage1.m_endguelt.GetTime()) m_GSPage1.m_endguelt = CTime(nYear, nMonth, nDay, 23, 59, 59);

			if (m_GSPage1.m_is_interval) {
				item->setStafm3(CUtil::d2s(m_GSPage1.m_startguelt));
				item->setStafp4(CUtil::d2s(m_GSPage1.m_endguelt));
			} else {
				item->setStafm3("");
				item->setStafp4("");
			}

			item->setStafm4((m_GSPage1.m_is_autocart?"1":"0"));

			// Seite 4
			item->setDescription(m_GSPage4.m_description);
			item->setPicture(m_GSPage4.m_picture);
			item->SetErgaenz1(m_GSPage4.m_ergaenz1);
			item->SetErgaenz2(m_GSPage4.m_ergaenz2);

			// Seite 2
			item->SetDetailText(m_GSPage2.m_detailtext);
			item->SetDetailPicture(m_GSPage2.m_dpicture);
			item->SetTemplate(m_GSPage2.m_template);

			// Seite 3
			item->SetListbox1(m_GSPage3.m_listbox1);
			item->SetListbox2(m_GSPage3.m_listbox2);
			item->SetZText(m_GSPage3.m_ztext);
			item->SetSeoUrl(m_GSPage3.m_seo_url);

			// Seite 5
			item->SetErgaenz3(m_GSPage5.m_ergaenz3);
			item->SetErgaenz4(m_GSPage5.m_ergaenz4);


			m_GSPage6.SaveData();
		}

		SetAllModified(false);
	}
	return retval;
}

CItem* CItemSheet::GetItem()
{
	return item;
}

/////////////////////////////////////////////////////////////////////////////
//	CCEditView - Aktualisierung 
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		text				Neuer Text
/////////////////////////////////////////////////////////////////////////////
void CItemSheet::SetText(_bstr_t text)
{

	CWnd* pWnd = NULL;

	CPropertyPageExt *activepage = (CPropertyPageExt*)(GetPage(GetActiveIndex()));

	if (activepage->m_editid) {
		pWnd = activepage->GetDlgItem(activepage->m_editid);

	 	if (pWnd != NULL)
			if (IsWindow(pWnd->m_hWnd)) {
				pWnd->SetWindowText(text);
				activepage->SetModified();
				activepage->UpdateData();
			}
	}
}

/////////////////////////////////////////////////////////////////////////////
//	Hole Text des zuletzt fokussierten Feldes
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		---
/////////////////////////////////////////////////////////////////////////////
CString CItemSheet::GetText()
{

	CWnd* pWnd = NULL;

	CPropertyPageExt *activepage = (CPropertyPageExt*)(GetPage(GetActiveIndex()));
	pWnd = activepage->GetDlgItem(activepage->m_editid);

	if (pWnd != NULL) {
		if (IsWindow(pWnd->m_hWnd)) {
			CString res;
			activepage->UpdateData(FALSE);
			pWnd->GetWindowText(res);
			return res;
		}
	} 
	return "";
}

void CItemSheet::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CPropertySheetExt::OnShowWindow(bShow, nStatus);
}

BOOL CItemSheet::OnInitDialog() 
{
	BOOL bResult = CPropertySheetExt::OnInitDialog();
	
	CTabCtrl * pTab = GetTabControl();
	if (pTab == NULL)
		return TRUE;	
	pTab->ModifyStyle(TCS_MULTILINE, 0);
	
	return bResult;
}

BOOL CItemSheet::IsModified()
{
	if (!item) return false;
	else return CPropertySheetExt::IsModified();
}

void CItemSheet::SetItem(CItem *pItem)
{
	item = pItem;

	SetAllModified(false);
	if (!item) return;

	int itemtype = 0;
	
	if (item && item->IsVoucher()) {
		itemtype = 1;
	}
	// Wechsel des Types
	if (m_itemtype != itemtype) {
		m_itemtype = itemtype;
		int k = GetPageCount();
		for (int i = 0; i < k; ++i) {
			RemovePage(0);
		}
		if (itemtype == 0) { //Artikel
			AddPage(&m_Page1);
			AddPage(&m_Page2);
			AddPage(&m_Page3);
			AddPage(&m_Page4);
			AddPage(&m_Page5);
			AddPage(&m_Page6);

			m_Page1.m_ps = this;
			m_Page2.m_ps = this;
			m_Page3.m_ps = this;
			m_Page4.m_ps = this;
			m_Page5.m_ps = this;
			m_Page6.m_ps = this;
			SetActivePage(0);
			setData(true,false); // Daten eintragen damit kein Fehlermeldung bei Gültigkeitsprüfung
		}
		if (itemtype == 1) { //Gutschein
			AddPage(&m_GSPage1);
			AddPage(&m_GSPage4);
			AddPage(&m_GSPage2);
			AddPage(&m_GSPage3);
			AddPage(&m_GSPage5);
			AddPage(&m_GSPage6);

			m_GSPage1.m_ps = this;
			m_GSPage2.m_ps = this;
			m_GSPage3.m_ps = this;
			m_GSPage4.m_ps = this;
			m_GSPage5.m_ps = this;
			m_GSPage6.m_ps = this;
			SetActivePage(0);
			setData(true,true);  // Daten eintragen damit kein Fehlermeldung bei Gültigkeitsprüfung
		}
	}
}

void CItemSheet::SetTitle(CString tit) {
	CArtikelOptionenView* pView = m_pdoc->m_pRightView->m_pArtikelView;
	pView->SetTitle(tit);	
};

#include "autogenimage.h"
void CItemSheet::showAutoGenImageInfos(CString strField) {
	CString msg = "";
	CAutoGenImage* pAutoGenImage = CAutoGenImageUtil::getAutoGenImageByName(strField);

	if (!pAutoGenImage) return;

	msg += "Quelle: " + pAutoGenImage->getSrc() + "\n";
    
	if (pAutoGenImage->getSrc() == "(Verzeichnis)") {
		// m_Page1.m_idnr ist INKLUSIVE \0, deshalb hier auf die wirkliche Textlänge "trimmen"
		char cItemid[40] = "";
		strcpy_s(cItemid, m_Page1.m_idnr.GetBuffer());
		CString itemid(cItemid);
		
		CString filename = pAutoGenImage->getImageDir() + "\\";
		filename += pAutoGenImage->getImageDirPrefix() + itemid + pAutoGenImage->getImageDirPostfix();
		filename += ".*";
		msg += "Datei: " + filename + " (";
		CFileFind ff;
		if (ff.FindFile(m_pdoc->m_shop.m_Catalog + "\\" + filename)) {
			msg += "vorhanden";
		} else {
			msg += "NICHT vorhanden";
		}
		msg += ")\n";

		/* Ab hier: Dateiname der Zieldatei bestimmen */
		/* Und zwar analog zu CAutoGenImageUtil::generateImage! */

		// Dateipfad parsen
		CString srcfile = pAutoGenImage->getSrc();
		CParsedFilepath fileinfo;

		{
			CFileFind ff;

			CString searchdir = m_pdoc->m_shop.m_Catalog + "\\";
			CString searchpattern = "";
			
			if (pAutoGenImage->getImageDir() != "") {
				searchdir += pAutoGenImage->getImageDir() + "\\";
			}
			
			searchpattern = searchdir + pAutoGenImage->getImageDirPrefix() + itemid + pAutoGenImage->getImageDirPostfix() + ".*";

			if (ff.FindFile(searchpattern)) {
				ff.FindNextFile();
				srcfile = ff.GetFilePath();
				srcfile.Delete(0, m_pdoc->m_shop.m_Catalog.GetLength() + 1); // relativen Pfad bilden
				//srcfile.Replace("\\", "/"); // SP-Standard
			}

			ff.Close();
		}

		if (!CUtilImage::parseFilepath(srcfile, m_pdoc->m_shop.m_Catalog, fileinfo)) {
			msg += "Ausgabedatei: - (ungültiger Dateiname der Eingabedatei oder Datei nicht vorhanden)\n";
		} else {
			// Ein bestimmtes Ausgabeformat erzwingen?
			if (pAutoGenImage->getFileTypeOut() != "") {
				fileinfo.strExt = pAutoGenImage->getFileTypeOut();
			}

			// Ausgabedatei
			CString newfile = "";
			newfile.Format("%s\\%dx%d\\%s.%s", AUTOSCALE_OUTDIR, 
				pAutoGenImage->getWidth(), pAutoGenImage->getHeight(), fileinfo.strName, fileinfo.strExt);
			msg += "Ausgabedatei: " + newfile + "\n";
		}
	}

	AfxMessageBox(msg);
}