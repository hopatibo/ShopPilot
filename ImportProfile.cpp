#include "stdafx.h"
#include ".\importprofile.h"

#include "shop.h"
#include "catattrib.h"
#include "istooldoc.h"

CImportProfile::CImportProfile(CShop* pshop)
{
	m_pShop = pshop;
}

CImportProfile::~CImportProfile(void)
{
}

int CImportProfile::SerializeExtraAttribs(CArchive* ar, CCatAttribNameList* pCANList, CString mode = "load") {
	int iRes = -1;

	if (mode == "store") {			/*********** speichern */
		int iWrite = 0;
		CStringList buffer;
		POSITION p = pCANList->GetHeadPosition();
		while (p) {
			CCatAttribName *an = pCANList->GetAt(p);
			if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				buffer.AddTail(an->name);
				buffer.AddTail(an->extname);
				iWrite++;
			}
			pCANList->GetNext(p);
		}
		
		*ar << iWrite;	// Anzahl Paare
		for (int i = 0; i < iWrite; i++) {
			*ar << buffer.RemoveHead();	// name
			*ar << buffer.RemoveHead();	// extname
		}
	} else if (mode == "load") {	/*********** laden */
		int iAttribs = 0;
			*ar >> iAttribs;
			// Zuordnungen benutzerdef. Felder Artikel
			CMapStringToString mapping;
			for (int i = 0; i < iAttribs; i++) {
				CString name = "";
				CString extname = "";
				*ar >> name;
				*ar >> extname;
				mapping.SetAt(name, extname);
			}

			// Vorhandene Felder durchlaufen und falls Eigenschaft vorhanden: Setzen
			POSITION p = pCANList->GetHeadPosition();
			while (p) {
				CCatAttribName *an = pCANList->GetAt(p);
				if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
					CString extname = "";
					if (mapping.Lookup(an->name, extname)) {
						an->extname = extname;
					}
				}
				pCANList->GetNext(p);
			}
	}
	return iRes;
}

int CImportProfile::SerializeExtraAttribs_Merch(CArchive* ar, CCatAttribNameList* pCANList, CString mode = "load") {
	int iRes = -1;

	if (mode == "store") {			/*********** speichern */
		int iWrite = 0;
		CStringList buffer;
		POSITION p = pCANList->GetHeadPosition();
		while (p) {
			CCatAttribName *an = pCANList->GetAt(p);
			//if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				buffer.AddTail(an->name);
				buffer.AddTail(an->extname);
				iWrite++;
			//}
			pCANList->GetNext(p);
		}
		
		*ar << iWrite;	// Anzahl Paare
		for (int i = 0; i < iWrite; i++) {
			*ar << buffer.RemoveHead();	// name
			*ar << buffer.RemoveHead();	// extname
		}
	} else if (mode == "load") {	/*********** laden */
		int iAttribs = 0;
			*ar >> iAttribs;
			// Zuordnungen Felder
			CMapStringToString mapping;
			for (int i = 0; i < iAttribs; i++) {
				CString name = "";
				CString extname = "";
				*ar >> name;
				*ar >> extname;
				mapping.SetAt(name, extname);
			}

			// Vorhandene Felder durchlaufen und falls Eigenschaft vorhanden: Setzen
			POSITION p = pCANList->GetHeadPosition();
			while (p) {
				CCatAttribName *an = pCANList->GetAt(p);
				//if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
					CString extname = "";
					if (mapping.Lookup(an->name, extname)) {
						an->extname = extname;
					}
				//}
				pCANList->GetNext(p);
			}
	}
	return iRes;
}

