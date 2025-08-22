// CatObj.h : header file
//
#ifndef __CATOBJ_H__
#define __CATOBJ_H__


#define LINK(item) (item->linkobj?(CItem*)item->linkobj:(CItem*)item)

#define START_OL_PAGE	1000000000
#define END_OL_PAGE		1099999999

#define START_INFO_PAGE	1200000000
#define END_INFO_PAGE	1300000000
#define START_FORM_PAGE	1300000000
#define END_FORM_PAGE	1400000000
#define START_DIR_PAGE	1400000000
#define END_DIR_PAGE	1500000000

// Seiten über diesem Offset gehören zu Modulen
#define MODULE_OFFSET     90000000 

#define COMP_ALL			1
#define COMP_DESCRIPTION	2
#define COMP_PRICE			3

class CShop;

#include "mylists.h"

class CFileObj : public CObject
{
public:
	static void RemoveCatFiles();
	static int GetCount();

	void SetFilename(CString f);
	void SetFilenameNoChange(CString f);

	void setAutoGenImg(BOOL bAutoScaled);
	BOOL getAutoGenImg();
	void setAutoGenImgSrcFile(CString filename);
	CString getAutoGenImgSrcFile();
	void setAutoGenImgSrcMD5(CString md5);
	CString getAutoGenImgSrcMD5();

	void setAutoGenImgSrcStatus(CFileStatus* pStatus = NULL); // NULL = undef (Statusinfos löschen)
	BOOL getAutoGenImgSrcStatus(CFileStatus* pStatusOut); // TRUE wenn Statusinfos gespeichert waren, sonst FALSE

	CString GetFilename();

	CFileObj();
	~CFileObj();

protected:
	DECLARE_SERIAL(CFileObj)

public:
	virtual void Serialize( CArchive& ar );
	BOOL cgi;     // Datei ist im CGI-verzeichnis
	BOOL catfile; // Datei wird bei neuen Katalogdaten gelöscht
	BOOL enabled; // Datei ist notwendig

	BOOL autogen; // Datei wirdgeneriert;
protected:
	BOOL autogenimg; // Diese Bild-Datei wird autom. aus einer anderen erzeugt.
	CString autogenimg_srcfile;
	CString autogenimg_srcmd5;
private:
	CString filename;

public:
	CString MD5Checksum; // für cgi Dateien
	
	BOOL Modified; //Dateiname wurde verändert
	static CFileObj* root; //root
	CString GetExtension(); //Dateierweiterung extrahieren
	CFileObj *next;
	CFileObj *prev;
};

// Listen der gelöschten Objekte
class CDelItem : public CObject
{
protected:
	DECLARE_SERIAL(CDelItem)
public:
	CString ItemId;
	CString PageId;
	int local;
	int remote;
	CDelItem(CString pid, CString iid);
	CDelItem();
	~CDelItem();
	static CDelItem* root; //root
	CDelItem *next;
	CDelItem *prev;
public:
	virtual void Serialize( CArchive& ar );

	static 	CDelItemList mydellist;
};



// Listen der gelöschten Objekte
class CDelKip : public CObject
{
protected:
	DECLARE_SERIAL(CDelKip)
public:
	CString ItemId;
	CString UserId;
	int local;
	int remote;
	CDelKip(CString userid, CString iid);
	CDelKip();
	~CDelKip();
	static CDelKip* root; //root
	CDelKip *next;
	CDelKip *prev;
public:
	virtual void Serialize( CArchive& ar );

	static 	CDelKipList mydellist;
};




// Listen der gelöschten Objekte
class CDelAList : public CObject
{
protected:
	DECLARE_SERIAL(CDelAList)
public:
	CString m_liid;
	int local;
	int remote;
	CDelAList(CString liid);
	CDelAList();
	~CDelAList();
public:
	virtual void Serialize( CArchive& ar );
};


class CDelItemEx : public CObject
{
protected:
	DECLARE_SERIAL(CDelItemEx)
public:
	CString ItemId;
	CString PageId;
	int subcatid;
	int local;
	int remote;
	CDelItemEx(CString iid, CString pid, int scid);
	CDelItemEx();
	~CDelItemEx();
	static CDelItemEx* root; //root
	CDelItemEx *next;
	CDelItemEx *prev;
public:
	virtual void Serialize( CArchive& ar );

	static 	CDelItemExList mydellist;
};


class CDelPage  : public CObject
{ 
protected:
	DECLARE_SERIAL(CDelPage)
public:
	CString PageId;
	int local;
	int remote;
	CDelPage(CString pid);
	CDelPage();
	~CDelPage();
	static CDelPage* root; //root
	CDelPage *next;
	CDelPage *prev;
public:
	virtual void Serialize( CArchive& ar );
	static 	CDelPageList mydellist;

};


class CDelPageEx  : public CObject
{ 
protected:
	DECLARE_SERIAL(CDelPageEx)
public:
	CString PageId;
	int subcatid;
	int local;
	int remote;
	CDelPageEx(CString pid, int subcatid);
	CDelPageEx();
	~CDelPageEx();
	static CDelPageEx* root; //root
	CDelPageEx *next;
	CDelPageEx *prev;
public:
	virtual void Serialize( CArchive& ar );
	static 	CDelPageExList mydellist;

};

class CDelUser  : public CObject
{ 
protected:
	DECLARE_SERIAL(CDelUser)
public:
	CString UserId;
	int local;
	int remote;
	CDelUser(CString pid);
	CDelUser();
	~CDelUser();
	static CDelUser* root; //root
	CDelUser *next;
	CDelUser *prev;
public:
	virtual void Serialize( CArchive& ar );
	static 	CDelUserList mydellist;
};


class CDelAddress  : public CObject
{ 
protected:
	DECLARE_SERIAL(CDelAddress)
public:
	CString AddressId;
	int local;
	int remote;
	CDelAddress(CString pid);
	CDelAddress();
	~CDelAddress();
	static CDelAddress* root; //root
	CDelAddress *next;
	CDelAddress *prev;
public:
	virtual void Serialize( CArchive& ar );
	static 	CDelAddressList mydellist;
};





