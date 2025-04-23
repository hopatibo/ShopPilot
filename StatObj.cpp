// StatObj.cpp: Implementierung der Klasse CStatObj.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "Util.h"
#include "DatenLadenDlg.h"
#include "CatObj.h"
#include "StatObj.h"
#include "previewFileDlg.h"
#include "catattrib.h"
#include "FtpUtils.h"
#include "db.h"
#include "SQLtoDataObj.h"
#include "SeiteFormularPg1.h"
#include "SQLite.h"
#include "pilotini.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#include "shop.h"
#include "progdlg.h"

//////////////////////////////////////////////////////////////////////
//  CStatItemList
//////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL( CStatItemList, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CStatItemList::CStatItemList()
{
	maxentries = 0;
	usedatabase = false;
	m_pdb = NULL;
	Tablename = SHOPLOG;
}

BOOL CStatItemList::MsgBoxCount = 0;


CStatItemList::~CStatItemList()
{
}

//Alle Items in DB schreiben
void CStatItemList::CopyItemsToDB(CDBDef *pdb) {
	POSITION i = GetHeadPosition();
	while (i) {
		CStatItem* si = GetAt(i);
		if (!AddNewItem(si,pdb,false)) break;
		GetNext(i);
	}
}

// Bei Update = True wird der interne Buffer gefüllt
BOOL CStatItemList::AddNewItem(CStatItem *si, CDBDef *pdb, BOOL update) {
	if (update) CObList::AddHead(si);
	if (pdb) {
		CString SqlStmt;
		__time64_t t = si->rtime.GetTime();
		CString rtime; rtime.Format("%ld",t); // in Sekunden

		CIstoolDoc* pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();
		CString prefix = CUtil::GetTablePrefix(pdoc);

		SqlStmt = "INSERT INTO " + prefix + SHOPLOG +
		(CString)" (REQUEST ,SESSIONID,\
PRODUCTID , CLIENT, BROWSER, TYPE,\
RTIME, ATIME, HAENDLERID, KUNDENNR, WKPRODSUM, ADSOURCE ) VALUES ("
		+ (CString)"'" + si->request + "',"
		+ (CString)"'" + si->sessionid + "',"
		+ (CString)"'" + si->productid + "',"
		+ (CString)"'" + CUtil::ConvDB(si->client) + "',"
		+ (CString)"'" + CUtil::ConvDB(si->browser) + "',"
		+ (CString)"'" + si->type + "',"
			 		   + rtime + ","
		+ (CString)"'" + si->rtime.Format("%X %x") + "',"
		+ (CString)"'" + si->haendlerid + "',"
		+ (CString)"'" + si->kundennr + "',"
		+ (CString)"'" + si->wkprodsum + "',"
		+ (CString)"'" + si->adsource + "')";

		try
		{
			((CDb*) pdb)->ExecuteSQL(SqlStmt,TRUE);
		}
		catch(CDBException *e)
		{
			if (IDOK != pdoc->m_shop.myMsgBox(e->m_strError + "\r\n" + e->m_strStateNativeOrigin + "\r\n", MB_OKCANCEL, MsgBoxCount)) {
				return FALSE;
			}
			++MsgBoxCount;
		}
	}
	if (update)
		while ((CObList::GetCount() > maxentries) && (maxentries > 0))
			delete  (CObList::RemoveTail());

	return TRUE;
}
 
int CStatItemList::Analyse(  CObList &adconvlist,
							 int &show,
							 int &showd,
							 int &placecart,
							 int &delcart,
							 int &chgzone,
							 int &chgzahl,
							 int &showidfr,
							 int &showidfrpre,
							 int &order,
							 int &odersum,
							 int &placecartsum,
							 int &orderstep2,
							 int &orderstep3,
							 int &orderstep4,
							 float &ordersum,
							 int &formsubmit,
							 CMap<int, int, int, int> &formsubmitByFormid,
							 int &search,
							 CString strTimeStart,
							 CString strTimeEnd,
							 int nMerchID
							 )
{
    int count = 0;
	// von hinten nach vorne

	try {
		CString filtermerch = "";
		CSQLite sql(pISTOOLDOC->GetSQLiteDBFile());
		CSQLite::dt_resultset rs;
		BOOL bStatus = TRUE;

		if (nMerchID) { // Falls != 0 nach entsprechender Händler ID filtern
			filtermerch.Format(" AND HAENDLERID=%d ", nMerchID);
		}

		if (!sql.FindTable("STATITEMS")) {
			AfxMessageBox("Tabelle STATITEMS nicht gefunden...");
			return 0;
		}

		// TODO: Limit timespan
		if (!sql.Select("SELECT SESSIONID,COUNT(*) AS cnt FROM STATITEMS WHERE RTIME>=" + strTimeStart + " AND RTIME<="+ strTimeEnd + filtermerch +" GROUP BY SESSIONID HAVING cnt>1", &rs)) { 
			AfxMessageBox(sql.GetLastSQLError());
			return 0;
		}
		
		count = 0;//atoi(rs.rows[0]->GetAt(0));
		for (int i = 0; i < rs.rows.GetCount(); i++) {
			count += atoi(rs.rows[i]->GetAt(1));
		}
		
		if (!sql.Select("SELECT SUM(WKPRODSUM) FROM STATITEMS WHERE REQUEST='order' AND RTIME>=" + strTimeStart + " AND RTIME<="+ strTimeEnd + filtermerch, &rs)) {
			AfxMessageBox(sql.GetLastSQLError());
			return 0;
		}

		ordersum = (float)atof(rs.rows[0]->GetAt(0));

		if (!sql.Select("SELECT REQUEST, COUNT(*) FROM STATITEMS WHERE RTIME>=" + strTimeStart + " AND RTIME<="+ strTimeEnd + filtermerch +" GROUP BY REQUEST", &rs)) {
			AfxMessageBox(sql.GetLastSQLError());
			return 0;
		}

		for (int i = 0; i < rs.rows.GetCount(); i++) {
			CString strRequest	= rs.rows[i]->GetAt(0);
			int nCount		= atoi(rs.rows[i]->GetAt(1));
			
			if		(strRequest.Find("showd") == 0)			showd += nCount;
			else if (strRequest.Find("showidfrpre") == 0)	showidfrpre += nCount;
			else if (strRequest.Find("showidfr") == 0)		showidfr += nCount;
			else if (strRequest.Find("show") == 0)			show += nCount;
			else if (strRequest.Find("placecart") == 0)		placecart += nCount;
			else if (strRequest.Find("delwk") == 0)			delcart += nCount;
			else if (strRequest.Find("chgzone") == 0)		chgzone += nCount;
			else if (strRequest.Find("chgzahl") == 0)		chgzahl += nCount;
			else if (strRequest.Find("orderstep2") == 0)	orderstep2 += nCount;
			else if (strRequest.Find("orderstep3") == 0)	orderstep3 += nCount;
			else if (strRequest.Find("orderstep4") == 0)	orderstep4 += nCount;
			else if (strRequest.Find("order") == 0)			order += nCount;
			else if (strRequest.Find("13") == 0) {
				// Formularaufrufe
				formsubmit += nCount;

				int out = 0;
				if (formsubmitByFormid.Lookup(atoi(strRequest), out)) {
					out += nCount;
				} else {
					out = nCount;
				}
				formsubmitByFormid.SetAt(atoi(strRequest), out);

			} else if(strRequest.Find("search") == 0) {
				search += nCount;
			}





		}

		sql.FreeResultset(&rs);
		
	} catch (CString error) {
		AfxMessageBox(error);
		return 0;
	}

	return count;
}


void CStatItemList::Serialize( CArchive& ar )
{
	if( ar.IsStoring() )
	{
		ar << ConnectStr;
		ar << Tablename;
		ar << maxentries;
		ar << usedatabase;

		// Begrenzen der Daten, vollständiger Datenbestand in der SQLite DB
		int nStore = maxentries;
		if (!nStore) nStore = 100000; // Default
		if (GetCount() < nStore) nStore = GetCount();

		ar << nStore;
		POSITION pos = GetHeadPosition();
		while (pos && nStore) {
			CStatItem* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
			nStore--;
		}
		ar << ignorebrowser;
		ar << ignorehosts;
	}
	else
	{
		int nVersion = ar.GetObjectSchema();
		int k = DOCVER;
		if (nVersion != -1) DOCVER = nVersion;

		if (DOCVER >= 145 ) {
			ar >> ConnectStr;
			ar >> Tablename;
			ar >> maxentries;
			ar >> usedatabase;
		} else {
			maxentries = 0;
			usedatabase = false;
			Tablename = SHOPLOG;
			ConnectStr ="";
		}

		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CStatItem*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CStatItem* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CStatItem* p = new CStatItem;
				p->Serialize(ar);
				AddTail(p);
			}
		}
		if (DOCVER >= 155 ) {
			ar >> ignorebrowser;
			ar >> ignorehosts;
		}
	}
	//CObList::Serialize(ar);
}

//////////////////////////////////////////////////////////////////////
//  CStatObj
//////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL( CStatObj, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CStatObj::CStatObj()
{
}


CStatObj::~CStatObj()
{
	POSITION i = mysitems.GetHeadPosition();
	while (i) {
		CStatItem* si = mysitems.GetAt(i);
		delete si;
		mysitems.GetNext(i);
	}
	mysitems.RemoveAll();

	i = myorders.GetHeadPosition();
	while (i) {
		COrderItem* oi = myorders.GetAt(i);
		delete oi;
		myorders.GetNext(i);
	}
	myorders.RemoveAll();

	i = mysearch.GetHeadPosition();
	while (i) {
		CStatSearch* oi = mysearch.GetAt(i);
		delete oi;
		mysearch.GetNext(i);
	}
	mysearch.RemoveAll();

	while (myuser.GetCount()) delete myuser.RemoveHead();
}

