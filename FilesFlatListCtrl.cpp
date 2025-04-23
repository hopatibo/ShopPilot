#include "stdafx.h"
#include ".\filesflatlistctrl.h"
#include "istool.h"
#include "istooldoc.h"
#include "util.h"

CFilesFlatListCtrl::CFilesFlatListCtrl(void)
{
}

CFilesFlatListCtrl::~CFilesFlatListCtrl(void)
{
}
BEGIN_MESSAGE_MAP(CFilesFlatListCtrl, CFlatListCtrl)
END_MESSAGE_MAP()

#include <sys/types.h>
#include <sys/stat.h>
// Fügt einen neuen Eintrag in den Tree ein (inkl. Bild, Daten, Beschriftungen)
void CFilesFlatListCtrl::InsertNewItem(CString strCol1, CString strCol2, CString strCol3, int image,
								   CItem* pItem, CItemEx* pItemEx, CPage* pPage, CFrame* pFrame,
								   BOOL bTabs, BOOL bAufschlag, BOOL bMakro,
								   CHaendlerData* pHaendler, CPageEx* pPageEx, CUserData* pUser)
{
	ASSERT (pISTOOLDOC);
	CListCtrl* pList = this;
	ASSERT (pList);
	
	CFilesFlatListCtrl::TSearchItem* pData = NULL;
	//ASSERT (pItem || pPage || pFrame || bTabs || bAufschlag || bMakro || pHaendler);
	if (pItem || pItemEx || pPage || pFrame || bTabs || bAufschlag || bMakro || pHaendler) {
		pData = new CFilesFlatListCtrl::TSearchItem;
		pData->pItem = pItem;
		pData->pItemEx = pItemEx;
		pData->pPage = pPage;
		pData->pFrame = pFrame;
		pData->bTabs = bTabs;
		pData->bAufschlag = bAufschlag;
		pData->bMakro = bMakro;
		pData->pHaendler = pHaendler;
		pData->pPageEx = pPageEx;
	} 

	if (pItemEx) {
		CImageList tempImgList;
		tempImgList.Create(IDB_IMAGELIST,16,0,RGB(255,0,255));
		int iOffsetEx = tempImgList.GetImageCount();
		if (pItemEx->hidden) {
			image = 0;
		//unverändert
		} else if (!pItemEx->modified) {
			if (!pItem->GetLink())
				if (pItem->GetSubItem()) 
					image = 15;
				else
					if ( pItem->GetDetailAvaliable() ) 
						image = 9;
					else
						image = 3;
			else			
				if (pItem->GetSubItem()) 
					image = 21;
				else
					if ( pItem->GetDetailAvaliable() ) 
						image = 13;
					else
						image = 12;

		} else { //verändert
			if (!pItem->GetLink())
				if (pItem->GetSubItem()) 
					image = 16;
				else
					if ( pItem->GetDetailAvaliable() ) 
						image = 10;
					else
						image = 4;
			else			
				if (pItem->GetSubItem()) 
					image = 20;
				else
					if ( pItem->GetDetailAvaliable() ) 
						image = 19;
					else
						image = 22;
		}
		image += iOffsetEx; // Wegen Subkatbilder, die angehangen sind
	} else if (pItem) {
		if (!pItem->GetLink())
			if (pItem->GetSubItem()) 
				image = 15;
			else
				if ( pItem->GetDetailAvaliable() ) 
					image = 9;
				else
					image = 3;
		else			
			if (pItem->GetSubItem()) 
				image = 26;
			else
				if ( pItem->GetDetailAvaliable() ) 
					image = 13;
				else
					image = 12;
	}

	int index = pList->GetItemCount();
	index = pList->InsertItem(index, strCol1, image);
	pList->SetItemText(index, 1, strCol2);
	pList->SetItemText(index, 2, strCol3);
	pList->SetItemData(index, (DWORD)pData);
}

