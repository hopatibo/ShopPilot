#pragma once

/**

	CSQLite ist eine Wrapper-Klasse zum Zugriff auf SQLite-Datenbanken.

	Eine Beschreibung der Funktionen + Beispiele:

	http://demo.shopspot.de/wiki/index.php/CSQLite

*/

class CSQLite
{
public:
	/// Intern verwendete Datenstruktur zur Speicherung von Fehlermeldungen
	typedef struct {
		CString msg;
		CString func;
		CString stmt;
		int code;
	} dt_error;

	/// Datenstruktur zur Speicherung der Rückgabedaten eines SQL-Selects
	/**	Der Speicher für die Datensätze wird dynamisch allokiert.<br>
		Deshalb muss dieser Speicher später per FreeResultset wieder freigegeben werden.
	*/
	typedef struct {
		CStringArray colnames;
		CTypedPtrArray<CObArray, CStringArray*>  rows;
	} dt_resultset;

	/// Prototyp für die Callback-Funktion zum Auslesen der zurückgegebenen Daten
	/**	Wird einmal pro zurückgegebenem Datensatz aufgerufen.
		Wenn die Abfrage per Select(CString strStmt, dt_resultset* pOut) durchgeführt wird, 
		wird ein Standard-Callback benutzt, das das angegebene Resultset füllt.<br>
		Falls nötig kann jedoch auch eine eigene Callback-Funktion verwendet werden.<br>
		Dazu dient die Funktion Select(CString strStmt, func_callbackfunc callbackfunc, void* callbackparam)
		
		@param void* Intern: Pointer auf Ausgabeobjekt, bei eigenen Callbacks zur freien Verfügung
		@param int Anzahl der ausgelesenen Spalten
		@param char** Die einzelnen Felder des zurückgegebenen Datensatzes
		@param char** Spaltennamen
	*/
	typedef int		(*func_callbackfunc)(void*,int,char**,char**);

private: 
	// Datatypes
	typedef void*					dt_sqlite3_db;
	typedef void*					dt_sqlite3_stmt;
	typedef __int64					dt_sqlite3_int64;
	typedef unsigned __int64		dt_sqlite3_uint64;


	// Functions
	typedef int		(*func_sqlite3_errcode)(dt_sqlite3_db);
	typedef const char* (*func_sqlite3_errmsg)(dt_sqlite3_db);

	typedef char*	(*func_sqlite3_libversion) (void); 
	typedef void	(*func_sqlite3_free) (	
						void*											/* Pointer to buffer (char*) */
					);
	typedef int		(*func_sqlite3_open) (
						char*,											/* Database filename (UTF-8) */
						dt_sqlite3_db*									/* OUT: SQLite db handle */
					); 
	typedef int		(*func_sqlite3_exec) (
						dt_sqlite3_db,                                  /* An open database */
						char*,						                    /* SQL to be evaluated */
						int (*callback)(void*,int,char**,char**),		/* Callback function */
						void *,											/* 1st argument to callback */
						char **											/* Error msg written here */
					);
	typedef int		(*func_sqlite3_close) (
						dt_sqlite3_db
					);

	

	typedef int		(*func_sqlite3_prepare_v2) (
						dt_sqlite3_db,          /* Database handle */
						char *,					/* SQL statement, UTF-8 encoded */
						int,					/* Maximum length of zSql in bytes. */
						dt_sqlite3_stmt *,		/* OUT: Statement handle */
						const char **		    /* OUT: Pointer to unused portion of zSql */
					);

