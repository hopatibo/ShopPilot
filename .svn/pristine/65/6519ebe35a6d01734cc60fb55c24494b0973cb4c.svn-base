#pragma once
#include "afxcoll.h"
class CAufschlag;
class CLieferzone;
class CHaendlerAufschlag;
class COrderItem;
class COrderList;
class CStatUser;
class CStatSearch;
class CTextObj;
class CFrame;
class CAList;
class CUserData;
class CAddressData;
class CHaendlerData;
class CSubCatalog;
class CFormObj;
class CKundenFilter;
class CDelItem;
class CDelKip;
class CDelSynonym;
class CDelItemEx;
class CDelSItem;
class CDelSItemEx;
class CDelPage;
class CDelPageEx;
class CDelUser;
class CDelAddress;
class CDelHaendlerAufschlag;
class CDelHaendler;
class CDelAufschlag;
class CDelOrderItem;
class CDelFormObj;
class CDelAList;
class CCatAttribData;
class CCatAttribName;
class CItem;
class CPage;
class CStatObj;
class CSubItem;
class CExtFileObj;
class CUniqueFile;
class CWaehrung;
class od_selected_attrib;
class CAutoGenImage;
class CKip;

class CExtFileObjList :
	public CObList
{
public:
	CExtFileObjList(void);
	~CExtFileObjList(void);
	virtual void Serialize(CArchive& ar);

	virtual CExtFileObj* GetAt(POSITION position);
	virtual POSITION AddHead(CExtFileObj* newElement);
	virtual POSITION AddTail(CExtFileObj* newElement);
};

class CSubItemList :
	public CObList
{
public:
	CSubItemList(void);
	~CSubItemList(void);
	virtual void Serialize(CArchive& ar);

	virtual CSubItem* GetAt(POSITION position);
	virtual POSITION AddHead(CSubItem* newElement);
	virtual POSITION AddTail(CSubItem* newElement);
};
class CStatObjList :
	public CObList
{
public:
	CStatObjList(void);
	~CStatObjList(void);
	virtual void Serialize(CArchive& ar);

	virtual CStatObj* GetAt(POSITION position);
	virtual CStatObj* GetHead();
	virtual CStatObj* GetTail();
	virtual POSITION AddHead(CStatObj* newElement);
	virtual POSITION AddTail(CStatObj* newElement);
};
class CPageList :
	public CObList
{
public:
	CPageList(void);
	~CPageList(void);
	virtual void Serialize(CArchive& ar);

	virtual CPage* GetAt(POSITION position);
	virtual POSITION AddHead(CPage* newElement);
	virtual POSITION AddTail(CPage* newElement);

	CPage* FindByPageId(int pgid);
	CPage* FindByPageTitle(CString title);
};
class CItemList :
	public CObList
{
public:
	CItemList(void);
	~CItemList(void);
	virtual void Serialize(CArchive& ar);

	virtual CItem* GetAt(POSITION position);
	virtual POSITION AddHead(CItem* newElement);
	virtual POSITION AddTail(CItem* newElement);
};


class CCatAttribNameList :
	public CObList
{
public:
	CCatAttribNameList(void);
	~CCatAttribNameList(void);
	virtual void Serialize(CArchive& ar);

	virtual CCatAttribName* GetAt(POSITION position);
    virtual void SetAt(POSITION position, CCatAttribName* newElement);
	virtual POSITION AddHead(CCatAttribName* newElement);
	virtual POSITION AddTail(CCatAttribName* newElement);
	BOOL compareLists(CCatAttribNameList *pCompareWith);
};
class CCatAttribList :
	public CObList
{
public:
	CCatAttribList(void);
	~CCatAttribList(void);
	virtual void Serialize(CArchive& ar);

	virtual CCatAttribData* GetAt(POSITION position);
	virtual POSITION AddHead(CCatAttribData* newElement);
	virtual POSITION AddTail(CCatAttribData* newElement);
};

class CAufschlagList: public CObList {
public:
	CAufschlagList(void);
	~CAufschlagList(void);
	virtual void Serialize(CArchive& ar);
	virtual CAufschlag* GetAt(POSITION position);
	virtual POSITION AddHead(CAufschlag* newElement);
	virtual POSITION AddTail(CAufschlag* newElement);
};