class CDelHaendlerAufschlag  : public CObject
{ 
protected:
	DECLARE_SERIAL(CDelHaendlerAufschlag)
public:
	CString HaendlerId;
	CString AufschlagId;
	int local;
	int remote;
	CDelHaendlerAufschlag(int pid, CString hid);
	CDelHaendlerAufschlag();
	~CDelHaendlerAufschlag();
	static CDelHaendlerAufschlag* root; //root
	CDelHaendlerAufschlag *next;
	CDelHaendlerAufschlag *prev;
public:
	virtual void Serialize( CArchive& ar );
	static 	CDelHaendlerAufschlagList mydellist;
};

class CDelHaendler  : public CObject
{ 
protected:
	DECLARE_SERIAL(CDelHaendler)
public:
	CString HaendlerId;
	int local;
	int remote;
	CDelHaendler(CString pid);
	CDelHaendler();
	~CDelHaendler();
	static CDelHaendler* root; //root
	CDelHaendler *next;
	CDelHaendler *prev;
public:
	virtual void Serialize( CArchive& ar );
	static 	CDelHaendlerList mydellist;
};

class CDelFormObj  : public CObject
{ 
protected:
	DECLARE_SERIAL(CDelFormObj)
public:
	CString FormObjId;
	int local;
	int remote;
	CDelFormObj(CString pid);
	CDelFormObj();
	~CDelFormObj();
	static CDelFormObj* root; //root
	CDelFormObj *next;
	CDelFormObj *prev;
public:
	virtual void Serialize( CArchive& ar );
	static 	CDelFormObjList mydellist;
};

class CDelAufschlag  : public CObject
{ 
protected:
	DECLARE_SERIAL(CDelAufschlag)
public:
	CString AufschlagId;
	CString HaenlderId;
	int local;
	int remote;
	CDelAufschlag(int pid);
	CDelAufschlag();
	~CDelAufschlag();
	static CDelAufschlag* root; //root
	CDelAufschlag *next;
	CDelAufschlag *prev;
public:
	virtual void Serialize( CArchive& ar );
	static 	CDelAufschlagList mydellist;
};

class CDelOrderItem  : public CObject
{ 
protected:
	DECLARE_SERIAL(CDelOrderItem)
public:
	int ordernr;
	CString SessionId;
	CTime otime;
	int local;
	int remote;
	CDelOrderItem(CString ses, CTime t, int iOrdernr);
	CDelOrderItem();
	~CDelOrderItem();
	static CDelOrderItem* root; //root
	CDelOrderItem *next;
	CDelOrderItem *prev;
public:
	virtual void Serialize( CArchive& ar );
	static 	CDelOrderItemList mydellist;
};

class CDelSItem  : public CObject
{
protected:
	DECLARE_SERIAL(CDelSItem)
public:
	CString SItemId;
	int local;
	int remote;
	CDelSItem(CString sid);
	CDelSItem();
	~CDelSItem();
	static CDelSItem* root; //root
	CDelSItem *next;
	CDelSItem *prev;
public:
	virtual void Serialize( CArchive& ar );
	static 	CDelSItemList mydellist;
};

class CDelSItemEx  : public CObject
{
protected:
	DECLARE_SERIAL(CDelSItemEx)
public:
	CString SItemId;
	int local;
	int remote;
	CDelSItemEx(CString sid);
	CDelSItemEx();
	~CDelSItemEx();
	static CDelSItemEx* root; //root
	CDelSItemEx *next;
	CDelSItemEx *prev;
public:
	virtual void Serialize( CArchive& ar );
	static 	CDelSItemExList mydellist;
};


class CExtFileObj : public CObject
{
public:
	CExtFileObj();
protected:
	DECLARE_SERIAL(CExtFileObj)

public:
	static CString Tablename;
	CFileObj file;
	CString GetFile();
	void SetFile(CString f);
	
	static int RemoveExtFile(CString filename);
	static bool FindFile(CString filename);

	virtual void Serialize( CArchive& ar );
};

class CPage;
class CCatAttribData;


class CCatObj : public CObject
{
// Construction
public:
	CCatObj();
	~CCatObj();
protected:
	DECLARE_SERIAL(CCatObj)


// Attributes
private:
	CString IdNr;
	CString PageRef;
	CString Description;
	CFileObj Picture;
	BOOL Link;
	CPage* parent;


// Operations
public:
	 void setIdNr(char * Nr);
	 void setIdNr(int Nr);
	 void setPageRef(char * Ref);
	 void setDescription(char * Des);
	 void setPicture(char * Pic);
	 void setIdNr(CString Nr);
	 void setPageRef(CString Ref);
	 void setHaendlerId(CString hid); //gleiches Feld wie PageRef

	 void setDescription(CString Des);
	 void setPicture(CString Pic);
	 void  setLink(BOOL l);
	 char* GetIdNr();
	 int GetIntIdNr();
	 char* GetPageRef();

	 char* GetHaendlerId(); //gleiches Feld wie PageRef

	 char* GetDescription();
	 //char* GetPicture();
	 CString GetPicture();
	 BOOL GetLink();
	 int GetOType();
	 void SetOType(int ot);
	
	 BOOL isFixed();
	 void markDeletable();

 	 CPage* GetParent();
 	 void SetParent(CPage*);
	 BOOL isModified(CTime time);
	 void SetModified();

	 CFileObj* getPictureObj() { return &Picture; }

 	enum COState
	{
		CO_UNDEF = -1,
		CO_NORMAL = 0,
		CO_FIXED = 1,   // nicht durch import löschbar
		CO_TOBEDELETED =2, //temporär
		CO_FIXEDPAGE_NORMALITEMS = 3 // Sondertyp für Infoseiten; Standard ist CO_FIXED, was jedoch das Löschen von Artikeln per Import verhindert
	} otype;

	CTime Modified;	// Änderungsdatum
	CTime Created;	// Erstellungsdatum

	// Hilfsflag nur für interaktive Anlage eines neuen Elements
	BOOL notstored;   // Element wurde noch nicht in der DB gespeichert