	//typedef int (*func_sqlite3_bind_blob)(dt_sqlite3_stmt, int, const void*, int n, void(*)(void*));
	typedef int (*func_sqlite3_bind_double)(dt_sqlite3_stmt, int, double);
	typedef int (*func_sqlite3_bind_int)(dt_sqlite3_stmt, int, int);
	typedef int (*func_sqlite3_bind_int64)(dt_sqlite3_stmt, int, dt_sqlite3_int64);
	typedef int (*func_sqlite3_bind_null)(dt_sqlite3_stmt, int);
	typedef int (*func_sqlite3_bind_text)(dt_sqlite3_stmt, int, const char*, int n, void(*)(void*));
	//typedef int (*func_sqlite3_bind_text16)(dt_sqlite3_stmt, int, const void*, int, void(*)(void*));
	//typedef int (*func_sqlite3_bind_value)(sqlite3_stmt*, int, const sqlite3_value*);
	//typedef int (*func_sqlite3_bind_zeroblob)(dt_sqlite3_stmt, int, int n);
	typedef int (*func_sqlite3_step)(dt_sqlite3_stmt);
	typedef int (*func_sqlite3_reset)(dt_sqlite3_stmt pStmt);
	typedef int (*func_sqlite3_finalize)(dt_sqlite3_stmt pStmt);

typedef void (*sqlite3_destructor_type)(void*);
#define SQLITE_STATIC      ((sqlite3_destructor_type)0)
#define SQLITE_TRANSIENT   ((sqlite3_destructor_type)-1)



private:
	// Pointer auf die benötigten Funktionen in der DLL
	func_sqlite3_libversion		m_pFuncSqlite_libversion;
	func_sqlite3_errcode		m_pFuncSqlite_errcode;
	func_sqlite3_errmsg			m_pFuncSqlite_errmsg;
	func_sqlite3_free			m_pFuncSqlite_free;
	func_sqlite3_open			m_pFuncSqlite_open;
	func_sqlite3_exec			m_pFuncSqlite_exec;
	func_sqlite3_close			m_pFuncSqlite_close;
	func_sqlite3_prepare_v2		m_pFuncSqlite_prepare_v2;
	func_sqlite3_bind_double	m_pFuncSqlite_bind_double;
	func_sqlite3_bind_int		m_pFuncSqlite_bind_int;
	func_sqlite3_bind_int64		m_pFuncSqlite_bind_int64;
	func_sqlite3_bind_null		m_pFuncSqlite_bind_null;
	func_sqlite3_bind_text		m_pFuncSqlite_bind_text;
	func_sqlite3_step			m_pFuncSqlite_step;
	func_sqlite3_reset			m_pFuncSqlite_reset;
	func_sqlite3_finalize		m_pFuncSqlite_finalize;

public:
	
	/// Konstruktor
	/** Öffnet die angegebenen Datenbank.
		
		@param filename Absoluter Pfad der zu öffnenden Datenbank
		@throw CString Fehlermeldung falls DB nicht geöffnet werden konnte
	*/
	CSQLite(CString filename) throw (...);

	/// Destruktor
	/**	Schliesst die Datenbank automatisch */
	~CSQLite(void);

	/// Ausführung eines SQL-Statements ohne Rückgabe
	/** Fehler beim Datenbankzugriff können per GetLastSQLError() ausgelesen werden.
		
		@param strStmt auszuführendes SQL-Statement
		@return TRUE (kein Fehler aufgetreten) | FALSE (Fehler aufgetreten)
	*/
	BOOL Exec(CString strStmt);
	
	/// Ausführung eines SQL-Statements mit Rückgabe
	/** Beim Auslesen wird ein Objekt des Typs dt_resultset gefüllt.<br>
		pOut->colnames beinhaltet dann die zurückbekommen Spaltennamen und pOut->rows die Datensätze.<br>
        Fehler beim Datenbankzugriff können per GetLastSQLError() ausgelesen werden.
		
		@param strStmt auszuführendes SQL-Statement
		@param *pOut Die zurückgegebenen Daten werden hier gespeichert
		@return TRUE (kein Fehler aufgetreten) | FALSE (Fehler aufgetreten)
	*/
	BOOL Select(CString strStmt, dt_resultset* pOut);
	
	/// Ausführung eines SQL-Statements mit Rückgabe
	/** Fehler beim Datenbankzugriff können per GetLastSQLError() ausgelesen werden.
		
		@param strStmt auszuführendes SQL-Statement
		@param callbackfunc Eigene Callback-Funktion
		@param *callbackparam Dieser Parameter wird der Callbackfunktion beim Aufruf mitgegeben
		@return TRUE (kein Fehler aufgetreten) | FALSE (Fehler aufgetreten)
	*/
	BOOL Select(CString strStmt, func_callbackfunc callbackfunc, void* callbackparam);

