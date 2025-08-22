// CatObj.cpp : implementation file
//

#include "stdafx.h"
#include "istool.h"
#include "Shop.h"
#include "Util.h"
#include "MainFrm.h" 
#include "IstoolDoc.h"
#include "FlatHeaderCtrl.h"
#include "CatObj.h"
#include <afxtempl.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CFileObj

//#include "..\..\..\md5\code\MD5Checksum.h"
#include "md5checksum.h"

IMPLEMENT_SERIAL( CFileObj, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CFileObj::CFileObj() {
	cgi = FALSE;
	catfile = TRUE;
	enabled = TRUE;
	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	Modified = FALSE;

	autogen = FALSE;
	autogenimg = FALSE;
	autogenimg_srcfile = "";
	autogenimg_srcmd5 = "";
}

CFileObj::~CFileObj() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
#ifdef _DEBUG
//	CString x,y;
//	x.Format("delete FileObj: %d",GetCount());
//	y.Format("%d",(int) root);
//	AfxMessageBox(x + "   " + y);
#endif
}

CFileObj* CFileObj::root = NULL; //root



//Dateierweiterung extrahieren
CString CFileObj::GetExtension() {
	 int pointpos = filename.ReverseFind('.');
	 return (filename.Right(filename.GetLength() - pointpos -1));
}


void CFileObj::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
			ar << filename;
			ar << cgi;
			ar << enabled;
			ar << catfile;
			ar << Modified;
			ar << MD5Checksum;
	}
	else
	{
		int nVersion = ar.GetObjectSchema();
		if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;
		//--2.06
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 123) {
			ar >> filename;
			ar >> cgi;
			ar >> enabled;
			ar >> catfile;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 131) {
			ar >> Modified;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			ar >> MD5Checksum;
		}
	}
}


int CFileObj::GetCount()
{
	CFileObj* pf;
	pf = root;
	int i = 0;
	while (pf) {
		++i;
		pf = pf->next;
	}
	return i;
}


void CFileObj::RemoveCatFiles()
{
	CFileObj* pf, *opf;
	pf = root;
	int i = 0;
	while (pf) {
		++i;
		opf =pf;
		pf = pf->next;
		if (opf->catfile) { //löschen
			delete opf;
		}
	}
#ifdef _DEBUG
//	CString x,y;
//	x.Format("%d",i);
//	y.Format("%d",(int) root);
//	AfxMessageBox(x + "   " + y);
#endif
}


void CFileObj::SetFilename(CString f) {
	if (f != filename) {
		filename = f;
		Modified = TRUE;
	}
};

void CFileObj::setAutoGenImg(BOOL bAutoScaled) {
	if (bAutoScaled != autogenimg) {
		autogenimg = bAutoScaled;
		if (!autogenimg) {
			autogenimg_srcfile = "";
			setAutoGenImgSrcStatus(NULL);
		}
		Modified = TRUE;
	}
}

BOOL CFileObj::getAutoGenImg() {
	return autogenimg;
}

void CFileObj::setAutoGenImgSrcFile(CString filename) {
	if (autogenimg_srcfile != filename) {
		autogenimg_srcfile = filename;
		setAutoGenImgSrcStatus(NULL);
		Modified = TRUE;
	}
}

CString CFileObj::getAutoGenImgSrcFile() {
	return autogenimg_srcfile;
}

void CFileObj::setAutoGenImgSrcMD5(CString md5) {
	if (autogenimg_srcmd5 != md5) {
		autogenimg_srcmd5 = md5;
		Modified = TRUE;
	}
	return;
}

CString CFileObj::getAutoGenImgSrcMD5() {
	return autogenimg_srcmd5;
}

// für alten Aufruf ins HTMLMAKRO
void CFileObj::SetFilenameNoChange(CString f) {
	filename = f;
	Modified = FALSE;
};


CString  CFileObj::GetFilename() {
	 return filename;
};

// Statusinformationen werden zunächst in autogenimg_srcmd5 gespeichert!
// Format: modifytime;filesize
void CFileObj::setAutoGenImgSrcStatus(CFileStatus* pStatus/* = NULL*/) {
	CString strNew = "";

	if (pStatus) {
		strNew.Format("%I64d;%I64d", pStatus->m_mtime.GetTime(), pStatus->m_size);
	}

	if (strNew != this->autogenimg_srcmd5) {
		this->autogenimg_srcmd5 = strNew;
		this->Modified = TRUE;
	}
	
}

BOOL CFileObj::getAutoGenImgSrcStatus(CFileStatus* pStatusOut) {

	VERIFY(pStatusOut);
	pStatusOut->m_mtime = 0;
	pStatusOut->m_size = 0;

	if (this->autogenimg_srcmd5 != "") {
		CStringArray arr;
		int nItems = CUtil::split(";", this->autogenimg_srcmd5, &arr);
		if (nItems == 2) {
			CString strMTime = arr[0];
			CString strSize = arr[1];
			pStatusOut->m_mtime = CTime(_atoi64(strMTime));
			pStatusOut->m_size = (ULONGLONG)_atoi64(strSize);
			
			return TRUE;
		} else {
//			ASSERT(0);
		}
	}

	return FALSE;
}

/////////////////////////////////////////////////////////////////////////////
// CDelItem
// nimmt gelöschte Items für Replizierung auf
//------------------------------------------------------------------------------------
IMPLEMENT_SERIAL(CDelItem, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CDelItem::CDelItem() {
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}


CDelItem::CDelItem(CString pid, CString iid) {
	// Nur hinzufügen wenn eine gültige Seitennummer eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!pid.GetLength()) return;
	// Nur hinzufügen wenn eine gültige Artikelnummer eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!iid.GetLength()) return;
	// am Anfang einketten
	PageId = pid;
	ItemId = iid;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelItem::~CDelItem() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelItem::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << PageId;
			ar << ItemId;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> PageId;
		ar >> ItemId;
		ar >> local;
		ar >> remote;
	}
}

	
CDelItem* CDelItem::root = NULL; //root
CDelItemList CDelItem::mydellist; //static



/////////////////////////////////////////////////////////////////////////////
// CDelKip
// nimmt gelöschte Kips für Replizierung auf
//------------------------------------------------------------------------------------
IMPLEMENT_SERIAL(CDelKip, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CDelKip::CDelKip() {
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}


CDelKip::CDelKip(CString userid, CString iid) {
	// Nur hinzufügen wenn eine gültige Kundennr eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!userid.GetLength()) return;
	// Nur hinzufügen wenn eine gültige Artikelnummer eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!iid.GetLength()) return;
	// am Anfang einketten
	UserId =userid;
	ItemId = iid;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelKip::~CDelKip() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelKip::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << UserId;
			ar << ItemId;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> UserId;
		ar >> ItemId;
		ar >> local;
		ar >> remote;
	}
}

	
CDelKip* CDelKip::root = NULL; //root
CDelKipList CDelKip::mydellist; //static


/////////////////////////////////////////////////////////////////////////////
// CDelItemEx
// nimmt gelöschte ItemExs für Replizierung auf
//------------------------------------------------------------------------------------
IMPLEMENT_SERIAL(CDelItemEx, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CDelItemEx::CDelItemEx() {
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}

CDelItemEx::CDelItemEx(CString iid, CString pid, int scid) {
	// Nur hinzufügen wenn eine gültige Seitennummer eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!pid.GetLength()) return;
	// Nur hinzufügen wenn eine gültige Artikelnummer eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!iid.GetLength()) return;
	// am Anfang einketten
	PageId = pid;
	ItemId = iid;
	subcatid = scid;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelItemEx::~CDelItemEx() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelItemEx::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << PageId;
			ar << ItemId;
			ar << subcatid;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> PageId;
		ar >> ItemId;
		ar >> subcatid;
		ar >> local;
		ar >> remote;
	}
}
	
CDelItemEx* CDelItemEx::root = NULL; //root
CDelItemExList CDelItemEx::mydellist; //static


/////////////////////////////////////////////////////////////////////////////
// CDelAList
// nimmt gelöschte Listen für Replizierung auf
//------------------------------------------------------------------------------------
IMPLEMENT_SERIAL(CDelAList, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CDelAList::CDelAList() {
}

CDelAList::CDelAList(CString liid) {
	// Nur hinzufügen wenn eine gültige Liste eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!liid.GetLength()) return;
	m_liid = liid;
	local = 1;
	remote = 1;
}

CDelAList::~CDelAList() {
}

void CDelAList::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << m_liid;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> m_liid;
		ar >> local;
		ar >> remote;
	}
}


/////////////////////////////////////////////////////////////////////////////
// CDelSItem
// nimmt gelöschte SubItems für Replizierung auf
//------------------------------------------------------------------------------------

IMPLEMENT_SERIAL(CDelSItem, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CDelSItem::CDelSItem() {
	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}

CDelSItem::CDelSItem(CString siid) {
	// Nur hinzufügen wenn eine gültige Artikelnummer eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!siid.GetLength()) return;
	// am Anfang einketten
	SItemId = siid;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelSItem::~CDelSItem() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelSItem::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << SItemId;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> SItemId;
		ar >> local;
		ar >> remote;
	}
}

CDelSItem* CDelSItem::root = NULL; //root
CDelSItemList CDelSItem::mydellist; //static

/////////////////////////////////////////////////////////////////////////////
// CDelSItemEx
// nimmt gelöschte SubItemEx für Replizierung auf
//------------------------------------------------------------------------------------

IMPLEMENT_SERIAL(CDelSItemEx, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CDelSItemEx::CDelSItemEx() {
	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}

CDelSItemEx::CDelSItemEx(CString siid) {
	// Nur hinzufügen wenn eine gültige Artikelnummer eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!siid.GetLength()) return;
	// am Anfang einketten
	SItemId = siid;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelSItemEx::~CDelSItemEx() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelSItemEx::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << SItemId;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> SItemId;
		ar >> local;
		ar >> remote;
	}
}

CDelSItemEx* CDelSItemEx::root = NULL; //root
CDelSItemExList CDelSItemEx::mydellist; //static

/////////////////////////////////////////////////////////////////////////////
// CDelPage
// nimmt gelöschte Pages für Replizierung auf
//------------------------------------------------------------------------------------

IMPLEMENT_SERIAL(CDelPage, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CDelPage::CDelPage() {
	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}

CDelPage::CDelPage(CString pid) {
	// Nur hinzufügen wenn eine gültige Seitennummer eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!pid.GetLength()) return;
	// am Anfang einketten
	PageId = pid;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelPage::~CDelPage() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelPage::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << PageId;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> PageId;
		ar >> local;
		ar >> remote;
	}
}

CDelPage* CDelPage::root = NULL; //root
CDelPageList CDelPage::mydellist; //static


/////////////////////////////////////////////////////////////////////////////
// CDelPageEX
// nimmt gelöschte PageEx für Replizierung auf
//------------------------------------------------------------------------------------

IMPLEMENT_SERIAL(CDelPageEx, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CDelPageEx::CDelPageEx() {
	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}

CDelPageEx::CDelPageEx(CString pid, int scid) {
	// Nur hinzufügen wenn eine gültige Seitennummer eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!pid.GetLength()) return;
	// am Anfang einketten
	PageId = pid;
	subcatid = scid;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelPageEx::~CDelPageEx() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelPageEx::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << PageId;
			ar << subcatid;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> PageId;
		ar >> subcatid;
		ar >> local;
		ar >> remote;
	}
}

CDelPageEx* CDelPageEx::root = NULL; //root
CDelPageExList CDelPageEx::mydellist; //static


/////////////////////////////////////////////////////////////////////////////
// CDelUser
// nimmt gelöschte User für Replizierung auf
//------------------------------------------------------------------------------------

IMPLEMENT_SERIAL(CDelUser, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CDelUser::CDelUser() {
	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}

CDelUser::CDelUser(CString pid) {
	// Nur hinzufügen wenn eine gültige Kundennr eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!pid.GetLength()) return;
	// am Anfang einketten
	UserId = pid;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelUser::~CDelUser() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelUser::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << UserId;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> UserId;
		ar >> local;
		ar >> remote;
	}
}

CDelUser* CDelUser::root = NULL; //root
CDelUserList CDelUser::mydellist; //static


/////////////////////////////////////////////////////////////////////////////
// CDelAddress
// nimmt gelöschte Address für Replizierung auf
//------------------------------------------------------------------------------------

IMPLEMENT_SERIAL(CDelAddress, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CDelAddress::CDelAddress() {
	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}

CDelAddress::CDelAddress(CString pid) {
	// Nur hinzufügen wenn eine gültige Kundennr eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!pid.GetLength()) return;
	// am Anfang einketten
	AddressId = pid;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelAddress::~CDelAddress() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelAddress::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << AddressId;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> AddressId;
		ar >> local;
		ar >> remote;
	}
}

CDelAddress* CDelAddress::root = NULL; //root
CDelAddressList CDelAddress::mydellist; //static


/////////////////////////////////////////////////////////////////////////////
// CDelHaendlerAufschlag
// nimmt gelöschte HaendlerAufschlag für Replizierung auf
//------------------------------------------------------------------------------------

IMPLEMENT_SERIAL(CDelHaendlerAufschlag, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CDelHaendlerAufschlag::CDelHaendlerAufschlag() {
	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}

CDelHaendlerAufschlag::CDelHaendlerAufschlag(int pid, CString hid) {
	// am Anfang einketten
	AufschlagId.Format("%d",pid);
	HaendlerId = hid;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelHaendlerAufschlag::~CDelHaendlerAufschlag() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelHaendlerAufschlag::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << HaendlerId;
			ar << AufschlagId;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> HaendlerId;
		ar >> AufschlagId;
		ar >> local;
		ar >> remote;
	}
}

CDelHaendlerAufschlag* CDelHaendlerAufschlag::root = NULL; //root
CDelHaendlerAufschlagList CDelHaendlerAufschlag::mydellist; //static






/////////////////////////////////////////////////////////////////////////////
// CDelHaendler
// nimmt gelöschte Haendler für Replizierung auf
//------------------------------------------------------------------------------------

IMPLEMENT_SERIAL(CDelHaendler, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CDelHaendler::CDelHaendler() {
	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}

CDelHaendler::CDelHaendler(CString pid) {
	// am Anfang einketten
	HaendlerId = pid;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelHaendler::~CDelHaendler() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelHaendler::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << HaendlerId;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> HaendlerId;
		ar >> local;
		ar >> remote;
	}
}

CDelHaendler* CDelHaendler::root = NULL; //root
CDelHaendlerList CDelHaendler::mydellist; //static

/////////////////////////////////////////////////////////////////////////////
// CDelAufschlag
// nimmt gelöschte Aufschlag für Replizierung auf
//------------------------------------------------------------------------------------

IMPLEMENT_SERIAL(CDelAufschlag, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CDelAufschlag::CDelAufschlag() {
	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}

CDelAufschlag::CDelAufschlag(int pid) {
	// am Anfang einketten
	AufschlagId.Format("%d",pid);
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelAufschlag::~CDelAufschlag() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelAufschlag::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << AufschlagId;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> AufschlagId;
		ar >> local;
		ar >> remote;
	}
}

CDelAufschlag* CDelAufschlag::root = NULL; //root
CDelAufschlagList CDelAufschlag::mydellist; //static


/////////////////////////////////////////////////////////////////////////////
// CDelOrderItem
// nimmt gelöschte Bestellungen für Replizierung auf
//------------------------------------------------------------------------------------

IMPLEMENT_SERIAL(CDelOrderItem, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CDelOrderItem::CDelOrderItem() {
	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}

CDelOrderItem::CDelOrderItem(CString ses, CTime t, int iOrdernr) {
	// am Anfang einketten
	SessionId = ses;
	otime = t;
	ordernr = iOrdernr;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelOrderItem::~CDelOrderItem() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelOrderItem::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << SessionId;
			ar << otime;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> SessionId;
		ar >> otime;
		ar >> local;
		ar >> remote;
	}
}

CDelOrderItem* CDelOrderItem::root = NULL; //root
CDelOrderItemList CDelOrderItem::mydellist; //static

/////////////////////////////////////////////////////////////////////////////
// CDelFormObj
// nimmt gelöschte CFormObj für Replizierung auf
//------------------------------------------------------------------------------------

IMPLEMENT_SERIAL(CDelFormObj, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CDelFormObj::CDelFormObj() {
	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}

CDelFormObj::CDelFormObj(CString pid) {
	// Nur hinzufügen wenn eine gültige Seitennummer eingetragen ist.
	// Andernfalls kann auch nichts gelöscht werden.
	if (!pid.GetLength()) return;
	// am Anfang einketten
	FormObjId = pid;
	local = 1;
	remote = 1;
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
	mydellist.AddTail(this);
}

CDelFormObj::~CDelFormObj() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelFormObj::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << FormObjId;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> FormObjId;
		ar >> local;
		ar >> remote;
	}
}

CDelFormObj* CDelFormObj::root = NULL; //root
CDelFormObjList CDelFormObj::mydellist; //static

/////////////////////////////////////////////////////////////////////////////
// CExtFileObj
// zusätzliche Dateien

IMPLEMENT_SERIAL( CExtFileObj, CObject, VERSIONABLE_SCHEMA | SCHEMA)
  
CString CExtFileObj::Tablename = "EXTFILES";

CExtFileObj::CExtFileObj(){
	file.catfile = FALSE;  //statische Projektdatei
}


CString CExtFileObj::GetFile() {
	return	file.GetFilename();
}

void CExtFileObj::SetFile(CString f) {
	file.SetFilename(f);
}

bool CExtFileObj::FindFile(CString filename) {
	POSITION pos = pISTOOLDOC->myextfiles.GetHeadPosition();
	while (pos) {
		CExtFileObj* ef = pISTOOLDOC->myextfiles.GetAt(pos);
		if (ef->GetFile() == filename) {
			return TRUE;
		}
		pISTOOLDOC->myextfiles.GetNext(pos);
	}
	return FALSE;
}

int CExtFileObj::RemoveExtFile(CString filename) {
	int removedObjs = 0;
	if (filename.IsEmpty()) return FALSE;

	// Dateinamen des entsprechenden CExtFileObj auf "" setzen
	POSITION pos = pISTOOLDOC->myextfiles.GetHeadPosition();
	while (pos) {
		CExtFileObj* ef = pISTOOLDOC->myextfiles.GetAt(pos);
		if (ef->GetFile() == filename) {
			ef->SetFile("");
			removedObjs++;
			// Weiterlaufen lassen, falls ext. Datei mehrmals eingetragen wurde...
		}
		pISTOOLDOC->myextfiles.GetNext(pos);
	}

	return removedObjs;
}

void CExtFileObj::Serialize( CArchive& ar )
{
	CString temp;
	if( ar.IsStoring( ) )
	{
		ar << file.GetFilename();
		ar << file.Modified;
	}
	else
	{
		int nVersion = ar.GetObjectSchema();
		if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;
		ar >> temp;
		file.SetFilename(temp);
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			ar >> file.Modified;
		}
	}
}

  


/////////////////////////////////////////////////////////////////////////////
// CCatObj

#include "CatAttrib.h"

IMPLEMENT_SERIAL( CCatObj, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CCatObj::CCatObj(){
	 Link=false;
	 otype = CO_NORMAL;
	 parent = NULL;
	 Modified = CUtil::GetModiTime();
	 PageRef = "-1";
	 linkobj = NULL;
	 notstored = FALSE;
	 Created = Modified;
}

// verhindert bei eigen abgeleiteten Klassen, das Anlegen von SQL DELETE Statements
BOOL CCatObj::create_no_delobj = FALSE;

CCatObj::~CCatObj() {
	while (extra_attrib_data.GetCount()) delete extra_attrib_data.RemoveHead();
}

void CCatObj::Serialize( CArchive& ar )
{
	CString temp;
	if( ar.IsStoring( ) )
	{
		ar << Description;
		ar << IdNr;
		ar << PageRef;

		if ((int)Link) { // Verknüpfung! Datei-Angaben nicht speichern
			CString Filename = "";
			ar << Filename;
			ar << 0;
			ar << FALSE;
			ar << Filename;
			ar << Filename;
		}
		else {
			ar << Picture.GetFilename();
			ar << Picture.Modified;
			ar << Picture.getAutoGenImg();
			ar << Picture.getAutoGenImgSrcFile();
			ar << Picture.getAutoGenImgSrcMD5();
		}

		ar << (int)  Link;
		ar << Modified;

		ar << Created;
	}
	else
	{
		int nVersion = ar.GetObjectSchema();
		if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;
		ar >> Description;
		ar >> IdNr;
		ar >> PageRef;
		ar >> temp;
		Picture.SetFilename(temp);
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			ar >> Picture.Modified;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 159) {
			BOOL tmp = FALSE;
			ar >> tmp;
			Picture.setAutoGenImg(tmp);
			CString tmpstr = "";
			ar >> tmpstr;
			Picture.setAutoGenImgSrcFile(tmpstr);
			ar >> tmpstr;
			Picture.setAutoGenImgSrcMD5(tmpstr);
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 14) {
			int i;
			ar >> i;
		    Link = (i != 0);
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 100) {
			ar >> Modified;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 160) {
			ar >> Created;
		} else {
			// Aktuelle Zeit setzen
			Created = CUtil::GetModiTime();
			Modified = Created; // Ansonsten wäre die die letzte Änderung vor der Erstellung gewesen...
		}
	}
}

BOOL CCatObj::isFixed() {
	CCatObj *co = this;

	do  {
		if (co->otype == CO_FIXED) return true;
	}
	while (co = co->parent);  
	return false;
}

void CCatObj::markDeletable() {
	CCatObj *co = this;
	do  {
		if (co->otype == CCatObj::CO_FIXEDPAGE_NORMALITEMS) return;
		if (co->otype == CO_FIXED) return;
	}
	while (co = co->parent);
	this->otype = CO_TOBEDELETED;
}

void CCatObj::setIdNr(int Nr) {
		CString inr;
		inr.Format("%d",Nr);
		setIdNr(inr);
}

void CCatObj::setIdNr(char * Nr) {
	CString inr;
	CString vnr;
	if (this->IsKindOf( RUNTIME_CLASS(CPage) ) ){
		inr.Format("%d",atoi(Nr));
		if (IdNr != inr) {
			Modified = CUtil::GetModiTime();
			IdNr = inr;
		}
	} else if (this->IsKindOf( RUNTIME_CLASS(CItem) ) ){
		if (IdNr != Nr) {
			Modified = CUtil::GetModiTime();
			vnr = CUtil::MakeValidItemId(Nr);
			if (!IdNr.IsEmpty())
				CIstoolDoc::itemmap.Remove(IdNr,this); //Änderung der ID
			IdNr  = vnr;
			CIstoolDoc::itemmap.Insert(IdNr,this);
		}
	} else {
		if (IdNr != Nr) {
			Modified = CUtil::GetModiTime();
			IdNr  = Nr;
		}
	}
}

void CCatObj::setPageRef(char * Ref) {
	CString inr;
	inr.Format("%d",atoi(Ref));
	if 	(PageRef != inr) {
		Modified = CUtil::GetModiTime();
		inr.Format("%d",atoi(Ref));
		PageRef = inr;
	}

}
void CCatObj::setDescription(char * Des) {
	if (Description != Des) {
		Modified = CUtil::GetModiTime();
		Description = Des;
	}
}

void CCatObj::setPicture(char *Pic) {
	if (Picture.GetFilename() != Pic) {
		 Modified = CUtil::GetModiTime();
  		 Picture.SetFilename(Pic);
	}
}

void CCatObj::setIdNr(CString  Nr) {
	CString inr;
	if (this->IsKindOf( RUNTIME_CLASS(CPage) ) ){
		inr.Format("%d",atoi(Nr));
		if (IdNr != inr) {
			Modified = CUtil::GetModiTime();
			IdNr = inr;
		}
	} else if (this->IsKindOf( RUNTIME_CLASS(CItem) ) ){
		if (IdNr != Nr) {
			Modified = CUtil::GetModiTime();
			if (!IdNr.IsEmpty())
				CIstoolDoc::itemmap.Remove(IdNr,this); //Änderung der ID
			Nr = CUtil::MakeValidItemId(Nr);
			IdNr  = Nr;
			CIstoolDoc::itemmap.Insert(IdNr,this);
		}
	} else {
		if (IdNr != Nr) {
			Modified = CUtil::GetModiTime();
			IdNr  = Nr;
		}
	}
}

void CCatObj::setHaendlerId(CString Ref) {
	setPageRef(Ref);
}

void CCatObj::setPageRef(CString Ref) {
	CString inr;
	inr.Format("%d",atoi(Ref));
	if (PageRef != inr) {
		Modified = CUtil::GetModiTime();
		PageRef = inr;
	}
}

void CCatObj::setDescription(CString Des) {
	if (Description != Des) {
		Modified = CUtil::GetModiTime();
		Description = Des;
	}
}
void CCatObj::setPicture(CString Pic) {
	if (Picture.GetFilename() != Pic) {
		Modified = CUtil::GetModiTime();
		Picture.SetFilename(Pic);
	}
}

char* CCatObj::GetIdNr() {
	return (char*) (CString::PCXSTR) IdNr;
}

int CCatObj::GetIntIdNr() {
	return atoi(IdNr);
}

char* CCatObj::GetPageRef() {
	return (char*) (CString::PCXSTR) PageRef;
}

char* CCatObj::GetHaendlerId() {
	if (linkobj) return linkobj->GetHaendlerId();
	return GetPageRef();
}

char* CCatObj::GetDescription() {//(CString::PCXSTR)
	if (linkobj) return linkobj->GetDescription();
	return (char*) (CString::PCXSTR) Description;
}

CString CCatObj::GetPicture() {
	if (linkobj) return linkobj->GetPicture();
	if ((Picture.GetFilename()).GetLength() > 0)
		return Picture.GetFilename();
	else return "-";
}

void  CCatObj::setLink(BOOL l) {
	if (Link != l) {
		Modified = CUtil::GetModiTime();
		Link = l;
	}
};


BOOL CCatObj::GetLink() {
	return Link;
};

CPage* CCatObj::GetParent() {
	return parent;
}

void CCatObj::SetParent(CPage* p)  {
	parent = p;
}


int CCatObj::GetOType() {
	if (linkobj) return linkobj->GetOType();
	return (int) otype;
}

void CCatObj::SetOType(int ot)  {
	otype = (COState) ot;
}


BOOL CCatObj::isModified(CTime time) {
	if (linkobj) 
		// falls Position geändert ist das obj modified:  time <= Modified
		if ((linkobj->isModified(time)) || (time <= Modified))
			return true;
	if (time <= Modified) 
		return true;
	else return false;
}

// für Drag und Drop
void CCatObj::SetModified() {
	Modified = CUtil::GetModiTime();
}


////////////////////////////////////////////////////////////////
//CFormObj

IMPLEMENT_SERIAL( CFormObj, CObject , VERSIONABLE_SCHEMA | SCHEMA)
CString CFormObj::Tablename = "UDFORM";

CFormObj::CFormObj() {
	ActionTypeNr = 0;
	m_bUseCaptcha = FALSE;
}


CFormObj::~CFormObj() {
	new CDelFormObj(GetIdNr());
}

int CFormObj::GetRType() {
	return rtype;
}
void CFormObj::SetRType(int rt){
	if (rt != rtype) {
		Modified = CUtil::GetModiTime();
		rtype =(CFormObj::CResultState) rt;
	}
}

void CFormObj::SetUsrMailTemplate(CString templ){
	if (UsrMailTemplate.GetFilename() != templ) {
		UsrMailTemplate.SetFilename(templ);
		Modified = CUtil::GetModiTime();
	}
}
CString CFormObj::GetUsrMailTemplate(){
	return UsrMailTemplate.GetFilename();
}

void CFormObj::SetMerchMailTemplate(CString templ){
	if (MerchMailTemplate.GetFilename() != templ) {
		Modified = CUtil::GetModiTime();
		MerchMailTemplate.SetFilename(templ);
	}
}
CString CFormObj::GetMerchMailTemplate(){
	return MerchMailTemplate.GetFilename();
}

void CFormObj::SetMailSubject(CString subj){
	if (Subject != subj) {
		Modified = CUtil::GetModiTime();
		Subject = subj;
	}
}

CString CFormObj::GetMailSubject(){
	return Subject;
}

void CFormObj::SetNextPage(CString next){
	if (NextPage != next) {
		Modified = CUtil::GetModiTime();
		NextPage=next;
	}
}	

CString CFormObj::GetNextPage(){
	if (NextPage.IsEmpty()) return "0";
	else return NextPage;
}

int CFormObj::GetActionTypeNr(){
	return ActionTypeNr;
}

CString CFormObj::GetActionTemplate(){
	return ActionTemplate.GetFilename();
}

void CFormObj::SetActionTypeNr(int nr) {
	if (nr != ActionTypeNr) {
		Modified = CUtil::GetModiTime();
		ActionTypeNr = nr;
	}
}
void CFormObj::SetActionTemplate(CString t) {
	if (t != ActionTemplate.GetFilename()) {
		Modified = CUtil::GetModiTime();
		ActionTemplate.SetFilename(t);
	}
}

void CFormObj::SetUdc(CString c){
	if (c != udc) {
		Modified = CUtil::GetModiTime();
		udc = c;;
	}
}	

CString CFormObj::GetUdc(){
	return udc;
}

BOOL CFormObj::getUseCaptcha() {
	return m_bUseCaptcha;
}

void CFormObj::setUseCaptcha(BOOL bUseCaptcha) {
	if (bUseCaptcha != m_bUseCaptcha) {
		Modified = CUtil::GetModiTime();
		m_bUseCaptcha = bUseCaptcha;
	}
}