	// Hilfsflag nur für Import von Subkatalogen
	BOOL notimported; // Element ist nicht in den Importdaten

	CCatObj *linkobj; //zeigt bei Verknüpfung auf das Original

	//zusätzliche Attribute
	CCatAttribList extra_attrib_data;

	static BOOL create_no_delobj;

private:
//	 CCatObj *lnkObj(); //alt , nuss jedoch wegen Serialisierung bestehen bleiben
public:
	virtual void Serialize( CArchive& ar );

};

// Formular Antwortseiten
class CFormObj : public CCatObj
{
// Construction
public:
	static CString Tablename;
	CString GetDatabyName(CString name);
	void SetDatabyDBName(CString name, CString val);
	BOOL TestDataByDBName(CString col, CString val);

	CFormObj();
	CFormObj::~CFormObj();

protected:
	DECLARE_SERIAL(CFormObj)


// Attributes
private:
	CString  NextPage;
	CFileObj UsrMailTemplate;
	CFileObj MerchMailTemplate;
	CString  udc;
	CString  Subject;

	CFileObj ActionTemplate; 
	int ActionTypeNr;

	BOOL m_bUseCaptcha;

// Operations
public:
	int GetRType();
	void SetRType(int rt);

	void SetUsrMailTemplate(CString templ);
	CString GetUsrMailTemplate();

	void SetMerchMailTemplate(CString templ);
	CString GetMerchMailTemplate();

	void SetMailSubject(CString subj);
	CString GetMailSubject();

	void SetNextPage(CString next);
	CString GetNextPage();

	void SetUdc(CString c);
	CString GetUdc();

	void SetActionTypeNr(int nr);
	int GetActionTypeNr();

	void SetActionTemplate(CString t);
	CString GetActionTemplate();

	void setUseCaptcha(BOOL bUseCaptcha = TRUE);
	BOOL getUseCaptcha();

	enum CResultState
	{
		CR_POSITIVE = 0,	//pos 
		CR_NEGATIVE = 10,	//neg 
	} rtype;

public:
	virtual void Serialize( CArchive& ar );

};

class CItem;
class CSubItemEx;
class CSubCatalog;
class CSubCatalogList;


class CSubItem : public CCatObj
{

protected:
	DECLARE_SERIAL(CSubItem)

	static CString Tablename;

// Attributes 
private:
	CString IdNr;
	CString Price;
	CString Description; //nicht mehr verwendet
	CString Staffel;
	CString ItemRef;
	CSubItem* next ;
	CSubItem* prev ;

// Operations
public:
	 CSubItem(CSubCatalogList *mysubcats);
	 CSubItem();
     CSubItem(CArchive &ar);
	 ~CSubItem();
	 void SetItemRef(CString Ref);
	 void SetPrice(CString Price);
	 void SetStaffel(CString Price);
	 CString GetItemRef();
	 CString GetPrice();
	 CString GetStaffel();

	CSubItem* GetNext();
	CSubItem* GetPrev();
	void SetNext(CSubItem*);
	void SetPrev(CSubItem*);
	void SetNextModi(CSubItem*);
	void SetPrevModi(CSubItem*);

	CString GetDatabyName(CString name);
	void SetDatabyName(CString name, CString val);

	CFileObj* getFileObjByName(CString name);
	void SetDatabyDBName(CString name, CString val);
	CString GetDatabyDBName(CString name);

	CSubItemEx* subitemexroot;

public:
//	static CSubItem* CreateCopiedElement(CSubItem *pItem);
//	static CSubItem* CreateCopiedList(CSubItem *pList);
//	static CSubItem* FindItemByIdNr(CSubItem* pList, CString Id);
//	static int GetListCount(CSubItem* pList);
//	BOOL CompareElements(CSubItem* pItem, int mask);
//	static BOOL CompareLists(CSubItem *pList1, CSubItem *pList2, int mask);
	virtual void Serialize( CArchive& ar );

};
/////////////////////////////////////////////////////////////////////////////


class CSubItemEx
{

// Attributes
private:
	CString Price;

// Operations
public:
	CTime Modified;

	CSubItemEx* next ;
	CSubItemEx* prev ;
	
	int subcatid;
	CString Description;
	
	CSubItemEx(CSubItemEx** p_subcatsubitems);
	void Delete(CSubItemEx** p_subcatsubitems, CString itemid, BOOL create_no_delobj = FALSE);

	void SetPrice(CString Price);
	CString GetPrice();

	void SetDescription(CString strNew);
	CString GetDescription();

	CSubItemEx* GetNext();
	CSubItemEx* GetPrev();
	void SetNext(CSubItemEx*);
	void SetPrev(CSubItemEx*);

	CString GetDatabyName(CString name);

public:
	void Serialize( CArchive& ar );

};
/////////////////////////////////////////////////////////////////////////////

class CItem;
class CPageEx;
class CSubCatalog;
class CPageList;
class CSubCatalogList;
class CPage : public CCatObj {
public:
	static CString Tablename;
	CPage();
//	CPage(CPageList *mypages, BOOL hide = TRUE);
	CPage(CSubCatalogList *mysubcats, BOOL hide = TRUE, BOOL bForceHiddenInSubcats = FALSE);
	~CPage();
protected:
	DECLARE_SERIAL( CPage )
private:
	CFileObj Template;
	CFileObj Icon;
	CString Titel;

	//SEO-URL
	CString seo_url;

	// Verknüpfung 
	CItem* item;
	CPage* next ;
	CPage* prev ;

public:
	//zusätzliche Attribute
	CCatAttribList extra_attrib_data;
	static CCatAttribNameList extra_attrib_name;

	CString GetSeoUrl();
	void	SetSeoUrl( CString u);

	BOOL is_dirty_by_import; // Es wurden neue Artikel importiert

	CString GetDatabyName(CString name);
	void SetDatabyDBName(CString name, CString val);
	BOOL TestDataByDBName(CString col, CString val);

	CPageEx* pageexroot;

