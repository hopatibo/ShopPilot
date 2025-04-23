#pragma once
#include "afx.h"
#include "util.h"

class CCatAttribName;

class CDBDefIndex : public CObject {
public:
	CString table;
	CString indexname;	
	CStringArray columns;
	bool unique;
	
	CDBDefIndex(CString table, CString indexname, CStringArray& columns, bool unique = false) {
		this->table = table;
		this->indexname = indexname;
		this->columns.Copy(columns);
		this->unique = unique;
	}

	CString getCreateStmt(CShop::db_vendor dbvend = CShop::db_vendor::MySQL) {
		CString stmt = "";

		if ((dbvend == CShop::db_vendor::MySQL) || (dbvend == CShop::db_vendor::MariaDB)) {
			stmt = "CREATE";

			if (this->unique) {
				stmt += " UNIQUE";
			}

			stmt += " INDEX";

			if (this->indexname != "") {
				stmt += " " + this->indexname;
			}

			stmt += " ON " + this->table + " (";
			
			//stmt += "`" + CUtil::join("`,`", &this->columns) + "`";
			stmt += CUtil::join(",", &this->columns);
			//pIndex->columns
			stmt += ");\n";
		} else if ( dbvend == CShop::db_vendor::ACCESS || 
					dbvend == CShop::db_vendor::ACCE97) {

			/*// ALTER TABLE Persons ADD CONSTRAINT pk_PersonID PRIMARY KEY (P_Id,LastName)
			stmt = "";

			if (this->unique) {
				if (this->indexname != "") {
					stmt = "ALTER TABLE " + this->table + " ADD CONSTRAINT " + this->indexname;
					stmt += " PRIMARY KEY (" + CUtil::join(",", &this->columns) + ");";
				} else {
					stmt = "ALTER TABLE " + this->table + " ADD";
					stmt += " PRIMARY KEY (" + CUtil::join(",", &this->columns) + ");";
				}
				stmt += "\n";
			}*/

			// http://msdn.microsoft.com/en-us/library/bb177891%28v=office.12%29.aspx
			stmt = "CREATE";

			if (this->unique) {
				stmt += " UNIQUE";
			}

			stmt += " INDEX";

			if (this->indexname != "") {
				stmt += " " + this->indexname;
			}

			stmt += " ON " + this->table + " (";
			
			//stmt += "`" + CUtil::join("`,`", &this->columns) + "`";
			stmt += CUtil::join(",", &this->columns);
			//pIndex->columns
			stmt += ")";
			
			if (this->unique) {
				stmt += " WITH PRIMARY";
			}
			stmt += ";\n";
		
		} else if ( dbvend == CShop::db_vendor::SQLSRV) {

			stmt = "CREATE";

			if (this->unique) {
				stmt += " UNIQUE";
			}

			stmt += " INDEX";

			if (this->indexname != "") {
				stmt += " " + this->indexname;
			}

			stmt += " ON " + this->table + " (";
			
			//stmt += "`" + CUtil::join("`,`", &this->columns) + "`";
			stmt += CUtil::join(",", &this->columns);
			//pIndex->columns
			stmt += ")";
			
			stmt += ";\n";	
		} else {
			// Not supported
		}

		return stmt;
	}
	
};


class CDBDefColumn : public CObject {
public:
	CString table;
	CString colname;	
	CString coltype;		// Datentype MySQL!
	CString defaultVal;
	bool nullAllowed;
	bool autoincrement;
	
	CDBDefColumn(CString table, CString colname, CString coltype, bool nullAllowed = false, CString defaultVal = "{undef}", bool autoincrement = false) {
		this->table = table;
		this->colname = colname;
		this->coltype = coltype;
		this->defaultVal = defaultVal;
		this->nullAllowed = nullAllowed;
		this->autoincrement = autoincrement;

		// Standard für benutzerdef. Felder: leer initialisieren
		// Damit dazu nicht überall der Parameter korrekt gesetzt werden muss, 
		// hier den Default-Val auf 0 anstatt "" setzen.
		if (!this->IsStringType() && (this->defaultVal == "")) {
			this->defaultVal = "0";
		}
		
	}

