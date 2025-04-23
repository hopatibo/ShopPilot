#if !defined(AFX_DBREPLICATION_H__374735A5_0B96_11D4_8D5E_004854639876__INCLUDED_)
#define AFX_DBREPLICATION_H__374735A5_0B96_11D4_8D5E_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DbReplication.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CDbReplication 

class CIstoolDoc;
class CPage;
class CDBStatusDlg;
class CDBDefines;
class CSynonym;

class CDbReplication {
// Konstruktion
public:
	BOOL checkHaendler(CString& strOut);
	BOOL IsFeedbackForm(CPage* p);
	BOOL m_bErrorFormLicense;
	BOOL m_bOutputAbort;
	CDbReplication(CIstoolDoc *doc, CString* name, int dbtype);   // Standardkonstruktor
	~CDbReplication();

	void OnScript();
	int DoModal(BOOL W, int v, int lv); 

	CDBDef m_Database;
	CString	* pdb_name;
	CIstoolDoc* pdoc;
	CDBStatusDlg *m_status_wnd;
	CString prefix;

	BOOL Wait;
	int verbose; // 0 nichts anzeigen, 1 nur Fehler anzeigen, 2 Alles anzeigen 
	int liveview;
	int ready;
	int m_db_vend;

	CString m_stmt;
	int m_err;
	int count_ok;
	int count_err;
	int count_doppelt;
	int count_test;
	BOOL m_bmultiins_failed;

	BOOL ExistsTable(CString name);
	CDBDefines* m_pDBDefines;
	bool UpdateAllTables();
	void WriteCatalog(CPage *pp, int sid = 0);
	void WriteLists();
	void WriteSitem();
	void WriteSitemEx();
	void WriteHaendler();
	void WriteAufschlag();
	void WriteHaendlerAufschlag(CHaendlerData *h);
	void WriteForm();

	void WriteUser();
	void WriteAddress();
	void WriteKIP();
	void WriteItemEx();
	void WritePageEx();

	void WriteOrder(); // Bestellung
	void WriteOrderList(COrderItem *o, CString &stmt); // Artikel
	void WriteOItem(); // Favoriten
	void WriteSynonyme(); //Synonyme

	void DeleteItems();
	void DeleteSItems();
	void DeletePages();
	void DeleteUser();
	void DeleteKip();
	void DeleteFormObj();
	void DeleteHaendler();
	void DeleteAufschlag();
	void DeleteHaendlerAufschlag();
	void DeleteOrderItem();

	void DeleteItemEx();
	void DeletePageEx();
	
	void DeleteSItemsEx();
	void DeleteSynonyme(); //Synonyme
	void DeleteAList();

	void Display(CString p, BOOL bBold = FALSE, BOOL bUnderline = FALSE, 
		BOOL bItalic = FALSE, COLORREF rgbColor = RGB(0,0,0), BOOL bForceOutput = FALSE);
	int executeSQL(CString stmt);
	void DoSQL();
	BOOL OpenDB(BOOL reconnect = FALSE);

	BOOL isModified(CCatObj* p);
	BOOL isModifiedOrder(COrderItem *p);
	BOOL isModifiedOrder(COrderList *p);
	BOOL isModifiedHaendler(CHaendlerData* p);
	BOOL isModifiedHaendler(CKip* p);
	BOOL isModifiedAufschlag(CAufschlag* p);
	BOOL isModifiedForm(CFormObj* p);
	BOOL isModifiedHaendlerAufschlag(CHaendlerAufschlag* p);
	BOOL isModifiedPageEx(CPageEx *p);
	BOOL isModifiedItemEx(CItemEx *p);
	BOOL isModified(CSubItemEx* p);
	BOOL isModifiedSynonym(CSynonym* p);

	BOOL m_simulate;
	int  m_stmtsim;
	int  m_stmtcnt;
	int	 m_autogencnt;

	void MultiInsert(int max, CString InsertStmt, CString ValueString, CString CompleteUpdateStmt);
	int DoInserts(CString InsertStmt,int start, int count);
	int DoInsertUpdate (CString InsertStmt, int i); 
	
	CString m_UpdateStrings[50]; // Kompletter Update String
	CString m_ValueStrings[50];
	int m_icnt; //insert count

	// Sonderbehandlung nötig.
	// Ohne diese Flags würde die Meldung "Datenrepl. abgeschaltet" für jede bekannte Seite kommen.
	BOOL m_b_dra_items_notified;
	BOOL m_b_dra_pages_notified;
};


#endif // AFX_DBREPLICATION_H__374735A5_0B96_11D4_8D5E_004854639876__INCLUDED_