	static CString def_temp_verz;
	static CString def_temp_produ;

	void setTemplate(char *temp);
	void setTemplate(CString temp);
	//char* GetTemplate();
	CString GetTemplate();
	
	void SetIcon(CString temp);
	CString GetIcon();

	BOOL IsDefaultVerzTempl();
	BOOL IsDefaultProduTempl();

	void SetDefaultVerzTempl();
	void SetDefaultProduTempl();

	BOOL IsTemplateEmpty(); 

	void SetTitel(CString temp);
	CString GetTitel();
	
	CItem* GetItem();
	void SetItem(CItem*);
    int Get_idd();

	CPage* GetNext();
	CPage* GetPrev();
	void SetNext(CPage*);
	void SetPrev(CPage*);

	enum PageDef
	{
		DPT_START		= 0,
		DPT_LOGINOK     = 1,
		DPT_LOGINERR    = 2,
		DPT_LOGINEING   = 3,
		DPT_AGB		    = 4,
		DPT_BESTELLLISTE= 5,
		DPT_CART		= 6,
		DPT_SEARCH		= 7,
		DPT_MESSAGE		= 8,
		DPT_ALTER_ORDER = 9,  //Alternativer Bestellablauf
		DPT_END         = 10
	} deftype;

	enum PageType
	{
		PT_ROOT  = 0,
		PT_INDEX = 1,
		PT_PRODU = 2,
		PT_BLANK = 4,
		PT_STORE = 5,
		PT_CART = 6,
		PT_SEARCH = 11,
		PT_LOGINEING = 16,
		PT_MESSAGE = 17,
		PT_CUSTOMPAGE = 18,
		PT_INFO = 19, // benutzerdefinierte Informationsseite
		PT_FORM = 28, // benutzerdefiniertes Formular
		PT_DIR = 29,   // Ordner
		PT_ALTER_ORDER = 33, // Alternativer Bestellvorgang
		PT_UNDEF = 9999
	} type;

protected:
	CCatObj::COState m_forcedCOType;

public:
	void setForcedCOType(CCatObj::COState conew);
	CCatObj::COState getForcedCOType();

	void SetType(PageType t);
	PageType GetType();

public:
	void PositionModified();
	CString GetTitleText();
	CString GetTitleTextSub();
	CString GetToolTipString();

	virtual void Serialize( CArchive& ar );

	BOOL OnlineSeite;
};


class CFrame : public CObject {
public:
	CFrame();
protected:
	DECLARE_SERIAL( CFrame )
private:
	CString Description;
	int		m_b_breite;
	int		m_b_hoehe;
	int		m_f_hoehe;
	BOOL	m_scroll;
	BOOL	m_border;
	int		idd;
	BOOL    m_bestell_neu_fenster;  // Für Bestellvorgang in neuem Fenster öffnen ja/nein

public:
	BOOL	m_zusatz;
	BOOL	m_ergaenz1;
	BOOL	m_ergaenz2;
	BOOL	m_detail;
	BOOL	m_itemid;
	BOOL	m_descr;

	BOOL	m_ergaenz3;
	BOOL	m_ergaenz4;


// Navigation Frame
public:
	BOOL m_enablejsnavi;
	BOOL m_jsmenueoben;
	int m_naviframeheight;
	BOOL m_enablepm;
	BOOL m_jsmautoclose;

	CFileObj m_ecke;
	CFileObj m_eckeplus;
	CFileObj m_eckeminus;
	CFileObj m_t;
	CFileObj m_tplus;
	CFileObj m_tminus;
	CFileObj m_vertikal;
	CFileObj m_platzhalter;
	CFileObj m_morestyles;

	CString m_fgcol;
	CString m_bgcol;
	CString m_selfgcol;
	CString m_selbgcol;
	CFileObj m_bgimg;
	CString m_font;
	int m_fontsize;

	void SetDefaults(CString s);
	BOOL IsJSMenueInitialized();

// order-frame
public:
	CFileObj    m_custack;
	CString		m_emailmerchant;
	CFileObj	m_merchack;
	CFileObj    m_template;
	CString		m_emailmerreply;
	CString betreff_haendler;
	CString betreff_kunde;


public:
	enum FrameType
	{
		FT_UNDEF = 0,
		FT_CART = 6,
		FT_ORDER = 7,
		FT_NAVI = 8,
		FT_SEARCH = 11,
		FT_MESSAGE = 17,
		FT_HAENDLER = 27,
	} type;

public:
	void SetTemplate(char *temp);
	void SetTemplate(CString temp);

	void SetTemplCustAck(CString temp);
	void SetTemplMerchAck(CString temp);

	void SetAltCartTempl(CString temp);
	CString GetAltCartTempl();
	
	CString GetTemplCustAck();
	CString GetTemplMerchAck();

	CString GetTemplate();

	void SetDescription(CString Des);
	char* GetDescription();


	BOOL GetKeinWarenkorb();
	BOOL GetPositionenZaehlen();
	BOOL GetLetzteSeiteAnzeigen();
	BOOL GetReloadsperreDeaktiv();

	void SetKeinWarenkorb(BOOL b);
	void SetPositionenZaehlen(BOOL b);
	void SetLetzteSeiteAnzeigen(BOOL b);
	void SetReloadsperreDeaktiv(BOOL b);

	int Get_idd();
	int Get_b_breite();
	int Get_b_hoehe();
	int Get_f_hoehe();
	BOOL Get_scroll();
	BOOL Get_border();
	BOOL Get_Bestell_Neu_Fenster();

	void Set_idd(int i);
	void Set_b_breite(int i);
	void Set_b_hoehe(int i);
	void Set_f_hoehe(int i);
	void Set_scroll(BOOL b);
	void Set_border(BOOL b);
	void Set_Bestell_Neu_Fenster(BOOL b);

	CFrame::FrameType GetType();
	void SetType(CFrame::FrameType t);

public:
	virtual void Serialize( CArchive& ar );

};


class CItemEx;
class CSubCatalog;
class CCatAttribName;
class CIstoolDoc;
class CSubCatalogList;