	// Liefert nur den Teil, der auch im CREATE TABLE Statement benutzt werden kann.
	CString getCreateStmt(CShop::db_vendor dbvend = CShop::db_vendor::MySQL) {
		CString stmt = "";

		if ((dbvend == CShop::db_vendor::MySQL) || (dbvend == CShop::db_vendor::MariaDB)){
			stmt += this->colname;

			CString type = this->coltype;
			
			stmt += " " + type;
			if (!this->nullAllowed) {
				stmt += " NOT NULL";
			}

			if (this->autoincrement) {
				stmt += " AUTO_INCREMENT PRIMARY KEY"; // Wenn AUTO_INC gesetzt wird, MUSS bei MySQL die Spalte als Primary Key definiert werden!
			} else {

				if (this->defaultVal != "{undef}") {
					/*
						http://dev.mysql.com/doc/refman/5.6/en/blob.html
						> BLOB and TEXT columns cannot have DEFAULT values.
					*/
					if (this->coltype != "LONGTEXT") {
						if (this->defaultVal == "{NULL}") {
							stmt += " DEFAULT NULL";
						} else {
							if (this->IsStringType()) {
								stmt += " DEFAULT '" + this->defaultVal + "'";
							} else {
								stmt += " DEFAULT " + this->defaultVal;
							}
						}
					}
				}

			}
		} else if (dbvend == CShop::db_vendor::ACCESS || dbvend == CShop::db_vendor::ACCE97) {
			stmt += this->colname;

			CString type = this->coltype;

			if (type.Find("CHAR") > -1) { // CHAR und VARCHAR
				// unverändert lassen
			} else if (type == "LONGTEXT") {
				type = "MEMO";
			} else if (type == "DECIMAL(10,2)") {
				type = "CURRENCY";
			} else if (type == "INT" || type == "INTEGER") {
				// unverändert lassen
				if (this->autoincrement) type = "COUNTER";
			} else {
				AfxTrace("Unknown datatype: %s\n", type);
			}

			stmt += " " + type;
			if (!this->nullAllowed) {
				stmt += " NOT NULL";
			}

			// Gibts wohl in Access wohl nicht
			/*if (this->defaultVal != "{undef}") {
				if (this->defaultVal == "{NULL}") {
					stmt += " DEFAULT NULL";
				} else {
					if (this->IsStringType()) {
						stmt += " DEFAULT '" + this->defaultVal + "'";
					} else {
						stmt += " DEFAULT " + this->defaultVal;
					}
				}
			}*/
		} else if (dbvend == CShop::db_vendor::SQLSRV) {
			stmt += this->colname;

			CString type = this->coltype;

			if (type.Find("CHAR") > -1) { // CHAR und VARCHAR
				// unverändert lassen
			} else if (type == "LONGTEXT") {
				type = "TEXT";
			} else if (type == "DECIMAL(10,2)") {
				type = "CURRENCY";
			} else if (type == "INT" || type == "INTEGER") {
				// unverändert lassen
				if (this->autoincrement) type = "INT IDENTITY(1,1)";
			} else {
				AfxTrace("Unknown datatype: %s\n", type);
			}

			stmt += " " + type;
			if (!this->nullAllowed) {
				stmt += " NOT NULL";
			}

			if (!this->autoincrement) {
				if (this->defaultVal != "{undef}") {
					if (this->defaultVal == "{NULL}") {
						stmt += " DEFAULT NULL";
					} else {
						if (this->IsStringType()) {
							stmt += " DEFAULT '" + this->defaultVal + "'";
						} else {
							stmt += " DEFAULT " + this->defaultVal;
						}
					}
				}
			}
		} else {
			// Not supported
		}

		return stmt;
	}

	bool IsStringType() {
		CString datatype = coltype.MakeUpper();
	
		if (datatype.Find("CHAR") > -1) return TRUE;
		if (datatype.Find("TEXT") > -1) return TRUE;

		return false;
	}
	
};

class CDBDefTable: public CObject {
public:
	CString name;
	CTypedPtrList<CObList, CDBDefColumn*> columns;
	CTypedPtrList<CObList, CDBDefIndex*> indexes;
	CString charset; // -> DEFAULT CHARSET '...'
	CString attribs; // Andere Einstellungen für das Create Statement
	BOOL doNotReplicate;
	
	CDBDefTable(CString name, CString charset = "latin1", CString attribs = "Engine=MyISAM") {
		this->name = name;
		this->charset = charset;
		this->attribs = attribs;
		this->doNotReplicate = false;
	}
	~CDBDefTable() {
		while (columns.GetCount()) {
			delete columns.RemoveTail();
		}
	}

