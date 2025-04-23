#include "stdafx.h"
#include "sqliteconstants.h"
#include ".\sqlite.h"

static int callback(void *resultset, int argc, char **argv, char **azColName){
	CStringArray* line = new CStringArray(); // TODO: delete!!!
	BOOL bStoreNames = FALSE;
	if (!((CSQLite::dt_resultset*)resultset)->colnames.GetCount()) bStoreNames = TRUE;

	for(int i = 0; i < argc; i++){
		//printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");		
		if (bStoreNames) ((CSQLite::dt_resultset*)resultset)->colnames.Add(azColName[i]);
		line->Add(argv[i]);
	}
	((CSQLite::dt_resultset*)resultset)->rows.Add(line);
	//printf("\n");
	return 0;
}

void CSQLite::FreeResultset(dt_resultset* pRS) {
	for (int i = 0; i < pRS->rows.GetCount(); i++) {
		delete pRS->rows[i];
	}
	pRS->rows.RemoveAll();
	pRS->colnames.RemoveAll();
}

CSQLite::CSQLite(CString strFilename)
{
	// throws an error msg if handle is invalid
	HINSTANCE hinstLib = CSQLite::GetModuleHandle();

	// Get pointers to all used functions
	m_pFuncSqlite_libversion =	(func_sqlite3_libversion)	GetProcAddress(hinstLib, "sqlite3_libversion");
	m_pFuncSqlite_free =		(func_sqlite3_free)			GetProcAddress(hinstLib, "sqlite3_free");
	m_pFuncSqlite_open =		(func_sqlite3_open)			GetProcAddress(hinstLib, "sqlite3_open");
	m_pFuncSqlite_exec =		(func_sqlite3_exec)			GetProcAddress(hinstLib, "sqlite3_exec");
	m_pFuncSqlite_close =		(func_sqlite3_close)		GetProcAddress(hinstLib, "sqlite3_close");
	m_pFuncSqlite_errcode =		(func_sqlite3_errcode)		GetProcAddress(hinstLib, "sqlite3_errcode");
	m_pFuncSqlite_errmsg =		(func_sqlite3_errmsg)		GetProcAddress(hinstLib, "sqlite3_errmsg");

	m_pFuncSqlite_prepare_v2=	(func_sqlite3_prepare_v2)	GetProcAddress(hinstLib, "sqlite3_prepare_v2");
	//m_pFuncSqlite_bind_blob =	(func_sqlite3_bind_blob)	GetProcAddress(hinstLib, "sqlite3_bind_blob");
	m_pFuncSqlite_bind_double=	(func_sqlite3_bind_double)	GetProcAddress(hinstLib, "sqlite3_bind_double");
	m_pFuncSqlite_bind_int =	(func_sqlite3_bind_int)		GetProcAddress(hinstLib, "sqlite3_bind_int");
	m_pFuncSqlite_bind_int64 =	(func_sqlite3_bind_int64)	GetProcAddress(hinstLib, "sqlite3_bind_int64");
	m_pFuncSqlite_bind_null =	(func_sqlite3_bind_null)	GetProcAddress(hinstLib, "sqlite3_bind_null");
	m_pFuncSqlite_bind_text =	(func_sqlite3_bind_text)	GetProcAddress(hinstLib, "sqlite3_bind_text");
	//m_pFuncSqlite_bind_text16=	(func_sqlite3_bind_text16)	GetProcAddress(hinstLib, "sqlite3_bind_text16");
	//m_pFuncSqlite_bind_zeroblob=(func_sqlite3_bind_zeroblob) GetProcAddress(hinstLib, "sqlite3_bind_zeroblob");
	m_pFuncSqlite_step =		(func_sqlite3_step)			GetProcAddress(hinstLib, "sqlite3_step");
	m_pFuncSqlite_reset =		(func_sqlite3_reset)		GetProcAddress(hinstLib, "sqlite3_reset");
	m_pFuncSqlite_finalize =	(func_sqlite3_finalize)		GetProcAddress(hinstLib, "sqlite3_finalize");

	// If one of the pointers is invalid throw an error
	if (!m_pFuncSqlite_libversion)	throw CString("Funktion 'sqlite3_libversion' nicht gefunden!");
	if (!m_pFuncSqlite_open)		throw CString("Funktion 'sqlite3_open' nicht gefunden!");
	if (!m_pFuncSqlite_exec)		throw CString("Funktion 'sqlite3_exec' nicht gefunden!");
	if (!m_pFuncSqlite_close)		throw CString("Funktion 'sqlite3_close' nicht gefunden!");
	if (!m_pFuncSqlite_free)		throw CString("Funktion 'sqlite3_free' nicht gefunden!");
	if (!m_pFuncSqlite_errcode)		throw CString("Funktion 'sqlite3_errcode' nicht gefunden!");
	if (!m_pFuncSqlite_errmsg)		throw CString("Funktion 'sqlite3_errmsg' nicht gefunden!");

	if (!m_pFuncSqlite_prepare_v2)	throw CString("Funktion 'sqlite3_prepare_v2' nicht gefunden!");
	//if (!m_pFuncSqlite_bind_blob)	throw CString("Funktion 'sqlite3_bind_blob' nicht gefunden!");
	if (!m_pFuncSqlite_bind_double)	throw CString("Funktion 'sqlite3_bind_double' nicht gefunden!");
	if (!m_pFuncSqlite_bind_int)	throw CString("Funktion 'sqlite3_bind_int' nicht gefunden!");
	if (!m_pFuncSqlite_bind_int64)	throw CString("Funktion 'sqlite3_bind_int64' nicht gefunden!");
	if (!m_pFuncSqlite_bind_null)	throw CString("Funktion 'sqlite3_bind_null' nicht gefunden!");
	if (!m_pFuncSqlite_bind_text)	throw CString("Funktion 'sqlite3_bind_text' nicht gefunden!");
	//if (!m_pFuncSqlite_bind_text16)	throw CString("Funktion 'sqlite3_bind_text16' nicht gefunden!");
	//if (!m_pFuncSqlite_bind_zeroblob) throw CString("Funktion 'sqlite3_bind_zeroblob' nicht gefunden!");
	if (!m_pFuncSqlite_step)		throw CString("Funktion 'sqlite3_step' nicht gefunden!");
	if (!m_pFuncSqlite_reset)		throw CString("Funktion 'sqlite3_reset' nicht gefunden!");
	if (!m_pFuncSqlite_finalize)	throw CString("Funktion 'sqlite3_finalize' nicht gefunden!");

	// Ansi to utf8
	// sqlite3_open needs an utf8-coded filename
	WCHAR buf_utf8[1024];
	CHAR  buf_ansi[1024];
	memset(buf_utf8, 0, 1024);
	memset(buf_ansi, 0, 1024);
	int chars_utf8 = MultiByteToWideChar(CP_ACP, MB_ERR_INVALID_CHARS, strFilename, strFilename.GetLength(), buf_utf8, 1024);
	int chars_ansi = WideCharToMultiByte(CP_UTF8, 0, buf_utf8, chars_utf8, buf_ansi, 1024, NULL, NULL);

	strFilename = CString(buf_ansi);

	// Try to open db. 
	if (!Open(strFilename)) {
		ProcessLastError("CSQLite[Open]");
		// throw formatted msg including error code
		throw (CString)GetLastSQLError();
	}

	TRACE("SQLite DB %s opened\n", strFilename);
}