#include "UPDialog.h"
// Erstmalige Einrichtung der sqlite-DB
bool createSPDataDB(const CUPDUPDATA* pCUPDUPData)
{
	void** pData = (void**)pCUPDUPData->GetAppData();
	CString strPath				= *(CString*)			pData[0];
	CStatItemList* mysitems		= (CStatItemList*)		pData[1];
	CStatSearchList* mysearch	= (CStatSearchList*)	pData[2];
	
	pCUPDUPData->SetProgress(_T("Übertrage Statistikdaten in das neue Format... "),0);
	pCUPDUPData->AllowCancel(FALSE);
	
	int nTODO = mysitems->GetCount() + mysearch->GetCount();
	int nDONE = 0;



	try {
#ifdef _DEBUG
		DWORD _debug_dwStart = ::GetTickCount();
		DWORD _debug_dwStatItems = 0;
		DWORD _debug_dwStatSearch = 0;
		DWORD _debug_dwEnd = 0;
#endif
			CSQLite sql(strPath);
			BOOL bStatus = TRUE;

			// Transaktion beginnen
			bStatus = sql.Exec("BEGIN;");

			if (!sql.FindTable("STATITEMS")) {
				//#define STATITEM_ATTRIBS_CREATE "REQUEST CHAR[25],SESSIONID CHAR[25],\
				//PRODUCTID CHAR[25], CLIENT VARCHAR[255], BROWSER VARCHAR[255], TYPE CHAR[25],\
				//RTIME CHAR[25],HAENDLERID CHAR[25],KUNDENNR CHAR[25], WKPRODSUM CHAR[25], ADSOURCE CHAR[25]"
				// Anlegen
				bStatus = sql.Exec("CREATE TABLE STATITEMS (\
								   ID AUTOINC,\
								   REQUEST CHAR[25],\
								   SESSIONID CHAR[25],\
								   PRODUCTID CHAR[25],\
								   CLIENT CHAR[255],\
								   BROWSER CHAR[255],\
								   TYPE CHAR[25],\
								   RTIME INTEGER,\
								   HAENDLERID INTEGER,\
								   KUNDENNR CHAR[25],\
								   WKPRODSUM FLOAT,\
								   ADSOURCE CHAR[25],\
								   PRIMARY KEY (ID)\
					)");
				if (!bStatus) throw sql.GetLastSQLError();

				int nLastProcess = 0;
				// Daten eintragen

				if (!sql.Prepare("INSERT INTO STATITEMS ("+CString(STATITEM_ATTRIBS_INSERT)+") VALUES (?,?,?,?,?,?,?,?,?,?,?)")) throw sql.GetLastSQLError();

				POSITION pos2 = mysitems->GetHeadPosition();
				while (pos2) {
					CStatItem* pStatItem = mysitems->GetAt(pos2);
					
					if (!sql.BindText(1, CUtil::ConvDB(pStatItem->request))) throw sql.GetLastSQLError();
					if (!sql.BindText(2, CUtil::ConvDB(pStatItem->sessionid))) throw sql.GetLastSQLError();
					if (!sql.BindText(3, CUtil::ConvDB(pStatItem->productid))) throw sql.GetLastSQLError();
					if (!sql.BindText(4, CUtil::ConvDB(pStatItem->client))) throw sql.GetLastSQLError();
					if (!sql.BindText(5, CUtil::ConvDB(pStatItem->browser))) throw sql.GetLastSQLError();
					if (!sql.BindText(6, CUtil::ConvDB(pStatItem->type))) throw sql.GetLastSQLError();
					if (!sql.BindInt64(7, pStatItem->rtime.GetTime())) throw sql.GetLastSQLError();
					if (!sql.BindInt(8, atoi(pStatItem->haendlerid))) throw sql.GetLastSQLError();
					if (!sql.BindText(9, CUtil::ConvDB(pStatItem->kundennr))) throw sql.GetLastSQLError();
					if (!sql.BindText(10, (pStatItem->wkprodsum != "" ? pStatItem->wkprodsum : "0" ))) throw sql.GetLastSQLError();
					if (!sql.BindText(11, CUtil::ConvDB(pStatItem->adsource))) throw sql.GetLastSQLError();

					if (!sql.Step()) throw sql.GetLastSQLError();
					if (!sql.Reset()) throw sql.GetLastSQLError();
					
					nDONE++;

					//nDONE, nTODO
					int nProcess = (int)((float)nDONE / (float)nTODO * 100.);
					if (nProcess > nLastProcess) {
						CString strProcess = "";
						strProcess.Format("Übertrage Statistikdaten in das neue Format... (%d %%)", nProcess);
						pCUPDUPData->SetProgress(strProcess, nProcess);
					}
					nLastProcess = nProcess;

					mysitems->GetNext(pos2);
				}

				sql.Finalize();
					
				if (!sql.Exec("CREATE INDEX STATIDX1 ON STATITEMS (RTIME)")) AfxMessageBox(sql.GetLastSQLError());
				//if (!sql.Exec("CREATE INDEX STATIDX2 ON STATITEMS (ADSOURCE)")) AfxMessageBox(sql.GetLastSQLError());
				//if (!sql.Exec("CREATE INDEX STATIDX3 ON STATITEMS (KUNDENNR)")) AfxMessageBox(sql.GetLastSQLError());
				//if (!sql.Exec("CREATE INDEX STATIDX4 ON STATITEMS (PRODUCTID)")) AfxMessageBox(sql.GetLastSQLError());
				//if (!sql.Exec("CREATE INDEX STATIDX5 ON STATITEMS (RTIME)")) AfxMessageBox(sql.GetLastSQLError());

				TRACE("_DEBUG: Tabelle STATITEMS erfolgreich angelegt und befüllt...\n");
			}
		
#ifdef _DEBUG
		_debug_dwStatItems = ::GetTickCount();
#endif
			
			if (!sql.FindTable("STATSEARCH")) {
				
				// Anlegen
				bStatus = sql.Exec("CREATE TABLE STATSEARCH (\
				    ID AUTOINC,\
					BROWSER VARCHAR[255],\
					CLIENT VARCHAR[255],\
					FOUNDCNT INTEGER,\
					HAENDLERID INTEGER,\
					KUNDENNR CHAR[25],\
					REQUEST CHAR[25],\
					RTIME INTEGER,\
					SEARCHWORD CHAR[255],\
					SESSIONID CHAR[25],\
					STATUS CHAR[25],\
					TYPE CHAR[25],\
					PRIMARY KEY (ID)\
				)");
				if (!bStatus) throw sql.GetLastSQLError();

				int nLastProcess = 0;

				if (!sql.Prepare("INSERT INTO STATSEARCH (BROWSER,CLIENT,FOUNDCNT,HAENDLERID, \
						KUNDENNR,REQUEST,RTIME,SEARCHWORD,SESSIONID,STATUS,TYPE) VALUES \
						(?,?,?,?,?,?,?,?,?,?,?)")) throw sql.GetLastSQLError();

				// Daten eintragen
				POSITION pos2 = mysearch->GetHeadPosition();
				while (pos2) {
					CStatSearch* pStatSearch = mysearch->GetAt(pos2);
					
					if (!sql.BindText(1, CUtil::ConvDB(pStatSearch->browser))) throw sql.GetLastSQLError();
					if (!sql.BindText(2, CUtil::ConvDB(pStatSearch->client))) throw sql.GetLastSQLError();
					if (!sql.BindInt(3, atoi(pStatSearch->foundcnt))) throw sql.GetLastSQLError();
					if (!sql.BindInt(4, atoi(pStatSearch->haendlerid))) throw sql.GetLastSQLError();
					if (!sql.BindText(5, CUtil::ConvDB(pStatSearch->kundennr))) throw sql.GetLastSQLError();
					if (!sql.BindText(6, CUtil::ConvDB(pStatSearch->request))) throw sql.GetLastSQLError();
					if (!sql.BindInt64(7, pStatSearch->rtime.GetTime())) throw sql.GetLastSQLError();
					if (!sql.BindText(8, CUtil::ConvDB(pStatSearch->searchword))) throw sql.GetLastSQLError();
					if (!sql.BindText(9, CUtil::ConvDB(pStatSearch->sessionid))) throw sql.GetLastSQLError();
					if (!sql.BindText(10, CUtil::ConvDB(pStatSearch->status))) throw sql.GetLastSQLError();
					if (!sql.BindText(11, CUtil::ConvDB(pStatSearch->type))) throw sql.GetLastSQLError();


					if (!sql.Step()) throw sql.GetLastSQLError();
					if (!sql.Reset()) throw sql.GetLastSQLError();

					nDONE++;

					//nDONE, nTODO
					int nProcess = (int)((float)nDONE / (float)nTODO * 100.);
					if (nProcess > nLastProcess) {
						CString strProcess = "";
						strProcess.Format("Übertrage Statistikdaten in das neue Format... (%d %%)", nProcess);
						pCUPDUPData->SetProgress(strProcess, nProcess);
					}
					nLastProcess = nProcess;

					mysearch->GetNext(pos2);
				}

				sql.Finalize();
				
				if (!sql.Exec("CREATE INDEX SEARCHIDX1 ON STATSEARCH (RTIME)")) AfxMessageBox(sql.GetLastSQLError());
				
				TRACE("_DEBUG: Tabelle STATSEARCH erfolgreich angelegt und befüllt...\n");
			}

#ifdef _DEBUG
		_debug_dwStatSearch = ::GetTickCount();
#endif

			if (!sql.FindTable("STATUSERS")) {
				
			}

			if (!sql.FindTable("SETTINGS")) {
				if (!sql.Exec("CREATE TABLE SETTINGS (\
					MYKEY VARCHAR[255] NOT NULL,\
					MYVAL VARCHAR[255] NOT NULL,\
					PRIMARY KEY (MYKEY)\
					)")) throw sql.GetLastSQLError();

				// Standard-Einstellungen eintragen //////////////////////////////////////////////////////////////
				// LIMIT_STATS = -1 || 0 || n mit (-1 = alle speichern, 0 = keine Speichern, n = Anzahl Monate)
				CString stmt = "";
				stmt.Format("INSERT INTO SETTINGS (MYKEY, MYVAL) VALUES ('VERSION', '%d')", SCHEMA_SQLITE);
				sql.Exec(stmt);
				if (!sql.Exec("INSERT INTO SETTINGS (MYKEY, MYVAL) VALUES ('LIMIT_STATS', '-1')")) throw sql.GetLastSQLError();
			}

			// Transaktion abschliessen
			bStatus = sql.Exec("END;");
			if (!bStatus) throw sql.GetLastSQLError();

#ifdef _DEBUG
		_debug_dwEnd = ::GetTickCount();

		TRACE("\n*** Import der Statistikdaten ins neue Format abgeschlossen.\n");
		TRACE("   StatItems:  %7.02f s für %d Datensätze\n", (_debug_dwStatItems - _debug_dwStart) / 1000., mysitems->GetCount());
		TRACE("   StatSearch: %7.02f s für %d Datensätze\n", (_debug_dwStatSearch - _debug_dwStatItems) / 1000., mysearch->GetCount());
		TRACE("   Gesamt:     %7.02f s\n\n", (_debug_dwEnd - _debug_dwStart) / 1000.);

#endif

		} catch (CString err) {
			AfxMessageBox(err);
		}

	pCUPDUPData->SetProgress(_T("Fertig!"),100);	//Set Both Progress Text and Bar*/
	
	return true;	// Return true to indicate everything has completed successfully
}

// Erstmalige Einrichtung der sqlite-DB
bool updateSPDataDB(const CUPDUPDATA* pCUPDUPData)
{
	void** pData = (void**)pCUPDUPData->GetAppData();
	CString strPath				= *(CString*)			pData[0];
	int	nOldVer					= *(int*)				pData[1];
	CStatItemList* mysitems		= (CStatItemList*)		pData[2];
	CStatSearchList* mysearch	= (CStatSearchList*)	pData[3];
	
	pCUPDUPData->AllowCancel(FALSE);
	
	int nTODO = 1;
	int nDONE = 0;

	

	try {
		CSQLite sql(strPath);
		BOOL bStatus = TRUE;

		if (nOldVer == 0) {

			/*
				0 -> 1: - Tabellenstrukturen optimiert
						- Neue Tabelle SETTINGS
						- Versionsnummer
			*/

			pCUPDUPData->SetProgress(_T("Versionsupdate Langzeitstatistik... "),0);
			
			if (!sql.Exec("CREATE TABLE SETTINGS (\
					MYKEY VARCHAR[255] NOT NULL,\
					MYVAL VARCHAR[255] NOT NULL,\
					PRIMARY KEY (MYKEY)\
					)")) throw sql.GetLastSQLError();

			// Standard-Einstellungen eintragen //////////////////////////////////////////////////////////////
			// LIMIT_STATS = -1 || 0 || n mit (-1 = alle speichern, 0 = keine Speichern, n = Anzahl Monate)
			CString stmt = "";
			stmt.Format("INSERT INTO SETTINGS (MYKEY, MYVAL) VALUES ('VERSION', '%d')", SCHEMA_SQLITE);
			if (!sql.Exec(stmt)) throw sql.GetLastSQLError();
			if (!sql.Exec("INSERT INTO SETTINGS (MYKEY, MYVAL) VALUES ('LIMIT_STATS', '-1')")) throw sql.GetLastSQLError();
			
			pCUPDUPData->SetProgress(_T("Versionsupdate Langzeitstatistik... "),33);

			// Daten in neue Tabellenstruktur übertragen
			if (!sql.Exec("CREATE TABLE STATITEMS_NEU (\
						ID AUTOINC,\
						REQUEST CHAR[25],\
						SESSIONID CHAR[25],\
						PRODUCTID CHAR[25],\
						CLIENT CHAR[255],\
						BROWSER CHAR[255],\
						TYPE CHAR[25],\
						RTIME INTEGER,\
						HAENDLERID INTEGER,\
						KUNDENNR CHAR[25],\
						WKPRODSUM FLOAT,\
						ADSOURCE CHAR[25],\
						PRIMARY KEY (ID)\
						)")) { throw sql.GetLastSQLError(); }
			if (!sql.Exec("INSERT INTO STATITEMS_NEU ("+CString(STATITEM_ATTRIBS_INSERT)+") SELECT * FROM STATITEMS")) throw sql.GetLastSQLError();
			if (!sql.Exec("CREATE INDEX STATITEMS_IDX1 ON STATITEMS_NEU (RTIME)")) throw sql.GetLastSQLError();
			if (!sql.Exec("DROP TABLE STATITEMS")) throw sql.GetLastSQLError();
			if (!sql.Exec("ALTER TABLE STATITEMS_NEU RENAME TO STATITEMS")) throw sql.GetLastSQLError();

			pCUPDUPData->SetProgress(_T("Versionsupdate Langzeitstatistik... "),66);

			// Daten in neue Tabellenstruktur übertragen
			if (!sql.Exec("CREATE TABLE STATSEARCH_NEU (\
						ID AUTOINC,\
						BROWSER VARCHAR[255],\
						CLIENT VARCHAR[255],\
						FOUNDCNT INTEGER,\
						HAENDLERID INTEGER,\
						KUNDENNR CHAR[25],\
						REQUEST CHAR[25],\
						RTIME INTEGER,\
						SEARCHWORD CHAR[255],\
						SESSIONID CHAR[25],\
						STATUS CHAR[25],\
						TYPE CHAR[25],\
						PRIMARY KEY (ID)\
						)")) { throw sql.GetLastSQLError(); }
			if (!sql.Exec("INSERT INTO STATSEARCH_NEU (BROWSER,CLIENT,FOUNDCNT,HAENDLERID, \
						KUNDENNR,REQUEST,RTIME,SEARCHWORD,SESSIONID,STATUS,TYPE) SELECT * FROM STATSEARCH")) throw sql.GetLastSQLError();
			if (!sql.Exec("CREATE INDEX STATSEARCH_IDX1 ON STATSEARCH_NEU (RTIME)")) throw sql.GetLastSQLError();
			if (!sql.Exec("DROP TABLE STATSEARCH")) throw sql.GetLastSQLError();
			if (!sql.Exec("ALTER TABLE STATSEARCH_NEU RENAME TO STATSEARCH")) throw sql.GetLastSQLError();

			pCUPDUPData->SetProgress(_T("Versionsupdate Langzeitstatistik... "),100);
		}

	} catch (CString err) {
		AfxMessageBox(err);
	}

	pCUPDUPData->SetProgress(_T("Fertig!"),100);	//Set Both Progress Text and Bar*/
	
	return true;	// Return true to indicate everything has completed successfully
}