void CFormObj::Serialize( CArchive& ar ){
	if( ar.IsStoring( ) )
	{
		CCatObj::Serialize( ar );
		ar << NextPage;
		MerchMailTemplate.Serialize(ar);
		UsrMailTemplate.Serialize(ar);
		ar << (int) rtype;
		ar << udc;
		ar << Subject;

		ActionTemplate.Serialize(ar); //e2.50
	    ar << ActionTypeNr; //e2.50

		//Reserve
		ar << Subject;
		ar << Subject;
		ar << Subject;
		ar << Subject;

		ar << m_bUseCaptcha;
	} else {
		CCatObj::Serialize( ar );
		ar >> NextPage;
		MerchMailTemplate.Serialize(ar);
		UsrMailTemplate.Serialize(ar);
		int i; ar >> i; rtype = (CResultState) i;
		ar >> udc;
		ar >> Subject;
		if (DOCVER >= 156 ) { //e2.50
			 ActionTemplate.Serialize(ar); //e2.50
		     ar >> ActionTypeNr; //e2.50
		}
		
		//Reserve
		ar >> Subject;
		ar >> Subject;
		ar >> Subject;
		ar >> Subject;

		if (DOCVER >= 161 ) {
			ar >> m_bUseCaptcha;
		}
	}
}


CString CFormObj::GetDatabyName(CString name) { // Copy&Paste von CPage...
	ASSERT(0); // Passende DN_'s müssen noch eingebaut werden
	/*if (name ==  DN_EMAIL) return Getemail();
	else if (name ==  DN_FAX) return Getfax();	
	else if (name ==  DN_FIRMA) return Getfirma();	
	else if (name ==  DN_GENERALRABATT) return GetgeneralrabattStr();	
	else if (name ==  DN_LASTMODI) return lastmodi.Format("%d.%m.%y %X");	
	else if (name ==  DN_LASTORDER) return lastorder.Format("%d.%m.%y %X");
	else if (name ==  DN_LASTMAIL) return lastmail.Format("%d.%m.%y %X");	
	else if (name ==  DN_LKZ) return GetLKZ();	
	*/
	return "na"; // nichts gefunden
}


void CFormObj::SetDatabyDBName(CString name, CString val) {
	if (name ==  CN_UDFORM_FORMID) this->setIdNr(val);
	else if (name ==  CN_UDFORM_PGID) this->setPageRef(val);
	else if (name ==  CN_UDFORM_TYPE) this->SetRType(atoi(val));
	else if (name ==  CN_UDFORM_UDC) this->SetUdc(val);
	else if (name ==  CN_UDFORM_MAIL_SUBJ) this->SetMailSubject(val);
	else if (name ==  CN_UDFORM_MERCH_MTEMPL) this->SetMerchMailTemplate(val);
	else if (name ==  CN_UDFORM_CUST_MTEMPL) this->SetUsrMailTemplate(val);
	else if (name ==  CN_UDFORM_NEXTPGID) this->SetNextPage(val);
	else if (name ==  CN_UDFORM_CAPTCHA) this->setUseCaptcha(atoi(val));
}

// Rückgabe True, wenn Column mit Value gefunden wird
BOOL CFormObj::TestDataByDBName(CString col, CString val) {
	if (col ==  CN_UDFORM_FORMID) return (val == (CString)this->GetIdNr());
	else if (col ==  CN_UDFORM_PGID) return (val == (CString)this->GetPageRef());
	else if (col ==  CN_UDFORM_TYPE) return (atoi(val) == this->GetRType());
	else if (col ==  CN_UDFORM_UDC) return (val == (CString)this->GetUdc());
	else if (col ==  CN_UDFORM_MAIL_SUBJ) return (val == (CString)this->GetMailSubject());
	else if (col ==  CN_UDFORM_MERCH_MTEMPL) return (val == (CString)this->GetMerchMailTemplate());
	else if (col ==  CN_UDFORM_CUST_MTEMPL) return (val == (CString)this->GetUsrMailTemplate());
	else if (col ==  CN_UDFORM_NEXTPGID) return (val == (CString)this->GetNextPage());
	else if (col ==  CN_UDFORM_CAPTCHA) return (val == this->getUseCaptcha());
	return FALSE;
}


/////////////////////////////////////////////////////////////////////////////
// CPage

IMPLEMENT_SERIAL( CPage, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CString CPage::Tablename = "PAGE";
CCatAttribNameList CPage::extra_attrib_name;


CPage::CPage(){
	 item	= 0;
	 type	= PT_UNDEF;
	 m_forcedCOType = CO_UNDEF;
	 next  = 0;
	 prev  = 0;
	 pageexroot = 0;
	 is_dirty_by_import = false;
}

/*
CPage::CPage(CPageList *mypages, BOOL hide){
	 item	= 0;
	 type	= PT_UNDEF;
	 next  = 0;
	 prev  = 0;
	 pageexroot = 0;
	 // pageex Clonen
	 POSITION p = mypages->GetHeadPosition();
	 if (p) {  // erstes CPage holen
		CPage *pg = mypages->GetAt(p);
		CPageEx *lastex = pg->pageexroot; //letztes PageEx finden
		if (lastex) { //gibt es überhaupt Subkataloge
			CSubCatalog* su = pISTOOLDOC->GetCurrentSubcat();
			if (su) { 
				while (lastex->next) {lastex = lastex->next;}
				while(lastex) {
					CPageEx* cpnextex = new CPageEx(&pageexroot);
					cpnextex->SethiddenInstall(!su->auto_active_newpage);
					cpnextex->modified = false;
					cpnextex->subcatid = lastex->subcatid;
					lastex = lastex->prev;
				}
			}
		}
	 }
}
*/

// Anzahl Subpage
CPage::CPage(CSubCatalogList *mysubcats, BOOL hide, BOOL bForceHiddenInSubcats) {
	item	= 0;
	type	= PT_UNDEF;
	m_forcedCOType = CO_UNDEF;
	next  = 0;
	prev  = 0;
	pageexroot = 0;
	// pageex Clonen
    POSITION p = mysubcats->GetHeadPosition();
	while (p) {  // erstes Subcat holen
		CSubCatalog* su = mysubcats->GetAt(p);
		CPageEx* cpnextex = new CPageEx(&pageexroot);
		// für alle nicht verstecken, wenn hide = FASLE
		cpnextex->SethiddenInstall(bForceHiddenInSubcats || ((!su->auto_active_newpage) && hide));
		cpnextex->page_modified = false;
		cpnextex->subcatid = su->subcatid;
		// Benutzerdefinierte Felder PageEx
		POSITION a = CPage::extra_attrib_name.GetHeadPosition();
		while (a) {  // erstes CItem holen
			CCatAttribName *an = CPage::extra_attrib_name.GetAt(a);
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an;
			cpnextex->extra_attrib_data.AddTail(ad);
			CPage::extra_attrib_name.GetNext(a);
		}
		mysubcats->GetNext(p);
	 }
	// Benutzerdefinierte Felder Page
    POSITION a = CPage::extra_attrib_name.GetHeadPosition();
	while (a) {  // erstes CPage holen
		CCatAttribName *an = CItem::extra_attrib_name.GetAt(a);
		if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an;
			extra_attrib_data.AddTail(ad);
		} 
		CPage::extra_attrib_name.GetNext(a);
	}
}



CPage::~CPage() {
	if (!pISTOOLDOC->m_shop.dra_pages) {
		new CDelPage(GetIdNr());
	}
	CPageEx *t, *ne = pageexroot;
	while (ne) {
		ne->Delete(&pageexroot, GetIdNr()); //ausketten;
		t = ne;
		ne = ne->next;
		delete t;
	}

}

// statische Strings
CString CPage::def_temp_verz;
CString CPage::def_temp_produ;



CItem* CPage::GetItem() {
	return item;
}


void CPage::SetItem(CItem* i)  {
	if (item != i) {
		item = i;
	}
}

int CPage::Get_idd()
{
	return 0;
}

//char* CPage::GetTemplate()
CString CPage::GetTemplate()
{
	CString temp;
	// falls noch leer default Werte einsetzen
	temp = Template.GetFilename();
	if (temp.IsEmpty() && (type != PT_DIR) ) {
		return def_temp_verz;
	} else
		return temp;
}

BOOL CPage::IsDefaultVerzTempl() {
	return  (def_temp_verz == Template.GetFilename());
}

BOOL CPage::IsDefaultProduTempl() {
	return  (def_temp_produ == Template.GetFilename());
}
BOOL CPage::IsTemplateEmpty() {
	CString filename;
	filename = Template.GetFilename(); 
    return (filename.GetLength() == 0);
}


void CPage::SetDefaultVerzTempl() {
	 Template.SetFilename(def_temp_verz);
}

void CPage::SetDefaultProduTempl() {
	 Template.SetFilename(def_temp_produ);
}



CString CPage::GetIcon()
{
	return Icon.GetFilename();
}

CString CPage::GetTitel()
{
	return Titel;
}

void CPage::SetIcon(CString temp)
{
	if (Icon.GetFilename() != temp) {
		Modified = CUtil::GetModiTime();
		Icon.SetFilename(temp);
	}
}

void CPage::SetTitel(CString temp) {
	if (Titel != temp) {
		Modified = CUtil::GetModiTime();
		Titel = temp;
	}
}

void CPage::setTemplate(char *temp)
{
	if (Template.GetFilename() != temp) {
		Modified = CUtil::GetModiTime();
		Template.SetFilename(temp);
	}
}

void CPage::setTemplate(CString temp)
{
	if (Template.GetFilename() != temp) {
		Modified = CUtil::GetModiTime();
		Template.SetFilename(temp);
	}
}

CString CPage::GetTitleText()
{
	if (Titel.IsEmpty()) return GetDescription();
	else return Titel;
}

CString CPage::GetTitleTextSub()
{
	if (!pageexroot->Title.IsEmpty()) return pageexroot->Title;
	if (!pageexroot->Description.IsEmpty()) return pageexroot->Description;
	else return GetTitleText();
}


CString CPage::GetSeoUrl() { return seo_url; };

void CPage::SetSeoUrl( CString u ){
	if (u != seo_url) {
		Modified = CUtil::GetModiTime();
		seo_url = u;
	}
}


void CPage::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		CCatObj::Serialize( ar );
		ar << Template.GetFilename();
		ar << Template.Modified;

		ar << (int) type;
		ar << Titel;
		ar << Icon.GetFilename();
		ar << Icon.Modified;

		// PageEx schreiben
		CPageEx* pe = pageexroot;
		int pecnt = 0;
		while (pe) {  //Anzahl ermitteln
			pe=pe->next;
			++pecnt;
		}
		ar << pecnt;
		pe = pageexroot;
		while (pe) {
			pe->Serialize(ar);
			pe=pe->next;
		}
		ar << OnlineSeite;
		ar << (int)m_forcedCOType;
		ar << seo_url;
		extra_attrib_data.Serialize(ar);
	}
	else
	{
		CString temp;
		int nVersion = ar.GetObjectSchema();
		if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;

		CCatObj::Serialize( ar );
		ar >> temp; 
		Template.SetFilename(temp);
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			ar >> Template.Modified;
		}

		int i;
		ar >> i;
		type = (CPage::PageType) i;
		// ab 2.0
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 14) {
			ar >> Titel;
			ar >> temp;
			Icon.SetFilename(temp);
			if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
				ar >> Icon.Modified;
			}
		}
		// ab e 104
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 104) {
		// PageEx lesen
			CPageEx* pe;
			int pecnt;
			ar >> pecnt; // Anzahl
			while (pecnt) {
				pe = new CPageEx(&pageexroot);
				pe->Serialize(ar);
				--pecnt;
			}
		}	
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 123) {
			ar >> OnlineSeite;
		}	
		
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 161) {
			int tmp = -1;
			ar >> tmp;
			m_forcedCOType = (COState)tmp;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 172) {
			ar >> seo_url;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 175) {
			extra_attrib_data.Serialize(ar);
		}
		
	}
}

void CPage::setForcedCOType(CCatObj::COState conew) { 
	if (m_forcedCOType != conew) {
		Modified = CUtil::GetModiTime();
		m_forcedCOType = conew; 
	}
}

CCatObj::COState CPage::getForcedCOType() { return m_forcedCOType; }

void CPage::SetType(PageType t)
{
	type = t;
	if (type == PT_CUSTOMPAGE){
		SetOType(CO_FIXED);
	}
	if (type == PT_ALTER_ORDER){
		SetOType(CO_FIXED);
	}
}

CPage::PageType CPage::GetType() {
	return type;
}


CPage* CPage::GetNext() {
	return next;
}	

CPage* CPage::GetPrev() {
	return prev;
}	


void CPage::SetNext(CPage* i) {
	next = i;
}

void CPage::SetPrev(CPage* i) {
	prev = i;
}

CString CPage::GetDatabyName(CString name) {
	ASSERT(0); // Passende DN_'s müssen noch eingebaut werden
	/*if (name ==  DN_EMAIL) return Getemail();
	else if (name ==  DN_FAX) return Getfax();	
	else if (name ==  DN_FIRMA) return Getfirma();	
	else if (name ==  DN_GENERALRABATT) return GetgeneralrabattStr();	
	else if (name ==  DN_LASTMODI) return lastmodi.Format("%d.%m.%y %X");	
	else if (name ==  DN_LASTORDER) return lastorder.Format("%d.%m.%y %X");
	else if (name ==  DN_LASTMAIL) return lastmail.Format("%d.%m.%y %X");	
	else if (name ==  DN_LKZ) return GetLKZ();	
	*/
	return "na"; // nichts gefunden
}


void CPage::SetDatabyDBName(CString name, CString val) {

	//if (name ==  CN_SID) this->sid setIdNr(val); 
	/*else */
	if (name ==  CN_PAGE_PGID) setIdNr(val);
	else if (name ==  CN_PAGE_PPGID) setPageRef(val);
	else if (name ==  CN_PAGE_DESCR) setDescription(val);
	else if (name ==  CN_PAGE_TITLE) SetTitel(val);
	else if (name ==  CN_PAGE_ICON) SetIcon(val);
	else if (name ==  CN_PAGE_IMG) setPicture(val);
	else if (name ==  CN_PAGE_TEMPL) setTemplate(val);
}
// Rückgabe True, wenn Column mit Value gefunden wird
BOOL CPage::TestDataByDBName(CString col, CString val) {
	//if (name ==  CN_PAGE_SID) this->sid setIdNr(val); 
	/*else */
	if (col ==  CN_PAGE_PGID) return (val == (CString)GetIdNr());
	else if (col ==  CN_PAGE_PPGID) return (val == (CString)GetPageRef());
	else if (col ==  CN_PAGE_DESCR) return (val == (CString)GetDescription());
	else if (col ==  CN_PAGE_TITLE) return (val == (CString)GetTitel());
	else if (col ==  CN_PAGE_ICON) return (val == (CString)GetIcon());
	else if (col ==  CN_PAGE_IMG) return (val == (CString)GetPicture());
	else if (col ==  CN_PAGE_TEMPL) return (val == (CString)GetTemplate());
	return FALSE;
}

CString CPage::GetToolTipString() {
	CString s;
	s.Format("%d",GetIntIdNr());
	return s;
};

/////////////////////////////////////////////////////////////////////////////
// CFrame

IMPLEMENT_SERIAL( CFrame, CObject,VERSIONABLE_SCHEMA | SCHEMA )

CFrame::CFrame(){
	type = FT_UNDEF;
    m_b_breite = 0;
	m_b_hoehe  = 0;
	m_f_hoehe  = 100;
    m_template.catfile = FALSE;
	m_custack.catfile  = FALSE;
	m_merchack.catfile = FALSE;
	m_itemid   = FALSE;
	m_descr    = TRUE;
	m_zusatz   = FALSE;
	m_ergaenz1 = FALSE;
	m_ergaenz2 = FALSE;
	m_detail   = FALSE;
	m_bestell_neu_fenster = TRUE;

}


BOOL CFrame::GetKeinWarenkorb() {
	return  (m_ergaenz1 != 0); //werden sonst nur beim Suchen-Frame benutzt
}

BOOL CFrame::GetPositionenZaehlen() {
	return  (m_ergaenz2 != 0); //werden sonst nur beim Suchen-Frame benutzt
}

BOOL CFrame::GetLetzteSeiteAnzeigen() {
	return  (m_ergaenz3 != 0); //werden sonst nur beim Suchen-Frame benutzt
}

BOOL CFrame::GetReloadsperreDeaktiv() {
	return  (m_ergaenz4 != 0); //werden sonst nur beim Suchen-Frame benutzt
}

void CFrame::SetKeinWarenkorb(BOOL b) {
	m_ergaenz1 = b; //werden sonst nur beim Suchen-Frame benutzt
}

void CFrame::SetPositionenZaehlen(BOOL b) {
	m_ergaenz2 = b; //werden sonst nur beim Suchen-Frame benutzt
}

void CFrame::SetLetzteSeiteAnzeigen(BOOL b) {
	m_ergaenz3 = b; //werden sonst nur beim Suchen-Frame benutzt
}


void CFrame::SetReloadsperreDeaktiv(BOOL b) {
	m_ergaenz4 = b; //werden sonst nur beim Suchen-Frame benutzt
}


CString CFrame::GetTemplate()
{
	return m_template.GetFilename();
}

void CFrame::SetTemplate(char *temp)
{
	m_template.SetFilename(temp);
}

void CFrame::SetTemplate(CString temp)
{
	m_template.SetFilename(temp);
}

void CFrame::SetTemplCustAck(CString temp){
	m_custack.SetFilename(temp);

}
// nur für cart frame
void CFrame::SetAltCartTempl(CString temp){
	ASSERT(type ==FT_CART);
	m_custack.SetFilename(temp);
}


void CFrame::SetTemplMerchAck(CString temp){
	m_merchack.SetFilename(temp);
}

CString CFrame::GetTemplCustAck() {
	return m_custack.GetFilename();
}

// nur für cart frame
CString CFrame::GetAltCartTempl(){
	ASSERT(type ==FT_CART);
	return m_custack.GetFilename();
}


CString CFrame::GetTemplMerchAck() {
	return m_merchack.GetFilename();
}


void CFrame::SetType(CFrame::FrameType t)
{
	SetTemplate("");
	type = t;
	if (type == CFrame::FT_NAVI) {
		SetDescription("Navigation");
		Set_b_breite(3);
		Set_b_hoehe(3);
		Set_f_hoehe(120);
		Set_border(false);
		Set_scroll(true);
		Set_idd(IDD_FRAME_NAVIGATION);
	}
	if (type == CFrame::FT_CART) {
		SetDescription("Warenkorb");
		Set_b_breite(3);
		Set_b_hoehe(3);
		Set_f_hoehe(180);
		Set_border(false);
		Set_scroll(true);
		Set_idd(IDD_FRAME_CART);
	}
	if (type == CFrame::FT_ORDER) {
		SetDescription("Bestellung");
		Set_b_breite(1);
		Set_b_hoehe(1);
		Set_f_hoehe(1);
		Set_border(false);
		Set_scroll(true);
		Set_idd(IDD_FRAME_ORDER);
	}
	if (type == CFrame::FT_HAENDLER) {
		SetDescription("Händler");
		Set_b_breite(1);
		Set_b_hoehe(1);
		Set_f_hoehe(1);
		Set_border(false);
		Set_scroll(true);
		Set_idd(NULL);
	}
	if (type == CFrame::FT_SEARCH) {
		SetDescription("Suchen");
		Set_b_breite(3);
		Set_b_hoehe(3);
		Set_f_hoehe(150);
		Set_border(false);
		Set_scroll(true);
		Set_idd(IDD_FRAME_ORDER);
	}
	if (type == CFrame::FT_MESSAGE) {
		SetDescription("Meldungen");
		Set_b_breite(3);
		Set_b_hoehe(3);
		Set_f_hoehe(150);
		Set_border(false);
		Set_scroll(true);
		Set_idd(IDD_FRAME_ORDER);
	}
}


CFrame::FrameType CFrame::GetType()
{
	return type;
}

void CFrame::SetDescription(CString Des) {
	Description = CUtil::cr_filter(Des);
}

char* CFrame::GetDescription() {
	return (char*) (CString::PCXSTR) Description;
}


int CFrame::Get_idd(){
    return idd;
}
int CFrame::Get_b_breite(){
    return m_b_breite;
}
int CFrame::Get_b_hoehe(){
    return m_b_hoehe;
}
int CFrame::Get_f_hoehe(){
    return m_f_hoehe;
}
BOOL CFrame::Get_scroll(){
    return m_scroll;
}
BOOL CFrame::Get_border(){
    return m_border;
}

BOOL CFrame::Get_Bestell_Neu_Fenster(){
	return m_bestell_neu_fenster;
}

void CFrame::Set_idd(int i){
	idd = i;
}
void CFrame::Set_b_breite(int i){
	m_b_breite = i;
}
void CFrame::Set_b_hoehe(int i){
	m_b_hoehe = i;
}
void CFrame::Set_f_hoehe(int i){
	m_f_hoehe = i;
}
void CFrame::Set_scroll(BOOL b){
	m_scroll = b;
}
void CFrame::Set_border(BOOL b){
	m_border = b;
}

void CFrame::Set_Bestell_Neu_Fenster(BOOL b){
	m_bestell_neu_fenster = b;
}




void CFrame::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		ar << Description;
		ar << m_template.GetFilename();
		ar << m_template.Modified;

		ar << (int) type;
		ar << m_b_breite;
		ar << m_b_hoehe;
		ar << m_f_hoehe;
		ar << (int) m_scroll;
		ar << (int) m_border;

		ar << m_custack.GetFilename();
		ar << m_custack.Modified;

		ar << m_emailmerchant;
		ar << m_emailmerreply;

		ar << m_merchack.GetFilename();
		ar << m_merchack.Modified;

		ar << betreff_haendler;
		ar << betreff_kunde;
		//--2.02
		ar << m_zusatz;
		ar << m_ergaenz2;
		ar << m_ergaenz1;
		ar << m_detail;
		ar << m_itemid;
		ar << m_descr;

		//(--2.06)	
		ar <<m_enablejsnavi;
		ar <<m_jsmenueoben;
		ar <<m_naviframeheight;
		ar <<m_enablepm;

		m_ecke.Serialize(ar);
		m_eckeplus.Serialize(ar);
		m_eckeminus.Serialize(ar);;
		m_t.Serialize(ar);;
		m_tplus.Serialize(ar);;
		m_tminus.Serialize(ar);;
		m_vertikal.Serialize(ar);;
		m_platzhalter.Serialize(ar);
		m_bgimg.Serialize(ar);

		ar <<m_fgcol;
		ar <<m_bgcol;
		ar <<m_selfgcol;
		ar <<m_selbgcol;
		ar <<m_font;
		ar <<m_fontsize;

		// 1,14
		ar <<m_ergaenz3;
		ar <<m_ergaenz4;
        // 1.15
   		ar << m_jsmautoclose;
        m_morestyles.Serialize(ar);
		//sre-xxx
		ar << m_bestell_neu_fenster;
	}
	else
	{
		CString temp;
		int nVersion = ar.GetObjectSchema();
		if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;
		int i; 
		ar >> Description;
		ar >> temp;
		m_template.SetFilename(temp);
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			ar >> m_template.Modified;
		}

		ar >> i;
		type = (CFrame::FrameType) i;
		ar >> m_b_breite;
		ar >> m_b_hoehe;
		ar >> m_f_hoehe;
		ar >> i;
		m_scroll = (BOOLEAN) i;
		ar >> i;
		m_border = (BOOLEAN) i;
		if (type == CFrame::FT_NAVI) {
			Set_idd(IDD_FRAME_NAVIGATION);
		}
		if (type == CFrame::FT_CART) {
			Set_idd(IDD_FRAME_CART);
		}
		if (type == CFrame::FT_ORDER) {
			Set_idd(IDD_FRAME_ORDER);
		}
		ar >> temp;
		m_custack.SetFilename(temp);
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			ar >> m_custack.Modified;
		}

		ar >> m_emailmerchant;
		ar >> m_emailmerreply;
		ar >> temp;
		m_merchack.SetFilename(temp);
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			ar >> m_merchack.Modified;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 7) {
			ar >> betreff_haendler;
			ar >> betreff_kunde;
		}

		//--2.02
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 15) {
			ar >> m_zusatz;
			ar >> m_ergaenz2;
			ar >> m_ergaenz1;
			ar >> m_detail;
			ar >> m_itemid;
			ar >> m_descr;
		}
		//(--2.06)
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 123) {
			ar >> m_enablejsnavi;
			ar >> m_jsmenueoben;
			ar >> m_naviframeheight;
			ar >> m_enablepm;

			m_ecke.Serialize(ar);
			m_eckeplus.Serialize(ar);
			m_eckeminus.Serialize(ar);
			m_t.Serialize(ar);
			m_tplus.Serialize(ar);
			m_tminus.Serialize(ar);
			m_vertikal.Serialize(ar);
			m_platzhalter.Serialize(ar);
			m_bgimg.Serialize(ar);

			ar >> m_fgcol;
			ar >> m_bgcol;
			ar >> m_selfgcol;
			ar >> m_selbgcol;
			ar >> m_font;
			ar >> m_fontsize;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 127) {
			ar >> m_ergaenz3;
			ar >> m_ergaenz4;
		}
        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 143 ) {
			ar >> m_jsmautoclose;
            m_morestyles.Serialize(ar);
		}
        // sre-xxx
        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 149 ) {
		   ar >> m_bestell_neu_fenster;
		}

		// Diese Werte für alte Dateien löschen
		if (type == CFrame::FT_ORDER) {
			m_template.SetFilename("");
			m_merchack.SetFilename("");
			m_custack.SetFilename("");
			SetDescription("Bestellung/Händler");
		}
        if (((CIstoolApp*) AfxGetApp())->DocVersion <= 149 ) {
			if (type == CFrame::FT_ORDER) {
				SetDescription("Bestellung");
			}
		}
	}
}

BOOL CFrame::IsJSMenueInitialized () {

  if (!(m_eckeplus.GetFilename()).IsEmpty()
	  && (m_naviframeheight > 0) 
	  && !m_bgcol.IsEmpty())
	  return TRUE;
  else 
	 return FALSE;
}

#include <direct.h>
#include <stdlib.h>
#include <stdio.h>
#include ".\catobj.h"

// Defaults für Navigation Frame setzen
void CFrame::SetDefaults(CString m_VorlagenVerz) {

	CString actdir; 
	if (_getcwd( actdir.GetBuffer(_MAX_PATH), _MAX_PATH )) {
		if (_chdir(m_VorlagenVerz + "\\menue")  == NULL) {
			 _chdir(actdir);
		} else {
			if(_mkdir(m_VorlagenVerz + "\\menue")!=NULL) {
				  AfxMessageBox((CString)"Kann das Verzeichnis \"menue\" nicht anlegen.");
				  return;
			}
		}
	}

    CString templ = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\..\\template\\menue";
	
    CStringList AllFiles;
	
	m_ecke.SetFilename("menue/m_ecke.gif");
	m_eckeplus.SetFilename("menue/m_eckeplus.gif");
	m_eckeminus.SetFilename("menue/m_eckeminus.gif");
	m_t.SetFilename("menue/m_t.gif");
	m_tplus.SetFilename("menue/m_tplus.gif");
	m_tminus.SetFilename("menue/m_tminus.gif");
	m_vertikal.SetFilename("menue/m_vertikal.gif");
	m_platzhalter.SetFilename("menue/m_platzhalter.gif");
	
	AllFiles.AddTail("m_ecke.gif");
	AllFiles.AddTail("m_eckeplus.gif");
	AllFiles.AddTail("m_eckeminus.gif");
	AllFiles.AddTail("m_t.gif");
	AllFiles.AddTail("m_tplus.gif");
	AllFiles.AddTail("m_tminus.gif");
	AllFiles.AddTail("m_vertikal.gif");
	AllFiles.AddTail("m_platzhalter.gif");

	POSITION p = AllFiles.GetHeadPosition();
	CString s;
	while (p) { 
		s = AllFiles.GetAt(p);
 	    if(!CopyFile(templ +"\\"+ s,m_VorlagenVerz +"\\menue\\"+ s,FALSE))
		   AfxMessageBox("Datei kann nicht kopiert werden:\n" +
		   templ +"\\"+ s + " nach "+ m_VorlagenVerz + "\\menue", 
		   MB_ICONEXCLAMATION);
		AllFiles.GetNext(p);
	}

	m_enablejsnavi = TRUE;
	m_naviframeheight = 200;
	m_enablepm = FALSE;
	m_fgcol = "#000000";
	m_bgcol = "#FFFFFF";
	m_selfgcol= "#0000EE";
	m_selbgcol= "#FFFF33";
	m_bgimg.SetFilename("");
	m_font = "Arial,Helvetica";
	m_fontsize = 1;
}

/////////////////////////////////////////////////////////////////////////////
// CItem