CSQLite::~CSQLite(void)
{
	Close();
	TRACE("SQLite DB closed\n");
}

// throws string if dll not found
HINSTANCE CSQLite::GetModuleHandle() {
	HINSTANCE hinstLib = LoadLibrary("sqlite3"); 
	if (!hinstLib) throw CString("'sqlite3.dll' konnte nicht geladen werden!");
	return hinstLib;
}

/*
	If sql_exec() returns errors, they are written to a buffer (5th param).
	The needed memory for the text is dynamically allocated per sqlite3_malloc().
	This function frees this memory per sqlite3_free().
*/
/*void CSQLite::FreeErrorMsg(char* pBuffer) {
	(m_pFuncSqlite_free)(pBuffer);
}*/

// thows string on low-level-error (dll not found / function not found)
BOOL CSQLite::Open(CString strFilename) {
	if (SQLITE_OK != (m_pFuncSqlite_open)(strFilename.GetBuffer(), &m_pDB)) {
		ProcessLastError("Open");
		return FALSE;
	}
	return TRUE;
}

// thows string on low-level-error (dll not found / function not found)
BOOL CSQLite::Close() {
	if (SQLITE_OK != (m_pFuncSqlite_close)(m_pDB)) {
		ProcessLastError("Close");
		return FALSE;
	}
	return TRUE;
}

BOOL CSQLite::Exec(CString strStmt) {
	if (SQLITE_OK != (m_pFuncSqlite_exec)(m_pDB, strStmt.GetBuffer(), NULL, NULL, NULL)) {
		ProcessLastError("Exec", strStmt);
		return FALSE;
	}
	return TRUE;
}

BOOL CSQLite::Select(CString strStmt, dt_resultset* pOut) {
	char* errors;

	if (pOut->colnames.GetCount() || pOut->rows.GetCount()) FreeResultset(pOut);

	if ((m_pFuncSqlite_exec)(m_pDB, strStmt.GetBuffer(), callback, pOut, &errors)) {
		ProcessLastError("Select", strStmt);
		return FALSE;
	}
	return TRUE;
}

BOOL CSQLite::Select(CString strStmt, func_callbackfunc callbackfunc, void *callbackparam) {
	char* errors;
	if ((m_pFuncSqlite_exec)(m_pDB, strStmt.GetBuffer(), callbackfunc, callbackparam, &errors)) {
		ProcessLastError("Select", strStmt);
		return FALSE;
	}
	return TRUE;
}