	void addColumn(CString colname, CString coltype, bool nullAllowed = true, CString defaultVal = "{undef}", bool autoincrement = false) {
		columns.AddTail(new CDBDefColumn(this->name, colname, coltype, nullAllowed, defaultVal, autoincrement));
	}
	void addIndex(CString indexname, CStringArray& columns, bool unique = false) {
		indexes.AddTail(new CDBDefIndex(this->name, indexname, columns, unique));
	}

	int getCreateStmts(CStringArray& outStatements, CShop::db_vendor dbvend = CShop::db_vendor::MySQL) {
		outStatements.RemoveAll();

		outStatements.Add(getCreateStmtTableOnly(dbvend));

		POSITION pos = this->indexes.GetHeadPosition();
		while (pos) {
			CDBDefIndex* pIndex = this->indexes.GetAt(pos);
			outStatements.Add(pIndex->getCreateStmt(dbvend));
			this->indexes.GetNext(pos);
		}

		return outStatements.GetCount();
	}

	CString getCreateStmtTableOnly(CShop::db_vendor dbvend = CShop::db_vendor::MySQL) {
		CString stmt = "";

		if ((dbvend == CShop::db_vendor::MySQL) || (dbvend == CShop::db_vendor::MariaDB)) {
			stmt = "CREATE TABLE " + this->name + "( \n";
			POSITION posT = this->columns.GetHeadPosition();
			while (posT) {
				CDBDefColumn* pCol = this->columns.GetAt(posT);
				
				CString col = "\t";
				col += pCol->getCreateStmt(dbvend);
				stmt += col;
				
				this->columns.GetNext(posT);
				if (posT) {
					stmt += ",\n";
				}
			}
			

			stmt += "\n)";

			// Engine=MyISAM DEFAULT CHARSET=latin1
			if (this->attribs != "") {
				stmt += " " + this->attribs;
			}
			if (this->charset != "") {
				stmt += " DEFAULT CHARSET=" + this->charset;
			}

			stmt += ";";
		} else if (dbvend == CShop::db_vendor::ACCESS ||
				   dbvend == CShop::db_vendor::ACCE97) {
			stmt = "CREATE TABLE " + this->name + "( \n";
			POSITION posT = this->columns.GetHeadPosition();
			while (posT) {
				CDBDefColumn* pCol = this->columns.GetAt(posT);
				
				CString col = "\t";
				col += pCol->getCreateStmt(dbvend);
				stmt += col;
				
				this->columns.GetNext(posT);
				if (posT) {
					stmt += ",\n";
				}
			}
			

			stmt += "\n)";
			stmt += ";";
		} else if (dbvend == CShop::db_vendor::SQLSRV) {
			stmt = "CREATE TABLE " + this->name + "( \n";
			POSITION posT = this->columns.GetHeadPosition();
			while (posT) {
				CDBDefColumn* pCol = this->columns.GetAt(posT);
				
				CString col = "\t";
				col += pCol->getCreateStmt(dbvend);
				stmt += col;
				
				this->columns.GetNext(posT);
				if (posT) {
					stmt += ",\n";
				}
			}
			

			stmt += "\n)";
			stmt += ";";
		} else {
			// Not supported
		}

		return stmt;
	}

	int getDropStmts(CStringArray& outStatements, CShop::db_vendor dbvend = CShop::db_vendor::MySQL) {
		outStatements.RemoveAll();

		// Indizes droppen 
		// Tabelle droppen
		POSITION pos = this->indexes.GetHeadPosition();
		while (pos) {
			CDBDefIndex* pIndex = this->indexes.GetAt(pos);

			if (dbvend == CShop::db_vendor::MySQL || 
				dbvend == CShop::db_vendor::ACCESS ||
				dbvend == CShop::db_vendor::ACCE97) {
				
				//executeSQL("DROP INDEX PGITEMIDX ON "+ prefix + tname);
				outStatements.Add("DROP INDEX " + pIndex->indexname + " ON " + this->name);
					
			} else if (dbvend == CShop::db_vendor::SQLSRV) {

				// SQLSRV: executeSQL("DROP INDEX "+ prefix + tname + ".PGITEMIDX");
				// outStatements.Add("DROP INDEX " + this->name + "." + pIndex->indexname);

			} else {
				// Not supported

				
			}

			this->indexes.GetNext(pos);
		}

		outStatements.Add("DROP TABLE " + this->name);

		return outStatements.GetCount();
	}

