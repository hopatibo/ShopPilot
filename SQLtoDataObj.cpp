// SQLtoDataObj.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "SQLtoDataObj.h"
#include ".\sqltodataobj.h"
#include "IstoolDoc.h"
#include "Shop.h"
#include "Util.h"
#include "StatObj.h"
#include "tabview.h"
#include "catattrib.h"

// SQLtoDataObj

SQLtoDataObj::SQLtoDataObj(	CIstoolDoc * p, CStringList* pLogList, int iCalledBy) 
{
	 pdoc=p;
	 m_pLog = pLogList;
	 m_calledBy = (CalledBy)iCalledBy;
}

SQLtoDataObj::~SQLtoDataObj()
{
}

#define QT_ERROR	0
#define QT_UPDATE	1
#define QT_INSERT	2
#define QT_DELETE	3
#define QT_ALTER	4
#define QT_APPEND	5
#define QT_REMOVE	6

BOOL SQLtoDataObj::Item( int type, CString sql) 
{
	if (type == QT_UPDATE) {
			CItem* pi;
			if (pdoc->myitems.IsEmpty()) return FALSE;
			
			if (m_wvals.GetCount()) {
				//Where Bedingung, Element finden
				BOOL found = false;
				POSITION p = pdoc->myitems.GetHeadPosition();
				while(p) {
					pi = pdoc->myitems.GetAt(p);
					// Alle WHERE Bedingunge per AND verknüpfen und testen!
					BOOL check = TRUE;
					POSITION p_wvals = m_wvals.GetHeadPosition();
					POSITION p_wcols = m_wcols.GetHeadPosition();
					while (p_wvals && check) {
						// alle AND Bedingungen 
						CString col = m_wcols.GetAt(p_wcols);
						CString val = m_wvals.GetAt(p_wvals);
						check = (check && (pi->GetDataByDBName(col) == val));
						m_wcols.GetNext(p_wcols);
						m_wvals.GetNext(p_wvals);
					}
					if (check) { // Item updaten
						found  = true;
						POSITION pc = m_cols.GetHeadPosition();
						POSITION pv = m_vals.GetHeadPosition();
						while(pc) {
							CString col = m_cols.GetAt(pc);
							CString val = m_vals.GetAt(pv);
							if (col == CString("SID")) { // Sortierfeld
								SortInPage(pi,val);
							} else 
								pi->SetDatabyDBName(col,val);			
							m_cols.GetNext(pc);
							m_cols.GetNext(pv);
						}
					}
					pdoc->myitems.GetNext(p);
				}
				if (!found) {
					if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");
					else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
					return FALSE;
				}
			}
		} else if (type == QT_INSERT) {
			int i = 1;
			CItem* p = new CItem(&pdoc->mysubcatalogs);
			p->notstored = TRUE;

			POSITION pc = m_cols.GetHeadPosition();
			POSITION pv = m_vals.GetHeadPosition();
			while(pc) {
				CString col = m_cols.GetAt(pc);
				CString val = m_vals.GetAt(pv);
				// Primärschlüssel
				if (col.CompareNoCase("ITEMID") == 0) {
					p->setIdNr(val);
				} else if (col.CompareNoCase("PGID") == 0) {
					p->setPageRef(val);
				}
				p->SetDatabyDBName(col,val);
				m_cols.GetNext(pc);
				m_cols.GetNext(pv);
			}
			pdoc->myitems.AddTail(p);

			// einfügen TODO: (noch nicht optimal)
			POSITION pos = pdoc->mypages.GetHeadPosition();
			while (pos) {
				CPage *page = pdoc->mypages.GetAt(pos);
				ASSERT(page);
				if ((CString)page->GetIdNr() == (CString)p->GetPageRef()) {
					pdoc->init_walkObj_pages();
					pdoc->init_walkObj_items();
					pdoc->walkObj(page);
					break;
				}
				pdoc->mypages.GetNext(pos);
			}
		} else if (type == QT_DELETE) {
			if (pdoc->myitems.IsEmpty()) {
				if (m_pLog) m_pLog->AddTail("Keine Artikel zum Löschen vorhanden");
				return FALSE;
			}
			
			if (m_wvals.GetCount()) {
				//Where Bedingung, Element finden
				BOOL found = false;
				POSITION p = pdoc->myitems.GetHeadPosition();
				while(p) {
					CItem* pi = pdoc->myitems.GetAt(p);
					// Alle WHERE Bedingunge per AND verknüpfen und testen!
					BOOL check = TRUE;
					POSITION p_wvals = m_wvals.GetHeadPosition();
					POSITION p_wcols = m_wcols.GetHeadPosition();
					while (p_wvals && check) {
						// alle AND Bedingungen 
						CString col = m_wcols.GetAt(p_wcols);
						CString val = m_wvals.GetAt(p_wvals);
						CString x = pi->GetDataByDBName(col);
						check = (check && ( x == val));
						m_wcols.GetNext(p_wcols);
						m_wvals.GetNext(p_wvals);
					}
					if (check) {
						found = TRUE;
						POSITION delpos = p;
						pdoc->myitems.GetNext(p);

						// kein delete, da dieses auf dem Server schon erfolgt ist
						pdoc->myitems.RemoveAt(delpos);

						// update TODO: (noch nicht optimal)
						POSITION pos = pdoc->mypages.GetHeadPosition();
						while (pos) {
							CPage *page = pdoc->mypages.GetAt(pos);
							ASSERT(page);
							if ((CString)page->GetIdNr() == (CString)pi->GetPageRef()) {
								pdoc->init_walkObj_pages();
								pdoc->init_walkObj_items();
								pdoc->walkObj(page);
								break;
							}
							pdoc->mypages.GetNext(pos);
						}
					} else 
						pdoc->myitems.GetNext(p);
				}
				if (!found) {
					if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");
					else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
					return FALSE; 
				}
			}
		}
	return TRUE;
}

//Nur Update realisiert
BOOL SQLtoDataObj::SubItem( int type, CString sql) 
{
	if (type == QT_UPDATE) {
			CSubItem* pi;
			if (pdoc->myitems.IsEmpty()) return FALSE;
			
			if (m_wvals.GetCount()) {
				//Where Bedingung, Element finden
				BOOL found = false;
				POSITION p = pdoc->mysubitems.GetHeadPosition();
				while(p) {
					pi = pdoc->mysubitems.GetAt(p);
					// Alle WHERE Bedingunge per AND verknüpfen und testen!
					BOOL check = TRUE;
					POSITION p_wvals = m_wvals.GetHeadPosition();
					POSITION p_wcols = m_wcols.GetHeadPosition();
					while (p_wvals && check) {
						// alle AND Bedingungen 
						CString col = m_wcols.GetAt(p_wcols);
						CString val = m_wvals.GetAt(p_wvals);
						check = (check && (pi->GetDatabyDBName(col) == val));
						m_wcols.GetNext(p_wcols);
						m_wvals.GetNext(p_wvals);
					}
					if (check) { // Item updaten
						found  = true;
						POSITION pc = m_cols.GetHeadPosition();
						POSITION pv = m_vals.GetHeadPosition();
						while(pc) {
							CString col = m_cols.GetAt(pc);
							CString val = m_vals.GetAt(pv);
							pi->SetDatabyDBName(col,val);			
							m_cols.GetNext(pc);
							m_cols.GetNext(pv);
						}
					}
					pdoc->mysubitems.GetNext(p);
				}
				if (!found) {
					if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");
					else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
					return FALSE;
				}
			}
		} 
	return TRUE;
}


// Funktion dient nur zur Sichtbarschaltung, Parameter werden
// ansonsten nicht ausgewertet
BOOL SQLtoDataObj::ItemEx( int type, CString sql) {
	if (pdoc->myitems.IsEmpty()) return FALSE;

	// die ItemEx Objekte existiern schon, wenn Item exisiert
	// INSERT INTO ISCAT (ITEMID, SCID, ... ) VALUES ('XXX',3, ...)
    if (type == QT_INSERT)  {
        //Element finden
 		CString itemid = SQLGetValByColName(CN_ARTIKEL);
		if (itemid.IsEmpty()) return FALSE;

		int scid = atoi(SQLGetValByColName(CN_ITEMEX_SCID));

		BOOL found = false;
		POSITION p = pdoc->myitems.GetHeadPosition();
		while(p) {
			CItem* pi = pdoc->myitems.GetAt(p);
			if (itemid == pi->GetIdNr()) {
				// Subktalog finden
				CItemEx* itex = pi->itemexroot;
				while (itex) 
				{
					if (itex->subcatid == scid)
					{
						CString idescription = SQLGetValByColName("idescription");
						itex->SetDatabyDBName("idescription",idescription);
						CString xdtemplate = SQLGetValByColName("xdtemplate");
						itex->SetDatabyDBName("xdtemplate",xdtemplate);
						CString xddescription = SQLGetValByColName("xddescription");
						itex->SetDatabyDBName("xddescription",xddescription);
						
						if (idescription.GetLength() || xddescription.GetLength() || xdtemplate.GetLength())
							itex->Setmodified(TRUE);
						
						itex->hidden = FALSE;

						break;
					}
					itex = itex->next;
				}
			}
			pdoc->myitems.GetNext(p);
		}
		return TRUE;
	}
	if (type == QT_UPDATE) {
        //Element finden
 		CString itemid = SQLGetWValByWColName(CN_ARTIKEL);
		if (itemid.IsEmpty()) return FALSE;

		int scid = atoi(SQLGetWValByWColName(CN_ITEMEX_SCID));

		BOOL found = false;
		POSITION p = pdoc->myitems.GetHeadPosition();
		while(p) {
			CItem* pi = pdoc->myitems.GetAt(p);
			if (itemid == pi->GetIdNr()) {
				// Subktalog finden
				CItemEx* itex = pi->itemexroot;
				while (itex) {
					if (itex->subcatid == scid)
					{
						found = true;
						POSITION pc = m_cols.GetHeadPosition();
						POSITION pv = m_vals.GetHeadPosition();
						while(pc) {
							CString col = m_cols.GetAt(pc);
							CString val = m_vals.GetAt(pv);
							itex->SetDatabyDBName(col,val);
							m_cols.GetNext(pc);
							m_vals.GetNext(pv);
						}
						break;
					}
					itex = itex->next;
				}
			}
			pdoc->myitems.GetNext(p);

		}
		return found;
	}
	return FALSE;
}