void CStatObj::Serialize( CArchive& ar )
{
	//es gibt nur ein statobj
	CFile* fp = ar.GetFile();
	CString patho = fp->GetFilePath() + "o";
	CFile* fpo = NULL;

	int mode,fmode;

	try {

		if (ar.IsStoring()) {
			mode = CArchive::store;
			fmode = CFile::modeWrite|CFile::modeCreate;
		}
		else {
			mode = CArchive::load;
			fmode = CFile::modeRead;
		}


		if( ar.IsStoring( ) )
		{
			fpo = new CFile(patho,fmode);
			CArchive aro(fpo,mode,8192*2);

			// Gespeicherte Suchbegriffe ebenso begrenzen wie die Statitems.
			// Vollständiger Datenbestand jetzt in der SQLite DB.
			mysearch.maxentries = mysitems.maxentries;

			mysitems.Serialize(ar);
			myorders.Serialize(aro);
			mysearch.Serialize(ar);
			aro.Close();
		}
		else
		{
			
			int nVersion = ar.GetObjectSchema();
			int k = DOCVER;
			if (nVersion != -1) DOCVER = nVersion;

			mysitems.Serialize(ar);

			if (DOCVER <= 144 )
				myorders.Serialize(ar);
			else {
				fpo = new CFile(patho,fmode);
				CArchive aro(fpo,mode,8192*2);
				myorders.Serialize(aro);
				if (DOCVER < 150 ) { // Bestellnr. eintragen
					POSITION k = myorders.GetTailPosition();
					int cnt = 1;
					while (k) {
 						COrderItem* oi = myorders.GetAt(k);
						oi->m_iOrderNr = ++cnt;
						myorders.GetPrev(k);
					}
				}
				aro.Close();
			}

			mysearch.Serialize(ar);
		
			//myusers aufbauen (hier Besucher)
			POSITION p = mysitems.GetTailPosition();
			CStatItem* si;
			while (p) {
				si = (CStatItem*) mysitems.GetAt(p);
				ScanStatsItem(si);
				mysitems.GetPrev(p);
			}

			{
				BOOL bAbort = FALSE;
				CString strPath = fp->GetFilePath();
				int index = strPath.ReverseFind('.');
				strPath.Delete(index, strPath.GetLength()-index); 
				strPath += ".sqlite";

				BOOL bStatitems = FALSE;
				BOOL bStatsearch = FALSE;
				BOOL bSettings = FALSE;

				int nOldVer = -1;

				// Alle benötigten Tabellen schon angelegt?
				try {
					CSQLite sql(strPath);

					bStatitems = sql.FindTable("STATITEMS");
					bStatsearch = sql.FindTable("STATSEARCH");
					bSettings = sql.FindTable("SETTINGS");

					if (bSettings) {
						CSQLite::dt_resultset rs;
						sql.Select("SELECT MYVAL FROM SETTINGS WHERE MYKEY='VERSION'", &rs);
						if (rs.rows.GetCount()) {
							nOldVer = atoi(rs.rows.GetAt(0)->GetAt(0));
						}
					} else {
						// DB vorhanden, aber keine Settings
						if (bStatitems && bStatsearch) nOldVer = 0;
					}
				} catch (CString err) {
					AfxMessageBox(err);
					bAbort = TRUE;
				}

				if (!bAbort) {
					if (nOldVer < SCHEMA_SQLITE) {
						// Update
						
						// Noch keine DB angelegt
						if (nOldVer == -1) {
							if (! (((CIstoolApp*) AfxGetApp())->AutoFlag) )
								AfxMessageBox("Die Statistikdaten werden nun aufbereitet, sodass Langzeitstatistiken ermöglicht werden.\nUnter \"Online-Daten > Langzeitstatistik > Einstellungen\" können Sie festlegen, für welchen Zeitraum die Statistikdaten vorgehalten werden sollen.\n\nDies ist ein einmaliger Vorgang!");
							void* CUPParams[3] = { &strPath, &mysitems, &mysearch };
							CUPDialog dlg(AfxGetMainWnd()->GetSafeHwnd(), createSPDataDB, &CUPParams, "Bitte warten...", TRUE /* Abbruch erlaubt? */);
							dlg.DoModal();
						}

						// Erste Verion, es wurde noch keine Versionsnummer gespeichert
						if (nOldVer == 0) {
							if (! (((CIstoolApp*) AfxGetApp())->AutoFlag) )
								AfxMessageBox("Die Statistikdaten für die Langzeitstatistik werden optimiert.\nHierdurch werden die Zugriffzeiten auf diese Daten enorm verbessert.\nUnter \"Online-Daten > Langzeitstatistik > Einstellungen\" können Sie festlegen, für welchen Zeitraum die Statistikdaten vorgehalten werden sollen.\n\nDies ist ein einmaliger Vorgang!");
							void* CUPParams[4] = { &strPath, &nOldVer, &mysitems, &mysearch };
							CUPDialog dlg(AfxGetMainWnd()->GetSafeHwnd(), updateSPDataDB, &CUPParams, "Bitte warten...", TRUE /* Abbruch erlaubt? */);
							dlg.DoModal();						
						}

						// Ab hier: if (nOldVer <= XXX)
					}			
				}
			}
		}
		if (fpo) {
			pISTOOLDOC->ReleaseFile(fpo, FALSE);
		}
	}
	catch (CFileException* fe) 
	{
		CString errmsg = CUtil::ProcessFileException(fe);
		AfxMessageBox(errmsg);				
	}
}

// falls Session schon vorhanden CStatUser aktualisieren
void CStatObj::ScanStatsItem(CStatItem* si) {
	if (!si->sessionid.IsEmpty()) {
		POSITION p = myuser.GetHeadPosition();
		CTimeSpan dt(0);
		int userfound = 0;
		// nicht weiter als 30 Min zurück
		while (p && (dt.GetTotalMinutes() < 30)) {
			CStatUser *pp = myuser.GetAt(p);
			dt = si->rtime - pp->rtime;
			if (dt.GetTotalMinutes() < 30) {
				if (si->sessionid == pp->sessionid) { // user gefunden
					pp->sessionlength = (int) dt.GetTotalMinutes() + 1;
					if ((si->request).Left(strlen("order")) == "order") ++pp->ordercnt;
					if ((si->request).Left(strlen("placecart")) == "placecart") ++pp->incartcnt;
					userfound = 1;
					break;
				}
			}
			myuser.GetNext(p);
		}
		if (!userfound) {
			CStatUser *pu = new CStatUser(si->client,si->browser,si->sessionid,0,si->rtime,si->haendlerid,si->kundennr);
			if ((si->request).Left(strlen("placecart")) == "placecart")	++pu->incartcnt;
			if ((si->request).Left(strlen("order")) == "order") ++pu->ordercnt; // kann eigentlich nicht vorkommen
			myuser.AddHead(pu);
		}
	}
}


BOOL CStatObj::Create(CIstoolDoc * pd)
{
	pdoc = pd;
	CProgressDlg dlg(IDS_PRG_READFILES);
	CShop *ps = &(pd->m_shop);
	DatenLadenDlg dl_dlg;
	CString uploadpath;
	//lokale Datei
	m_statfile = ps->m_Catalog + "\\" + LOGFILE_ONLINEDATEN;
	int size;
	CString strServerName = "";
	INTERNET_PORT nPort;

//	goto parse_logfile;   

	if (ps->m_destin) { // FTP Einrichten
		CString strObject;
		DWORD dwServiceType;
		if (ps->m_ftpserver.IsEmpty()) {
				pdoc->m_shop.myMsgBox("kein FTP-Server angegeben", MB_OK);
				return FALSE;
		}
		if (!AfxParseURL(ps->m_ftpserver, dwServiceType, strServerName, strObject, nPort))
		{
			// try adding the "ftp://" protocol
			CString strFtpURL = _T("ftp://");
			strFtpURL += ps->m_ftpserver;
			if (!AfxParseURL(strFtpURL, dwServiceType, strServerName, strObject, nPort)) {	
				pdoc->m_shop.myMsgBox("ungültige URL (FTP-Server)", MB_OK);
				return FALSE;
			}
		}
		if ((dwServiceType == INTERNET_SERVICE_FTP) && !strServerName.IsEmpty())
		{
			// Anzahl Zeilen lesen
			if ((size = logdown("2",dl_dlg.m_zeilen)) < 0) return FALSE;

			int result;
			int zeilen = atoi(dl_dlg.m_zeilen);

			if (!ps->auto_download) { //manuell
				if (dl_dlg.DoModal()!=IDOK) return FALSE;
				result = dl_dlg.result;
			} else { // automatisch
				if (zeilen >= ps->auto_download_lines)
					result = 1; //umkopieren
				else
					result = 2; //aus logdatei
			}
			dlg.Create();  //progress Dialog
			dlg.SetStep(4);


			CString uploadroot;
			uploadroot = ps->m_ftpwwwroot + "/" + ps->CgiOnServer;

			if (result == 1) {
				uploadpath = uploadroot + "/" + LOGFILE_SERVER_TEMP;
				if ((size = logdown("1",dl_dlg.m_zeilen)) < 0)
				  return FALSE;
			}
			if (result == 2) {
				uploadpath = uploadroot + "/" + LOGFILE_SERVER;
			}
			if (result == 3) {
				uploadpath = uploadroot + "/" + LOGFILE_SERVER_TEMP;
			}
		} else {
			pdoc->m_shop.myMsgBox("ungültige URL (FTP-Server)", MB_OK);
			return FALSE;
		}
		dlg.StepIt();
	
		// Ab hier: shoplog.txt downloaden
        int nTries = 0;
		BOOL bRetry = TRUE;
		CString err = "";
		DWORD dwStatus = FTP_DL_OK;
		// Versuch Datei herunterzuladen, 2 Versuche
		do {
			nTries++;
			dwStatus = CFtpUtils::DownloadFile(strServerName, ps->m_username, ps->decrypt(ps->m_password), 
				uploadpath, m_statfile, &err, &dlg, nPort, ps->ftp_passive);
			
			// Falls ok, oder Quelldatei gefunden: NICHT nochmals versuchen
			if ((dwStatus == FTP_DL_OK) ||
				(dwStatus == FTP_DL_ERR_SRC_NOT_FOUND)) 
			{
				bRetry = FALSE;
			} else {
				bRetry = TRUE;
			}
			
			if (dwStatus != FTP_DL_OK) {
				CString msg = ""; msg.Format("(%d. Versuch) %s", nTries, err);
				pdoc->m_shop.myMsgBox(msg, MB_ICONEXCLAMATION);
			}
		} while (bRetry && (nTries < 2));

		// Auch nach mehreren Versuchen konnte die Datei nicht heruntergeladen werden... Abbruch!
		if (dwStatus != FTP_DL_OK) {
			pdoc->m_shop.myMsgBox("Vorgang wird abgebrochen. Online-Daten werden nicht eingelesen!", MB_ICONEXCLAMATION);
			return FALSE;
		}
		
	} else  {
		// logfile einlesen (lokal)
		// Lokal wird direkt aus der liveview.txt gelesen.
		m_statfile = ps->m_Catalog + "\\" + LOGFILE_LIVEVIEW;
//		CopyFile( ps->m_Catalog + "\\" + LOGFILE_LIVEVIEW, m_statfile,FALSE);
	}

//parse_logfile:
//	ps->m_destin = 0;
	/*
		shoplog.txt oder lokale shoplog.txt wurde erfolgreich als temp-shoplog.txt ausgegeben
		Ab hier kann die Datei dann jetzt geparsed werden.
	*/
		try {
			CStdioFile* fr = new CStdioFile(m_statfile,	CFile::modeRead | CFile::typeText );
			CStatItem* x;
			COrderItem* y;
			CStatSearch *z;
			CUserData *u;
			CString l;
			int cntnew = 0;
			int neworders = 0;
			int newusers = 0;
			int chgusers = 0;
			int sqlstmnts = 0;


			// newone zurücksetzen
			POSITION p = myorders.GetHeadPosition();
			while (p) {
				COrderItem *o = myorders.GetAt(p);
				o->newone = 0;
				myorders.GetNext(p);
			}
			// wenn aus liveview gelesen kein Step, weil Dialog nicht vorhanden
			if (ps->m_destin) dlg.StepIt();
			// try to connect Database
			if (mysitems.ConnectStr.GetLength() && mysitems.usedatabase) {
				if (!mysitems.m_pdb)
					mysitems.m_pdb = new CDBDef();
				if (mysitems.m_pdb->IsOpen())
					mysitems.m_pdb->Close();
				mysitems.m_pdb->Open(mysitems.ConnectStr);
			}

			while (fr->ReadString(l)) {
				if ((l.GetLength() > 1) && (l[1] == ',')) {
					if ((l[0] == 'I') || (l[0] == 'X'))
					{ //Bestellung unverschlüsselt/verschlüsselt
						y = new COrderItem(TRUE);
						y->m_tempobject = TRUE;
						if (myorders.IsEmpty()) {
							y->Create(l,pd,NULL);
							++neworders;
							y->m_tempobject = FALSE;
							myorders.AddHead(y);
						} else	{
							if (y->Create(l,pd,myorders.GetHead())) {
 								++neworders;
								y->m_tempobject = FALSE;
								myorders.AddHead(y);
							} else delete y;
						}
					} else if (l[0] == 'R') { // Statistik
 						x = new CStatItem();
  	 					if (x->Create(l))
							if ((mysitems.IsEmpty()) || (x->IsNewer(mysitems.GetHead())) ) {
								ScanStatsItem(x);
								++cntnew;
								if (!mysitems.AddNewItem(x,mysitems.m_pdb,true)) {
									mysitems.m_pdb = NULL; //nicht mehr in DB schreiben
								};
							}
							else
								delete x;
						else
							delete x;
					} else if (l[0] == 'S') { // Searchwords
						z = new CStatSearch();
	 					if (z->Create(l))
							if ((mysearch.IsEmpty()) || (z->IsNewer(mysearch.GetHead())) ) {
								++cntnew;
								mysearch.AddHead(z);
							}
							else
								delete z;
						else
							delete z;
					} else if ((l[0] == 'J') || (l[0] == 'Y')) {  // Benutzeranmeldung
						//unverschlüsselt/verschlüsselt
						u = new CUserData();
	 					if (u->CreateOnline(l))
							if ((pd->myuserlist.IsEmpty()) || (u->IsNewerOnline(pd->myuserlist)) ) {
								++newusers;
								pd->myuserlist.AddHead(u);
							}
					/* sre (17.03.2003)
					   Da der Destruktor die Kundennummer in eine "zu löschen" Liste einträgt
					   würde beim nächsten Hochladen der Kunde online gelöscht.
					   An dieser Stelle ist das aber gar nicht gewünscht, sondern es
					   soll nur Speicherplatz freigegeben werden.
					   Mit dem Ausblenden von 'delete' wird der Speicher nicht mehr
					   freigegen, das sollte aber kein Problem sein.
							else
								delete u;
						else
							delete u;
					*/
					} else if ((l[0] == 'K') || (l[0] == 'Z')) {  // Änderung Benutzerdaten
						//unverschlüsselt/verschlüsselt
						CUserData::UpdateUserOnline(l,pd->myuserlist);
						++chgusers;
					}
					else if ((l[0] == 'Q') || (l[0] == 'L'))
					{ //SQL unverschlüsselt/verschlüsselt
						SQLtoDataObj sdo(pdoc);
						if (sdo.Create(l))
							++sqlstmnts;
					}
				}
			}
			fr->Close();

			CString cnt;
			cnt.Format("%d neue Aufträge hinzugefügt\n%d neue Zeilen hinzugefügt\n\
%d neue Benutzeranmeldungen\n%d Änderung der Benutzerdaten\n%d Direkte SQL Statements\n",
neworders, cntnew, newusers, chgusers, sqlstmnts);
 			pdoc->m_shop.myMsgBox(cnt,MB_ICONINFORMATION);
		}
		catch ( CFileException* e )
		{
			pdoc->m_shop.myMsgBox("Konnte Logfile nicht lesen\n" + e->m_cause,MB_ICONEXCLAMATION);
			return FALSE;
		}
//	}
	return TRUE;
}