BOOL CImportProfile::SaveImportProfile(CString filename)
{
	CIstoolDoc* pist = m_pShop->pist;

	VERIFY(pist);
	int scats = pist->mysubcatalogs.GetCount();

	if (filename == "") {
		// Dateiauswahl
		char *filter ="Import-Profil (*.iprof)|*.iprof||";

		CFileDialog fd(FALSE,"iprof", m_pShop->m_Catalog + "\\.iprof",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);
		if (fd.DoModal() != IDOK) return FALSE;	//m_datei = fd.GetFileName();
	
		filename = fd.m_pOFN->lpstrFile;
	}
	
	CFile f;
	// Archiv erzeugen
	if (!f.Open(filename, CFile::modeCreate | CFile::modeWrite)) return FALSE;
	CArchive ar(&f, CArchive::store);
		
	// Serialisierung starten
	ar << SCHEMA_DBIMPORT_PROFILE;	// SCHEMA
	ar << m_pShop->od_database;				// ODBC-Datenquelle
	ar << m_pShop->od_table_artikel;			// od_table_
	ar << m_pShop->od_table_seiten;
	ar << m_pShop->od_table_listen;
	ar << m_pShop->od_table_order;
	ar << m_pShop->od_table_opos;
	ar << m_pShop->od_table_userrec;
	
	// Grösse der Arrays speichern
	ar << MAX_ARTIKEL_ATTRIB + 1;	// artikel
	// Neu
	///ar << MAX_ARTIKEL_ATTRIB + 1;	// Benutzerdef. Felder Artikel // wird unten serialisiert
	ar << MAX_ARTIKEL_ATTRIB + 1;	// seiten
	ar << MAX_ARTIKEL_ATTRIB + 1;	// listen
	ar << MAX_USERREC_ATTRIB + 1;	// userrec
	ar << MAX_ORDERREC_ATTRIB + 1;	// orderrec
	ar << MAX_OPOSREC_ATTRIB + 1;	// oposrec
	ar << MAX_SUBARTIKEL_ATTRIB + 1;// subcat
	ar << MAX_SUBPAGES_ATTRIB + 1; // subcatseiten
	
	ar << scats;					// Anzahl Subcats
		
	for (int i = 0; i < MAX_ARTIKEL_ATTRIB + 1; i++) { ar << m_pShop->artikel[i].name; ar << m_pShop->artikel[i].description;}
	for (int i = 0; i < MAX_ARTIKEL_ATTRIB + 1; i++) { ar << m_pShop->seiten[i].name; ar << m_pShop->seiten[i].description;}
	for (int i = 0; i < MAX_ARTIKEL_ATTRIB + 1; i++) { ar << m_pShop->listen[i].name; ar << m_pShop->listen[i].description;}
	for (int i = 0; i < MAX_USERREC_ATTRIB + 1; i++) { ar << m_pShop->userrec[i].name; ar << m_pShop->userrec[i].description;}
	for (int i = 0; i < MAX_ORDERREC_ATTRIB + 1; i++) { ar << m_pShop->orderrec[i].name; ar << m_pShop->orderrec[i].description;}
	for (int i = 0; i < MAX_OPOSREC_ATTRIB + 1; i++) { ar << m_pShop->oposrec[i].name; ar << m_pShop->oposrec[i].description;}

	SerializeExtraAttribs(&ar, &CItem::extra_attrib_name, "store");
	SerializeExtraAttribs(&ar, &CUserData::extra_attrib_name, "store");
	SerializeExtraAttribs(&ar, &COrderItem::extra_attrib_name, "store");


	POSITION pos = pist->mysubcatalogs.GetHeadPosition();
	while (pos) {
		CSubCatalog* sc = pist->mysubcatalogs.GetAt(pos);
		
		ar << sc->subcatid;
		ar << sc->od_table_subcat;
		/* Neu seit 153*/
		ar << sc->m_subcat_import_mode;
		ar << sc->m_zeilenumbruch;
		
		for (int i = 0; i < MAX_SUBARTIKEL_ATTRIB + 1; i++) { 
			ar << sc->subcat[i].name; 
			ar << sc->subcat[i].description;
		}

		sc->subcat_extra_attribs.Serialize(ar);
		
		ar << sc->od_table_subcat_pages;
		ar << sc->m_subcat_pages_import_mode;
		for (int i = 0; i < MAX_SUBPAGES_ATTRIB + 1; i++) {
			ar << sc->subcat_pages[i].name;
			ar << sc->subcat_pages[i].description;
		}
		
		pist->mysubcatalogs.GetNext(pos);
	}

	ar << m_pShop->m_cat_import_mode;
	ar << m_pShop->m_user_import_mode;
	ar << m_pShop->m_order_import_mode;
	ar << m_pShop->m_zeilenumbruch;
	ar << m_pShop->artikel_bei_import_loeschen;


// Alle Variablen der Importzuordnung serialisieren 
/*		new CArchive
		odbc-datenquelle
		erster Wert ist das Schema
		Alle od_table_
		Grösse Arrays
	Alle od_selected_attrib ---> 


	Dann über alle Subkatalog das Gleiche*/

	SerializeExtraAttribs(&ar, &COrderList::extra_attrib_name, "store");

	ar << m_pShop->od_table_merch;
	SerializeExtraAttribs(&ar, &CHaendlerData::extra_attrib_name, "store");
	// Die alte Funktion hatte nicht ausgereicht, da sort wirklich nur die 
	// benutzerdef. Felder gespeichert wurden und nicht wie gedacht auch die Standardfelder
	SerializeExtraAttribs_Merch(&ar, &CHaendlerData::extra_attrib_name, "store");

	ar << m_pShop->m_address_import_mode;
	ar << m_pShop->od_table_addressrec;
	SerializeExtraAttribs(&ar, &CAddressData::extra_attrib_name, "store");

	ar << m_pShop->m_kip_import_mode;
	ar << m_pShop->od_table_kiprec;
	SerializeExtraAttribs(&ar, &CKip::extra_attrib_name, "store");

	return TRUE;
}