IMPLEMENT_SERIAL( CItem, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CItem::CItem() {
	next  = 0;
	prev  = 0;
	temp_sid  = 0;
	subitem = 0;
	DetailAvaliable = false;
    itemexroot = 0;
	linkobj = NULL;
}


CCatAttribNameList CItem::extra_attrib_name;

// wird in CShop vorblegt
CString CItem::VoucherPrefix;
// für Detailansuicht
CString CItem::def_templ_detail;

// ist Artikel ein Guzschein ?
BOOL CItem::IsVoucher() {
	if (VoucherPrefix.GetLength()) {
		CString idprefix = GetIdNr();
    	idprefix = idprefix.Left(VoucherPrefix.GetLength());
		if (idprefix == VoucherPrefix) {
			return true;
		}
	}
	return false;
}

CItem::CItem(CArchive &ar) {
	temp_sid  = 0;
	next  = NULL;
	prev  = NULL;
	subitem = NULL;
	DetailAvaliable = false;
    itemexroot = NULL;
	linkobj = NULL;

	this->Serialize(ar);

	//Subkatalog Items mit benutzerdefinierten Feldern vorbelegen
	CItemEx *itex = itemexroot;
	while(itex) {
		POSITION d = itex->extra_attrib_data.GetHeadPosition();
		while (d) { 
			CCatAttribData *ad = itex->extra_attrib_data.GetAt(d);
			POSITION n = CItemEx::extra_attrib_name.GetHeadPosition();
			while (n) { 
				CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(n);
				if (ad->name == an->name) {
						ad->np=an;
						break;
				}
				CItemEx::extra_attrib_name.GetNext(n);
			}
			itex->extra_attrib_data.GetNext(d);
		}
		itex=itex->next;
	}

	POSITION d = extra_attrib_data.GetHeadPosition();
	while (d) { 
		CCatAttribData *ad = extra_attrib_data.GetAt(d);
		POSITION n = CItem::extra_attrib_name.GetHeadPosition();
		while (n) { 
			CCatAttribName *an = CItem::extra_attrib_name.GetAt(n);
			if (ad->name == an->name) {
					ad->np=an;
					break;
			}
			CItem::extra_attrib_name.GetNext(n);
		}
		extra_attrib_data.GetNext(d);
	}
}

// Anzahl Subkatalogartikel
// zum Neuanlegen ohne Archiv
CItem::CItem(CSubCatalogList *mysubcats) {
	next  = NULL;
	prev  = NULL;
	temp_sid  = 0;
	subitem = NULL;
	DetailAvaliable = false;
    itemexroot = NULL;
	linkobj = NULL;
	if (def_templ_detail.GetLength() > 3) {
		DetailAvaliable = true;
		Template.SetFilename(def_templ_detail);
	} else {
		DetailAvaliable = false;
	}
	// itemex Clonen
    POSITION p = mysubcats->GetHeadPosition();
	while (p) {  // erstes CItem holen
		CSubCatalog* su = mysubcats->GetAt(p);
		CItemEx* cpnextex = new CItemEx(&itemexroot);
		cpnextex->hidden = !su->auto_active_newitem;
		cpnextex->modified = false;
		cpnextex->subcatid = su->subcatid;

		// Benutzerdefinierte Felder ItemEx
		POSITION a = CItemEx::extra_attrib_name.GetHeadPosition();
		while (a) {  // erstes CItem holen
			CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(a);
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an;
			cpnextex->extra_attrib_data.AddTail(ad);
			CItemEx::extra_attrib_name.GetNext(a);
		}
		mysubcats->GetNext(p);
	}

	// Benutzerdefinierte Felder Item
    POSITION a = CItem::extra_attrib_name.GetHeadPosition();
	while (a) {  // erstes CItem holen
		CCatAttribName *an = CItem::extra_attrib_name.GetAt(a);
		if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an;
			extra_attrib_data.AddTail(ad);
		} 
		CItem::extra_attrib_name.GetNext(a);
	}
}
CString CItem::Tablename = "ITEM";

CItem::~CItem() {

	CString IdNr = GetIdNr();
	CIstoolDoc* pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument(); 

	// ist Artikel Vater von Verknüpfungen ?
	// wenn ja, eine Verknüpfung muss neuer Vaterartikel werden
	// 
	if (!linkobj) { // keine Verknüpfung
		int start = 0;
		CItem* i;
		while( i = (CItem*) CIstoolDoc::itemmap.Find(IdNr,start) ) {
			if ((i != this) && (i->linkobj)) { // Veknüpfung ?
				// Daten des Vaterartikles auf Verknüpfung kopiern
				
				// übrige Verknüpfungen umlinken
			}
		}
	}

	if (!pISTOOLDOC->m_shop.dra_items) {
		new CDelItem(GetPageRef(),GetIdNr()); 
	}
	CItemEx *t,*ne = itemexroot;
	while (ne) {
		ne->Delete(&itemexroot,GetIdNr(),GetPageRef()); //ausketten;
		t = ne; 
		ne = ne->next;
		delete t;
	}

	if (CDelItem::mydellist.GetSize() > MAXDELITEMOBJS) {
		// Datenbank muss neu angelegt werden
		if (pdoc->m_shop.m_destin) { //remote: es stehen zu viele lokale Delete Statemets drin
			pdoc->DelResetLokal();
			pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_DELSTMTS, DBX_LOCAL);
		} else {
			pdoc->DelReset();
			pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_DELSTMTS, DBX_REMOTE);
		}
	}


	// Subitems nicht löschen falls Artikel mehrfach vorhanden ist
	if (!IdNr.IsEmpty()) 
		if (CIstoolDoc::itemmap.Remove(IdNr,this))
			return;


	//loeschen von Subitems automatisieren
	DeleteVariants();
}

void CItem::DeleteLinks(CIstoolDoc *pdoc, CMap<int, int, BOOL, BOOL>* dellist) {
	//Vernüpfungen finden und löschen
	POSITION sp = pdoc->myitems.GetHeadPosition();
	while (sp) 
	{
		CItem *it = pdoc->myitems.GetAt(sp);
		if ( (strcmp(GetIdNr(),it->GetIdNr())==0) && (it->GetLink()) ) {
			pdoc->myitems.RemoveAt(sp);
			
			// ausketten
			it->unchainFromLinkedList();

			if (dellist) {
				dellist->SetAt((int)it, TRUE);
			}
			delete it;
			// wieder von vorne anfangen
			sp = pdoc->myitems.GetHeadPosition();
		} else {
			pdoc->myitems.GetNext(sp);
		}
	}
}

void CItem::DeleteVariants() {
	CIstoolDoc* pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();
	CSubItem* temp;
	while (subitem) { //bei Verknüpfung ist subitem = 0
		temp=subitem;
		subitem = subitem->GetNext();
		POSITION p = pdoc->mysubitems.Find(temp);
		if(p) { pdoc->mysubitems.RemoveAt(p);
				delete temp;
		} else break;
	}
}

// Clonen vor löschen von it
void CItem::Clone(CItem* it) {
// CCatObj
	it->setIdNr(GetIdNr());
//	it->setPageRef(GetPageRef());
	it->setDescription(GetDescription());
	it->setPicture(GetPicture());

//benutzerdefinierte Datenfelder kopieren	
	POSITION p= extra_attrib_data.GetHeadPosition();
	while(p) {
		CCatAttribData* d = extra_attrib_data.GetAt(p);
		CCatAttribData* di = new CCatAttribData();
		di->name = d->name;
		di->np = d->np;
		di->SetValue(d->GetValue(),it);
		it->extra_attrib_data.AddTail(di);
		extra_attrib_data.GetNext(p);
	}


// Citem
	it->Price = Price;

	it->stafp1 = stafp1;
	it->stafm1 = stafm1 ;
	it->stafp2 = stafp2;
	it->stafm2 = stafm2;
	it->stafp3 = stafp3;
	it->stafm3 = stafm3;
    it->stafp4 = stafp4;
	it->stafm4 = stafm4;


	it->DetailText = DetailText ;
	it->Template.SetFilename(Template.GetFilename());
	it->DPicture.SetFilename(DPicture.GetFilename());
	it->DetailAvaliable = DetailAvaliable;
	it->Steuersatz = Steuersatz;

	// Zusatz
	it->listbox1 =listbox1;
	it->listbox2 =listbox2;
	it->ZText =ZText;

	// Ergänzung
	it->ergaenz1 = ergaenz1 ;
	it->ergaenz2 = ergaenz2;

	it->ergaenz3 = ergaenz3;
	it->ergaenz4 = ergaenz4;

	// Verknüpfung
	it->subitem = subitem;

	// Subkatalogdaten vertauschen
	// it wird anschließend gelöscht
	CItemEx *tmp;
	tmp = itemexroot;
	itemexroot = it->itemexroot;
	it->itemexroot = tmp;
}

CString CItem::GetDatabyName(CString name) {
		if (linkobj) return ((CItem*) linkobj)->GetDatabyName(name);
		if (name == DN_ARTIKEL) return GetIdNr();				
		if (name == DN_BESCHR) return GetDescription();				
		if (name == DN_PREIS ) return GetPrice();				
		if (name == DN_BILD) return GetPicture();				
		if (name == DN_ZUSATZT) return GetZText();				
		if (name == DN_DETAILV) return GetTemplate();				
		if (name == DN_DETAILBILD) return GetDetailPicture();				
		if (name == DN_DETAILBESCHR) return GetDetailText();				
		if (name == DN_LISTE1) return GetListbox1();				
		if (name == DN_LISTE2) return GetListbox2();				
		if (name == DN_STEUERSATZ) {
			CString res = "";
			res.Format("%d", GetSteuersatz());
			return res;				
		}
		if (name == DN_ERGAENZ1) return GetErgaenz1();				
		if (name == DN_ERGAENZ2) return GetErgaenz2();				
		if (name == DN_ERGAENZ3) return GetErgaenz3();				
		if (name == DN_ERGAENZ4) return GetErgaenz4();				
		if (name == DN_STAFFELMENGE1) return getStafm1();				
		if (name == DN_STAFFELPREIS1) return getStafp1();				
		if (name == DN_STAFFELMENGE2) return getStafm2();				
		if (name == DN_STAFFELPREIS2) return getStafp2();				
		if (name == DN_STAFFELMENGE3) return getStafm3();				
		if (name == DN_STAFFELPREIS3) return getStafp3();
		if (name == DN_STAFFELMENGE4) return getStafm4();				
		if (name == DN_STAFFELPREIS4) return getStafp4();
		else { // Benutzerdefinierte Felder suchen
			POSITION p = extra_attrib_data.GetHeadPosition();
			while (p) {
				CCatAttribData *ad = extra_attrib_data.GetAt(p);
				if (ad->np->name == name) return ad->GetValue();
				extra_attrib_data.GetNext(p);
			}
		}
		return ""; // nichts gefunden
}

// Rückgabe Wert des Attributs mit Namen col
CString CItem::GetDataByDBName(CString col) {
	if (col == CN_ARTIKEL)				return ((CString)GetIdNr());
	else if (col == CN_PGID)			return ((CString)GetPageRef());
	else if (col == CN_BESCHR)			return ((CString)GetDescription());
	else if (col == CN_PREIS)			return ((CString)GetPrice());
	else if (col == CN_BILD)			return ((CString)GetPicture());
	else if (col == CN_ZUSATZT)			return ((CString)GetZText());
	else if (col == CN_DETAILV)			return ((CString)GetTemplate());
	else if (col == CN_DETAILBILD)		return ((CString)GetDetailPicture());
	else if (col == CN_DETAILBESCHR)	return ((CString)GetDetailText());
	else if (col == CN_LISTE1)			return ((CString)GetListbox1());
	else if (col == CN_LISTE2)			return ((CString)GetListbox2());
	else if (col == CN_STEUERSATZ)	{
		CString strSteuer;
		strSteuer.Format("%d", GetSteuersatz());
		return strSteuer;
	}
	else if (col == CN_ERGAENZ1)		return ((CString)GetErgaenz1());
	else if (col == CN_ERGAENZ2)		return ((CString)GetErgaenz2());
	else if (col == CN_ERGAENZ3)		return ((CString)GetErgaenz3());
	else if (col == CN_ERGAENZ4)		return ((CString)GetErgaenz4());
	else if (col == CN_STAFFELMENGE1)	return ((CString)getStafm1());
	else if (col == CN_STAFFELPREIS1)	return ((CString)getStafp1());
	else if (col == CN_STAFFELMENGE2)	return ((CString)getStafm2());
	else if (col == CN_STAFFELPREIS2)	return ((CString)getStafp2());
	else if (col == CN_STAFFELMENGE3)	return ((CString)getStafm3());
	else if (col == CN_STAFFELPREIS3)	return ((CString)getStafp3());
	else if (col == CN_STAFFELMENGE4)	return ((CString)getStafm4());
	else if (col == CN_STAFFELPREIS4)	return ((CString)getStafp4());
	return "";
}
void CItem::SetDatabyDBName(CString name, CString val) {
	if		(name == CN_BESCHR)			setDescription(val);
	else if (name == CN_PREIS)			setPrice(val);
	else if (name == CN_BILD)			setPicture(val);
	else if (name == CN_ZUSATZT)		SetZText(val);
	else if (name == CN_DETAILV)		SetTemplate(val);
	else if (name == CN_DETAILBILD)		SetDetailPicture(val);
	else if (name == CN_DETAILBESCHR)	SetDetailText(val);
	else if (name == CN_LISTE1)			SetListbox1(val);
	else if (name == CN_LISTE2)			SetListbox2(val);
	else if (name == CN_STEUERSATZ)		SetSteuersatz(atoi(val));
	else if (name == CN_ERGAENZ1)		SetErgaenz1(val);
	else if (name == CN_ERGAENZ2)		SetErgaenz2(val);
	else if (name == CN_ERGAENZ3)		SetErgaenz3(val);
	else if (name == CN_ERGAENZ4)		SetErgaenz4(val);
	else if (name == CN_STAFFELMENGE1)	setStafm1(val);
	else if (name == CN_STAFFELPREIS1)	setStafp1(val);
	else if (name == CN_STAFFELMENGE2)	setStafm2(val);
	else if (name == CN_STAFFELPREIS2)	setStafp2(val);
	else if (name == CN_STAFFELMENGE3)	setStafm3(val);
	else if (name == CN_STAFFELPREIS3)	setStafp3(val);
	else if (name == CN_STAFFELMENGE4)	setStafm4(val);
	else if (name == CN_STAFFELPREIS4)	setStafp4(val);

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

//CFileObj* CItem::getPictureObj() { return getPictureObj(); }
CFileObj* CItem::getDetailPictureObj() { return &DPicture; }

CFileObj* CItem::getFileObjByName(CString name) {
	CFileObj *pOut = NULL;
	if (name == DN_BILD)				return getPictureObj();
	else if (name == DN_DETAILBILD)		return getDetailPictureObj();

	// hier nur benutzerdefiniert 
	POSITION p = extra_attrib_data.GetHeadPosition();
	while (p) {
		CCatAttribData *ad = extra_attrib_data.GetAt(p);
		if (ad->np->name == name) {
			ASSERT(ad->fp);
			return ad->fp;
		}
		extra_attrib_data.GetNext(p);
	}

	return NULL;
}

void CItem::SetDatabyName(CString name, CString val) {
	if (linkobj) {
		((CItem*) linkobj)->SetDatabyName(name,val);
		return;
    }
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

CString CItem::GetDBColnameByName(CString name) {
		//if (linkobj) return ((CItem*) linkobj)->GetDatabyName(name);
		if (name == DN_ARTIKEL)			return CN_ARTIKEL;				
		if (name == DN_BESCHR)			return CN_BESCHR;				
		if (name == DN_PREIS )			return CN_PREIS;				
		if (name == DN_BILD)			return CN_BILD;				
		if (name == DN_ZUSATZT)			return CN_ZUSATZT;				
		if (name == DN_DETAILV)			return CN_DETAILV;				
		if (name == DN_DETAILBILD)		return CN_DETAILBILD;				
		if (name == DN_DETAILBESCHR)	return CN_DETAILBESCHR;				
		if (name == DN_LISTE1)			return CN_LISTE1;				
		if (name == DN_LISTE2)			return CN_LISTE2;				
		if (name == DN_STEUERSATZ)		return CN_STEUERSATZ;
		if (name == DN_ERGAENZ1)		return CN_ERGAENZ1;				
		if (name == DN_ERGAENZ2)		return CN_ERGAENZ2;				
		if (name == DN_ERGAENZ3)		return CN_ERGAENZ3;				
		if (name == DN_ERGAENZ4)		return CN_ERGAENZ4;				
		if (name == DN_STAFFELMENGE1) 	return CN_STAFFELMENGE1;				
		if (name == DN_STAFFELPREIS1) 	return CN_STAFFELPREIS1;				
		if (name == DN_STAFFELMENGE2) 	return CN_STAFFELMENGE2;				
		if (name == DN_STAFFELPREIS2) 	return CN_STAFFELPREIS2;				
		if (name == DN_STAFFELMENGE3) 	return CN_STAFFELMENGE3;				
		if (name == DN_STAFFELPREIS3) 	return CN_STAFFELPREIS3;
		if (name == DN_STAFFELMENGE4) 	return CN_STAFFELMENGE4;				
		if (name == DN_STAFFELPREIS4) 	return CN_STAFFELPREIS4;
		
		//else { // Benutzerdefinierte Felder suchen
		POSITION p = extra_attrib_name.GetHeadPosition();
		while (p) {
			CCatAttribName *ad = extra_attrib_name.GetAt(p);
			if (ad->name == name) return name; // Name ist gleich DBName
			extra_attrib_name.GetNext(p);
		}
		return ""; // nichts gefunden
}

CItem* CItem::GetNext() {
	return next;
}	

CItem* CItem::GetPrev() {
	return prev;
}	


CSubItem* CItem::GetSubItem() {
	if (linkobj) return ((CItem*) linkobj)->GetSubItem();
	return subitem;
}

void CItem::SetPage(CPage*)
{
}

void CItem::SetNext(CItem* i) {
	next = i;
}

void CItem::SetNextModi(CItem* i) {
	next = i;
	Modified = CUtil::GetModiTime();
}

void CItem::SetPrev(CItem* i) {
	prev = i;
}

void CItem::SetPrevModi(CItem* i) {
	prev = i;
	Modified = CUtil::GetModiTime();
}

void CItem::SetSubItem(CSubItem* i) {
	subitem = i;
}

char* CItem::GetPrice()
{
	if (linkobj) return ((CItem*) linkobj)->GetPrice();
	return (char*) (CString::PCXSTR) Price;
}

void CItem::setPrice(char *pri)
{
	if (Price!=pri) {
		Modified = CUtil::GetModiTime();
		Price=pri;
	}
}

void CItem::setPrice(CString pri)
{
	if (Price!=pri) {
		Modified = CUtil::GetModiTime();
		Price=pri;
	}
}

void CItem::setStafp1(CString p) {
	if (stafp1!=p) {
		Modified = CUtil::GetModiTime();
		stafp1=p;
	}
}
void CItem::setStafp2(CString p) {
	if (stafp2!=p) {
		Modified = CUtil::GetModiTime();
		stafp2=p;
	}
}
void CItem::setStafp3(CString p) {
	if (stafp3!=p) {
		Modified = CUtil::GetModiTime();
		stafp3=p;
	}
}
void CItem::setStafp4(CString p) {
	if (stafp4!=p) {
		Modified = CUtil::GetModiTime();
		stafp4=p;
	}
}

void CItem::setStafm1(CString m) {
	if (stafm1!=m) {
		Modified = CUtil::GetModiTime();
		stafm1=m;
	}
}
void CItem::setStafm2(CString m) {
	if (stafm2!=m) {
		Modified = CUtil::GetModiTime();
		stafm2=m;
	}
}
void CItem::setStafm3(CString m) {
	if (stafm3!=m) {
		Modified = CUtil::GetModiTime();
		stafm3=m;
	}
}
void CItem::setStafm4(CString m) {
	if (stafm4!=m) {
		Modified = CUtil::GetModiTime();
		stafm4=m;
	}
}

CString CItem::getStafp1() {
	if (linkobj) return ((CItem*) linkobj)->getStafp1();
	return stafp1;
}

CString CItem::getStafp2() {
	if (linkobj) return ((CItem*) linkobj)->getStafp2();
	return stafp2;
}

CString CItem::getStafp3() {
	if (linkobj) return ((CItem*) linkobj)->getStafp3();
	return stafp3;
}

CString CItem::getStafp4() {
	if (linkobj) return ((CItem*) linkobj)->getStafp4();
	return stafp4;
}

CString CItem::getStafm1() {
	if (linkobj) return ((CItem*) linkobj)->getStafm1();
	return stafm1;
}

CString CItem::getStafm2() {
	if (linkobj) return ((CItem*) linkobj)->getStafm2();
	return stafm2;
}

CString CItem::getStafm3() {
	if (linkobj) return ((CItem*) linkobj)->getStafm3() ;
	return stafm3;
}

CString CItem::getStafm4() {
	if (linkobj) return ((CItem*) linkobj)->getStafm4() ;
	return stafm4;
}
// Relikt aus Profi abgeschaltet (\n jetzt möglich)
void CItem::SetDetailText(CString dt) {
//	if (DetailText != CUtil::cr_filter(dt)) {
	if (DetailText != dt) {
		Modified = CUtil::GetModiTime();
		DetailText = dt;
//		DetailText = CUtil::cr_filter(dt);
	}
}

void CItem::SetTemplate(CString templ) {
	if (Template.GetFilename() != templ) {
		Modified = CUtil::GetModiTime();
		Template.SetFilename(templ);
	}
}

void CItem::SetDetailAvaliable(BOOL da)
{
}


void CItem::SetDetailPicture(CString pic) {
	if (DPicture.GetFilename() != pic) {
		Modified = CUtil::GetModiTime();
		DPicture.SetFilename(pic);
	}
}

CString CItem::GetDetailText() {
	if (linkobj) return ((CItem*) linkobj)->GetDetailText();
	return DetailText;
}

CString CItem::GetTemplate() {
	if (linkobj) return ((CItem*) linkobj)->GetTemplate();
	return Template.GetFilename();
}

BOOL CItem::GetDetailAvaliable() {
	if (linkobj) return ((CItem*) linkobj)->GetDetailAvaliable();
	if ((Template.GetFilename()).GetLength()) 
	return true;
	else return false;
}

CString CItem::GetDetailPicture() {
	if (linkobj) return ((CItem*) linkobj)->GetDetailPicture();
	if ((DPicture.GetFilename()).GetLength() > 0)
		return DPicture.GetFilename();
	else return "-";
}

CString CItem::GetListbox1() {
	if (linkobj) return ((CItem*) linkobj)->GetListbox1();
	return listbox1;
}

CString CItem::GetListbox2(){
	if (linkobj) return ((CItem*) linkobj)->GetListbox2();
	return listbox2;
}

CString CItem::GetZText(){
	if (linkobj) return ((CItem*) linkobj)->GetZText();
	return ZText;
}

void CItem::SetListbox1(CString lb){
	if (listbox1 != lb) {
		Modified = CUtil::GetModiTime();
		listbox1 = lb;
	}
}

void CItem::SetListbox2(CString lb){
	if (listbox2 != lb) {
		Modified = CUtil::GetModiTime();
		listbox2 = lb;
	}
}

void CItem::SetZText(CString zt){
	if (ZText != zt) {
		Modified = CUtil::GetModiTime();
		ZText = zt;
	}
}

void CItem::SetSteuersatz(int satz) {
	if (Steuersatz != satz) {
		Modified = CUtil::GetModiTime();
		Steuersatz = satz;
	}
}

int CItem::GetSteuersatz() {
	if (linkobj) return ((CItem*) linkobj)->GetSteuersatz();
	if ((Steuersatz < 0) || (Steuersatz > 2)) return 0; //default
	else return Steuersatz;
}


void CItem::SetErgaenz1(CString s){
	if (ergaenz1 != s) {
		Modified = CUtil::GetModiTime();
		ergaenz1 = s;
	}
}

CString CItem::GetErgaenz1(){
	if (linkobj) return ((CItem*) linkobj)->GetErgaenz1();
	return ergaenz1;
}


void CItem::SetErgaenz2(CString s){
	if (ergaenz2 != s) {
		Modified = CUtil::GetModiTime();
		ergaenz2 = s;
	}
}

CString CItem::GetErgaenz2(){
	if (linkobj) return ((CItem*) linkobj)->GetErgaenz2();
	return ergaenz2;
}


CString CItem::GetErgaenz3(){
	if (linkobj) return ((CItem*) linkobj)->GetErgaenz3();
	return ergaenz3;
}
CString CItem::GetErgaenz4(){
	if (linkobj) return ((CItem*) linkobj)->GetErgaenz4();
	return ergaenz4;
}


void CItem::SetErgaenz3(CString s){
	if (ergaenz3 != s) {
		Modified = CUtil::GetModiTime();
		ergaenz3 = s;
	}
}

void CItem::SetErgaenz4(CString s){
	if (ergaenz4 != s) {
		Modified = CUtil::GetModiTime();
		ergaenz4 = s;
	}
}

CString CItem::GetSeoUrl() { return seo_url; };

void CItem::SetSeoUrl( CString u ){
	if (u != seo_url) {
		Modified = CUtil::GetModiTime();
		seo_url = u;
	}
}


char* CItem::GetBestellNrEx() {
	if (linkobj) return ((CItem*) linkobj)->GetBestellNrEx();
	if (itemexroot) return (char*) (CString::PCXSTR) itemexroot->BestellNr;
	return "";
}

void CItem::SetBestellNrEx(CString b) {
	if (itemexroot->BestellNr!=b) {
		itemexroot->Modified = CUtil::GetModiTime();
	    itemexroot->BestellNr = b;
	}
}

char* CItem::getStafp1Ex() {
	if (linkobj) return ((CItem*) linkobj)->getStafp1Ex();
	if (itemexroot) return (char*) (CString::PCXSTR) itemexroot->stafp1;
	return (char*) (CString::PCXSTR) stafp1;
}

char* CItem::getStafp2Ex() {
	if (linkobj) return ((CItem*) linkobj)->getStafp2Ex();
	if (itemexroot) return (char*) (CString::PCXSTR) itemexroot->stafp2;
	return (char*) (CString::PCXSTR) stafp2;
}

char* CItem::getStafp3Ex() {
	if (linkobj) return ((CItem*) linkobj)->getStafp3Ex();
	if (itemexroot) return (char*) (CString::PCXSTR) itemexroot->stafp3;
	return (char*) (CString::PCXSTR) stafp3;
}

char* CItem::getStafp4Ex() {
	if (linkobj) return ((CItem*) linkobj)->getStafp4Ex();
	if (itemexroot) return (char*) (CString::PCXSTR) itemexroot->stafp4;
	return (char*) (CString::PCXSTR) stafp4;
}

char* CItem::getStafm1Ex() {
	if (linkobj) return ((CItem*) linkobj)->getStafm1Ex();
	if (itemexroot) return (char*) (CString::PCXSTR) itemexroot->stafm1;
	return (char*) (CString::PCXSTR) stafm1;
}

char* CItem::getStafm2Ex() {
	if (linkobj) return ((CItem*) linkobj)->getStafm2Ex();
	if (itemexroot) return (char*) (CString::PCXSTR) itemexroot->stafm2;
	return (char*) (CString::PCXSTR) stafm2;
}

char* CItem::getStafm3Ex() {
	if (linkobj) return ((CItem*) linkobj)->getStafm3Ex();
	if (itemexroot) return (char*) (CString::PCXSTR) itemexroot->stafm3;
	return (char*) (CString::PCXSTR) stafm3;
}

char* CItem::getStafm4Ex() {
	if (linkobj) return ((CItem*) linkobj)->getStafm4Ex();
	if (itemexroot) return (char*) (CString::PCXSTR) itemexroot->stafm4;
	return (char*) (CString::PCXSTR) stafm4;
}

void CItem::setPriceEx(CString pri)
{
	if (itemexroot)
	if (itemexroot->Price!=pri) {
		itemexroot->Modified = CUtil::GetModiTime();
		itemexroot->Price=pri;
	}
}

char* CItem::GetPriceEx()
{
	if (linkobj) return ((CItem*) linkobj)->GetPriceEx();
	if (itemexroot) return (char*) (CString::PCXSTR) itemexroot->Price;
	return (char*) (CString::PCXSTR) Price;
}


void CItem::setStafp1Ex(CString p) {
	if (itemexroot->stafp1!=p) {
		itemexroot->Modified = CUtil::GetModiTime();
		itemexroot->stafp1=p;
	}
}
void CItem::setStafp2Ex(CString p) {
	if ((itemexroot) && (itemexroot->stafp2!=p)) {
		itemexroot->Modified = CUtil::GetModiTime();
		itemexroot->stafp2=p;
	}
}
void CItem::setStafp3Ex(CString p) {
	if ((itemexroot) && (itemexroot->stafp3!=p)) {
		itemexroot->Modified = CUtil::GetModiTime();
		itemexroot->stafp3=p;
	}
}
void CItem::setStafp4Ex(CString p) {
	if ((itemexroot) && (itemexroot->stafp4!=p)) {
		itemexroot->Modified = CUtil::GetModiTime();
		itemexroot->stafp4=p;
	}
}

void CItem::setStafm1Ex(CString m) {
	if ((itemexroot) &&  (itemexroot->stafm1!=m)) {
		itemexroot->Modified = CUtil::GetModiTime();
		itemexroot->stafm1=m;
	}
}
void CItem::setStafm2Ex(CString m) {
	if ((itemexroot) && (itemexroot->stafm2!=m)) {
		itemexroot->Modified = CUtil::GetModiTime();
		itemexroot->stafm2=m;
	}
}
void CItem::setStafm3Ex(CString m) {
	if ((itemexroot) && (itemexroot->stafm3!=m)) {
		itemexroot->Modified = CUtil::GetModiTime();
		itemexroot->stafm3=m;
	}
}
void CItem::setStafm4Ex(CString m) {
	if ((itemexroot) && (itemexroot->stafm4!=m)) {
		itemexroot->Modified = CUtil::GetModiTime();
		itemexroot->stafm4=m;
	}
}

// Element aus Linked List ausketten
void CItem::unchainFromLinkedList() {
	CItem* prev = GetPrev();
	CItem* next = GetNext();
	CPage* parent = GetParent();

	// Ausketten
	if (prev) prev->SetNext(next);
	if (next) next->SetPrev(prev);

	// War erstes Element. Nachfolger in Page eintragen.
	if (!prev) parent->SetItem(next);	
}


// bPasteOp wird für drag&drop und Copy und Paste benututzt
// und traegt zusaetzlich die np von extra_attrib_data
void CItem::Serialize( CArchive& ar)
{
	if( ar.IsStoring( ) )
	{
		CCatObj::Serialize( ar );
		if (GetLink()) {  // Verknüpfung! Keine Inhalte speichern.
			CString link_data = "";
			ar << link_data;    // Price
			ar << 0;			// (int) DetailAvaliable;
			ar << link_data;	// DetailText;
		
			ar << link_data;    // DPicture.GetFilename();
			ar << 0;			// DPicture.Modified;

			ar << FALSE;		// DPicture.autogenimg;
			ar << link_data;	// DPicture.autogenimg_srcfile;
			ar << link_data;	// DPicture.autogenimg_srcmd5;

			ar << link_data;	// Template.GetFilename();
			ar << 0;			// Template.Modified;

			ar << link_data;	// ZText;
			ar << link_data;	// listbox1;
			ar << link_data;	// listbox2;
			ar << 0;			// Steuersatz;
			ar << link_data;	// ergaenz1;
			ar << link_data;	// ergaenz2;

			ar << link_data;	// ergaenz3;
			ar << link_data;	// ergaenz4;

			ar << link_data;	// stafp1;
			ar << link_data;	// stafm1;
			ar << link_data;	// stafp2;
			ar << link_data;	// stafm2;
			ar << link_data;	// stafp3;
			ar << link_data;	// stafm3;
			ar << link_data;	// stafp4;
			ar << link_data;	// stafm4;
			ar << link_data;	// seo_url;
		} else {
			ar << Price;
			ar << (int) DetailAvaliable;
			ar << DetailText;
		
			ar << DPicture.GetFilename();
			ar << DPicture.Modified;
			ar << DPicture.getAutoGenImg();
			ar << DPicture.getAutoGenImgSrcFile();
			ar << DPicture.getAutoGenImgSrcMD5();

			ar << Template.GetFilename();
			ar << Template.Modified;

			ar << ZText;
			ar << listbox1;
			ar << listbox2;
			ar << Steuersatz;
			ar << ergaenz1;
			ar << ergaenz2;

			ar << ergaenz3;
			ar << ergaenz4;

			ar << stafp1;
			ar << stafm1;
			ar << stafp2;
			ar << stafm2;
			ar << stafp3;
			ar << stafm3;
			ar << stafp4;
			ar << stafm4;
			ar << seo_url;

		}
		// ItemEx schreiben
		CItemEx* ie = itemexroot;
		CItemEx* lastie = NULL; // wegen 0 ItemEx
		int iecnt = 0;
		while (ie) {  //Anzahl ermitteln
			lastie = ie;
			ie=ie->next;
			++iecnt;
		}
		// Reihenfolge drehen weil Einlesen nach LIFO geht
		ar << iecnt;
		ie = lastie;
		while (ie) {
			ie->Serialize(ar);
			ie=ie->prev;
		}
		
		//Benutzerdefinierte Daten 
		if (!GetLink()) extra_attrib_data.Serialize(ar);		
	}
	else
	{
		CString temp;
		int nVersion = ar.GetObjectSchema();
		if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;

		int i;
		CCatObj::Serialize( ar );
		ar >> Price;
		ar >> (int) i;
		DetailAvaliable = (i != 0);
		ar >> DetailText;

		ar >> temp;
		DPicture.SetFilename(temp);

 		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			ar >> DPicture.Modified; 
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 159) {
			BOOL tmp = FALSE;
			ar >> tmp;
			DPicture.setAutoGenImg(tmp);
			CString tmpstr = "";
			ar >> tmpstr;
			DPicture.setAutoGenImgSrcFile(tmpstr);
			ar >> tmpstr;
			DPicture.setAutoGenImgSrcMD5(tmpstr);
		}

		ar >> temp;
		Template.SetFilename(temp);
 		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			ar >> Template.Modified; 
		}
		
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 10) {
			ar >> ZText;
			ar >> listbox1;
			ar >> listbox2;
		}
		// ab 2.0
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 14) {
			ar >> Steuersatz;
		}
		// ab 2.02
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 15) {
			ar >> ergaenz1;
			ar >> ergaenz2;
		}
		// ab e 100
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 100) {
			ar >> ergaenz3;
			ar >> ergaenz4;

			ar >> stafp1;
			ar >> stafm1;
			ar >> stafp2;
			ar >> stafm2;
			ar >> stafp3;
			ar >> stafm3;
		}

		// ab e 139
        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 139) {
			ar >> stafp4;
			ar >> stafm4;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 172) {
			ar >> seo_url;
		}
        // ab e 104
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 104) {
		// ItemEx lesen
			CItemEx* ie;
			int iecnt;
			ar >> iecnt; // Anzahl
			while (iecnt) {
				ie = new CItemEx(&itemexroot);
				ie->Serialize(ar);
				--iecnt;
			}

		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 120) {
			//Benutzerdefinierte Daten 
			if (((CIstoolApp*) AfxGetApp())->DocVersion >= 128) {
				if (!GetLink()) extra_attrib_data.Serialize(ar);
			} else
				extra_attrib_data.Serialize(ar);
		}
	 	// in Map eintragen, auch für Verknüpfungen
		CIstoolDoc::itemmap.Insert(GetIdNr(),this);
	}
}