CString CStatObj::GetTimeSpan()
{
	CString TimeSpan;
	if (!mysitems.IsEmpty()) {
		TimeSpan += mysitems.GetTail()->rtime.Format("%d.%m.%y") + "-" + 
					mysitems.GetHead()->rtime.Format("%d.%m.%y");
	} else TimeSpan ="(keine Einträge)";
	return TimeSpan;
}


int CStatObj::logdown(CString code,CString &lines)
{
	CWaitCursor cursor;	// this will automatically display a wait cursor
	CString bytes;
	CString doc;
	CInternetSession* InetSession = NULL;
	try
	{
		InetSession = new CInternetSession();
		CString key;
		key.Format("%d",CUtil::GetOldLicenseKey(pdoc->m_shop.WebServer,pdoc->m_shop.LicenseKey)/31917);
		if (pdoc->m_shop.CgiOnSrvAlias.IsEmpty()) {
			doc = pdoc->m_shop.WebServer + "/"
				+ pdoc->m_shop.CgiOnServer + "/" + CC_iboshop + "?logdown,"
				+ key + "," + code;
		} else {
			doc = pdoc->m_shop.WebServer + "/"
				+ pdoc->m_shop.CgiOnSrvAlias + "/" + CC_iboshop + "?logdown,"
				+ key + "," + code;
		}
		if (!doc.Find("https://",0)) { doc.Delete(4,1); } // s aus https entfernen


		CHttpFile* httpfile = (CHttpFile*)InetSession->OpenURL(doc);
		DWORD dwStatusCode = 0;

		// HTTP Status Code prüfen
		if (httpfile->QueryInfoStatusCode(dwStatusCode)) {
			if (((dwStatusCode < 200) || (dwStatusCode > 299))) { // 200-299: Success
				CString strMsg = "";
				httpfile->QueryInfo(HTTP_QUERY_STATUS_TEXT, strMsg, NULL);
				CString nr = "";
				nr.Format("HTTP Status Code: %d\nHTTP Status Text: %s\n",dwStatusCode, strMsg);
				pdoc->m_shop.myMsgBox(doc + "\nKann iboshop nicht erreichen\n\n" + nr, MB_OK);
				InetSession->Close();
				delete InetSession;
				return -1;
			}
		} else {
			CString nr;
			nr.Format("Windows-Fehlernummer: %d", dwStatusCode);
			pdoc->m_shop.myMsgBox(doc + "\nKann HTTP Status Code nicht überprüfen\n" + nr, MB_OK);
			InetSession->Close();
			return -1;
		}

		CStdioFile *f = (CStdioFile*)httpfile;
		
		char buffer[1000];
		int rbytes = f->Read(buffer,500);
		CString cbuf(buffer,rbytes);
		int pos = 0;
		CString x1 = CUtil::GetToken(cbuf,";",pos); //dummy
		lines = CUtil::GetToken(cbuf,";",pos);
		bytes = CUtil::GetToken(cbuf,";",pos);
	}
	catch (CInternetException* pEx)	{
		CString nr;
		nr.Format("Windows-Fehlernummer: %d",pEx->m_dwError);
		pdoc->m_shop.myMsgBox(doc + "\nKann iboshop nicht erreichen\n" + nr, MB_OK);
		return -1;
	}
	InetSession->Close();
	delete InetSession;
	return atoi(bytes);
}
// Kurzschreibung
#define QE(A) CUtil::QuoteExport(A)

void CStatObj::ExportAuftrag(CIstoolDoc * pd)
{
	CString FileName;
	BOOL newonly;
	pdoc = pd;


	if (! pd->m_shop.m_exp_csv) {
		char *filter ="Auftrag-Logfile (*.txt)|*.txt|Alle Dateien (*.*)|*.*||";
		CPreviewFileDlg fd(FALSE,NULL,NULL,
			OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST ,filter,IDD_FILEOPENPREVIEW);

		fd.m_ofn.lpstrTitle = "Aufträge exportieren";
		if (pdoc) {
			if (pdoc->m_shop.m_exp_xml_dir != "") {
				fd.m_ofn.lpstrInitialDir = pdoc->m_shop.m_exp_xml_dir;
			} else {
				fd.m_ofn.lpstrInitialDir = pdoc->m_shop.m_Catalog;
			}
		} else {
			fd.m_ofn.lpstrInitialDir = "C:\\";
		}
		fd.m_ofn.lpstrFile = FileName.GetBuffer(_MAX_PATH);


		fd.m_bPreview = pd->m_shop.m_exp_newonly; //default
		if (fd.DoModal() != IDOK) return;
		FileName = fd.GetFileName();
		newonly = fd.m_bPreview;
	}
	else {
		FileName = pd->m_shop.m_exp_csv_file;
		newonly = pd->m_shop.m_exp_newonly;
	}
	CWaitCursor cursor;	// this will automatically display a wait cursor

	if (!FileName.IsEmpty()) {

		CFile* fw = new CFile(FileName,CFile::modeCreate | CFile::modeWrite);

		CString bufstr;
		CString produkt;

		// erste Zeile mit Feldnamen
		bufstr = "primarykey,rtime,sessionid,firma,anrede,name,vorname,LKZ,PLZ,ort,strasse,";
		bufstr +="email,fax,tel,BLZ,konto,type,zahlung,zusatz,browser,client,";
		bufstr +="kundennr,haendlerid,subkatalog";

		POSITION b = CUserData::extra_attrib_name.GetHeadPosition();
		while (b) {
			CCatAttribName *an = CUserData::extra_attrib_name.GetAt(b);
			if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
				bufstr += "," + an->name;
			}
			CUserData::extra_attrib_name.GetNext(b);
		}
		bufstr +=",productid,anzahl,preis\r\n";
		fw->Write(bufstr.GetBuffer(1024),bufstr.GetLength());

		if (!myorders.IsEmpty()) {
			POSITION i = myorders.GetHeadPosition();
			while (i) {
				COrderItem* oi = myorders.GetAt(i);
				CString pk,x;
				// immer ausser wenn kein neuer und nur neue speichern gewählt
				if (!((newonly) && (oi->newone == 0))) { 
					bufstr = ",\""  +
					oi->rtime.Format("%d.%m.%y %H:%M") + "\",\""  +
					oi->sessionid + "\",\""  + 
					oi->firma + "\",\""  + 
					oi->anrede +"\",\""  + 
					oi->name + "\",\"" + 
					oi->vorname + "\",\"" + 
					oi->LKZ + "\",\""  + 
					oi->PLZ + "\",\""  + 
					oi->ort + "\",\""  + 
					oi->strasse + "\",\"" + 
					oi->email   + "\",\"" + 
					oi->fax     + "\",\"" + 
					oi->tel     + "\",\"" + 
					oi->BLZ     + "\",\"" + 
					oi->konto   + "\",\"" + 
					oi->type    + "\",\"" + 
					oi->zahlung + "\",\"" +
					QE(oi->zusatz)  + "\",\"" +
					QE(oi->browser) + "\",\"" +
					QE(oi->client)  + "\",\"" +
					oi->kundennr + "\",\"" +
					oi->haendlerid + "\",\"" +
					oi->subkatalogid + "\"";

					POSITION b = oi->extra_attrib_data_user.GetHeadPosition();
					while (b) {
						CCatAttribData *ab = oi->extra_attrib_data_user.GetAt(b);
						bufstr += ",\"" + QE(ab->GetValue()) + "\"";
						oi->extra_attrib_data_user.GetNext(b);
					}
					bufstr += ",\"";

  					POSITION k = oi->mylist.GetHeadPosition();
					int count = 1;
					while (k) {
						pk.Format("%x",(long) oi->rtime.GetTime());
						x.Format("g%x",atoi(oi->sessionid));
						pk += x;
						x.Format("g%02d",count);
						pk += x;
						COrderList* ol = oi->mylist.GetAt(k);
						produkt = ol->productid + "\",\"" + 
								ol->count + "\",\"" + 
								ol->price + "\"\r\n";
						produkt = pk + bufstr + produkt; 
						fw->Write(produkt.GetBuffer(1024),produkt.GetLength());
						oi->mylist.GetNext(k);
						++count;
					}
				}
				myorders.GetNext(i);
			}
		}
		fw->Close();
	}
	if (pd->m_shop.m_exp_xml) {
		CString extension = "xml"; //default
		// Dateiendung aus Bestelldatenvorlag des Standardhaendlers
		// ermitteln.
		POSITION p = pd->myhaendlerlist.GetHeadPosition();
		while(p) {
			CHaendlerData* hl = pd->myhaendlerlist.GetAt(p);
			if (hl->Getstandard()) {
				extension = hl->m_bestelldaten_vorl.GetExtension();
				break;
			}
			pd->myhaendlerlist.GetNext(p);
		}
		if (!myorders.IsEmpty()) {
			POSITION i = myorders.GetHeadPosition();
			while (i) {
				COrderItem* oi = myorders.GetAt(i);
				// immer ausser wenn kein neuer und nur neue speichern gewählt
				if (!((newonly) && (oi->newone == 0))) { 
					if (!oi->xmlorder.IsEmpty()) {
						CString wbuffer = oi->xmlorder;	
						if ((extension != "xml") || pd->m_shop.m_exp_xmltoansi) {
							wbuffer = CUtil::UTF8toANSI(wbuffer);
						}

						// 2 Ziffern (Sekunden) an Sessionid anhängen.
						// Dadurch werden mehrere Aufträge / Datenänderungen pro Minute und Sessionid korrekt verarbeitet.
						CString mspostfix = "";
						mspostfix.Format("%02d", oi->rtime.GetSecond());

						CString bufstr = oi->rtime.Format("%y-%m-%d-%H-%M--") +	oi->sessionid + mspostfix + "." + extension; 
					    CString filename  = pd->m_shop.m_exp_xml_dir + "\\" + bufstr; 
						TRY
						{	
							CStdioFile* f = new CStdioFile(filename, CFile::modeCreate | CFile::modeWrite | CFile::typeText );
							f->WriteString(wbuffer);
							f->Close();
							delete f;
						}
						CATCH( CFileException, e )
						{
							CString err;
							err.Format("Fehler: %d",e->m_cause);
							AfxMessageBox("Fehler beim Erstellen der Export XML-Dateien\n" + filename + "\n" + err,
							MB_ICONEXCLAMATION);
						}
						END_CATCH

					}
				}
				myorders.GetNext(i);
			}
#define PERLSCRIPT "postprocess.pl"
			CString perl = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\..\\perl\\bin\\perl.exe";
			CString perlscript = pd->m_shop.m_exp_xml_dir + "\\" + PERLSCRIPT;
			if (CUtil::FileExists(perlscript)) {

				// Die Pfade dürfen auch relativ angegeben werden
				// deshalb hier sicherstellen, dass immer die absoluten benutzt werden!
				char dir_abs[MAX_PATH];
				char perlscript_abs[MAX_PATH];
				LPTSTR pPath;
				GetFullPathName(pd->m_shop.m_exp_xml_dir, MAX_PATH, dir_abs, &pPath);
				GetFullPathName(perlscript, MAX_PATH, perlscript_abs, &pPath);

				CUtil::StartProgram(perl,dir_abs, perlscript_abs, TRUE /*auf beenden warten*/);
			}
		}
	}
}


void CStatObj::ExportStatistik(CIstoolDoc * pd)
{
	char *filter ="Statistik-Datei (*.txt)|*.txt|Alle Dateien (*.*)|*.*||";
	pdoc = pd;

	CString FileName;
	
	CFileDialog fd(FALSE,NULL,NULL,
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST ,filter); 
	CString title;
	fd.m_ofn.lpstrTitle = "Statistik exportieren";

	if (pdoc) {
		if (pdoc->m_shop.m_exp_xml_dir != "") {
			fd.m_ofn.lpstrInitialDir = pdoc->m_shop.m_exp_xml_dir;
		} else {
			fd.m_ofn.lpstrInitialDir = pdoc->m_shop.m_Catalog;
		}
	} else {
		fd.m_ofn.lpstrInitialDir = "C:\\";
	}

	fd.m_ofn.lpstrFile = FileName.GetBuffer(_MAX_PATH);

	if (fd.DoModal() == IDOK) {
		CWaitCursor cursor;	// this will automatically display a wait cursor

		CFile* fw = new CFile(fd.GetFileName(),CFile::modeCreate | CFile::modeWrite);
		CString bufstr;

		// erste Zeile mit Feldnamen
		bufstr = "primarykey,rtime,sessionid,type,request,productid,browser,client,kundennr,haendlerid\r\n";
		fw->Write(bufstr.GetBuffer(1024),bufstr.GetLength());

		if (!mysitems.IsEmpty()) {
		
			POSITION i = mysitems.GetHeadPosition();
			while (i) {
				CStatItem* oi = mysitems.GetAt(i);
				CString pk,x;
				pk.Format("%x",(long) oi->rtime.GetTime());
				x.Format("g%x",atoi(oi->sessionid));
				pk += x; 
				bufstr = pk + "," + oi->rtime.Format("%d.%m.%y %H:%M") + ",\""  +
				oi->sessionid + "\",\""  + 
				oi->type + "\",\"" + 
				oi->request + "\",\"" + 
				oi->productid + "\",\"" + 
				oi->browser + "\",\"" +
				oi->client + "\",\"" + 
				oi->kundennr + "\",\"" +
				oi->haendlerid + "\"\r\n";
				fw->Write(bufstr.GetBuffer(1024),bufstr.GetLength());
				mysitems.GetNext(i);
			}
		}
		fw->Close();
	}
}