	/// Ausgabe der in der DB vorhandenen Tabellen
	/** @param *pTablenamesOut Enthält im Erfolgsfall Tabellennamen
		@throw CString Fehlermeldung
	*/
	int		GetTables(CStringArray *pTablenamesOut) throw (...);

	/// Nach einem Tabellennamen suchen
	/** @param strTablename Zu suchender Tabellenname
		@throw CString Fehlermeldung
	*/
	BOOL	FindTable(CString strTablename) throw (...);

	/// Ausgabe-Objekt leeren
	/** Ausgabeobjekte, die durch Select(CString strStmt, dt_resultset* pOut) befüllt wurden, 
		müssen hiermit geleert werden bevor der Gültigkeitsbereich verlassen wird.<br>
		Das Leeren erfolgt ausserdem automatisch wenn ein schon befülltes Objekt in einer 2. Abfrage benutzt wird.
		
		@param pRS Zu leerendes Objekt
	*/
	void FreeResultset(dt_resultset* pRS);

	/// Fehlermeldung auslesen
	/** Liefert Informationen zum zuletzt aufgetretenen Fehler bei DB-Zugriffen zurück.<br>
		Nachdem der Fehler ausgelesen wurde, kann dieser Fehler nicht erneut ausgelesen werden.
		
		@sa Exec(CString strStmt), Select(CString strStmt, dt_resultset* pOut), Select(CString strStmt, func_callbackfunc callbackfunc, void* callbackparam)
		@return Fehlemeldung als CString
	*/
	CString GetLastSQLError();



	/// Prepared-Statements vorbereiten (prepare duchführen)
	/** Danach können die Funktionen Bind*, Step, Reset und Finalize verwendet werden
		
		@param strStmt Auszuführendes SQL Statement (zb INSERT INTO x (col1, col2) VALUES (?,?))
	*/
	BOOL Prepare(CString strStmt);

	/// Int-Paremeter aus Prepare() für ein Statement setzen
	/**
		@param nIndex Index des zu setzenden Parameters (beginnt bei 1!)
		@param nVal Der zu setzende Wert
	*/
	BOOL BindInt(int nIndex = 1, int nVal = 0);
	/// String-Variante von BindInt()
	BOOL BindText(int nIndex = 1, CString strVal = "");
	/// Double-Variante von BindInt()
	BOOL BindDouble(int nIndex = 1, double dVal = 0.0);
	/// Int64-Variante von BindInt()
	BOOL BindInt64(int nIndex = 1, __int64 nVal = 0);
	/// NULL-Variante von BindInt()
	BOOL BindNull(int nIndex = 1);
	
	/// Ausführen des prepared-Statements mit den aktuell gebundenen Parametern
	BOOL Step();

	/// Zurücksetzen der Parameter, hiernach können diese per Bind* wieder neu gesezt werden
	BOOL Reset();

	/// Abschliessen der kompletten preprared-Operation / Clean-up
	BOOL Finalize();



protected:
	/// Das Datenbankobjekt
	dt_sqlite3_db m_pDB;
	
	/// Statement für prepared-Operationen
	dt_sqlite3_stmt m_pStmt;
	
	/// Datenstruktur mit den Infos zum letzten aufgetretenen Fehler beim DB-Zugriff
	dt_error m_lastError;

	/// Zurgiff auf die SQLite.dll
	/** @throw CString Fehlermeldung */
	HINSTANCE GetModuleHandle() throw (...);
	
	/// Aufbereiten der durch die API bereitgestellten Fehlerinformationen
	void ProcessLastError(CString strFunction, CString strStmt = "-");

	
	CString GetLastSQLErrorMSG();
	CString GetLastSQLErrorSTMT();
	CString GetLastSQLErrorFUNC();
	int GetLastSQLErrorCODE();


	/// Datenbank öffnen
	BOOL Open(CString strFilename);
	
	/// Datenbank schliessen
	BOOL Close();
};