#include "catattrib.h"
void CFilesFlatListCtrl::FindObjWithFile(CString toSearch) {

	ASSERT (pISTOOLDOC);
	CListCtrl* pList = this;
	ASSERT (pList);
	
	BOOL bFound = FALSE;

	toSearch = ConvSlashesToBackslashes(toSearch);

	// In Artikeln suchen
	POSITION pos = pISTOOLDOC->myitems.GetHeadPosition();	
	while (pos) {
		CItem* pi = pISTOOLDOC->myitems.GetAt(pos);
		ASSERT (pi);

		CString templ = ConvSlashesToBackslashes(pi->GetTemplate());
		CString detpic = ConvSlashesToBackslashes(pi->GetDetailPicture());
		CString pic = ConvSlashesToBackslashes((CString)pi->GetPicture());

		if ((templ.CompareNoCase(toSearch) == 0) ||
			(detpic.CompareNoCase(toSearch) == 0) ||
			(pic.CompareNoCase(toSearch) == 0)) 
		{			
			CString out = "";
			out.Format("%s [%s]", pi->GetIdNr(), pi->GetPageRef());
			InsertNewItem(out, pi->GetDescription(), toSearch, 9, pi, NULL, NULL, NULL, false, false, false, NULL, NULL);
			bFound = TRUE;
		} 
		
		{ // Benutzerdef. Felder durchsuchen
			POSITION pos2 = pi->extra_attrib_data.GetHeadPosition();
			while (pos2) {
				CCatAttribData* cad = pi->extra_attrib_data.GetAt(pos2);
				if (cad->fp) {
					if (ConvSlashesToBackslashes(cad->GetValue()).CompareNoCase(toSearch) == 0) {
						CString out = "";
						out.Format("%s [%s]", pi->GetIdNr(), pi->GetPageRef());
						InsertNewItem(out, pi->GetDescription(), toSearch, 9, pi, NULL, NULL, NULL, false, false, false, NULL, NULL);	
						bFound = TRUE;
					}
				}
				pi->extra_attrib_data.GetNext(pos2);
			}
		}

		{ // Benutzerdef. Felder (VARIANTEN) durchsuchen
			CSubItem* pSubItem = pi->GetSubItem();
			while (pSubItem) {
				POSITION pad = pSubItem->extra_attrib_data.GetHeadPosition();
				while (pad) {
					CCatAttribData *ad = pSubItem->extra_attrib_data.GetAt(pad);
					if (ad) {
						if (ad->fp) {
							if (ConvSlashesToBackslashes(ad->GetValue()).CompareNoCase(toSearch) == 0) {
								CString out = "";
								CString descr = "";
								out.Format("%s [%s]", pi->GetIdNr(), pi->GetPageRef());
								descr.Format("(Variante: %s, Feld: %s)", pSubItem->GetIdNr(), ad->name);
								InsertNewItem(out, descr, toSearch, 9, pi, NULL, NULL, NULL, false, false, false, NULL, NULL);	
								bFound = TRUE;
							}
						}
					}
					pSubItem->extra_attrib_data.GetNext(pad);
				}	
				pSubItem = pSubItem->GetNext();
			}
		}

		{	// Benutzerdef. Felder der Subkatalog-Artikel durchsuchen
			CItemEx* piex = pi->itemexroot;
			while (piex) {
				POSITION pos2 = piex->extra_attrib_data.GetHeadPosition();
				while (pos2) {
					CCatAttribData* cad = piex->extra_attrib_data.GetAt(pos2);
					if (cad->fp) {	// zeigt auf CFileObj falls vom Typ Datei
						if (ConvSlashesToBackslashes(cad->GetValue()).CompareNoCase(toSearch) == 0) {
							CString out = "";
							out.Format("%s [%s]", pi->GetIdNr(), pi->GetPageRef());
							CString descr = "";
							descr.Format("(Subkatalog ID: %d) %s", piex->subcatid, pi->GetDescription());
							InsertNewItem(out, descr, toSearch, 9, pi, piex, NULL, NULL, false, false, false, NULL, NULL);	
							bFound = TRUE;
						}
					}
					piex->extra_attrib_data.GetNext(pos2);
				}
				piex = piex->next;
			}
		} 

		pISTOOLDOC->myitems.GetNext(pos);
	}

	// In Seiten suchen
	pos = pISTOOLDOC->mypages.GetHeadPosition();
	while (pos) {
		CPage* pg = pISTOOLDOC->mypages.GetAt(pos);
		ASSERT(pg);

		CString templ = ConvSlashesToBackslashes(((CString)pg->GetTemplate()));
		CString icon = ConvSlashesToBackslashes(pg->GetIcon());
		CString pic = ConvSlashesToBackslashes(((CString)pg->GetPicture()));

		if ((templ.CompareNoCase(toSearch) == 0) ||
			(icon.CompareNoCase(toSearch) == 0) ||
			(pic.CompareNoCase(toSearch) == 0)) 
		{
			CString title = pg->GetDescription();
			if (pg->GetIntIdNr() == CPage::DPT_ALTER_ORDER) // Altorder
			{
				title = "Alternativer Bestellablauf";
			}
			InsertNewItem(pg->GetIdNr(), title, toSearch, pg->GetType(), NULL, NULL, pg, NULL, false, false, false, NULL, NULL);
			bFound = TRUE;
		}

		if (pg->GetIntIdNr() == CPage::DPT_ALTER_ORDER) // Altorder
		{
			CStringArray files;
			int nFiles = CUtil::split("|", (CString)pg->GetDescription(), &files);
			for (int i = 0; i < nFiles; i++) {
				if (ConvSlashesToBackslashes(files[i]).CompareNoCase(toSearch) == 0) {
					InsertNewItem(pg->GetIdNr(), "Alternativer Bestellablauf", toSearch, pg->GetType(), NULL, NULL, pg, NULL, false, false, false, NULL, NULL);
					bFound = TRUE;
				}
			}
		}

		CPageEx* pgex = pg->pageexroot;
		while (pgex) {
			CString templ1 = ConvSlashesToBackslashes(pgex->GetTemplate());
			CString templ2 = ConvSlashesToBackslashes(pgex->GetTemplate2());
			CString templ3 = ConvSlashesToBackslashes(pgex->GetTemplate3());
			if ((templ1.CompareNoCase(toSearch) == 0) ||
				(templ2.CompareNoCase(toSearch) == 0) ||
				(templ3.CompareNoCase(toSearch) == 0)) 
			{
				CString title = pgex->Description;
				if (pg->GetIntIdNr() == CPage::DPT_ALTER_ORDER) // Altorder
				{
					title = "Alternativer Bestellablauf";
				}
				CString subcatid = "";
				subcatid.Format("%d", pgex->subcatid);
				InsertNewItem(CString(pg->GetIdNr()), 
					"(Subkatalog ID: "+subcatid + ")" + title, toSearch, 
					pg->GetType(), NULL, NULL, pg, NULL, false, false, false, NULL, pgex);
				bFound = TRUE;
			}
			pgex = pgex->next;
		}

		pISTOOLDOC->mypages.GetNext(pos);
	}

	// In Forms suchen (XML-/Mailvorlagen)
	pos = pISTOOLDOC->myforms.GetHeadPosition();
	while (pos) {
		CFormObj* form = pISTOOLDOC->myforms.GetAt(pos);
		ASSERT(form);

		CString mail_user = ConvSlashesToBackslashes(form->GetUsrMailTemplate());
		CString mail_merch = ConvSlashesToBackslashes(form->GetMerchMailTemplate());
		CString action_templ = ConvSlashesToBackslashes(form->GetActionTemplate());

		if ((mail_user.CompareNoCase(toSearch) == 0) ||
			(mail_merch.CompareNoCase(toSearch) == 0) ||
			(action_templ.CompareNoCase(toSearch) == 0)) 
		{
			//InsertNewItem(pg->GetIdNr(), pg->GetDescription(), toSearch, pg->GetType(), NULL, NULL, pg, NULL, false, false, false, NULL, NULL);
			CPage* pg = pISTOOLDOC->mypages.FindByPageId(atoi((CString)form->GetPageRef()));
			ASSERT(pg);
			InsertNewItem(pg->GetIdNr(), pg->GetDescription(), toSearch, pg->GetType(), NULL, NULL, pg, NULL, false, false, false, NULL, NULL);
			bFound = TRUE;
		}

		pISTOOLDOC->myforms.GetNext(pos);
	}

	// In Frames suchen
	pos = pISTOOLDOC->myframes.GetHeadPosition();
	while (pos) {
		CFrame* pf = pISTOOLDOC->myframes.GetAt(pos);
		ASSERT(pf);

		CString ecke = ConvSlashesToBackslashes(pf->m_ecke.GetFilename());
		CString eckeplus = ConvSlashesToBackslashes(pf->m_eckeplus.GetFilename());
		CString eckeminus = ConvSlashesToBackslashes(pf->m_eckeminus.GetFilename());
		CString t = ConvSlashesToBackslashes(pf->m_t.GetFilename());
		CString tplus = ConvSlashesToBackslashes(pf->m_tplus.GetFilename());
		CString tminus = ConvSlashesToBackslashes(pf->m_tminus.GetFilename());
		CString vertikal = ConvSlashesToBackslashes(pf->m_vertikal.GetFilename());
		CString platzhalter = ConvSlashesToBackslashes(pf->m_platzhalter.GetFilename());
		CString morestyles = ConvSlashesToBackslashes(pf->m_morestyles.GetFilename());

		CString bgimg = ConvSlashesToBackslashes(pf->m_bgimg.GetFilename());
		CString custack = ConvSlashesToBackslashes(pf->m_custack.GetFilename());
		//CString	m_emailmerchant = ConvSlashesToBackslashes(pf->m_emailmerchant);
		CString merchack = ConvSlashesToBackslashes(pf->m_merchack.GetFilename());
		CString stemplate = ConvSlashesToBackslashes(pf->m_template.GetFilename());
//		CString template2 = ConvSlashesToBackslashes(pf->m_template2.GetFilename());
		//CString	m_emailmerreply = ConvSlashesToBackslashes(pf->m_emailmerreply);

		if ((ecke.CompareNoCase(toSearch) == 0) ||
			(eckeplus.CompareNoCase(toSearch) == 0) ||
			(eckeminus.CompareNoCase(toSearch) == 0) ||
			(t.CompareNoCase(toSearch) == 0) ||
			(tplus.CompareNoCase(toSearch) == 0) ||
			(tminus.CompareNoCase(toSearch) == 0) ||
			(vertikal.CompareNoCase(toSearch) == 0) ||
			(platzhalter.CompareNoCase(toSearch) == 0) ||
			(morestyles.CompareNoCase(toSearch) == 0) ||
			(bgimg.CompareNoCase(toSearch) == 0) ||
			(custack.CompareNoCase(toSearch) == 0) ||
			(merchack.CompareNoCase(toSearch) == 0) ||
			(stemplate.CompareNoCase(toSearch) == 0) /*||
			(template2.CompareNoCase(toSearch) == 0)*/) 
		{
			CString text;
			text.Format("%d", pf->Get_idd());
			if (pf->Get_idd() < 0) text = "";
			InsertNewItem(text, pf->GetDescription(), toSearch, pf->GetType(), NULL, NULL, NULL, pf, false, false, false, NULL, NULL);
			bFound = TRUE;
		}

		pISTOOLDOC->myframes.GetNext(pos);
	}

	// In Aufschlagliste suchen
	pos = pISTOOLDOC->myaufschlaglist.GetHeadPosition();
	while (pos) {
		CAufschlag* pa = pISTOOLDOC->myaufschlaglist.GetAt(pos);
		ASSERT(pa);
		CString bestellform = ConvSlashesToBackslashes(pa->bestform.GetFilename());
		CString mailvorl = ConvSlashesToBackslashes(pa->mailvorlage.GetFilename());
		if ((toSearch.CompareNoCase(bestellform) == 0) ||
			(toSearch.CompareNoCase(mailvorl) == 0)) 
		{
			CString desc = "Bestellung | Zahlungskosten | ";
			desc += pa->bezeichnung;
			//InsertNewItem("", desc, (DWORD)pData, 0);
			InsertNewItem("", desc, toSearch, 0, NULL, NULL, NULL, NULL, false, true, false, NULL, NULL);
			bFound = TRUE;
			break;
		}
		pISTOOLDOC->myaufschlaglist.GetNext(pos);
	}

	// Feste Shop Dateien (bisher nur Tabs)
	if ((toSearch.CompareNoCase(ConvSlashesToBackslashes(pISTOOLDOC->m_shop.m_fileTab_left.GetFilename())) == 0) ||
		(toSearch.CompareNoCase(ConvSlashesToBackslashes(pISTOOLDOC->m_shop.m_fileTab_left_a.GetFilename())) == 0) ||
		(toSearch.CompareNoCase(ConvSlashesToBackslashes(pISTOOLDOC->m_shop.m_fileTab_topleft.GetFilename())) == 0) ||
		(toSearch.CompareNoCase(ConvSlashesToBackslashes(pISTOOLDOC->m_shop.m_fileTab_topleft_a.GetFilename())) == 0) ||
		(toSearch.CompareNoCase(ConvSlashesToBackslashes(pISTOOLDOC->m_shop.m_fileTab_top.GetFilename())) == 0) ||
		(toSearch.CompareNoCase(ConvSlashesToBackslashes(pISTOOLDOC->m_shop.m_fileTab_top_a.GetFilename())) == 0) ||
		(toSearch.CompareNoCase(ConvSlashesToBackslashes(pISTOOLDOC->m_shop.m_fileTab_topright.GetFilename())) == 0) ||
		(toSearch.CompareNoCase(ConvSlashesToBackslashes(pISTOOLDOC->m_shop.m_fileTab_topright_a.GetFilename())) == 0) ||
		(toSearch.CompareNoCase(ConvSlashesToBackslashes(pISTOOLDOC->m_shop.m_fileTab_right.GetFilename())) == 0) ||
		(toSearch.CompareNoCase(ConvSlashesToBackslashes(pISTOOLDOC->m_shop.m_fileTab_right_a.GetFilename())) == 0)) 
	{
		//InsertNewItem("", "Tabdesign", (DWORD)pData, 0);
		InsertNewItem("", "Tabdesign", toSearch, 0, NULL, NULL, NULL, NULL, true, false, false, NULL, NULL);
	}

	// HTMLMakros (WK, zurück usw.) durchsuchen...
	for (int i = 0; i < CShop::M_LAST; i++) {
		CString s = ConvSlashesToBackslashes(pISTOOLDOC->m_shop.Makro[i].Picture.GetFilename());
		if (toSearch.CompareNoCase(s) == 0) {
			//InsertNewItem("", "HTML-Makro", (DWORD)pData, 0);	
			InsertNewItem("", "HTML-Makro", toSearch, 0, NULL, NULL, NULL, NULL, false, false, true, NULL, NULL);
			bFound = TRUE;
		}
	}

	// Händlerdaten
	pos = pISTOOLDOC->myhaendlerlist.GetHeadPosition();
	while (pos) {
		CHaendlerData* pa = pISTOOLDOC->myhaendlerlist.GetAt(pos);
		ASSERT(pa);
		
		CString vorlage_haendler	= ConvSlashesToBackslashes(pa->Gethhaendler_ack());
		CString vorlage_kunde		= ConvSlashesToBackslashes(pa->Gethkunde_ack());
		CString logo				= ConvSlashesToBackslashes(pa->Gethlogo());
		CString vorlage2_haendler	= ConvSlashesToBackslashes(pa->Gethhaendler_ack2());	
		CString bestelldaten_vorl	= ConvSlashesToBackslashes(pa->m_bestelldaten_vorl.GetFilename());
		CString impdatei			= ConvSlashesToBackslashes(pa->Gethimpdatei());
		BOOL bFoundInUserdefFields	= FALSE;

		{ // Benutzerdef. Felder durchsuchen
			POSITION pos2 = pa->extra_attrib_data.GetHeadPosition();
			while (pos2) {
				CCatAttribData* cad = pa->extra_attrib_data.GetAt(pos2);
				if (cad->fp) {
					if (ConvSlashesToBackslashes(cad->GetValue()).CompareNoCase(toSearch) == 0) {
						bFoundInUserdefFields = TRUE;
						bFound = TRUE;
						break;
					}
				}
				pa->extra_attrib_data.GetNext(pos2);
			}
		}
		
		if ((toSearch.CompareNoCase(vorlage_haendler) == 0) ||
			(toSearch.CompareNoCase(vorlage_kunde) == 0) ||
			(toSearch.CompareNoCase(logo) == 0) ||
			(toSearch.CompareNoCase(vorlage2_haendler) == 0) ||
			(toSearch.CompareNoCase(bestelldaten_vorl) == 0) ||
			//(toSearch.CompareNoCase() == 0) ||
			(toSearch.CompareNoCase(impdatei) == 0) || bFoundInUserdefFields) 
		{
			CString desc = "Händler: ";
			desc += pa->Gethname() + " - " + pa->Gethid();
			//desc += pa->bezeichnung;
			//InsertNewItem("", desc, (DWORD)pData, 0);
			int nImage = 27;
			if (pa->Getstandard()) {
				nImage = 32;
			}
			InsertNewItem("", desc, toSearch, nImage, NULL, NULL, NULL, NULL, false, false, false, pa, NULL);
			bFound = TRUE;
		}
		pISTOOLDOC->myhaendlerlist.GetNext(pos);
	}

	// Kunden
	pos = pISTOOLDOC->myuserlist.GetHeadPosition();
	while (pos) {
		CUserData* pu = pISTOOLDOC->myuserlist.GetAt(pos);
		ASSERT(pu);

		BOOL bFoundInUserdefFields	= FALSE;

		{ // Benutzerdef. Felder durchsuchen
			POSITION pos2 = pu->extra_attrib_data.GetHeadPosition();
			while (pos2) {
				CCatAttribData* cad = pu->extra_attrib_data.GetAt(pos2);
				if (cad->fp) {
					if (ConvSlashesToBackslashes(cad->GetValue()).CompareNoCase(toSearch) == 0) {
						bFoundInUserdefFields = TRUE;
						bFound = TRUE;
						break;
					}
				}
				pu->extra_attrib_data.GetNext(pos2);
			}
		} 
		
		if (bFoundInUserdefFields)
		{
			CString desc = "Kunde: ";
			desc += pu->GetIdNr();
			//desc += pa->bezeichnung;
			//InsertNewItem("", desc, (DWORD)pData, 0);
			
			int nImage = -1;
			/* // Da das ein anderes Bitmap ist...
			if (pu->cttype == CUserData::CT_NORMAL)			nImage = 10;
			else if (pu->cttype == CUserData::CT_ONLINE)	nImage = 13;
			else if (pu->cttype == CUserData::CT_ADMIN)		nImage = 18;
			else if (pu->cttype == CUserData::CT_PROXY)		nImage = 19;
			*/

			InsertNewItem("", desc, toSearch, nImage, NULL, NULL, NULL, NULL, false, false, false, NULL, NULL, pu);
			bFound = TRUE;
		}
		pISTOOLDOC->myuserlist.GetNext(pos);
	}

	// Keine Daten gefunden?
	if (!bFound) {
		InsertNewItem("", "(Keine Objekte gefunden, evtl. zusätzliche Datei)", toSearch, -1, NULL, NULL, NULL, NULL, false, false, false, NULL, NULL);
	}

	// Spaltenbreiten neu berechnen
	UpdateColumnWidths();
}