// Funktion wird nach der Serialisierung aufgerufen
void CItem::AddSubitemStandardAttribNames() {
	/* Flag für Subitem Attribute eintragen */
	CCatAttribName* pan;
	
	POSITION p = CItem::extra_attrib_name.GetHeadPosition();
	while (p) {
		pan = CItem::extra_attrib_name.GetAt(p);
		if (pan->name == DN_ARTIKEL)
				pan->use_in_subitems = TRUE;
		if (pan->name == DN_PREIS)
				pan->use_in_subitems = TRUE;
		if (pan->name == DN_BESCHR)
				pan->use_in_subitems = TRUE;

		CItem::extra_attrib_name.GetNext(p);
	}
}

// Funktion wird nach der Serialisierung aufgerufen
void CItem::AddStandardAttribNames() {
	/* Attribute eintragen */
	CCatAttribName* pan;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ARTIKEL;
	pan->colname = CN_ARTIKEL;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 0;
	pan->sorttype = dtSTRING;
	pan->use_in_subitems = TRUE;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_PREIS;
	pan->colname = CN_PREIS;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 50;
	pan->order = 1;
	pan->sorttype = dtDEC;
	pan->use_in_subitems = TRUE;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_BESCHR;
	pan->colname = CN_BESCHR;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 2;
	pan->sorttype = dtSTRING;
	pan->use_in_subitems = TRUE;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_BILD;
	pan->colname = CN_BILD;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 3;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ZUSATZT;
	pan->colname = CN_ZUSATZT;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_DETAILV;
	pan->colname = CN_DETAILV;
	pan->datatype = CCatAttribName::INT_TEXTLONG;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_LISTE1;
	pan->colname = CN_LISTE1;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_LISTE2;
	pan->colname = CN_LISTE2;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STEUERSATZ;
	pan->colname = CN_STEUERSATZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtINT;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ERGAENZ1;
	pan->colname = CN_ERGAENZ1;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ERGAENZ2;
	pan->colname = CN_ERGAENZ2;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ERGAENZ3;
	pan->colname = CN_ERGAENZ3;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ERGAENZ4;
	pan->colname = CN_ERGAENZ4;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELMENGE1;
	pan->colname = CN_STAFFELMENGE1;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtINT;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELPREIS1;
	pan->colname = CN_STAFFELPREIS1;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtDEC;
	
	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELMENGE2;
	pan->colname = CN_STAFFELMENGE2;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtINT;
	
	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELPREIS2;
	pan->colname = CN_STAFFELPREIS2;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtDEC;
	
	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELMENGE3;
	pan->colname = CN_STAFFELMENGE3;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtINT;
	
	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELPREIS3;
	pan->colname = CN_STAFFELPREIS3;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtDEC;

	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELMENGE4;
	pan->colname = CN_STAFFELMENGE4;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtINT;
	
	pan = new CCatAttribName();
	CItem::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELPREIS4;
	pan->colname = CN_STAFFELPREIS4;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->sorttype = dtDEC;
}

int CItem::GetAttribDatatype(CString Name) {
	POSITION p = CItem::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *pan = CItem::extra_attrib_name.GetAt(p);
		if (pan->name == Name) return (int) pan->datatype;
		CItem::extra_attrib_name.GetNext(p);
	}
	return -1; // nicht gefunden
}
 
int CItem::SetAttribDatatype(CString Name, int dtype) {
	POSITION p = CItem::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *pan = CItem::extra_attrib_name.GetAt(p);
		if (pan->name == Name) {
			if (pan->datatype != (CCatAttribName::BDD_DTYPE) dtype) {
				pan->datatype = (CCatAttribName::BDD_DTYPE) dtype;
				return 1; //verändert
			}
			else return 0; // gleich geblieben
		}
		CItem::extra_attrib_name.GetNext(p);
	}
	return -1; // nicht gefunden
}

/////////////////////////////////////////////////////////////////////////////
// CKip

IMPLEMENT_SERIAL( CKip, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CCatAttribNameList CKip::extra_attrib_name;

CKip::CKip() {
	next  = 0;
	prev  = 0;
	useritem = 0;
}



CKip::CKip(CArchive &ar) {
	next  = NULL;
	prev  = NULL;
}

CString CKip::Tablename = "KIP";

CKip::~CKip() {

	if (!pISTOOLDOC->m_shop.dra_kip) { // nur falls Replizierung nicht abgeschaltete ist
		new CDelKip(getUserId(),GetIdNr()); 
	}
}


CString CKip::GetDatabyName(CString name) {
		if (name == DN_ARTIKEL) return GetIdNr();				
		if (name == DN_KUNDENID ) return getUserId();
		if (name == DN_PREIS ) return GetPrice();
		if (name == DN_USERITEM ) return getUserItemStr();
		if (name == DN_STAFFELMENGE1) return getStafm1();				
		if (name == DN_STAFFELPREIS1) return getStafp1();				
		if (name == DN_STAFFELMENGE2) return getStafm2();				
		if (name == DN_STAFFELPREIS2) return getStafp2();				
		if (name == DN_STAFFELMENGE3) return getStafm3();				
		if (name == DN_STAFFELPREIS3) return getStafp3();
		if (name == DN_STAFFELMENGE4) return getStafm4();				
		if (name == DN_STAFFELPREIS4) return getStafp4();
		return ""; // nichts gefunden
}

// Rückgabe Wert des Attributs mit Namen col
CString CKip::GetDataByDBName(CString col) {
	if (col == CN_ARTIKEL)				return ((CString)GetIdNr());
	else if (col == CN_KUNDENID)		return ((CString)getUserId());
	else if (col == CN_PREIS)			return ((CString)GetPrice());
	else if (col == CN_USERITEM)		return ((CString)getUserItemStr());
	else if (col == CN_STAFFELMENGE1)	return ((CString)getStafm1());
	else if (col == CN_STAFFELPREIS1)	return ((CString)getStafp1());
	else if (col == CN_STAFFELMENGE2)	return ((CString)getStafm2());
	else if (col == CN_STAFFELPREIS2)	return ((CString)getStafp2());
	else if (col == CN_STAFFELMENGE3)	return ((CString)getStafm3());
	else if (col == CN_STAFFELPREIS3)	return ((CString)getStafp3());
	else if (col == CN_STAFFELMENGE4)	return ((CString)getStafm4());
	else if (col == CN_STAFFELPREIS4)	return ((CString)getStafp4());
	return "";
}
void CKip::SetDatabyDBName(CString name, CString val) {
	if      (name == CN_ARTIKEL)		setIdNr(val);
	else if (name == CN_KUNDENID)		setUserId(val);
	else if (name == CN_PREIS)			setPrice(val);
	else if (name == CN_USERITEM)		setUserItem(atoi(val));
	else if (name == CN_STAFFELMENGE1)	setStafm1(val);
	else if (name == CN_STAFFELPREIS1)	setStafp1(val);
	else if (name == CN_STAFFELMENGE2)	setStafm2(val);
	else if (name == CN_STAFFELPREIS2)	setStafp2(val);
	else if (name == CN_STAFFELMENGE3)	setStafm3(val);
	else if (name == CN_STAFFELPREIS3)	setStafp3(val);
	else if (name == CN_STAFFELMENGE4)	setStafm4(val);
	else if (name == CN_STAFFELPREIS4)	setStafp4(val);
}


void CKip::SetDatabyName(CString name, CString val) {
}

CString CKip::GetDBColnameByName(CString name) {
		if (name == DN_ARTIKEL)			return CN_ARTIKEL;				
		if (name == DN_PREIS )			return CN_PREIS;				
		if (name == DN_STAFFELMENGE1) 	return CN_STAFFELMENGE1;				
		if (name == DN_STAFFELPREIS1) 	return CN_STAFFELPREIS1;				
		if (name == DN_STAFFELMENGE2) 	return CN_STAFFELMENGE2;				
		if (name == DN_STAFFELPREIS2) 	return CN_STAFFELPREIS2;				
		if (name == DN_STAFFELMENGE3) 	return CN_STAFFELMENGE3;				
		if (name == DN_STAFFELPREIS3) 	return CN_STAFFELPREIS3;
		if (name == DN_STAFFELMENGE4) 	return CN_STAFFELMENGE4;				
		if (name == DN_STAFFELPREIS4) 	return CN_STAFFELPREIS4;
		
		return ""; // nichts gefunden
}

CKip* CKip::GetNext() {
	return next;
}	

CKip* CKip::GetPrev() {
	return prev;
}	

char* CKip::getUserId() {
	return (char*) (CString::PCXSTR) userid;
}

void CKip::setUserId(CString u) {
	if (userid!=u) {
		Modified = CUtil::GetModiTime();
		userid=u;
	}
}


int CKip::getUserItem() {
		return useritem;
}


CString CKip::getUserItemStr() {
	CString temp;
	CString format ="%d";
	temp.Format(format,useritem);
	return temp;
}


void CKip::setUserItem(int u) {
		if (u != useritem) {
			useritem = u;
			Modified = CUtil::GetModiTime();
		}
}


char* CKip::GetPrice()
{
	return (char*) (CString::PCXSTR) Price;
}


void CKip::setPrice(char* pri)
{
}

void CKip::setPrice(CString pri)
{
	if (Price!=pri) {
		Modified = CUtil::GetModiTime();
		Price=pri;
	}
}

void CKip::setStafp1(CString p) {
	if (stafp1!=p) {
		Modified = CUtil::GetModiTime();
		stafp1=p;
	}
}
void CKip::setStafp2(CString p) {
	if (stafp2!=p) {
		Modified = CUtil::GetModiTime();
		stafp2=p;
	}
}
void CKip::setStafp3(CString p) {
	if (stafp3!=p) {
		Modified = CUtil::GetModiTime();
		stafp3=p;
	}
}
void CKip::setStafp4(CString p) {
	if (stafp4!=p) {
		Modified = CUtil::GetModiTime();
		stafp4=p;
	}
}

void CKip::setStafm1(CString m) {
	if (stafm1!=m) {
		Modified = CUtil::GetModiTime();
		stafm1=m;
	}
}
void CKip::setStafm2(CString m) {
	if (stafm2!=m) {
		Modified = CUtil::GetModiTime();
		stafm2=m;
	}
}
void CKip::setStafm3(CString m) {
	if (stafm3!=m) {
		Modified = CUtil::GetModiTime();
		stafm3=m;
	}
}
void CKip::setStafm4(CString m) {
	if (stafm4!=m) {
		Modified = CUtil::GetModiTime();
		stafm4=m;
	}
}

CString CKip::getStafp1() {
	return stafp1;
}

CString CKip::getStafp2() {
	return stafp2;
}

CString CKip::getStafp3() {
	return stafp3;
}

CString CKip::getStafp4() {
	return stafp4;
}

CString CKip::getStafm1() {
	return stafm1;
}

CString CKip::getStafm2() {
	return stafm2;
}

CString CKip::getStafm3() {
	return stafm3;
}

CString CKip::getStafm4() {
	return stafm4;
}


// Funktion wird nach der Serialisierung aufgerufen
void CKip::AddStandardAttribNames() {
	/* Attribute eintragen */
	CCatAttribName* pan;

	pan = new CCatAttribName();
	CKip::extra_attrib_name.AddTail(pan);
	pan->name     = DN_KUNDENID;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 0;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CKip::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ARTIKEL;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 1;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CKip::extra_attrib_name.AddTail(pan);
	pan->name     = DN_PREIS;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 2;
	pan->sorttype = dtDEC;;

	pan = new CCatAttribName();
	CKip::extra_attrib_name.AddTail(pan);
	pan->name     = DN_USERITEM;
	pan->datatype = CCatAttribName::INT_INT;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 3;
	pan->sorttype = dtDEC;

	pan = new CCatAttribName();
	CKip::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELMENGE1;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 4;
	pan->sorttype = dtDEC;

	pan = new CCatAttribName();
	CKip::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELPREIS1;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 5;
	pan->sorttype = dtDEC;

	pan = new CCatAttribName();
	CKip::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELMENGE2;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 6;
	pan->sorttype =  dtDEC;

	pan = new CCatAttribName();
	CKip::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELPREIS2;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 7;
	pan->sorttype = dtDEC;

	pan = new CCatAttribName();
	CKip::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELMENGE3;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 8;
	pan->sorttype =  dtDEC;

	pan = new CCatAttribName();
	CKip::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELPREIS3;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 9;
	pan->sorttype = dtDEC;

	pan = new CCatAttribName();
	CKip::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELMENGE4;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 10;
	pan->sorttype = dtDEC;

	pan = new CCatAttribName();
	CKip::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STAFFELPREIS4;
	pan->datatype = CCatAttribName::INT_INT;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 11;
	pan->sorttype = dtDEC;


}

CCatAttribData* CKip::GetAttribDataByName(CString name)
{
	return nullptr;
}

// bPasteOp wird für drag&drop und Copy und Paste benututzt
// und traegt zusaetzlich die np von extra_attrib_data
void CKip::Serialize( CArchive& ar)
{
	if( ar.IsStoring( ) )
	{
		CCatObj::Serialize( ar );
		ar << userid;
		ar << hid;
		ar << useritem;
		ar << Price;
		ar << stafp1;
		ar << stafm1;
		ar << stafp2;
		ar << stafm2;
		ar << stafp3;
		ar << stafm3;
		ar << stafp4;
		ar << stafm4;
		extra_attrib_data.Serialize(ar);
	}
	else
	{
		CString temp;
		int nVersion = ar.GetObjectSchema();
		if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;
		CCatObj::Serialize( ar );
		ar >> userid;
		ar >> hid;
		ar >> useritem;
		ar >> Price;
		ar >> stafp1;
		ar >> stafm1;
		ar >> stafp2;
		ar >> stafm2;
		ar >> stafp3;
		ar >> stafm3;
		ar >> stafp4;
		ar >> stafm4;
		extra_attrib_data.Serialize(ar);
	}
}



/////////////////////////////////////////////////////////////////////////////
// CSubItem

IMPLEMENT_SERIAL( CSubItem, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CString CSubItem::Tablename = "SITM";


CSubItem::CSubItem(CSubCatalogList *mysubcats) {
	subitemexroot = 0;
    POSITION p = mysubcats->GetHeadPosition();
	while (p) {  // erstes CSubItem holen
		CSubCatalog* su = mysubcats->GetAt(p);
		CSubItemEx* cpnextex = new CSubItemEx(&subitemexroot);
		cpnextex->subcatid = su->subcatid;
		mysubcats->GetNext(p);
	}
	next  = 0;
	prev  = 0;

	// Benutzerdefinierte Felder CSubItem
    POSITION a = CItem::extra_attrib_name.GetHeadPosition();
	while (a) {  // erstes CKip holen
		CCatAttribName *an = CItem::extra_attrib_name.GetAt(a);
		if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
			if (an->use_in_subitems) {
				CCatAttribData *ad = new CCatAttribData(an);
				ad->np = an;
				extra_attrib_data.AddHead(ad);
			}
		} 
		CItem::extra_attrib_name.GetNext(a);
	}
}

// Konstruktor für Serializierung
CSubItem::CSubItem() {
	subitemexroot = 0;
	next  = 0;
	prev  = 0;
}

CSubItem::CSubItem(CArchive &ar) {
    subitemexroot = 0;
	next  = 0;
	prev  = 0;
    
	this->Serialize(ar);


	POSITION d = extra_attrib_data.GetHeadPosition();
	while (d) { 
		CCatAttribData *ad = extra_attrib_data.GetAt(d);
		POSITION n = CItem::extra_attrib_name.GetHeadPosition();
		while (n) { 
			CCatAttribName *an = CItem::extra_attrib_name.GetAt(n);
			if (ad->name == an->name) {
					ad->np=an;
					break;
			}
			CItem::extra_attrib_name.GetNext(n);
		}
		extra_attrib_data.GetNext(d);
	}

}

CSubItem::~CSubItem() {
	CIstoolDoc* pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument(); 
	if (!create_no_delobj) {
		if (!pISTOOLDOC->m_shop.dra_items) {
			new CDelSItem(GetIdNr());
		}
		CSubItemEx *t,*ne = subitemexroot;
		while (ne) {
			ne->Delete(&subitemexroot,GetIdNr(),create_no_delobj); //ausketten;
			t = ne; 
			ne = ne->next;
			delete t;
		}
		if (CDelSItem::mydellist.GetSize() > MAXDELITEMOBJS) {
				// Datenbank muss neu angelegt werden
			if (pISTOOLDOC->m_shop.m_destin) { //remote: es stehen zu viele lokale Delete Statemets drin
				pISTOOLDOC->DelResetLokal();
				pISTOOLDOC->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_DELSTMTS, DBX_LOCAL);
			} else {
				pISTOOLDOC->DelReset();
				pISTOOLDOC->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_DELSTMTS, DBX_REMOTE);
			}
		}
	}
}

CString CSubItem::GetPrice() {
	return Price;
}

void CSubItem::SetPrice(CString pri) {
	if (Price!=pri) {
		Modified = CUtil::GetModiTime();
		Price=pri;
	}
}

CString CSubItem::GetItemRef() {
	return ItemRef;
}

void CSubItem::SetItemRef(CString ir) {
	if (ItemRef != ir) {
		Modified = CUtil::GetModiTime();
		ItemRef= ir;
	}
}

CString CSubItem::GetStaffel() {
	return Staffel;
}

void CSubItem::SetStaffel(CString sta) {
	 Staffel = sta;
}

CSubItem* CSubItem::GetNext() {return next;}
CSubItem* CSubItem::GetPrev() {return prev;}
void CSubItem::SetNext(CSubItem* n) {next = n;};
void CSubItem::SetPrev(CSubItem* p) {prev = p;};

void CSubItem::SetNextModi(CSubItem* n) {next = n;Modified = CUtil::GetModiTime();};
void CSubItem::SetPrevModi(CSubItem* p) {prev = p;Modified = CUtil::GetModiTime();};

void CSubItem::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		CCatObj::Serialize( ar );
		ar << Price;
		ar << Description;
		ar << Staffel;
		ar << IdNr;
		ar << ItemRef;

		// CSubItemEx schreiben
		CSubItemEx *last = NULL; //Wegen 0 CSubItemEx
		CSubItemEx *pe = subitemexroot;
		int pecnt = 0;
		while (pe) {  //Anzahl ermitteln
			last=pe;
			pe=pe->next;
			++pecnt;
		}
		// Reihenfolge drehen weil Einlesen nach LIFO geht
		ar << pecnt;
		pe = last;
		while (pe) {
			pe->Serialize(ar);
			pe=pe->prev;
		}

		extra_attrib_data.Serialize(ar);

	}
	else
	{
		int nVersion = ar.GetObjectSchema();
		if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 100) {
			CCatObj::Serialize(ar);
		}
		ar >> Price;
		ar >> Description;
		ar >> Staffel; 
		ar >> IdNr;
		ar >> ItemRef;
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 128) {
		// CSubItemEx lesen
			CSubItemEx* pe;
			int pecnt;
			ar >> pecnt; // Anzahl
			while (pecnt) {
				pe = new CSubItemEx(&subitemexroot);
				pe->Serialize(ar);
				--pecnt;
			}
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 129) {
			extra_attrib_data.Serialize(ar);
			if (!IdNr.IsEmpty()) {setIdNr(IdNr); IdNr="";}
			if (!Description.IsEmpty()) {setDescription(Description); Description="";}
		}
	}
}

CString CSubItem::GetDatabyName(CString name) {
		if (linkobj) return ((CKip*) linkobj)->GetDatabyName(name);
		if (name == DN_ARTIKEL) return GetIdNr();				
		if (name == DN_BESCHR) return GetDescription();				
		if (name == DN_PREIS ) return GetPrice();				
		else { // Benutzerdefinierte Felder suchen
			POSITION p = extra_attrib_data.GetHeadPosition();
			while (p) {
				CCatAttribData *ad = extra_attrib_data.GetAt(p);
				if (ad->np->name == name) return ad->GetValue();
				extra_attrib_data.GetNext(p);
			}
		}
		return ""; // nichts gefunden
}

CFileObj* CSubItem::getFileObjByName(CString name) {
	CFileObj *pOut = NULL;
	
	POSITION p = extra_attrib_data.GetHeadPosition();
	while (p) {
		CCatAttribData *ad = extra_attrib_data.GetAt(p);
		if (ad->np->name == name) {
			ASSERT(ad->fp);
			return ad->fp;
		}
		extra_attrib_data.GetNext(p);
	}

	return NULL;
}

void CSubItem::SetDatabyName(CString name, CString val) {
	if (linkobj) {
		((CItem*) linkobj)->SetDatabyName(name,val);
		 return;
    }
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

void CSubItem::SetDatabyDBName(CString name, CString val) {
	/*if		(name == CN_BESCHR)			setDescription(val);
	else if (name == CN_PREIS)			setPrice(val);*/
	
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

// Rückgabe Wert des Attributs mit Namen col
CString CSubItem::GetDatabyDBName(CString col) {
	if (col == CN_ARTIKEL)				return ((CString)GetIdNr());
	else if (col == CN_BESCHR)			return ((CString)GetDescription());
	else if (col == CN_PREIS)			return ((CString)GetPrice());
	return "";
}


/////////////////////////////////////////////////////////////////////////////
// CSubItemEx


// Zeiger auf Zeiger für Subitems in CSubItem
CSubItemEx::CSubItemEx(CSubItemEx** p_subcatsubitems) {
	if (*p_subcatsubitems) {
		(*p_subcatsubitems)->prev =this;
	}
    Modified = CUtil::GetModiTime();
	next = *p_subcatsubitems;
	prev = NULL;
	*p_subcatsubitems = this;

	Description = ""; // Leer initialisieren
}

void CSubItemEx::Delete(CSubItemEx** p_subcatsubitems, CString itemid, BOOL create_no_delobj) {
	if (prev) {
		prev->next = next;
	} else {
		*p_subcatsubitems = next;
	}
	if (next) {
		next->prev = prev;
	}
	if (!create_no_delobj)	{
		if (!pISTOOLDOC->m_shop.dra_items) {
			new CDelSItemEx(itemid);
		}
	}
#ifdef _DEBUG
//	AfxMessageBox(x + "   " + y);
#endif
}


CString CSubItemEx::GetPrice() {
	return Price;
}

void CSubItemEx::SetPrice(CString pri) {
	if (Price!=pri) {
		Modified = CUtil::GetModiTime();
		Price=pri;
	}
}

CString CSubItemEx::GetDescription() {
	return Description;
}

void CSubItemEx::SetDescription(CString strNew) {
	if (Description!=strNew) {
		Modified = CUtil::GetModiTime();
		Description=strNew;
	}
}


CSubItemEx* CSubItemEx::GetNext() {return next;}
CSubItemEx* CSubItemEx::GetPrev() {return prev;}
void CSubItemEx::SetNext(CSubItemEx* n) {next = n;};
void CSubItemEx::SetPrev(CSubItemEx* p) {prev = p;};

void CSubItemEx::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		ar << subcatid;
		ar << Price;
		ar << Modified;
		ar << Description;
	}
	else
	{
		ar >> subcatid;
		ar >> Price;
		ar >> Modified;
		if (DOCVER >=165){
			ar >> Description;
		}
	}
}

CString CSubItemEx::GetDatabyName(CString name) {
	if (name == DN_BESCHR) return GetDescription();				
	if (name == DN_PREIS ) return GetPrice();				
	return ""; // nichts gefunden
}

/////////////////////////////////////////////////////////////////////////////
// CAList

IMPLEMENT_SERIAL( CAList, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CAList::CAList() {
}



void CAList::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		CCatObj::Serialize( ar );
	}
	else
	{
		int nVersion = ar.GetObjectSchema();
		if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;
		CCatObj::Serialize( ar );
	}
}


/////////////////////////////////////////////////////////////////////////////
// CAddressData
//

IMPLEMENT_SERIAL( CAddressData, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CString CAddressData::Tablename = "ADDRESS";

CAddressData::CAddressData() {

	// Benutzerdefinierte Felder CAddressData
    POSITION a = CAddressData::extra_attrib_name.GetHeadPosition();
	while (a) {  // erstes CAddressData holen
		CCatAttribName *an = CAddressData::extra_attrib_name.GetAt(a);
		if(an->datatype < CCatAttribName::BDD_MAX) {
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an;
			extra_attrib_data.AddTail(ad);
		}
		CAddressData::extra_attrib_name.GetNext(a);
	}
	adrtype = AT_SHIPPING; 
}

CAddressData::CAddressData(CString strUserID, CAddressData* pFrom)
{
}


CAddressData::~CAddressData() {
	if (!pISTOOLDOC->m_shop.dra_user) // nur falls Replizierzng nicht abgeschaltete ist
		new CDelAddress(GetIdNr());
}


void CAddressData::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		CCatObj::Serialize( ar );

		ar <<  kundennr;
		ar << (int) adrtype;
		ar <<  anmerkung;
		ar <<  anrede;
		ar <<  vorname;
		ar <<  name;
		ar <<  firma;
		ar <<  ort;
		ar <<  PLZ;
		ar <<  strasse;
		ar <<  email;
		ar <<  tel;
		ar <<  fax;
		ar <<  LKZ;	
		ar <<  zusatz;

		//Benutzerdefinierte Daten 
		extra_attrib_data.Serialize(ar);
	}
	else
	{
		CCatObj::Serialize( ar );

		ar >>   kundennr;
		int temp;
		ar >> temp;
		adrtype = (AddressType) temp;
		ar >>   anmerkung;
		ar >>   anrede;
		ar >>   vorname;
		ar >>   name;
		ar >>   firma;
		ar >>   ort;
		ar >>   PLZ;
		ar >>   strasse;
		ar >>   email;
		ar >>   tel;
		ar >>   fax;
		ar >>   LKZ;		
		ar >>   zusatz;		

	    //Benutzerdefinierte Daten 
		extra_attrib_data.Serialize(ar);
	}
}