BOOL SQLtoDataObj::Order(int type, CString sql) {
	if (m_wvals.GetCount() != 1) {
		if ((type == QT_UPDATE) || (type == QT_INSERT)) {
			if (m_pLog) m_pLog->AddTail("Fehler in der WHERE-Bedingung");
			pdoc->m_shop.myMsgBox("ORDER: Fehler WHERE Bedingung!");
			return FALSE;
		}
	}
	
	if (pdoc->mystats.IsEmpty()) return FALSE;
	CStatObj *s = pdoc->mystats.GetHead();

	// QT_INSERT durch Einlesen der Bestellungen
	if (type == QT_UPDATE) {
		COrderItem *oi;
		//Where Bedingung, Element finden
		BOOL found = false;
		POSITION p = s->myorders.GetHeadPosition();
		while(p) { // nur Bestellnummer als Primäschlüssel
			oi = s->myorders.GetAt(p);
			if (oi->GetOrderNr() ==  atoi(m_wvals.GetHead())) {
				found  = true; break;
			}
			s->myorders.GetNext(p);
		}
		if (!found) {
			if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");
			else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
			return FALSE;
		}
		POSITION pc = m_cols.GetHeadPosition();
		POSITION pv = m_vals.GetHeadPosition();
		while(pc) {
			CString col = m_cols.GetAt(pc);
			CString val = m_vals.GetAt(pv);
			oi->SetDatabyDBName(col,val);
			m_cols.GetNext(pc);
			m_cols.GetNext(pv);
		}
	}
	if (type == QT_DELETE) {
		COrderItem *oi;
		//Where Bedingung, Element finden
		BOOL found = false;
		POSITION delpos = s->myorders.GetHeadPosition();
		while(delpos) {
			oi = s->myorders.GetAt(delpos);
			if (oi->GetOrderNr() ==  atoi(m_wvals.GetHead())) {
				found  = true; break;
			}
			s->myorders.GetNext(delpos);
		}
		if (!found) {
			if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");
			else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
			return FALSE;
		}
		// kein delete, da dieses auf dem Server schon erfolgt ist
		oi->mylist.RemoveAll(); // Artikelpositionen löschen, die sind so oder so verloren, auch wenn delete from oitems nicht ausgeführt werden
		s->myorders.RemoveAt(delpos); // Bestellung löschen
	} else if (type == QT_ALTER) {
		// Nur eine Änderung pro Statement...
		CString col = m_cols.GetHead();
		CString type = m_vals.GetHead();

		{ // Prüfen, ob Feldname gültig
			BOOL bNameErr = FALSE;
			if (!col.GetLength()) { bNameErr = TRUE; }
			if (!bNameErr) {
				if (isdigit(col[0])) { bNameErr = TRUE; }
				if (!bNameErr) {
					for (int n = 0; (n < col.GetLength()); ++n) {
						if (!isalnum(col[n])) { bNameErr = TRUE; break; }
					}
				}
			}
			if (bNameErr) {
				if (m_pLog) m_pLog->AddTail("Feldname ungültig");	
				else pdoc->m_shop.myMsgBox("Feldname ungültig\n" + sql ,MB_ICONEXCLAMATION);
				return FALSE;	
			}
			col.MakeUpper();
		}
        
		{ // Prüfen, ob Feldtyp gültig
			// Gültig: TEXT
			if (type != "TEXT") {
				if (m_pLog) m_pLog->AddTail("Feldtyp ungültig");	
				else pdoc->m_shop.myMsgBox("Feldtyp ungültig\n" + sql ,MB_ICONEXCLAMATION);
				return FALSE;
			}
		}

		{ // Prüfen, ob Feld schon existiert
			if (!CCatAttribName::UniqueBDName(col)) {
				//AfxMessageBox("Der Name des Feldes (Identifier) muss eindeutig sein\nEr darf auch nicht bei den übrigen benutzerdef. Feldern definiert sein)\n");
				if (m_pLog) m_pLog->AddTail("Feld existiert schon");	
				else pdoc->m_shop.myMsgBox("Feld existiert schon" + sql ,MB_ICONEXCLAMATION);
				return FALSE;
			}
		}


		// Alles gut :) Feld anlegen
		CCatAttribName * an = new CCatAttribName();
		an->name = col;
		an->use_in_subitems = FALSE;
		
		// Gültig: TEXT
		if (type == "TEXT") { an->datatype = CCatAttribName::BDD_TEXTNUM; }
		
		COrderList::extra_attrib_name.AddTail(an);

		// Auch bei den Auftragsdaten berücksichtigen
		if (! pdoc->mystats.IsEmpty()) {
			CStatObj* stat = pdoc->mystats.GetTail();
			if (stat) {
				POSITION p = stat->myorders.GetHeadPosition();
				while(p) {
					COrderItem *oi = stat->myorders.GetAt(p);
					POSITION pos = oi->mylist.GetHeadPosition();
					while(pos) {
						COrderList *op = oi->mylist.GetAt(pos);
						CCatAttribData *ad = new CCatAttribData(an);
						ad->np = an; //Verweis auf namen merken
						op->extra_attrib_data.AddTail(ad);
						oi->mylist.GetNext(pos);
					}
					oi->mylist.GetNext(p);
				}
			}
		}

		// Flags für DB-Struktur-Änderungen setzen
		pdoc->m_shop.setDatenbankschema_veraendert(TRUE, DB_STRUCT_CHANGE_USERDEFFIELDS);
	}
	return TRUE;
}