	CDBDefColumn* getColumnByName(CString name) {
		POSITION pos = this->columns.GetHeadPosition();
		while (pos) {
			CDBDefColumn* pCol = this->columns.GetAt(pos);
			if (pCol->colname == name) return pCol;
			this->columns.GetNext(pos);
		}
		return NULL;
	}

	CString getDropColumnStmt(CString colname) {
		return "ALTER TABLE " + this->name + " DROP COLUMN " + colname;
	}
};

class CDBDefines :
	public CObject
{
public:
	CDBDefines();
	~CDBDefines(void);

	CTypedPtrList<CObList, CDBDefTable*> tableDefs;	
	BOOL ol2;
	CString tableCreateAttribs;
	CString prefix;

	bool IsDBVendorSupported(CShop::db_vendor db_vendor) {
		if (db_vendor == CShop::db_vendor::MySQL) return true;
		if (db_vendor == CShop::db_vendor::ACCESS) return true;
		if (db_vendor == CShop::db_vendor::ACCE97) return true;
		if (db_vendor == CShop::db_vendor::SQLSRV) return true;
		if (db_vendor == CShop::db_vendor::MariaDB) return true;
		return false;
	}

	// Aufruf ohne Parameter: ganz normale Tabellen definieren
	// Für OL kann jede Fkt. nochmals aufgerufen werden, dabei muss das ol2==1 sein und in ol2TableName der Name der zus. Tabelle angegeben werden
	void defineADFORM(bool ol2 = false, CString ol2TableName = "");
	void defineGLOBALS(bool ol2 = false, CString ol2TableName = "");
	void defineISCAT(bool ol2 = false, CString ol2TableName = "");
	void defineITEM(bool ol2 = false, CString ol2TableName = "");
	void defineKIP(bool ol2 = false, CString ol2TableName = "");
	void defineSTOCKINFO(bool ol2 = false, CString ol2TableName = "");
	void defineLIST(bool ol2 = false, CString ol2TableName = "");
	void defineMERCH(bool ol2 = false, CString ol2TableName = "");
	void defineMERPAY(bool ol2 = false, CString ol2TableName = "");
	void defineOITEMS(bool ol2 = false, CString ol2TableName = "");
	void defineOLIST(bool ol2 = false, CString ol2TableName = "");
	void defineORDERS(bool ol2 = false, CString ol2TableName = "");
	void definePAGE(bool ol2 = false, CString ol2TableName = "");
	void definePAYADD(bool ol2 = false, CString ol2TableName = "");
	void definePSCAT(bool ol2 = false, CString ol2TableName = "");
	void defineSHOPLOG(bool ol2 = false, CString ol2TableName = "");
	void defineSITM(bool ol2 = false, CString ol2TableName = "");
	void defineSITSCAT(bool ol2 = false, CString ol2TableName = "");
	void defineSTATICURLS(bool ol2 = false, CString ol2TableName = "");
	void defineSYNONYME(bool ol2 = false, CString ol2TableName = "");
	void defineUDFORM(bool ol2 = false, CString ol2TableName = "");
	void defineADR(bool ol2 = false, CString ol2TableName = "");
	void defineUSR(bool ol2 = false, CString ol2TableName = "");
	void defineUSRDYN(bool ol2 = false, CString ol2TableName = "");
	void defineNOTIFY(bool ol2 = false, CString ol2TableName = "");


	CDBDefTable* getTableByName(CString name) {
		POSITION pos = this->tableDefs.GetHeadPosition();
		while (pos) {
			CDBDefTable* pTable = this->tableDefs.GetAt(pos);
			if (pTable->name == (this->prefix + name)) return pTable;
			this->tableDefs.GetNext(pos);
		}
		return NULL;
	}
	
	CStringList* getColNameList(CString Tablename) {
		CStringList* pColNames = new CStringList(); 
		CDBDefTable* tdef = getTableByName(Tablename);

		POSITION pos = tdef->columns.GetHeadPosition();
		while (pos) {
			CDBDefColumn* pCol = tdef->columns.GetAt(pos);
			pColNames->AddHead(pCol->colname);
			tdef->columns.GetNext(pos);
		}
		return pColNames;
	}

	bool GetDataType(CCatAttribName *pAtt, CString &ival, CString &text);
	int getInsertStmtsGLOBAL(CStringArray& outStatements);
};