CString CAddressData::Getkundennr() { return kundennr; };
int CAddressData::GetAdrType() {return ((int) adrtype); };
CString CAddressData::Getanmerkung() { return anmerkung; };
CString CAddressData::Getanrede() { return anrede;};
CString CAddressData::Getvorname() { return vorname; };
CString CAddressData::Getname() { return name; };
CString CAddressData::Getfirma() { return firma; };
CString CAddressData::Getort() { return ort; };
CString CAddressData::GetPLZ() { return PLZ; };
CString CAddressData::Getstrasse() { return strasse;};
CString CAddressData::Getemail() { return email;};
CString CAddressData::Gettel() { return tel;};
CString CAddressData::Getfax() { return fax;};
CString CAddressData::GetLKZ() { return LKZ;};		
CString CAddressData::Getzusatz() { return zusatz; };

void CAddressData::Setkundennr(CString x) {
	if ( kundennr != x) {
		Modified = CUtil::GetModiTime();
		kundennr=x; 
	}
};
void CAddressData::Setanmerkung(CString x) {
	if ( anmerkung!=x) {
		Modified = CUtil::GetModiTime();
		anmerkung=x; 
	}
};
void CAddressData::Setanrede(CString x) {
	if ( anrede!=x) {
		Modified = CUtil::GetModiTime();
		anrede=x; 
	}
};
void CAddressData::Setvorname(CString x) { 
	if ( vorname!=x) {
		Modified = CUtil::GetModiTime();
		vorname=x; 
	}
};
void CAddressData::Setname(CString x) { 
	if ( name!=x) {
		Modified = CUtil::GetModiTime();
		name=x; 
	}
};
void CAddressData::Setfirma(CString x) { 
	if ( firma!=x) {
		Modified = CUtil::GetModiTime();
		firma=x; 
	}
};
void CAddressData::Setort(CString x) {  
	if ( ort!=x) {
		Modified = CUtil::GetModiTime();
		ort=x; 
	}
};
void CAddressData::SetPLZ(CString x) {  
	if ( PLZ!=x) {
		Modified = CUtil::GetModiTime();
		PLZ=x; 
	}
};
void CAddressData::Setstrasse(CString x) {  
	if ( strasse!=x) {
		Modified = CUtil::GetModiTime();
		strasse=x; 
	}
};
void CAddressData::Setemail(CString x) {  
	if ( email!=x) {
		Modified = CUtil::GetModiTime();
		email=x; 
	}
};
void CAddressData::Settel(CString x) { 
	if ( tel!=x) {
		Modified = CUtil::GetModiTime();
		tel=x; 
	}
};
void CAddressData::Setfax(CString x) { 
	if ( fax!=x) {
		Modified = CUtil::GetModiTime();
		fax=x; 
	}
};
void CAddressData::SetLKZ(CString x) {  
	if ( LKZ!=x) {
		Modified = CUtil::GetModiTime();
		LKZ=x; 
	}
};
void CAddressData::Setzusatz(CString x) { 
	if ( zusatz!=x) {
		Modified = CUtil::GetModiTime();
		zusatz=x; 
	}
};




void CAddressData::SetAdrType(int t) {
	if (adrtype != (AddressType) t) {
		Modified = CUtil::GetModiTime();
		adrtype = (AddressType) t; 
	}
};



CCatAttribNameList CAddressData::extra_attrib_name;


// Funktion wird nach der Serialisierung aufgerufen
void CAddressData::AddStandardAttribNames() {
	/* Attribute eintragen */
	CCatAttribName* pan;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ADRNR;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 0;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ADRTYPE;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 1;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_KUNDENID;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 2;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ANMERKUNG;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 3;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ANREDE;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 4;
	pan->sorttype = dtSTRING;


	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_PLZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 5;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ORT;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 6;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STRASSE;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 7;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_EMAIL;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 8;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_GENERALRABATT;
	pan->datatype = CCatAttribName::INT_INT;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 9;
	pan->sorttype = dtDEC;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_LKZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 10;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_NAME;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 11;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_TEL;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 12;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_VORNAME;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 13;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ZUSATZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 14;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CAddressData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_FIRMA;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 15;
	pan->sorttype = dtSTRING;

}



CString CAddressData::GetDatabyDBName(CString name) {
	if (name ==  CN_KUNDENID)  return GetDatabyName(DN_KUNDENID);
	if (name ==  CN_ADRTYPE) return GetDatabyName(DN_ADRTYPE);
	if (name ==  CN_EMAIL) return GetDatabyName(DN_EMAIL);
	if (name ==  CN_FAX) return GetDatabyName(DN_FAX);
	if (name ==  CN_FIRMA) return GetDatabyName(DN_FIRMA);
	if (name ==  CN_LKZ) return GetDatabyName(DN_LKZ);
	if (name ==  CN_NAME) return GetDatabyName(DN_NAME);
	if (name ==  CN_ORT) return GetDatabyName(DN_ORT);
	if (name ==  CN_PLZ) return GetDatabyName(DN_PLZ);
	if (name ==  CN_STRASSE) return GetDatabyName(DN_STRASSE);
	if (name ==  CN_TEL) return GetDatabyName(DN_TEL);
	if (name ==  CN_VORNAME) return GetDatabyName(DN_VORNAME);
	if (name ==  CN_ZAHLUNG) return GetDatabyName(DN_ZAHLUNG);
	if (name ==  CN_ZUSATZ) return GetDatabyName(DN_ZUSATZ);
	if (name ==  CN_ANMERKUNG) return GetDatabyName(DN_ANMERKUNG);
	if (name ==  CN_ANREDE) return GetDatabyName(DN_ANREDE);
	else { // Benutzerdefinierte Felder suchen
		POSITION p = extra_attrib_data.GetHeadPosition();
		while (p) {
			CCatAttribData *ad = extra_attrib_data.GetAt(p);
			if (ad->np->name == name) return ad->GetValue();
			extra_attrib_data.GetNext(p);
		}
	}
	return "na"; // nichts gefunden
}

CString CAddressData::GetDatabyName(CString name) {
	if (name ==  DN_ADRNR)  return GetIdNr();	
	if (name ==  DN_ADRTYPE) {	
		if (adrtype == CAddressData::AddressType::AT_SHIPPING) {
			return  "Lieferadr.";
		}
		if (adrtype == CAddressData::AddressType::AT_INVOICE) {
			return  "Rechnungsadr.";
		}
	}
	if (name ==  DN_KUNDENNR) return Getkundennr();
	if (name ==  DN_EMAIL) return Getemail();
	if (name ==  DN_FAX) return Getfax();	
	if (name ==  DN_FIRMA) return Getfirma();	
	if (name ==  DN_LKZ) return GetLKZ();	
	if (name ==  DN_NAME)	return Getname();	
	if (name ==  DN_ORT) return Getort();	
	if (name ==  DN_PLZ) return GetPLZ();	
	if (name ==  DN_STRASSE) return Getstrasse();	
	if (name ==  DN_TEL) return Gettel();	
	if (name ==  DN_VORNAME) return Getvorname();	
	if (name ==  DN_ZUSATZ) return Getzusatz();
	if (name ==  DN_ANMERKUNG) return Getanmerkung();	
	if (name ==  DN_ANREDE) return Getanrede();	
	else { // Benutzerdefinierte Felder suchen
		POSITION p = extra_attrib_data.GetHeadPosition();
		while (p) {
			CCatAttribData *ad = extra_attrib_data.GetAt(p);
			if (ad->np->name == name) return ad->GetValue();
			extra_attrib_data.GetNext(p);
		}
	}
	return "na"; // nichts gefunden
}


void CAddressData::SetDatabyDBName(CString name, CString val) {

	if (name ==  CN_KUNDENID) setIdNr(val); 
	else if (name ==  CN_ANMERKUNG) Setanmerkung(val);
	else if (name ==  CN_ANREDE) Setanrede(val);
	else if (name ==  CN_EMAIL) Setemail(val);
	else if (name ==  CN_FAX) Setfax(val);
	else if (name ==  CN_FIRMA) Setfirma(val);
	else if (name ==  CN_LASTMODI) ;
	else if (name ==  CN_LKZ) SetLKZ(val);
	else if (name ==  CN_NAME) Setname(val);
	else if (name ==  CN_ORT) Setort(val);
	else if (name ==  CN_PLZ) SetPLZ(val);
	else if (name ==  CN_STRASSE) Setstrasse(val);
	else if (name ==  CN_TEL) Settel(val);
	else if (name ==  CN_VORNAME) Setvorname(val);
	else if (name ==  CN_ZUSATZ) Setzusatz(val);
	else if (name ==  CN_ADRTYPE) SetAdrType(atoi(val));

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
// Rückgabe True, wenn Column mit Value gefunden wird
BOOL CAddressData::TestDataByDBName(CString col, CString val) {
	if (col ==  CN_KUNDENID) return (val == (CString)GetIdNr());
	else if (col ==  CN_ANMERKUNG) return (val == anmerkung);
	else if (col ==  CN_ANREDE) return (val == anrede);
	else if (col ==  CN_EMAIL) return (val == email);
	else if (col ==  CN_FAX) return (val == fax);
	else if (col ==  CN_FIRMA) return (val == firma);
	else if (col ==  CN_LKZ) return (val == LKZ);
	else if (col ==  CN_NAME) return (val == name);
	else if (col ==  CN_ORT) return (val == ort);
	else if (col ==  CN_PLZ) return (val == PLZ);
	else if (col ==  CN_STRASSE)return (val == strasse);
	else if (col ==  CN_TEL) return (val == tel);
	else if (col ==  CN_VORNAME) return (val == vorname);
	else if (col ==  CN_ZUSATZ) return (val == zusatz);
	return FALSE;
}

CCatAttribData* CAddressData::GetAttribDataByName(CString name)
{
	if (!name.GetLength()) return NULL;

	POSITION p = extra_attrib_data.GetHeadPosition();
	while (p) {
		CCatAttribData *ad = extra_attrib_data.GetAt(p);
		if (ad->np->name == name) return ad;
		extra_attrib_data.GetNext(p);
	}
	return NULL;
}


/////////////////////////////////////////////////////////////////////
// CUserData

IMPLEMENT_SERIAL( CUserData, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CString CUserData::Tablename = "USR";

CUserData::CUserData() {

	isineditmode  = FALSE;

	//Standardwerte
//	subcatid = -1;
	setHaendlerId("-1");
	subcatids.Add(-1);

	// Benutzerdefinierte Felder UserData
    POSITION a = CUserData::extra_attrib_name.GetHeadPosition();
	while (a) {  // erstes CUserData holen
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(a);
		if(an->datatype < CCatAttribName::BDD_MAX) {
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an;
			extra_attrib_data.AddTail(ad);
		}
		CUserData::extra_attrib_name.GetNext(a);
	}
	lastorder = CTime(0);
	lastmodi = CTime::GetCurrentTime();
	noorders = 0;
	cttype = CT_NORMAL; 
}

CUserData::CUserData(CString strUserID, CUserData* pFrom) {
	ASSERT(pFrom && strUserID.GetLength());

	setIdNr(strUserID);

	setHaendlerId(pFrom->GetHaendlerId());
	subcatids.Add(pFrom->subcatids[0]);


	/* Standard-Felder kopieren */ 
	absumme2		= pFrom->absumme2; /**/
	anmerkung		= pFrom->Getanmerkung();
	anrede			= pFrom->Getanrede();
    browser			= pFrom->Getbrowser();
	BLZ				= pFrom->GetBLZ();
	client			= pFrom->Getclient();
	cttype			= pFrom->cttype; /**/
	email			= pFrom->Getemail();
	/*extra_attribs*/
	fax				= pFrom->Getfax();
	firma			= pFrom->Getfirma();
	generalrabatt	= pFrom->GetgeneralrabattStr();
	/*isineditmode*/
	konto			= pFrom->Getkonto();
	lastmail		= pFrom->lastmail; /**/
	lastmodi		= pFrom->lastmodi; //
	lastorder		= pFrom->lastorder; //
	login			= pFrom->GetLogin();
	LKZ				= pFrom->GetLKZ();
	name			= pFrom->Getname();
	noorders		= pFrom->noorders;
	ort				= pFrom->Getort();
	passwd			= pFrom->GetPasswd();
	preisfaktor		= pFrom->GetpreisfaktorStr();
	PLZ				= pFrom->GetPLZ();
	strasse			= pFrom->Getstrasse();
//	subcatid		= pFrom->GetSubcat();
	tel				= pFrom->Gettel();
	Tablename		= pFrom->Tablename;
	vorname			= pFrom->Getvorname();
	zahlung			= pFrom->Getzahlung();
	zusatz			= pFrom->Getzusatz();

	/* Benutzerdef. Felder kopieren */
	POSITION a = CUserData::extra_attrib_name.GetHeadPosition();
	while (a) {  // erstes CUserData holen
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(a);
		if(an->datatype < CCatAttribName::BDD_MAX) {
			CCatAttribData *ad = new CCatAttribData(an);
			CCatAttribData *oldad = pFrom->GetAttribDataByName(an->name);
			ad->Clone(oldad, NULL);
			//ad->np = an;
			//ad->SetValue(GetUserdefVal(an->name), this);
			extra_attrib_data.AddTail(ad);
		}
		CUserData::extra_attrib_name.GetNext(a);
	}
}

CUserData::~CUserData() {
	if (!pISTOOLDOC->m_shop.dra_user) // nur falls Replizierzng nicht abgeschaltete ist
		new CDelUser(GetIdNr());
}


void CUserData::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		CCatObj::Serialize( ar );

		ar <<  passwd;
		ar <<  login;

		ar <<  anmerkung;
		ar <<  anrede;
		ar <<  vorname;
		ar <<  name;
		ar <<  firma;
		ar <<  BLZ;
		ar <<  konto;
		ar <<  zahlung;
		ar <<  ort;
		ar <<  PLZ;
		ar <<  strasse;
		ar <<  email;
		ar <<  tel;
		ar <<  fax;
		ar <<  browser;
		ar <<  client;
		ar <<  LKZ;	
		ar <<  zusatz;

		ar << 	preisfaktor;
		ar << 	absumme2;
		ar << 	generalrabatt;

		//		ar <<   subcatid;  
		// ENTFERNT IN 2.20
		// ar <<   subcatids[0];

		//Benutzerdefinierte Daten 
		extra_attrib_data.Serialize(ar);
		
		ar << lastmodi;
		ar << lastorder;
		ar << noorders;
		ar << (int) cttype;

		ar << lastmail;

		subcatids.Serialize(ar);
	}
	else
	{
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 103) {		
			CCatObj::Serialize( ar );
		}
		ar >>   passwd;
		ar >>   login;

		ar >>   anmerkung;
		ar >>   anrede;
		ar >>   vorname;
		ar >>   name;
		ar >>   firma;
		ar >>   BLZ;
		ar >>   konto;
		ar >>   zahlung;
		ar >>   ort;
		ar >>   PLZ;
		ar >>   strasse;
		ar >>   email;
		ar >>   tel;
		ar >>   fax;
		ar >>   browser;
		ar >>   client;
		ar >>   LKZ;		
		ar >>   zusatz;		

		ar >>  	preisfaktor;
		ar >>  	absumme2;	
		ar >>  	generalrabatt;

		// unnötige Felder raus
		if (((CIstoolApp*) AfxGetApp())->DocVersion < 145) {
			CString dummy; //
			ar >>  	dummy; // rab_absumme1;
			ar >>  	dummy; // rab_absumme2;
			ar >>  	dummy; // srab1_art;
			ar >>  	dummy; // srab2_art;
			ar >>  	dummy; // srab3_art;
			ar >>  	dummy; // srab4_art;
			ar >>  	dummy; // srab5_art;
			ar >>  	dummy; // srabatt1;
			ar >>  	dummy; // srabatt2;
			ar >>  	dummy; // srabatt3;
			ar >>  	dummy; // srabatt4;
			ar >>  	dummy; // srabatt5;
		}

	    if ((((CIstoolApp*) AfxGetApp())->DocVersion >= 105)
			&& (((CIstoolApp*) AfxGetApp())->DocVersion < 154)){
//			ar >>   subcatid;
			int tmp;
			//ar >>   tmp; subcatids.Add(tmp); // erstes Element belegen
			ar >>   tmp; subcatids[0] = tmp; // erstes Elment belegen
		}

	    if (((CIstoolApp*) AfxGetApp())->DocVersion >= 122) {
	 	    //Benutzerdefinierte Daten 
			extra_attrib_data.Serialize(ar);
		}

	    if (((CIstoolApp*) AfxGetApp())->DocVersion >= 134) {
			ar >> lastmodi;
			ar >> lastorder;
			ar >> noorders;
			int temp;
			ar >> temp;
			cttype = (CustomerType) temp;
		} else {
			lastorder = CTime(0);
			lastmodi = CTime(0);
			noorders = 0;
			cttype = CT_NORMAL; 
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 145) {
			ar >> lastmail; 
		} else {
			lastmail = CTime(0);
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 154) {
			subcatids.Serialize(ar);
		}
	}
}

int CUserData::GetSubcat() { return subcatids[0]; };
CString CUserData::GetPasswd() { return passwd; };
CString CUserData::GetLogin() { return login; };
CString CUserData::Getanmerkung() { return anmerkung; };
CString CUserData::Getanrede() { return anrede;};
CString CUserData::Getvorname() { return vorname; };
CString CUserData::Getname() { return name; };
CString CUserData::Getfirma() { return firma; };
CString CUserData::GetBLZ() { return BLZ; };
CString CUserData::Getkonto() { return konto; };
CString CUserData::Getzahlung() { return  zahlung;};
CString CUserData::Getort() { return ort; };
CString CUserData::GetPLZ() { return PLZ; };
CString CUserData::Getstrasse() { return strasse;};
CString CUserData::Getemail() { return email;};
CString CUserData::Gettel() { return tel;};
CString CUserData::Getfax() { return fax;};
CString CUserData::Getbrowser() { return browser; };
CString CUserData::Getclient() { return client;};
CString CUserData::GetLKZ() { return LKZ;};		
CString CUserData::Getzusatz() { return zusatz; };

//atof und Format sind von Locale abhängig der Wert soll
//jedoch intern immer mit Punkt als Dezimalzeichen gespeichert werden
CString	CUserData::GetgeneralrabattStr() { return generalrabatt;};
float CUserData::Getgeneralrabatt() {
	CString f = generalrabatt;
	f.Replace(".",",");
	return (float) atof(f);
}

// N =  alle Preisangaben zu 0 setzen
CString	CUserData::GetpreisfaktorStr() {
	CString f = preisfaktor;
	if (preisfaktor.IsEmpty()) {
		preisfaktor.Format("%f",1.0);
	}
	f.Replace(".",",");
	if (atof(f) == 0) return "N";
    else return preisfaktor;
};

float CUserData::Getpreisfaktor() {
	if (preisfaktor.IsEmpty()) {
		preisfaktor.Format("%f",1.0);
	}
	CString f = preisfaktor;
	f.Replace(".",",");
	return (float) atof(f);
}


void CUserData::SetSubcat(int scat) {
	if (subcatids.GetCount() == 0) {
		subcatids.Add(scat);
		Modified = CUtil::GetModiTime();
	} else {
		if (subcatids[0]!=scat) {
			Modified = CUtil::GetModiTime();
			subcatids[0]=scat;
		}
	}
};

void CUserData::SetSubcat(CString s) {
	int scat = atoi(s);
	SetSubcat(scat);
}
void CUserData::SetSubcat(CArray <int,int> &scatset) {
	// gleiche  Anzahl
	if (subcatids.GetCount() != scatset.GetCount()) {
		Modified = CUtil::GetModiTime();
		subcatids.Copy(scatset);
		return;
	}
	// gleicher Inhalt
	for (int i=0; i < scatset.GetCount(); ++i) { 
		if (scatset[i] != subcatids[i]) {
			Modified = CUtil::GetModiTime();
			subcatids.Copy(scatset);
			return;
		}
	}
}

void CUserData::SetPasswd(CString p) {
	if ( passwd!=p) {
		Modified = CUtil::GetModiTime();
		passwd=p;
	}
};
void CUserData::SetLogin(CString p) {
	if ( login!=p) {
		Modified = CUtil::GetModiTime();
		login=p; 
	}
};
void CUserData::Setanmerkung(CString x) {
	if ( anmerkung!=x) {
		Modified = CUtil::GetModiTime();
		anmerkung=x; 
	}
};
void CUserData::Setanrede(CString x) {
	if ( anrede!=x) {
		Modified = CUtil::GetModiTime();
		anrede=x; 
	}
};
void CUserData::Setvorname(CString x) { 
	if ( vorname!=x) {
		Modified = CUtil::GetModiTime();
		vorname=x; 
	}
};
void CUserData::Setname(CString x) { 
	if ( name!=x) {
		Modified = CUtil::GetModiTime();
		name=x; 
	}
};
void CUserData::Setfirma(CString x) { 
	if ( firma!=x) {
		Modified = CUtil::GetModiTime();
		firma=x; 
	}
};
void CUserData::SetBLZ(CString x) { 
	if ( BLZ!=x) {
		Modified = CUtil::GetModiTime();
		BLZ=x; 
	}
};
void CUserData::Setkonto(CString x) { 
	if ( konto!=x) {
		Modified = CUtil::GetModiTime();
		konto=x; 
	}
};
void CUserData::Setzahlung(CString x) { 
	if ( zahlung!=x) {
		Modified = CUtil::GetModiTime();
		zahlung=x; 
	}
};
void CUserData::Setort(CString x) {  
	if ( ort!=x) {
		Modified = CUtil::GetModiTime();
		ort=x; 
	}
};
void CUserData::SetPLZ(CString x) {  
	if ( PLZ!=x) {
		Modified = CUtil::GetModiTime();
		PLZ=x; 
	}
};
void CUserData::Setstrasse(CString x) {  
	if ( strasse!=x) {
		Modified = CUtil::GetModiTime();
		strasse=x; 
	}
};
void CUserData::Setemail(CString x) {  
	if ( email!=x) {
		Modified = CUtil::GetModiTime();
		email=x; 
	}
};
void CUserData::Settel(CString x) { 
	if ( tel!=x) {
		Modified = CUtil::GetModiTime();
		tel=x; 
	}
};
void CUserData::Setfax(CString x) { 
	if ( fax!=x) {
		Modified = CUtil::GetModiTime();
		fax=x; 
	}
};
void CUserData::Setbrowser(CString x) {  
	if ( browser!=x) {
		Modified = CUtil::GetModiTime();
		browser=x; 
	}
};
void CUserData::Setclient(CString x) {  
	if ( client!=x) {
		Modified = CUtil::GetModiTime();
		client=x; 
	}
};
void CUserData::SetLKZ(CString x) {  
	if ( LKZ!=x) {
		Modified = CUtil::GetModiTime();
		LKZ=x; 
	}
};
void CUserData::Setzusatz(CString x) { 
	if ( zusatz!=x) {
		Modified = CUtil::GetModiTime();
		zusatz=x; 
	}
};

void CUserData::Setgeneralrabatt(CString s) {  
	if (generalrabatt!=s) {
		Modified = CUtil::GetModiTime();
		generalrabatt= s; 
	}
}
void CUserData::Setgeneralrabatt(float y) {  
	CString x; x.Format("%f",y);
	x.Replace(",",".");
	if (generalrabatt!=x) {
		Modified = CUtil::GetModiTime();
		generalrabatt= x; 
	}
};

void CUserData::Setpreisfaktor(float y) {
	CString x; x.Format("%f",y);
	x.Replace(",",".");
	if (preisfaktor!=x) {
		Modified = CUtil::GetModiTime();
		preisfaktor= x; 
	}
};

void CUserData::Setpreisfaktor(CString s) {
	if (preisfaktor!=s) {
		Modified = CUtil::GetModiTime();
		preisfaktor= s; 
	}
};


void CUserData::SetCType(int t) {
	if (cttype != (CustomerType) t) {
		Modified = CUtil::GetModiTime();
		cttype = (CustomerType) t; 
	}
};


BOOL CUserData::IsNewerOnline(CUserDataList &l) {
	POSITION p = l.GetHeadPosition();
	CUserData *u;
	BOOL found = FALSE;
	while (p) {
		u = l.GetAt(p);
		if (u->cttype == CUserData::CustomerType::CT_ONLINE) {
			found = TRUE;
			break;
		}
		l.GetNext(p);
	}
	if (found) {
		if (lastmodi > u->lastmodi) return TRUE;
		else return FALSE; //neuer Einträge vorhanden
	}
	else return TRUE; //keine OnlineKunden gefunden
}

CUserData *CUserData::isineditmode = NULL;

BOOL CUserData::CreateOnline(CString line) {
	int p=0;
	int cnt = 0;
	CString token,type;

	if (! ((line[0] == 'J') || (line[0] == 'Y')) ) return FALSE;


	if (line[0] == 'Y')
	line = "J," + CUtil::xdecrypt(line.Right(line.GetLength() - 2),CUtil::GetOldLicenseKey(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey));


	while (p != -1) {
		token=CUtil::GetToken(line,",",p);
		if (cnt == 0) {
			type = token;
		}
		if (cnt == 1) {
			//sessionid = token;
		}
		if (cnt == 2) {
			client = token;
		}
		if (cnt == 3) {
			time_t ltime = atoi(token);
			lastmodi = ltime;
			Created = ltime;
		}
		if (cnt == 4) {
			browser = token;
		}
		if (cnt == 5) {
			anrede = token;
		}
		if (cnt == 6) {
			vorname = token;
		}
		if (cnt == 7) {
			name = token;
		}
		if (cnt == 8) {
			firma = token;
		}
		if (cnt == 9) {
			strasse = token;
		}
		if (cnt == 10) {
			PLZ = token;
		}
		if (cnt == 11) {
			ort = token;
		}
		if (cnt == 12) {
			email = token;
		}
		if (cnt == 13) {
			tel = token;
		}
		if (cnt == 14) {
			fax = token;
		}
		if (cnt == 15) {
			zahlung = token;
		}
		if (cnt == 16) {
			LKZ = token;
		}
		if (cnt == 17) {
			login = token;
		}
		if (cnt == 18) {
			passwd = token;
		}
		if (cnt == 19) {
			setHaendlerId(token);
		}
		if (cnt == 20) {
			SetSubcat(atoi(token));
		}
		if (cnt == 21) { //Kundennummmer
			setIdNr(token);
		}

		if (cnt == 22) { // neu: 2.50 Beta 2: Benutzertyp
			SetCType(atoi(token));
		}

		if (cnt == 23) {
			BLZ = token;
		}
		if (cnt == 24) {
			konto = token;
		}
		int k = 25; //variables offset
		POSITION b = extra_attrib_data.GetHeadPosition();
		while (b) {
			CCatAttribData *an = extra_attrib_data.GetAt(b);
			if (cnt == k)
				an->SetValue(token,this);
			extra_attrib_data.GetNext(b);
			++k;
		}
		++cnt;		
	}
	return TRUE;
}

void CUserData::UpdateUserOnline(CString line, CUserDataList &l) {
	int p=0;
	int cnt = 0;
	CString token,type;

	if (! ((line[0] == 'K') || (line[0] == 'Z')) ) return;

	if (line[0] == 'Z')
		line = "K," + CUtil::xdecrypt(line.Right(line.GetLength() - 2),CUtil::GetOldLicenseKey(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey));


	CUserData *u = new CUserData(); //temporäres Objekt

    while (p != -1) {
		token=CUtil::GetToken(line,",",p);
		if (cnt == 0) {
			type = token;
		}
		if (cnt == 1) {
			//sessionid = token;
		}
		if (cnt == 2) {
			u->client = token;
		}
		if (cnt == 3) {
			//time_t ltime = atoi(token);
			//u->lastmodi = ltime;
		}
		if (cnt == 4) {
			u->browser = token;
		}
		if (cnt == 5) {
			u->anrede = token;
		}
		if (cnt == 6) {
			u->vorname = token;
		}
		if (cnt == 7) {
			u->name = token;
		}
		if (cnt == 8) {
			u->firma = token;
		}
		if (cnt == 9) {
			u->strasse = token;
		}
		if (cnt == 10) {
			u->PLZ = token;
		}
		if (cnt == 11) {
			u->ort = token;
		}
		if (cnt == 12) {
			u->email = token;
		}
		if (cnt == 13) {
			u->tel = token;
		}
		if (cnt == 14) {
			u->fax = token;
		}
		if (cnt == 15) {
			u->zahlung = token;
		}
		if (cnt == 16) {
			u->LKZ = token;
		}
		if (cnt == 17) {
			u->login = token;
		}
		if (cnt == 18) {
			u->passwd = token;
		}
		if (cnt == 19) {
			u->setHaendlerId(token);
		}
		if (cnt == 20) {
			u->SetSubcat(atoi(token));
		}
		if (cnt == 21) { //Kundennummmer
			u->setIdNr(token);
		}
		if (cnt == 22) {
			u->BLZ = token;
		}
		if (cnt == 23) {
			u->konto = token;
		}
		int k = 24; //variables offset
		POSITION b = u->extra_attrib_data.GetHeadPosition();
		while (b) {
			CCatAttribData *an = u->extra_attrib_data.GetAt(b);
			if (cnt == k)
				an->SetValue(token,u);
			u->extra_attrib_data.GetNext(b);
			++k;
		}
		++cnt;
	}

	POSITION pos = l.GetHeadPosition();
	CUserData *f;
	BOOL found = FALSE;
	while (pos) {
		f = l.GetAt(pos);
 		if ((CString) f->GetIdNr() == (CString) u->GetIdNr()) {
			found = TRUE;
			break;
		}
		l.GetNext(pos);
	}
	if (found) { //Werte kopieren, wenn Wert nicht leer
		if (!u->client.IsEmpty()) f->client  = u->client ;
		if (!u->browser.IsEmpty()) f->browser = u->browser ;
		if (!u->anrede.IsEmpty()) f->Setanrede(u->anrede) ;
		if (!u->vorname.IsEmpty()) f->Setvorname(u->vorname) ;
		if (!u->name.IsEmpty()) f->Setname(u->name) ;
		if (!u->firma.IsEmpty()) f->Setfirma(u->firma) ;
		if (!u->strasse.IsEmpty()) f->Setstrasse(u->strasse) ;
		if (!u->PLZ.IsEmpty()) f->SetPLZ(u->PLZ) ;
		if (!u->ort.IsEmpty()) f->Setort(u->ort) ;
		if (!u->email.IsEmpty()) f->Setemail(u->email) ;
		if (!u->tel.IsEmpty()) f->Settel(u->tel) ; ;
		if (!u->fax.IsEmpty()) f->Setfax(u->fax) ;
		if (!u->zahlung.IsEmpty()) f->Setzahlung(u->zahlung) ;
		if (!u->LKZ.IsEmpty()) f->SetLKZ(u->LKZ);
		if (!u->login.IsEmpty()) f->SetLogin(u->login) ;
		if (!u->passwd.IsEmpty()) f->SetPasswd(u->passwd) ;
		if (!u->BLZ.IsEmpty()) f->SetBLZ(u->BLZ) ;
		if (!u->konto.IsEmpty()) f->Setkonto(u->konto) ;
		POSITION up = u->extra_attrib_data.GetHeadPosition();
		POSITION fp = f->extra_attrib_data.GetHeadPosition();
		while (up) {
			CCatAttribData *anu = u->extra_attrib_data.GetAt(up);
			CCatAttribData *anf = f->extra_attrib_data.GetAt(fp);
			if (!anu->GetValue().IsEmpty()) 
				anf->SetValue(anu->GetValue(),f);
			u->extra_attrib_data.GetNext(up);
			f->extra_attrib_data.GetNext(fp);
		}
		f->lastmodi.GetCurrentTime();
	}
	// delete u;
	// Objekt nicht in der DB löschen
}