class CItem  : public CCatObj {
public:
	CItem();
	~CItem();
	//	CItem(CTypedPtrList < CObList, CItem* > *myitems);
	CItem(CArchive &ar);
	CItem(CSubCatalogList *mysubcats);

	static CString Tablename;
	static CString VoucherPrefix;
	BOOL CItem::IsVoucher();


	CString GetDatabyName(CString name);
	void SetDatabyName(CString name, CString val);

	//CFileObj* getPictureObj();
	CFileObj* getDetailPictureObj();
	CFileObj* getFileObjByName(CString name);

	void SetDatabyDBName(CString name, CString val);
	CString GetDataByDBName(CString col);

	static CString GetDBColnameByName(CString name);

	void DeleteLinks(CIstoolDoc *pdoc, CMap<int, int, BOOL, BOOL>* dellist = NULL); 
	void DeleteVariants();

	int temp_sid; // zum Einsortieren von Online-Reihenfolgeänderungen
	static CString def_templ_detail; // Default template

protected:
	DECLARE_SERIAL( CItem )
private:
	CString Price;

	CString stafp1;
	CString stafm1;
	CString stafp2;
	CString stafm2;
	CString stafp3;
	CString stafm3;
    CString stafp4;
	CString stafm4;


	CString DetailText;
	CFileObj Template;
	CFileObj DPicture;
	BOOL DetailAvaliable;
	int	Steuersatz;

	// Zusatz
	CString	listbox1;
	CString	listbox2;
	CString ZText;

	// Ergänzung
	CString ergaenz1;
	CString ergaenz2;

	CString ergaenz3;
	CString ergaenz4;

	// Verknüpfung
	CItem* next ;
	CItem* prev ;
	CSubItem* subitem;

	//SEO-URL
	CString seo_url;

public:

	CString GetSeoUrl();
	void	SetSeoUrl( CString u );

	CItemEx* itemexroot;

	void setPrice(char *pri);
	void setPrice(CString pri);
	char* GetPrice();

	void setStafp1(CString p);
	void setStafp2(CString p);
	void setStafp3(CString p);
	void setStafp4(CString p);

	void setStafm1(CString m);
	void setStafm2(CString m);
	void setStafm3(CString m);
	void setStafm4(CString m);

	CString getStafp1();
	CString getStafp2();
	CString getStafp3();
	CString getStafp4();

	CString getStafm1();
	CString getStafm2();
	CString getStafm3();
	CString getStafm4();

	void setPriceEx(CString pri);
	char* GetPriceEx();

	void setStafp1Ex(CString p);
	void setStafp2Ex(CString p);
	void setStafp3Ex(CString p);
	void setStafp4Ex(CString p);

	void setStafm1Ex(CString m);
	void setStafm2Ex(CString m);
	void setStafm3Ex(CString m);
	void setStafm4Ex(CString m);

	char* getStafp1Ex();
	char* getStafp2Ex();
	char* getStafp3Ex();
	char* getStafp4Ex();

	char* getStafm1Ex();
	char* getStafm2Ex();
	char* getStafm3Ex();
	char* getStafm4Ex();
	char* GetBestellNrEx();
	void SetBestellNrEx(CString b);


	void SetDetailText(CString dt);
	void SetTemplate(CString templ);
	void SetDetailAvaliable(BOOL da);
    void SetDetailPicture(CString Pic);

	CString GetDetailText();
	CString GetTemplate();
	BOOL GetDetailAvaliable();
    CString GetDetailPicture();

	CString GetListbox1();
	CString GetListbox2();
	CString GetZText();

	void SetListbox1(CString lb);
	void SetListbox2(CString lb);
	void SetZText(CString zt);

	void SetSteuersatz(int satz);
	int GetSteuersatz();

	void SetErgaenz1(CString s);
	CString GetErgaenz1();
	void SetErgaenz2(CString s);
	CString GetErgaenz2();


	void SetErgaenz3(CString s);
	CString GetErgaenz3();
	void SetErgaenz4(CString s);
	CString GetErgaenz4();

	
	CItem* GetNext();
	CItem* GetPrev();

	CSubItem* GetSubItem();
	void SetPage(CPage*);
	void SetSubItem(CSubItem*);
	void SetNext(CItem*);
	void SetPrev(CItem*);
	
	void SetNextModi(CItem*);
	void SetPrevModi(CItem*);

	void Clone(CItem* it);

	void unchainFromLinkedList();

	static CCatAttribNameList extra_attrib_name;
	static void AddStandardAttribNames();
	static void AddSubitemStandardAttribNames();
	static int GetAttribDatatype(CString Name);
	static int SetAttribDatatype(CString Name, int dtype);

public:
	void PositionModified();
	virtual void Serialize( CArchive& ar);
};


class CKip  : public CCatObj {
public:
	CKip();
	~CKip();
	//	CItem(CTypedPtrList < CObList, CItem* > *myitems);
	CKip(CArchive &ar);
//	CKip(CSubCatalogList *mysubcats);

	static CString Tablename;
	static CKip* isineditmode; //für nicht modalen Dialog
	static CCatAttribNameList extra_attrib_name;
	static void AddStandardAttribNames();
	CCatAttribList extra_attrib_data;
	CCatAttribData* GetAttribDataByName(CString name);



	CString GetDatabyName(CString name);
	void SetDatabyName(CString name, CString val);


	void SetDatabyDBName(CString name, CString val);
	CString GetDataByDBName(CString col);

	static CString GetDBColnameByName(CString name);

protected:
	DECLARE_SERIAL( CKip )
private:
	CString userid;
	CString hid;
	int useritem;
	CString Price;
	CString stafp1;
	CString stafm1;
	CString stafp2;
	CString stafm2;
	CString stafp3;
	CString stafm3;
    CString stafp4;
	CString stafm4;

	// Verknüpfung
	CKip* next ;
	CKip* prev ;


public:
	void setPrice(char *pri);
	void setPrice(CString pri);
	char* GetPrice();

	void setUserId(CString p);
//	void setHid(CString p);
	void setUserItem(int p);

