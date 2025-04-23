#pragma once



// SQLtoDataObj-Befehlsziel
class CIstoolDoc;
class CItem;
class CUserData;
class CPage;
class CStatObj;
class CSubCatalog;
class CFormObj;
class CHaendlerData;
class COrderList;
class SQLtoDataObj : public CObject
{
public:
	enum CalledBy {
		standard,				// 0	// Default-Wert für Aufrufe wie bisher, nur für Modulinstallation wird 1 übergeben
		modulinstallation		// 1
	};

	SQLtoDataObj(CIstoolDoc* p, CStringList* pLogList = NULL, int iCalledBy = CalledBy::standard);
	virtual ~SQLtoDataObj();
private:
	CalledBy m_calledBy;
	CSubCatalog* GetSubcatByNameLang(CString name, CString lang);
	CStringList* m_pLog;
	CIstoolDoc * pdoc;
	CStringList m_cols,m_vals;
	CStringList m_wcols,m_wvals; // where columns
	CString Tablename;
	CString Sourcefile;
	CString Destfile;


	BOOL Item(int type, CString sql);
	BOOL SubItem(int type, CString sql);
	BOOL Order(int type, CString sql);
	BOOL Oitem(int type, CString sql);
	BOOL Usr(int type, CString sql);
	BOOL Page(int type, CString sql);
	BOOL PageEx(int type, CString sql);
	BOOL ItemEx(int type, CString sql);
	BOOL Extfiles(int type, CString sql);
	BOOL Subcats(int type, CString sql);
	BOOL Udform(int type, CString sql);
	BOOL HaendlerData(int type, CString sql);
	BOOL AppendFile(int type, CString sql);
	BOOL RemoveFile(int type, CString sql);
	void getCommentIdentifier(CString filename, CString *cib, CString *cie);

public:
	CString SQLGetValByColName(CString name, BOOL bDelete = FALSE);
	CString SQLGetWValByWColName(CString name);
	BOOL Create(CString l);
	int ParseSQL(CString l);
	void ExtractColnames(CStringList &cols, CString colstr);
	void ExtractValues(CStringList &vals, CString valstr);
	CString GetValue(CString valstr, int &p , BOOL &empty);
	void GetColValPairs(CString l,int &p, CStringList &cols, CStringList &vals);

	BOOL InsertNewObject(CString Tablename, CStringList Columnlist, CStringList Valuelist);
	BOOL UpdateObject(CString Tablename, CStringList Columnlist, CStringList Valuelist, CString Indexvalue);
	BOOL DeleteObject(CString Tablename, CString Indexvalue);
	
	BOOL CheckWs_AND(CItem* i);
	BOOL CheckWs_AND(CUserData* u);
	BOOL CheckWs_AND(CPage* p);
	BOOL CheckWs_AND(CFormObj* o);
	BOOL CheckWs_AND(CHaendlerData* h);
	BOOL CheckWs_AND(COrderList* p);

	void SortInPage(CItem *pi, CString val);
};


