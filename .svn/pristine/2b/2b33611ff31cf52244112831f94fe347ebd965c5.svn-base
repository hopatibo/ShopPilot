// StatObj.h: Schnittstelle für die Klasse CStatObj.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__STATOBJ__)
#define __STATOBJ__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "stdafx.h"
#include "DBDef.h"

class CShop;

class COrderList: public CObject  {
public:
	COrderList();
	COrderList(CString pcnt,CString pprice,CString baseid,CString listid1, CString listid2,
		CString pcustomprice,CArray <CString> &exdatastring_array, int iPosition, int NotifyTyp = 0);
	virtual ~COrderList();
	static CString Tablename; //Tabellenname in DB

protected:
	DECLARE_SERIAL(COrderList)

public:
	// temporäre statische Variablen;
	static CItem *it;
	static CSubItem *si ;
	static BOOL found;
	static BOOL foundsi;


public:
	virtual void Serialize( CArchive& ar );

	static CCatAttribNameList extra_attrib_name;
	CCatAttribList extra_attrib_data;
	BOOL MatchDatabyDBName(CString strSearch, CStringList *pFields, BOOL bCaseSensitive = FALSE, BOOL bTeilwort = TRUE, BOOL bMustStartWith = FALSE);
	CString GetDatabyDBName(CString col);
	CString GetDatabyName(CString Name);
	void SetDatabyDBName(CString col, CString val);
	BOOL TestDataByDBName(CString col, CString val);

	CString productid;
	CString price;
	CString count;
	CString baseid;
	CString memo1;
	CString memo2;
	int list1;
	int list2;
	int status;
	CTime Modified;
	CString customprice,custom1text,custom2text,custom3text;
	int position; // Positionsvariable

	void SetBaseid(CString s);
	void SetList1(CString s);
	void SetList2(CString s);
	void SetProductid(CString s);

	void SetStatus(CString s);
	void SetCount(CString s);
	void SetPrice(CString s);
	void SetMemo1(CString s);
	void SetMemo2(CString s);
	
	CString GetList1();
	CString GetList2();

	CString ItemIdText(CString baseid,CString listid1,CString listid2);

};

class CIstoolDoc;
#include "mylists.h"
#include "catobj.h"
class COrderItem: public CObject  {
public:
	COrderItem();
	COrderItem(BOOL flag); // Zur Unterscheidung zur Seriallisierung
	BOOL Create(CString line, CIstoolDoc * pd, COrderItem *last);
	virtual ~COrderItem();
	BOOL m_tempobject; // temporäre Objekte brauchen nicht aus der DB gelsöscht zu werden

protected:
	DECLARE_SERIAL(COrderItem)

public:
	// Namen der benutzerdefinierten Felder
	static CCatAttribNameList extra_attrib_name;
	static void AddStandardAttribNames();
	static CString Tablename; //Tabellenname in DB

	void createUser(CUserData* u);
	COrderListList mylist;
	BOOL IsNewer(COrderItem *last);
	BOOL MatchDatabyDBName(CString strSearch, CStringList *pFields, BOOL bCaseSensitive = FALSE, BOOL bTeilwort = TRUE, BOOL bMustStartWith = FALSE);
	CString GetDatabyDBName(CString iname);
	CString GetDatabyNameforDB(CString iname);
	CString GetDatabyName(CString Name);
	void SetDatabyDBName(CString name, CString val);
	virtual void Serialize( CArchive& ar );
	CString type; // erster Buchstabe 
	CString sessionid;
	CTime rtime;
	CString anrede;
	CString vorname;
	CString name;
	CString firma;
	CString BLZ;
	CString konto;
	CString zahlung;
	CString versand;   //e3.0
	CString ort;
	CString PLZ;
	CString strasse;
	CString email;
	CString tel;
	CString fax;
	CString browser;
	CString client;
	CString LKZ;		//1.22
	CString zusatz;		//1.22
	CString haendlerid;   //e1.10
	CString kundennr; //e1.10
	CString subkatalogid; //e1.10
	CString xmlorder;   //e1.5
	CTime   lastprint;	//e1.5
	CTime   lastexport; //e1.5

	//zusätzliche Attribute wie CUserData
	CCatAttribList extra_attrib_data_user;
	// eigne zusätzliche Attribute

	int status; //Status der Bestellung
	CString trackingcode; //Packetverfolgung

	void SetStatus(int s);

	int m_iOrderNr;
	void SetOrderNr(int iOrderNr);
	int  GetOrderNr();


//
//#define NOTIFY_TYPE_ORDER   0
//#define NOTIFY_TYPE_SILENTORDER   1
//#define NOTIFY_TYPE_CONTACT 2
//#define NOTIFY_TYPE_USER_MODI 3
//#define NOTIFY_TYPE_NEW_USER 4

	int m_iNotifyType; //e2.5 2006 serialisieren
	void SetNotifyType(int iOrderType);
	int GetNotifyType();

	CTime Modified; //letzte Änderung

	CCatAttribList extra_attrib_data;
	int newone;