void CStatObj::ExportSuch(CIstoolDoc * pd)
{
	char *filter ="Such-Datei (*.txt)|*.txt|Alle Dateien (*.*)|*.*||";
	pdoc = pd;

	CString FileName;

	CFileDialog fd(FALSE,NULL,NULL,
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST ,filter); 
	CString title;
	fd.m_ofn.lpstrTitle = "Suchdaten exportieren";
	if (pdoc) {
		if (pdoc->m_shop.m_exp_xml_dir != "") {
			fd.m_ofn.lpstrInitialDir = pdoc->m_shop.m_exp_xml_dir;
		} else {
			fd.m_ofn.lpstrInitialDir = pdoc->m_shop.m_Catalog;
		}
	} else {
		fd.m_ofn.lpstrInitialDir = "C:\\";
	}
	
	fd.m_ofn.lpstrFile = FileName.GetBuffer(_MAX_PATH);

	if (fd.DoModal() == IDOK) {
		CWaitCursor cursor;	// this will automatically display a wait cursor

		CFile* fw = new CFile(fd.GetFileName(),CFile::modeCreate | CFile::modeWrite);
		CString bufstr;

		// erste Zeile mit Feldnamen
		bufstr = "rtime,searchword,foundcnt,browser,client,kundennr,haendlerid\r\n";
		fw->Write(bufstr.GetBuffer(1024),bufstr.GetLength());

		if (!mysearch.IsEmpty()) {
		
			POSITION i = mysearch.GetHeadPosition();
			while (i) {
				CStatSearch* oi = mysearch.GetAt(i);
				bufstr = oi->rtime.Format("%d.%m.%y %H:%M") + ",\""  +
				oi->searchword + "\",\"" + 
				oi->foundcnt + "\",\"" + 
				oi->browser + "\",\"" +
				oi->client + "\",\"" +
				oi->kundennr + "\",\"" +
				oi->haendlerid + "\"\r\n";
				fw->Write(bufstr.GetBuffer(1024),bufstr.GetLength());
				mysearch.GetNext(i);
			}
		}
		fw->Close();
	}
}

//////////////////////////////////////////////////////////////////////
// OrderList
//////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL( COrderList, CObject, VERSIONABLE_SCHEMA | SCHEMA)

COrderList::COrderList(CString pcnt,CString pprice, CString pbaseid,CString listid1, CString listid2,
					CString pcustomprice, CArray<CString> &exdatastring, int iPosition, int NotifyType)
{
	CIstoolDoc *pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();

	//setzt it,si,found,foundsi
	productid = ItemIdText(pbaseid,listid1,listid2);

	price = pprice;
	count = pcnt;
	baseid= pbaseid;
	customprice = pcustomprice;
	position = iPosition;
 
	// if                then        else
	listid1.IsEmpty() ? list1 = -1 : list1 = atoi(listid1);
	listid2.IsEmpty() ? list2 = -1 : list2 = atoi(listid2);

	status = 1;
	Modified = CTime::GetCurrentTime();

	// Benutzerdefinierte Felder COrderList
	POSITION a = COrderList::extra_attrib_name.GetHeadPosition();
	while (a) {  // erstes Feld holen
		CCatAttribName *an = COrderList::extra_attrib_name.GetAt(a);
		if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an;
			extra_attrib_data.AddTail(ad);
		} 
		COrderList::extra_attrib_name.GetNext(a);
	}
	// benutzedef Zusatzfelder
	if (exdatastring.GetCount() != extra_attrib_data.GetCount()) {
		pdoc->m_shop.myMsgBox((CString) "Achtung!\nArtikel " + baseid + " Anzahl benutzedefinierte Felder der Auftragsposition stimmt nicht überein");
	}
	int n = 0;
	POSITION ep = extra_attrib_data.GetHeadPosition();
	while (ep) {
		CCatAttribData *ad = extra_attrib_data.GetAt(ep);		
		ad->SetValue(exdatastring[n],this);
		extra_attrib_data.GetNext(ep);
		++n;

	}
	// Lagerbestand aktualisieren
	if (it && !foundsi) { // falls Artikel kein Subitem ist
		// falls Gutschein und Limit gesetzt herunterzählen
		if (it->IsVoucher()) {
			if (atoi(it->getStafm2()) > 0) {
				int c = atoi(it->getStafp2()); 
				if (c > 0) {
					--c;
					CString s;
					s.Format("%d",c);
					it->setStafp2(s);
				}
			}
		}
		POSITION p = CItem::extra_attrib_name.GetHeadPosition();
		CCatAttribName *np;
		while (p) {
			np = CItem::extra_attrib_name.GetAt(p);
			if ((np->name == (CString) "LBSAUTO") && (NotifyType != AT_MESSAGE) && (NotifyType !=AT_MODIFY_CUSTOMER ) && (NotifyType != AT_CREATE_CUSTOMER)) {
				CString val = it->GetDatabyName("LBSAUTO");
				if (atoi(val) >= 1) { // leeres Feld nicht berücksichtigen
					val.Format("%d",atoi(val) - atoi(pcnt));
					it->SetDatabyName("LBSAUTO",val);
				}
				break;
			}
			CItem::extra_attrib_name.GetNext(p);
		}
	} 
	if (si) {
		POSITION p = CItem::extra_attrib_name.GetHeadPosition();
		CCatAttribName *np;
		while (p) {
			np = CItem::extra_attrib_name.GetAt(p);
			if (np->use_in_subitems) {
				if ((np->name == (CString) "LBSAUTO") && (NotifyType != AT_MESSAGE) && (NotifyType !=AT_MODIFY_CUSTOMER ) && (NotifyType != AT_CREATE_CUSTOMER)) {
					CString val = si->GetDatabyName("LBSAUTO");
					if (atoi(val) >= 1) { // leeres Feld nicht berücksichtigen
						val.Format("%d",atoi(val) - atoi(pcnt));
						si->SetDatabyName("LBSAUTO",val);
					}
					break;
				}
			}
			CItem::extra_attrib_name.GetNext(p);
		}
	}

	{	// Memo1 und Memo2 füllen
		// Memo1: Artikelbeschreibung oder Hauptartikelbeschreibung (falls Var)
		// Memo2: Variantenbeschreibung (falls Var)
		CSubItem *pVar = NULL;
		CItem *pItem = NULL;
		
		POSITION pos = pdoc->mysubitems.GetHeadPosition();
		while (pos) {
			CSubItem* p = pdoc->mysubitems.GetAt(pos);
			if (CString(p->GetIdNr()) == pbaseid) {
				pVar = p;
				break;
			}
			pdoc->mysubitems.GetNext(pos);
		}

		// Jetzt entweder den Artikel suchen, oder den Hauptartikel falls Variante
		CString cmpid = (pVar ? pVar->GetItemRef() : pbaseid);
		pos = pdoc->myitems.GetHeadPosition();
		while (pos) {
			CItem* p = pdoc->myitems.GetAt(pos);
			if (CString(p->GetIdNr()) == cmpid) {
				pItem = p;
				break;
			}
			pdoc->myitems.GetNext(pos);
		}

		if (pItem) memo1 = pItem->GetDescription();
		if (pVar) memo2 = pVar->GetDescription();
	}
}

BOOL COrderList::MatchDatabyDBName(CString strSearch, CStringList *pFields, BOOL bCaseSensitive, BOOL bTeilwort, BOOL bMustStartWith) {
	if (strSearch == "") return FALSE;

	POSITION pos = pFields->GetHeadPosition();
	while (pos) {
		CString strField = pFields->GetAt(pos);
		CString strVal = GetDatabyDBName(strField);
		if (strVal != "na") {

			if (!bCaseSensitive) {
				strSearch.MakeLower();
				strVal.MakeLower();
			}

			if (bTeilwort) {
				int iPos = strVal.Find(strSearch);
				if (bMustStartWith) {
					if (iPos == 0) return TRUE;
				} else {
					if (iPos >= 0) return TRUE;
				}
			} else {
				if (strVal == strSearch) return TRUE;
			}
		}
		pFields->GetNext(pos);
	}

    return FALSE;
}

CString COrderList::GetDatabyDBName(CString col) {
	/* TODO
		#define CN_OITEM_OTIME				"OTIME"
		#define DN_OITEM_OTIME				"Zeitpunkt"
		#define CN_OITEM_SESSIONID			"SESSIONID"
		#define DN_OITEM_SESSIONID			"Sessionid"
		#define CN_OITEM_ORDERNR			"ORDERNR"
		#define DN_OITEM_ORDERNR			"Bestell-Nr."
	*/
	if (col ==  CN_OITEM_ITEMID) return baseid;
	else if (col == CN_OITEM_ITEMLIST1) return GetList1();
	else if (col == CN_OITEM_ITEMLIST2) return GetList2();
	else if (col == CN_OITEM_POSITION) {
		CString tmp = ""; tmp.Format("%d", position);
		return tmp;
	}
	else if (col == CN_OITEM_ITEMMEMO1) return memo1;
	else if (col == CN_OITEM_ITEMMEMO2) return memo2;
	else if (col == CN_OITEM_COUNT) return count;
	else if (col == CN_OITEM_PRICE) return price;
	//this->Modified umwandeln...
	//this->Sessionid oder sowas ähnliches gibts nicht...
	else if (col == CN_OITEM_STATUS) {
		CString tmp = ""; tmp.Format("%d", status);
		return tmp;
	} else {
		POSITION p = extra_attrib_data.GetHeadPosition();
		while (p) {
				CCatAttribData *ad = extra_attrib_data.GetAt(p);
				if (ad->np->name == col) return ad->GetValue();
				extra_attrib_data.GetNext(p);
		}
	}

	return "na";
}

CString COrderList::GetDatabyName(CString name) {
	 // Benutzerdefinierte Felder suchen
	POSITION p = extra_attrib_data.GetHeadPosition();
	while (p) {
			CCatAttribData *ad = extra_attrib_data.GetAt(p);
			if (ad->np->name == name) return ad->GetValue();
			extra_attrib_data.GetNext(p);
	}
	return "na"; // nichts gefunden
}

void COrderList::SetDatabyDBName(CString col, CString val) {

	/* TODO
		#define CN_OITEM_OTIME				"OTIME"
		#define DN_OITEM_OTIME				"Zeitpunkt"
		#define CN_OITEM_SESSIONID			"SESSIONID"
		#define DN_OITEM_SESSIONID			"Sessionid"
		#define CN_OITEM_ORDERNR			"ORDERNR"
		#define DN_OITEM_ORDERNR			"Bestell-Nr."
	*/
	//if (col ==  CN_OITEM_ITEMID) // Primärschlüssel nicht ändern
	if (col == CN_OITEM_ITEMLIST1) this->list1 = atoi(val);
	else if (col == CN_OITEM_ITEMLIST2) this->list2 = atoi(val);
	else if (col == CN_OITEM_POSITION) this->position = atoi(val);
	else if (col == CN_OITEM_ITEMMEMO1) memo1 = val;
	else if (col == CN_OITEM_ITEMMEMO2) memo2 = val;
	else if (col == CN_OITEM_COUNT) count = val;
	else if (col == CN_OITEM_PRICE) price = val;
	//this->Modified umwandeln...
	//this->Sessionid oder sowas ähnliches gibts nicht...
	else if (col == CN_OITEM_STATUS) status = atoi(val);
	//this->ordernr oder sowas ähnliches gibts nicht...

	// hier nur benutzerdefiniert 
	POSITION p = extra_attrib_data.GetHeadPosition();
	while (p) {
		CCatAttribData *ad = extra_attrib_data.GetAt(p);
		if (ad->np->name == col) {
			ad->SetValue(val,this);
			return;
		}
		extra_attrib_data.GetNext(p);
	}
}

// Rückgabe True, wenn Column mit Value gefunden wird
BOOL COrderList::TestDataByDBName(CString col, CString val) {
	/* TODO
		#define CN_OITEM_OTIME				"OTIME"
		#define DN_OITEM_OTIME				"Zeitpunkt"
		#define CN_OITEM_SESSIONID			"SESSIONID"
		#define DN_OITEM_SESSIONID			"Sessionid"
		#define CN_OITEM_ORDERNR			"ORDERNR"
		#define DN_OITEM_ORDERNR			"Bestell-Nr."
	*/
	if (col ==  CN_OITEM_ITEMID) return (val == baseid);
	else if (col == CN_OITEM_ITEMLIST1) return (val == GetList1());
	else if (col == CN_OITEM_ITEMLIST2) return (val == GetList2());
	else if (col == CN_OITEM_POSITION) {
		CString tmp = ""; tmp.Format("%d", position);
		return (val == tmp);
	}
	else if (col == CN_OITEM_ITEMMEMO1) return (val == memo1);
	else if (col == CN_OITEM_ITEMMEMO2) return (val == memo2);
	else if (col == CN_OITEM_COUNT) return (val == count);
	else if (col == CN_OITEM_PRICE) return (val == price);
	//this->Modified umwandeln...
	//this->Sessionid oder sowas ähnliches gibts nicht...
	else if (col == CN_OITEM_STATUS) {
		CString tmp = ""; tmp.Format("%d", status);
		return (val == tmp);
	}
	//this->ordernr oder sowas ähnliches gibts nicht...

	return FALSE;
}


CCatAttribNameList COrderList::extra_attrib_name;

