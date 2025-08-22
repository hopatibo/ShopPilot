// DoImport.cpp: Implementierung der Klasse CDoImport.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "istool.h"
#include "util.h"
#include "catobj.h"
#include "istooldoc.h"
#include "catattrib.h"
#include "DoImport.h"
#include "mainfrm.h"
#include "dlgmessageex.h"
#include "istoolmvmerch.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CDoImport::CDoImport(CIstoolDoc *doc)
{
	mydoc = doc;
	nicht_zugeordnet = NULL;
	m_nverknpfloeschen = FALSE;
	m_verknpfauto = FALSE;
	m_addroot = FALSE;
	m_rootline = "";
	m_rootflag = FALSE;
}

CDoImport::~CDoImport()
{

}

// Auswahl der zu löschenden Bereiche
#define DELETE_ITEM 1
#define DELETE_PAGE 2
#define DELETE_LIST 4



CPage*  CDoImport::CreateNotAssignedPage(CString Id, CString Pgref)
{
	static BOOL dontask = FALSE;
	static int  radio = 0;

	if (!dontask) {
		CDlgMessageEx dlg;
		dlg.m_titel = "Seite kann nicht zugeordnet werden";
		dlg.m_descr = "Die Seite " + Id +  " konnte nicht eingeordnet werden\nda keine passende Seitenreferenz vorhanden\n"+
			 		  "ist. Möchten Sie die Seite trotzdem importieren ?";
		dlg.m_radio1 = radio;
		dlg.m_text1 = "Normal importieren (Seite ist evtl. nicht sichtbar)";
		dlg.m_text2 = "Nicht importieren";
		dlg.m_text3 = "In Ordner \"Nicht zugeordnet !\" importieren";
		dlg.DoModal();
		dontask = dlg.m_check;
		radio = dlg.m_radio1;		
	}
	if (radio == 1 ) return NULL;
	if (radio == 2) {
		if (!nicht_zugeordnet) {
			nicht_zugeordnet = new CPage(&(mydoc->mysubcatalogs));
			mydoc->GetPageId(nicht_zugeordnet);
			nicht_zugeordnet->SetType(CPage::PT_STORE);
			nicht_zugeordnet->setPageRef("-2"); // KENNZEICHEN LAGER !!!
//			nicht_zugeordnet->otype = CCatObj::CO_FIXED;
			nicht_zugeordnet->setIdNr(nicht_zugeordnet->GetIntIdNr() + 1200000000);
			nicht_zugeordnet->setDescription(NICHT_ZUGEORDNET);
			mydoc->mypages.AddTail(nicht_zugeordnet);
		}
		CPage *p = new CPage();
		p->setIdNr(Id);
		p->setPageRef(nicht_zugeordnet->GetIdNr());
		mydoc->mypages.AddTail(p);
		return p;
	} else { // = 0
		CPage *p = new CPage(&(mydoc->mysubcatalogs));
		p->setIdNr(Id);
		p->setPageRef(Pgref);
		mydoc->mypages.AddTail(p);
		return p;
	}
}

CItem* CDoImport::CreateNotAssignedItem(CString Id) 
{
	if (!nicht_zugeordnet) {
		// Nach Seite suchen
		POSITION i = mydoc->mypages.GetTailPosition();
		while (i) {
			CPage* x = mydoc->mypages.GetAt(i);
			if ((CString) x->GetDescription() == (CString) NICHT_ZUGEORDNET) {
						nicht_zugeordnet = x;
						break;
			}
			mydoc->mypages.GetPrev(i);
		}
		if (!nicht_zugeordnet) { //neu anlegen
			nicht_zugeordnet = new CPage(&(mydoc->mysubcatalogs));
			mydoc->GetPageId(nicht_zugeordnet);
			nicht_zugeordnet->SetType(CPage::PT_STORE);
			nicht_zugeordnet->setPageRef("-2"); // KENNZEICHEN LAGER !!!
	//		nicht_zugeordnet->otype = CCatObj::CO_FIXED;
			nicht_zugeordnet->setIdNr(nicht_zugeordnet->GetIntIdNr());
			nicht_zugeordnet->setDescription(NICHT_ZUGEORDNET);
			mydoc->mypages.AddTail(nicht_zugeordnet);
		}
	}
	CItem *p = new CItem(&(mydoc->mysubcatalogs));
	p->setIdNr(Id);
	p->setPageRef(nicht_zugeordnet->GetIdNr());
	mydoc->myitems.AddTail(p);
	return p;
}

// update = 0; root muß vorhanden sein
// update = 1; root kann fehlen
// return	0 =  Fehler
//			#define  IMP_ITEMS	1
//			#define	 IMP_LISTS	2
//			#define	 IMP_PAGES	4
//			#define	 IMP_SCAT	8
//			#define	 IMP_USER	16
//			#define	 IMP_ORDR	32
//			#define	 IMP_OPOS	64
//			#define	 IMP_SITEMS	128
//			#define  IMP_SCATPG 256
//			#define	 IMP_MERCH	512
//			#define	 IMP_ADR   1024


int CDoImport::TestFile(CString filename,CString trenner, IMPORT_TYPE update )
{
	if (trenner.GetLength() == 0) {
		AfxMessageBox("Kein gültiges Trennzeichen\n",MB_ICONEXCLAMATION);
		return 0;
	}
	int status = 0;
	// Format testen
	TRY
	{
		CStdioFile* f = new CStdioFile(filename.GetBuffer(1024), CFile::typeText );
		CString buf;
		CString SEP  = trenner;
		CString token;
		int linecnt = 0;
		while(f->ReadString(buf)) {
			++linecnt;
			CString slc; slc.Format("%d",linecnt);
			int pos = 0;
// Falls CR LF erhalten bleiben soll
			buf.Replace("\\r","\r");
			buf.Replace("\\n","\n");
			token =CUtil::GetToken(buf, SEP, pos);
			if (token == "page") {
				status |= IMP_PAGES; 
				int cnt = 0;
				while (pos >0) {
					token = CUtil::GetToken(buf, SEP, pos);
					++ cnt;
					if ((cnt == 1) && (!token.GetLength())) {
						AfxMessageBox("page-Zeile (Zeile "+ slc +" in " + filename + "): das Attribut Seiten-Id muß einen Wert haben.",MB_ICONEXCLAMATION);
						f->Close();
						return 0; delete f;
					}
					if ((cnt == 2) && (!token.GetLength()) && (update==IMPORT_DEL)) {
						AfxMessageBox("page-Zeile (Zeile "+ slc +" in " + filename + "): das Attribut Seiten-Referenz muß einen Wert haben.",MB_ICONEXCLAMATION);
						f->Close(); delete f;
						return 0;
					}
					if ((cnt == 2) && (atoi(token)==-1)) {
						m_rootflag = true;  // import mit Root
					}
				}
				if (cnt < 2) {
						AfxMessageBox("page-Zeile (Zeile "+ slc +" in " + filename + "): das Attribut Seiten-Referenz muß einen Wert haben.",MB_ICONEXCLAMATION);
					f->Close();
					return 0; delete f;
				}
			} else if (token =="item") {
				status |= IMP_ITEMS; 
				int cnt = 0;
				while (pos >0) {
					token=CUtil::GetToken(buf, SEP, pos);
					++ cnt;
					if ((cnt == 2) && (!token.GetLength())) {
						AfxMessageBox("item-Zeile  (Zeile "+ slc +" in " + filename + "): das Attribut Artikel-Id muß einen Wert haben.",MB_ICONEXCLAMATION);
						f->Close();
						return 0; delete f;
					}
//					if ((cnt == 1) && (!token.GetLength()) && (!update)) {
//						AfxMessageBox("item-Zeile  (Zeile "+ slc +" in " + filename + "): das Attribut Seiten-Referenz muß einen Wert haben.",MB_ICONEXCLAMATION);
//						f->Close(); delete f;
//						return 0;
//					}
				}
				if (cnt < 2) {
					AfxMessageBox("item-Zeile hat zu wenig Attribute\n",MB_ICONEXCLAMATION);
					f->Close(); delete f;
					return 0;
				}
			} else if (token =="sitm") {
				status |= IMP_SITEMS; 
				int cnt = 0;
				while (pos >0) {
					CUtil::GetToken(buf, SEP, pos);
					++ cnt;
					if ((cnt == 2) && (!token.GetLength())) {
						AfxMessageBox("sitm-Zeile (Zeile "+ slc +" in " + filename + "): das Attribut Artikel-Id muß einen Wert haben.",MB_ICONEXCLAMATION);
						f->Close();
						return 0; delete f;
					}
					if ((cnt == 13) && (!token.GetLength()) && (update==IMPORT_DEL)) {
						AfxMessageBox("sitm-Zeile (Zeile "+ slc +" in " + filename + "): das Attribut Hauptariklel muß einen Wert haben.",MB_ICONEXCLAMATION);
						f->Close(); delete f;
						return 0;
					}
				}
				if (cnt < 13) {
					AfxMessageBox("sitm-Zeile (Zeile "+ slc +" in " + filename + "): hat zu wenige Attribute\n",MB_ICONEXCLAMATION);
					f->Close(); delete f;
					return 0;
				}
			} else if (token =="list") {
				int cnt = 0;
				status |= IMP_LISTS; 
				while (pos >0) {
					CUtil::GetToken(buf, SEP, pos);
					++ cnt;
					if ((cnt == 1) && (!token.GetLength())) {
						AfxMessageBox("list-Zeile (Zeile "+ slc +" in " + filename + "): das Attribut Listen-Id muß einen Wert haben.",MB_ICONEXCLAMATION);
						f->Close();
						return 0; delete f;
					}
					if ((cnt == 2) && (!token.GetLength())) {
						AfxMessageBox("list-Zeile (Zeile "+ slc +" in " + filename + "): das Attribut Listen-Inhalt muß einen Wert haben.",MB_ICONEXCLAMATION);
						f->Close();
						return 0; delete f;
					}
				}
				if (cnt!=2) {
					AfxMessageBox("list-Zeile (Zeile "+ slc +" in " + filename + "): hat falsche Attributanzahl\n",MB_ICONEXCLAMATION);
					f->Close(); delete f;
					return 0;
				}
			} else if (token =="user") {
				int cnt = 0;
				status |= IMP_USER; 
				while (pos >0) {
					CUtil::GetToken(buf, SEP, pos);
					++ cnt;
					if ((cnt == 1) && (!token.GetLength())) {
						AfxMessageBox("user-Zeile (Zeile "+ slc +" in " + filename + "): das Attribut User-Id muß einen Wert haben.",MB_ICONEXCLAMATION);
						f->Close();
						return 0; delete f;
					}
				}
				if (cnt<=8) {
					AfxMessageBox("user-Zeile (Zeile "+ slc +" in " + filename + "): hat zu wenig Attribute\n",MB_ICONEXCLAMATION);
					f->Close(); delete f;
					return 0;
				}
			} else if (token =="kip") {
				int cnt = 0;
				status |= IMP_KIP; 
				while (pos >0) {
					CUtil::GetToken(buf, SEP, pos);
					++ cnt;
					if ((cnt == 1) && (!token.GetLength())) {
						AfxMessageBox("kip-Zeile (Zeile "+ slc +" in " + filename + "): das Attribut Artikelnr muß einen Wert haben.",MB_ICONEXCLAMATION);
						f->Close();
						return 0; delete f;
					}
					if ((cnt == 2) && (!token.GetLength())) {
						AfxMessageBox("kip-Zeile (Zeile "+ slc +" in " + filename + "): das Attribut Kundennr muß einen Wert haben.",MB_ICONEXCLAMATION);
						f->Close();
						return 0; delete f;
					}
				}
				if (cnt < 16) {
					AfxMessageBox("kip-Zeile (Zeile "+ slc +" in " + filename + "): hat zu wenig Attribute\n",MB_ICONEXCLAMATION);
					f->Close(); delete f;
					return 0;
				}
		} else if (token =="scat") {
			int cnt = 0;
			status |= IMP_SCAT; 
			while (pos >0) {
				CUtil::GetToken(buf, SEP, pos);
				++ cnt;
			}
			if (cnt < 2) {
				AfxMessageBox("scat-Zeile hat zu wenig Attribute\n",MB_ICONEXCLAMATION);
				f->Close(); delete f;
				return 0;
			}
		} else if (token =="scatpg") {
			int cnt = 0;
			status |= IMP_SCATPG; 
			while (pos >0) {
				CUtil::GetToken(buf, SEP, pos);
				++ cnt;
			}
			if (cnt < 2) {
				AfxMessageBox("scatpg-Zeile hat zu wenig Attribute\n",MB_ICONEXCLAMATION);
				f->Close(); delete f;
				return 0;
			}
		} else if (token =="ordr") { // Bestellung 
				int cnt = 0;
				status |= IMP_ORDR; 
				while (pos >0) {
					CUtil::GetToken(buf, SEP, pos);
					++ cnt;
				}
				if (cnt < 2) {
					AfxMessageBox("ordr-Zeile hat zu wenig Attribute\n",MB_ICONEXCLAMATION);
					f->Close(); delete f;
					return 0;
				}
		// Bestellposition 
		} else if (token =="opos") {
				int cnt = 0;
				status |= IMP_OPOS; 
				while (pos >0) {
					CUtil::GetToken(buf, SEP, pos);
					++ cnt;
				}
				if (cnt < 2) {
					AfxMessageBox("opos-Zeile hat zu wenig Attribute\n",MB_ICONEXCLAMATION);
					f->Close(); delete f;
					return 0;
				}
		// Händler
		} else if (token == "merch") {
				int cnt = 0;
				status |= IMP_MERCH; 
				while (pos >0) {
					CUtil::GetToken(buf, SEP, pos);
					++ cnt;
				}
				if (cnt < 2) {
					AfxMessageBox("merch-Zeile hat zu wenig Attribute\n",MB_ICONEXCLAMATION);
					f->Close(); delete f;
					return 0;
				}
		} else if (token == "adr") {
				int cnt = 0;
				status |= IMP_ADR; 
				while (pos >0) {
					CUtil::GetToken(buf, SEP, pos);
					++ cnt;
				}
				if (cnt < 2) {
					AfxMessageBox("adr-Zeile hat zu wenig Attribute\n",MB_ICONEXCLAMATION);
					f->Close(); delete f;
					return 0;
				}
		// Leerzeile und Kommentar
		} else if ((token.GetLength() == 0) || (token[0]=='#')){ 
			;
		} else {
				AfxMessageBox(" (Zeile "+ slc +" in " + filename + ") beginnt mit ungültigem Kennzeichen\n oder falsches Feldtrennzeichen ist gewählt\nüberprüfen Sie die Datei " + filename + " in der angegebenen Zeile.",MB_ICONEXCLAMATION);
				f->Close(); delete f;
				return 0;
			}
		}
		f->Close(); delete f;
	}
	CATCH( CFileException, e )
	{
		CString err;
		err.Format("Fehler: %d",e->m_cause);
		mydoc->m_shop.myMsgBox(filename + ": Konnte Datei nicht lesen\n" + err,
		MB_ICONEXCLAMATION);
		return 0;
	}

	END_CATCH
	if (!m_rootflag && (update==IMPORT_DEL) && (status & IMP_PAGES)) {
		if (m_addroot) {
			m_rootline = "page!_!0!_!-1!_!Startseite!_!!_!!_!Startseite!_!!_!\n";
		} else {		
		mydoc->m_shop.myMsgBox("Die Importdatei enthält keine Eingangsseite !\n" +
			          (CString) "Diese Seite ist jedoch beim vollständigen Import mit Löschen\n" +
			          (CString) "notwendig, da alle Seiten gelöscht werden\n" +
					  (CString) "Das Kennzeichen  der Eingangsseite ist die\n" +
					  (CString) "Seitennummer 0 und die Seitenreferenz -1.\n" +
					  (CString) "Fügen Sie eine solche Steite am Anfang ihrer Importdaten ein\n" + 
					  (CString) "oder aktivieren Sie die Importoption für das automatsiche Anlegen.\n"
					  ,MB_ICONEXCLAMATION);
		return 0;
		}
	}
	return status;

}