class CLieferzoneList: public CObList {
public:
	CLieferzoneList(void);
	~CLieferzoneList(void);
	virtual void Serialize(CArchive& ar);
	virtual CLieferzone* GetAt(POSITION position);
	virtual POSITION AddHead(CLieferzone* newElement);
	virtual POSITION AddTail(CLieferzone* newElement);
};

class CHaendlerAufschlagList: public CObList {
public:
	CHaendlerAufschlagList(void);
	~CHaendlerAufschlagList(void);
	virtual void Serialize(CArchive& ar);
	virtual CHaendlerAufschlag* GetAt(POSITION position);
	virtual POSITION AddHead(CHaendlerAufschlag* newElement);
	virtual POSITION AddTail(CHaendlerAufschlag* newElement);
};

class COrderItemList: public CObList {
public:
	COrderItemList(void);
	~COrderItemList(void);
	virtual void Serialize(CArchive& ar);
	virtual COrderItem* GetAt(POSITION position);
	virtual COrderItem* GetHead();
	virtual POSITION AddHead(COrderItem* newElement);
	virtual POSITION AddTail(COrderItem* newElement);
};

class COrderListList: public CObList {
public:
	COrderListList(void);
	~COrderListList(void);
	virtual void Serialize(CArchive& ar);
	virtual COrderList* GetAt(POSITION position);
	virtual POSITION AddHead(COrderList* newElement);
	virtual POSITION AddTail(COrderList* newElement);
};
class CStatUserList: public CObList {
public:
	CStatUserList(void);
	~CStatUserList(void);
	virtual void Serialize(CArchive& ar);
	virtual CStatUser* GetAt(POSITION position);
	virtual POSITION AddHead(CStatUser* newElement);
	virtual POSITION AddTail(CStatUser* newElement);
};
class CStatSearchList: public CObList {
public:
	int maxentries;
	CStatSearchList(void);
	~CStatSearchList(void);
	virtual void Serialize(CArchive& ar);
	virtual CStatSearch* GetAt(POSITION position);
	virtual CStatSearch* GetHead();
	virtual POSITION AddHead(CStatSearch* newElement);
	virtual POSITION AddTail(CStatSearch* newElement);
};
class CTextObjList: public CObList {
public:
	CTextObjList(void);
	~CTextObjList(void);
	virtual void Serialize(CArchive& ar);
	virtual CTextObj* GetAt(POSITION position);
	virtual POSITION AddHead(CTextObj* newElement);
	virtual POSITION AddTail(CTextObj* newElement);
};

class CFrameList :
	public CObList
{
public:
	CFrameList(void);
	~CFrameList(void);
	virtual void Serialize(CArchive& ar);

	virtual CFrame* GetAt(POSITION position);
	virtual POSITION AddHead(CFrame* newElement);
	virtual POSITION AddTail(CFrame* newElement);
};


class CAListList :
	public CObList
{
public:
	CAListList(void);
	~CAListList(void);
	virtual void Serialize(CArchive& ar);

	virtual CAList* GetAt(POSITION position);
	virtual POSITION AddHead(CAList* newElement);
	virtual POSITION AddTail(CAList* newElement);
};
class CUserDataList :
	public CObList
{
public:
	CUserDataList(void);
	~CUserDataList(void);
	virtual void Serialize(CArchive& ar);

	virtual CUserData* GetAt(POSITION position);
	virtual POSITION AddHead(CUserData* newElement);
	virtual POSITION AddTail(CUserData* newElement);
	CUserData* FindByKundennr(CString kundennr);
};

class CKipList:
	public CObList
{
public:
	CKipList(void);
	~CKipList(void);
	virtual void Serialize(CArchive& ar);

	virtual CKip* GetAt(POSITION position);
	virtual POSITION AddHead(CKip* newElement);
	virtual POSITION AddTail(CKip* newElement);
};

class CAddressDataList :
	public CObList
{
public:
	CAddressDataList(void);
	~CAddressDataList(void);
	virtual void Serialize(CArchive& ar);

	virtual CAddressData* GetAt(POSITION position);
	virtual POSITION AddHead(CAddressData* newElement);
	virtual POSITION AddTail(CAddressData* newElement);
	CAddressData* FindByAddressnr(int addressnr);
};