CItem* COrderList::it = NULL;
CSubItem* COrderList::si = NULL;
BOOL COrderList::found = FALSE;
BOOL COrderList::foundsi = FALSE;


COrderList::COrderList()
{
	Modified = CTime(1); // 0 nicht als Standard
	status = 0;
	list1 = -1;
	list2 = -1;
	position = 0;
}

CString COrderList::Tablename = "OITEMS";

COrderList::~COrderList()
{

}


CString COrderList::ItemIdText(CString baseid,CString listid1,CString listid2) {
   
	CIstoolDoc *pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();
	it = NULL;
	si = NULL;
	found = FALSE;
	foundsi = FALSE;
	int position = 0;

	if (listid1 == (CString)"-1") listid1 = "";
	if (listid2 == (CString)"-1") listid2 = "";


	POSITION p = pdoc->myitems.GetHeadPosition();
	while (p) {
		it = pdoc->myitems.GetAt(p);
		if ((CString) it->GetIdNr() == baseid) {
			found = true; break;}	
		pdoc->myitems.GetNext(p);
	}

	if (!found) { //Subitems (Varianten)
		POSITION p = pdoc->mysubitems.GetHeadPosition();
		while (p) {
			si = pdoc->mysubitems.GetAt(p);
			if ((CString) si->GetIdNr() == baseid) {
				foundsi = true; break;}	
			pdoc->mysubitems.GetNext(p);
		}
		if (foundsi) found  = true;
	}

	if (!found) {
		//pdoc->m_shop.myMsgBox((CString) "Achtung!\nArtikel " + baseid + " ist nicht (mehr) im Katalog vorhanden.");
		it = NULL;
		si = NULL;
	}

	if (si && foundsi) {
		it = NULL;
		BOOL found = FALSE;
		CString mid=si->GetItemRef(); //Hauptartikel finden
		POSITION p = pdoc->myitems.GetHeadPosition();
		while (p) {
			it = pdoc->myitems.GetAt(p);
			if ((CString) it->GetIdNr() == mid) {
				found = true; break;}	
			pdoc->myitems.GetNext(p);
		}
		if (!found) it = NULL;
	}

	if (!listid1.IsEmpty() && it) {
		//mit list1 passende Liste finden 
		CString list1 = it->GetListbox1();
		CAList *li = NULL;
		BOOL found = FALSE;
		if (!list1.IsEmpty()) {
			POSITION p = pdoc->myalists.GetHeadPosition();
			while (p) {
				li = pdoc->myalists.GetAt(p);
				if ((CString) li->GetIdNr() == list1) {
					found = TRUE;
					break;
				}
				pdoc->myalists.GetNext(p);
			}
		}
		if (found) { //falls Liste gefunden
			//id Text oder Artikelnummerergänzung finden
			CString alles = li->GetDescription();
			CString attrib;
			position = 0;
			int count = 0;
			do {
				attrib = CUtil::GetToken(alles,",",position);
				if (count == atoi(listid1)) break;
				++count;
			} while (!attrib.IsEmpty());
			CString attrib1,attrib2;
			position = 0;
			attrib1 = CUtil::GetToken(attrib,":",position);
			attrib2 = CUtil::GetToken(attrib,":",position);
			if (!attrib2.IsEmpty())
				listid1 = attrib2;
			else 
				listid1 = attrib1;
		} else 
			listid1 = " (not found) " + listid1 ;

	}
	if (!listid2.IsEmpty() && it) { 
		//mit list2 passende Liste finden 
		CString list2 = it->GetListbox2();
		CAList *li = NULL;
		BOOL found = FALSE;
		if (!list2.IsEmpty()) {
			POSITION p = pdoc->myalists.GetHeadPosition();
			while (p) {
				li = pdoc->myalists.GetAt(p);
				if ((CString) li->GetIdNr() == list2) {
					found = TRUE;
					break;
				}
				pdoc->myalists.GetNext(p);
			}
		}
		if (found) { //falls Liste gefunden
			//id Text oder Artikelnummerergänzung finden
			CString alles = li->GetDescription();
			CString attrib;
			position = 0;
			int count = 0;
			do {
				attrib = CUtil::GetToken(alles,",",position);
				if (count == atoi(listid2)) break;
				++count;
			} while (!attrib.IsEmpty());
			CString attrib1,attrib2;
			position = 0;
			attrib1 = CUtil::GetToken(attrib,":",position);
			attrib2 = CUtil::GetToken(attrib,":",position);
			if (!attrib2.IsEmpty())
				listid2 = attrib2;
			else 
				listid2 = attrib1;
		} else
			listid2 = " (not found) " + listid2 ;
	}				
	return baseid + listid1 + listid2;
}


void COrderList::SetBaseid(CString s){
	baseid = s;
}
void COrderList::SetList1(CString s){
	s.IsEmpty() ? list1 = -1 : list1 = atoi(s);
}

CString COrderList::GetList1(){
	CString ret;
	ret.Format("%d",list1);
    return ret;
}

void COrderList::SetList2(CString s){
	s.IsEmpty() ? list2 = -1 : list2 = atoi(s);
}

CString COrderList::GetList2(){
	CString ret;
	ret.Format("%d",list2);
    return ret;
}

void COrderList::SetProductid(CString s){
	productid =  s;
}
void COrderList::SetStatus(CString s){
	if (status != atoi(s)){
		Modified = CUtil::GetModiTime();
		status = atoi(s);
	}
}
void COrderList::SetCount(CString s){
	if (count != s){
		Modified = CUtil::GetModiTime();
		count =  s;
	}
}
// Preis in "xxx.xx"
void COrderList::SetPrice(CString s){
	if (s != price) {
		Modified = CUtil::GetModiTime();
		price =  s;
	}
}
void COrderList::SetMemo1(CString s){
	if (memo1 != s) {
		Modified = CUtil::GetModiTime();
		memo1 = s;
	}
}
void COrderList::SetMemo2(CString s){
	if (memo2 != s) {
		Modified = CUtil::GetModiTime();
		memo2 = s;
	}
}
void COrderList::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		ar << productid;
		ar << price;
		ar << count;
		ar << baseid; //Artikelnr ohne Listbox 
		ar << memo1;
		ar << memo2;
		ar << list1;
		ar << list2;
		ar << status;
		extra_attrib_data.Serialize(ar); // e2.50
		ar << position;
	}
	else
	{
		ar >> productid;
		ar >> price;
		ar >> count;
		if (DOCVER >= 129){
			ar >> baseid;
		} else baseid = productid;
		if (DOCVER >= 155){
			ar >> memo1;
			ar >> memo2;
			ar >> list1;
			ar >> list2;
			ar >> status;
		}
		if (DOCVER >= 156){
			extra_attrib_data.Serialize(ar); // e2.50
		}
		if (DOCVER >= 158) {
			ar >> position;
		}
	}
}


//////////////////////////////////////////////////////////////////////
// OrderItem
//////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL( COrderItem, CObject, VERSIONABLE_SCHEMA | SCHEMA)

COrderItem::COrderItem() // aus Serialisierung
{
	newone = 0;
	status = 0;
	m_tempobject = FALSE; // default nicht temporär
	m_iOrderNr = 0;
	m_iNotifyType = 0;
	Modified = CTime(1); // 0 nicht als Standard
}

COrderItem::COrderItem(BOOL Flag)
{
	newone = 1;
	status = 0;
	m_tempobject = FALSE; // default nicht temporär
	m_iOrderNr = 0;
	Modified = CTime(1); // 0 nicht als Standard
	// Benutzerdefinierte Felder COrderItem
	POSITION a = COrderItem::extra_attrib_name.GetHeadPosition();
	while (a) {  // erstes Feld holen
		CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(a);
		if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an;
			extra_attrib_data.AddTail(ad);
		} 
		COrderItem::extra_attrib_name.GetNext(a);
	}
	// Benutzerfelder hinzufügen
	a = CUserData::extra_attrib_name.GetHeadPosition();
	while (a) { 
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(a);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			CCatAttribData *ad = new CCatAttribData();
			ad->np = an;
			extra_attrib_data_user.AddHead(ad);
		}
		CUserData::extra_attrib_name.GetNext(a);
	}
}


CCatAttribNameList COrderItem::extra_attrib_name;


COrderItem::~COrderItem()
{
	POSITION i = mylist.GetHeadPosition();
	while (i) {
		COrderList* it = mylist.GetAt(i);
		delete it;
		mylist.GetNext(i);
	}
	mylist.RemoveAll();
	BOOL xxx = pISTOOLDOC->m_shop.dra_orders;
	if ((!m_tempobject) // falls das Object temporär war, barucht es ncht in der DB geöscht zu werden
	&& (!pISTOOLDOC->m_shop.dra_orders)) { // Replizierung abgeschaltet
		new CDelOrderItem(sessionid,rtime,GetOrderNr());
	}
	while (extra_attrib_data.GetCount()) delete extra_attrib_data.RemoveHead();
}


void COrderItem::SetDatabyDBName(CString name, CString val) {
	if (name == CN_STATUS) {
		status = atoi(val);
	}
	if (name == CN_TRACKINGCODE) {
		trackingcode = val;
	}
	if (name == CN_ORDERNR) {
		m_iOrderNr = atoi(val);
	}
	// hier nur benutzerdefiniert 
	POSITION p = extra_attrib_data.GetHeadPosition();
	while (p) {
		CCatAttribData *ad = extra_attrib_data.GetAt(p);
		if (ad->np->name == name) {
			ad->SetValue(val,this);
			return;
		}
		extra_attrib_data.GetNext(p);
	}
}

BOOL COrderItem::MatchDatabyDBName(CString strSearch, CStringList *pFields, BOOL bCaseSensitive, BOOL bTeilwort, BOOL bMustStartWith) {
	if (strSearch == "") return FALSE;

	POSITION pos = pFields->GetHeadPosition();
	while (pos) {
		CString strField = pFields->GetAt(pos);
		CString strVal = GetDatabyDBName(strField);
		if (strVal != "na") {

			if (!bCaseSensitive) {
				strSearch.MakeLower();
				strVal.MakeLower();
			}

			if (bTeilwort) {
				int iPos = strVal.Find(strSearch);
				if (bMustStartWith) {
					if (iPos == 0) return TRUE;
				} else {
					if (iPos >= 0) return TRUE;
				}
			} else {
				if (strVal == strSearch) return TRUE;
			}
		}
		pFields->GetNext(pos);
	}

    return FALSE;
}

CString COrderItem::GetDatabyDBName(CString iname) {

	if (iname ==  CN_SESSIONID)  return GetDatabyName(DN_SESSIONID);
	if (iname ==  CN_NOTI_TYPE)  return GetDatabyName(DN_NOTI_TYPE);
	if (iname ==  CN_ORDERNR) return GetDatabyName(DN_ORDERNR);
	if (iname ==  CN_STATUS) return GetDatabyName(DN_STATUS);
	if (iname ==  CN_TRACKINGCODE) return GetDatabyName(DN_TRACKINGCODE);

	if (iname ==  CN_EMAIL) return GetDatabyName(DN_EMAIL);
	if (iname ==  CN_FAX) return GetDatabyName(DN_FAX);
	if (iname ==  CN_FIRMA) return GetDatabyName(DN_FIRMA);
	if (iname ==  CN_ORDERDATE) return GetDatabyName(DN_ORDERDATE);
	if (iname ==  CN_LKZ) return GetDatabyName(DN_LKZ);
	if (iname ==  CN_HAENDLER) return GetDatabyName(DN_HAENDLER);
	if (iname ==  CN_NAME) return GetDatabyName(DN_NAME);
	if (iname ==  CN_STRASSE) return GetDatabyName(DN_STRASSE);
	if (iname ==  CN_ORT) return GetDatabyName(DN_ORT);
	if (iname ==  CN_PLZ) return GetDatabyName(DN_PLZ);
	if (iname ==  CN_SUBCATID) return GetDatabyName(DN_SUBCATID);
	if (iname ==  CN_TEL) return GetDatabyName(DN_TEL);
	if (iname ==  CN_VORNAME) return GetDatabyName(DN_VORNAME);
	if (iname ==  CN_ZAHLUNG) return GetDatabyName(DN_ZAHLUNG);
	if (iname ==  CN_VERSAND) return GetDatabyName(DN_VERSAND);
	if (iname ==  CN_KUNDENID) return GetDatabyName(DN_KUNDENID);
	if (iname ==  CN_ANREDE) return GetDatabyName(DN_ANREDE);
	else { // Benutzerdefinierte Felder suchen
		POSITION p = extra_attrib_data.GetHeadPosition();
		while (p) {
			CCatAttribData *ad = extra_attrib_data.GetAt(p);
			if (ad->np->name == iname) return ad->GetValue();
			extra_attrib_data.GetNext(p);
		}
	}
	return "na"; // nichts gefunden
}

CString COrderItem::GetDatabyName(CString iname) {

	if (iname ==  DN_SESSIONID)  {
				return sessionid ;
	}
	if (iname ==  DN_NOTI_TYPE)  {
				int i = GetNotifyType();
				if ((i >= 0) && (i < MAX_ACTIONTYPES))
					return (actiontypes[i].shortxt);
				else return "unbekannt";
	}
	if (iname ==  DN_ORDERNR)  {
				CString t; t.Format("%d",GetOrderNr()); return t;
	}
	if (iname ==  DN_STATUS) {
				CString t; t.Format("%d",status); return t;
	}
	if (iname ==  DN_TRACKINGCODE) return trackingcode;

	if (iname ==  DN_EMAIL) return email;
	if (iname ==  DN_FAX) return fax;	
	if (iname ==  DN_FIRMA) return firma;	
	if (iname ==  DN_ORDERDATE) return rtime.Format("%d.%m.%y %X");	
	if (iname ==  DN_LKZ) return LKZ;	
	if (iname ==  DN_HAENDLER) return haendlerid;	
	if (iname ==  DN_NAME) return name;	
	if (iname ==  DN_STRASSE) return strasse;	
	if (iname ==  DN_ORT) return ort;	
	if (iname ==  DN_PLZ) return PLZ;	
	if (iname ==  DN_SUBCATID) { return subkatalogid; }
	if (iname ==  DN_TEL) return tel;	
	if (iname ==  DN_VORNAME) return vorname;	
	if (iname ==  DN_ZAHLUNG) return zahlung;	
	if (iname ==  DN_VERSAND) return "0"; // Dummy	
	if (iname ==  DN_ANREDE) return anrede;
	if (iname ==  DN_KUNDENID) return kundennr;


	else { // Benutzerdefinierte Felder suchen
		POSITION p = extra_attrib_data.GetHeadPosition();
		while (p) {
			CCatAttribData *ad = extra_attrib_data.GetAt(p);
			if (ad->np->name == iname) return ad->GetValue();
			extra_attrib_data.GetNext(p);
		}
	}
	return "na"; // nichts gefunden
}