CCatAttribNameList CUserData::extra_attrib_name;



// Funktion wird nach der Serialisierung aufgerufen
void CUserData::AddStandardAttribNames() {
	/* Attribute eintragen */
	CCatAttribName* pan;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_CTTYPE;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 0;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_KUNDENID;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 1;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ANMERKUNG;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 2;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ANREDE;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 3;
	pan->sorttype = dtSTRING;


	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_PLZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 4;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ORT;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 5;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_PREISFAKTOR;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 6;
	pan->sorttype = dtDEC;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_STRASSE;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 7;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_BLZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 8;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_EMAIL;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 9;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_GENERALRABATT;
	pan->datatype = CCatAttribName::INT_INT;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 10;
	pan->sorttype = dtDEC;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_LASTMODI;
	pan->datatype = CCatAttribName::INT_DATE;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 11;
	pan->sorttype = dtDATETIME;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_LASTORDER;
	pan->datatype = CCatAttribName::INT_DATE;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 12;
	pan->sorttype = dtDATETIME;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_LASTMAIL;
	pan->datatype = CCatAttribName::INT_DATE;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 13;
	pan->sorttype = dtDATETIME;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_LKZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 14;
	pan->sorttype = dtSTRING;


	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_LOGIN;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 15;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_KONTO;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible =  FALSE;
	pan->size = 80;
	pan->order = 16;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_HAENDLER;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 17;
	pan->sorttype = dtINT;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_NAME;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 18;
	pan->sorttype = dtSTRING;


	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_SUBCATID;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 19;
	pan->sorttype = dtINT;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_TEL;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 20;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_VORNAME;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->order = 21;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ZAHLUNG;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 22;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_ZUSATZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 23;
	pan->sorttype = dtSTRING;

}

// Funktion wird nach der Serialisierung aufgerufen
void CUserData::AddStandardAttribNames2() {
	/* Attribute eintragen */
	CCatAttribName* pan;

	pan = new CCatAttribName();
	CUserData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_FIRMA;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = FALSE;
	pan->size = 80;
	pan->order = 23;
	pan->sorttype = dtSTRING;

}

__time64_t CUserData::GetDataTimeValuebyName(CString name) {
	if (name ==  DN_LASTMODI) return lastmodi.GetTime();
	if (name ==  DN_LASTORDER) return lastorder.GetTime();	
	return 0;
}

BOOL CUserData::MatchDatabyDBName(CString strSearch, CStringList *pFields, BOOL bCaseSensitive, BOOL bTeilwort, BOOL bMustStartWith) {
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

CString CUserData::GetDatabyDBName(CString name) {
	if (name ==  CN_KUNDENID)  return GetDatabyName(DN_KUNDENID);
	if (name ==  CN_CTYPE) return GetDatabyName(DN_CTTYPE);
	if (name ==  CN_EMAIL) return GetDatabyName(DN_EMAIL);
	if (name ==  CN_FAX) return GetDatabyName(DN_FAX);
	if (name ==  CN_FIRMA) return GetDatabyName(DN_FIRMA);
	if (name ==  CN_GENERALRABATT) return GetDatabyName(DN_GENERALRABATT);
	if (name ==  CN_LASTMODI) return GetDatabyName(DN_LASTMODI);
	// gibts scheinbar noch nicht...
	//if (name ==  CN_LASTORDER) return GetDatabyName(DN_LASTORDER);
	//if (name ==  CN_LASTMAIL) return GetDatabyName(DN_LASTMAIL);
	if (name ==  CN_LKZ) return GetDatabyName(DN_LKZ);
	if (name ==  CN_LOGIN) return GetDatabyName(DN_LOGIN);
	if (name ==  CN_KONTO) return GetDatabyName(DN_KONTO);
	if (name ==  CN_HAENDLER) return GetDatabyName(DN_HAENDLER);
	if (name ==  CN_NAME) return GetDatabyName(DN_NAME);
	if (name ==  CN_ORT) return GetDatabyName(DN_ORT);
	if (name ==  CN_PASSWD) return GetDatabyName(DN_PASSWD);
	if (name ==  CN_PLZ) return GetDatabyName(DN_PLZ);
	if (name ==  CN_PREISFAKTOR) return GetDatabyName(DN_PREISFAKTOR);
	if (name ==  CN_STRASSE) return GetDatabyName(DN_STRASSE);
	if (name ==  CN_SUBCATID) return GetDatabyName(DN_SUBCATID);
	if (name ==  CN_TEL) return GetDatabyName(DN_TEL);
	if (name ==  CN_VORNAME) return GetDatabyName(DN_VORNAME);
	if (name ==  CN_ZAHLUNG) return GetDatabyName(DN_ZAHLUNG);
	if (name ==  CN_ZUSATZ) return GetDatabyName(DN_ZUSATZ);
	if (name ==  CN_ANMERKUNG) return GetDatabyName(DN_ANMERKUNG);
	if (name ==  CN_ANREDE) return GetDatabyName(DN_ANREDE);
	if (name ==  CN_BLZ) return GetDatabyName(DN_BLZ);
	else { // Benutzerdefinierte Felder suchen
		POSITION p = extra_attrib_data.GetHeadPosition();
		while (p) {
			CCatAttribData *ad = extra_attrib_data.GetAt(p);
			if (ad->np->name == name) return ad->GetValue();
			extra_attrib_data.GetNext(p);
		}
	}
	return "na"; // nichts gefunden
}

CString CUserData::GetDatabyName(CString name) {
	if (name ==  DN_KUNDENID)  return GetIdNr();	
	if (name ==  DN_CTTYPE) {	
		if (cttype == CUserData::CustomerType::CT_ONLINE) {
			return  "Online";
		}
		if (cttype == CUserData::CustomerType::CT_NORMAL) {
			return  "Eintrag";
		}
		if (cttype == CUserData::CustomerType::CT_ADMIN) {
			return  "Admin";
		}
		if (cttype == CUserData::CustomerType::CT_PROXY) {
			return  "Vertreter";
		}
	}
	if (name ==  DN_EMAIL) return Getemail();
	if (name ==  DN_FAX) return Getfax();	
	if (name ==  DN_FIRMA) return Getfirma();	
	if (name ==  DN_GENERALRABATT) return GetgeneralrabattStr();	
	if (name ==  DN_LASTMODI) return lastmodi.Format("%d.%m.%y %X");	
	if (name ==  DN_LASTORDER) return lastorder.Format("%d.%m.%y %X");
	if (name ==  DN_LASTMAIL) return lastmail.Format("%d.%m.%y %X");	
	if (name ==  DN_LKZ) return GetLKZ();	
	if (name ==  DN_LOGIN) return GetLogin();	
	if (name ==  DN_KONTO) return Getkonto();	
	if (name ==  DN_HAENDLER) return GetHaendlerId();	
	if (name ==  DN_NAME)	return Getname();	
	if (name ==  DN_ORT) return Getort();	
	if (name ==  DN_PASSWD) return GetPasswd();	
	if (name ==  DN_ORT) return Getort();	
	if (name ==  DN_PLZ) return GetPLZ();	
	if (name ==  DN_PREISFAKTOR) return GetpreisfaktorStr();	
	if (name ==  DN_STRASSE) return Getstrasse();	
	if (name ==  DN_SUBCATID) {
				CString t;
				t.Format("%d",GetSubcat());
				return t;
	}
	if (name ==  DN_TEL) return Gettel();	
	if (name ==  DN_VORNAME) return Getvorname();	
	if (name ==  DN_ZAHLUNG) return Getzahlung();	
	if (name ==  DN_ZUSATZ) return Getzusatz();
	if (name ==  DN_ANMERKUNG) return Getanmerkung();	
	if (name ==  DN_ANREDE) return Getanrede();	
	if (name ==  DN_BLZ) return GetBLZ();		
	else { // Benutzerdefinierte Felder suchen
		POSITION p = extra_attrib_data.GetHeadPosition();
		while (p) {
			CCatAttribData *ad = extra_attrib_data.GetAt(p);
			if (ad->np->name == name) return ad->GetValue();
			extra_attrib_data.GetNext(p);
		}
	}
	return "na"; // nichts gefunden
}


void CUserData::SetDatabyDBName(CString name, CString val) {

	if (name ==  CN_KUNDENID) setIdNr(val); 
	else if (name ==  CN_ANMERKUNG) Setanmerkung(val);
	else if (name ==  CN_ANREDE) Setanrede(val);
	else if (name ==  CN_BLZ) SetBLZ(val);
	else if (name ==  CN_EMAIL) Setemail(val);
	else if (name ==  CN_FAX) Setfax(val);
	else if (name ==  CN_FIRMA) Setfirma(val);
	else if (name ==  CN_GENERALRABATT) Setgeneralrabatt(val);
	else if (name ==  CN_LASTMODI) ;
	else if (name ==  CN_LKZ) SetLKZ(val);
	else if (name ==  CN_LOGIN) SetLogin(val);
	else if (name ==  CN_KONTO) Setkonto(val);
	else if (name ==  CN_HAENDLER) setHaendlerId(val);
	else if (name ==  CN_NAME) Setname(val);
	else if (name ==  CN_ORT) Setort(val);
	else if (name ==  CN_PASSWD) SetPasswd(val);
	else if (name ==  CN_PLZ) SetPLZ(val);
	else if (name ==  CN_PREISFAKTOR) Setpreisfaktor(val);
	else if (name ==  CN_STRASSE) Setstrasse(val);
	else if (name ==  CN_SUBCATID) SetSubcat(val);
	else if (name ==  CN_TEL) Settel(val);
	else if (name ==  CN_VORNAME) Setvorname(val);
	else if (name ==  CN_ZAHLUNG) Setzahlung(val);
	else if (name ==  CN_ZUSATZ) Setzusatz(val);
	else if (name ==  CN_CTYPE) SetCType(atoi(val));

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
// Rückgabe True, wenn Column mit Value gefunden wird
BOOL CUserData::TestDataByDBName(CString col, CString val) {
	val = CUtil::UTF8toANSI(val); //Umlaute nach Ansi
	if (col ==  CN_KUNDENID) return (val == (CString)GetIdNr());
	else if (col ==  CN_LOGIN) return (val.MakeLower() == login.MakeLower()); // muss auch im WC case insensitive sein
	else if (col ==  CN_ANMERKUNG) return (val == anmerkung);
	else if (col ==  CN_ANREDE) return (val == anrede);
	else if (col ==  CN_BLZ) return (val == BLZ);
	else if (col ==  CN_EMAIL) return (val.MakeLower() == email.MakeLower());  // muss auch im WC case insensitive sein
	else if (col ==  CN_FAX) return (val == fax);
	else if (col ==  CN_FIRMA) return (val == firma);
	else if (col ==  CN_GENERALRABATT) return (val == generalrabatt);
	else if (col ==  CN_LKZ) return (val == LKZ);
	else if (col ==  CN_KONTO) return (val == konto);
	else if (col ==  CN_HAENDLER) return (val == (CString) GetHaendlerId());
	else if (col ==  CN_NAME) return (val == name);
	else if (col ==  CN_ORT) return (val == ort);
	else if (col ==  CN_PASSWD) return (val == passwd);
	else if (col ==  CN_PLZ) return (val == PLZ);
	else if (col ==  CN_PREISFAKTOR) return (val == preisfaktor);
	else if (col ==  CN_STRASSE)return (val == strasse);
	else if (col ==  CN_SUBCATID) return (val == subcatids[0]); // Mehrere Subkataloge Hier (noch) nicht möglich
	else if (col ==  CN_TEL) return (val == tel);
	else if (col ==  CN_VORNAME) return (val == vorname);
	else if (col ==  CN_ZAHLUNG) return (val == zahlung);
	else if (col ==  CN_ZUSATZ) return (val == zusatz);
	return FALSE;
}


//////////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CHaendlerAufschlag, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CHaendlerAufschlag::CHaendlerAufschlag() {
	Modified = CTime(0);
	AufschlagId = -1;
}

CHaendlerAufschlag::~CHaendlerAufschlag() {
	new CDelHaendlerAufschlag(AufschlagId,HaendlerId);
}

void CHaendlerAufschlag::Serialize( CArchive& ar )
{
	if( ar.IsStoring() ) {
		ar << AufschlagId;
	} else {
		ar >> AufschlagId;
	}
}

BOOL CHaendlerAufschlag::isModified(CTime time) {
	if (time <= Modified) 
		return true;
	else return false;
}

void CHaendlerAufschlag::setModified() {
	Modified = CUtil::GetModiTime();
}


void CHaendlerAufschlag::SetAufschlagId(int i) {
	if (i != AufschlagId) {
		Modified = CUtil::GetModiTime();
		AufschlagId = i;
	}
}



IMPLEMENT_SERIAL(CHaendlerData, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CString CHaendlerData::Tablename = "MERCH";
CCatAttribNameList CHaendlerData::extra_attrib_name;

CHaendlerData::CHaendlerData() {
	notstored = FALSE;
	standard = "";
	Modified = CTime(0);
	subcatids.Add(-1);
	m_zahlungsk_immer_anz = 0;
	m_ust_immer_anz = 0;
	m_ust_netto_preise = 0;
	m_minderk_immer_anz = 0;
	m_rabatt_immer_anz = 0;
	m_versandk_immer_anz = 0;
	m_RabattSatz = 0;
	m_RabattAb.SetCurrency(0,0);   
	m_VersandKBetrag.SetCurrency(0,0);
	m_VersandKBis.SetCurrency(100000,0);
	m_MinderKBetrag.SetCurrency(0,0);
	m_MinderKBis.SetCurrency(0,0);

	m_MinderKText  = "Mindermenge" ;
	m_RabattText   = "Rabatt";
	m_VersandKText = "Versandkosten" ;

	// Benutzerdefinierte Felder
    POSITION a = CHaendlerData::extra_attrib_name.GetHeadPosition();
	while (a) {
		CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(a);
		if(an->datatype < CCatAttribName::BDD_MAX) {
			CCatAttribData *ad = new CCatAttribData(an);
			ad->np = an;
			extra_attrib_data.AddTail(ad);
		}
		CHaendlerData::extra_attrib_name.GetNext(a);
	}
}

CHaendlerData::CHaendlerData(CArchive &ar) {
	notstored = FALSE;
	standard = "";
	Modified = CTime(0);
	subcatids.Add(-1);
	m_zahlungsk_immer_anz = 0;
	m_ust_immer_anz = 0;
	m_ust_netto_preise = 0;
	m_minderk_immer_anz = 0;
	m_rabatt_immer_anz = 0;
	m_versandk_immer_anz = 0;
	m_RabattSatz = 0;
	m_RabattAb.SetCurrency(0,0);   
	m_VersandKBetrag.SetCurrency(0,0);
	m_VersandKBis.SetCurrency(0,0);
	m_MinderKBetrag.SetCurrency(0,0);
	m_MinderKBis.SetCurrency(0,0);

	m_MinderKText  = "Mindermenge" ;
	m_RabattText   = "Rabatt";
	m_VersandKText = "Versandkosten" ;

	this->Serialize(ar);

	//Subkatalog Items mit benutzerdefinierten Feldern vorbelegen
	POSITION d = extra_attrib_data.GetHeadPosition();
	while (d) { 
		CCatAttribData *ad = extra_attrib_data.GetAt(d);
		POSITION n = CHaendlerData::extra_attrib_name.GetHeadPosition();
		while (n) { 
			CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(n);
			if (ad->name == an->name) {
					ad->np=an;
					break;
			}
			CHaendlerData::extra_attrib_name.GetNext(n);
		}
		extra_attrib_data.GetNext(d);
	}
}

CHaendlerData::~CHaendlerData() {
	{	
		// Zahlungsarten löschen
		CHaendlerAufschlag *ha = NULL;
		while (haendleraufschlag.GetCount()) {
			ha = (CHaendlerAufschlag*)haendleraufschlag.RemoveHead();
			ha->HaendlerId = hid; //für CDelHaendlerAufschlag
			delete ha;
		}
	}
	new CDelHaendler(hid);
}

void CHaendlerData::SetDatabyDBName(CString name, CString val) {
	// Zunächst alle floats / Währungen anpassen
	if ((name == CN_MERCH_RSATZ) || (name == CN_MERCH_RAB) || (name == CN_MERCH_VKBET) || 
		(name == CN_MERCH_VKBIS) || (name == CN_MERCH_MKBET) || (name == CN_MERCH_MKBIS)) {
		val.Replace('.',',');
	}

	if (name == CN_MERCH_EMAIL) Sethemail(val);
	else if (name == CN_MERCH_EMAILREPLY) Sethemailreply(val);
	else if (name == CN_MERCH_MERCH_ACK) Sethhaendler_ack(val);
	else if (name == CN_MERCH_EMAIL2) Sethemail2(val);
	else if (name == CN_MERCH_MERCH_ACK2) Sethhaendler_ack2(val);
	else if (name == CN_MERCH_FORMEMAIL) Sethformemail(val);
	else if (name == CN_MERCH_ID) Sethid(val);
	else if (name == CN_MERCH_CUST_ACK) Sethkunde_ack(val);
	else if (name == CN_MERCH_LOGO) Sethlogo(val);
	else if (name == CN_MERCH_NAME) Sethname(val);
	else if (name == CN_MERCH_URL) Sethurl_hp(val);
	else if (name == CN_MERCH_ZUSATZ) Sethzusatz(val);
	else if (name == CN_MERCH_CSUBJ) Sethcsubj(val);
	else if (name == CN_MERCH_MSUBJ) Sethmsubj(val);
	else if (name == CN_MERCH_STANDARD) Setstandard(val);
	else if (name == CN_MERCH_SUBC) {
		// Format für val: s1[:s2[:s2...]]
		CArray<int,int> subcats;
		int pos = 0;
		CString curval = val.Tokenize(":", pos);
		while (curval.GetLength()) {
			subcats.Add(atoi(curval));
			curval = val.Tokenize(":", pos);
		}
		SetSubcat(subcats);
	}
	else if (name == CN_MERCH_RIANZ) Setrabatt_immer_anz(atoi(val));
	else if (name == CN_MERCH_RSATZ) SetRabattSatz((float)atof(val));
	else if (name == CN_MERCH_RTEXT) SetRabattText(val);
	else if (name == CN_MERCH_RAB) {
		COleCurrency cur; cur.ParseCurrency(val);
		SetRabattAb(cur);
	}
	else if (name == CN_MERCH_VKIANZ) Setversandk_immer_anz(atoi(val));
	else if (name == CN_MERCH_VKBET) {
		COleCurrency cur; cur.ParseCurrency(val);
		SetVersandKBetrag(cur);
	}
	else if (name == CN_MERCH_VKTEXT) SetVersandKText(val);


	else if (name == CN_MERCH_VKBIS) {
		COleCurrency cur; cur.ParseCurrency(val);
		SetVersandKBis(cur);
	}
	else if (name == CN_MERCH_MKIANZ) Setminderk_immer_anz(atoi(val));
	else if (name == CN_MERCH_MKBET) {
		COleCurrency cur; cur.ParseCurrency(val);
		SetMinderKBetrag(cur);
	}
	else if (name == CN_MERCH_MKTEXT) SetMinderKText(val);
	else if (name == CN_MERCH_MKBIS) {
		COleCurrency cur; cur.ParseCurrency(val);
		SetMinderKBis(cur);
	}
	else if (name == CN_MERCH_DEFUSER) SetDefaultUser(val);
	else if (name == CN_MERCH_ZKIANZ) Setzahlungsk_immer_anz(atoi(val));
	else if (name == CN_MERCH_BDVORL) Setbestelldaten_vorl(val);
	else if (name == CN_MERCH_USTIANZ) Setust_immer_anz(atoi(val));
	else if (name == CN_MERCH_NETTO) Setust_netto_preise(atoi(val));
	else if (name == CN_MERCH_IMPDATEI) Sethimpdatei(val);
	else if (name == CN_MERCH_IMPRESSUM) Sethimpressum(val);
	else if (name == CN_MERCH_PSEUDO_ZAHLARTEN) Setzahlarten(val);
	else {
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
}
// Rückgabe True, wenn Column mit Value gefunden wird
BOOL CHaendlerData::TestDataByDBName(CString col, CString val) {

	if (col == CN_MERCH_EMAIL) return (val == hemail);
	else if (col == CN_MERCH_EMAILREPLY) return (val == hemailreply);
	else if (col == CN_MERCH_MERCH_ACK) return (val == hhaendler_ack.GetFilename());
	else if (col == CN_MERCH_EMAIL2) return (val == hemail2);
	else if (col == CN_MERCH_MERCH_ACK2) return (val == hhaendler_ack2.GetFilename());
	else if (col == CN_MERCH_FORMEMAIL) return (val == hformemail);
	else if (col == CN_MERCH_ID) return (val == hid);
	else if (col == CN_MERCH_CUST_ACK) return (val == hkunde_ack.GetFilename());
	else if (col == CN_MERCH_LOGO) return (val == hlogo.GetFilename());
	else if (col == CN_MERCH_NAME) return (val == hname);
	else if (col == CN_MERCH_URL) return (val == hurl_hp);
	else if (col == CN_MERCH_ZUSATZ) return (val == hzusatz);
	else if (col == CN_MERCH_CSUBJ) return (val == hcsubj);
	else if (col == CN_MERCH_MSUBJ) return (val == hmsubj);
	else if (col == CN_MERCH_STANDARD) return (val == standard);
	//else if (col == CN_MERCH_SUBC) return (val == subcatids);
	else if (col == CN_MERCH_RIANZ) return (val == m_rabatt_immer_anz);
	else if (col == CN_MERCH_RSATZ) {
		CString temp = ""; temp.Format("%f", m_RabattSatz);
		return (val == temp);
	}
	else if (col == CN_MERCH_RTEXT) return (val == m_RabattText);
	else if (col == CN_MERCH_RAB) return (val == m_RabattAb.Format());
	else if (col == CN_MERCH_VKIANZ) return (val == m_versandk_immer_anz);
	else if (col == CN_MERCH_VKBET) return (val == m_VersandKBetrag.Format());
	else if (col == CN_MERCH_VKTEXT) return (val == m_VersandKText);
	else if (col == CN_MERCH_VKBIS) return (val == m_VersandKBis.Format());
	else if (col == CN_MERCH_MKIANZ) return (val == m_minderk_immer_anz);
	else if (col == CN_MERCH_MKBET) return (val == m_MinderKBetrag.Format());
	else if (col == CN_MERCH_MKTEXT) return (val == m_MinderKText);
	else if (col == CN_MERCH_MKBIS) return (val == m_MinderKBis.Format());
	else if (col == CN_MERCH_DEFUSER) return (val == DefaultUser);
	else if (col == CN_MERCH_ZKIANZ) return (val == m_zahlungsk_immer_anz);
	else if (col == CN_MERCH_BDVORL) return (val == m_bestelldaten_vorl.GetFilename());
	else if (col == CN_MERCH_USTIANZ) return (val == m_ust_immer_anz);
	else if (col == CN_MERCH_NETTO) return (val == m_ust_netto_preise);
	else if (col == CN_MERCH_IMPDATEI) return (val == himpdatei.GetFilename());
	else if (col == CN_MERCH_IMPRESSUM) return (val == himpressum);
	//else if (col == CN_MERCH_ZAHLARTEN) return (val == Getzahlarten());

	// Benutzerdef.
	else {
		POSITION p = extra_attrib_data.GetHeadPosition();
		while (p) {
			CCatAttribData *ad = extra_attrib_data.GetAt(p);
			if (ad->np->name == col) return (val == ad->GetValue());
			extra_attrib_data.GetNext(p);
		}
	}

	return FALSE;
}

CString CHaendlerData::GetDatabyName(CString name) {
	if (name == DN_MERCH_EMAIL) return hemail;
	else if (name == DN_MERCH_EMAILREPLY) return hemailreply;
	else if (name == DN_MERCH_MERCH_ACK) return hhaendler_ack.GetFilename();
	else if (name == DN_MERCH_EMAIL2) return hemail2;
	else if (name == DN_MERCH_MERCH_ACK2) return hhaendler_ack2.GetFilename();
	else if (name == DN_MERCH_FORMEMAIL) return hformemail;
	else if (name == DN_MERCH_ID) return hid;
	else if (name == DN_MERCH_CUST_ACK) return hkunde_ack.GetFilename();
	else if (name == DN_MERCH_LOGO) return hlogo.GetFilename();
	else if (name == DN_MERCH_NAME) return hname;
	else if (name == DN_MERCH_URL) return hurl_hp;
	else if (name == DN_MERCH_ZUSATZ) return hzusatz;
	else if (name == DN_MERCH_CSUBJ) return hcsubj;
	else if (name == DN_MERCH_MSUBJ) return hmsubj;
	else if (name == DN_MERCH_STANDARD) return standard;
	//else if (name == DN_MERCH_SUBC) return subcatids;
	else if (name == DN_MERCH_RIANZ) {
		CString tmp = ""; tmp.Format("%d", m_rabatt_immer_anz);
		return tmp;
	}
	else if (name == DN_MERCH_RSATZ) {
		CString temp = ""; temp.Format("%f", m_RabattSatz);
		return temp;
	}
	else if (name == DN_MERCH_RTEXT) return m_RabattText;
	else if (name == DN_MERCH_RAB) return m_RabattAb.Format();
	else if (name == DN_MERCH_VKIANZ) {
		CString tmp = ""; tmp.Format("%d", m_versandk_immer_anz);
		return tmp;
	}
	else if (name == DN_MERCH_VKBET) return m_VersandKBetrag.Format();
	else if (name == DN_MERCH_VKTEXT) return m_VersandKText;
	else if (name == DN_MERCH_VKBIS) return m_VersandKBis.Format();
	else if (name == DN_MERCH_MKIANZ) {
		CString tmp = ""; tmp.Format("%d", m_minderk_immer_anz);
		return tmp;
	}
	else if (name == DN_MERCH_MKBET) return m_MinderKBetrag.Format();
	else if (name == DN_MERCH_MKTEXT) return m_MinderKText;
	else if (name == DN_MERCH_MKBIS) return m_MinderKBis.Format();
	else if (name == DN_MERCH_DEFUSER) return DefaultUser;
	else if (name == DN_MERCH_ZKIANZ) {
		CString tmp = ""; tmp.Format("%d", m_zahlungsk_immer_anz);
		return tmp;
	}
	else if (name == DN_MERCH_BDVORL) return m_bestelldaten_vorl.GetFilename();
	else if (name == DN_MERCH_USTIANZ) {
		CString tmp = ""; tmp.Format("%d", m_ust_immer_anz);
		return tmp;
	}
	else if (name == DN_MERCH_NETTO) {
		CString tmp = ""; tmp.Format("%d", m_ust_netto_preise);
		return tmp;
	}
	else if (name == DN_MERCH_IMPDATEI) return himpdatei.GetFilename();
	else if (name == DN_MERCH_IMPRESSUM) return himpressum;
	//else if (name == DN_MERCH_PSEUDO_ZAHLARTEN) return Getzahlarten;
	
	else { // Benutzerdefinierte Felder suchen
		POSITION p = extra_attrib_data.GetHeadPosition();
		while (p) {
			CCatAttribData *ad = extra_attrib_data.GetAt(p);
			if (ad->np->name == name) return ad->GetValue();
			extra_attrib_data.GetNext(p);
		}
	}
	return "";
}

// Rückgabe Wert des Attributs mit Namen col
CString CHaendlerData::GetDataByDBName(CString col) {
	if (col == CN_MERCH_EMAIL) return hemail;
	else if (col == CN_MERCH_EMAILREPLY) return hemailreply;
	else if (col == CN_MERCH_MERCH_ACK) return hhaendler_ack.GetFilename();
	else if (col == CN_MERCH_EMAIL2) return hemail2;
	else if (col == CN_MERCH_MERCH_ACK2) return hhaendler_ack2.GetFilename();
	else if (col == CN_MERCH_FORMEMAIL) return hformemail;
	else if (col == CN_MERCH_ID) return hid;
	else if (col == CN_MERCH_CUST_ACK) return hkunde_ack.GetFilename();
	else if (col == CN_MERCH_LOGO) return hlogo.GetFilename();
	else if (col == CN_MERCH_NAME) return hname;
	else if (col == CN_MERCH_URL) return hurl_hp;
	else if (col == CN_MERCH_ZUSATZ) return hzusatz;
	else if (col == CN_MERCH_CSUBJ) return hcsubj;
	else if (col == CN_MERCH_MSUBJ) return hmsubj;
	else if (col == CN_MERCH_STANDARD) return standard;
	//else if (col == CN_MERCH_SUBC) return subcatids;
	else if (col == CN_MERCH_RIANZ) {
		CString tmp = ""; tmp.Format("%d", m_rabatt_immer_anz);
		return tmp;
	}
	else if (col == CN_MERCH_RSATZ) {
		CString temp = ""; temp.Format("%f", m_RabattSatz);
		return temp;
	}
	else if (col == CN_MERCH_RTEXT) return m_RabattText;
	else if (col == CN_MERCH_RAB) return m_RabattAb.Format();
	else if (col == CN_MERCH_VKIANZ) {
		CString tmp = ""; tmp.Format("%d", m_versandk_immer_anz);
		return tmp;
	}
	else if (col == CN_MERCH_VKBET) return m_VersandKBetrag.Format();
	else if (col == CN_MERCH_VKTEXT) return m_VersandKText;
	else if (col == CN_MERCH_VKBIS) return m_VersandKBis.Format();
	else if (col == CN_MERCH_MKIANZ) {
		CString tmp = ""; tmp.Format("%d", m_minderk_immer_anz);
		return tmp;
	}
	else if (col == CN_MERCH_MKBET) return m_MinderKBetrag.Format();
	else if (col == CN_MERCH_MKTEXT) return m_MinderKText;
	else if (col == CN_MERCH_MKBIS) return m_MinderKBis.Format();
	else if (col == CN_MERCH_DEFUSER) return DefaultUser;
	else if (col == CN_MERCH_ZKIANZ) {
		CString tmp = ""; tmp.Format("%d", m_zahlungsk_immer_anz);
		return tmp;
	}
	else if (col == CN_MERCH_BDVORL) return m_bestelldaten_vorl.GetFilename();
	else if (col == CN_MERCH_USTIANZ) {
		CString tmp = ""; tmp.Format("%d", m_ust_immer_anz);
		return tmp;
	}
	else if (col == CN_MERCH_NETTO) {
		CString tmp = ""; tmp.Format("%d", m_ust_netto_preise);
		return tmp;
	}
	else if (col == CN_MERCH_IMPDATEI) return himpdatei.GetFilename();
	else if (col == CN_MERCH_IMPRESSUM) return himpressum;
	//else if (col == CN_MERCH_PSEUDO_ZAHLARTEN) return Getzahlarten();
	
	else { // Benutzerdefinierte Felder suchen
		POSITION p = extra_attrib_data.GetHeadPosition();
		while (p) {
			CCatAttribData *ad = extra_attrib_data.GetAt(p);
			if (ad->np->name == col) return ad->GetValue();
			extra_attrib_data.GetNext(p);
		}
	}
	return "";
}

void CHaendlerData::SetDatabyName(CString name, CString val) {
	// Zunächst alle floats / Währungen anpassen
	if ((name == DN_MERCH_RSATZ) || (name == DN_MERCH_RAB) || (name == DN_MERCH_VKBET) || 
		(name == DN_MERCH_VKBIS) || (name == DN_MERCH_MKBET) || (name == DN_MERCH_MKBIS)) {
		val.Replace('.',',');
	}

	if (name == DN_MERCH_EMAIL) Sethemail(val);
	else if (name == DN_MERCH_EMAILREPLY) Sethemailreply(val);
	else if (name == DN_MERCH_MERCH_ACK) Sethhaendler_ack(val);
	else if (name == DN_MERCH_EMAIL2) Sethemail2(val);
	else if (name == DN_MERCH_MERCH_ACK2) Sethhaendler_ack2(val);
	else if (name == DN_MERCH_FORMEMAIL) Sethformemail(val);
	else if (name == DN_MERCH_ID) Sethid(val);
	else if (name == DN_MERCH_CUST_ACK) Sethkunde_ack(val);
	else if (name == DN_MERCH_LOGO) Sethlogo(val);
	else if (name == DN_MERCH_NAME) Sethname(val);
	else if (name == DN_MERCH_URL) Sethurl_hp(val);
	else if (name == DN_MERCH_ZUSATZ) Sethzusatz(val);
	else if (name == DN_MERCH_CSUBJ) Sethcsubj(val);
	else if (name == DN_MERCH_MSUBJ) Sethmsubj(val);
	else if (name == DN_MERCH_STANDARD) Setstandard(val);
	else if (name == DN_MERCH_SUBC) {
		// Format für val: s1[:s2[:s2...]]
		CArray<int,int> subcats;
		int pos = 0;
		CString curval = val.Tokenize(":", pos);
		while (curval.GetLength()) {
			subcats.Add(atoi(curval));
			curval = val.Tokenize(":", pos);
		}
		SetSubcat(subcats);
	}
	else if (name == DN_MERCH_RIANZ) Setrabatt_immer_anz(atoi(val));
	else if (name == DN_MERCH_RSATZ) SetRabattSatz((float)atof(val));
	else if (name == DN_MERCH_RTEXT) SetRabattText(val);
	else if (name == DN_MERCH_RAB) {
		COleCurrency cur; cur.ParseCurrency(val);
		SetRabattAb(cur);
	}
	else if (name == DN_MERCH_VKIANZ) Setversandk_immer_anz(atoi(val));
	else if (name == DN_MERCH_VKBET) {
		COleCurrency cur; cur.ParseCurrency(val);
		SetVersandKBetrag(cur);
	}
	else if (name == DN_MERCH_VKTEXT) SetVersandKText(val);


	else if (name == DN_MERCH_VKBIS) {
		COleCurrency cur; cur.ParseCurrency(val);
		SetVersandKBis(cur);
	}
	else if (name == DN_MERCH_MKIANZ) Setminderk_immer_anz(atoi(val));
	else if (name == DN_MERCH_MKBET) {
		COleCurrency cur; cur.ParseCurrency(val);
		SetMinderKBetrag(cur);
	}
	else if (name == DN_MERCH_MKTEXT) SetMinderKText(val);
	else if (name == DN_MERCH_MKBIS) {
		COleCurrency cur; cur.ParseCurrency(val);
		SetMinderKBis(cur);
	}
	else if (name == DN_MERCH_DEFUSER) SetDefaultUser(val);
	else if (name == DN_MERCH_ZKIANZ) Setzahlungsk_immer_anz(atoi(val));
	else if (name == DN_MERCH_BDVORL) Setbestelldaten_vorl(val);
	else if (name == DN_MERCH_USTIANZ) Setust_immer_anz(atoi(val));
	else if (name == DN_MERCH_NETTO) Setust_netto_preise(atoi(val));
	else if (name == DN_MERCH_IMPDATEI) Sethimpdatei(val);
	else if (name == DN_MERCH_IMPRESSUM) Sethimpressum(val);
	else if (name == DN_MERCH_IMPRESSUM) Setzahlarten(val);
	else {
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
}

CString CHaendlerData::GetDBColnameByName(CString name) {
	if (name == DN_MERCH_EMAIL) return CN_MERCH_EMAIL;
	if (name == DN_MERCH_EMAILREPLY) return CN_MERCH_EMAILREPLY;
	if (name == DN_MERCH_MERCH_ACK) return CN_MERCH_MERCH_ACK;
	if (name == DN_MERCH_EMAIL2) return CN_MERCH_EMAIL2;
	if (name == DN_MERCH_MERCH_ACK2) return CN_MERCH_MERCH_ACK2;
	if (name == DN_MERCH_FORMEMAIL) return CN_MERCH_FORMEMAIL;
	if (name == DN_MERCH_ID) return CN_MERCH_ID;
	if (name == DN_MERCH_CUST_ACK) return CN_MERCH_CUST_ACK;
	if (name == DN_MERCH_LOGO) return CN_MERCH_LOGO;
	if (name == DN_MERCH_NAME) return CN_MERCH_NAME;
	if (name == DN_MERCH_URL) return CN_MERCH_URL;
	if (name == DN_MERCH_ZUSATZ) return CN_MERCH_ZUSATZ;
	if (name == DN_MERCH_CSUBJ) return CN_MERCH_CSUBJ;
	if (name == DN_MERCH_MSUBJ) return CN_MERCH_MSUBJ;
	if (name == DN_MERCH_STANDARD) return CN_MERCH_STANDARD;
	if (name == DN_MERCH_SUBC) return CN_MERCH_SUBC;
	if (name == DN_MERCH_RIANZ) return CN_MERCH_RIANZ;
	if (name == DN_MERCH_RSATZ) return CN_MERCH_RSATZ;
	if (name == DN_MERCH_RTEXT) return CN_MERCH_RTEXT;
	if (name == DN_MERCH_RAB) return CN_MERCH_RAB;
	if (name == DN_MERCH_VKIANZ) return CN_MERCH_VKIANZ;
	if (name == DN_MERCH_VKBET) return CN_MERCH_VKBET;
	if (name == DN_MERCH_VKTEXT) return CN_MERCH_VKTEXT;
	if (name == DN_MERCH_VKBIS) return CN_MERCH_VKBIS;
	if (name == DN_MERCH_MKIANZ) return CN_MERCH_MKIANZ;
	if (name == DN_MERCH_MKBET) return CN_MERCH_MKBET;
	if (name == DN_MERCH_MKTEXT) return CN_MERCH_MKTEXT;
	if (name == DN_MERCH_MKBIS) return CN_MERCH_MKBIS;
	if (name == DN_MERCH_DEFUSER) return CN_MERCH_DEFUSER;
	if (name == DN_MERCH_ZKIANZ) return CN_MERCH_ZKIANZ;
	if (name == DN_MERCH_BDVORL) return CN_MERCH_BDVORL;
	if (name == DN_MERCH_USTIANZ) return CN_MERCH_USTIANZ;
	if (name == DN_MERCH_NETTO) return CN_MERCH_NETTO;
	if (name == DN_MERCH_IMPDATEI) return CN_MERCH_IMPDATEI;
	if (name == DN_MERCH_IMPRESSUM) return CN_MERCH_IMPRESSUM;
	if (name == DN_MERCH_PSEUDO_ZAHLARTEN) return CN_MERCH_PSEUDO_ZAHLARTEN;
	
	//else { // Benutzerdefinierte Felder suchen
	POSITION p = extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *ad = extra_attrib_name.GetAt(p);
		if (ad->name == name) return name; // Name ist gleich DBName
		extra_attrib_name.GetNext(p);
	}
	return ""; // nichts gefunden
}

void CHaendlerData::Serialize( CArchive& ar )
{
	CString temp;
	if( ar.IsStoring() ) {
		ar << hid;

		ar << hlogo.GetFilename(); 
		ar << hlogo.Modified;

		ar << hkunde_ack.GetFilename(); 
		ar << hkunde_ack.Modified;

		ar << hhaendler_ack.GetFilename(); 
		ar << hhaendler_ack.Modified;

		ar << hname;
		ar << hzusatz;

		ar << hcsubj;
		ar << hmsubj;

		ar << hemail;
		ar << hemailreply;
		ar << hurl_hp;
		ar << standard;
		ar << Modified;

		ar <<  m_rabatt_immer_anz;
		ar <<  m_RabattSatz;
		ar <<  m_RabattText;
		ar <<  m_RabattAb;

		ar <<  m_versandk_immer_anz;
		ar <<  m_VersandKBetrag;
		ar <<  m_VersandKText;
		ar <<  m_VersandKBis;

		ar <<  m_minderk_immer_anz;
		ar <<  m_MinderKBetrag;
		ar <<  m_MinderKText;
		ar <<  m_MinderKBis;
		
		ar <<	m_ust_immer_anz;
		ar <<   m_ust_netto_preise;
		ar <<   m_zahlungsk_immer_anz;

		ar <<   m_bestelldaten_vorl.GetFilename();
		ar <<   m_bestelldaten_vorl.Modified;


		haendleraufschlag.Serialize(ar);

		ar <<   himpressum;
		ar <<   himpdatei.GetFilename();
		ar <<   himpdatei.Modified;
// 2.0.2
		ar <<   hhaendler_ack2.GetFilename(); 
		ar <<   hemail2;
		ar <<   hformemail;

// 2.10
		subcatids.Serialize(ar);
		ar << DefaultUser;

		extra_attrib_data.Serialize(ar);

	} else {
		 ar >> hid;
		 ar >> temp;
		 hlogo.SetFilename(temp);
		 if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			 ar >>  hlogo.Modified;
		 }
		 
		 ar >> temp;
		 hkunde_ack.SetFilename(temp); 
		 if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			 ar >>  hkunde_ack.Modified;
		 }

		 ar >> temp;
		 hhaendler_ack.SetFilename(temp); 
		 if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			 ar >> hhaendler_ack.Modified;
		 }

		 ar >> hname;
		 ar >> hzusatz;

		 ar >> hcsubj;
		 ar >> hmsubj;

		 ar >> hemail;
		 ar >> hemailreply;
		 ar >> hurl_hp;
		 ar >> standard;
		 if (((CIstoolApp*) AfxGetApp())->DocVersion >= 101) {
			 ar >> Modified;
		 }
		 if ( (((CIstoolApp*) AfxGetApp())->DocVersion >= 105)
			  &&  
			  (((CIstoolApp*) AfxGetApp())->DocVersion < 150)   )
		 {
			 int i;
			 ar >> i;
			 subcatids[0] = i;
		 }

		 if (((CIstoolApp*) AfxGetApp())->DocVersion >= 130) {

		 	ar >>  m_rabatt_immer_anz;
			ar >>  m_RabattSatz;
			ar >>  m_RabattText;
			ar >>  m_RabattAb;

			ar >>  m_versandk_immer_anz;
			ar >>  m_VersandKBetrag;
			ar >>  m_VersandKText;
			ar >>  m_VersandKBis;

			ar >>  m_minderk_immer_anz;
			ar >>  m_MinderKBetrag;
			ar >>  m_MinderKText;
			ar >>  m_MinderKBis;

			ar >>	m_ust_immer_anz;
			ar >>   m_ust_netto_preise;
			ar >>   m_zahlungsk_immer_anz;
	
		    if (((CIstoolApp*) AfxGetApp())->DocVersion >= 131) {
				ar >> temp;
				m_bestelldaten_vorl.SetFilename(temp);
				 if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
					 ar >>  m_bestelldaten_vorl.Modified;
				 }
			}

			haendleraufschlag.Serialize(ar);
			 
		} else {

			CIstoolDoc	*pdoc = (CIstoolDoc*) pMFRAME->GetActiveDocument();

		 	m_rabatt_immer_anz = pdoc->m_shop.m_rabatt_immer_anz;
			m_RabattSatz = pdoc->m_shop.m_RabattSatz;
			m_RabattText = pdoc->m_shop.m_RabattText;
			m_RabattAb = pdoc->m_shop.m_RabattAb;

			m_versandk_immer_anz = pdoc->m_shop.m_versandk_immer_anz;
			m_VersandKBetrag = pdoc->m_shop.m_VersandKBetrag;
			m_VersandKText = pdoc->m_shop.m_VersandKText;
			m_VersandKBis = pdoc->m_shop.m_VersandKBis;

			m_minderk_immer_anz = pdoc->m_shop.m_minderk_immer_anz;
			m_MinderKBetrag = pdoc->m_shop.m_MinderKBetrag;
			m_MinderKText = pdoc->m_shop.m_MinderKText;
			m_MinderKBis = pdoc->m_shop.m_MinderKBis;

			m_ust_immer_anz = pdoc->m_shop.m_ust_immer_anz;
			m_ust_netto_preise = pdoc->m_shop.m_ust_netto_preise;
			m_zahlungsk_immer_anz = pdoc->m_shop.m_zahlk_immer_anz;

		}

	    if (((CIstoolApp*) AfxGetApp())->DocVersion >= 135) {
			ar >>   himpressum;
			ar >>   temp;
			himpdatei.SetFilename(temp);
			ar >>   himpdatei.Modified;
		}

	    if (((CIstoolApp*) AfxGetApp())->DocVersion >= 148) {
			ar >>  temp;
			hhaendler_ack2.SetFilename(temp); 
			ar >>   hemail2;
			ar >>   hformemail;
		}
	    if (((CIstoolApp*) AfxGetApp())->DocVersion >= 150) {
			subcatids.Serialize(ar);
			ar >> DefaultUser;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 162) {
			extra_attrib_data.Serialize(ar);
		}

#ifdef OL2
		// In OL2 gibt es keine Standardhändler.
		// Falls aus altem Projekt noch das Flag gesetzt war wird es hier korrigiert.
		// Da die Funktion Setstandard verwendet wird, werden die nötigen Änderungen 
		// auch in die DB geschrieben.
		Setstandard("0");
#endif

	}
}