class CHaendlerDataList :
	public CObList
{
public:
	CHaendlerDataList(void);
	~CHaendlerDataList(void);
	virtual void Serialize(CArchive& ar);

	virtual CHaendlerData* GetAt(POSITION position);
	virtual POSITION AddHead(CHaendlerData* newElement);
	virtual POSITION AddTail(CHaendlerData* newElement);
	CHaendlerData* FindStandardHaendler();
};
class CSubCatalogList :
	public CObList
{
public:
	CSubCatalogList(void);
	~CSubCatalogList(void);
	virtual void Serialize(CArchive& ar);

	virtual CSubCatalog* GetAt(POSITION position);
	virtual POSITION AddHead(CSubCatalog* newElement);
	virtual POSITION AddTail(CSubCatalog* newElement);
};

class CFormObjList :
	public CObList
{
public:
	CFormObjList(void);
	~CFormObjList(void);
	virtual void Serialize(CArchive& ar);

	virtual CFormObj* GetAt(POSITION position);
	virtual POSITION AddHead(CFormObj* newElement);
	virtual POSITION AddTail(CFormObj* newElement);
};
class CKundenFilterList :
	public CObList
{
public:
	CKundenFilterList(void);
	~CKundenFilterList(void);
	virtual void Serialize(CArchive& ar);

	virtual CKundenFilter* GetAt(POSITION position);
	virtual POSITION AddHead(CKundenFilter* newElement);
	virtual POSITION AddTail(CKundenFilter* newElement);
};

/*
	Diese Klasse ist die Superclass aller CDel*List's
	Abhängig von "Bearbeiten > Einstellungen > Allgemein > LiveView nicht starten"
	werden die Delete-Statements für den lokalen Betrieb gespeichert oder nicht.
*/
class CDelList: public CObList {
public:
	CDelList();
protected:
	BOOL getLiveViewState();
private:
	BOOL m_bLiveView;
	BOOL m_bInitialized;
};

class CDelItemList: public CDelList {
public:
	CDelItemList(void);
	~CDelItemList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelItem* GetAt(POSITION position);
	virtual POSITION AddHead(CDelItem* newElement);
	virtual POSITION AddTail(CDelItem* newElement);
};

class CDelKipList: public CDelList {
public:
	CDelKipList(void);
	~CDelKipList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelKip* GetAt(POSITION position);
	virtual POSITION AddHead(CDelKip* newElement);
	virtual POSITION AddTail(CDelKip* newElement);
};

//Synonyme
class CDelSynonymList: public CDelList {
public:
	CDelSynonymList(void);
	~CDelSynonymList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelSynonym* GetAt(POSITION position);
	virtual POSITION AddHead(CDelSynonym* newElement);
	virtual POSITION AddTail(CDelSynonym* newElement);
};
//


class CDelItemExList: public CDelList {
public:
	CDelItemExList(void);
	~CDelItemExList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelItemEx* GetAt(POSITION position);
	virtual POSITION AddHead(CDelItemEx* newElement);
	virtual POSITION AddTail(CDelItemEx* newElement);
};

class CDelSItemList: public CDelList {
public:
	CDelSItemList(void);
	~CDelSItemList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelSItem* GetAt(POSITION position);
	virtual POSITION AddHead(CDelSItem* newElement);
	virtual POSITION AddTail(CDelSItem* newElement);
};

class CDelSItemExList: public CDelList {
public:
	CDelSItemExList(void);
	~CDelSItemExList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelSItemEx* GetAt(POSITION position);
	virtual POSITION AddHead(CDelSItemEx* newElement);
	virtual POSITION AddTail(CDelSItemEx* newElement);
};

class CDelPageList: public CDelList {
public:
	CDelPageList(void);
	~CDelPageList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelPage* GetAt(POSITION position);
	virtual POSITION AddHead(CDelPage* newElement);
	virtual POSITION AddTail(CDelPage* newElement);
};

class CDelPageExList: public CDelList {
public:
	CDelPageExList(void);
	~CDelPageExList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelPageEx* GetAt(POSITION position);
	virtual POSITION AddHead(CDelPageEx* newElement);
	virtual POSITION AddTail(CDelPageEx* newElement);
};