#include "autogenimage.h"

// Aktiviert die Bildverarbeitung für ein Feld eines Artikel bei den folgenden Voraussetzungen:
// 1. Bildverarbeitung für das Feld (strField) aktiviert
// 2. Es wurde kein neues Bild importiert (strNewImage)
// 3. Es war kein gültiges Bild eingestellt, oder das Bild wurde schon autom. erzeugt.
void CDoImport::setAutoGenImageFlag(CItem* pItem, CString strField, CString strNewImage, CCatAttribData* ad) {
	CFileObj* obj = pItem->getFileObjByName(strField);
	if (obj) {
		if (strNewImage.GetLength() > 1) { // Es wurde ein Bild angegeben
			// also Bildverarbeitung deaktivieren
			obj->setAutoGenImg(FALSE);
		} else {
			// Noch mal prüfen, ob ein gültiges Bild eingetragen ist
			// Falls nicht: Bildverarbeitung aktivieren sofern möglich
			if (obj->GetFilename().GetLength() <= 1) { // Kein Gültiges Bild
				CAutoGenImage* pAutoGen = CAutoGenImageUtil::getAutoGenImageByName(strField);
				if (pAutoGen) {
					if (pAutoGen->getSrc() != "") {
						// Bildverarbeitung für dieses Feld möglich
						obj->setAutoGenImg(TRUE);
					}
				}
			} else {
				// Es ist etwas eingetragen.
				// Falls schon per BV erzeugt ist auch das Flag schon gesetzt
				// Falls nicht braucht das Flag auch nicht mehr geändert werden
			}
		}

		// CCatAttribData abgleichen, da ausnahmsweise das CFileObj die korrekten Daten beinhaltet
		// und nachher CCatAttribData::Setup aufgerufen wird.
		if (ad) {
			ad->autogenimg = obj->getAutoGenImg();
			ad->autogenimg_srcfile = obj->getAutoGenImgSrcFile();
			ad->autogenimg_srcmd5 = obj->getAutoGenImgSrcMD5();
		}
	}
}