BOOL CHaendlerData::isModified(CTime time) {
	if (time <= Modified) 
		return true;
	else return false;
}

void CHaendlerData::SetSubcat(CArray <int,int> &scatset) {
	// gleiche  Anzahl
	if (subcatids.GetCount() != scatset.GetCount()) {
		Modified = CUtil::GetModiTime();
		subcatids.Copy(scatset);
		return;
	}
	// gleicher Inhalt
	for (int i=0; i < scatset.GetCount(); ++i) { 
		if (scatset[i] != subcatids[i]) {
			Modified = CUtil::GetModiTime();
			subcatids.Copy(scatset);
			return;
		}
	}
}

void CHaendlerData::Sethid(CString s) {
	if (s != hid) {
		Modified = CUtil::GetModiTime();
		hid = s;
	}
}


void CHaendlerData::Sethlogo(CString s) {
	if (s != hlogo.GetFilename()) {
		Modified = CUtil::GetModiTime();
		hlogo.SetFilename(s);
	}		 
}
void CHaendlerData::Sethkunde_ack(CString s) {
	if (s != hkunde_ack.GetFilename()) {
		Modified = CUtil::GetModiTime();
		hkunde_ack.SetFilename(s);
	}		 
}
void CHaendlerData::Sethhaendler_ack(CString s) {
	if (s != hhaendler_ack.GetFilename()) {
		Modified = CUtil::GetModiTime();
		hhaendler_ack.SetFilename(s);
	}		 
}
void CHaendlerData::Sethname(CString s) {
	if (s != hname) {
		Modified = CUtil::GetModiTime();
		hname = s;
	}		 
}
void CHaendlerData::Sethzusatz(CString s) {
	if (s != hzusatz) {
		Modified = CUtil::GetModiTime();
		hzusatz = s;
	}		 
}
void CHaendlerData::Sethemail(CString s) {
	if (s != hemail) {
		Modified = CUtil::GetModiTime();
		hemail = s;
	}		 
}
void CHaendlerData::Sethemailreply(CString s) {
	if (s != hemailreply) {
		Modified = CUtil::GetModiTime();
		hemailreply = s;
	}		 
}
void CHaendlerData::Sethcsubj(CString s) {
	if (s != hcsubj) {
		Modified = CUtil::GetModiTime();
		hcsubj = s;
	}		 
}
void CHaendlerData::Sethmsubj(CString s) {
	if (s != hmsubj) {
		Modified = CUtil::GetModiTime();
		hmsubj = s;
	}		 
}
void CHaendlerData::Sethurl_hp(CString s) {
	if (s != hurl_hp) {
		Modified = CUtil::GetModiTime();
		hurl_hp = s;
	}		 
}

void CHaendlerData::Sethimpressum(CString s) {
	if (s != himpressum) {
		Modified = CUtil::GetModiTime();
		himpressum = s;
	}		 
}

void CHaendlerData::Sethimpdatei(CString s) {
	if (s != himpdatei.GetFilename()) {
		Modified = CUtil::GetModiTime();
		himpdatei.SetFilename(s);
	}		 
}

void CHaendlerData::Setstandard(CString s) {
#ifdef OL2
	// In der OL2 Version gibt es keine Standardhändler
	// Damit es an anderen Stellen nicht zu Problemen kommen kann,
	// wird hier immer "0" eingetragen.
	s = "0";
#endif
	if (s != standard) {
		Modified = CUtil::GetModiTime();
		standard = s;
	}
}
void CHaendlerData::Setminderk_immer_anz(int s) {
	if (s != m_minderk_immer_anz ) {
		Modified = CUtil::GetModiTime();
		m_minderk_immer_anz = s;
	}		 
}
void CHaendlerData::Setminderk_immer_anz(CString s) {
	int n = atoi(s);
	Setminderk_immer_anz(n);	 
}

void CHaendlerData::SetMinderKBetrag(COleCurrency s) {
	if (s != m_MinderKBetrag ) {
		Modified = CUtil::GetModiTime();
		m_MinderKBetrag = s;
	}		 
}
void CHaendlerData::SetMinderKBetrag(CString s) {
	COleCurrency cur; cur.ParseCurrency(s);
	SetMinderKBetrag(cur);	 
}
void CHaendlerData::SetMinderKBis(COleCurrency s) {
	if (s != m_MinderKBis ) {
		Modified = CUtil::GetModiTime();
		m_MinderKBis = s;
	}		 
}
void CHaendlerData::SetMinderKBis(CString s) {
	COleCurrency cur; cur.ParseCurrency(s);
	SetMinderKBis(cur);	 
}
void CHaendlerData::SetMinderKText(CString s) {
	if (s != m_MinderKText ) {
		Modified = CUtil::GetModiTime();
		m_MinderKText = s;
	}		 
}
void CHaendlerData::Setrabatt_immer_anz(int s) {
	if (s != m_rabatt_immer_anz ) {
		Modified = CUtil::GetModiTime();
		m_rabatt_immer_anz = s;
	}		 
}
void CHaendlerData::Setrabatt_immer_anz(CString s) {
	int n = atoi(s);
	Setrabatt_immer_anz(n);
}
void CHaendlerData::SetRabattAb(COleCurrency s) {
	if (s != m_RabattAb ) {
		Modified = CUtil::GetModiTime();
		m_RabattAb = s;
	}		 
}
void CHaendlerData::SetRabattAb(CString s) {
	COleCurrency cur; cur.ParseCurrency(s);
	SetRabattAb(cur);	 
}
void CHaendlerData::SetRabattSatz(float s) {
	if (s != m_RabattSatz ) {
		Modified = CUtil::GetModiTime();
		m_RabattSatz = s;
	}		 
}
void CHaendlerData::SetRabattSatz(CString s) {
	float f = (float)atof(s);
	SetRabattSatz(f);
}
void CHaendlerData::SetRabattText(CString s) {
	if (s != m_RabattText ) {
		Modified = CUtil::GetModiTime();
		m_RabattText = s;
	}		 
}
void CHaendlerData::Setversandk_immer_anz(int s) {
	if (s != m_versandk_immer_anz ) {
		Modified = CUtil::GetModiTime();
		m_versandk_immer_anz = s;
	}		 
}
void CHaendlerData::Setversandk_immer_anz(CString s) {
	int n = atoi(s);
	Setversandk_immer_anz(n);	 
}
void CHaendlerData::SetVersandKBetrag(COleCurrency s) {
	if (s != m_VersandKBetrag ) {
		Modified = CUtil::GetModiTime();
		m_VersandKBetrag = s;
	}		 
}
void CHaendlerData::SetVersandKBetrag(CString s) {
	COleCurrency cur; cur.ParseCurrency(s);
	SetVersandKBetrag(cur);	 
}
void CHaendlerData::SetVersandKBis(COleCurrency s) {
	if (s != m_VersandKBis ) {
		Modified = CUtil::GetModiTime();
		m_VersandKBis = s;
	}		 
}
void CHaendlerData::SetVersandKBis(CString s) {
	COleCurrency cur; cur.ParseCurrency(s);
	SetVersandKBis(cur);	 
}
void CHaendlerData::SetVersandKText(CString s) {
	if (s != m_VersandKText ) {
		Modified = CUtil::GetModiTime();
		m_VersandKText = s;
	}		 
}

void CHaendlerData::Setzahlungsk_immer_anz(BOOL s) {
	if (s != m_zahlungsk_immer_anz ) {
		Modified = CUtil::GetModiTime();
		m_zahlungsk_immer_anz = s;
	}		 
}
void CHaendlerData::Setzahlungsk_immer_anz(CString s) {
	int n = atoi(s);
	Setzahlungsk_immer_anz(n);
}

void CHaendlerData::Setbestelldaten_vorl(CString s) {
	if (s != m_bestelldaten_vorl.GetFilename()) {
		Modified = CUtil::GetModiTime();
		m_bestelldaten_vorl.SetFilename(s);
	}		 
}

void CHaendlerData::Setust_immer_anz(BOOL s) {
	if (s != m_ust_immer_anz ) {
		Modified = CUtil::GetModiTime();
		m_ust_immer_anz = s;
	}		 
}
void CHaendlerData::Setust_immer_anz(CString s) {
	int n = atoi(s);
	Setust_immer_anz(n);	 
}

void CHaendlerData::Setust_netto_preise(BOOL s) {
	if (s != m_ust_netto_preise ) {
		Modified = CUtil::GetModiTime();
		m_ust_netto_preise = s;
	}		 
}
void CHaendlerData::Setust_netto_preise(CString s) {
	int n = atoi(s);
	Setust_netto_preise(n);
}

void CHaendlerData::SetDefaultUser(CString s) {
	if (s != DefaultUser ) {
		Modified = CUtil::GetModiTime();
		DefaultUser = s;
	}		 
}

void CHaendlerData::Sethemail2(CString s){
	if (s != hemail2 ) {
		Modified = CUtil::GetModiTime();
		hemail2 = s;
	}		 
}
void CHaendlerData::Sethhaendler_ack2(CString s){
	if (s != hhaendler_ack2.GetFilename()) {
		Modified = CUtil::GetModiTime();
		hhaendler_ack2.SetFilename(s);
	}		 
}
void CHaendlerData::Sethformemail(CString s){
	if (s != hformemail ) {
		Modified = CUtil::GetModiTime();
		hformemail = s;
	}		 
}

BOOL CHaendlerData::Setzahlarten(CString s) {
	BOOL bStatus = TRUE;
	CStringArray ids;
	int nIds = CUtil::split(":", s, &ids);

	{	
		// Alte Zahlungsarten löschen
		CHaendlerAufschlag *ha = NULL;
		while (haendleraufschlag.GetCount()) {
			ha = (CHaendlerAufschlag*)haendleraufschlag.RemoveHead();
			ha->HaendlerId = hid; //für CDelHaendlerAufschlag
			delete ha;
		}
	}

	for (int i = 0; i < nIds; i++) {
		int nCurID = atoi(ids[i]);
		BOOL bValidID = FALSE;

		// Prüfen, ob ein Aufschlag mit dieser ID überhaupt existiert!
		{
			POSITION pos = pISTOOLDOC->myaufschlaglist.GetHeadPosition();
			while (pos) {
				CAufschlag* pa = pISTOOLDOC->myaufschlaglist.GetAt(pos);
				if (pa->AufschlagId == nCurID) {
					bValidID = TRUE;
					break;
				}
				pISTOOLDOC->myaufschlaglist.GetNext(pos);
			}
		}
		
		if (bValidID) {
			POSITION hap = haendleraufschlag.GetHeadPosition();
			BOOL found = false;
			CHaendlerAufschlag *ha;

			// Aufschlag suchen
			while (hap) {
				ha = haendleraufschlag.GetAt(hap);
				if (ha->AufschlagId == nCurID) {
					found = true; 
					break; 
				}
				haendleraufschlag.GetNext(hap);
			}

			// Gefunden: aktualisieren
			if (found) ha->SetAufschlagId(nCurID);
			else {
				// Nicht gefunden: neu anlegen
				CHaendlerAufschlag *ha = new CHaendlerAufschlag;
				haendleraufschlag.AddHead(ha);
				ha->SetAufschlagId(nCurID);
			}
		} else {
			bStatus &= FALSE;
		}
	}

	return bStatus;
}

CString CHaendlerData::Gethid(){ return hid; }
CString CHaendlerData::Gethlogo(){ return hlogo.GetFilename(); } 
CString CHaendlerData::Gethkunde_ack(){ return hkunde_ack.GetFilename(); } 
CString CHaendlerData::Gethhaendler_ack(){ return hhaendler_ack.GetFilename(); }
CString CHaendlerData::Gethname(){ return hname; }
CString CHaendlerData::Gethzusatz(){ return hzusatz; }
CString CHaendlerData::Gethimpressum(){ return himpressum; }
CString CHaendlerData::Gethimpdatei(){ return himpdatei.GetFilename(); }

CString CHaendlerData::Gethemail(){ return hemail; }
CString CHaendlerData::Gethemailreply(){ return hemailreply; }
CString CHaendlerData::Gethcsubj(){ return hcsubj; }
CString CHaendlerData::Gethmsubj(){ return hmsubj; }
CString CHaendlerData::Gethurl_hp(){ return hurl_hp; }
BOOL CHaendlerData::Getstandard(){ 
#ifdef OL2 
	// In OL2-Version gibt es keine Standard-Händler
	return FALSE;
#else
	return atoi(standard); 
#endif
}

int CHaendlerData::Getminderk_immer_anz() { return m_minderk_immer_anz; }
COleCurrency CHaendlerData::GetMinderKBetrag() { return m_MinderKBetrag; }
COleCurrency CHaendlerData::GetMinderKBis() { return m_MinderKBis; }
CString CHaendlerData::GetMinderKText() { return m_MinderKText; }
int CHaendlerData::Getrabatt_immer_anz() { return m_rabatt_immer_anz; }
COleCurrency CHaendlerData::GetRabattAb() { return m_RabattAb; }
float CHaendlerData::GetRabattSatz() { return m_RabattSatz; }
int CHaendlerData::Getversandk_immer_anz() { return m_versandk_immer_anz; }
COleCurrency CHaendlerData::GetVersandKBetrag() { return m_VersandKBetrag; }
COleCurrency CHaendlerData::GetVersandKBis() { return m_VersandKBis; }
CString CHaendlerData::GetVersandKText() { return m_VersandKText; }
BOOL CHaendlerData::Getzahlungsk_immer_anz(){ return m_zahlungsk_immer_anz; }
CString CHaendlerData::GetRabattText() { return m_RabattText; }
CString CHaendlerData::Getbestelldaten_vorl() { return m_bestelldaten_vorl.GetFilename(); }
BOOL CHaendlerData::Getust_immer_anz() { return m_ust_immer_anz; }
BOOL CHaendlerData::Getust_netto_preise() { return m_ust_netto_preise; }
CString CHaendlerData::GetDefaultUser() { return DefaultUser; }