CString CSQLite::GetLastSQLErrorMSG() { return m_lastError.msg; m_lastError.msg = ""; }
CString CSQLite::GetLastSQLErrorSTMT() { return m_lastError.stmt; m_lastError.stmt = ""; }
CString CSQLite::GetLastSQLErrorFUNC() { return m_lastError.func; m_lastError.func = ""; }
int CSQLite::GetLastSQLErrorCODE() { return m_lastError.code; m_lastError.code = 0; }
CString CSQLite::GetLastSQLError() {
	CString err = "";
	err.Format("Fehler in %s\nFehlercode: %d\nFehler: %s\nSQL: %s", 
		GetLastSQLErrorFUNC(),
		GetLastSQLErrorCODE(),
		GetLastSQLErrorMSG(),
		GetLastSQLErrorSTMT()
	);
	return err;
}

void CSQLite::ProcessLastError(CString strFunction, CString strStmt) {
	int errcode = (m_pFuncSqlite_errcode)(m_pDB);
    const char* errmsg = (m_pFuncSqlite_errmsg)(m_pDB);		
	m_lastError.code = errcode;
	m_lastError.msg = CString(errmsg);
	m_lastError.stmt = strStmt;
	m_lastError.func = "CSQLite::" + strFunction;
}

int CSQLite::GetTables(CStringArray *pTablenamesOut) {
	dt_resultset out;
	
	if (!Select("SELECT name FROM sqlite_master WHERE type = 'table'", &out)) 
		throw GetLastSQLError();
		
	BOOL bFoundTable = FALSE;
	for (int i = 0; i < out.rows.GetCount(); i++) {
		pTablenamesOut->Add(out.rows[i]->GetAt(0));
	}
	FreeResultset(&out);

	return pTablenamesOut->GetCount();
}

BOOL CSQLite::FindTable(CString strTablename) {
	CStringArray tables;
	int nTables = GetTables(&tables);
	for (int i = 0; i < nTables; i++) {
		if (tables[i] == strTablename) return TRUE;
	}
	return FALSE;
}

/*
				sql.m_pFunc_sqlite3_bind_int( stmt, 1,  someIntVariable);
				sql.m_pFunc_sqlite3_bind_text( stmt, 2,  -1, "hello", SQLITE_STATIC);
				sql.m_pFunc_sqlite3_bind_text( stmt, 3,  -1, pzSomeString, SQLITE_TRANSIENT);
				sql.m_pFunc_sqlite3_step(stmt);   // executes the INSERT
				sql.m_pFunc_sqlite3_reset(stmt);  // important! Clears the old values, makes the statem
*/

BOOL CSQLite::Prepare(CString strStmt) {
	if (SQLITE_OK != (m_pFuncSqlite_prepare_v2)(m_pDB, strStmt.GetBuffer(), -1, &m_pStmt, NULL)) {
		ProcessLastError("Prepare", strStmt);
		return FALSE;
	}
	return TRUE;
}

BOOL CSQLite::BindInt(int nIndex, int nVal) { 
	if (SQLITE_OK != (m_pFuncSqlite_bind_int)(m_pStmt, nIndex, nVal)) {
		ProcessLastError("BindInt");
		return FALSE;
	}
	return TRUE;
}

BOOL CSQLite::BindText(int nIndex, CString strVal) { 
	if (SQLITE_OK != (m_pFuncSqlite_bind_text)(m_pStmt, nIndex, strVal.GetBuffer(), -1, SQLITE_TRANSIENT)) {
		ProcessLastError("BindText");
		return FALSE;
	}
	return TRUE;
}

BOOL CSQLite::BindDouble(int nIndex, double dVal) {
	if (SQLITE_OK != (m_pFuncSqlite_bind_double)(m_pStmt, nIndex, dVal)) {
		ProcessLastError("BindDouble");
		return FALSE;
	}
	return TRUE;
}

BOOL CSQLite::BindInt64(int nIndex, __int64 nVal) {
	if (SQLITE_OK != (m_pFuncSqlite_bind_int64)(m_pStmt, nIndex, nVal)) {
		ProcessLastError("BindInt64");
		return FALSE;
	}
	return TRUE;
}

BOOL CSQLite::BindNull(int nIndex) {
	if (SQLITE_OK != (m_pFuncSqlite_bind_null)(m_pStmt, nIndex)) {
		ProcessLastError("BindNull");
		return FALSE;
	}
	return TRUE;
}

BOOL CSQLite::Step() {
	if (SQLITE_DONE != (m_pFuncSqlite_step)(m_pStmt)) {
		ProcessLastError("Step");
		return FALSE;
	}
	return TRUE;
}

BOOL CSQLite::Reset() {
	if (SQLITE_OK != (m_pFuncSqlite_reset)(m_pStmt)) {
		ProcessLastError("Reset");
		return FALSE;
	}
	return TRUE;
}
BOOL CSQLite::Finalize() {
	if (SQLITE_OK != (m_pFuncSqlite_finalize)(m_pStmt)) {
		ProcessLastError("Finalize");
		return FALSE;
	}
	return TRUE;
}