	void setStafp1(CString p);
	void setStafp2(CString p);
	void setStafp3(CString p);
	void setStafp4(CString p);

	void setStafm1(CString m);
	void setStafm2(CString m);
	void setStafm3(CString m);
	void setStafm4(CString m);


	char* getUserId();
//	CString getHid();
	CString getUserItemStr();
	int getUserItem();

	CString getStafp1();
	CString getStafp2();
	CString getStafp3();
	CString getStafp4();

	CString getStafm1();
	CString getStafm2();
	CString getStafm3();
	CString getStafm4();
	
	CKip* GetNext();
	CKip* GetPrev();


	virtual void Serialize( CArchive& ar);
};

class CAList : public CCatObj {
public:
	CAList();
protected:
	DECLARE_SERIAL( CAList )
private:

public:
	virtual void Serialize( CArchive& ar );
};


class CUserData: public CCatObj {
public:
	CUserData();
	CUserData(CString strUserID, CUserData* pFrom);
	~CUserData();
	static CString Tablename;

protected:
	DECLARE_SERIAL( CUserData )

public:
	static CString FindFirstFreeId();
	static BOOL IsUniqueLogin(CString login);
	static BOOL IsUniqueUserId(CString id);

	BOOL UIsUniqueLogin(CString login, CString &referenz);
	BOOL UIsUniqueUserId(CString id, CString &referenz);

	static CUserData* isineditmode; //für nicht modalen Dialog

	CString passwd;
	CString login;

	CString anmerkung;
	CString anrede;
	CString vorname;
	CString name;
	CString firma;
	CString BLZ;
	CString konto;
	CString zahlung;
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

	CString	generalrabatt;
	//int subcatid;     // entfalllen wg Array zugeordneter Subcatalog

	CString	preisfaktor;

	CString	absumme2;

	//Kundenstatus
	CTime lastorder;
	CTime lastmodi;
	int  noorders;

	enum CustomerType
	{
		CT_NORMAL = 0,  //Stammkunde
		CT_ONLINE = 1,  //Onlinekunde
		CT_ADMIN  = 2,  //Administrator
		CT_PROXY  = 3,  //Vertreter
	} cttype;

	CTime lastmail;

	//int subcatid; 2.20
	CArray <int, int> subcatids;  // zugeordnete Subcataloge

	int GetSubcat();

	CString GetPasswd();
	CString GetLogin();
	CString Getanmerkung();
	CString Getanrede();
	CString Getvorname();
	CString Getname();
	CString Getfirma();
	CString GetBLZ();
	CString Getkonto();
	CString Getzahlung();
	CString Getort();
	CString GetPLZ();
	CString Getstrasse();
	CString Getemail();
	CString Gettel();
	CString Getfax();
	CString Getbrowser();
	CString Getclient();
	CString GetLKZ();		
	CString Getzusatz();
	CString	GetgeneralrabattStr();
	float	Getgeneralrabatt();
	CString	GetpreisfaktorStr();
	float	Getpreisfaktor();

	void SetSubcat(int scat);
	void SetSubcat(CString s);
	void SetSubcat(CArray <int,int> &scatset);

	void SetPasswd(CString p);
	void SetLogin(CString p);
	void Setanmerkung(CString x);
	void Setanrede(CString x);
	void Setvorname(CString x);
	void Setname(CString x);
	void Setfirma(CString x);
	void SetBLZ(CString x);
	void Setkonto(CString x);
	void Setzahlung(CString x);
	void Setort(CString x);
	void SetPLZ(CString x);
	void Setstrasse(CString x);
	void Setemail(CString x);
	void Settel(CString x);
	void Setfax(CString x);
	void Setbrowser(CString x);
	void Setclient(CString x);
	void SetLKZ(CString x);
	void Setzusatz(CString x);
	void Setgeneralrabatt(float x);
	void Setgeneralrabatt(CString s); 
	void Setpreisfaktor(float x);
	void Setpreisfaktor(CString s);
	void CUserData::SetCType(int t);

	static CCatAttribNameList extra_attrib_name;
	static void AddStandardAttribNames();
	
	static void AddStandardAttribNames2();

	BOOL MatchDatabyDBName(CString strSearch, CStringList *pFields, BOOL bCaseSensitive = FALSE, BOOL bTeilwort = TRUE, BOOL bMustStartWith = FALSE);
	CString GetDatabyDBName(CString name);
	CString GetDatabyName(CString name);
	void SetDatabyDBName(CString name, CString val);
	BOOL TestDataByDBName(CString col, CString val);

	__time64_t  GetDataTimeValuebyName(CString name);

	BOOL IsNewerOnline(CUserDataList &l);
	BOOL CreateOnline(CString l);
	static void UpdateUserOnline(CString line, CUserDataList &l);

	virtual void Serialize( CArchive& ar );
	CCatAttribData* GetAttribDataByName(CString name);
};


class CAddressData: public CCatObj {
public:
	CAddressData();
	CAddressData(CString strUserID, CAddressData* pFrom);
	~CAddressData();
	static CString Tablename;

protected:
	DECLARE_SERIAL( CAddressData )

public:
	CString kundennr;
	CString anmerkung;
	CString anrede;
	CString vorname;
	CString name;
	CString firma;
	CString ort;
	CString PLZ;
	CString strasse;
	CString email;
	CString tel;
	CString fax;
	CString LKZ;		
	CString zusatz;		

	//Adressstatus
	enum AddressType
	{
		AT_SHIPPING = 0,  //Lieferadresse
		AT_INVOICE = 1    //Rechnungsadresse
	} adrtype;

	CString Getkundennr();
	int GetAdrType();
	CString Getanmerkung();
	CString Getanrede();
	CString Getvorname();
	CString Getname();
	CString Getfirma();
	CString Getort();
	CString GetPLZ();
	CString Getstrasse();
	CString Getemail();
	CString Gettel();
	CString Getfax();
	CString GetLKZ();		
	CString Getzusatz();