BOOL CDoImport::SaveItem(BOOL update, CString buf, int pos, CItem* i,
						 BOOL  loeschen, CString trenner, BOOL bNoAutoGenImages) {
			  
	CString Str;
	i->notimported = FALSE; // Artikel wird importiert

	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength()))  i->setDescription(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) {
		i->setPrice(CUtil::FormatMoney(Str,mydoc));
	}
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->setPicture(Str);
	if (!bNoAutoGenImages) setAutoGenImageFlag(i, DN_BILD, Str);

	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->SetZText(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength()))
	{
		i->SetTemplate(Str);
	}
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->SetDetailPicture(Str);
	if (!bNoAutoGenImages) setAutoGenImageFlag(i, DN_DETAILBILD, Str);

	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->SetDetailText(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->SetListbox1(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->SetListbox2(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) {
		int k = atoi(Str);
		i->SetSteuersatz(k);
	}
	Str = CUtil::GetToken(buf, SEP, pos); //Hauptartikel (wird bei nur bei Sitem benötigt)
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->SetErgaenz1(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->SetErgaenz2(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->SetErgaenz3(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->SetErgaenz4(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->setStafm1(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) {
		i->setStafp1(CUtil::FormatMoney(Str,mydoc));
	}
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->setStafm2(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) {
		i->setStafp2(CUtil::FormatMoney(Str,mydoc));
	}
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->setStafm3(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) {
		i->setStafp3(CUtil::FormatMoney(Str,mydoc));
	}
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) i->setStafm4(Str);
	Str = CUtil::GetToken(buf, SEP, pos);
	if ((!update) || (Str.GetLength())) {
		i->setStafp4(CUtil::FormatMoney(Str,mydoc));
	}

	// Benutzerdefinierte Spalten
	// Der Hauptktalog besteht schon, Verknüpfung mit np ist vorhanden
	POSITION delpos = NULL;

	POSITION n = CItem::extra_attrib_name.GetHeadPosition();
	while (n) {
		CCatAttribName *an = CItem::extra_attrib_name.GetAt(n);
		if (an->datatype < CCatAttribName::BDD_MAX) {
			POSITION p = i->extra_attrib_data.GetHeadPosition();
			while (p) {
				CCatAttribData *ad = i->extra_attrib_data.GetAt(p);
				if (ad->np == an) {
					ad->name= an->name; 
					Str = CUtil::GetToken(buf, SEP, pos);
					// Bei benutzredef LOESCHKZ Artikel loeschen
					if (loeschen && (an->name == DNBDD_LOESCHKZ) && (Str.GetLength() > 0)) {
						delpos = mydoc->myitems.Find(i);
						break;
					}
					if ((!update) || (Str.GetLength())) ad->SetValue(Str,i);
					
					if (!bNoAutoGenImages) {
						if (an->datatype == CCatAttribName::BDD_FILEIMG) {
							// Benutzerdef. Feld vom Typ Bild.
							// Bildverarbeitung abgleichen
							setAutoGenImageFlag(i, an->name, Str, ad);	
						}
					}

// AfxMessageBox("Data:" + ad->name + "np:" + ad->np->name + " Name:" + an->name);
					break;
				}
				i->extra_attrib_data.GetNext(p); 
			}
		}
		CItem::extra_attrib_name.GetNext(n);
	}
	if (delpos) { // Item soll gelöscht werden
		CString Id = i->GetIdNr();

		//Vernüpfungen finden und löschen
		POSITION sp = mydoc->myitems.GetHeadPosition();
		while (sp) 
		{
			CItem *it = mydoc->myitems.GetAt(sp);
			if ((Id == (CString) it->GetIdNr()) && (it->GetLink())) {
				mydoc->myitems.RemoveAt(sp);
				delete it;
				// wieder von vorne anfangen
				sp = mydoc->myitems.GetHeadPosition();
			} else {
				mydoc->myitems.GetNext(sp);
			}
		}
		//CItem löschen des Ziel-Items
		mydoc->myitems.RemoveAt(delpos);
		delete i;
		return FALSE;
	}
	return TRUE;
}




int CDoImport::Import(CString filename, CString trenner,IMPORT_TYPE mode, BOOL loeschen, int select_deletable_parts)
{
	int import;
	int pg = 0, it= 0, ls = 0, va = 0, usr = 0, subit = 0, subitv = 0, subpg = 0, merch = 0, address = 0 , kip=0;
	int pg_c = 0, it_c= 0, ls_c = 0, va_c = 0, usr_c = 0, subit_c = 0, subitv_c = 0, subpg_c = 0, merch_c = 0, address_c = 0, kip_c=0;
	int ord = 0, ord_c = 0, opos = 0, opos_c = 0, ord_d = 0, opos_d = 0;
	int pg_d = 0, it_d= 0, ls_d = 0, va_d = 0, usr_d = 0, subit_d = 0, subitv_d = 0, merch_d = 0, address_d = 0, kip_d=0;
	int itemnotfound = 0;
	CTime starttime = CTime::GetCurrentTime() - CTimeSpan(1); 


	BOOL bNoAutoGenImages = TRUE;
	{
		// Ist für irgendein Feld die Bildverarbeitung aktiv?
		POSITION pos = pISTOOLDOC->myautogenimages.GetHeadPosition();
		while (pos) {
			CAutoGenImage* pAutoGen = pISTOOLDOC->myautogenimages.GetAt(pos);
			if (pAutoGen->getSrc() != "") {
				// Mindestens ein Feld wird durch die Bildverarbeitung generiert.
				// Flag löschen und fortfahren.
				bNoAutoGenImages = FALSE;
				break;
			}
			pISTOOLDOC->myautogenimages.GetNext(pos);
		}
	}

	CMultiMap *pusermap =  NULL;
	CMultiMap *ploginmap =  NULL;

	TRY
	{
		CWaitCursor wc;
		CStdioFile* f = new CStdioFile(filename.GetBuffer(1024), CFile::typeText );
		CString buf;
		CString SEP  = trenner;
		CString token;
		int linecnt = 0;
		
		//Speichert die letzte Position eines Artikels pro Seite
		//damit neue Artikel an die richtige Stelle eingefügt werden
		CMap<int , int, POSITION, POSITION> LaItPOS;
		LaItPOS.InitHashTable(16693);  
		POSITION lastitempos =  NULL; //Position des letzten ITEM

		POSITION lastsitempos =  NULL; //Position des letzten SITEM
		CSubItem *lastsitem =  NULL;    //Adr des letzten SITM
		



		if (f->GetLength() == 0) { // Datei leer
			f->Close(); 
			delete f;
			AfxMessageBox(filename + ": Datei ist leer\n",MB_ICONEXCLAMATION);
			return 0;
		}

		if (mode == IMPORT_ADJUST) { // nicht imortierte Varianten löschen 
			// Alle Objekte kennzeichnen als notimported
			POSITION i;
			// Seiten
			i = mydoc->mypages.GetHeadPosition();
			while (i) {
				CPage* pg = mydoc->mypages.GetAt(i);
				pg->notimported = TRUE;
				mydoc->mypages.GetNext(i);
			}
			// Artikel
			i = mydoc->myitems.GetHeadPosition();
			while (i) {
				CItem* it = mydoc->myitems.GetAt(i);
				BOOL bFixed = it->isFixed();
				if (it->GetParent()) {
					// Artikel auf Infoseiten mit gesetztem Lösch-Flag dürfen gelöscht werden,
					// andere aber nicht!
					if (it->GetParent()->getForcedCOType() == CCatObj::CO_FIXEDPAGE_NORMALITEMS)
						bFixed = FALSE;
				}
				if (!bFixed) {
					it->notimported = TRUE; // Standard, Artikel muss importiert werden, damit er nicht gelöscht wird.
				} else {
					it->notimported = FALSE; // Sonderbehandlung Infoseiten-Artikel: "vorgaukeln", dass der Artikel importiert wurde, damit er nicht gelöscht wird.
				}
				mydoc->myitems.GetNext(i);
			}
			// Listen
			i = mydoc->myalists.GetHeadPosition();
			while (i) {
				CAList* l = mydoc->myalists.GetAt(i);
				l->notimported = TRUE;
				mydoc->myalists.GetNext(i);
			}
			// Varianten
			i = mydoc->mysubitems.GetHeadPosition();
			while (i) {
				CSubItem* si = mydoc->mysubitems.GetAt(i);
				si->notimported = TRUE;
				mydoc->mysubitems.GetNext(i);
			}
			// Kunden
			i = mydoc->myuserlist.GetHeadPosition();
			while (i) {
				CUserData* ud = mydoc->myuserlist.GetAt(i);
				ud->notimported = TRUE;
				mydoc->myuserlist.GetNext(i);
			}
		}
		while(true) {
			if (m_addroot && !m_rootflag) { // Zeile für root Seite einfügen
				buf = m_rootline;
				m_rootflag = true;
			} else { 
				if(!f->ReadString(buf)) break;
			}
			buf = CUtil::FromHTML(buf);
			++linecnt;
			CString slc; slc.Format("%d",linecnt);
			int pos = 0;
			token =CUtil::GetToken(buf, SEP, pos);
			if (token == "page") {
				CString Id,Pgref;
				CPage *p,*x;
				Id = CUtil::GetToken(buf, SEP, pos);
				Id.Format("%d",atoi(Id)); //Nachkommastelle entfernen
				Pgref = CUtil::GetToken(buf, SEP, pos);
				Pgref.Format("%d",atoi(Pgref)); //Nachkommastelle entfernen

				BOOL reffound = FALSE;
				BOOL pagefound = FALSE;

				POSITION i = mydoc->mypages.GetHeadPosition();
				while (i) {
					x = mydoc->mypages.GetAt(i);
					if (atoi(Id) == atoi(x->GetIdNr()))  {
						pagefound = TRUE;
						p = x;
					}
					if ((atoi(Pgref) == atoi(x->GetIdNr())) && (!Pgref.IsEmpty()) ) reffound = TRUE;
					mydoc->mypages.GetNext(i);
				}
				if ((mode == IMPORT_UPDATE) || (mode == IMPORT_ADJUST))  {
					if (!pagefound) { 
						if (!reffound && (atoi(Pgref) >= 0)) { // Eingangsseite, Lager
							if (!(p = CreateNotAssignedPage(Id,Pgref))) continue;
						} else {
							p = new CPage(&(mydoc->mysubcatalogs));
							p->setIdNr(Id);
							p->setPageRef(Pgref);
							mydoc->mypages.AddTail(p);
						}
					} // Seite schon vorhanden
				}
				else { //new
					if (!pagefound) {//Infoseiten werden nicht gelöscht
						if (!reffound && (atoi(Pgref) >= 0)) { // Eingangsseite, Lager
							if (!(p = CreateNotAssignedPage(Id,Pgref))) continue;
						} else {
							p = new CPage(&(mydoc->mysubcatalogs));
							p->setIdNr(Id);
							p->setPageRef(Pgref);
							mydoc->mypages.AddTail(p);
						}
					}
				}
				{
					CString Str;
					p->notimported =  FALSE;
					BOOL update = (mode == IMPORT_UPDATE) || (mode == IMPORT_ADJUST); 
					Str = CUtil::GetToken(buf, SEP, pos);
					if ((!update) || (Str.GetLength()))  p->setDescription(Str);
					Str = CUtil::GetToken(buf, SEP, pos);
					if ((!update) || (Str.GetLength()))  p->setTemplate(Str);
					Str = CUtil::GetToken(buf, SEP, pos);
					if ((!update) || (Str.GetLength()))  p->setPicture(Str);
					Str = CUtil::GetToken(buf, SEP, pos);
					if ((!update) || (Str.GetLength()))  p->SetTitel(Str);
					Str = CUtil::GetToken(buf, SEP, pos);
					if ((!update) || (Str.GetLength()))  p->SetIcon(Str);

					// Benutzerdef. Felder
					POSITION n = CPage::extra_attrib_name.GetHeadPosition();
					while (n) {
						CCatAttribName *an = CPage::extra_attrib_name.GetAt(n);
						if (an->datatype < CCatAttribName::BDD_MAX) {
							POSITION lpos = p->extra_attrib_data.GetHeadPosition();
							while (lpos) {
								CCatAttribData *ad = p->extra_attrib_data.GetAt(lpos);
								if (ad->np == an) {
									ad->name= an->name; 
									Str = CUtil::GetToken(buf, SEP, pos);
									if ((!update) || (Str.GetLength())) ad->SetValue(Str,p);

				// AfxMessageBox("Data:" + ad->name + "np:" + ad->np->name + " Name:" + an->name);
									break;
								}
								p->extra_attrib_data.GetNext(lpos); 
							}
						}
						CPage::extra_attrib_name.GetNext(n);
					}
				}
				if ((atoi(p->GetPageRef()) == -1) && (mode != IMPORT_UPDATE)) {
					switch (atoi(Id)) {
						case CPage::DPT_LOGINOK: 
							p->SetType(CPage::PT_CUSTOMPAGE); break;	// Login OK
						case CPage::DPT_LOGINERR: 
							p->SetType(CPage::PT_CUSTOMPAGE); break;	// Login Err
						case CPage::DPT_LOGINEING: 
							p->SetType(CPage::PT_LOGINEING); break;		// Login Eingang
						case CPage::DPT_AGB: 
							p->SetType(CPage::PT_CUSTOMPAGE); break;	// Bestellhinweise
						case CPage::DPT_BESTELLLISTE: 
							p->SetType(CPage::PT_CUSTOMPAGE); break;	// Bestellliste
						case CPage::DPT_CART: 
							p->SetType(CPage::PT_CART); break;			// Warenorb
						case CPage::DPT_SEARCH: 
							p->SetType(CPage::PT_SEARCH); break;		// Suche
						case CPage::DPT_MESSAGE: 
							p->SetType(CPage::PT_MESSAGE); break;		// Meldungen
						default: p->SetType(CPage::PT_ROOT);				// Sonst: ROOT
						
					} 
					//p->SetType(CPage::PT_ROOT);
					import = 1;  // import mit Root
				}
				if ((atoi(p->GetPageRef()) == -2) && (mode != IMPORT_UPDATE)) {
					if (atoi(p->GetIdNr()) >= START_INFO_PAGE) {
						// wegen Profi Import
						p->SetType(CPage::PT_INFO);
						p->setPageRef("-1");
					} else						
						p->SetType(CPage::PT_STORE);
				}
				if (p->isModified(starttime)) ++pg_c;
				++pg;
			} else if (token =="item") {
				CString Id, PageRef;
				PageRef = CUtil::GetToken(buf, SEP, pos);
				if (PageRef.GetLength()) {
					PageRef.Format("%d",atoi(PageRef)); //Nachkommastelle entfernen
				}
				Id = CUtil::GetToken(buf, SEP, pos);
				Id = CUtil::MakeValidItemId(Id); //ungültige Artikelnummer korrigieren

				CItem *i; 
				CPage *p;

				BOOL reffound = FALSE;
				BOOL itemfound = FALSE;


				if (atoi(PageRef) || (PageRef == (CString)"0")) { //Seitenreferenz vorhanden
					// Suche nach der Seite um zu testen ob die Seite existiert 
					POSITION pp = mydoc->mypages.GetHeadPosition();
					while (pp) {
						p = mydoc->mypages.GetAt(pp);
						if ((atoi(PageRef) == atoi(p->GetIdNr())) && (!PageRef.IsEmpty()) )
							reffound = TRUE;
						mydoc->mypages.GetNext(pp);
					}
				}

				if (i = (CItem*) CIstoolDoc::itemmap.Find(Id)) { 
						itemfound = TRUE;
				}
				CItem* firstitem = i;  // Ersten Artikel merken 

				if ((mode == IMPORT_UPDATE) || (mode == IMPORT_ADJUST)) {
					if (!itemfound) { 
						if (!reffound) {
							if (!(i = CreateNotAssignedItem(Id))) continue;
						} else {
							i = new CItem(&(mydoc->mysubcatalogs));
							i->setIdNr(Id);
							i->setPageRef(PageRef);

							//letzte Position in dieser Seite finden
							if (LaItPOS.Lookup(atoi(PageRef),lastitempos))
							//if (lastitempos)
								lastitempos = mydoc->myitems.InsertAfter(lastitempos,i);
							else
								lastitempos = mydoc->myitems.AddHead(i);
							// CMap<int , int, POSITION, POSITION> LaItPOS;
							LaItPOS.SetAt(atoi(PageRef),lastitempos);
							CPage* pg;
							if (pg = (CPage*) mydoc->ppagemap->Find(PageRef)) {
								//Alle Arikel der Seite müssen repliziert werden, wenn die Reihenfolge erhalten bleiben soll
								pg->is_dirty_by_import = m_orderbyimport; 
							}
						}

						// Korrektur, falls CItem gelöscht wird.
						// In diesem Fall muss die letzte gespeicherte Position in LaItPOS
						// ebenfalls angepasst werden, da sonst ein Fehler beim Einsortieren
						// des nächsten Artikels auf dieser Seite auftreten wird.
						if (loeschen) {
							POSITION test = NULL;
							if (LaItPOS.Lookup(atoi(PageRef),test)) {
								mydoc->myitems.GetPrev(test);
								LaItPOS.SetAt(atoi(PageRef),test);
							}
						}
						
						if (SaveItem(TRUE,buf,pos,i,loeschen,trenner, bNoAutoGenImages))
							if (i->isModified(starttime)) ++it_c;
						++it;
					}
					else {	// else mindestens ein Artikel vorhanden
						if (!reffound) { // keine Seitennummer					
							int start = 0;
							// alle Artikel und Verknüpfungen updaten
							while( i = (CItem*) CIstoolDoc::itemmap.Find(Id,start) ) {
								if (SaveItem(TRUE,buf,pos,i,loeschen,trenner,bNoAutoGenImages))
									if (i->isModified(starttime)) ++it_c;
								++it;
							}
						} else { // Seitennummer berücksichtigen
							int start = 0;
							BOOL itemexists = FALSE;
							// ist Artikel auf gleicher Seite schon vorhanden ?
							while( i = (CItem*) CIstoolDoc::itemmap.Find(Id,start) ) {
								if (i->GetPageRef() == PageRef) { 
									itemexists = TRUE;
									if (SaveItem(TRUE,buf,pos,i,loeschen,trenner, bNoAutoGenImages))
										if (i->isModified(starttime)) ++it_c;
									++it;
									if (m_orderbyimport) {
										lastitempos = mydoc->myitems.Find(i);
										LaItPOS.SetAt(atoi(PageRef),lastitempos);
									}
								}
							}

							// TODO : Anlegen von verknüpfungen als Option
							if (!itemexists) { // Artikel auf Seite als Verknüpfung neu anlegen
								i = new CItem(&(mydoc->mysubcatalogs));
								i->notimported = FALSE;
								BOOL isnotdeleted = FALSE;
								if (!m_verknpfauto) {
									isnotdeleted = SaveItem(TRUE,buf,pos,i,loeschen,trenner, bNoAutoGenImages);
								} else {
									i->setIdNr(Id);

									if (m_orderbyimport) {

										//letzte Position in dieser Seite finden
										LaItPOS.Lookup(atoi(PageRef),lastitempos);
										if (lastitempos)
											lastitempos = mydoc->myitems.InsertAfter(lastitempos,i);
										else
											lastitempos = mydoc->myitems.AddHead(i);
									} else {
				      					mydoc->myitems.AddTail(i);
									}
									if (m_orderbyimport) {
										LaItPOS.SetAt(atoi(PageRef),lastitempos);
									}
									i->setPageRef(PageRef);
									i->linkobj = firstitem;
									i->setLink(true);
								}
								if (isnotdeleted)
									if (i->isModified(starttime)) ++it_c;
								++it;
							}
						}
					}
				}
				else { // Modus Neu anlegen
						if (!reffound) {
							if (!(i = CreateNotAssignedItem(Id))) continue;
						} else {
							i = new CItem(&(mydoc->mysubcatalogs));
							i->setIdNr(Id);
		      				mydoc->myitems.AddTail(i);
							i->setPageRef(PageRef);
						}
						BOOL isnotdeleted = FALSE;
						if (m_verknpfauto) { // Verknüpfungen anlegen
							if (!firstitem) {
								isnotdeleted = SaveItem(FALSE,buf,pos,i,loeschen,trenner,bNoAutoGenImages);
							} else { // Als Verknüpfung
								i->linkobj = firstitem;
								i->setLink(true);
							}
						} else { 
							isnotdeleted = SaveItem(FALSE,buf,pos,i,loeschen,trenner,bNoAutoGenImages);
						}

						if (isnotdeleted) 
							if (i->isModified(starttime)) ++it_c;
						++it;
				}
			    // falls keine Update immer ändern
				// falls Update nur ändern, falls der Str nicht leer ist
			} else if (token =="sitm") {
				CString Id, PageRef;
				PageRef = CUtil::GetToken(buf, SEP, pos); // wird hier nicht benötigt
				Id = CUtil::GetToken(buf, SEP, pos);
				Id = CUtil::MakeValidItemId(Id); //ungültige Artikelnummer korrigieren
				CSubItem *si;


				if ((mode == IMPORT_UPDATE) || (mode == IMPORT_ADJUST)){
					POSITION k = mydoc->mysubitems.GetHeadPosition();
					while (k) {
						si = mydoc->mysubitems.GetAt(k);
						if (si == lastsitem) lastsitempos = k;
						if (Id == si->GetIdNr())
							break;
						mydoc->mysubitems.GetNext(k);
					}
					if (!k) { //nicht gefunden
						si = new CSubItem(&(mydoc->mysubcatalogs));
						si->setIdNr(Id);
						if (lastsitempos)
							mydoc->mysubitems.InsertAfter(lastsitempos,si);
						else
							mydoc->mysubitems.AddHead(si);
					}

				}
				else {  
					si = new CSubItem(&(mydoc->mysubcatalogs));
					si->setIdNr(Id);
	      		    mydoc->mysubitems.AddTail(si);
				}
				// falls keine Update immer ändern
				// falls Update nur ändern, falls der Str nicht leer ist
				POSITION delpos;
				{
					BOOL update = (mode == IMPORT_UPDATE) || (mode == IMPORT_ADJUST); 
					CString Str;
					si->notimported =  FALSE;
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) si->setDescription(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) {
						si->SetPrice(CUtil::FormatMoney(Str,mydoc));
					}
					Str = CUtil::GetToken(buf, SEP, pos); //setPicture(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
//					if ((!update) || (Str.GetLength()))  si->SetZText(Str);
					Str = CUtil::GetToken(buf, SEP, pos); //SetTemplate(Str);
					Str = CUtil::GetToken(buf, SEP, pos); //SetDetailPicture(Str);
					Str = CUtil::GetToken(buf, SEP, pos); //SetDetailText(Str);
					Str = CUtil::GetToken(buf, SEP, pos); //SetListbox1(Str);
					Str = CUtil::GetToken(buf, SEP, pos); //SetListbox2(Str);
					Str = CUtil::GetToken(buf, SEP, pos); //SetSteuersatz(k);
					Str = CUtil::GetToken(buf, SEP, pos); // Hauptartikel
					Str = CUtil::MakeValidItemId(Str);	  //ungültige Artikelnummer korrigieren
					if ((!update) || (Str.GetLength())) si->SetItemRef(Str);


					Str = CUtil::GetToken(buf, SEP, pos); // Ergaenz1 
					Str = CUtil::GetToken(buf, SEP, pos); // Ergaenz2
					Str = CUtil::GetToken(buf, SEP, pos); // Ergaenz3
					Str = CUtil::GetToken(buf, SEP, pos); // Ergaenz4
					Str = CUtil::GetToken(buf, SEP, pos); // Stafm1
					Str = CUtil::GetToken(buf, SEP, pos);  // Stafp1
					Str = CUtil::GetToken(buf, SEP, pos);  // Stafm2
					Str = CUtil::GetToken(buf, SEP, pos); //Stafp2 
					Str = CUtil::GetToken(buf, SEP, pos); // Stafm3
					Str = CUtil::GetToken(buf, SEP, pos); // Stafp3
					Str = CUtil::GetToken(buf, SEP, pos); // Stafm4
					Str = CUtil::GetToken(buf, SEP, pos); // Stafp4

					// Benutzerdefinierte Spalten
					// Der Hauptktalog besteht schon, Verknüpfung mit np ist vorhanden
					delpos = NULL;
					
					POSITION n = CItem::extra_attrib_name.GetHeadPosition();
					while (n) {
						CCatAttribName *an = CItem::extra_attrib_name.GetAt(n);
						if (an->datatype < CCatAttribName::BDD_MAX) {
							if (an->use_in_subitems) {
								POSITION p = si->extra_attrib_data.GetHeadPosition();
								while (p) {
									CCatAttribData *ad = si->extra_attrib_data.GetAt(p);
									if (ad->np == an) {
										ad->name= an->name; 
										Str = CUtil::GetToken(buf, SEP, pos);

										if (loeschen && (an->name == DNBDD_LOESCHKZ) && (Str.GetLength() > 0)) {
											delpos = mydoc->mysubitems.Find(si);
											break;
										}
										if ((!update) || (Str.GetLength())) ad->SetValue(Str,si);
//										AfxMessageBox("Data:" + ad->name + "np:" + ad->np->name + " Value:" + Str );
										break;
									}
									si->extra_attrib_data.GetNext(p); 
								}
							}	
							else { // für nur im Hauptartikel Feld überlesen
									Str = CUtil::GetToken(buf, SEP, pos);
							}
						}
						CItem::extra_attrib_name.GetNext(n);
					}
					if (delpos) {
				
						POSITION x = mydoc->mysubitems.Find(si);

						if (si->GetPrev()) 
							(si->GetPrev())->SetNext(si->GetNext());
						if (si->GetNext())
							(si->GetNext())->SetPrev(si->GetPrev());

						if(!si->GetPrev()) {
							//gibt es noch einen Artikel					
							int start = 0;
							// alle Artikel updaten
							CItem *i;
							while( i = (CItem*) CIstoolDoc::itemmap.Find(Id,start) ) {
								if(!i->GetLink()) 
									i->SetSubItem(si->GetNext());
							}
						}
						mydoc->mysubitems.RemoveAt(delpos);
						delete si;
						++va_d;
					} else 
						lastsitem = si;
					}
				if (!delpos) // nur wenn nicht gelöscht
					if (si->isModified(starttime)) ++va_c;
				++va;
			} else if (token =="merch") {
				CString Id;
				//Id = CUtil::GetToken(buf, SEP, pos);
				CHaendlerData *hd = NULL;
				BOOL update = (mode == IMPORT_UPDATE);

				/*if (mode == IMPORT_UPDATE) {
					if (!pmerchmap) {
						// beim ersten Mal Map anlegen und füllen	
						pmerchmap = new CMultiMap;
						POSITION k = mydoc->myhaendlerlist.GetHeadPosition();
						while (k) {
							hd = mydoc->myhaendlerlist.GetAt(k);
							pmerchmap->Insert(hd->Gethid(),hd);
							mydoc->myhaendlerlist.GetNext(k);
						}
					}
					hd = (CHaendlerData*) pmerchmap->Find(Id);	
					if (!hd) {
						hd = new CHaendlerData();
						hd->Sethid(Id);
	      				mydoc->myhaendlerlist.AddTail(hd);
					}
				}
				else { 
					hd = new CHaendlerData();
					hd->Sethid(Id);
	      		    mydoc->myhaendlerlist.AddTail(hd);
				}*/
				/*if (pISTOOLDOC->myhaendlerlist.GetCount() >= CUtil::LicenseGetSubCats(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey)) {
					pISTOOLDOC->m_shop.myMsgBox("Händler " + hd->Gethid() +": mindestens eine Zahlart ist ungültig und wurde nicht eingetragen.\n", MB_OK);
				}*/
				CStringArray vals;
				int nElems = CUtil::split(SEP, buf, &vals);
				if (nElems < 35 + 1) { // 0tes Element ist "merch"
					//AfxMessageBox("Händlerzeile mit weniger als 36 Elementen...");
				} else {
					// 6 : hid
					Id = vals[7];

					POSITION k = mydoc->myhaendlerlist.GetHeadPosition();
					while (k) {
						CHaendlerData* p = mydoc->myhaendlerlist.GetAt(k);
						if (p->Gethid() == Id) {
							hd = p;
							break;
						}
						mydoc->myhaendlerlist.GetNext(k);
					}

					BOOL bBreak = FALSE;

					if (!hd) {
						if (pISTOOLDOC->m_pMVMerch->isNewMerchAvailable()) {
							hd = new CHaendlerData();
							mydoc->myhaendlerlist.AddTail(hd);
						} else {
							bBreak = TRUE;
						}
					}

					if (!bBreak) {
						int iCur = 1; // "merch" auslassen
						if ((!update) || (vals[iCur].GetLength())) hd->Sethemail(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethemailreply(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethhaendler_ack(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethemail2(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethhaendler_ack2(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethformemail(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethid(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethkunde_ack(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethlogo(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethname(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethurl_hp(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethzusatz(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethcsubj(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethmsubj(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) {
							if (atoi(vals[iCur])) {
								//Flag bei altem Standardhändler entfernen
								POSITION pos = pISTOOLDOC->myhaendlerlist.GetHeadPosition();
								while (pos) {
									CHaendlerData* p = pISTOOLDOC->myhaendlerlist.GetAt(pos);
									if (p->Getstandard()) {
										p->Setstandard("0");
									}
									pISTOOLDOC->myhaendlerlist.GetNext(pos);
								}
								hd->Setstandard(vals[iCur]); 
							}
							iCur++;
						}
						if ((!update) || (vals[iCur].GetLength())) {
							CStringArray arr;
							CArray<int, int> out;
							int nSubcats = CUtil::split(":", vals[iCur], &arr);
							for (int i = 0; i < nSubcats; i++) {
								int nCurID = atoi(arr[i]);
								
								// Subkat gültig?
								BOOL bValidID = FALSE;
								
								if (nCurID == -1) {
									bValidID = TRUE;
								} else {
									POSITION pos = pISTOOLDOC->mysubcatalogs.GetHeadPosition();
									while (pos) {
										CSubCatalog* p = pISTOOLDOC->mysubcatalogs.GetAt(pos);
										if (p->subcatid == nCurID) {
											bValidID = TRUE;
											break;
										}
										pISTOOLDOC->mysubcatalogs.GetNext(pos);
									}
								}

								if (bValidID) {
									out.Add(nCurID);
								} else {
									CString tmp;
									tmp.Format("Händler %s: Die Subkatalog-ID %d ist ungültig und wurde nicht eingetragen.\n", hd->Gethid(), nCurID);
									pISTOOLDOC->m_shop.myMsgBox(tmp, MB_OK);
								}
							}
							hd->SetSubcat(out);
						}
						iCur++; 
						if ((!update) || (vals[iCur].GetLength())) hd->Setrabatt_immer_anz(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->SetRabattSatz(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->SetRabattText(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->SetRabattAb(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Setversandk_immer_anz(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->SetVersandKBetrag(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->SetVersandKText(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->SetVersandKBis(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Setminderk_immer_anz(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->SetMinderKBetrag(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->SetMinderKText(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->SetMinderKBis(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->SetDefaultUser(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Setzahlungsk_immer_anz(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Setbestelldaten_vorl(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Setust_immer_anz(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Setust_netto_preise(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethimpdatei(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) hd->Sethimpressum(vals[iCur]); iCur++;
						if ((!update) || (vals[iCur].GetLength())) {
							if (!hd->Setzahlarten(vals[iCur])) {
								pISTOOLDOC->m_shop.myMsgBox("Händler " + hd->Gethid() +": mindestens eine Zahlart ist ungültig und wurde nicht eingetragen.\n", MB_OK);
							}
						}
						iCur++;

						// Benutzerdef. Felder
						// Benutzerdefinierte Spalten
						// Der Hauptktalog besteht schon, Verknüpfung mit hd ist vorhanden
						POSITION n = CHaendlerData::extra_attrib_name.GetHeadPosition();
						while (n) {
							CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(n);
							if (an->datatype < CCatAttribName::BDD_MAX) {
								POSITION p = hd->extra_attrib_data.GetHeadPosition();
								while (p) {
									CCatAttribData *ad = hd->extra_attrib_data.GetAt(p);
									if (ad->np == an) {
										ad->name= an->name; 
										if ((!update) || (vals[iCur].GetLength())) ad->SetValue(vals[iCur],hd);
										TRACE("Data:" + ad->name + "np:" + ad->np->name + " Name:" + an->name + " value="+vals[iCur]+"\n");
										iCur++;
			//							AfxMessageBox("Data:" + ad->name + "np:" + ad->np->name + " Name:" + an->name);
										break;
									}
									hd->extra_attrib_data.GetNext(p); 
								}
							}
							CHaendlerData::extra_attrib_name.GetNext(n);
						}
					}
				}

				if (hd->isModified(starttime)) ++merch_c;
				++merch;
			} else if (token =="adr") {
				CString AddressId,KundenId,AdrType;

				AddressId = CUtil::GetToken(buf, SEP, pos);
				KundenId = CUtil::GetToken(buf, SEP, pos);
				AdrType = CUtil::GetToken(buf, SEP, pos);

				CAddressData *adr = NULL;
				BOOL update = (mode == IMPORT_UPDATE);

				POSITION k = mydoc->myaddresslist.GetHeadPosition();
				while (k) {
					CAddressData* p = mydoc->myaddresslist.GetAt(k);
					if ((p->GetIdNr() == AddressId) && (p->GetAdrType() == atoi(AdrType))) {
						adr = p; // gefunden
						break;
					}
					mydoc->myaddresslist.GetNext(k);
				}
				if (!adr) {
					adr = new CAddressData();
					mydoc->myaddresslist.AddTail(adr);
					adr->setIdNr(AddressId);
					if (AdrType.GetLength()) {adr->SetAdrType(atoi(AdrType));}
					
				}
				CString Str;
				if ((!update) || (KundenId.GetLength())) adr->Setkundennr(KundenId);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->Setanmerkung(Str);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->Setanrede(Str);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->Setvorname(Str);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->Setname(Str);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->Setfirma(Str);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->Setort(Str);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->SetPLZ(Str);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->Setstrasse(Str);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->Setemail(Str);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->Settel(Str);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->Setfax(Str);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->SetLKZ(Str);
				Str = CUtil::GetToken(buf, SEP, pos); 
				if ((!update) || (Str.GetLength())) adr->Setzusatz(Str);

				// Benutzerdef. Felder
				// Benutzerdefinierte Spalten
				POSITION n = CAddressData::extra_attrib_name.GetHeadPosition();
				while (n) {
					CCatAttribName *an = CAddressData::extra_attrib_name.GetAt(n);
					if (an->datatype < CCatAttribName::BDD_MAX) {
						POSITION p = adr->extra_attrib_data.GetHeadPosition();
						while (p) {
							CCatAttribData *ad = adr->extra_attrib_data.GetAt(p);
							if (ad->np == an) {
								ad->name= an->name; 
								Str = CUtil::GetToken(buf, SEP, pos);
								if ((!update) || (Str.GetLength())) ad->SetValue(Str,adr);
	//							AfxMessageBox("Data:" + ad->name + "np:" + ad->np->name + " Name:" + an->name);
								break;
							}
							adr->extra_attrib_data.GetNext(p); 
						}
					}
					CAddressData::extra_attrib_name.GetNext(n);
				}
				if (adr->isModified(starttime)) ++address_c;
				++address;
			} else if (token =="list") {
				CString Id;
				CAList *l;
				Id = CUtil::GetToken(buf, SEP, pos);

				if ((mode == IMPORT_UPDATE) || (mode == IMPORT_ADJUST)) {
					POSITION i = mydoc->myalists.GetHeadPosition();
					while (i) {
						l = mydoc->myalists.GetAt(i);
						if (Id == l->GetIdNr()) break;
						mydoc->myalists.GetNext(i);
					}
					if (!i) {
						l = new CAList();
						l->setIdNr(Id);
						mydoc->myalists.AddTail(l);
					}
				}
				else { 
					l = new CAList();
					l->setIdNr(Id);
					mydoc->myalists.AddTail(l);
				}
				l->notimported =  FALSE;
				l->setDescription(CUtil::GetToken(buf, SEP, pos));
				if (l->isModified(starttime)) ++ls_c;
				++ls;

			} else if (token =="user") {
				CString Id, HaendlerId, LoginStr;
				Id = CUtil::GetToken(buf, SEP, pos);
				HaendlerId = CUtil::GetToken(buf, SEP, pos);
				LoginStr = CUtil::GetToken(buf, SEP, pos);
				CUserData *ud;

				if (!ploginmap) { // zur Überprüfung doppelter Loginnamen
					// beim ersten Mal Map anlegen und füllen	
					ploginmap = new CMultiMap;
					POSITION k = mydoc->myuserlist.GetHeadPosition();
					while (k) {
						ud = mydoc->myuserlist.GetAt(k);
						ploginmap->Insert(ud->GetLogin(),ud);
						mydoc->myuserlist.GetNext(k);
					}
				}
				if ((mode == IMPORT_UPDATE) || (mode == IMPORT_ADJUST)) {
					if (!pusermap) {
						// beim ersten Mal Map anlegen und füllen	
						pusermap = new CMultiMap;
						POSITION k = mydoc->myuserlist.GetHeadPosition();
						while (k) {
							ud = mydoc->myuserlist.GetAt(k);
							pusermap->Insert(ud->GetIdNr(),ud);
							mydoc->myuserlist.GetNext(k);
						}
					}
					ud = (CUserData*) pusermap->Find(Id);	
					if (!ud) {
						ud = new CUserData();
						ud->setIdNr(Id);
						ud->SetLogin(LoginStr);
						ploginmap->Insert(LoginStr,ud);
	      				mydoc->myuserlist.AddTail(ud);
					}
				}
				else { 
					ud = new CUserData();
					ud->setIdNr(Id);
					ud->SetLogin(LoginStr);
					ploginmap->Insert(LoginStr,ud);
	      		    mydoc->myuserlist.AddTail(ud);
				}

				// Händler prüfen
				if (( (mode != IMPORT_UPDATE)&& (mode != IMPORT_ADJUST) ) || (HaendlerId.GetLength())) {
 					POSITION p = mydoc->myhaendlerlist.GetHeadPosition();
					int found=0;
					while (p) {
						CHaendlerData *scat = mydoc->myhaendlerlist.GetAt(p);
						if (atoi(scat->Gethid()) == atoi(HaendlerId)) found = 1; 
						mydoc->myhaendlerlist.GetNext(p);
					}
					if ( (found) || (atoi(HaendlerId) == -1) ) ud->setHaendlerId(HaendlerId);
					else { AfxMessageBox("Ungültige Händlernummer für " + Id +
						".\nEs wird der Standardhändler eingetragen !");
						ud->setHaendlerId("-1");
					}
				}
				// falls keine Update immer ändern
				// falls Update nur ändern, falls der Str nicht leer ist
				{
					ud->notimported = FALSE; // User wird importiert
					CString Str;

					BOOL update = (mode == IMPORT_UPDATE) || (mode == IMPORT_ADJUST); 

					CCatObj* ud_login = ploginmap->Find(LoginStr);
					if (ud_login && (ud_login != ud) && LoginStr.GetLength()) {	
						mydoc->m_shop.myMsgBox("Kunde mit der Nummer " + Id + " hat einen schon vorhandenen Login-Namen: " + LoginStr, MB_OK);
					}
					if (ud_login == NULL) {
						ud->SetLogin(LoginStr);
					}
					Str = CUtil::GetToken(buf, SEP, pos);
					// Passwort automatisch erzeugen falls Passwortfeld leer ist und "__generate_password__"
					if (Str == "__generate_password__") {
						if (!update) {
							Str = generate_password();
							ud->SetPasswd(Str);
						}
						else { 
							if (ud->GetPasswd().GetLength() == 0) { // noch kein Passwort eingetragen
								Str = generate_password();
								ud->SetPasswd(Str);
							}
						}
					} else {
						if ((!update) || (Str.GetLength())) ud->SetPasswd(Str);;
					}
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) ud->Setanmerkung(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) ud->Setanrede(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) ud->Setvorname(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) ud->Setname(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) ud->Setfirma(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) ud->Setort(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) ud->SetPLZ(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) ud->Setstrasse(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) ud->Setemail(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) ud->Settel(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) ud->Setfax(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) ud->SetLKZ(Str);
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength()))
						ud->Setgeneralrabatt((float) atof(CUtil::LocaleNumber(Str)));
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength()))
						ud->Setpreisfaktor((float) atof(CUtil::LocaleNumber(Str)));
					// Subkatalog prüfen
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength())) {
						// Mehrere Subkataloge möglich (Trenner ':')
						CList<int, int> subcats;
						CArray<int, int> foundsubcats;

						if (Str == "-1") {
							// Sonderbehandlung
							foundsubcats.Add(-1);
						} else {
							{	// Subkataloge bestimmen
								int curPos = 0;
								CString strSC = Str.Tokenize(":", curPos);
								while ((strSC != "") && (curPos >= 0)) {
									subcats.AddTail(atoi(strSC));
									strSC = Str.Tokenize(":", curPos);
								}
							}

							// Gültige Subkataloge merken
							POSITION posSC = subcats.GetHeadPosition();
							while (posSC) {
								int curSC = subcats.GetAt(posSC);

								int found=0;
								POSITION p = mydoc->mysubcatalogs.GetHeadPosition();
								while (p) { 
									CSubCatalog *scat = mydoc->mysubcatalogs.GetAt(p);
									if (scat->subcatid == curSC) {
										found = 1;
										foundsubcats.Add(curSC);
										break;
									}
									mydoc->mysubcatalogs.GetNext(p);
								}

								if (!found) {
									CString msg = "";
									msg.Format("Subkatalog %d für Kunde %s nicht gefunden.", curSC, Id);
									mydoc->m_shop.myMsgBox(msg);
								}
								
								subcats.GetNext(posSC);
							}
						}

						if (foundsubcats.GetCount()) {
							// Alles ok, mindestens ein Subkatalog kann eingetragen werden...
							ud->SetSubcat(foundsubcats);
						} else {
							CString msg = "";
							msg.Format("Keine gültigen Subkataloge für Kunde %s gefunden!\nEs wird der Standardkatalog (Katalog des Standardhändlers) eingetragen!", Id);
							mydoc->m_shop.myMsgBox(msg);
							ud->SetSubcat(-1);
						}
					}
					// Benutzertyp				
					Str = CUtil::GetToken(buf, SEP, pos); 
					if ((!update) || (Str.GetLength()))
						ud->SetCType(atoi(Str));

					// Benutzerdefinierte Spalten
					// Der Hauptktalog besteht schon, Verknüpfung mit np ist vorhanden
					POSITION n = CUserData::extra_attrib_name.GetHeadPosition();
					while (n) {
						CCatAttribName *an = CUserData::extra_attrib_name.GetAt(n);
						if (an->datatype < CCatAttribName::BDD_MAX) {
							POSITION p = ud->extra_attrib_data.GetHeadPosition();
							while (p) {
								CCatAttribData *ad = ud->extra_attrib_data.GetAt(p);
								if (ad->np == an) {
									ad->name= an->name; 
									Str = CUtil::GetToken(buf, SEP, pos);
									if ((!update) || (Str.GetLength())) ad->SetValue(Str,ud);
		//							AfxMessageBox("Data:" + ad->name + "np:" + ad->np->name + " Name:" + an->name);
									break;
								}
								ud->extra_attrib_data.GetNext(p); 
							}
						}
						CUserData::extra_attrib_name.GetNext(n);
					}
				}
				if (ud->isModified(starttime)) ++usr_c;
				++usr;
			} else if (token =="scat") {
				CString Id, Str;
				
				Id = CUtil::GetToken(buf, SEP, pos);
				Id = CUtil::MakeValidItemId(Id); //ungültige Artikelnummer korrigieren
				CItem *i;

				int initalpos;

				// auch alle Verknüpfungen importieren
				int start = 0;
				while (i = (CItem*) CIstoolDoc::itemmap.Find(Id, start))
				{
					initalpos = pos;

					CString Str;
					Str = CUtil::GetToken(buf, SEP, pos);
					i->SetBestellNrEx(Str);

					// Preis
					Str = CUtil::GetToken(buf, SEP, pos);
					i->setPriceEx(CUtil::FormatMoney(Str,mydoc));

					// Status einstellen
					if (Str.GetLength() > 0) { // bei Preisangabe modifiziert
						i->itemexroot->Setmodified(true);
					}
					i->itemexroot->Sethidden(false,i->GetIdNr(),i->GetPageRef());

					// Staffel 1
					Str = CUtil::GetToken(buf, SEP, pos);
					i->setStafm1Ex(Str);
					Str = CUtil::GetToken(buf, SEP, pos);
					i->setStafp1Ex(CUtil::FormatMoney(Str,mydoc));

					// Staffel 2
					Str = CUtil::GetToken(buf, SEP, pos);
					i->setStafm2Ex(Str);
					Str = CUtil::GetToken(buf, SEP, pos);
					i->setStafp2Ex(CUtil::FormatMoney(Str,mydoc));

					// Staffel 3
					Str = CUtil::GetToken(buf, SEP, pos);
					i->setStafm3Ex(Str);
					Str = CUtil::GetToken(buf, SEP, pos);
					i->setStafp3Ex(CUtil::FormatMoney(Str,mydoc));

					// Staffel 4
					Str = CUtil::GetToken(buf, SEP, pos);
					i->setStafm4Ex(Str);
					Str = CUtil::GetToken(buf, SEP, pos);
					i->setStafp4Ex(CUtil::FormatMoney(Str,mydoc));

					// Benutzerdefinierte Spalten
					// Der Subkatalog besteht schon, Verknüpfung mit np ist vorhanden
					POSITION n = CItemEx::extra_attrib_name.GetHeadPosition();
					while (n) {
						CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(n);
						POSITION p = i->itemexroot->extra_attrib_data.GetHeadPosition();
						while (p) {
							CCatAttribData *ad = i->itemexroot->extra_attrib_data.GetAt(p);
							if (ad->np == an) {
								ad->name= an->name; 
								Str = CUtil::GetToken(buf, SEP, pos);
								if ((mode != IMPORT_UPDATE) || (Str.GetLength())) ad->SetValue(Str,i->itemexroot);
	//							AfxMessageBox("Data:" + ad->name + "np:" + ad->np->name + " Name:" + an->name);
								break;
							}
							CItemEx::extra_attrib_name.GetNext(p); 
						}
						i->itemexroot->extra_attrib_data.GetNext(n);
					}
					pos = initalpos; // wieder auf Anfang zurück
					if (i->itemexroot->Modified >= starttime) ++subit_c;
					++subit;
				}
				if (start == 0) { // kein Artikel gefunden
					// nach Varianten suchen
					CSubItem *si;
					BOOL sifound = FALSE;
					POSITION k = mydoc->mysubitems.GetHeadPosition();
					while (k) {
						BOOL price_modified = FALSE;
						si = mydoc->mysubitems.GetAt(k);
						if (Id == si->GetIdNr()) {
							sifound = TRUE;
							CString Str;
							Str = CUtil::GetToken(buf, SEP, pos); //BestellNr;
							// Preis
							Str = CUtil::GetToken(buf, SEP, pos);
							si->subitemexroot->SetPrice(CUtil::FormatMoney(Str,mydoc));
							if (Str.GetLength()) price_modified = TRUE; 

							Str = CUtil::GetToken(buf, SEP, pos); // Staffelm 1
							Str = CUtil::GetToken(buf, SEP, pos); // Staffelp 1
							Str = CUtil::GetToken(buf, SEP, pos); // Staffelm 2
							Str = CUtil::GetToken(buf, SEP, pos); // Staffelp 2
							Str = CUtil::GetToken(buf, SEP, pos); // Staffelm 3
							Str = CUtil::GetToken(buf, SEP, pos); // Staffelp 3
							Str = CUtil::GetToken(buf, SEP, pos); // Staffelm 4
							Str = CUtil::GetToken(buf, SEP, pos); // Staffelp 4

							// Benutzerdefinierte Spalten durchlaufen.
							// Werte werden für Subkatalogvarianten nicht übernommen.
							// Lediglich idescription wird für die Variante als Beschreibung übernommen,
							// deshalb müssen hier auch alle Felder durchlaufen werden.
							POSITION n = CItemEx::extra_attrib_name.GetHeadPosition();
							while (n) {
								CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(n);
								
								Str = CUtil::GetToken(buf, SEP, pos);
								if (an->name == "idescription") {
									if ((mode != IMPORT_UPDATE) || (Str.GetLength())) 
										si->subitemexroot->SetDescription(Str);
								}
								
								CItemEx::extra_attrib_name.GetNext(n);
							}
							
							CString itid = si->GetItemRef();

							if (si->subitemexroot->Modified >= starttime) ++subitv_c;
							++subitv;
		
							CItem *it;
							int start = 0;
							// Subkatalog Hauptartikel modifiziert setzen
							while (it = (CItem*) CIstoolDoc::itemmap.Find(itid, start))
							{
								// Status einstellen
								if (price_modified) { // bei Preisangabe modifiziert
									it->itemexroot->Setmodified(true);
									it->itemexroot->Price = "0";
								} 
								it->itemexroot->Sethidden(false,it->GetIdNr(),it->GetPageRef());
							}
						}
						mydoc->mysubitems.GetNext(k);
					}
					if (!sifound) {
							++itemnotfound; // nicht gefundene Artikel zu Subkatalog Artikel
							//if (IDCANCEL == mydoc->m_shop.myMsgBox("scat-Zeile (Zeile "+ slc +" in " + filename + 
							//	"): die Artikel-Id ("+ Id  + ") ist nicht im Haupkatalog vorhanden !",
							//	MB_OKCANCEL|MB_ICONEXCLAMATION)) {
							//	f->Close();
							//	delete f;
							//	return 0;
							//}
						}
				}
				
		} else if (token =="scatpg") {
			CString Id, Str;
			
			Id = CUtil::GetToken(buf, SEP, pos);
			int nID = atoi(Id);
			// Keine "Spezial"Seiten importieren (somit auch kein Problem mit "Template 2")
			if (nID >= 0) { 
				CPage *pg = mydoc->mypages.FindByPageId(nID);
				if (pg) {
					CPageEx* pgex = pg->pageexroot;
					if (pgex) {
						/*subcat_pages[0].description = DN_PAGEEX_PGID;
						subcat_pages[1].description = DN_PAGEEX_DESCR;
						subcat_pages[2].description = DN_PAGEEX_TITLE;
						subcat_pages[3].description = DN_PAGEEX_TEMPL;*/

						CString Str;
						Str = CUtil::GetToken(buf, SEP, pos);
						pgex->setDescription(Str); // Wird für templ2 missbraucht

						Str = CUtil::GetToken(buf, SEP, pos);
						pgex->setTitle(Str);

						Str = CUtil::GetToken(buf, SEP, pos);
						pgex->setTemplate(Str);
						
						// ??? i->itemexroot->Setmodified(true);
						pgex->Sethidden(false,pg->GetIdNr());

						// Benutzerdefinierte Spalten
						// Der Subkatalog besteht schon, Verknüpfung mit np ist vorhanden
						POSITION n = CPage::extra_attrib_name.GetHeadPosition();
						while (n) {
							CCatAttribName *an = CPage::extra_attrib_name.GetAt(n);
							POSITION p = pg->pageexroot->extra_attrib_data.GetHeadPosition();
							while (p) {
								CCatAttribData *ad = pg->pageexroot->extra_attrib_data.GetAt(p);
								if (ad->np == an) {
									ad->name= an->name; 
									Str = CUtil::GetToken(buf, SEP, pos);
									if ((mode != IMPORT_UPDATE) || (Str.GetLength())) ad->SetValue(Str,pg->pageexroot);
		//							AfxMessageBox("Data:" + ad->name + "np:" + ad->np->name + " Name:" + an->name);
									break;
								}
								pg->pageexroot->extra_attrib_data.GetNext(p); 
							}
							CPage::extra_attrib_name.GetNext(n);
						}


						if (pgex->Modified >= starttime) ++subpg_c;
						++subpg;
					}
				}
			}
		// Bestellung 
		} else if ((token =="ordr") && (!mydoc->mystats.IsEmpty())) {
			COrderItemList *ol = &((mydoc->mystats.GetHead())->myorders);

			COrderItem * oi;
			CString Id = CUtil::GetToken(buf, SEP, pos);
			if (mode == IMPORT_UPDATE) {
				POSITION k = ol->GetHeadPosition();
				while (k) {
					oi =ol->GetAt(k);
					if (atoi(Id) == oi->GetOrderNr()) break;
					ol->GetNext(k);
				}
				if (!k) {
					oi = new COrderItem(TRUE);
					oi->SetOrderNr(atoi(Id));
	      			ol->AddTail(oi);
				}
			}
			else { 
				oi = new COrderItem(TRUE);
				oi->SetOrderNr(atoi(Id));
      			ol->AddTail(oi);
			}
 			CString Str;
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) oi->SetSubkatalogId(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) oi->SetHaendlerId(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) oi->SetSessionId(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) oi->SetStatus(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) oi->SetShippingInfo(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) oi->SetRtime(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) oi->SetKundenNr(Str);

			// Benutzerdefinierte Spalten
			POSITION n = COrderItem::extra_attrib_name.GetHeadPosition();
			while (n) {
				CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(n);
				if (an->datatype < CCatAttribName::BDD_MAX) {
					POSITION p = oi->extra_attrib_data.GetHeadPosition();
					while (p) {
						CCatAttribData *ad = oi->extra_attrib_data.GetAt(p);
						if (ad->np == an) {
							ad->name= an->name; 
							Str = CUtil::GetToken(buf, SEP, pos);
							if ((mode != IMPORT_UPDATE) || (Str.GetLength())) ad->SetValue(Str,oi);
//							AfxMessageBox("Data:" + ad->name + "np:" + ad->np->name + " Name:" + an->name);
							break;
						}
						oi->extra_attrib_data.GetNext(p); 
					}
				}
				CUserData::extra_attrib_name.GetNext(n);
			}
			if (oi->Modified >= starttime) ++ord_c;
			++ord;
		// Bestellposition 
		} else if ((token =="opos") && (!mydoc->mystats.IsEmpty())) {
//			oitem finden
			COrderItemList *ol = &((mydoc->mystats.GetHead())->myorders);
			BOOL found  = FALSE;
			COrderItem * oi;
			CString Id = CUtil::GetToken(buf, SEP, pos);
			POSITION k = ol->GetHeadPosition();
			while (k) {
				oi =ol->GetAt(k);
				if (atoi(Id) == oi->GetOrderNr()){
					found = TRUE;
					break;
				}
				ol->GetNext(k);
			}
			if (!found) {
				if (IDCANCEL == AfxMessageBox("opos-Zeile (Zeile "+ slc +" in " + filename + 
					"): die BestellNr ("+ Id  + ") konnte keiner Bestellung zugeordnet werden !",
							MB_OKCANCEL|MB_ICONEXCLAMATION)) {
							f->Close();
							delete f;
							return 0;
				 }
				 continue;
			}
			COrderListList *ops = &(oi->mylist);

			COrderList* oli;
			CString baseid = CUtil::GetToken(buf, SEP, pos);
			CString list1 = CUtil::GetToken(buf, SEP, pos);
			CString list2 = CUtil::GetToken(buf, SEP, pos);

			CString pk = baseid + list1 + list2; 
			if (mode == IMPORT_UPDATE) {
				POSITION k = ops->GetHeadPosition();
				while (k) {
					oli = ops->GetAt(k);
					CString pk2;
					pk2.Format("%s%s%s",oli->baseid,oli->GetList1(),oli->GetList2()); 					
					if (pk == pk2) break;
					ol->GetNext(k);
				}
				if (!k) {
					oli = new COrderList();

					ops->AddTail(oli);
				}
			}
			else { 
				oli = new COrderList();
				ops->AddTail(oli);
			}
			oli->SetBaseid(baseid);
			oli->SetList1(list1);
			oli->SetList2(list2);
			oli->productid = oli->ItemIdText(baseid,list1,list2);

			CString Str = CUtil::GetToken(buf, SEP, pos);
			oli->SetCount(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			oli->SetPrice(CUtil::FormatMoney(Str,mydoc));
			Str = CUtil::GetToken(buf, SEP, pos);
			oli->SetStatus(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			oli->SetMemo1(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			oli->SetMemo2(Str);
			if (oli->Modified >= starttime) ++opos_c;
			++opos;
		}
		else if (token =="kip") {
			CKipList *kiplist = &(mydoc->mykiplist);
			CString itemid = CUtil::GetToken(buf, SEP, pos);
			CString kundennr = CUtil::GetToken(buf, SEP, pos);
			CKip *pkip;
			if (mode == IMPORT_UPDATE) {

				POSITION k = kiplist->GetHeadPosition();
				while (k) {
					pkip = kiplist->GetAt(k);
					if ((itemid == pkip->GetIdNr()) && (kundennr == pkip->getUserId())) break;
					kiplist->GetNext(k);
				}
				if (!k) {
					pkip = new CKip();
					pkip->setIdNr(itemid);
					pkip->setUserId(kundennr);
	      			kiplist->AddTail(pkip);
				}
			}
			else { 
					pkip = new CKip();
					pkip->setIdNr(itemid);
					pkip->setUserId(kundennr);
	      			kiplist->AddTail(pkip);
			}
 			CString Str;
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) pkip->setPrice(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) pkip->setUserItem(atoi(Str));
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) pkip->setStafm1(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) pkip->setStafp1(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) pkip->setStafm2(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) pkip->setStafp2(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) pkip->setStafm3(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) pkip->setStafp3(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) pkip->setStafm4(Str);
			Str = CUtil::GetToken(buf, SEP, pos);
			if (Str.GetLength()) pkip->setStafp4(Str);

			if (pkip->Modified >= starttime) ++kip_c;
			++kip;
			}
		}

		f->Close();
		delete f;

	}
	CATCH( CFileException, e )
	{
		CString err;
		import = 0;
		err.Format("Fehler: %d",e->m_cause);
		AfxMessageBox(filename + ": Konnte Datei nicht lesen\n" + err,
		MB_ICONEXCLAMATION);
		return 0;
	}
	END_CATCH	
	if (mode == IMPORT_ADJUST) { // nicht importierte Objekte löschen 
		POSITION i;

		// Seiten
		if (select_deletable_parts & IMP_PAGES) {
			i = mydoc->mypages.GetHeadPosition();
			while (i) {
				CPage* pg = mydoc->mypages.GetAt(i);
				if (pg->notimported && !pg->isFixed()) {
					++pg_d;
					delete pg;
					POSITION delpos = i;
					mydoc->mypages.GetNext(i);
					mydoc->mypages.RemoveAt(delpos);
				} else 
					mydoc->mypages.GetNext(i);
			}
		}
		// Artikel
		if (select_deletable_parts & IMP_ITEMS) {
			i = mydoc->myitems.GetHeadPosition();
			while (i) {
				CItem* it = mydoc->myitems.GetAt(i);
				if (it->notimported) {
					if (!it->linkobj) { // falls keine Verknüpfung
					// erstes Objekte mit gleicher Artikelnummer finden
						int start = 0;
						CItem *i;
						CString Id = it->GetIdNr();
						CItem *newparent =  NULL;
						while (i = (CItem*) CIstoolDoc::itemmap.Find(Id, start))
						{
							// ist zu löschendes Objekt Vater
							if ((i->linkobj) && (i->linkobj == it)) {
								if (!newparent) {
									// Tochter zum Vater machen
									it->Clone(i);
									i->linkobj = NULL;
									i->setLink(FALSE);
									newparent = i;
								} else {
									// Alle Verknüpfungen korrigieren
									i->linkobj =newparent;
								}
							}

						}
					}
					// abhängig von m_nverknpfloeschen Verknüpfungen nicht löschen
					if ((it->linkobj) && m_nverknpfloeschen) { // falls Verknüpfung
						mydoc->myitems.GetNext(i);
					}
					else { // löschen
						++it_d;
						delete it;
						POSITION delpos = i;
						mydoc->myitems.GetNext(i);
						mydoc->myitems.RemoveAt(delpos);
					}
				} else // importierte Daten nicht löschen
					mydoc->myitems.GetNext(i);
			}
		}
		// Listen
		if (select_deletable_parts & IMP_LISTS) {
			i = mydoc->myalists.GetHeadPosition();
			while (i) {
				CAList* l = mydoc->myalists.GetAt(i);
				if (l->notimported) {
					++ls_d;
					delete l;
					POSITION delpos = i;
					mydoc->myalists.GetNext(i);
					mydoc->myalists.RemoveAt(delpos);
				} else
					mydoc->myalists.GetNext(i);
			}
		}
		// Varianten
		if (select_deletable_parts & IMP_SITEMS) {
		i = mydoc->mysubitems.GetHeadPosition();
			while (i) {
				CSubItem* si = mydoc->mysubitems.GetAt(i);
				if (si->notimported) {
					++va_d;
					delete si;
					POSITION delpos = i;
					mydoc->mysubitems.GetNext(i);
					mydoc->mysubitems.RemoveAt(delpos);
				} else
					mydoc->mysubitems.GetNext(i);
			}
		}
		// user
		if (select_deletable_parts & IMP_USER) {
			i = mydoc->myuserlist.GetHeadPosition();
			while (i) {
				CUserData* ud = mydoc->myuserlist.GetAt(i);
				if (ud->notimported) {
					++usr_d;
					delete ud;
					POSITION delpos = i;
					mydoc->myuserlist.GetNext(i);
					mydoc->myuserlist.RemoveAt(delpos);
				} else 
					mydoc->myuserlist.GetNext(i);
			}
		}

	}
	// Hash für Kunden freigeben, falls vorhanden
	if (pusermap) delete pusermap;
		
	CString istr,vstr, pstr,lstr, ustr, sstr, svstr, ostr, opstr, itemnotfoundstr, spstr, merchstr,addressstr,kipstr;
	istr.Format("%5d (%d) [%d]",it,it_c,it_d);
	vstr.Format("%5d (%d) [%d]",va,va_c,va_d);
	pstr.Format("%5d (%d) [%d]",pg,pg_c,pg_d);
	lstr.Format("%5d (%d) [%d]",ls,ls_c,ls_d);
	ustr.Format("%5d (%d) [%d]",usr,usr_c,usr_d);
	sstr.Format("%5d (%d) [%d]",subit,subit_c,subit_d);
	spstr.Format("%5d (%d) [0]",subpg,subpg_c/*,subit_d*/);
	svstr.Format("%5d (%d) [%d]",subitv,subitv_c,subitv_d);
	ostr.Format("%5d (%d) [%d]",ord,ord_c,ord_d);
	opstr.Format("%5d (%d) [%d]",opos,opos_c,opos_d);
	merchstr.Format("%5d (%d) [%d]",merch,merch_c,merch_d);
	addressstr.Format("%5d (%d) [%d]",address,address_c,address_d);
	kipstr.Format("%5d (%d) [%d]",kip,kip_c,kip_d);
	if (itemnotfound) {
		itemnotfoundstr.Format("\nHinweis: Nicht gefundene Subkatalogartikel: %5d",itemnotfound);
	}

	CSubCatalog* pSubcat = mydoc->GetCurrentSubcat();
	CString scname = "-";
	if (pSubcat) { scname = pSubcat->name; }
	mydoc->m_shop.myMsgBox("Import erfolgreich durchgeführt!\n" +
					(CString) "in Klammern () durch Import veränderte Ojekte\n" +
					(CString) "in Klammern [] durch Import gelöschte Ojekte\n" +
					istr + " Artikel\n" +
					vstr + " Varianten\n" +
					pstr + " Seiten\n" +
					lstr + " Listen\n" +
					ustr + " Kunden\n" +
					spstr + " Subkatalog-Seiten (" + scname + ")\n" +
					sstr + " Subkatalog-Artikel (" + scname + ")\n" +
					svstr + " Subkatalog-Varianten (" + scname + ")\n" +
					ostr + " Bestellungen\n" +
					opstr + " Bestellpositionen\n" +
					merchstr + " Händler\n" +
					addressstr + " Adressen\n" +
					kipstr + " Kundenpreise\n" +
					"sind importiert\n" +
					itemnotfoundstr,MB_ICONINFORMATION);
	return 1;
}

void CDoImport::DeleteOrders() {
	
	if (mydoc->mystats.IsEmpty()) return;
	
	COrderItemList *ol = &((mydoc->mystats.GetHead())->myorders);
	POSITION i = ol->GetHeadPosition();
	while (i) {
		COrderItem *oi = ol->GetAt(i);
		COrderListList *ops = &(oi->mylist);
		POSITION k = ops->GetHeadPosition();
		while (k) {
			COrderList* oli = ops->GetAt(k);
			delete oli;
			ops->GetNext(k);
		}
		ops->RemoveAll();
		delete oi;
		ol->GetNext(i);
	}
	ol->RemoveAll();
}

void CDoImport::DeleteCatalog(int select_deletable_parts)
{
	
	if (select_deletable_parts & IMP_ITEMS) {
		// jetzt Katalogdaten löschen
		POSITION i = mydoc->myitems.GetHeadPosition();
		while (i) {
			CItem* it = mydoc->myitems.GetAt(i);
			BOOL bFixed = it->isFixed();
			if (it->GetParent()) {
				// Infoseiten mit gesetztem Lösch-Flag dürfen gelöscht werden
				if (it->GetParent()->getForcedCOType() == CCatObj::CO_FIXEDPAGE_NORMALITEMS)
					bFixed = FALSE;
			}
			if (!bFixed) {
				mydoc->myitems.RemoveAt(i);
				delete it;
				i = mydoc->myitems.GetHeadPosition();
			} else
				mydoc->myitems.GetNext(i);
		}
	}
	
	if ((select_deletable_parts & IMP_SITEMS) || (select_deletable_parts & IMP_ITEMS)) {
		POSITION i = mydoc->mysubitems.GetHeadPosition();
		while (i) {
			CSubItem* it = mydoc->mysubitems.GetAt(i);
			if (!it->isFixed()) {
				mydoc->mysubitems.RemoveAt(i);
				delete it;
				i = mydoc->mysubitems.GetHeadPosition();
			} else 
				mydoc->mysubitems.GetNext(i);
		}
	}


	if (select_deletable_parts & IMP_PAGES) {
		// zuerst Seite suchen und markieren
		POSITION i = mydoc->mypages.GetHeadPosition();
		while (i) {
			CPage* pg = mydoc->mypages.GetAt(i);
			pg->markDeletable();
			mydoc->mypages.GetNext(i);
		}
		// dann löschen
		i = mydoc->mypages.GetHeadPosition();
		while (i) {
			CPage* pg = mydoc->mypages.GetAt(i);
			if (pg->GetOType() == CCatObj::CO_TOBEDELETED) {
				mydoc->mypages.RemoveAt(i);
				delete pg;
				i = mydoc->mypages.GetHeadPosition();
			} else
				mydoc->mypages.GetNext(i);
		}
	}

	if (select_deletable_parts & IMP_LISTS) {
		POSITION i = mydoc->myalists.GetHeadPosition();
		while (i) {
			CAList * al = mydoc->myalists.GetAt(i);
			delete al;
			mydoc->myalists.GetNext(i);
		}
		mydoc->myalists.RemoveAll();
	}
}


void CDoImport::DeleteUserCatalog()
{
		POSITION i = mydoc->myuserlist.GetHeadPosition();
		while (i) {
			CUserData * ud = mydoc->myuserlist.GetAt(i);
			delete ud;
			mydoc->myuserlist.GetNext(i);
		}
		mydoc->myuserlist.RemoveAll();
}

void CDoImport::DeleteAddressCatalog()
{
		POSITION i = mydoc->myaddresslist.GetHeadPosition();
		while (i) {
			CAddressData * ud = mydoc->myaddresslist.GetAt(i);
			delete ud;
			mydoc->myaddresslist.GetNext(i);
		}
		mydoc->myaddresslist.RemoveAll();
}

void CDoImport::DeleteKipCatalog()
{
		POSITION i = mydoc->mykiplist.GetHeadPosition();
		while (i) {
			CKip * ud = mydoc->mykiplist.GetAt(i);
			delete ud;
			mydoc->mykiplist.GetNext(i);
		}
		mydoc->mykiplist.RemoveAll();
}

void CDoImport::DeleteMerchs()
{
		POSITION i = mydoc->myhaendlerlist.GetHeadPosition();
		while (i) {
			CHaendlerData * d = mydoc->myhaendlerlist.GetAt(i);
			delete d;
			mydoc->myhaendlerlist.GetNext(i);
		}
		mydoc->myhaendlerlist.RemoveAll();
}

void CDoImport::HideSCat(CString filename,CString trenner)
{
	TRY
	{
		CWaitCursor wc;
		CStdioFile* f = new CStdioFile(filename.GetBuffer(1024), CFile::typeText );
		CString buf;
		CString SEP  = trenner;
		CString token;

		POSITION i = mydoc->myitems.GetHeadPosition();

		while (i) {
			CItem* it = mydoc->myitems.GetAt(i);
			it->notimported = TRUE;
			mydoc->myitems.GetNext(i);
		}
		int linecnt = 0;
		while(f->ReadString(buf)) {
			buf = CUtil::FromHTML(buf);
			int pos = 0;
			token =CUtil::GetToken(buf, SEP, pos);
			if (token =="scat") {
				CString Id;
				Id = CUtil::GetToken(buf, SEP, pos);
				CItem* it;
				if (!(it = (CItem*) CIstoolDoc::itemmap.Find(Id)) )
					continue;
				it->notimported = FALSE;
			}
		}	

		// Artikel ausblenden
		i = mydoc->myitems.GetHeadPosition();
		while (i) {
			CItem* it = mydoc->myitems.GetAt(i);
			if (it->notimported && (!it->IsVoucher())) // Gutscheine nicht ausblenden
				it->itemexroot->Sethidden(true,it->GetIdNr(),it->GetPageRef());
			mydoc->myitems.GetNext(i);
		}
		
	    f->Close();
		delete f;
	}
	CATCH( CFileException, e )
	{
		CString err;
		err.Format("Fehler: %d",e->m_cause);
		AfxMessageBox(filename + ": Konnte Datei nicht lesen\n" + err,
		MB_ICONEXCLAMATION);
		return;
	}
	END_CATCH	
}

void CDoImport::HideSCatPages(CString filename,CString trenner)
{
	TRY
	{
		CWaitCursor wc;
		CStdioFile* f = new CStdioFile(filename.GetBuffer(1024), CFile::typeText );
		CString buf;
		CString SEP  = trenner;
		CString token;

		POSITION i = mydoc->mypages.GetHeadPosition();

		while (i) {
			CPage* pg = mydoc->mypages.GetAt(i);
			pg->notimported = TRUE;
			mydoc->mypages.GetNext(i);
		}
		int linecnt = 0;
		while(f->ReadString(buf)) {
			buf = CUtil::FromHTML(buf);
			int pos = 0;
			token =CUtil::GetToken(buf, SEP, pos);
			if (token == "scatpg") {
				CString Id;
				Id = CUtil::GetToken(buf, SEP, pos);
				CPage* pg;
				if (!(pg = (CPage*) mydoc->ppagemap->Find(Id)) )
					continue;
				pg->notimported = FALSE;
			}
		}	

		// Seiten ausblenden
		i = mydoc->mypages.GetHeadPosition();
		while (i) {
			CPage* pg = mydoc->mypages.GetAt(i);
			if (pg->notimported) {
				// Standardseiten können jetzt nicht mehr per Import ausgeblendet werden.
				if (!(pg->GetIntIdNr() > 0 && pg->GetIntIdNr() < 10)) {
					pg->pageexroot->Sethidden(true,pg->GetIdNr());
				}
			}
			mydoc->mypages.GetNext(i);
		}
		
	    f->Close();
		delete f;
	}
	CATCH( CFileException, e )
	{
		CString err;
		err.Format("Fehler: %d",e->m_cause);
		AfxMessageBox(filename + ": Konnte Datei nicht lesen\n" + err,
		MB_ICONEXCLAMATION);
		return;
	}
	END_CATCH	
}

void CDoImport::CloneSCat()
{
	// Artikel
	POSITION i = mydoc->myitems.GetHeadPosition();
	while (i) {
		CItem* it = mydoc->myitems.GetAt(i);
		it->itemexroot->Sethidden(false,it->GetIdNr(),it->GetPageRef());
		it->itemexroot->Setmodified(false);
		mydoc->myitems.GetNext(i);
	}
}

/* Option "alle nicht importierten Seiten aus Hauptkatalog" noch nicht implementiert */
void CDoImport::CloneSCatPages()
{
//	// Seiten
//	POSITION i = mydoc->mypages.GetHeadPosition();
//	while (i) {
//		CPage* pg = mydoc->mypages.GetAt(i);
//		pg->pageexroot->Sethidden(false,pg->GetIdNr());
//		pg->pageexroot->Setmodified(false);
//		mydoc->mypages.GetNext(i);
//	}
}

CString CDoImport::generate_password() {
	CString out;
	static bool first = true;
	static CString samples[63] = {'0','1','2','3','4','5','6','7','8','9',
								  'a','b','c','d','e','f','g','h','i','j',
								  'k','l','m','n','o','p','q','r','s','t',
								  'u','v','w','x','y','z',
								  'A','B','C','D','E','F','G','H','I','J',
								  'K','L','M','N','O','P','Q','R','S','T',
								  'U','V','W','X','Y','Z'};
	if (first) {
		srand( (unsigned)time( NULL ) );
		first = false;
	}
	for (int i= 0; i < 6; ++i) {
		out += samples[rand()%63];
	}	
	return out;
}