	void SetStatus(CString s);
	void SetShippingInfo(CString t);
	void SetRtime(CString ts);
	void SetKundenNr(CString k);
	void SetSessionId(CString sid);
	void SetHaendlerId(CString hid);
	void SetSubkatalogId(CString sid);

};


class CStatItem: public CObject  {
public:
	CStatItem();
	BOOL Create(CString line);
	virtual ~CStatItem();

protected:
	DECLARE_SERIAL(CStatItem)

public:
	BOOL IsNewer(CStatItem *last);
	CString GetDatabyName(CString iname);
	__time64_t GetDataTimeValuebyName(CString name);
	BOOL IsNewSession(CStatItem *lasti);
	
#define STATITEM_ATTRIBS_CREATE "REQUEST CHAR[25],SESSIONID CHAR[25],\
PRODUCTID CHAR[25], CLIENT VARCHAR[255], BROWSER VARCHAR[255], TYPE CHAR[25],\
RTIME CHAR[25],HAENDLERID CHAR[25],KUNDENNR CHAR[25], WKPRODSUM CHAR[25], ADSOURCE CHAR[25]"

#define STATITEM_ATTRIBS_INSERT "REQUEST,SESSIONID,\
PRODUCTID, CLIENT,BROWSER, TYPE,\
RTIME,HAENDLERID,KUNDENNR,WKPRODSUM,ADSOURCE"

	virtual void Serialize( CArchive& ar );
	CString request;
	CString sessionid;
	CString productid;
	CString client;
	CString browser;
	CString type;
	CTime	rtime;
	CString haendlerid;
	CString kundennr;
	CString wkprodsum;
	CString adsource;
};


class CStatUser: public CObject  {
public:
	CStatUser();
	CStatUser(CString h,CString b,CString S, int SL, CTime starttime,CString hid,CString kdnr);
	virtual ~CStatUser();
protected:
	DECLARE_SERIAL(CStatUser)

public:
	CString GetDatabyName(CString iname);
	__time64_t GetDataTimeValuebyName(CString name);
	CTime rtime;
	CString client;
	CString browser;
	CString sessionid;
	CString haendlerid;
	CString kundennr;
	int sessionlength;
	int incartcnt;
	int ordercnt;
};


class CStatSearch: public CObject  {
public:
	CStatSearch();
	CString GetDatabyName(CString iname);
	__time64_t GetDataTimeValuebyName(CString name);
	BOOL Create(CString line);
	BOOL IsNewer(CStatSearch *last);
	virtual void Serialize( CArchive& ar );
	virtual ~CStatSearch();
protected:
	DECLARE_SERIAL(CStatSearch)

public:
	CString request;
	CString foundcnt;
	CString searchword;
	CString client;
	CString browser;
	CString type;
	CTime rtime;
	CString haendlerid;
	CString kundennr;
	CString sessionid;
	CString status;
};

class CIstoolDoc;


class CStatItemList : public CObList
{
public:
	CStatItemList();
	virtual ~CStatItemList();
	CDBDef *m_pdb;
	CString ConnectStr;
	CString Tablename;
	BOOL usedatabase;
	int maxentries;
	CString ignorehosts;
	CString ignorebrowser;
	BOOL AddNewItem(CStatItem *si, CDBDef *pdb, BOOL update);
	void CopyItemsToDB(CDBDef *pdb);
	virtual void Serialize( CArchive& ar );
	virtual CStatItem* GetAt(POSITION position) { return (CStatItem*)CObList::GetAt(position); }
	virtual CStatItem* GetHead() { return (CStatItem*)CObList::GetHead(); }
	virtual CStatItem* GetTail() { return (CStatItem*)CObList::GetTail(); }
	static int MsgBoxCount;
	static int Analyse(			 CObList &adconvlist,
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
							 );

protected:
	DECLARE_SERIAL(CStatItemList)
};

class CStatObj : public CObject  
{
public:
	CStatObj();
	virtual ~CStatObj();

protected:
	DECLARE_SERIAL(CStatObj)

public:
	void ExportStatistik(CIstoolDoc * pd);
	void ExportAuftrag(CIstoolDoc * pd);
	void ExportSuch(CIstoolDoc * pd);
	int logdown(CString code,CString &lines);
	CString GetTimeSpan();
	BOOL Create(CIstoolDoc * pd);
	virtual void Serialize( CArchive& ar );
	CString m_statfile;
	CStatItemList mysitems;

	COrderItemList myorders;
	CStatUserList myuser;	  // nicht persistent 
	CStatSearchList mysearch;
	
	void ScanStatsItem(CStatItem* ps);
	CIstoolDoc* pdoc;
};


class ASConversion : public CObject {
public:
	ASConversion();
	CString Name;
	int OrderCount;
	int PageCount;
	CString Session;
	CTime contact;
	float Amount;
};

class ASConversionSum : public CObject {
public:
	ASConversionSum();
	CString Name;
	int OrderCount;
	int LeadCount;
	int PageCount;
	float Amount;
};

#endif // !defined(__STATOBJ__)