class CDelUserList: public CDelList {
public:
	CDelUserList(void);
	~CDelUserList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelUser* GetAt(POSITION position);
	virtual POSITION AddHead(CDelUser* newElement);
	virtual POSITION AddTail(CDelUser* newElement);
};


class CDelAddressList: public CDelList {
public:
	CDelAddressList(void);
	~CDelAddressList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelAddress* GetAt(POSITION position);
	virtual POSITION AddHead(CDelAddress* newElement);
	virtual POSITION AddTail(CDelAddress* newElement);
};



class CDelHaendlerAufschlagList: public CDelList {
public:
	CDelHaendlerAufschlagList(void);
	~CDelHaendlerAufschlagList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelHaendlerAufschlag* GetAt(POSITION position);
	virtual POSITION AddHead(CDelHaendlerAufschlag* newElement);
	virtual POSITION AddTail(CDelHaendlerAufschlag* newElement);
};

class CDelHaendlerList: public CDelList {
public:
	CDelHaendlerList(void);
	~CDelHaendlerList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelHaendler* GetAt(POSITION position);
	virtual POSITION AddHead(CDelHaendler* newElement);
	virtual POSITION AddTail(CDelHaendler* newElement);
};

class CDelAufschlagList: public CDelList {
public:
	CDelAufschlagList(void);
	~CDelAufschlagList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelAufschlag* GetAt(POSITION position);
	virtual POSITION AddHead(CDelAufschlag* newElement);
	virtual POSITION AddTail(CDelAufschlag* newElement);
};

class CDelOrderItemList: public CDelList {
public:
	CDelOrderItemList(void);
	~CDelOrderItemList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelOrderItem* GetAt(POSITION position);
	virtual POSITION AddHead(CDelOrderItem* newElement);
	virtual POSITION AddTail(CDelOrderItem* newElement);
};

class CDelFormObjList: public CDelList {
public:
	CDelFormObjList(void);
	~CDelFormObjList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelFormObj* GetAt(POSITION position);
	virtual POSITION AddHead(CDelFormObj* newElement);
	virtual POSITION AddTail(CDelFormObj* newElement);
};

class CDelAListList: public CDelList {
public:
	CDelAListList(void);
	~CDelAListList(void);
	virtual void Serialize(CArchive& ar);
	virtual CDelAList* GetAt(POSITION position);
	virtual POSITION AddHead(CDelAList* newElement);
	virtual POSITION AddTail(CDelAList* newElement);
};

class CUFileList :
	public CObList
{
public:
	CUFileList(void);
	~CUFileList(void);
	virtual void Serialize(CArchive& ar);
	virtual CUniqueFile* GetAt(POSITION position);
	virtual POSITION AddHead(CUniqueFile* newElement);
	virtual POSITION AddTail(CUniqueFile* newElement);
};

class CWaehrungList :
	public CObList
{
public:
	CWaehrungList(void);
	~CWaehrungList(void);
	virtual void Serialize(CArchive& ar);
	virtual CWaehrung* GetAt(POSITION position);
	virtual POSITION AddHead(CWaehrung* newElement);
	virtual POSITION AddTail(CWaehrung* newElement);
};

class od_selected_attrib_list:
	public CObList
{
public:
	od_selected_attrib_list(void);
	~od_selected_attrib_list(void);
	virtual void Serialize(CArchive& ar);
	virtual od_selected_attrib* GetAt(POSITION position);
	virtual POSITION AddHead(od_selected_attrib* newElement);
	virtual POSITION AddTail(od_selected_attrib* newElement);
};

class CAutoGenImageList:
	public CObList
{
public:
	CAutoGenImageList(void);
	~CAutoGenImageList(void);
	virtual void Serialize(CArchive& ar);
	virtual CAutoGenImage* GetAt(POSITION position);
	virtual POSITION AddHead(CAutoGenImage* newElement);
	virtual POSITION AddTail(CAutoGenImage* newElement);
	void copyElementsByVal(CAutoGenImageList *pCopyTo);
	void copyElementsByRef(CAutoGenImageList *pCopyTo);
	BOOL compareLists(CAutoGenImageList *pCompareWith);
	POSITION findByFieldName(CString field);
};