BOOL SQLtoDataObj::Oitem(int type, CString sql) {
	if ((type == QT_ALTER) || (type == QT_INSERT)) {
		// Gibts (noch) nicht
		if (m_pLog) m_pLog->AddTail("Operation für OITEMS nicht unterstützt");
		else pdoc->m_shop.myMsgBox("Operation für OITEMS nicht unterstützt\n" + sql ,MB_ICONEXCLAMATION);
		return FALSE;
	}
	
	if (pdoc->mystats.IsEmpty()) return FALSE;
	CStatObj *s = pdoc->mystats.GetHead();

	if (type == QT_DELETE) {
		COrderItem *oi;
		//Where Bedingung, Element finden

		CString strOrdernr = "";
		{ // ORDERNR suchen und entfernen, da keine Eigenschaft ordernr in COrderList
			POSITION pc = m_wcols.GetHeadPosition();
			POSITION pv = m_wvals.GetHeadPosition();

			while(pc) {
				CString col = m_wcols.GetAt(pc);
				if (col == "ORDERNR")
				{
					CString val = m_wvals.GetAt(pv);;
					m_wcols.RemoveAt(pc);
					m_wvals.RemoveAt(pv);
					strOrdernr = val;
					break;
				}
				m_wcols.GetNext(pc);
				m_wvals.GetNext(pv);
			}
		}
		
		/******** Bestellung suchen ********/
		BOOL found = false;
		POSITION delpos = s->myorders.GetHeadPosition();
		while(delpos) {
			oi = s->myorders.GetAt(delpos);
			if (oi->GetOrderNr() ==  atoi(strOrdernr)) {
				found  = true; break;
			}
			s->myorders.GetNext(delpos);
		}
		if (!found) {
//			if (m_pLog) m_pLog->AddTail("Es konnte keine passende Bestellung gefunden werden");
//			else pdoc->m_shop.myMsgBox("Es konnte keine passende Bestellung gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
//			return FALSE;

			return TRUE; // sind schon gelöscht !
		}
		
		/******** Bestellposition suchen ********/
		found = false;
		COrderListList* pOItems = &oi->mylist;
		delpos = pOItems->GetHeadPosition();
		while (delpos) {
			COrderList* pOitem = pOItems->GetAt(delpos);
			if (CheckWs_AND(pOitem)) {
				// Passende Bestellposition gefunden
				pOItems->RemoveAt(delpos);
				found = true;
				break;
			}
			pOItems->GetNext(delpos);
		}
		if (!found) {
			if (m_pLog) m_pLog->AddTail("Es konnte keine passende Bestellposition gefunden werden");
			else pdoc->m_shop.myMsgBox("Es konnte keine passende Bestellposition gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
			return FALSE;
		}
	} else if (type == QT_UPDATE) {
		COrderItem *oi;
		//Where Bedingung, Element finden

		CString strOrdernr = "";
		{ // ORDERNR suchen und entfernen, da keine Eigenschaft ordernr in COrderList
			POSITION pc = m_wcols.GetHeadPosition();
			POSITION pv = m_wvals.GetHeadPosition();

			while(pc) {
				CString col = m_wcols.GetAt(pc);
				if (col == "ORDERNR")
				{
					CString val = m_wvals.GetAt(pv);;
					m_wcols.RemoveAt(pc);
					m_wvals.RemoveAt(pv);
					strOrdernr = val;
					break;
				}
				m_wcols.GetNext(pc);
				m_wvals.GetNext(pv);
			}
		}
		
		/******** Bestellung suchen ********/
		BOOL found = false;
		POSITION pos = s->myorders.GetHeadPosition();
		while(pos) {
			oi = s->myorders.GetAt(pos);
			if (oi->GetOrderNr() ==  atoi(strOrdernr)) {
				found  = true; break;
			}
			s->myorders.GetNext(pos);
		}
		if (!found) {
			if (m_pLog) m_pLog->AddTail("Es konnte keine passende Bestellung gefunden werden");
			else pdoc->m_shop.myMsgBox("Es konnte keine passende Bestellung gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
			return FALSE;
		}
		
		/******** Bestellposition suchen ********/
		found = false;
		COrderListList* pOItems = &oi->mylist;
		pos = pOItems->GetHeadPosition();
		while (pos) {
			COrderList* pOitem = pOItems->GetAt(pos);
			if (CheckWs_AND(pOitem)) {
				// Passende Bestellposition gefunden
				//pOItems->RemoveAt(pos);
				POSITION pc = m_cols.GetHeadPosition();
				POSITION pv = m_vals.GetHeadPosition();
				while(pc) {
					CString col = m_cols.GetAt(pc);
					CString val = m_vals.GetAt(pv);
					pOitem->SetDatabyDBName(col,val);			
					m_cols.GetNext(pc);
					m_cols.GetNext(pv);
				}
				found = true;
				break;
			}
			pOItems->GetNext(pos);
		}
		if (!found) {
			if (m_pLog) m_pLog->AddTail("Es konnte keine passende Bestellposition gefunden werden");
			else pdoc->m_shop.myMsgBox("Es konnte keine passende Bestellposition gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
			return FALSE;
		}
	}
	return TRUE;
}

BOOL SQLtoDataObj::Usr( int type, CString sql) {
	if (type == QT_INSERT) {
		// User schon vorhanden? Dann Update ausführen
		// Suche KUNDENNR, wenn gefunden aus cols/vals löschen...
		CString kundennr = SQLGetValByColName("KUNDENNR", TRUE);
		
		// SC muss eindeutig sein (Name+Lang) oder darf gar nicht vorkommen.
		CString scname = SQLGetValByColName("SCNAME", TRUE);
		CString sclang = SQLGetValByColName("SCLANG", TRUE);
		if (!scname.IsEmpty() || !sclang.IsEmpty()) {
			CSubCatalog* pSC = GetSubcatByNameLang(scname, sclang);
			if (!pSC) {
				if (m_pLog) m_pLog->AddTail("Subkatalog nicht gefunden!\nWert wird nicht gesetzt.");
				pdoc->m_shop.myMsgBox("Subkatalog nicht gefunden!\nWert wird nicht gesetzt.\n" + sql ,MB_ICONEXCLAMATION);
				return FALSE; 
			}
			m_cols.AddTail(CN_SUBCATID);
			CString _sc; _sc.Format("%d", pSC->subcatid);
			m_vals.AddTail(_sc);
		}

		BOOL bUnique = TRUE;
		POSITION pospage = pdoc->myuserlist.GetHeadPosition();
		while (pospage)
		{
			// User suchen
			CUserData* p = pdoc->myuserlist.GetAt(pospage);
			if ((CString)p->GetIdNr() == kundennr) 
			{
				// Gefunden
				type = QT_UPDATE;
				bUnique = FALSE;
				break;
			}
			pdoc->myuserlist.GetNext(pospage);
		}
		if (!bUnique) 
		{	// Wenn Seite gefunden wurde wird der Primärschlüssel
			// als WHERE Bedingung benutzt!
			m_wcols.AddHead("KUNDENNR");
			m_wvals.AddHead(kundennr);
			if (m_pLog) m_pLog->AddTail("Vorhandener Kunde wird aktualisiert");
		} else {
			// Ansonsten wieder in einzutragende Werte eintragen
			m_cols.AddHead("KUNDENNR");
			m_vals.AddHead(kundennr);
		
			CUserData *p  =	 new CUserData();		

			POSITION pc = m_cols.GetHeadPosition();
			POSITION pv = m_vals.GetHeadPosition();

			while(pc) {
				CString col = m_cols.GetAt(pc);
				CString val = m_vals.GetAt(pv);
				p->SetDatabyDBName(col,val);
				m_cols.GetNext(pc);
				m_cols.GetNext(pv);
			}

			pdoc->myuserlist.AddTail(p);
			return TRUE;
		}

	} 
	if (type == QT_UPDATE) {
			
		if (pdoc->myuserlist.IsEmpty()) 
		{
			if (m_pLog) m_pLog->AddTail("Keine Kunden eingetragen");	
			return FALSE;
		}
		
		if (m_wvals.GetCount()) {
			//Where Bedingung, Element finden
			BOOL found = false;
			POSITION p = pdoc->myuserlist.GetHeadPosition();
			while(p) {
				CUserData* pu = pdoc->myuserlist.GetAt(p);
				// Alle WHERE Bedingunge per AND verknüpfen und testen!
				BOOL check = CheckWs_AND(pu);
				if (check) {
					// SC muss eindeutig sein (Name+Lang) oder darf gar nicht vorkommen.
					CString scname = SQLGetValByColName("SCNAME", TRUE);
					CString sclang = SQLGetValByColName("SCLANG", TRUE);
					if (!scname.IsEmpty() && !sclang.IsEmpty()) {
						CSubCatalog* pSC = GetSubcatByNameLang(scname, sclang);
						if (!pSC) {
							if (m_pLog) m_pLog->AddTail("Subkatalog nicht gefunden!\nWert wird nicht gesetzt.");
							pdoc->m_shop.myMsgBox("Subkatalog nicht gefunden!\nWert wird nicht gesetzt.\n" + sql ,MB_ICONEXCLAMATION);
							return FALSE; // TODO: Fehlermeldung
						}
						m_cols.AddTail(CN_SUBCATID);
						CString _sc; _sc.Format("%d", pSC->subcatid);
						m_vals.AddTail(_sc);
					}

					found  = true;
					POSITION pc = m_cols.GetHeadPosition();
					POSITION pv = m_vals.GetHeadPosition();
					while(pc) {
						CString col = m_cols.GetAt(pc);
						CString val = m_vals.GetAt(pv);
						pu->SetDatabyDBName(col,val);			
						m_cols.GetNext(pc);
						m_cols.GetNext(pv);
					}
				}
				pdoc->myuserlist.GetNext(p);
			}
			if (!found) {
				if (m_pLog) m_pLog->AddTail("Kunde nicht gefunden!\n");
				pdoc->m_shop.myMsgBox("Kunde nicht gefunden!\n" + sql ,MB_ICONEXCLAMATION);
				return FALSE;
			}
		}
	} else if (type == QT_DELETE) {
		if (pdoc->myuserlist.IsEmpty()) 
		{
			if (m_pLog) m_pLog->AddTail("Keine Kunden eingetragen");	
			return FALSE;
		}
		
		if (m_wvals.GetCount()) {
			//Where Bedingung, Element finden
			BOOL found = false;
			POSITION p = pdoc->myuserlist.GetHeadPosition();
			while(p) {
				CUserData* pu = pdoc->myuserlist.GetAt(p);
				// Alle WHERE Bedingungen per AND verknüpfen und testen!
				BOOL check = CheckWs_AND(pu);
				if (check) {
					found = TRUE;
					POSITION delpos = p;
					pdoc->myuserlist.GetNext(p);

					// kein delete, da dieses auf dem Server schon erfolgt ist
					pdoc->myuserlist.RemoveAt(delpos);

				} else 
					pdoc->myuserlist.GetNext(p);
			}
			if (!found) {
				if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");	
				else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
				return FALSE; 
			}
		}
	} else if (type == QT_ALTER) {
		// Nur eine Änderung pro Statement...
		CString col = m_cols.GetHead();
		CString type = m_vals.GetHead();

		{ // Prüfen, ob Feldname gültig
			BOOL bNameErr = FALSE;
			if (!col.GetLength()) { bNameErr = TRUE; }
			if (!bNameErr) {
				if (isdigit(col[0])) { bNameErr = TRUE; }
				if (!bNameErr) {
					for (int n = 0; (n < col.GetLength()); ++n) {
						if (!isalnum(col[n])) { bNameErr = TRUE; break; }
					}
				}
			}
			if (bNameErr) {
				if (m_pLog) m_pLog->AddTail("Feldname ungültig");	
				else pdoc->m_shop.myMsgBox("Feldname ungültig\n" + sql ,MB_ICONEXCLAMATION);
				return FALSE;	
			}
			col.MakeUpper();
		}
        
		{ // Prüfen, ob Feldtyp gültig
			// Gültig: TEXT|DATE|FPIC|FTEMPL|FMEDIA|LONGTEXT
			if ((type != "TEXT") && (type != "DATE") && (type != "FPIC") && (type != "FTEMPL") && 
				(type != "FMEDIA") && (type != "LONGTEXT")) {
				if (m_pLog) m_pLog->AddTail("Feldtyp ungültig");	
				else pdoc->m_shop.myMsgBox("Feldtyp ungültig\n" + sql ,MB_ICONEXCLAMATION);
				return FALSE;
			}
		}

		{ // Prüfen, ob Feld schon existiert
			POSITION np = CUserData::extra_attrib_name.GetHeadPosition();
			while(np) {
 				CCatAttribName *ac = CUserData::extra_attrib_name.GetAt(np); 
				if (col == ac->name) {
					if (m_pLog) m_pLog->AddTail("Feld existiert schon");	
					else pdoc->m_shop.myMsgBox("Feld existiert schon\n" + sql ,MB_ICONEXCLAMATION);
					return FALSE;	
				}
				CUserData::extra_attrib_name.GetNext(np);
			}
		}


		// Alles gut :) Feld anlegen
		CCatAttribName * an = new CCatAttribName();
		an->name = col;
		an->use_in_subitems = FALSE;
		// Gültig: TEXT|DATE|FPIC|FTEMPL|FMEDIA|LONGTEXT
		if (type == "TEXT") { an->datatype = CCatAttribName::BDD_TEXTNUM; }
		else if (type == "DATE") { an->datatype = CCatAttribName::BDD_DATE; }
		else if (type == "FPIC") { an->datatype = CCatAttribName::BDD_FILEIMG; }
		else if (type == "FTEMPL") { an->datatype = CCatAttribName::BDD_FILEHTML; }
		else if (type == "FMEDIA") { an->datatype = CCatAttribName::BDD_FILEMEDIA; }
		else if (type == "LONGTEXT") { an->datatype = CCatAttribName::BDD_TEXTLONG; }

		CUserData::extra_attrib_name.AddTail(an);

		// Existierende User anpassen	    
		POSITION p = pdoc->myuserlist.GetHeadPosition();
		while(p) {
			CUserData *it = pdoc->myuserlist.GetAt(p);
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an; //Verweis auf namen merken
			it->extra_attrib_data.AddTail(ad);
			pdoc->myuserlist.GetNext(p);
		}

		// Auch bei den Auftragsdaten berücksichtigen
		if (! pdoc->mystats.IsEmpty()) {
			CStatObj* stat = pdoc->mystats.GetTail();
			if (stat) {
				p = stat->myorders.GetHeadPosition();
				while(p) {
					COrderItem *oi = stat->myorders.GetAt(p);
					CCatAttribData *ad = new CCatAttribData(an);
					ad->np = an; //Verweis auf namen merken
					oi->extra_attrib_data_user.AddTail(ad);
					stat->myorders.GetNext(p);
				}
			}
		}

		// Flags für DB-Struktur-Änderungen setzen
		pdoc->m_shop.setDatenbankschema_veraendert(TRUE, DB_STRUCT_CHANGE_USERDEFFIELDS);
	}
	return TRUE;
}

BOOL SQLtoDataObj::Page( int type, CString sql) {
	if (type == QT_INSERT) {
		// Seite schon vorhanden? Dann Update ausführen
		// Suche PGID, wenn gefunden aus cols/vals löschen...
		CString pgid = SQLGetValByColName("PGID", TRUE);
		BOOL bUnique = TRUE;
		POSITION pospage = pdoc->mypages.GetHeadPosition();
		while (pospage)
		{
			// Page suchen
			CPage* p = pdoc->mypages.GetAt(pospage);
			if ((CString)p->GetIdNr() == pgid) 
			{
				// Gefunden
				type = QT_UPDATE;
				bUnique = FALSE;
				break;
			}
			pdoc->mypages.GetNext(pospage);
		}
		if (!bUnique) 
		{	// Wenn Seite gefunden wurde wird der Primärschlüssel
			// als WHERE Bedingung benutzt!
			m_wcols.AddHead("PGID");
			m_wvals.AddHead(pgid);
			if (m_pLog) m_pLog->AddTail("Vorhandene Seite wird aktualisiert");
		} else {
			// Ansonsten wieder in einzutragende Werte eintragen
			m_cols.AddHead("PGID");
			m_vals.AddHead(pgid);
		
			// Falls INSERT PAGE durch Modulinstallation aufgerufen wurde
			// wird die Seite in ALLEN Subkatalogen deaktiviert!
			// Die Aktivierung der zum Modul gehörenden CPageEx wird später explizit 
			// durch das Modul durchgeführt (UPDATE PSCAT SET ...) oder Kunde muss eh 
			// die Seiten manuell sichtbar schalten (zb Kundenkonto-Modul)
			BOOL bForceHiddenInSubcats = FALSE;
			if (m_calledBy == CalledBy::modulinstallation) {
				bForceHiddenInSubcats = TRUE;
			}
			CPage *p = new CPage(&pdoc->mysubcatalogs, 1, bForceHiddenInSubcats);
			
			POSITION pc = m_cols.GetHeadPosition();
			POSITION pv = m_vals.GetHeadPosition();

			while(pc) {
				CString col = m_cols.GetAt(pc);
				CString val = m_vals.GetAt(pv);
				p->SetDatabyDBName(col,val);
				m_cols.GetNext(pc);
				m_cols.GetNext(pv);
			}
			
			pdoc->mypages.AddTail(p);
			return TRUE;
		}
	}
	// Erster Parameter im SQL muss die PGID sein!
	if (type == QT_UPDATE) {
		// Page nur über Primärschlüssel PGID auswählen!
		if (m_wvals.GetCount() != 1) {
			if (m_pLog) m_pLog->AddTail("Fehler WHERE Bedingung");
			else pdoc->m_shop.myMsgBox("PAGE: Fehler WHERE Bedingung!");
			return FALSE;
		}

		CPage *p;
		//Where Bedingung, Element finden
		BOOL found = false;
		POSITION pos = pdoc->mypages.GetHeadPosition();
		while(pos) {
			p = pdoc->mypages.GetAt(pos);
			// Primärschlüssel (PGID) prüfen
			if (strcmp(p->GetIdNr(), m_wvals.GetHead()) == 0) {
				found  = true; break;
			}
			pdoc->mypages.GetNext(pos);
		}
		if (!found) {
			if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");
			else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
			return FALSE;
		}
		// Neue Werte setzen
		POSITION pc = m_cols.GetHeadPosition();
		POSITION pv = m_vals.GetHeadPosition();
		while(pc) {
			CString col = m_cols.GetAt(pc);
			CString val = m_vals.GetAt(pv);
			p->SetDatabyDBName(col,val);
			m_cols.GetNext(pc);
			m_cols.GetNext(pv);
		}
	}
	if (type == QT_DELETE) {
		//AfxMessageBox("DELETE PAGE nicht implementiert!");
		if (pdoc->mypages.IsEmpty()) 
		{
			if (m_pLog) m_pLog->AddTail("Keine Seiten angelegt");
			return FALSE;
		}
			
		if (m_wvals.GetCount()) 
		{
			//Where Bedingung, Element finden
			BOOL found = false;
			POSITION p = pdoc->mypages.GetHeadPosition();
			while(p) 
			{
				CPage* page = pdoc->mypages.GetAt(p);
                				
				// Alle WHERE Bedingunge per AND verknüpfen und testen!
				BOOL check = CheckWs_AND(page);
				if (check) 
				{
					found = TRUE;
					POSITION delpos = p;
					pdoc->mypages.GetNext(p);
					pdoc->mypages.RemoveAt(delpos);
				} else {
					pdoc->mypages.GetNext(p);
				}
			}
			if (!found) {
				if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");
				else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
				return FALSE;
			}
		}
		
	}
	return TRUE;
}

BOOL SQLtoDataObj::PageEx(int type, CString sql) {
	if (type == QT_UPDATE) {
		// CPageEx über pgid und subcatname suchen
		CString pgid   = SQLGetWValByWColName("PGID");
		CString scname = SQLGetWValByWColName("SCNAME");
		CString sclang = SQLGetWValByWColName("SCLANG");
		
		CSubCatalog* scat = GetSubcatByNameLang(scname, sclang);
		if (!scat) { // Subcat nicht vorhanden
			if (m_pLog) m_pLog->AddTail("Subkatalog: " + scname + "\nSprache: " + sclang + "\nnicht gefunden!\n" + sql);
			pdoc->m_shop.myMsgBox("Subkatalog: " + scname + "\nSprache: " + sclang + "\nnicht gefunden!\n" + sql);
			return FALSE;
		}

		int scid = scat->subcatid;
		CPageEx* pToEdit = NULL;
		POSITION pospage = pdoc->mypages.GetHeadPosition();
		CPage* p = NULL;
		while (pospage)
		{
			// Page suchen
			p = pdoc->mypages.GetAt(pospage);
			if ((CString)p->GetIdNr() == pgid) 
			{
				// Gefunden
				// Suche nun die zum akt. SC gehörende CPageEx...
				CPageEx* pext = p->pageexroot;
				while (pext) 
				{
					TRACE(".%d\n", pext->subcatid);
					if (pext->subcatid == scid)
					{
						pToEdit = pext;
						break;
					}
					pext = pext->next;
				}
				if (pToEdit) break;
			}
			pdoc->mypages.GetNext(pospage);
		}
		if (!pToEdit)
		{
			if (m_pLog) m_pLog->AddTail("Seite " + pgid + " nicht gefunden!\n" + sql);
			pdoc->m_shop.myMsgBox("Seite " + pgid + " nicht gefunden!\n" + sql);
			return FALSE;
		}
		// Mögliche bearbeitbare Werte...
		// HIDDEN
		// DESCR
		// TEMPL
		// TEMPL2
		// TITLE
		POSITION pc = m_cols.GetHeadPosition();
		POSITION pv = m_vals.GetHeadPosition();
		// Update durchführen
		while(pc) {
			CString col = m_cols.GetAt(pc);
			CString val = m_vals.GetAt(pv);
			pToEdit->SetDatabyDBName(col,val);
			m_cols.GetNext(pc);
			m_cols.GetNext(pv);
		}
		return TRUE;
	} else {
		if (m_pLog) m_pLog->AddTail("Operation: " + sql + "nicht unterstützt!");
		else pdoc->m_shop.myMsgBox("Operation\n" + sql + "\nnicht unterstützt!");
		return FALSE;
	}
	return TRUE;
}

// Beispielstatements
//	Q, 0, INSERT INTO EXTFILES (FILE) VALUES ('subdir/test.jpg')
//	Q, 0, DELETE FROM EXTFILES WHERE FILE = 'subdir/test.jpg'
BOOL SQLtoDataObj::Extfiles( int type, CString sql) {
	// Nur INSERT / DELETE sinnvoll...
	if (type == QT_DELETE) 
	{
		if (pdoc->myextfiles.IsEmpty()) 
		{
			if (m_pLog) m_pLog->AddTail("Zusätzliche Dateien leer");
			return FALSE;
		}
		// Genau eine Bedingung (Primärschlüssel FILE)
		if (m_wvals.GetCount() == 1) 
		{
			BOOL found = CExtFileObj::RemoveExtFile(m_wvals.GetHead());
			if (!found) {
				if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");
				else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
				return FALSE;
			} else {
				return TRUE;
			}
		}
	} else if (type == QT_INSERT) 
	{	
		CString col = m_cols.GetHead();
		CString filename = m_vals.GetHead();

		POSITION pos = pdoc->myextfiles.GetHeadPosition();
		while (pos)
		{
			CExtFileObj* obj = pdoc->myextfiles.GetAt(pos);
			// Wenn Eintrag schon vorhanden -> abbrechen
			if (obj->GetFile() == filename) 
			{
				if (m_pLog) m_pLog->AddTail("Datei schon eingetragen");	
				return FALSE;
			}
			pdoc->myextfiles.GetNext(pos);
		}

		// Neue externe Datei einfügen
		CExtFileObj *p = new CExtFileObj();
		p->SetFile(filename);
		pdoc->myextfiles.AddTail(p);

		return TRUE;
	}
	return FALSE;
}

// Beispiel
//	Q,0, INSERT INTO SUBCATS (NAME) VALUES ('scatname')
//	Q,0, INSERT INTO SUBCATS (NAME, HIDEPAGES) VALUES ('scatname', 1)
BOOL SQLtoDataObj::Subcats(int type, CString sql) {
	// Nur INSERT sinnvoll...
	if (type == QT_INSERT) {
		CString name = "";
		CString lang = "";					// default -> wird später auf "deutsch" gesetzt
		BOOL auto_hide_page = FALSE;		// default
		BOOL auto_activate_item = FALSE;	// default
		BOOL auto_activate_page = FALSE;	// default
		BOOL inithideall = FALSE;			// default
		POSITION p1, p2;
		p1 = m_cols.GetHeadPosition();
		p2 = m_vals.GetHeadPosition();
		while (p1) 
		{	// Params des SKats setzen, alles ausser Name optional
			CString c = m_cols.GetAt(p1);
			if (!c.CompareNoCase("NAME")) { name = m_vals.GetAt(p2); }
			else if (!c.CompareNoCase("LANG")) { lang = m_vals.GetAt(p2);}
			else if (!c.CompareNoCase("HIDEPAGES")) { auto_hide_page = atoi(m_vals.GetAt(p2));}
			else if (!c.CompareNoCase("ACTIVATEITEMS")) { auto_activate_item = atoi(m_vals.GetAt(p2));}
			else if (!c.CompareNoCase("ACTIVATEPAGES")) { auto_activate_page = atoi(m_vals.GetAt(p2));}
			else if (!c.CompareNoCase("INITHIDEALL"))   { inithideall = atoi(m_vals.GetAt(p2));}
			m_cols.GetNext(p1);
			m_vals.GetNext(p2);
		}
		// Name MUSS gesetzt sein!
		if (name.IsEmpty() || lang.IsEmpty()) {
			if (m_pLog) m_pLog->AddTail("Subkatalogname und Sprache dürfen nicht leer sein!\n" + sql);
			else pdoc->m_shop.myMsgBox("Subkatalogname und Sprache dürfen nicht leer sein!\n" + sql);
			return FALSE;
		} else {
			if (!pdoc->SubkatNeu(0, name, lang, auto_activate_item, 
				auto_activate_page, auto_hide_page, inithideall))
			{
				if (m_pLog) m_pLog->AddTail("Subkatalog konnte nicht angelegt werden!");
				return FALSE;
			} else return TRUE;
		}
	} 
	// Nur INSERT sinnvoll...
	if (m_pLog) m_pLog->AddTail("Operation: " + sql + "nicht unterstützt!");
	else pdoc->m_shop.myMsgBox("Operation\n" + sql + "\nnicht unterstützt!");
	return FALSE;
}


CString SQLtoDataObj::SQLGetValByColName(CString name, BOOL bDelete)
{
	if (!m_cols.Find(name)) return "";

	POSITION pc = m_cols.GetHeadPosition();
	POSITION pv = m_vals.GetHeadPosition();

	// TODO: INSERT PAGE auf doppelte Einträge überprüfen
	while(pc) {
		CString col = m_cols.GetAt(pc);
		if (col == name)
		{
			CString val = m_vals.GetAt(pv);;
			if (bDelete)
			{
				m_cols.RemoveAt(pc);
				m_vals.RemoveAt(pv);
			}
			return val;
		}
		m_cols.GetNext(pc);
		m_vals.GetNext(pv);
	}
	return "";
}

CString SQLtoDataObj::SQLGetWValByWColName(CString name)
{
	if (!m_wcols.Find(name)) return "";

	POSITION pc = m_wcols.GetHeadPosition();
	POSITION pv = m_wvals.GetHeadPosition();

	// TODO: INSERT PAGE auf doppelte Einträge überprüfen
	while(pc) {
		CString col = m_wcols.GetAt(pc);
		if (col == name) return m_wvals.GetAt(pv);;
		m_wcols.GetNext(pc);
		m_wvals.GetNext(pv);
	}
	return "";
}


BOOL SQLtoDataObj::Create(CString l) {
	if (! ((l[0] == 'Q') || (l[0] == 'L')) ) return FALSE;

	if (l[0] == 'L')
		l = "Q," + CUtil::xdecrypt(l.Right(l.GetLength() - 2),CUtil::GetOldLicenseKey(pdoc->m_shop.WebServer,pdoc->m_shop.LicenseKey));

	l = l.Right(l.GetLength() - 2);

	// Zeit einlesen
	int p=0;
	CString token;
	token=CUtil::GetToken(l,",",p);
	time_t t = atoi(token);
	CTime rtime(t);

	if (rtime != 0) {
		if (pdoc->mystats.IsEmpty()) return FALSE;
		CStatObj *s = pdoc->mystats.GetHead();
		// ist es ein alter Eintrag ?
		if (s->mysitems.GetCount() > 0) {
			if (rtime < (s->mysitems.GetHead())->rtime) {
				if (m_pLog) m_pLog->AddTail("Eintrag zu alt");
				return FALSE;
			}
		}
	}

	// SQL-Statement einlesen und dequoten
	token=CUtil::GetToken(l,",",p);
//  zum testen
//	token ="INSERT INTO ITEM (DESCR , PRICE , STAFM1 , STAFP1 , STAFM2 , STAFP2 , STAFM3 , STAFP3 , STAFM4 , STAFP4 , UST , GSORDERID , GSVONLADEN , AUSGESTELLT , ITEMID , PGID) VALUES ('Geschenk Gutschein' , '-1' , '0' , '0' , '1:0:1' , '1' , '1556014160' , '1' , '0' , '1650708560' , '2' , '21125' , 'Neuss (RPC)' , '23.04.2019 ' , '_GS_21125-F17KV7KE' , 1200016129)";
	pdoc->m_shop.myLogLine("SQLtoObj:",token);

	int type = ParseSQL(token);
	if (type == QT_ERROR) {
		if (m_pLog) m_pLog->AddTail("Statement konnte nicht verarbeitet werden!");
		else pdoc->m_shop.myMsgBox("Statement konnte nicht verarbeitet werden!\n" + token ,MB_ICONEXCLAMATION);
		return FALSE;
	}

	if ((type == QT_INSERT) || (type == QT_UPDATE)) {
		if (m_cols.GetCount() != m_vals.GetCount()) {
			if (m_pLog) m_pLog->AddTail("Anzahl Werte und Spalten in UPDATE oder INSERT stimmen nicht überein");
			else pdoc->m_shop.myMsgBox("Anzahl Werte und Spalten in UPDATE oder INSERT stimmen nicht überein\n" + token ,MB_ICONEXCLAMATION);
			return FALSE;
		}
	}
	if ((type == QT_DELETE) || (type == QT_UPDATE)) {
		if (m_wcols.GetCount() != m_wvals.GetCount()) {
			if (m_pLog) m_pLog->AddTail("Anzahl Werte und Spalten in WHERE stimmen nicht überein");
			else pdoc->m_shop.myMsgBox("Anzahl Werte und Spalten in WHERE stimmen nicht überein\n" + token ,MB_ICONEXCLAMATION);
			return FALSE;
		}
	}
	if (type == QT_ALTER) {
		// Nur Tabelle USR erlaubt
		if ((Tablename != CUserData::Tablename) && (Tablename != COrderItem::Tablename)) {
			if (m_pLog) m_pLog->AddTail("Ungültige Tabelle");
			else pdoc->m_shop.myMsgBox("Ungültige Tabelle\n" + token ,MB_ICONEXCLAMATION);
			return FALSE;
		}
	}


	TRACE("SQLtoDataObj::Create|%s\n", token);

	BOOL ok = FALSE;

	if (Tablename == COrderItem::Tablename) {			// ORDERS
		ok = Order( type, token);
	} else if (Tablename == COrderList::Tablename) {	// OITEMS
		ok = Oitem( type, token);
	} else if (Tablename == CItem::Tablename) {
		ok = Item( type, token);
	} else if (Tablename == CSubItem::Tablename) {
		ok = SubItem( type, token);
	} else if (Tablename == CUserData::Tablename ) {
		ok = Usr( type, token);		
	} else if (Tablename == CPage::Tablename) {
		ok = Page( type, token);
	} else if (Tablename == CExtFileObj::Tablename) {
		ok = Extfiles( type, token);
	} else if (Tablename == "SUBCATS") {
		ok = Subcats(type, token);
	} else if (Tablename == CPageEx::Tablename) {
		ok = PageEx(type, token);
	} else if (Tablename == CItemEx::Tablename) {
		ok = ItemEx(type, token);
	} else if (Tablename == CFormObj::Tablename) {
		ok = Udform(type, token);
	} else if (Tablename == CHaendlerData::Tablename) {
		ok = HaendlerData(type, token);
	} else if (CUtil::FileExists(Sourcefile) && CUtil::FileExists(Destfile)) {
		if (type == QT_APPEND) 
				ok = AppendFile(type, token);
		else if (type == QT_REMOVE) 
				ok = RemoveFile(type, token);
		else {
			if (m_pLog) m_pLog->AddTail("Unbekannte File Operation (APPEND/REMOVE)\n");
			else pdoc->m_shop.myMsgBox("Unbekannte File Operation (APPEND/REMOVE)\n" + token ,MB_ICONEXCLAMATION);
			return FALSE;	
		}
	} else {

		if (m_pLog) m_pLog->AddTail("Unbekannte Tabelle");
		else pdoc->m_shop.myMsgBox("Unbekannte Tabelle\n" + token ,MB_ICONEXCLAMATION);
		return FALSE;	
	}
	if (ok) pdoc->SetModifiedFlag();
	return ok;
}	
// SQLtoDataObj-Memberfunktionen

// INSERT INTO PAYADD (PAYID ,SID ,
// ZSCODE,NAME,FORM,CUSTACK,PRICE,PRICELIMIT,PRICEAD) VALUES (
int SQLtoDataObj::ParseSQL(CString l) {
	CString tok;
	int retval = 0; // gibt den Statemnet Type zurück
	int p=0;
	tok = l.Tokenize(" ",p);
// INSERT INTO PAYADD (PAYID ,SID ,PRICE,PRICELIMIT,PRICEAD)
// VALUES (343434,'eins','zwei', 'a', 56)
	if (!tok.CompareNoCase("INSERT")) {
		retval = QT_INSERT;
		tok = l.Tokenize(" ",p);
		if (!tok.CompareNoCase("INTO")) {
			Tablename = l.Tokenize(" (",p);
			CString colstr = l.Tokenize("()",p);
			ExtractColnames(m_cols,colstr);
			tok = l.Tokenize(" ",p);
			if (!tok.CompareNoCase("VALUES")) {
				int k = l.Find("(",p);
				tok = l.Right(l.GetLength() - k);
				ExtractValues(m_vals,tok);
			}
		}
//UPDATE ITEM SET SID=87 , PGID= '423324', PRICE= '232.32' WHERE ITEMID = 'D34_5'	
	} else if (!tok.CompareNoCase("UPDATE")) {
		retval = QT_UPDATE;
		Tablename = l.Tokenize(" ",p);
		tok = l.Tokenize(" ",p);
		if (!tok.CompareNoCase("SET")) {
			GetColValPairs(l,p,m_cols,m_vals);
			CString x = l.Right(l.GetLength()- p);
			tok = l.Tokenize(" ",p);
			if (!tok.CompareNoCase("WHERE")) {
				GetColValPairs(l,p,m_wcols,m_wvals);
			}
		}	
	} else if (!tok.CompareNoCase("DELETE")) {
		retval = QT_DELETE;
		tok = l.Tokenize(" ",p);
		if (tok.CompareNoCase("FROM") == 0) {
			Tablename = l.Tokenize(" ",p);
			tok = l.Tokenize(" ",p);
			if (!tok.CompareNoCase("WHERE")) {
				GetColValPairs(l,p,m_wcols,m_wvals);
			}
		}
	} else if (!tok.CompareNoCase("APPEND")) { // APPEND <file> TO <file>; DAtei anhängen
		retval = QT_APPEND;
		Sourcefile = l.Tokenize(" ",p);
		Sourcefile.Replace("\'","");  // Hochkommas weg
		Sourcefile = pISTOOLDOC->m_shop.m_Catalog + "\\" + Sourcefile;
		tok = l.Tokenize(" ",p);
		if (tok.CompareNoCase("TO") == 0) {
			Destfile = l.Tokenize(" ",p);
			Destfile.Replace("\'","");  // Hochkommas weg
			Destfile = pISTOOLDOC->m_shop.m_Catalog + "\\" + Destfile;
		}
	} else if (!tok.CompareNoCase("REMOVE")) { // REMOVE <file> FROM <file>; Dateienfügung entfernen anhängen
		retval = QT_REMOVE;
		Sourcefile = l.Tokenize(" ",p);
		Sourcefile.Replace("\'","");  // Hochkommas weg
		Sourcefile = pISTOOLDOC->m_shop.m_Catalog + "\\" + Sourcefile;
		tok = l.Tokenize(" ",p);
		if (tok.CompareNoCase("FROM") == 0) {
			Destfile = l.Tokenize(" ",p);
			Destfile.Replace("\'","");  // Hochkommas weg
			Destfile = pISTOOLDOC->m_shop.m_Catalog + "\\" + Destfile;
		}
	}  else if (!tok.CompareNoCase("ALTER")) { // Tabellenänderungen, zb Benutzerdef. Felder hinzufügen
		/* Format: ALTER TABLE <table> ADD <coldef> */
		/*  mit <coldef> := <name> TEXT|DATE|FPIC|FTEMPL|FMEDIA|LONGTEXT */ // USR-Tabelle
		/********* immer nur 1 coldef pro Statement erlaubt! *********/
		/********* Bisher nur Änderungen der Tabelle USR/OITEM erlaubt! *********/
		retval = QT_ALTER;
		tok = l.Tokenize(" ",p); // TABLE
		if (tok != "TABLE") { return QT_ERROR; }

		Tablename = l.Tokenize(" ",p); // Tabellenname
		tok = l.Tokenize(" ",p); // ADD
		if (tok != "ADD") { return QT_ERROR; }

		/* Auslesen der Defs */
		// m_cols beinhaltet dann: <name>
		// m_vals beinhaltet dann:	TEXT|DATE|FPIC|FTEMPL|FMEDIA|LONGTEXT	(USR)
		//							TEXT									(OITEM)
		CString col = l.Tokenize(" ", p);
		CString type = l.Tokenize(" ", p);
		if (!col.GetLength() || !type.GetLength()) { 
			// SQL-Statement nicht korrekt aufgebaut!
			return QT_ERROR; 
		}
		m_cols.AddTail(col);
		m_vals.AddTail(type);
	}
	if (pdoc->m_shop.bool_prefixenable) {
		CString pre = CUtil::GetTablePrefix(pdoc);
		Tablename.Replace(pre,"");
	}
	// Tabellenname (yyy.xxx) aus Spaltennamen entfernen
	POSITION pos = m_wcols.GetHeadPosition();
	while (pos) {
		CString s = m_wcols.GetAt(pos);
		int x = s.Find('.');
		if (x >= 0) {
			s = s.Right(s.GetLength() - x -1);
			m_wcols.SetAt(pos,s);
		}
		m_wcols.GetNext(pos);
	}

	return retval;
}

void SQLtoDataObj::GetColValPairs(CString l,int &p, CStringList &cols, CStringList &vals)
{
	CString col,val;
	BOOL next = true;
	while ( p <= l.GetLength() && next) {
		// spaltenname einlesen ( Form ist xxx oder yyy.xxx)
		col = ""; val = "";
		while (l[p] == ' ') p++; //Leerzeichen überlesen
		while (isalnum(l[p]) || (l[p] == '_') || (l[p] == '.') ) col += l[p++];
		if (col.GetLength()) {
			//TRACE("AddTail_col(%s)\n", col);
			cols.AddTail(col);
		}
		while ((l[p] == ' ') || (l[p] == '=')) ++p;
		// wert einlesen
		BOOL empty =false;
		val = GetValue(l,p,empty); 

		if (val.GetLength() || empty) {
			//TRACE("AddTail_val(%s)\n", val);
			vals.AddTail(val);
		}
		next = false;
		// col value pairs sind entweder durch , oder AND (für where-Bedinung) getrennt
		while ((l[p] == ' ') || (l[p] == ',') || (l[p] == 'a') || (l[p] == 'A')) {
			if (l[p] == ',') next = true;
			else if ((l.GetLength() - p > 3) && (p > 0) && ((l[p] == 'a') || (l[p] == 'A')) ) {
				CString tok;
				tok = l.Mid(p-1,5);
				if (tok.CompareNoCase(" AND ") == 0) {
					col = "";
					next = true;
					p += 3;
				}
			}
			++p;
		}
	}
}

void SQLtoDataObj::ExtractColnames(CStringList &cols, CString colstr) {
	CString res;
	int p = 0;
	res = colstr.Tokenize(" ,",p);
	while (res.GetLength()) {
		cols.AddTail(res.Trim());
		res = colstr.Tokenize(" ,",p);
	}
}
void SQLtoDataObj::ExtractValues(CStringList &vals, CString valstr) {
	CString res;
	int p = 0;
	BOOL empty = false;
	BOOL next = true;
	int pos = valstr.Find("(");
	valstr.Delete(pos,1);
//  Fehler, wenn öffnende Klammer als value vorkommt 
//	valstr = valstr.Tokenize("(",p); // öffnende runde Klanmmer entfernen
	p = 0;
	res = GetValue(valstr,p,empty);
	while ((res.GetLength() || empty) && next) {
		vals.AddTail(res);
		empty = false;
		next = false;
		while ((valstr[p] == ' ') || (valstr[p] == ',')) {
			if (valstr[p] == ',') next = true;
			++p;
		}
		res = GetValue(valstr,p,empty);
	}

}

CString SQLtoDataObj::GetValue(CString valstr, int &p , BOOL &empty) {
	CString res;
	if  (p >= valstr.GetLength()) return "";
	if (isdigit(valstr[p]) || (valstr[p] == '-')) // Zahl 4711,
		while (isdigit(valstr[p]) || (valstr[p] == '-')) { res += valstr[p++]; }
	else { // String in Hochkommas
		if (valstr[p] == '\'')		{
			if (valstr[p+1] == '\'') { // '', leerer String
				p+=2;
				res = "";
				empty = true;
			} else {
				++p;
				while (p < valstr.GetLength()) {
					char c = valstr[p];
					if (valstr[p] == '\'') {
						++p;
						if (valstr[p] == '\'') {
							res += '\''; // escape ' as ''
							++p;
							continue;
						} else { // ende
							return res;
						}
					}
					else {
						res += valstr[p];
						++p;
					}
				}
			}   
		} 
	}
	return res;
}

BOOL SQLtoDataObj::InsertNewObject(CString Tablename, CStringList Columnlist, CStringList Valuelist)
{
	return true;
}

BOOL SQLtoDataObj::UpdateObject(CString Tablename, CStringList Columnlist, CStringList Valuelist, CString Indexvalue)
{
	return true;
}

BOOL SQLtoDataObj::DeleteObject(CString Tablename, CString Indexvalue )
{
	return true;
}


BOOL SQLtoDataObj::CheckWs_AND(CUserData* u)
{
	BOOL check = TRUE;
	POSITION p_wvals = m_wvals.GetHeadPosition();
	POSITION p_wcols = m_wcols.GetHeadPosition();
	while (p_wvals) {
		// alle AND Bedingungen 
		check = (check && u->TestDataByDBName(m_wcols.GetAt(p_wcols), m_wvals.GetAt(p_wvals)));
		m_wcols.GetNext(p_wcols);
		m_wvals.GetNext(p_wvals);
	}
	return check;
}

BOOL SQLtoDataObj::CheckWs_AND(CPage* p)
{
	BOOL check = TRUE;
	POSITION p_wvals = m_wvals.GetHeadPosition();
	POSITION p_wcols = m_wcols.GetHeadPosition();
	while (p_wvals) {
		// alle AND Bedingungen 
		check = (check && p->TestDataByDBName(m_wcols.GetAt(p_wcols), m_wvals.GetAt(p_wvals)));
		m_wcols.GetNext(p_wcols);
		m_wvals.GetNext(p_wvals);
	}
	return check;
}

BOOL SQLtoDataObj::CheckWs_AND(COrderList* p)
{
	BOOL check = TRUE;
	POSITION p_wvals = m_wvals.GetHeadPosition();
	POSITION p_wcols = m_wcols.GetHeadPosition();
	while (p_wvals) {
		// alle AND Bedingungen 
		check = (check && p->TestDataByDBName(m_wcols.GetAt(p_wcols), m_wvals.GetAt(p_wvals)));
		m_wcols.GetNext(p_wcols);
		m_wvals.GetNext(p_wvals);
	}
	return check;
}

BOOL SQLtoDataObj::CheckWs_AND(CFormObj* o)
{
	BOOL check = TRUE;
	POSITION p_wvals = m_wvals.GetHeadPosition();
	POSITION p_wcols = m_wcols.GetHeadPosition();
	while (p_wvals) {
		// alle AND Bedingungen 
		check = (check && o->TestDataByDBName(m_wcols.GetAt(p_wcols), m_wvals.GetAt(p_wvals)));
		m_wcols.GetNext(p_wcols);
		m_wvals.GetNext(p_wvals);
	}
	return check;
}

BOOL SQLtoDataObj::CheckWs_AND(CHaendlerData* h)
{
	BOOL check = TRUE;
	POSITION p_wvals = m_wvals.GetHeadPosition();
	POSITION p_wcols = m_wcols.GetHeadPosition();
	while (p_wvals) {
		// alle AND Bedingungen 
		check = (check && h->TestDataByDBName(m_wcols.GetAt(p_wcols), m_wvals.GetAt(p_wvals)));
		m_wcols.GetNext(p_wcols);
		m_wvals.GetNext(p_wvals);
	}
	return check;
}

CSubCatalog* SQLtoDataObj::GetSubcatByNameLang(CString name, CString lang) {
	POSITION pos = pdoc->mysubcatalogs.GetHeadPosition();
	while (pos)
	{
		CSubCatalog* sc = pdoc->mysubcatalogs.GetAt(pos);
		if ((sc->name == name) && (sc->langname == lang)) return sc;
		pdoc->mysubcatalogs.GetNext(pos);
	}
	return NULL;
}

// Ein CItem in eine Seite aufgrund von sid einsortieren
void SQLtoDataObj::SortInPage(CItem *pi, CString val) {
	CItem* it  =pi;
	int    sp  =  atoi(val);
	it->temp_sid = sp;
	TRACE(val + "\n");

/*	{ 
		CItem* test = it;
		while (test->GetPrev()){ test = test->GetPrev();}
		int count =1;
		while (test) {
			CString x;
			x.Format("%d - %d | ",count,test->temp_sid);
			TRACE(x);
			test = test->GetNext();
			++count;
		}
	} */

	while ( true ) {
		CItem *prit, *neit;
		neit = it->GetNext();
		prit = it->GetPrev();
		if (!neit && !prit) break; // einziger Eintrag
		if ((!neit) && (sp >=  prit->temp_sid)) break; // steht ganz unten
		if ((!prit) && (sp <=  neit->temp_sid)) break; // steht ganz oben
		if ((neit->temp_sid >= sp) && (prit->temp_sid <= sp)) {
			break; // position ok
		} else {
			if (neit && neit->temp_sid < sp) {
				// nach unten verschieben
				if (neit->GetNext()) {
					neit->GetNext()->SetPrev(it);
				}
				it->SetNext(neit->GetNext()) ;

				it->SetPrev(neit);

				if (prit) prit->SetNext(neit);
				neit->SetPrev(prit);
				neit->SetNext(it);
			}
			if (prit && prit->temp_sid > sp) {
				// nach oben verschieben
				if (prit->GetPrev()) {
					prit->GetPrev()->SetNext(it);
				}
				it->SetPrev(prit->GetPrev());

				it->SetNext(prit);

				prit->SetNext(neit);
				prit->SetPrev(it);
				if (neit) neit->SetPrev(prit);
			}
		}
	}
	CItem *first = it; // erstes CItem suchen
	while (first->GetPrev()){ first = first->GetPrev();}
	CPage *pg = first->GetParent();
	pg->SetItem(first); // in Seite eintragen

/*	{
		TRACE("\nnachher\n");
		CItem* test = it;
		while (test->GetPrev()){ test = test->GetPrev();}

		count =1;
		while (test) {
			CString x;
			x.Format("%d - %d | ",count,test->temp_sid);
			TRACE(x);
			test = test->GetNext();
			++count;
		}
	}
*/
}

BOOL SQLtoDataObj::Udform(int type, CString sql) {
	// Forms gültig?
	if (!CUtil::LicenseGetOptionb(pdoc->m_shop.WebServer, pdoc->m_shop.LicenseKey)) {
		if (m_pLog) m_pLog->AddTail("Für diese Operation müssen die SP-Forms registriert sein.");
		else pdoc->m_shop.myMsgBox("Für diese Operation müssen die SP-Forms registriert sein.");
		return FALSE;
	}
	if (type == QT_INSERT) {
		// Form schon vorhanden? Dann Update ausführen
		// Suche FORMID, wenn gefunden aus cols/vals löschen...
		CString formid = SQLGetValByColName(CN_UDFORM_FORMID, TRUE);
		BOOL bUnique = TRUE;
		POSITION pos = pdoc->myforms.GetHeadPosition();
		while (pos) {
			CFormObj* o = pdoc->myforms.GetAt(pos);
			if ((CString)o->GetIdNr() == formid) {
				// Gefunden
				type = QT_UPDATE;
				bUnique = FALSE;
				break;
			}
			pdoc->myforms.GetNext(pos);
		}
		if (!bUnique) 
		{	// Wenn Form gefunden wurde wird der Primärschlüssel
			// als WHERE Bedingung benutzt!
			m_wcols.AddHead(CN_UDFORM_FORMID);
			m_wvals.AddHead(formid);
			if (m_pLog) m_pLog->AddTail("Vorhandene Form wird aktualisiert");
		} else {
			// Ansonsten wieder in einzutragende Werte eintragen
			m_cols.AddHead(CN_UDFORM_FORMID);
			m_vals.AddHead(formid);
		
			//CPage *p = new CPage(&pdoc->mypages);
			CFormObj* o = new CFormObj();

			POSITION pc = m_cols.GetHeadPosition();
			POSITION pv = m_vals.GetHeadPosition();

			while(pc) {
				CString col = m_cols.GetAt(pc);
				CString val = m_vals.GetAt(pv);
				if (col == CN_UDFORM_PGID) {
					// CFormObj::SetParent(CPage* p) muss ausgeführt werden
					POSITION pagepos = pdoc->mypages.GetHeadPosition();
					while (pagepos) {
						CPage* page = pdoc->mypages.GetAt(pagepos);
						if (CString(page->GetIdNr()) == val) {
							o->SetParent(page);
							break;
						}
						pdoc->mypages.GetNext(pagepos);
					}
				}
				o->SetDatabyDBName(col,val);
				m_cols.GetNext(pc);
				m_cols.GetNext(pv);
			}
			
			pdoc->myforms.AddTail(o);
			return TRUE;
		}
		return TRUE;
	} 
	if (type == QT_UPDATE) {
		// Page nur über Primärschlüssel PGID auswählen (einziger SELECT Param)!
		if (m_wvals.GetCount() != 1) {
			if (m_pLog) m_pLog->AddTail("Fehler WHERE Bedingung");
			else pdoc->m_shop.myMsgBox("FORM: Fehler WHERE Bedingung!");
			return FALSE;
		}

		CFormObj* o;
		//Where Bedingung, Element finden
		BOOL found = FALSE;
		POSITION pos = pdoc->myforms.GetHeadPosition();
		while(pos) {
			o = pdoc->myforms.GetAt(pos);
			// Primärschlüssel (FORMID) prüfen
			if (strcmp(o->GetIdNr(), m_wvals.GetHead()) == 0) {
				found  = TRUE; break;
			}
			pdoc->myforms.GetNext(pos);
		}
		if (!found) {
			if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");
			else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
			return FALSE;
		}
		// Neue Werte setzen
		POSITION pc = m_cols.GetHeadPosition();
		POSITION pv = m_vals.GetHeadPosition();
		while(pc) {
			CString col = m_cols.GetAt(pc);
			CString val = m_vals.GetAt(pv);
			o->SetDatabyDBName(col,val);
			m_cols.GetNext(pc);
			m_cols.GetNext(pv);
		}
		
		return TRUE;
	}
	if (type == QT_DELETE) {
		if (pdoc->myforms.IsEmpty()) 
		{
			if (m_pLog) m_pLog->AddTail("Keine Forms angelegt");
			return FALSE;
		}
			
		if (m_wvals.GetCount()) 
		{
			//Where Bedingung, Element finden
			BOOL found = false;
			POSITION p = pdoc->myforms.GetHeadPosition();
			while(p) 
			{
				CFormObj* o = pdoc->myforms.GetAt(p);
                				
				// Alle WHERE Bedingunge per AND verknüpfen und testen!
				BOOL check = CheckWs_AND(o);
				if (check) 
				{
					found = TRUE;
					POSITION delpos = p;
					pdoc->myforms.GetNext(p);
					pdoc->myforms.RemoveAt(delpos);
				} else {
					pdoc->myforms.GetNext(p);
				}
			}
			if (!found) {
				if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");
				else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
				return FALSE;
			}
		}
		return TRUE;
	}
	return TRUE;
}

// Beispiel
//	Q,0, INSERT INTO MERCH (NAME) VALUES ('scatname')
//	Q,0, INSERT INTO MERCH (NAME, HIDEPAGES) VALUES ('scatname', 1)
BOOL SQLtoDataObj::HaendlerData(int type, CString sql) {
	if (type == QT_INSERT) {
		// Zunächst prüfen, ob ein neuer Händler angelegt werden darf
		CShop* pshop = &(pdoc->m_shop);
		
		int maxcount = CUtil::LicenseGetHaendler(pshop->WebServer,pshop->LicenseKey);
		int subcats =  CUtil::LicenseGetSubCats(pshop->WebServer,pshop->LicenseKey);
		// für Gallay
		if ( (subcats > 10) && (subcats > maxcount) ) {
	 		maxcount = subcats ;
		}
		int actcount = pdoc->myhaendlerlist.GetCount();
		if (actcount != 0) { // ein Händler immer erlauben
			if ( actcount >=  maxcount) {
				if (m_pLog) m_pLog->AddTail("Für diese Operation müssen die SP-Forms registriert sein.");
				else pdoc->m_shop.myMsgBox("Für diese Operation müssen die SP-Forms registriert sein.");
				return FALSE;
			}
		}

		// SC muss eindeutig sein (Name+Lang) oder darf gar nicht vorkommen.
		CString scname = SQLGetValByColName("SCNAME", TRUE);
		CString sclang = SQLGetValByColName("SCLANG", TRUE);
		if (!scname.IsEmpty() || !sclang.IsEmpty()) {
			CSubCatalog* pSC = GetSubcatByNameLang(scname, sclang);
			if (!pSC) {
				if (m_pLog) m_pLog->AddTail("Subkatalog nicht gefunden!\nWert wird nicht gesetzt.");
				pdoc->m_shop.myMsgBox("Subkatalog nicht gefunden!\nWert wird nicht gesetzt.\n" + sql ,MB_ICONEXCLAMATION);
				return FALSE; 
			}
			m_cols.AddTail("SUBC");
			CString _sc; _sc.Format("%d", pSC->subcatid);
			m_vals.AddTail(_sc);
		}

		// Händler schon vorhanden? Dann Update ausführen
		// Suche ID, wenn gefunden aus cols/vals löschen...
		CString hid = SQLGetValByColName(CN_MERCH_ID, TRUE);
		BOOL bUnique = TRUE;
		POSITION pos = pdoc->myhaendlerlist.GetHeadPosition();
		while (pos) {
			CHaendlerData* o = pdoc->myhaendlerlist.GetAt(pos);
			if (o->Gethid() == hid) {
				// Gefunden
				//type = QT_UPDATE;
				//bUnique = FALSE;
				//break;
				// Wenn Händler schon vorhanden: nicht überschreiben
				return FALSE;
			}
			pdoc->myhaendlerlist.GetNext(pos);
		}
		if (!bUnique) 
		{	// Wenn Händler gefunden wurde wird der Primärschlüssel
			// als WHERE Bedingung benutzt!
			m_wcols.AddHead(CN_MERCH_ID);
			m_wvals.AddHead(hid);
			if (m_pLog) m_pLog->AddTail("Vorhandener Händler wird aktualisiert");
		} else {
			// Ansonsten wieder in einzutragende Werte eintragen
			m_cols.AddHead(CN_MERCH_ID);
			m_vals.AddHead(hid);
		
			// Händler von Standardhändler ableiten
			CHaendlerData* h = new CHaendlerData;
			if (pdoc->myhaendlerlist.IsEmpty()) h->Setstandard("1");
			else h->Setstandard("0");

			CHaendlerData* sh = NULL;
			POSITION p =  pdoc->myhaendlerlist.GetHeadPosition();
			while (p) {
				sh = pdoc->myhaendlerlist.GetAt(p);
				if (sh->Getstandard()) break;
				pdoc->myhaendlerlist.GetNext(p);
			}
			if (sh) {
				h->subcatids[0] = sh->subcatids[0];
				h->m_zahlungsk_immer_anz = sh->m_zahlungsk_immer_anz;
				h->m_ust_immer_anz = sh->m_ust_immer_anz;
				h->m_ust_netto_preise = sh->m_ust_netto_preise;
				h->m_minderk_immer_anz = sh->m_minderk_immer_anz;
				h->m_rabatt_immer_anz = sh->m_rabatt_immer_anz;
				h->m_versandk_immer_anz = sh->m_versandk_immer_anz;
				h->m_RabattSatz = sh->m_RabattSatz;
				h->m_RabattAb = sh->m_RabattAb;   
				h->m_VersandKBetrag = sh->m_VersandKBetrag;
				h->m_VersandKBis = sh->m_VersandKBis;
				h->m_MinderKBetrag = sh->m_MinderKBetrag;
				h->m_MinderKBis = sh->m_MinderKBis;

				h->m_MinderKText  = sh->m_MinderKText ;
				h->m_RabattText   = sh->m_RabattText;
				h->m_VersandKText = sh->m_VersandKText ;

				h->Sethimpressum(sh->Gethimpressum());
				h->Sethname(sh->Gethname());
				h->Sethzusatz(sh->Gethzusatz());

				h->Sethemail(sh->Gethemail());
				h->Sethemailreply(sh->Gethemailreply());
				h->Sethcsubj(sh->Gethcsubj());
				h->Sethmsubj(sh->Gethmsubj());
				h->Sethurl_hp(sh->Gethurl_hp());
			}
			
			// Händler eintragen
			pdoc->myhaendlerlist.AddTail(h);
			
			POSITION pc = m_cols.GetHeadPosition();
			POSITION pv = m_vals.GetHeadPosition();

			while(pc) {
				CString col = m_cols.GetAt(pc);
				CString val = m_vals.GetAt(pv);
				h->SetDatabyDBName(col,val);
				m_cols.GetNext(pc);
				m_cols.GetNext(pv);
			}
			
			return TRUE;
		}
		//return TRUE;
	} 

	if (type == QT_UPDATE) {
		// Händler nur über Primärschlüssel ID auswählen (einziger SELECT Param)!
		if (m_wvals.GetCount() != 1) {
			if (m_pLog) m_pLog->AddTail("Fehler WHERE Bedingung");
			else pdoc->m_shop.myMsgBox("FORM: Fehler WHERE Bedingung!");
			return FALSE;
		}

		CHaendlerData* h;
		//Where Bedingung, Element finden
		BOOL found = FALSE;
		POSITION pos = pdoc->myhaendlerlist.GetHeadPosition();
		while(pos) {
			h = pdoc->myhaendlerlist.GetAt(pos);
			if (strcmp(h->Gethid(), m_wvals.GetHead()) == 0) {
				found  = TRUE; break;
			}
			pdoc->myhaendlerlist.GetNext(pos);
		}
		if (!found) {
			if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");
			else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
			return FALSE;
		}
		// Neue Werte setzen
		POSITION pc = m_cols.GetHeadPosition();
		POSITION pv = m_vals.GetHeadPosition();
		while(pc) {
			CString col = m_cols.GetAt(pc);
			CString val = m_vals.GetAt(pv);
			h->SetDatabyDBName(col,val);
			m_cols.GetNext(pc);
			m_cols.GetNext(pv);
		}
		
		return TRUE;
	}

	if (type == QT_DELETE) {
		if (pdoc->myhaendlerlist.IsEmpty()) 
		{
			if (m_pLog) m_pLog->AddTail("Keine Händler angelegt");
			return FALSE;
		}
			
		if (m_wvals.GetCount()) 
		{
			//Where Bedingung, Element finden
			BOOL found = false;
			POSITION p = pdoc->myhaendlerlist.GetHeadPosition();
			while(p) 
			{
				CHaendlerData* h = pdoc->myhaendlerlist.GetAt(p);
                				
				// Alle WHERE Bedingunge per AND verknüpfen und testen!
				BOOL check = CheckWs_AND(h);
				if (check) 
				{
					found = TRUE;
					POSITION delpos = p;
					pdoc->myhaendlerlist.GetNext(p);
					pdoc->myhaendlerlist.RemoveAt(delpos);
				} else {
					pdoc->myhaendlerlist.GetNext(p);
				}
			}
			if (!found) {
				if (m_pLog) m_pLog->AddTail("Es konnte kein passendes Objekt gefunden werden");
				else pdoc->m_shop.myMsgBox("Es konnte kein passendes Objekt gefunden werden\n" + sql ,MB_ICONEXCLAMATION);
				return FALSE;
			}
		}
		return TRUE;
	}
	return TRUE;
}

BOOL SQLtoDataObj::AppendFile(int type, CString sql) {
	CString source;
	CStdioFile f;
	if (f.Open(Sourcefile, CFile::modeRead)) {
		CString buf;
		while (f.ReadString(buf)) {
			source += buf + "\r\n";
		}
		f.Close();
	} else {
		return FALSE;
	}
	// Neue Texte anhängen
	CFile t;
	if (t.Open(Destfile, CFile::modeWrite)) {
		t.SeekToEnd();
		CString cib,cie;
		getCommentIdentifier(Destfile,&cib,&cie);

		CString data =  "\r\n" + cib + " Begin added by ShopPilot EP:" + Sourcefile + cie + "\r\n"
				         + source +
						"\r\n" + cib + " End added by ShopPilot EP:"  + Sourcefile + cie + "\r\n";
		int length = data.GetLength();
		t.Write(data.GetBuffer(), length);
		t.Close();
	} else {
		return FALSE;
	}
	return TRUE;
}

//REMOVE <source> FROM <dest>
BOOL SQLtoDataObj::RemoveFile(int type, CString sql) {
	CString dest;
	CStdioFile f;
	if (f.Open(Destfile, CFile::modeRead)) {
		CString buf;
		BOOL ignore = FALSE;
		CString cib,cie;
		getCommentIdentifier(Destfile,&cib,&cie);
		while (f.ReadString(buf)) {
			if (!ignore && (buf == cib +" Begin added by ShopPilot EP:" + Sourcefile + cie)) {
				ignore = TRUE;
			}
			if (!ignore) {
				dest += buf + "\r\n";
			}
			if(ignore && (buf == cib + " End added by ShopPilot EP:" + Sourcefile + cie)) {
				ignore = FALSE;
			}
		}
		f.Close();
	} else {
		return FALSE;
	}
	// Datei zurückschreiben
	CFile t;
	if (t.Open(Destfile, CFile::modeCreate | CFile::modeWrite)) {
		int length = dest.GetLength();
		t.Write(dest.GetBuffer(), length);
		t.Close();
	} else {
		return FALSE;
	}
	return TRUE;
}


void SQLtoDataObj::getCommentIdentifier(CString filename, CString *cib, CString *cie) {
	// cib Comment Identifier begin
	// cie Comment Identifier end
	int pos = filename.ReverseFind('.');
	CString ext=filename.Right(filename.GetLength() - pos);
	if (ext == ".ipl") {*cib="#"; *cie = "";}
	if (ext == ".pm") {*cib="#"; *cie = "";}
	if (ext == ".cgi"){*cib="#"; *cie = "";}
	if (ext == ".js") {*cib="//"; *cie = "";}
	if (ext == ".css") {*cib="/*"; *cie = "*/";}
	if (ext == ".html") {*cib="<!--"; *cie = "-->";}
	if (ext == ".htm") {*cib="<!--"; *cie = "-->";}
	if (ext == ".xml") {*cib="<!--"; *cie = "-->";}
}