// Anpassen der Spaltenbreiten daran, ob in der ersten Spalte überhaupt Text steht
void CFilesFlatListCtrl::UpdateColumnWidths()
{
	//return;
	ASSERT (pISTOOLDOC);
	CListCtrl* pList = this;
	ASSERT (pList);
	BOOL bMin = TRUE;
	for (int i = 0; i <= pList->GetItemCount()-1; i++) {
		if (!(pList->GetItemText(i, 0).IsEmpty())) {
			bMin = FALSE;
			break;
		}
	}
	CRect rect;
	pList->GetWindowRect(rect);
	if (bMin) {	// Kein Text -> erste Spalte minimieren, sodass nur noch das Icon darg. wird
		pList->SetColumnWidth(0, 20);
		LVCOLUMN col;
		char test[255];
		col.mask = LVCF_TEXT;
		col.cchTextMax = 255;
		col.pszText = test;
		BOOL res = pList->GetColumn(0, &col);
		if (res) {
			col.pszText = "";
			pList->SetColumn(0, &col);
		}
	} else {	// Text vorhanden, 1. Spalte darstellen
		pList->SetColumnWidth(0, 100);
		LVCOLUMN col;
		char test[255];
		col.mask = LVCF_TEXT;
		col.cchTextMax = 255;
		col.pszText = test;
		BOOL res = pList->GetColumn(0, &col);
		if (res) {
			col.pszText = "Artikel- / Seitennr.";
			pList->SetColumn(0, &col);
		}
	}
	pList->SetColumnWidth(1, rect.Width()-pList->GetColumnWidth(0) - 200);
	pList->SetColumnWidth(2, 200);
}

// Kleine Hilfsfunktion, die alle / durch \ ersetzt 
CString CFilesFlatListCtrl::ConvSlashesToBackslashes(CString str)
{
	str.Replace("/", "\\");
	return str;
}