CString CHaendlerData::Gethemail2() { return hemail2; }
CString CHaendlerData::Gethhaendler_ack2() { return hhaendler_ack2.GetFilename(); }
CString CHaendlerData::Gethformemail() { return hformemail; }

// Funktion wird nach der Serialisierung aufgerufen
void CHaendlerData::AddStandardAttribNames() {
	/* Attribute eintragen */
	CCatAttribName* pan;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_EMAIL;
	pan->colname = CN_MERCH_EMAIL;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_EMAILREPLY;
	pan->colname = CN_MERCH_EMAILREPLY;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_MERCH_ACK;
	pan->colname = CN_MERCH_MERCH_ACK;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 100;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_EMAIL2;
	pan->colname = CN_MERCH_EMAIL2;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_MERCH_ACK2;
	pan->colname = CN_MERCH_MERCH_ACK2;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 100;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_FORMEMAIL;
	pan->colname = CN_MERCH_FORMEMAIL;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_ID;
	pan->colname = CN_MERCH_ID;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 40;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_CUST_ACK;
	pan->colname = CN_MERCH_CUST_ACK;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 100;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_LOGO;
	pan->colname = CN_MERCH_LOGO;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 100;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_NAME;
	pan->colname = CN_MERCH_NAME;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 100;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_URL;
	pan->colname = CN_MERCH_URL;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 100;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_ZUSATZ;
	pan->colname = CN_MERCH_ZUSATZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 255;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_CSUBJ;
	pan->colname = CN_MERCH_CSUBJ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 255;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_MSUBJ;
	pan->colname = CN_MERCH_MSUBJ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 255;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_STANDARD;
	pan->colname = CN_MERCH_STANDARD;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 2;
	pan->sorttype = dtSTRING;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_SUBC;
	pan->colname = CN_MERCH_SUBC;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 40;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_RIANZ;
	pan->colname = CN_MERCH_RIANZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 50;
	pan->sorttype = dtINT;
	
	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_RSATZ;
	pan->colname = CN_MERCH_RSATZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 10;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_RTEXT;
	pan->colname = CN_MERCH_RTEXT;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_RAB;
	pan->colname = CN_MERCH_RAB;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 10;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_VKIANZ;
	pan->colname = CN_MERCH_VKIANZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 50;
	pan->sorttype = dtINT;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_VKBET;
	pan->colname = CN_MERCH_VKBET;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 20;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_VKTEXT;
	pan->colname = CN_MERCH_VKTEXT;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 60;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_VKBIS;
	pan->colname = CN_MERCH_VKBIS;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 20;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_MKIANZ;
	pan->colname = CN_MERCH_MKIANZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 50;
	pan->sorttype = dtINT;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_MKBET;
	pan->colname = CN_MERCH_MKBET;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 20;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_MKTEXT;
	pan->colname = CN_MERCH_MKTEXT;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 60;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_MKBIS;
	pan->colname = CN_MERCH_MKBIS;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 20;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_DEFUSER;
	pan->colname = CN_MERCH_DEFUSER;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 20;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_ZKIANZ;
	pan->colname = CN_MERCH_ZKIANZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 50;
	pan->sorttype = dtINT;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_BDVORL;
	pan->colname = CN_MERCH_BDVORL;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 255;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_USTIANZ;
	pan->colname = CN_MERCH_USTIANZ;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 50;
	pan->sorttype = dtINT;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_NETTO;
	pan->colname = CN_MERCH_NETTO;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 50;
	pan->sorttype = dtINT;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_IMPDATEI;
	pan->colname = CN_MERCH_IMPDATEI;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 80;
	pan->sorttype = dtSTRING;

	pan = new CCatAttribName();
	CHaendlerData::extra_attrib_name.AddTail(pan);
	pan->name     = DN_MERCH_IMPRESSUM;
	pan->colname = CN_MERCH_IMPRESSUM;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 255;
	pan->sorttype = dtSTRING;
}

void CHaendlerData::AddStandardAttribNames2() {
	// 35 Standard-Elemente 
	ASSERT(CHaendlerData::extra_attrib_name.GetCount() >= 35);	

	CCatAttribName* pan = new CCatAttribName();
	// Dieses Pseudofeld muss für den Import hinzugefügt werden
	pan->name    = CN_MERCH_PSEUDO_ZAHLARTEN;
	pan->colname = DN_MERCH_PSEUDO_ZAHLARTEN;
	pan->datatype = CCatAttribName::INT_TEXTNUM;
	pan->visible = TRUE;
	pan->size = 255;
	pan->visible = FALSE;
	pan->sorttype = dtSTRING;

	POSITION pos = CHaendlerData::extra_attrib_name.GetHeadPosition();
	for (int i = 0; i < 35; i++) {
		CHaendlerData::extra_attrib_name.GetNext(pos);
	}

	if (!pos) {
		// keine weiteren Felder
		CHaendlerData::extra_attrib_name.AddTail(pan);
	} else {
		// Erstes Feld nach den Standardfeldern definiert
		CCatAttribName* an = CHaendlerData::extra_attrib_name.GetAt(pos);
		if (an->name != CN_MERCH_PSEUDO_ZAHLARTEN) {
			// Es ist ein benutzerdef. Feld
			CHaendlerData::extra_attrib_name.InsertBefore(pos, pan);
		} else {
			// Pseudofeld schon vorhanden, also angelegtes Element wieder löschen
			delete pan;
		}
	}
}

int CHaendlerData::GetAttribDatatype(CString Name) {
	POSITION p = CHaendlerData::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *pan = CHaendlerData::extra_attrib_name.GetAt(p);
		if (pan->name == Name) return (int) pan->datatype;
		CHaendlerData::extra_attrib_name.GetNext(p);
	}
	return -1; // nicht gefunden
}

int CHaendlerData::SetAttribDatatype(CString Name, int dtype) {
	POSITION p = CHaendlerData::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *pan = CHaendlerData::extra_attrib_name.GetAt(p);
		if (pan->name == Name) {
			if (pan->datatype != (CCatAttribName::BDD_DTYPE) dtype) {
				pan->datatype = (CCatAttribName::BDD_DTYPE) dtype;
				return 1; //verändert
			}
			else return 0; // gleich geblieben
		}
		CHaendlerData::extra_attrib_name.GetNext(p);
	}
	return -1; // nicht gefunden
}

///////////////////////////////////////////////////////////////////////


CString CPageEx::Tablename = "PSCAT";


// Zeiger auf Zeiger für Subpages in CPage
CPageEx::CPageEx(CPageEx** p_subpages) {
	if (*p_subpages) {
		(*p_subpages)->prev =this;
	}
	hidden = false;
	page_modified =false;
    Modified = CUtil::GetModiTime();
	next = *p_subpages;
	prev = NULL;
	*p_subpages = this;
}

void CPageEx::Delete(CPageEx** p_subpages, CString pgid) {
	if (prev) {
		prev->next = next;
	} else {
		*p_subpages = next;
	}
	if (next) {
		next->prev = prev;
	}
	if (!pISTOOLDOC->m_shop.dra_pages) {
		new CDelPageEx(pgid,subcatid);
	}
#ifdef _DEBUG
//	AfxMessageBox(x + "   " + y);
#endif
}

void CPageEx::Serialize( CArchive& ar ) {
	CString temp;
	if( ar.IsStoring() ) {
		 ar << subcatid;
		 ar << Modified;
		 ar << (int) hidden;
		 ar << (int) page_modified;
		 ar << Template.GetFilename();
		 ar << Template.Modified;
		 ar << Template2.GetFilename(); //e2.10
		 ar << Template2.Modified; //e2.10
		 ar << Description; //e2.10
		 ar << Title; //e2.10
		 if (SCHEMA >= 164) {
			ar << Template3.GetFilename();
			ar << Template3.Modified;
		 }
		 extra_attrib_data.Serialize(ar);
	} else {
		 ar >> subcatid;
		 ar >> Modified;
		 int t;
		 ar >> t;  hidden = (t != 0);
		 ar >> t;  page_modified = (t != 0);
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 126) {
			ar >> temp;
			Template.SetFilename(temp);
			if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
				ar >> Template.Modified;
			}
		}
		if (DOCVER >= 150) { //e2.10
			ar >> temp;	Template2.SetFilename(temp);
			ar >> Template2.Modified;
			ar >> Description;
			ar >> Title;
		}
		if (DOCVER >= 164) { // ab 2.80.06
			ar >> temp;	Template3.SetFilename(temp);
			ar >> Template3.Modified;
		}
		if (DOCVER >= 176) { // ab 3.06.01
			extra_attrib_data.Serialize(ar);
		}
	}
}

void CPageEx::Sethidden(BOOL h, CString pgid) {
	if (h != hidden) {
		Modified = CUtil::GetModiTime();
		hidden = h;
		if (hidden && !pISTOOLDOC->m_shop.dra_pages) // Löschen
			new CDelPageEx(pgid,subcatid);
	}

}
// Ohne DB Replikation
void CPageEx::SethiddenInstall(BOOL h) {
	hidden = h;
}

BOOL CPageEx::Gethidden() {
	return hidden;
}


void CPageEx::Setmodified(BOOL m) {
	if (m != page_modified) {
		Modified = CUtil::GetModiTime();
		page_modified = m;
	}		 

}

void CPageEx::SetModified() {
	Modified = CUtil::GetModiTime();
}


void CPageEx::setTemplate(CString temp)
{
	if (Template.GetFilename() != temp) {
		Modified = CUtil::GetModiTime();
		Template.SetFilename(temp);
	}
}


void CPageEx::setTemplate2(CString temp){
	if (Template2.GetFilename() != temp) {
		Modified = CUtil::GetModiTime();
		Template2.SetFilename(temp);
	}
}

/*
	Für Seiten mit 3 Vorlagen
	- Suche (gefunden / nicht gefunden / ASN)
*/
void CPageEx::setTemplate3(CString temp){
	if (Template3.GetFilename() != temp) {
		Modified = CUtil::GetModiTime();
		Template3.SetFilename(temp);
	}
}

void CPageEx::setTitle(CString temp) {
	if (temp != Title) {
		Modified = CUtil::GetModiTime();
		Title = temp;
	}		 

}

void CPageEx::setDescription(CString temp) {
	if (temp != Description) {
		Modified = CUtil::GetModiTime();
		Description = temp;
	}		 
}

CString CPageEx::GetTemplate()
{
		return Template.GetFilename();
}

CString CPageEx::GetTemplate2()
{
		return Template2.GetFilename();
}

CString CPageEx::GetTemplate3()
{
		return Template3.GetFilename();
}

CString CPageEx::GetDatabyName(CString name) {
	ASSERT(0); // Passende DN_'s müssen noch eingebaut werden
	/*if (name ==  DN_EMAIL) return Getemail();
	else if (name ==  DN_FAX) return Getfax();	
	else if (name ==  DN_FIRMA) return Getfirma();	
	else if (name ==  DN_GENERALRABATT) return GetgeneralrabattStr();	
	else if (name ==  DN_LASTMODI) return lastmodi.Format("%d.%m.%y %X");	
	else if (name ==  DN_LASTORDER) return lastorder.Format("%d.%m.%y %X");
	else if (name ==  DN_LASTMAIL) return lastmail.Format("%d.%m.%y %X");	
	else if (name ==  DN_LKZ) return GetLKZ();	
	*/
	return "na"; // nichts gefunden
}


void CPageEx::SetDatabyDBName(CString name, CString val) {
	// PGID, SCID nicht veränderbar!
	if (name ==  CN_PAGEEX_HIDDEN) (val == "1" ? hidden = TRUE : hidden = FALSE);
	else if (name ==  CN_PAGEEX_DESCR) setDescription(val);
	else if (name ==  CN_PAGEEX_TITLE) setTitle(val);
	else if (name ==  CN_PAGEEX_TEMPL) setTemplate(val);
	else if (name ==  CN_PAGEEX_TEMPL2) setTemplate2(val);
	else if (name ==  CN_PAGEEX_TEMPL3) setTemplate3(val);
}
///////////////////////////////////////////////////////////////////////


CCatAttribNameList CItemEx::extra_attrib_name;

CString CItemEx::Tablename = "ISCAT";

// Standardkonstruktor
CItemEx::CItemEx() {
	hidden = false;
	modified = false;
}

// Zeiger auf Zeiger für ItemEx in CItem
CItemEx::CItemEx(CItemEx** p_itemex) {
	if (*p_itemex) {
		(*p_itemex)->prev =this;
	}

	hidden = false;
	modified = false;
    Modified = CUtil::GetModiTime();
	next = *p_itemex;
	prev = NULL;
	*p_itemex = this;
}

CItemEx::~CItemEx() {
	while (extra_attrib_data.GetCount()) delete extra_attrib_data.RemoveHead();
}

void CItemEx::Delete(CItemEx** p_itemex, CString itemid, CString pgid) {
	if (prev) {
		prev->next = next;
	} else {
		*p_itemex = next;
	}
	if (next) {
		next->prev = prev;
	}

	if (!pISTOOLDOC->m_shop.dra_items) {
		new CDelItemEx(itemid,pgid,subcatid);
	}
	if (CDelItemEx::mydellist.GetSize() > MAXDELITEMOBJS) {
		// Datenbank muss neu angelegt werden
		if (pISTOOLDOC->m_shop.m_destin) { //remote: es stehen zu viele lokale Delete Statemets drin
			pISTOOLDOC->DelResetLokal();
			pISTOOLDOC->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_DELSTMTS, DBX_LOCAL);
		} else {
			pISTOOLDOC->DelReset();
			pISTOOLDOC->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_DELSTMTS, DBX_REMOTE);
		}
	}

#ifdef _DEBUG
//	AfxMessageBox(x + "   " + y);
#endif
}

void CItemEx::Serialize( CArchive& ar ) {
	if( ar.IsStoring() ) {
		 ar << subcatid;
		 ar << Modified;
		 ar << (int) hidden;
		 ar << (int) modified;
		 ar << BestellNr;
		 ar << Price;
		 ar << stafm1;
		 ar << stafm2;
		 ar << stafm3;
		 ar << stafp1;
		 ar << stafp2;
		 ar << stafp3;

		 ar << stafp4;
		 ar << stafm4;

		 //Benutzerdefinierte Daten 
		 extra_attrib_data.Serialize(ar);		

	} else {
		 ar >> subcatid;
		 ar >> Modified;
		 int t;
		 ar >> t;  hidden = (t != 0);
		 ar >> t;  modified = (t != 0);
		 ar >> BestellNr;
		 ar >> Price;
		 ar >> stafm1;
		 ar >> stafm2;
		 ar >> stafm3;
		 ar >> stafp1;
		 ar >> stafp2;
		 ar >> stafp3;

         		// ab e 139
        if (((CIstoolApp*) AfxGetApp())->DocVersion >= 139) {
			ar >> stafp4;
			ar >> stafm4;
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 120) {
			//Benutzerdefinierte Daten 
			extra_attrib_data.Serialize(ar);		
		}		
	}
}

void CItemEx::Sethidden(BOOL h, CString itemid, CString pgid) {
	//TRACE("### ITEMEX::SETHIDDEN %d %d-%d (%s, %s)\n", subcatid, h, hidden, itemid, pgid);
	if (h != hidden) {
		Modified = CUtil::GetModiTime();
		hidden = h;
		if (hidden) // Löschen
			new CDelItemEx(itemid,pgid,subcatid);
	}		 

}

void CItemEx::Setmodified(BOOL m) {
	if (m != modified) {
		Modified = CUtil::GetModiTime();
		modified = m;
	}		 

}

void CItemEx::SetDatabyDBName(CString col, CString val) {
	// ITEMID, PGID und SCID nicht veränderbar
	if (col == CN_PREIS)				Price = val;
	else if (col == CN_ITEMEX_MODI)		modified = (atoi(val) > 0);
	else if (col == CN_STAFFELMENGE1)	stafm1 = val;
	else if (col == CN_STAFFELPREIS1)	stafp1 = val;
	else if (col == CN_STAFFELMENGE2)	stafm2 = val;
	else if (col == CN_STAFFELPREIS2)	stafp2 = val;
	else if (col == CN_STAFFELMENGE3)	stafm3 = val;
	else if (col == CN_STAFFELPREIS3)	stafp3 = val;
	else if (col == CN_STAFFELMENGE4)	stafm4 = val;
	else if (col == CN_STAFFELPREIS4)	stafp4 = val;
	else { // Benutzerdefinierte Felder suchen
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

}


IMPLEMENT_SERIAL( CLieferzone, CObject, VERSIONABLE_SCHEMA | SCHEMA)

int CLieferzone::count = 1; //für die ID bei alten Versionen

CLieferzone::~CLieferzone() {
}

CLieferzone::CLieferzone() {
	enable_free_shipping = 0;
}

void CLieferzone::Serialize( CArchive& ar )
{
	CString temp;
	if( ar.IsStoring( ) )
	{
		ar <<  ZonenId;
		ar <<  bezeichnung;
		ar <<  anzeige;
		ar <<  zuschlag;
		ar <<  zkzuschlag;
		m_zuschlaege.Serialize(ar);
		m_klassen.Serialize(ar);
		ar <<  enable_free_shipping;
		ar <<  disable_free_shipping;
	} else {
		ar >>  ZonenId;
		ar >>  bezeichnung;
		ar >>  anzeige;
		ar >>  zuschlag;
		ar >>  zkzuschlag;
		// 2.1
	    if (((CIstoolApp*) AfxGetApp())->DocVersion >= 150) {
			m_zuschlaege.Serialize(ar);
			m_klassen.Serialize(ar);
			if (zuschlag != COleCurrency(0,0)) {
				m_klassen.InsertAt(0,0);
				m_zuschlaege.InsertAt(0,100*CUtil::s2cent(CUtil::c2s(zuschlag)) );
				zuschlag = COleCurrency(0,0);
			}
		}
		// 3.01.00
	    if (((CIstoolApp*) AfxGetApp())->DocVersion >= 166) {
			ar >>  enable_free_shipping;
		} else {
			CString p = zkzuschlag.Format(); // COleCurrency 
			if (p == "4711") { // HACK für Triway wieder in Ordnung bringen
				zkzuschlag = COleCurrency(0,0);
				enable_free_shipping = true;
			}
		}
	    if (((CIstoolApp*) AfxGetApp())->DocVersion >= 170) {
			ar >>  disable_free_shipping;
		}
	}
}

int CLieferzone::AddKlasse(int iKlasse, int iZuschlag)
{
	int res = 0;
	if (FindKlasse(iKlasse) == -1) {
		int i;
		// Suche Einfügeposition
		for (i = 0; i < m_klassen.GetSize(); i++) {
			int check = m_klassen[i];
			if (check >= iKlasse) break;
		}
		
		// Element an richtiger Stelle einfügen
		m_klassen.InsertAt(i, iKlasse);
		m_zuschlaege.InsertAt(i, iZuschlag);
		res = i;
	}
	return res;
}

int CLieferzone::FindKlasse(int iKlasse)
{
	for (int i = 0; i < m_klassen.GetSize(); i++) {
		int check = m_klassen.GetAt(i);
		if (check == iKlasse) return i;
	}
	return -1;
}

IMPLEMENT_SERIAL( CAufschlag, CObject, VERSIONABLE_SCHEMA | SCHEMA)

int CAufschlag::count = 1; //für die ID bei alten Versionen

CAufschlag::~CAufschlag() {
	new CDelAufschlag(AufschlagId);
}

CAufschlag::CAufschlag() {
	language = -1;
}

void CAufschlag::Serialize( CArchive& ar )
{
	CString temp;
	if( ar.IsStoring( ) )
	{
		ar <<  bezeichnung;
		ar <<  preis;
		ar <<  prozentualekosten;
		ar <<  zakommentar;

		ar <<  bestform.GetFilename();
		ar <<  bestform.Modified;
	
		ar <<  mailvorlage.GetFilename();
		ar <<  mailvorlage.Modified;

		ar <<  zscode;
	    ar <<  AufschlagId;
	    ar <<  Modified;
		ar <<  preisbis;
		
		lieferzonen.Serialize(ar);

		ar << language;
		zahlungsparameter.Serialize(ar); //157

	} else {

		ar >>  bezeichnung;
		ar >>  preis;
		ar >>  prozentualekosten;
		ar >>  zakommentar;
		ar >>  temp;
		bestform.SetFilename(temp);
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			ar >> bestform.Modified;
		}

		ar >>  temp;
		mailvorlage.SetFilename(temp);
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 132) {
			ar >> mailvorlage.Modified;
		}
	
		ar >>  zscode;
	    if (((CIstoolApp*) AfxGetApp())->DocVersion >= 130) {
			 ar >> AufschlagId;
			 ar >> Modified;
		} else {
			AufschlagId = count;
			++count;
		}
	    if (((CIstoolApp*) AfxGetApp())->DocVersion >= 133) {
			ar >> preisbis;
		} else {
			preisbis.SetCurrency(0,0);
		}

		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 149) {
			lieferzonen.Serialize(ar);
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 150) {
			 ar >> language;
		}
		// 2.50 157
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 157) {
			zahlungsparameter.Serialize(ar); //157
		}

	}
}

//atof und Format sind von Locale abhängig der Wert soll
//jedoch mit Punkt als Dezimalzeichen ausgegeben werden
CString	CAufschlag::GetprozentualekostenStr() {
	CString f;
	f.Format("%f",prozentualekosten);
	f.Replace(",",".");
	return f;
}

//atof und Format sind von Locale abhängig der Wert soll
//jedoch mit Punkt als Dezimalzeichen ausgegeben werden
CString	CAufschlag::GetpreisStr() {
	CString f;
	f = preis.Format(); // COleCurrency 
	f.Replace(",",".");
	return f;
}

//atof und Format sind von Locale abhängig der Wert soll
//jedoch mit Punkt als Dezimalzeichen ausgegeben werden
CString	CAufschlag::GetpreisbisStr() {
	CString f;
	f = preisbis.Format(); // COleCurrency 
	f.Replace(",",".");
	return f;
}

void CAufschlag::SetAufschlagId(int s) {
	if (s != AufschlagId) {
		Modified = CUtil::GetModiTime();
		AufschlagId = s;
	}
}

void CAufschlag::Setbestform(CString s) {
	if (s != bestform.GetFilename()) {
		Modified = CUtil::GetModiTime();
		bestform.SetFilename(s);
	}
}

void CAufschlag::Setbezeichnung(CString s) {
	if (s != bezeichnung) {
		Modified = CUtil::GetModiTime();
		bezeichnung = s;
	}
}

void CAufschlag::Setzakommentar(CString s) {
	if (s != zakommentar) {
		Modified = CUtil::GetModiTime();
		zakommentar = s;
	}
}

void CAufschlag::Setmailvorlage(CString s) {
	if (s != mailvorlage.GetFilename()) {
		Modified = CUtil::GetModiTime();
		mailvorlage.SetFilename(s);
	}
}

void CAufschlag::Setpreis(COleCurrency s) {
	if (s != preis) {
		Modified = CUtil::GetModiTime();
		preis = s;
	}
}

void CAufschlag::Setprozentualekosten(double s) {
	if (s != prozentualekosten) {
		Modified = CUtil::GetModiTime();
		prozentualekosten = s;
	}
}

void CAufschlag::Setzscode(int s) {
	if (s != zscode) {
		Modified = CUtil::GetModiTime();
		zscode = s;
	}
}

void CAufschlag::Setpreisbis(COleCurrency s) {
	if (s != preisbis) {
		Modified = CUtil::GetModiTime();
		preisbis = s;
	}
}


//Reihenfolgeänderung betrifft alle Elemente einer Seite
void CItem::PositionModified()
{
	SetModified();
	CItem *it;
	it = GetNext();
	while (it) {
		it->SetModified();
		it = it->GetNext();
	}	
	it = GetPrev();
	while (it) {
		it->SetModified();
		it = it->GetPrev();
	}	
}

//Reihenfolgeänderung betrifft alle Elemente einer Vaterseite
void CPage::PositionModified()
{
	SetModified();
	CPage *pg;
	pg = GetNext();
	while (pg) {
		pg->SetModified();
		pg = pg->GetNext();
	}	
	pg = GetPrev();
	while (pg) {
		pg->SetModified();
		pg = pg->GetPrev();
	}	
}

BOOL CUserData::IsUniqueUserId(CString id) {
	CUserData* pu;
	CIstoolDoc *pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();
	POSITION pos = pdoc->myuserlist.GetHeadPosition();
	while (pos) {
		pu = pdoc->myuserlist.GetAt(pos);
		if (pu != isineditmode) // nicht mit sich selbst vergleichen 
			if (id == (CString)pu->GetIdNr()) return false;
		pdoc->myuserlist.GetNext(pos);
	}
	return true;
}
//Static
BOOL CUserData::IsUniqueLogin(CString login)
{
	CUserData* pu;
	CIstoolDoc *pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();
	POSITION pos = pdoc->myuserlist.GetHeadPosition();
	while (pos) {
		pu = pdoc->myuserlist.GetAt(pos);
		if (pu != isineditmode) // nicht mit sich selbst vergleichen 
			if (login == (CString)pu->GetLogin()) return false;
		pdoc->myuserlist.GetNext(pos);
	}
	return true;
}


BOOL CUserData::UIsUniqueLogin(CString login, CString &referenz)
{
	// leere Einträge nicht berücksichtigen
	if (login.IsEmpty()) return true;
	CUserData* pu;
	CIstoolDoc *pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();
	POSITION pos = pdoc->myuserlist.GetHeadPosition();
	while (pos) {
		pu = pdoc->myuserlist.GetAt(pos);
		if (this != pu) // nicht mit sich selbst vergleichen 
			if (login == (CString)pu->GetLogin()) {
				referenz = "Siehe Firma: " + pu->Getfirma() + " Name: " + pu->Getname()
					+ " KdNr:" + pu->GetIdNr() + " Login:" + pu->GetLogin();
					return false;
			}
		pdoc->myuserlist.GetNext(pos);
	}
	return true;
}


BOOL CUserData::UIsUniqueUserId(CString id, CString &referenz) {
	CUserData* pu;
	CIstoolDoc *pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();
	POSITION pos = pdoc->myuserlist.GetHeadPosition();
	while (pos) {
		pu = pdoc->myuserlist.GetAt(pos);
		if (pu != this) // nicht mit sich selbst vergleichen 
			if (id == (CString)pu->GetIdNr()) {
				referenz = "Siehe Firma: " + pu->Getfirma() + " Name: " + pu->Getname()
					+ " KdNr:" + pu->GetIdNr() + " Login:" + pu->GetLogin(); 
				return false;
			}
		pdoc->myuserlist.GetNext(pos);
	}
	return true;
}


CString CUserData::FindFirstFreeId()
{
/*	ASSERT(pUserList);
	int size = pUserList->GetCount();
	CMapStringToOb mymap(size);
	int i = 0;
	CUserData* pu;
	
	// Table füllen
	POSITION pos = pUserList->GetHeadPosition();
	while (pos) {
		pu = pUserList->GetAt(pos);
		mymap.SetAt((CString)pu->GetIdNr(), (CObject*)pu);
		pUserList->GetNext(pos);
	}

	// Finde erste Freie Zahl
	i = 1;
	CString temp = "1";
	CUserData* p;
	while (mymap.Lookup(temp, (CObject*&)p)) {
		i++;
		temp.Format("%d", i);
	}
*/
	CString temp = "1";
	return temp;
}

CCatAttribData* CUserData::GetAttribDataByName(CString name)
{
	if (!name.GetLength()) return NULL;

	POSITION p = extra_attrib_data.GetHeadPosition();
	while (p) {
		CCatAttribData *ad = extra_attrib_data.GetAt(p);
		if (ad->np->name == name) return ad;
		extra_attrib_data.GetNext(p);
	}
	return NULL;
}



IMPLEMENT_SERIAL( CUniqueFile, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CUniqueFile::~CUniqueFile() {
	pcfile = NULL;
}

CUniqueFile::CUniqueFile() {
	pcfile = NULL;
	nRefs = 0;
}

void CUniqueFile::Serialize( CArchive& ar )
{
	if( ar.IsStoring() )
	{
		ar <<  md5;
		ar <<  pathname;
	} else {
		ar >>  md5;
		ar >>  pathname;
	}
}



// überprüft ob der Inhalt der Datei verändert ist
BOOL CUniqueFile::isContentModified(CShop *pshop) {
	// MD5-Prüfung deaktiviert?	
	if (pshop->m_bNoMD5) {
		if (md5 == "") {
			TRACE("# [CUniqueFile::isContentModified] Datei wurde neu hinzugefügt! Einmal übertragen und md5=1 setzen. (%s)\n", pathname);

			// Wenn md5 leer, dann wurde die Datei erst neu hinzugefügt.
			// Folglich muss sie auf jeden Fall einmal übertragen werden!
			md5 = "1";
			return TRUE;
		}


		CFileStatus status;

		if( CFile::GetStatus( pshop->m_Catalog +"\\" + pathname, status ) ) {   
			// Datei grösser als angegebene MD5-Testgrenze?
			if (status.m_size >= (pshop->m_nNoMD5Size * 1024 * 1024)) {
				TRACE("# [CUniqueFile::isContentModified] Datei grösser als %d MB! (%s)\n", pshop->m_nNoMD5Size, pathname);
				if (status.m_mtime > pshop->LastSaved) {
					TRACE("# [CUniqueFile::isContentModified] Datei muss übertragen werden. (%s)\n", pathname);
					return TRUE;
				} else {
					return FALSE;
				}
			}
		} else {
			AfxMessageBox("Änderungsdatum von Datei\n" + pshop->m_Catalog + "\\" + pathname + "\nkonnte nicht ausgelesen werden.\nDatei wird nicht übertragen.");
			return FALSE;
		}
	}

	CString NewCecksum = CMD5Checksum::GetMD5(pshop->m_Catalog +"\\" + pathname);
	if (md5 == NewCecksum) {
		return FALSE; //keine Änderung
	} else {
		md5 = NewCecksum;
		return TRUE; // Datei verändert
	}
}