// Funktion gibt Strings als 'String' zurück, numerische Werte
// werden ohne Hochkomma zurückgegeben
CString COrderItem::GetDatabyNameforDB(CString iname) {

	if (iname ==  CN_NOTI_TYPE)  {
				CString t; t.Format("%d",GetNotifyType()); return t;
	}
	if (iname ==  CN_ORDERNR)  {
				CString t; t.Format("%d",GetOrderNr()); return t;
	}
	if (iname ==  CN_STATUS) {
				CString t; t.Format("%d",status); return t;
	}
	if (iname ==  CN_TRACKINGCODE) return ("'" + CUtil::HTMLConvDBnoCR(trackingcode)  + "'"); 

	if (iname ==  CN_EMAIL) return ("'" + CUtil::HTMLConvDBnoCR(email) + "'");
	if (iname ==  CN_FAX) return ("'" + CUtil::HTMLConvDBnoCR(fax) + "'");	
	if (iname ==  CN_FIRMA) return ("'" + CUtil::HTMLConvDBnoCR(firma) + "'");	
	if (iname ==  CN_ORDERDATE) {
		CString ot; ot.Format("%d",rtime);
		return ot;
	}
	if (iname ==  CN_LKZ) return ("'" + CUtil::HTMLConvDBnoCR(LKZ) + "'");	
	if (iname ==  CN_HAENDLER) return "'" + CUtil::HTMLConvDBnoCR(haendlerid) + "'";	
	if (iname ==  CN_NAME) return ("'" + CUtil::HTMLConvDBnoCR(name) + "'");	
	if (iname ==  CN_STRASSE) return ("'" + CUtil::HTMLConvDBnoCR(strasse) + "'");	
	if (iname ==  CN_ORT) return ("'" + CUtil::HTMLConvDBnoCR(ort) + "'");	
	if (iname ==  CN_PLZ) return ("'" + CUtil::HTMLConvDBnoCR(PLZ) + "'");	
	if (iname ==  CN_SUBCATID) { 
			if (!subkatalogid.GetLength()) 
				return "-1";
			else {
				CString t; t.Format("%d", atoi(subkatalogid)); return t;
			}
	}
	if (iname ==  CN_TEL) return ("'" + CUtil::HTMLConvDB(tel) + "'");	
	if (iname ==  CN_VORNAME) return ("'" + CUtil::HTMLConvDB(vorname) + "'");	
	if (iname ==  CN_ZAHLUNG) {
		CString t; t.Format("%d",atoi(zahlung));
		return t;
	}
	if (iname ==  CN_VERSAND) { // Dummy
		return "0";
	}
	if (iname ==  CN_ANREDE) return ("'" + CUtil::HTMLConvDBnoCR(anrede) + "'");
	if (iname ==  CN_KUNDENID) return ("'" + CUtil::HTMLConvDBnoCR(kundennr) + "'");
	if (iname ==  CN_SESSIONID) return ("'" + CUtil::HTMLConvDBnoCR(sessionid) + "'");

	// benutzerdef. Felder des Kunden
	POSITION u = extra_attrib_data_user.GetHeadPosition();
	while (u) {
		CCatAttribData *ad = extra_attrib_data_user.GetAt(u);
		if (ad->np->name == iname) return ( ad->GetValueDB() ); 
		extra_attrib_data_user.GetNext(u);
	}

	 // eigene Benutzerdefinierte Felder suchen
	POSITION p = extra_attrib_data.GetHeadPosition();
	while (p) {
		CCatAttribData *ad = extra_attrib_data.GetAt(p);
		if (ad->np->name == iname)  return ( ad->GetValueDB() ); 
		extra_attrib_data.GetNext(p);
	}
	return "'na'"; // nichts gefunden
}



void COrderItem::createUser(CUserData *u)
{
 	    u->anrede	=anrede;
		u->email	=email;
		u->fax		=fax;
		u->firma	=firma;
		u->name		=name;
		u->ort		=ort;
		u->PLZ		=PLZ;
		u->strasse	=strasse;
		u->tel		=tel;
		u->vorname	=vorname;
		u->LKZ		=LKZ;

		POSITION b = extra_attrib_data_user.GetHeadPosition();
		while (b) {
			CCatAttribData *ab = extra_attrib_data_user.GetAt(b);
			POSITION c = u->extra_attrib_data.GetHeadPosition();
			while (c) {
				CCatAttribData *ac = u->extra_attrib_data.GetAt(c);
				if (ac->np->name == ab->np->name) 
					ac->SetValue(ab->GetValue(),this);
				u->extra_attrib_data.GetNext(c);
			}
			extra_attrib_data_user.GetNext(b);
		}
}




void COrderItem::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		ar << browser;
		ar << client;
		ar << rtime;
		ar << sessionid;
		ar << anrede;
		ar << BLZ;
		ar << email;
		ar << fax;
		ar << firma;
		ar << konto;
		ar << name;
		ar << ort;
		ar << PLZ;
		ar << strasse;
		ar << tel;
		ar << type;
		ar << vorname;
		ar << zahlung;
		
		ar << LKZ;
		ar << zusatz;
		ar << newone;

		ar << haendlerid;
		ar << kundennr;
		ar << subkatalogid;
		
		ar <<  xmlorder;   //e1.5
		ar <<  lastprint;	//e1.5
		ar <<  lastexport; //e1.5

		mylist.Serialize(ar);

		//Benutzerdefinierte Daten des Kunden 
		extra_attrib_data_user.Serialize(ar);

		ar << status; // e2.10
		ar << trackingcode; // e2.10
		ar << m_iOrderNr; // e2.10

		extra_attrib_data.Serialize(ar); // e2.10

		ar <<  m_iNotifyType; // e.2.50
	}
	else
	{
		ar >> browser;
		ar >> client;
		ar >> rtime;
		ar >> sessionid;
		ar >> anrede;
		ar >> BLZ;
		ar >> email;
		ar >> fax;
		ar >> firma;
		ar >> konto;
		ar >> name;
		ar >> ort;
		ar >> PLZ;
		ar >> strasse;
		ar >> tel;
		ar >> type;
		ar >> vorname;
		ar >> zahlung;

		if (DOCVER >= 13){
			ar >> LKZ;
			ar >> zusatz;
			ar >> newone;
		}
		if (DOCVER >= 107){
			ar >> haendlerid;
			ar >> kundennr;
			ar >> subkatalogid;
		}

		if (DOCVER >= 129) {
			ar >>  xmlorder;   //e1.5
			ar >>  lastprint;	//e1.5
			ar >>  lastexport; //e1.5
		}
		
		mylist.Serialize(ar);

		if (DOCVER >= 122) {
	 	    //Benutzerdefinierte Daten des Kunden 
			extra_attrib_data_user.Serialize(ar);
		}
		if (DOCVER >= 150) { //e2.10
			ar >> status;
			ar >> trackingcode;
			ar >> m_iOrderNr; 
			extra_attrib_data.Serialize(ar);
		}
		if (DOCVER >= 156) { //e2.50
			ar >> m_iNotifyType; //e2.50
		}
	}
}



BOOL COrderItem::Create(CString line, CIstoolDoc *pdoc, COrderItem *last)
{
	int p=0;
	int cnt = 0;
	CString token;
	CString pid,pcnt,pprice,baseid;
	CString customprice,custom1text,custom2text,custom3text;
	CString listid1 = "";
	CString listid2 = "";
	CString listid1org = "";
	CString listid2org = "";
	newone = 1; //ein neuer Eintrag
	int customfield_count = -1;
	CArray<CString> customdatastring_array;
	int position = 0;

	CString notimecheck = Cpilotini::GetProjectProfileString("cgi","disable_order_verification");

	if ((line[0]=='X') || (line[0]=='I')) { 
		if (line[0] == 'X')
			line = "I," + CUtil::xdecrypt(line.Right(line.GetLength() - 2),
			            CUtil::GetOldLicenseKey(pdoc->m_shop.WebServer,pdoc->m_shop.LicenseKey));
		Modified = CUtil::GetModiTime(); // aktuelle zeit merken
		while (p != -1) {
			token=CUtil::GetToken(line,",",p);
			if (cnt == 0) {
				type = token;
			}
			else if (cnt == 1) {
				sessionid = token;
			}
			else if (cnt == 2) {
					client = token;
			}
			else if (cnt == 3) {
					time_t ltime = atoi(token);
					rtime = ltime;
					if (last) { // bei leerer Liste ist last NULL
						if (notimecheck != "1") {
							if (!IsNewer(last)) return FALSE;
							// Lagerbestand soll nicht aktualisiert werden, deshalb hier Abbruch 
						}
					}
			}
			else if (cnt == 4) {
					browser = token;
			}
			else if (cnt == 5) {
				anrede = token;
			}
			else if (cnt == 6) {
				vorname = token;
			}
			else if (cnt == 7) {
				name = token;
			}
			else if (cnt == 8) {
				firma = token;
			}
			else if (cnt == 9) {
				strasse = token;
			}
			else if (cnt == 10) {
				PLZ = token;
			}
			else if (cnt == 11) {
				ort = token;
			}
			else if (cnt == 12) {
				email = token;
			}
			else if (cnt == 13) {
				tel = token;
			}
			else if (cnt == 14) {
				fax = token;
			}
			else if (cnt == 15) {
				zahlung = token;
			}
			else if (cnt == 16) {
				LKZ = token;
			}
			else if (cnt == 17) {
				BLZ = token;
			}
			else if (cnt == 18) {
				konto = token;
			}
			else {
				int k = 19; //variables offset
				{	//benutzdef. Kundendaten
					POSITION b = extra_attrib_data_user.GetTailPosition();
					while (b) {
						CCatAttribData *an = extra_attrib_data_user.GetAt(b);
						if (cnt == k)
							an->SetValue(token,this);
						extra_attrib_data_user.GetPrev(b);
						++k;
					}
				}
				{	//benutzdef. Auftragsdaten
					POSITION b = extra_attrib_data.GetHeadPosition();
					while (b) {
						CCatAttribData *an = extra_attrib_data.GetAt(b);
						if (cnt == k)
							an->SetValue(token,this);
						extra_attrib_data.GetNext(b);
						++k;
					}
				}
				if (cnt == k) {
					haendlerid = token;
				}
				++k;
				if (cnt == k) {
					kundennr = token;
					if (!kundennr.IsEmpty()) {
						// Kunde suchen
						CUserDataList &ul = pdoc->myuserlist;
						POSITION p = ul.GetHeadPosition();
						while (p) {
							CUserData *u;
							u = ul.GetAt(p);
							if ((CString) u->GetIdNr() == kundennr) {
								u->lastorder = CTime(rtime);
							}
							ul.GetNext(p);
						}
					} else {
						// Kunde ohne Login
						kundennr = "-1";
					}
				}
				++k;
				if (cnt == k) {
					// Kunde ohne Login
					subkatalogid = token;
					if (subkatalogid.IsEmpty()) {
						subkatalogid = "-1";
					}
				}
				++k;
				if (cnt == k) {
					zusatz = token;
				}
				++k;
				if (cnt == k) {	// OrderNr auslesen
					if (token.IsEmpty()) {
						m_iOrderNr = 0;
					} else 
						m_iOrderNr = atoi(token);
				}
				++k;
				if (cnt == k) {
					xmlorder = token; 
				} 
				++k;
				if (cnt == k) {
					m_iNotifyType = atoi(token); 
				} 
				++k;
				if (cnt >= k) {
	//Aufbau: Artikelnr(:list1:list2),Anzahl,Preis,Benutzerpreis,Text1,Text2,Text3
					int itemtokencnt =  4 + COrderList::extra_attrib_name.GetCount();
					if ((cnt-k) % itemtokencnt == 0)  {
						int position = 0; 
						baseid  = CUtil::GetToken(token,":",position);
						listid1 = CUtil::GetToken(token,":",position);
						listid2 = CUtil::GetToken(token,":",position);
						listid1org = listid1;
						listid2org = listid2;
						//mit baseid Artikel finden
					}
					
					if ((cnt-k) % itemtokencnt == 1)
						pcnt = token;
					if ((cnt-k) % itemtokencnt == 2) {
 						pprice = token;
					}
					if ((cnt-k) % itemtokencnt == 3) {
 						customprice = token;
						customfield_count = 4;
					}
					if ((cnt-k) % itemtokencnt == customfield_count) {
						customdatastring_array.Add(token);
						++customfield_count;
					}
					if ((cnt-k) % itemtokencnt == itemtokencnt -1) {
						COrderList *x = new COrderList(pcnt,pprice,baseid,listid1org,listid2org,
							customprice,customdatastring_array, position,m_iNotifyType);
						customdatastring_array.RemoveAll();
						mylist.AddHead(x);
						position++; // Positionsvariable hochzählen
					}
				}
			}
			++cnt;		
		} 
	} 
	return TRUE;
}

BOOL COrderItem::IsNewer(COrderItem * last)
{
	if (last->rtime < rtime) return TRUE;
	newone  = 0;
	return FALSE;
}