	void Setkundennr(CString x);
	void SetAdrType(int t);
	void Setanmerkung(CString x);
	void Setanrede(CString x);
	void Setvorname(CString x);
	void Setname(CString x);
	void Setfirma(CString x);
	void Setort(CString x);
	void SetPLZ(CString x);
	void Setstrasse(CString x);
	void Setemail(CString x);
	void Settel(CString x);
	void Setfax(CString x);
	void SetLKZ(CString x);
	void Setzusatz(CString x);

	static CCatAttribNameList extra_attrib_name;
	static void AddStandardAttribNames();
	
	CString GetDatabyName(CString name);
	CString GetDatabyDBName(CString name);
	void SetDatabyDBName(CString name, CString val);
	BOOL TestDataByDBName(CString col, CString val);

	virtual void Serialize( CArchive& ar );
	CCatAttribData* GetAttribDataByName(CString name);
};




class CHaendlerAufschlag: public CObject {
public:
	CHaendlerAufschlag();
	~CHaendlerAufschlag();
private:
	CTime Modified;
protected:
	DECLARE_SERIAL( CHaendlerAufschlag )

public:
	int  AufschlagId;
	CString HaendlerId; // nur Temporär
	BOOL isModified(CTime time);
	void setModified();
	void SetAufschlagId(int i);
	virtual void Serialize( CArchive& ar );
};


class CHaendlerData: public CObject {
public:
	CHaendlerData();
	CHaendlerData(CArchive &ar);
	~CHaendlerData();
	static CString Tablename;

	CTime Modified;
protected:
	DECLARE_SERIAL( CHaendlerData )

public:
	BOOL notstored;
	CHaendlerAufschlagList haendleraufschlag;
	
protected:
	CString  hid;
	CFileObj hlogo; 
	CFileObj hkunde_ack; 
	CFileObj hhaendler_ack; 
	CFileObj himpdatei;
	CString  himpressum;
	CString  hname;
	CString  hzusatz;

	CString hemail;
	CString hemailreply;
	CString hcsubj;
	CString hmsubj;
	CString hurl_hp;

	CString standard;

public:
	//int subcatid; 2.10
	CArray <int, int> subcatids;  // zugeordnete Subcataloge
	CString DefaultUser; // dieser Benutzer ist Schablone beim Anlegen eines neuen Benutzer

	int m_rabatt_immer_anz;
	int m_rabatt_imWK_anz; //alt
	float m_RabattSatz;
	CString m_RabattText;
	COleCurrency m_RabattAb;

	int m_versandk_immer_anz;
	int m_versandk_imWK_anz; //alt
	COleCurrency m_VersandKBetrag;
	CString m_VersandKText;
	COleCurrency m_VersandKBis;

	int m_minderk_immer_anz;
	COleCurrency m_MinderKBetrag;
	CString m_MinderKText;
	COleCurrency m_MinderKBis;

	int	m_zahlungsk_immer_anz;
	CFileObj m_bestelldaten_vorl;

	int m_ust_immer_anz;
	int m_ust_netto_preise;

	// neu für 2.0.2
	CFileObj hhaendler_ack2; 
	CString hemail2;
	CString hformemail;

	BOOL isModified(CTime time);
	
	void SetSubcat(CArray <int,int> &scatset);

	void Sethid(CString s);
	void Sethlogo(CString s); 
	void Sethkunde_ack(CString s); 
	void Sethhaendler_ack(CString s);
	void Sethname(CString s);
	void Sethzusatz(CString s);
	void Sethimpressum(CString s);
	void Sethimpdatei(CString s);

	void Sethemail(CString s);
	void Sethemailreply(CString s);
	void Sethcsubj(CString s);
	void Sethmsubj(CString s);
	void Sethurl_hp(CString s);
	void Setstandard(CString s);
	
	void Setminderk_immer_anz(int s) ;
	void Setminderk_immer_anz(CString s) ;
	void SetMinderKBetrag(COleCurrency s) ;
	void SetMinderKBetrag(CString s) ;
	void SetMinderKBis(COleCurrency s) ;
	void SetMinderKBis(CString s) ;
	void SetMinderKText(CString s) ;
	void Setrabatt_immer_anz(int  s) ;
	void Setrabatt_immer_anz(CString s) ;
	void SetRabattAb(COleCurrency s) ;
	void SetRabattAb(CString s) ;
	void SetRabattSatz(float s) ;
	void SetRabattSatz(CString s) ;
	void Setversandk_immer_anz(int  s) ;
	void Setversandk_immer_anz(CString  s) ;
	void SetVersandKBetrag(COleCurrency s) ;
	void SetVersandKBetrag(CString s) ;
	void SetVersandKBis(COleCurrency s) ;
	void SetVersandKBis(CString s) ;
	void SetVersandKText(CString s) ;
	void Setzahlungsk_immer_anz(BOOL s);
	void Setzahlungsk_immer_anz(CString s);
	void SetRabattText(CString s) ;
	void Setbestelldaten_vorl(CString s) ;
	void Setust_immer_anz(BOOL s) ;
	void Setust_immer_anz(CString s) ;
	void Setust_netto_preise(BOOL s) ;
	void Setust_netto_preise(CString s) ;
	void SetDefaultUser(CString s) ;

	void Sethemail2(CString s);
	void Sethhaendler_ack2(CString s);
	void Sethformemail(CString s);

	BOOL Setzahlarten(CString s); // s = "4:2:3"

	//
	CString Gethid();
	CString Gethlogo(); 
	CString Gethkunde_ack(); 
	CString Gethhaendler_ack();
	CString Gethname();
	CString Gethzusatz();
	CString Gethimpressum();
	CString Gethimpdatei();

	CString Gethemail();
	CString Gethemailreply();
	CString Gethcsubj();
	CString Gethmsubj();
	CString Gethurl_hp();
	BOOL Getstandard();
	
