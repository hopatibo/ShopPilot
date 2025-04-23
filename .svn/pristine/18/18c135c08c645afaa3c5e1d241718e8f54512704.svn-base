// CatAttrib.h: Schnittstelle für die Klasse CCatAttrib.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CATATTRIB_H__C9160EA3_A430_11D4_8DC1_004854639876__INCLUDED_)
#define AFX_CATATTRIB_H__C9160EA3_A430_11D4_8DC1_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "FlatHeaderCtrl.h"
#include "Shop.h"

class CItem;
class CItemEx;
class CSubItem;
class CUserData;
class CAddressData;
class COrderItem;
class CFileObj;


class CCatAttribName : public CObject  
{
protected:
	DECLARE_SERIAL(CCatAttribName)
public:
	typedef enum
	{
		BDD_TEXTNUM,
		BDD_DATE, 
		BDD_FILEIMG,
		BDD_FILEHTML,
		BDD_FILEMEDIA,
		BDD_TEXTLONG,
		BDD_RES1,
		BDD_RES2,
		BDD_RES3,
		BDD_RES4,
		BDD_RES5,
		BDD_RES6,
		BDD_MAX,
		INT_TEXTNUM,
		INT_INT,
		INT_DATE,
		INT_FLOAT,
		INT_TEXTLONG,
		INT_TEXT25,
		INT_TEXT40,
		INTERNAL_MAX,

	}   BDD_DTYPE;

	CString GetSQLType(CShop::db_vendor dbVendor=CShop::ACCESS);

	CCatAttribName();
	virtual ~CCatAttribName();
	CString name;
	CString extname; //für import
	CString colname; //Spaltenname in DB
	CString alias;   //für Anzeige Spaltenüberschriften (noch nicht Verwendet)

	EDataType  sorttype; 
	BDD_DTYPE datatype;
	BOOL visible;
	BOOL use_in_subitems;
	int size;
	int order;
	void SetSortType(BDD_DTYPE dt);
	
	static BOOL UniqueBDName(CString m_name);

public:
	virtual void Serialize( CArchive& ar );
};

class CCatAttribData : public CObject  
{
protected:
	DECLARE_SERIAL(CCatAttribData)
public:
	CCatAttribData(); // für Serialisierung
	CCatAttribData(CCatAttribName *an);
	virtual ~CCatAttribData();
	CString GetValue();
	CString GetValueDB();
	
	void SetValue(CString v, CItem *it);
	void SetValue(CString v, CSubItem *si);
	void SetValue(CString v, CItemEx *it);
	void SetValue(CString v, CUserData *it);
	void SetValue(CString v, CAddressData *it);
	void SetValue(CString v, COrderItem *it);
	void SetValue(CString v, COrderList *it);
	void SetValue(CString v, CHaendlerData *it);
	void SetValue(CString v, CPage *it);
	void SetValue(CString v, CPageEx *it);

	void Setup(CCatAttribName *an);

	CCatAttribName* np;
	CFileObj *fp; // Falls ein Dateiname gespeichert wird
	BOOL Modified;// Status der Datei merken (Modified bedeutet muss noch übertragen werden) 
	CString name; // Serialisierung braucht den Namen zur Zuordnung 
	
	/* 
		Diese Variablen sind doppelt vorhanden (einmal hier und einmal in CFileObj).
		Normalerweise (im Programmablauf) sind die Variablen in CFileObj relevant.
		Da die dortigen Variablen aber nicht serialisiert werden, 
		gibt es diese Kopien hier, welche in mitserialisiert werden und
		danach mit den CFileObj's abgeglichen werden.
	*/
	BOOL autogenimg; // Autom. Bilderzeugung
	CString autogenimg_srcfile;
	CString autogenimg_srcmd5;
	

	void Clone(CCatAttribData *d, COrderItem *it);


public:
	virtual void Serialize( CArchive& ar);
private:
	CString value;
};

#endif // !defined(AFX_CATATTRIB_H__C9160EA3_A430_11D4_8DC1_004854639876__INCLUDED_)