BOOL CImportProfile::RestoreImportProfile(CString filename)
{

	CIstoolDoc* pist = m_pShop->pist;

	VERIFY(pist);
	int scats = pist->mysubcatalogs.GetCount();
	
	if (filename == "") {
		// Dateiauswahl
		char *filter ="Import-Profil (*.iprof)|*.iprof||";

		CFileDialog fd(TRUE,NULL, m_pShop->m_Catalog + "\\*.iprof",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);
		if (fd.DoModal() != IDOK) return FALSE;	//m_datei = fd.GetFileName();
		
		filename = fd.m_pOFN->lpstrFile;
	}
	CFile f;
	// Archiv erzeugen
	if (!f.Open(filename, CFile::modeRead)) return FALSE;
	CArchive ar(&f, CArchive::load);
	
	// Serialisierung starten
	int schema; 
	ar >> schema;					// SCHEMA
	//if (schema != SCHEMA) AfxMessageBox("");
	
	ar >> m_pShop->od_database;				// ODBC-Datenquelle
	ar >> m_pShop->od_table_artikel;			// od_table_
	ar >> m_pShop->od_table_seiten;
	ar >> m_pShop->od_table_listen;
	ar >> m_pShop->od_table_order;
	ar >> m_pShop->od_table_opos;
	ar >> m_pShop->od_table_userrec;

	// Grösse der Arrays auslesen
	int max_artikel_attrib,
		max_seiten_attrib,
		max_listen_attrib,
		max_userrec_attrib,
		max_orderrec_attrib,
		max_oposrec_attrib,
		max_subartikel_attrib,
		max_subpages_attrib,
		savedsubcats;

	ar >> max_artikel_attrib;
	ar >> max_seiten_attrib;
	ar >> max_listen_attrib;
	ar >> max_userrec_attrib;
	ar >> max_orderrec_attrib;
	ar >> max_oposrec_attrib;
	ar >> max_subartikel_attrib;
	if (schema >= 156) {
		ar >> max_subpages_attrib;
	}
	ar >> savedsubcats;					// Anzahl Subcats

	// TODO: Fehlerbehandlungen (Grössen)
	if (savedsubcats != scats) AfxMessageBox("Anzahl Subkataloge unterschiedlich!");

	for (int i = 0; i < max_artikel_attrib; i++) { ar >> m_pShop->artikel[i].name; ar >> m_pShop->artikel[i].description;}
	for (int i = 0; i < max_seiten_attrib; i++) { ar >> m_pShop->seiten[i].name; ar >> m_pShop->seiten[i].description;}
	for (int i = 0; i < max_listen_attrib; i++) { ar >> m_pShop->listen[i].name; ar >> m_pShop->listen[i].description;}
	for (int i = 0; i < max_userrec_attrib; i++) { ar >> m_pShop->userrec[i].name; ar >> m_pShop->userrec[i].description;}
	for (int i = 0; i < max_orderrec_attrib; i++) { ar >> m_pShop->orderrec[i].name; ar >> m_pShop->orderrec[i].description;}
	for (int i = 0; i < max_oposrec_attrib; i++) { ar >> m_pShop->oposrec[i].name; ar >> m_pShop->oposrec[i].description;}

	if (schema > 153) {
		SerializeExtraAttribs(&ar, &CItem::extra_attrib_name, "load");
		SerializeExtraAttribs(&ar, &CUserData::extra_attrib_name, "load");
		SerializeExtraAttribs(&ar, &COrderItem::extra_attrib_name, "load");
	}
	// Subkataloge...
	for (int i = 0; i < savedsubcats; i++) {
		int scid;
		ar >> scid;
		CSubCatalog *sc = NULL;
		
		// Passenden Subkatalog suchen...
		POSITION pos = pist->mysubcatalogs.GetHeadPosition();
		while (pos) {
			CSubCatalog *psc = pist->mysubcatalogs.GetAt(pos);
			if (psc->subcatid == scid) { sc = psc; break; }
			pist->mysubcatalogs.GetNext(pos);
		}

		if (!sc) { 
			CString str = ""; str.Format("Subkatalog (SCID: %d) nicht gefunden!", scid);
			AfxMessageBox(str);
			// Das muss trotzdem alles ausgelesen werden, sonst wäre die nächste SCID
			// der Wert von od_table_subcat...
			CString dummy;
			ar >> dummy; //od_table_subcat
			/* Neu seit 153*/
			if (schema >= 153) {
				int iDummy;
				ar >> iDummy; //m_subcat_import_mode
				ar >> iDummy; //m_zeilenumbruch
			}
			for (int j = 0; j < max_subartikel_attrib; j++) { 
				ar >> dummy; 
				ar >> dummy;
			}

			if (schema >= 159) {
				od_selected_attrib_list dummylist;
				dummylist.Serialize(ar);
			}

			if (schema >= 156) {
				int iDummy;
				ar >> dummy;
				ar >> iDummy;
				for (int j = 0; j < max_subpages_attrib; j++) {
					ar >> dummy;
					ar >> dummy;
				}
			}

		} else {
			ar >> sc->od_table_subcat;
			/* Neu seit 153*/
			if (schema >= 153) {
				ar >> sc->m_subcat_import_mode;
				ar >> sc->m_zeilenumbruch;
			}
			for (int j = 0; j < max_subartikel_attrib; j++) { 
				ar >> sc->subcat[j].name; 
				ar >> sc->subcat[j].description;
			}

			if (schema >= 159) {
				sc->subcat_extra_attribs.Serialize(ar);
			}

			if (schema >= 156) {
				ar >> sc->od_table_subcat_pages;
				ar >> sc->m_subcat_pages_import_mode;
				for (int j = 0; j < max_subpages_attrib; j++) {
					ar >> sc->subcat_pages[j].name;
					ar >> sc->subcat_pages[j].description;
				}
			}

		}
	}

	if (schema >= 153) {
		ar >> m_pShop->m_cat_import_mode;
		ar >> m_pShop->m_user_import_mode;
		ar >> m_pShop->m_order_import_mode;
		ar >> m_pShop->m_zeilenumbruch;
		ar >> m_pShop->artikel_bei_import_loeschen;
	}
	
	/*Beim Restore aufpassen, obe es die Subkataloge wirklich gibt.
	Wenn nicht Datensatz verwerfen und Warnung.*/

	if (schema > 154) {
		SerializeExtraAttribs(&ar, &COrderList::extra_attrib_name, "load");
	}

	if (schema >= 157) {
		ar >> m_pShop->od_table_merch;
		SerializeExtraAttribs(&ar, &CHaendlerData::extra_attrib_name, "load");
	}

	if (schema >= 158) {
		// Die alte Funktion hatte nicht ausgereicht, da sort wirklich nur die 
		// benutzerdef. Felder gespeichert wurden und nicht wie gedacht auch die Standardfelder
		SerializeExtraAttribs_Merch(&ar, &CHaendlerData::extra_attrib_name, "load");
	}

	if (schema >= 173) {
		ar >> m_pShop->m_address_import_mode;
		ar >> m_pShop->od_table_addressrec;
		SerializeExtraAttribs(&ar, &CAddressData::extra_attrib_name, "load");
	}
	if (schema >= 177) {
		ar >> m_pShop->m_kip_import_mode;
		ar >> m_pShop->od_table_kiprec;
		SerializeExtraAttribs(&ar, &CKip::extra_attrib_name, "load");
	}
	return TRUE;
}