	int Getminderk_immer_anz() ;
	COleCurrency GetMinderKBetrag() ;
	COleCurrency GetMinderKBis() ;
	CString GetMinderKText() ;
	int Getrabatt_immer_anz() ;
	COleCurrency GetRabattAb() ;
	float GetRabattSatz() ;
	int Getversandk_immer_anz() ;
	COleCurrency GetVersandKBetrag() ;
	COleCurrency GetVersandKBis() ;
	CString GetVersandKText() ;
	BOOL Getzahlungsk_immer_anz();
	CString GetRabattText() ;
	CString Getbestelldaten_vorl() ;
	BOOL Getust_immer_anz() ;
	BOOL Getust_netto_preise() ;
	CString GetDefaultUser() ;

	CString Gethemail2();
	CString Gethhaendler_ack2();
	CString Gethformemail();

	void SetDatabyDBName(CString name, CString val);
	BOOL TestDataByDBName(CString col, CString val);
	CString GetDatabyName(CString name);
	void SetDatabyName(CString name, CString val);
	CString GetDataByDBName(CString col);
	static CString GetDBColnameByName(CString name);

	//zusätzliche Attribute
	CCatAttribList extra_attrib_data;
	static CCatAttribNameList extra_attrib_name;
	static void AddStandardAttribNames();
	static void AddStandardAttribNames2(); // Für Pseudofeld
	static int GetAttribDatatype(CString Name);
	static int SetAttribDatatype(CString Name, int dtype);

	virtual void Serialize( CArchive& ar );
};

class CPageEx {
public:
	//zusätzliche Attribute
	CCatAttribList extra_attrib_data;

	CString GetDatabyName(CString name);
	void SetDatabyDBName(CString name, CString val);
	CPageEx(CPageEx** p_subpages);
	void Delete(CPageEx** p_subpages, CString pgid);
	void CPageEx::Serialize( CArchive& ar );

	static CString Tablename;
	
	int subcatid;
	CTime Modified;
	BOOL page_modified; // modified or cloned
private:
	BOOL hidden;   // hidden or visible
public:
	void SethiddenInstall(BOOL h);
	BOOL Gethidden();

	CFileObj Template;

	CFileObj Template2; //2.10
	CFileObj Template3; //>2.80.05
	CString Title; //2.10
	CString Description; //2.10

	void setTemplate(CString temp);
	void setTemplate2(CString temp);
	void setTemplate3(CString temp); // 3 überschriebene Vorlage (zb ASN-Vorlage bei Suche)
	void setTitle(CString temp);
	void setDescription(CString temp);

	CString GetTemplate();
	CString GetTemplate2();
	CString GetTemplate3();

	void Sethidden(BOOL h, CString pgid);
	void Setmodified(BOOL m);
	void SetModified();
	
	CPageEx *next;
	CPageEx *prev;
};


class CItemEx {
public:
	// Standardkonstruktor
	CItemEx();
	~CItemEx();

	void SetDatabyDBName(CString col, CString val);

	CItemEx(CItemEx** p_itemex);
	void Delete(CItemEx** p_itemex, CString itid, CString pgid);
	void Serialize( CArchive& ar );

	static CString Tablename;

	int  subcatid;
	BOOL modified; // modified or cloned
	BOOL hidden;   // hidden or visible

	CTime Modified;

	CString BestellNr;
	CString Price;
	CString stafp1;
	CString stafm1;
	CString stafp2;
	CString stafm2;
	CString stafp3;
	CString stafm3;
	CString stafp4;
	CString stafm4;

	void Sethidden(BOOL h, CString itemid, CString pgid);
	void Setmodified(BOOL m);

	CItemEx *next;
	CItemEx *prev;

	//zusätzliche Attribute
	CCatAttribList extra_attrib_data;

	static CCatAttribNameList extra_attrib_name;
};

class CLieferzone : public CCatObj {
protected:
	DECLARE_SERIAL(CLieferzone)

public:
	~CLieferzone();
	CLieferzone();

	int ZonenId;

	CArray<int, int> m_klassen;
	CArray<int, int> m_zuschlaege;

	int AddKlasse(int iKlasse, int iZuschlag);
	int FindKlasse(int iKlasse);
	
	CString bezeichnung;
	CString anzeige;
	COleCurrency zuschlag;    //Lieferkostenzuschlag
	COleCurrency zkzuschlag;  //Zahlungsartzuschalg
	
	int enable_free_shipping; // für bestimmte Artikel erlauben
	int disable_free_shipping; // generell versandkostenfrei ab verbieten

	static int count; // zum Erzeugen einer Id bei Upgrade

	virtual void Serialize( CArchive& ar );
};

class CAufschlag : public CCatObj {
protected:
	DECLARE_SERIAL(CAufschlag)

public:
	~CAufschlag();
	CAufschlag();

	CString GetprozentualekostenStr();
	CString GetpreisStr();
	CString GetpreisbisStr();

	void SetAufschlagId(int s);
	void Setbestform(CString s);
	void Setbezeichnung(CString s);
	void Setmailvorlage(CString s);
	void Setpreis(COleCurrency s);
	void Setpreisbis(COleCurrency s);
	void Setprozentualekosten(double s) ;
	void Setzscode(int s) ;
	void Setzakommentar(CString s) ;
	
	CString bezeichnung;
	COleCurrency preis;
	double prozentualekosten;
	CString zakommentar;
	CFileObj bestform;
	CFileObj mailvorlage;
	int AufschlagId;
	int zscode;
	COleCurrency preisbis;
	CArray < int,int> lieferzonen;
	int language;  // -1 universal, 0 deutsch, 1 english ...
	
	CArray <CString> zahlungsparameter; //0-9

	virtual void Serialize( CArchive& ar );

	static int count; // zum Erzeugen einer Id bei Upgrade
};


class CUniqueFile : public CObject {
protected:
	DECLARE_SERIAL(CUniqueFile)

public:
	~CUniqueFile();
	CUniqueFile();

	BOOL isContentModified(CShop *pshop); // überprüft ob Inhalt der Datei verändert ist

	CString md5;
	CString pathname;
	BOOL transfer_file;
	CFileObj* pcfile;
	unsigned int nRefs; // Enthält Anzahl der CFileObjs, die zur Datei gehören

	virtual void Serialize( CArchive& ar );
};


#endif