CString COrderItem::Tablename = "ORDERS";


void COrderItem::SetStatus(int s) {
	if (status != s) {
		Modified = CUtil::GetModiTime();
		status=s;
	}
}

void COrderItem::SetOrderNr(int iOrderNr) {
	if (m_iOrderNr != iOrderNr) {
		Modified = CUtil::GetModiTime();
		m_iOrderNr = iOrderNr;
	}
}

void COrderItem::SetNotifyType(int iNotifyType) {
	if (m_iNotifyType != iNotifyType) {
		Modified = CUtil::GetModiTime();
		m_iNotifyType = iNotifyType;
	}
}

void COrderItem::SetSubkatalogId(CString sid) {
	if (subkatalogid != sid) {
		Modified = CUtil::GetModiTime();
		subkatalogid = sid;
	}
}

void COrderItem::SetHaendlerId(CString hid) {
	if (haendlerid != hid) {
		Modified = CUtil::GetModiTime();
		haendlerid = hid;
	}
}

void COrderItem::SetSessionId(CString sid) {
	if (sessionid != sid) {
		Modified = CUtil::GetModiTime();
		sessionid = sid;
	}
}

void COrderItem::SetStatus(CString s) {
	if (status != atoi(s)) {
		Modified = CUtil::GetModiTime();
		status = atoi(s);
	}
}

void COrderItem::SetShippingInfo(CString t) {
	if (trackingcode != t) {
		Modified = CUtil::GetModiTime();
		trackingcode = t;
	}
}

void COrderItem::SetRtime(CString ts) {
	__time64_t t = atoi(ts); 
	if (rtime != CTime(t)) {
		Modified = CUtil::GetModiTime();
		rtime = CTime(t);
	}
}

void COrderItem::SetKundenNr(CString k) {
	if (kundennr != k) {
		Modified = CUtil::GetModiTime();
		kundennr = k;
	}
}

int COrderItem::GetOrderNr() {
	return m_iOrderNr;
}

int COrderItem::GetNotifyType() {
	return m_iNotifyType;
}

void COrderItem::AddStandardAttribNames() {
	/* Attribute eintragen */
	CCatAttribName* pan;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_SESSIONID;
	pan->colname  = CN_SESSIONID;
	pan->datatype = CCatAttribName::INT_TEXT25;
	pan->visible = FALSE;
	pan->size =  0;
	pan->order = 0;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_NOTI_TYPE;
	pan->colname  = CN_NOTI_TYPE;
	pan->datatype = CCatAttribName::INT_INT;
	pan->visible = TRUE;
	pan->size = 40;
	pan->order = 0;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ORDERNR;
	pan->colname  = CN_ORDERNR;
	pan->datatype = CCatAttribName::INT_INT;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 1;
	pan->sorttype = dtINT;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ORDERDATE;
	pan->colname  = CN_ORDERDATE;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 2;
	pan->sorttype = dtDATETIME;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STATUS;
	pan->colname  = CN_STATUS;
	pan->datatype = CCatAttribName::INT_INT;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 3;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_TRACKINGCODE;
	pan->colname  = CN_TRACKINGCODE;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 4;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_EMAIL;
	pan->colname  = CN_EMAIL;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 5;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_TEL;
	pan->colname  = CN_TEL;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 6;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_FAX;
	pan->colname  = CN_FAX;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 7;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_FIRMA;
	pan->colname  = CN_FIRMA;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 8;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_NAME;
	pan->colname  = CN_NAME;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 9;
	pan->sorttype = dtSTRING;


	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_VORNAME;
	pan->colname  = CN_VORNAME;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 10;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_LKZ;
	pan->colname  = CN_LKZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 11;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_HAENDLER;
	pan->colname  = CN_HAENDLER;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 12;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STRASSE;
	pan->colname  = CN_STRASSE;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 13;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ORT;
	pan->colname  = CN_ORT;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 14;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_PLZ;
	pan->colname  = CN_PLZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 15;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_SUBCATID;
	pan->colname  = CN_SUBCATID;
	pan->datatype = CCatAttribName::INT_INT;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 16;
	pan->sorttype = dtINT;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ZAHLUNG;
	pan->colname  = CN_ZAHLUNG;
	pan->datatype = CCatAttribName::INT_INT;
	pan->visible = TRUE;
	pan->size = 30;
	pan->order = 17;
	pan->sorttype = dtINT;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ANREDE;
	pan->colname  = CN_ANREDE;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 18;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	COrderItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_KUNDENID;
	pan->colname  = CN_KUNDENID;
	pan->datatype = CCatAttribName::INT_TEXT25;
	pan->visible = TRUE;
	pan->size = 40;
	pan->order = 19;
	pan->sorttype = dtINT;


}

//////////////////////////////////////////////////////////////////////
// StatItem
//////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL( CStatItem, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CStatItem::CStatItem()
{}

CStatItem::~CStatItem()
{}


void CStatItem::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		ar << browser;
		ar << client;
		ar << productid;
		ar << request;
		ar << rtime;
		ar << sessionid;
		ar << type;
		ar << haendlerid;
		ar << kundennr;
		ar << wkprodsum;
		ar << adsource;
	}
	else
	{
		ar >> browser;   browser.FreeExtra();
		ar >> client;    client.FreeExtra();
		ar >> productid; productid.FreeExtra();
		ar >> request;   request.FreeExtra();
		ar >> rtime; 
		ar >> sessionid; sessionid.FreeExtra();
		ar >> type;      type.FreeExtra();
		if (DOCVER >= 107){
			ar >> haendlerid;
			ar >> kundennr;
		}
		if (DOCVER >= 155){
			ar >> wkprodsum;
			ar >> adsource;
		}
	}
}


BOOL CStatItem::Create(CString line)
{
	int p=0;
	int cnt = 0;
	CString token;
    while (p != -1) {
		token=CUtil::GetToken(line,",",p);
		if (cnt == 0) {
			type = token;
		}
		if (type == 'R') {
			if (cnt == 1) {
				request = token;
			}
			if (cnt == 2) {
				sessionid = token;
			}
			if (cnt == 3) {
				productid = token;
			}
			if (cnt == 4) {
				client = token;
			}
			if (cnt == 5) {
				time_t ltime = atoi(token);
				rtime = ltime;
			}
			if (cnt == 6) {
				browser = token;
			}
			if (cnt == 7) {
				haendlerid = token;
			}
			if (cnt == 8) {
				kundennr = token;
			}
			if (cnt == 9) {
				wkprodsum = token;
			}
			if (cnt == 10) {
				adsource = token;
			}

		}
		if (type == 'I') {

		}
		++cnt;		
	}
	return TRUE;
}

BOOL CStatItem::IsNewer(CStatItem * last)
{
	if (last->rtime < rtime) return TRUE;
	return FALSE;
}

BOOL CStatItem::IsNewSession(CStatItem * lasti)
{
	if (lasti->sessionid == sessionid || sessionid.IsEmpty() || lasti->sessionid.IsEmpty())  return FALSE;
	return TRUE;
}

CString CStatItem::GetDatabyName(CString iname) {
	if (iname == DN_STATITEM_ADSCOURCE) { return adsource; }
	else if (iname == DN_STATITEM_BROWSER) { return browser; }
	else if (iname == DN_STATITEM_CLIENT) { return client; }
	else if (iname == DN_STATITEM_HAENDLERID) { return haendlerid; }
	else if (iname == DN_STATITEM_KUNDENNR) { return kundennr; }
	else if (iname == DN_STATITEM_PRODUCTID) { return productid; }
	else if (iname == DN_STATITEM_REQUEST) { return request; }
	else if (iname == DN_STATITEM_RTIME) { 
		return rtime.Format("%d.%m.%y %X");
	}
	else if (iname == DN_STATITEM_SESSIONID) { return sessionid; }
	else if (iname == DN_STATITEM_TYPE) { return type; }
	else if (iname == DN_STATITEM_WKPRODSUM) { return wkprodsum; }
	TRACE("--- not found (CStatItem): %s\n", iname);
	return "na"; // nichts gefunden
}

__time64_t CStatItem::GetDataTimeValuebyName(CString name) {
	if (name ==  DN_STATITEM_RTIME) return rtime.GetTime();
	return 0;
}


//////////////////////////////////////////////////////////////////////
// StatUser
//////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL( CStatUser, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CStatUser::CStatUser()
{

}

CStatUser::CStatUser(CString h,CString b,CString S, int SL, CTime starttime,CString hid,CString kdnr)
{
	rtime = starttime;
	client = h;
	browser = b;
	sessionid = S;
	sessionlength = SL;
	incartcnt = 0;
	ordercnt = 0;
	kundennr = kdnr;
	haendlerid =hid;
}



CStatUser::~CStatUser()
{

}

CString CStatUser::GetDatabyName(CString iname) {

	if (iname == DN_STATITEM_RTIME) { 
		return rtime.Format("%d.%m.%y %X");
	}
	else if (iname == DN_STATITEM_CLIENT) { return client; }
	else if (iname == DN_STATITEM_BROWSER) { return browser; }
	else if (iname == DN_STATITEM_SESSIONID) { return sessionid; }
	else if (iname == DN_STATITEM_SESSIONLENGTH) { 
		CString tmp = "";
		tmp.Format("%d", sessionlength);
		return tmp;
	}
	else if (iname == DN_STATITEM_INCARTCOUNT) { 
		CString tmp = "";
		tmp.Format("%d", incartcnt);
		return tmp;
	}
	else if (iname == DN_STATITEM_ORDERCOUNT) { 
		CString tmp = "";
		tmp.Format("%d", ordercnt);
		return tmp;
	}
	else if (iname == DN_STATITEM_HAENDLERID) { return haendlerid; }
	else if (iname == DN_STATITEM_KUNDENNR) { return kundennr; }
	else if (iname == DN_STATITEM_ABBRUCH) { 
		if ((ordercnt == 0) && (incartcnt)) 
			return "Abbruch";
		else
			if (ordercnt > 0)
				return "Kauf";
			else 
				return "n.a.";
	}
	TRACE("--- not found (CStatUser): %s\n", iname);
	return "na"; // nichts gefunden
}

__time64_t CStatUser::GetDataTimeValuebyName(CString name) {
	if (name ==  DN_STATITEM_RTIME) return rtime.GetTime();
	return 0;
}

//////////////////////////////////////////////////////////////////////
// StatSearch
//////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL( CStatSearch, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CStatSearch::CStatSearch()
{
	sessionid = "";
}


CStatSearch::~CStatSearch()
{
}


void CStatSearch::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		ar << browser;
		ar << client;
		ar << searchword;
		ar << request;
		ar << rtime;
		ar << foundcnt;
		ar << type;
		ar << haendlerid;
		ar << kundennr;
		ar << sessionid;
		ar << status;	//FÜR SCHEMA 164 | status = Eintrag schon ausgewertet Ja/Nein
	
	}
	else
	{
		ar >> browser;
		ar >> client;
		ar >> searchword;
		ar >> request;
		ar >> rtime;
		ar >> foundcnt;
		ar >> type;
		if (DOCVER >= 107){
			ar >> haendlerid;
			ar >> kundennr;
		}
		if (DOCVER >= 158) {
			ar >> sessionid;
		}
		if (DOCVER >=164) {
			ar >> status;
		}
	}
}

CString CStatSearch::GetDatabyName(CString iname) {
	if (iname == DN_STATITEM_BROWSER) { return browser; }
	else if (iname == DN_STATITEM_CLIENT) { return client; }
	else if (iname == DN_STATITEM_SEARCHWORD) { return searchword; }
	else if (iname == DN_STATITEM_REQUEST) { return request; }
	else if (iname == DN_STATITEM_RTIME) { 
		return rtime.Format("%d.%m.%y %X");
	}
	else if (iname == DN_STATITEM_FOUNDCOUNT) { return foundcnt; }
	else if (iname == DN_STATITEM_TYPE) { return type; }
	else if (iname == DN_STATITEM_SESSIONID) { return sessionid; }
	else if (iname == DN_STATITEM_HAENDLERID) { return haendlerid; }
	else if (iname == DN_STATITEM_KUNDENNR) { return kundennr; }
	else if (iname == DN_STATITEM_STATUS) { return status; }

	TRACE("--- not found (CStatSearch): %s\n", iname);
	return "na"; // nichts gefunden
}

__time64_t CStatSearch::GetDataTimeValuebyName(CString name) {
	if (name ==  DN_STATITEM_RTIME) return rtime.GetTime();
	return 0;
}

BOOL CStatSearch::Create(CString line)
{
	// TODO: Sessionid einlesen
	int p=0;
	int cnt = 0;
	CString token;
    while (p != -1) {
		token=CUtil::GetToken(line,",",p);
		if (cnt == 0) {
			type = token;
		}
		if (type == 'S') {
			if (cnt == 1) {
				request = token;
			}
			if (cnt == 2) {
				 searchword = token;
			}
			if (cnt == 3) {
				foundcnt = token;
			}
			if (cnt == 4) {
				client = token;
			}
			if (cnt == 5) {
				time_t ltime = atoi(token);
				rtime = ltime;
			}
			if (cnt == 6) {
				browser = token;
			}
			if (cnt == 7) {
				haendlerid = token;
			}
			if (cnt == 8) {
				kundennr = token;
			}
			if (cnt == 9) {
				sessionid = token;
			}
		}
		++cnt;		
	}
	return TRUE;
}

BOOL CStatSearch::IsNewer(CStatSearch * last)
{
	if (last->rtime < rtime) return TRUE;
	return FALSE;
}


//-----------------------------------------------------------------------------

ASConversion::ASConversion() {
	Name = "";
	OrderCount = 0;
	PageCount = 0;
	Amount = 0.0;
	Session = "";
}



ASConversionSum::ASConversionSum() {
	Name = "";
	LeadCount = 0;
	PageCount = 0;
	OrderCount = 0;
	Amount = 0.0;
}