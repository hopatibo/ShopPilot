#include "stdafx.h"
#include ".\mylists.h"

#include "filterobj.h"
#include "catattrib.h"
#include "catobj.h"
#include "synonym.h"
#include "statobj.h"
#include "textobj.h"
#include "istool.h"
#include "waehrung.h"
#include "pilotini.h"
#include "autogenimage.h"

CExtFileObjList::CExtFileObjList(void)
{
}

CExtFileObjList::~CExtFileObjList(void)
{
}

void CExtFileObjList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CExtFileObj* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CExtFileObj*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CExtFileObj* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CExtFileObj* p = new CExtFileObj;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CExtFileObj* CExtFileObjList::GetAt(POSITION position) {
	return (CExtFileObj*)CObList::GetAt(position);
}

POSITION CExtFileObjList::AddHead(CExtFileObj* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CExtFileObjList::AddTail(CExtFileObj* newElement) {
	return CObList::AddTail((CObject*)newElement);
}

CSubItemList::CSubItemList(void)
{
}

CSubItemList::~CSubItemList(void)
{
}

void CSubItemList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CSubItem* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CSubItem*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CSubItem* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CSubItem* p = new CSubItem;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CSubItem* CSubItemList::GetAt(POSITION position) {
	return (CSubItem*)CObList::GetAt(position);
}

POSITION CSubItemList::AddHead(CSubItem* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CSubItemList::AddTail(CSubItem* newElement) {
	return CObList::AddTail((CObject*)newElement);
}
CStatObjList::CStatObjList(void)
{
}

CStatObjList::~CStatObjList(void)
{
}

void CStatObjList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CStatObj* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CStatObj*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CStatObj* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CStatObj* p = new CStatObj;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CStatObj* CStatObjList::GetAt(POSITION position) {
	return (CStatObj*)CObList::GetAt(position);
}

CStatObj* CStatObjList::GetHead() {
	return (CStatObj*)CObList::GetHead();
}

CStatObj* CStatObjList::GetTail() {
	return (CStatObj*)CObList::GetTail();
}

POSITION CStatObjList::AddHead(CStatObj* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CStatObjList::AddTail(CStatObj* newElement) {
	return CObList::AddTail((CObject*)newElement);
}
CPageList::CPageList(void)
{
}

CPageList::~CPageList(void)
{
}

void CPageList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CPage* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CPage*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CPage* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CPage* p = new CPage;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CPage* CPageList::GetAt(POSITION position) {
	return (CPage*)CObList::GetAt(position);
}

POSITION CPageList::AddHead(CPage* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CPageList::AddTail(CPage* newElement) {
	return CObList::AddTail((CObject*)newElement);
}

CPage* CPageList::FindByPageId(int pgid) {
	POSITION pos = GetHeadPosition();
	while (pos) {
		CPage* p = GetAt(pos);
		if (p->GetIntIdNr() == pgid) return p;
		GetNext(pos);
	}
	return NULL;
}

CPage* CPageList::FindByPageTitle(CString title) {
	POSITION pos = GetHeadPosition();
	while (pos) {
		CPage* p = GetAt(pos);
		if (CString(p->GetDescription()) == title) return p;
		GetNext(pos);
	}
	return NULL;
}

CItemList::CItemList(void)
{
}

CItemList::~CItemList(void)
{
}

void CItemList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CItem* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CItem*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CItem* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CItem* p = new CItem;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CItem* CItemList::GetAt(POSITION position) {
	return (CItem*)CObList::GetAt(position);
}

POSITION CItemList::AddHead(CItem* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CItemList::AddTail(CItem* newElement) {
	return CObList::AddTail((CObject*)newElement);
}

CCatAttribNameList::CCatAttribNameList(void)
{
}

CCatAttribNameList::~CCatAttribNameList(void)
{
}

void CCatAttribNameList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CCatAttribName* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CCatAttribName*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CCatAttribName* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CCatAttribName* p = new CCatAttribName;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CCatAttribName* CCatAttribNameList::GetAt(POSITION position) {
	return (CCatAttribName*)CObList::GetAt(position);
}

void CCatAttribNameList::SetAt(POSITION position, CCatAttribName* newElement) {
	CObList::SetAt(position, (CObject*)newElement);
}

POSITION CCatAttribNameList::AddHead(CCatAttribName* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CCatAttribNameList::AddTail(CCatAttribName* newElement) {
	return CObList::AddTail((CObject*)newElement);
}

BOOL CCatAttribNameList::compareLists(CCatAttribNameList *pCompareWith) {
	if (GetCount() != pCompareWith->GetCount()) return FALSE;

	POSITION pos1 = GetHeadPosition();
	POSITION pos2 = pCompareWith->GetHeadPosition();
	while (pos1) {
		CCatAttribName *p1 = GetAt(pos1);
		CCatAttribName *p2 = pCompareWith->GetAt(pos2);
		
		if (p1->name != p2->name) return FALSE;
		if (p1->datatype != p2->datatype) return FALSE;
		if (p1->use_in_subitems != p2->use_in_subitems) return FALSE;

		GetNext(pos1);
		pCompareWith->GetNext(pos2);
	}
	return TRUE;	
}

CCatAttribList::CCatAttribList(void)
{
}

CCatAttribList::~CCatAttribList(void)
{
}

void CCatAttribList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CCatAttribData* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CCatAttribData*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CCatAttribData* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			
			/*
			// map und pTmp können benutzt werden um mehrfach angelegt Felder zu bereinigen
			// In map werden die POSITIONs von bereits importierten Feldern gespeichert
			// Bei einem erneuten Auftauchen des Feldes kann kann das alte Element durch das neue ausgetauscht werden.
			CMapStringToOb map;
			POSITION pTmp;
			*/
			
			for (int i = 0; i < count; i++) {
				bool bSkip = false;
				CCatAttribData* p = new CCatAttribData;
				p->Serialize(ar);

				/*
				// Falls Feld schonmal importiert wurde -> ersetzen des alten Feldes durch das neue Feld!
				if (map.Lookup(p->name, (CObject*&)pTmp)) {
					this->SetAt(pTmp, p);
					bSkip = true;
				}
				*/
				
				if (!bSkip) {
					POSITION pos = AddTail(p);
					/*
					map.SetAt(p->name, (CObject*)pos);
					*/
				}
			}
		}
	}
}

CCatAttribData* CCatAttribList::GetAt(POSITION position) {
	return (CCatAttribData*)CObList::GetAt(position);
}

POSITION CCatAttribList::AddHead(CCatAttribData* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CCatAttribList::AddTail(CCatAttribData* newElement) {
	return CObList::AddTail((CObject*)newElement);
}
CAufschlagList::CAufschlagList(void) {}
CAufschlagList::~CAufschlagList(void) {}
void CAufschlagList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CAufschlag* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CAufschlag*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CAufschlag* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CAufschlag* p = new CAufschlag;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CAufschlag* CAufschlagList::GetAt(POSITION position) { return (CAufschlag*)CObList::GetAt(position); }
POSITION CAufschlagList::AddHead(CAufschlag* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION CAufschlagList::AddTail(CAufschlag* newElement) { return CObList::AddTail((CObject*)newElement); }

CLieferzoneList::CLieferzoneList(void) {}
CLieferzoneList::~CLieferzoneList(void) {}
void CLieferzoneList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CLieferzone* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CLieferzone*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CLieferzone* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CLieferzone* p = new CLieferzone;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CLieferzone* CLieferzoneList::GetAt(POSITION position) { return (CLieferzone*)CObList::GetAt(position); }
POSITION CLieferzoneList::AddHead(CLieferzone* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION CLieferzoneList::AddTail(CLieferzone* newElement) { return CObList::AddTail((CObject*)newElement); }

CHaendlerAufschlagList::CHaendlerAufschlagList(void) {}
CHaendlerAufschlagList::~CHaendlerAufschlagList(void) {}
void CHaendlerAufschlagList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CHaendlerAufschlag* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CHaendlerAufschlag*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CHaendlerAufschlag* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CHaendlerAufschlag* p = new CHaendlerAufschlag;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CHaendlerAufschlag* CHaendlerAufschlagList::GetAt(POSITION position) { return (CHaendlerAufschlag*)CObList::GetAt(position); }
POSITION CHaendlerAufschlagList::AddHead(CHaendlerAufschlag* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION CHaendlerAufschlagList::AddTail(CHaendlerAufschlag* newElement) { return CObList::AddTail((CObject*)newElement); }

COrderItemList::COrderItemList(void) {}
COrderItemList::~COrderItemList(void) {}
void COrderItemList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			COrderItem* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, COrderItem*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				COrderItem* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				COrderItem* p = new COrderItem;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

COrderItem* COrderItemList::GetAt(POSITION position) { return (COrderItem*)CObList::GetAt(position); }
COrderItem* COrderItemList::GetHead() { return (COrderItem*)CObList::GetHead(); }
POSITION COrderItemList::AddHead(COrderItem* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION COrderItemList::AddTail(COrderItem* newElement) { return CObList::AddTail((CObject*)newElement); }

COrderListList::COrderListList(void) {}
COrderListList::~COrderListList(void) {}
void COrderListList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			COrderList* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, COrderList*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				COrderList* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				COrderList* p = new COrderList;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

COrderList* COrderListList::GetAt(POSITION position) { return (COrderList*)CObList::GetAt(position); }
POSITION COrderListList::AddHead(COrderList* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION COrderListList::AddTail(COrderList* newElement) { return CObList::AddTail((CObject*)newElement); }

CStatUserList::CStatUserList(void) {}
CStatUserList::~CStatUserList(void) {}
void CStatUserList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CStatUser* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CStatUser*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CStatUser* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CStatUser* p = new CStatUser;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CStatUser* CStatUserList::GetAt(POSITION position) { return (CStatUser*)CObList::GetAt(position); }
POSITION CStatUserList::AddHead(CStatUser* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION CStatUserList::AddTail(CStatUser* newElement) { return CObList::AddTail((CObject*)newElement); }

CStatSearchList::CStatSearchList(void) {
	maxentries = 0;
}
CStatSearchList::~CStatSearchList(void) {}
void CStatSearchList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code

		// Begrenzen der Daten, vollständiger Datenbestand in der SQLite DB
		int nStore = maxentries;
		if (!nStore) nStore = 100000; // Default
		if (GetCount() < nStore) nStore = GetCount();

		ar << nStore;
		POSITION pos = GetHeadPosition();
		while (pos && nStore) {
			CStatSearch* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
			nStore--;
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CStatSearch*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CStatSearch* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CStatSearch* p = new CStatSearch;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CStatSearch* CStatSearchList::GetAt(POSITION position) { return (CStatSearch*)CObList::GetAt(position); }
CStatSearch* CStatSearchList::GetHead() { return (CStatSearch*)CObList::GetHead(); }
POSITION CStatSearchList::AddHead(CStatSearch* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION CStatSearchList::AddTail(CStatSearch* newElement) { return CObList::AddTail((CObject*)newElement); }

CTextObjList::CTextObjList(void) {}
CTextObjList::~CTextObjList(void) {}
void CTextObjList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CTextObj* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CTextObj*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CTextObj* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CTextObj* p = new CTextObj;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CTextObj* CTextObjList::GetAt(POSITION position) { return (CTextObj*)CObList::GetAt(position); }
POSITION CTextObjList::AddHead(CTextObj* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION CTextObjList::AddTail(CTextObj* newElement) { return CObList::AddTail((CObject*)newElement); }

CFrameList::CFrameList(void)
{
}

CFrameList::~CFrameList(void)
{
}

void CFrameList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CFrame* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CFrame*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CFrame* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CFrame* p = new CFrame;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CFrame* CFrameList::GetAt(POSITION position) {
	return (CFrame*)CObList::GetAt(position);
}

POSITION CFrameList::AddHead(CFrame* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CFrameList::AddTail(CFrame* newElement) {
	return CObList::AddTail((CObject*)newElement);
}


CAListList::CAListList(void)
{
}

CAListList::~CAListList(void)
{
}

void CAListList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CAList* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CAList*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CAList* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CAList* p = new CAList;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CAList* CAListList::GetAt(POSITION position) {
	return (CAList*)CObList::GetAt(position);
}

POSITION CAListList::AddHead(CAList* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CAListList::AddTail(CAList* newElement) {
	return CObList::AddTail((CObject*)newElement);
}


CUserDataList::CUserDataList(void)
{
}

CUserDataList::~CUserDataList(void)
{
}

void CUserDataList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CUserData* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CUserData*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CUserData* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CUserData* p = new CUserData;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CUserData* CUserDataList::GetAt(POSITION position) {
	return (CUserData*)CObList::GetAt(position);
}

POSITION CUserDataList::AddHead(CUserData* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CUserDataList::AddTail(CUserData* newElement) {
	return CObList::AddTail((CObject*)newElement);
}
CUserData* CUserDataList::FindByKundennr(CString kundennr) {
	POSITION pos = GetHeadPosition();
	while (pos) {
		CUserData* pu = GetAt(pos);
		if (pu->GetIdNr() == kundennr) return pu;
		GetNext(pos);
	}
	return NULL;
}





CKipList::CKipList(void)
{
}

CKipList::~CKipList(void)
{
}

void CKipList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CKip* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CKip*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CKip* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CKip* p = new CKip;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CKip* CKipList::GetAt(POSITION position) {
	return (CKip*)CObList::GetAt(position);
}

POSITION CKipList::AddHead(CKip* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CKipList::AddTail(CKip* newElement) {
	return CObList::AddTail((CObject*)newElement);
}




CAddressDataList::CAddressDataList(void)
{
}

CAddressDataList::~CAddressDataList(void)
{
}

void CAddressDataList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CAddressData* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CAddressData* p = new CAddressData;
				p->Serialize(ar);
				AddTail(p);
			}
	}
}

CAddressData* CAddressDataList::GetAt(POSITION position) {
	return (CAddressData*)CObList::GetAt(position);
}

POSITION CAddressDataList::AddHead(CAddressData* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CAddressDataList::AddTail(CAddressData* newElement) {
	return CObList::AddTail((CObject*)newElement);
}
CAddressData* CAddressDataList::FindByAddressnr(int addressnr) {
	POSITION pos = GetHeadPosition();
	while (pos) {
		CAddressData* pu = GetAt(pos);
		if (pu->GetIntIdNr() == addressnr) return pu;
		GetNext(pos);
	}
	return NULL;
}

CHaendlerDataList::CHaendlerDataList(void)
{
}

CHaendlerDataList::~CHaendlerDataList(void)
{
}

void CHaendlerDataList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CHaendlerData* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CHaendlerData*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CHaendlerData* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CHaendlerData* p = new CHaendlerData;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CHaendlerData* CHaendlerDataList::GetAt(POSITION position) {
	return (CHaendlerData*)CObList::GetAt(position);
}

POSITION CHaendlerDataList::AddHead(CHaendlerData* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CHaendlerDataList::AddTail(CHaendlerData* newElement) {
	return CObList::AddTail((CObject*)newElement);
}

CHaendlerData* CHaendlerDataList::FindStandardHaendler() {
	POSITION pos = GetHeadPosition();
	while (pos) {
		CHaendlerData* h = GetAt(pos);
		if (h->Getstandard()) return h;
		GetNext(pos);
	}
	return NULL;
}


CSubCatalogList::CSubCatalogList(void)
{
}

CSubCatalogList::~CSubCatalogList(void)
{
}

void CSubCatalogList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CSubCatalog* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CSubCatalog*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CSubCatalog* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CSubCatalog* p = new CSubCatalog;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CSubCatalog* CSubCatalogList::GetAt(POSITION position) {
	return (CSubCatalog*)CObList::GetAt(position);
}

POSITION CSubCatalogList::AddHead(CSubCatalog* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CSubCatalogList::AddTail(CSubCatalog* newElement) {
	return CObList::AddTail((CObject*)newElement);
}



CFormObjList::CFormObjList(void)
{
}

CFormObjList::~CFormObjList(void)
{
}

void CFormObjList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CFormObj* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CFormObj*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CFormObj* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CFormObj* p = new CFormObj;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CFormObj* CFormObjList::GetAt(POSITION position) {
	return (CFormObj*)CObList::GetAt(position);
}

POSITION CFormObjList::AddHead(CFormObj* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CFormObjList::AddTail(CFormObj* newElement) {
	return CObList::AddTail((CObject*)newElement);
}



CKundenFilterList::CKundenFilterList(void)
{
}

CKundenFilterList::~CKundenFilterList(void)
{
}

void CKundenFilterList::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CKundenFilter* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	}
	else
	{	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CKundenFilter*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CKundenFilter* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CKundenFilter* p = new CKundenFilter;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CKundenFilter* CKundenFilterList::GetAt(POSITION position) {
	return (CKundenFilter*)CObList::GetAt(position);
}

POSITION CKundenFilterList::AddHead(CKundenFilter* newElement) {
	return CObList::AddHead((CObject*)newElement);
}

POSITION CKundenFilterList::AddTail(CKundenFilter* newElement) {
	return CObList::AddTail((CObject*)newElement);
}


CDelList::CDelList() {
	m_bInitialized = FALSE;
	m_bLiveView = TRUE;
}

BOOL CDelList::getLiveViewState() {
	// Wurde diese Einstellung schon aus ini gelesen?
	if (!m_bInitialized) {
		// Falls nicht, dann jetzt einmalig machen
		CString tmp = Cpilotini::GetSPilotProfileString("liveview","status");
		if (tmp == "off") m_bLiveView = FALSE;
		else m_bLiveView = TRUE;
		m_bInitialized = TRUE;
	}

	return m_bLiveView;
}

CDelItemList::CDelItemList(void) {}
CDelItemList::~CDelItemList(void) {}
void CDelItemList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelItem* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CDelItem*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CDelItem* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelItem* p = new CDelItem;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CDelItem* CDelItemList::GetAt(POSITION position) { return (CDelItem*)CObList::GetAt(position); }
POSITION CDelItemList::AddHead(CDelItem* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelItemList::AddTail(CDelItem* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }


CDelKipList::CDelKipList(void) {}
CDelKipList::~CDelKipList(void) {}
void CDelKipList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelKip* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelKip* p = new CDelKip;
				p->Serialize(ar);
				AddTail(p);
			}
	}
}



CDelKip* CDelKipList::GetAt(POSITION position) { return (CDelKip*)CObList::GetAt(position); }
POSITION CDelKipList::AddHead(CDelKip* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelKipList::AddTail(CDelKip* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }

/////////////////////////////////////////////////////////////
CDelSynonymList::CDelSynonymList(void) {}
CDelSynonymList::~CDelSynonymList(void) {}
void CDelSynonymList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelSynonym* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		
		int count = 0;
		ar >> count;
		for (int i = 0; i < count; i++) {
			CDelSynonym* p = new CDelSynonym;
			p->Serialize(ar);
			AddTail(p);
			
		}
	}
}

CDelSynonym* CDelSynonymList::GetAt(POSITION position) { return (CDelSynonym*)CObList::GetAt(position); }
POSITION CDelSynonymList::AddHead(CDelSynonym* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelSynonymList::AddTail(CDelSynonym* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }
/////////////////////////////////////////////////////////////





CDelItemExList::CDelItemExList(void) {}
CDelItemExList::~CDelItemExList(void) {}
void CDelItemExList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelItemEx* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CDelItemEx*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CDelItemEx* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelItemEx* p = new CDelItemEx;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CDelItemEx* CDelItemExList::GetAt(POSITION position) { return (CDelItemEx*)CObList::GetAt(position); }
POSITION CDelItemExList::AddHead(CDelItemEx* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelItemExList::AddTail(CDelItemEx* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }

CDelSItemList::CDelSItemList(void) {}
CDelSItemList::~CDelSItemList(void) {}
void CDelSItemList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelSItem* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CDelSItem*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CDelSItem* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelSItem* p = new CDelSItem;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CDelSItem* CDelSItemList::GetAt(POSITION position) { return (CDelSItem*)CObList::GetAt(position); }
POSITION CDelSItemList::AddHead(CDelSItem* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelSItemList::AddTail(CDelSItem* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }

CDelSItemExList::CDelSItemExList(void) {}
CDelSItemExList::~CDelSItemExList(void) {}
void CDelSItemExList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelSItemEx* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CDelSItemEx*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CDelSItemEx* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelSItemEx* p = new CDelSItemEx;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CDelSItemEx* CDelSItemExList::GetAt(POSITION position) { return (CDelSItemEx*)CObList::GetAt(position); }
POSITION CDelSItemExList::AddHead(CDelSItemEx* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelSItemExList::AddTail(CDelSItemEx* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }

CDelPageList::CDelPageList(void) {}
CDelPageList::~CDelPageList(void) {}
void CDelPageList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelPage* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CDelPage*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CDelPage* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelPage* p = new CDelPage;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CDelPage* CDelPageList::GetAt(POSITION position) { return (CDelPage*)CObList::GetAt(position); }
POSITION CDelPageList::AddHead(CDelPage* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelPageList::AddTail(CDelPage* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }

CDelPageExList::CDelPageExList(void) {}
CDelPageExList::~CDelPageExList(void) {}
void CDelPageExList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelPageEx* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CDelPageEx*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CDelPageEx* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelPageEx* p = new CDelPageEx;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CDelPageEx* CDelPageExList::GetAt(POSITION position) { return (CDelPageEx*)CObList::GetAt(position); }
POSITION CDelPageExList::AddHead(CDelPageEx* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelPageExList::AddTail(CDelPageEx* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }

CDelUserList::CDelUserList(void) {}
CDelUserList::~CDelUserList(void) {}
void CDelUserList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelUser* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CDelUser*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CDelUser* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelUser* p = new CDelUser;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CDelUser* CDelUserList::GetAt(POSITION position) { return (CDelUser*)CObList::GetAt(position); }
POSITION CDelUserList::AddHead(CDelUser* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelUserList::AddTail(CDelUser* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }

//----------------------------------------------------------

CDelAddressList::CDelAddressList(void) {}
CDelAddressList::~CDelAddressList(void) {}
void CDelAddressList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelAddress* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		int count = 0;
		ar >> count;
		for (int i = 0; i < count; i++) {
			CDelAddress* p = new CDelAddress;
			p->Serialize(ar);
			AddTail(p);
		}
	}
}

CDelAddress* CDelAddressList::GetAt(POSITION position) { return (CDelAddress*)CObList::GetAt(position); }
POSITION CDelAddressList::AddHead(CDelAddress* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelAddressList::AddTail(CDelAddress* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }


//----------------------------------------------------------

CDelHaendlerAufschlagList::CDelHaendlerAufschlagList(void) {}
CDelHaendlerAufschlagList::~CDelHaendlerAufschlagList(void) {}
void CDelHaendlerAufschlagList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelHaendlerAufschlag* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CDelHaendlerAufschlag*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CDelHaendlerAufschlag* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelHaendlerAufschlag* p = new CDelHaendlerAufschlag;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CDelHaendlerAufschlag* CDelHaendlerAufschlagList::GetAt(POSITION position) { return (CDelHaendlerAufschlag*)CObList::GetAt(position); }
POSITION CDelHaendlerAufschlagList::AddHead(CDelHaendlerAufschlag* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelHaendlerAufschlagList::AddTail(CDelHaendlerAufschlag* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }

CDelHaendlerList::CDelHaendlerList(void) {}
CDelHaendlerList::~CDelHaendlerList(void) {}
void CDelHaendlerList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelHaendler* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CDelHaendler*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CDelHaendler* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelHaendler* p = new CDelHaendler;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CDelHaendler* CDelHaendlerList::GetAt(POSITION position) { return (CDelHaendler*)CObList::GetAt(position); }
POSITION CDelHaendlerList::AddHead(CDelHaendler* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelHaendlerList::AddTail(CDelHaendler* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }

CDelAufschlagList::CDelAufschlagList(void) {}
CDelAufschlagList::~CDelAufschlagList(void) {}
void CDelAufschlagList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelAufschlag* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CDelAufschlag*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CDelAufschlag* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelAufschlag* p = new CDelAufschlag;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CDelAufschlag* CDelAufschlagList::GetAt(POSITION position) { return (CDelAufschlag*)CObList::GetAt(position); }
POSITION CDelAufschlagList::AddHead(CDelAufschlag* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelAufschlagList::AddTail(CDelAufschlag* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }

CDelOrderItemList::CDelOrderItemList(void) {}
CDelOrderItemList::~CDelOrderItemList(void) {}
void CDelOrderItemList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelOrderItem* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CDelOrderItem*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CDelOrderItem* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelOrderItem* p = new CDelOrderItem;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CDelOrderItem* CDelOrderItemList::GetAt(POSITION position) { return (CDelOrderItem*)CObList::GetAt(position); }
POSITION CDelOrderItemList::AddHead(CDelOrderItem* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelOrderItemList::AddTail(CDelOrderItem* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }

CDelFormObjList::CDelFormObjList(void) {}
CDelFormObjList::~CDelFormObjList(void) {}
void CDelFormObjList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelFormObj* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CDelFormObj*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CDelFormObj* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CDelFormObj* p = new CDelFormObj;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CDelFormObj* CDelFormObjList::GetAt(POSITION position) { return (CDelFormObj*)CObList::GetAt(position); }
POSITION CDelFormObjList::AddHead(CDelFormObj* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelFormObjList::AddTail(CDelFormObj* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }


CDelAListList::CDelAListList(void) {}
CDelAListList::~CDelAListList(void) {}
void CDelAListList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CDelAList* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		int count = 0;
		ar >> count;
		for (int i = 0; i < count; i++) {
			CDelAList* p = new CDelAList;
			p->Serialize(ar);
			AddTail(p);
		}
	}
}

CDelAList* CDelAListList::GetAt(POSITION position) { return (CDelAList*)CObList::GetAt(position); }
POSITION CDelAListList::AddHead(CDelAList* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddHead((CObject*)newElement); }
POSITION CDelAListList::AddTail(CDelAList* newElement) { newElement->local &= getLiveViewState(); if (!newElement->remote && !newElement->local) return 0; return CObList::AddTail((CObject*)newElement); }



CUFileList::CUFileList(void) {}
CUFileList::~CUFileList(void) {}
void CUFileList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CUniqueFile* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		int count = 0;
		ar >> count;
		for (int i = 0; i < count; i++) {
			CUniqueFile* p = new CUniqueFile;
			p->Serialize(ar);
			AddTail(p);
		}
	}
}

CUniqueFile* CUFileList::GetAt(POSITION position) { return (CUniqueFile*)CObList::GetAt(position); }
POSITION CUFileList::AddHead(CUniqueFile* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION CUFileList::AddTail(CUniqueFile* newElement) { return CObList::AddTail((CObject*)newElement); }


CWaehrungList::CWaehrungList(void) {}
CWaehrungList::~CWaehrungList(void) {}
void CWaehrungList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CWaehrung* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		int count = 0;
		ar >> count;
		for (int i = 0; i < count; i++) {
			CWaehrung* p = new CWaehrung;
			p->Serialize(ar);
			AddTail(p);
		}
	}
}

CWaehrung* CWaehrungList::GetAt(POSITION position) { return (CWaehrung*)CObList::GetAt(position); }
POSITION CWaehrungList::AddHead(CWaehrung* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION CWaehrungList::AddTail(CWaehrung* newElement) { return CObList::AddTail((CObject*)newElement); }

od_selected_attrib_list::od_selected_attrib_list(void) {}
od_selected_attrib_list::~od_selected_attrib_list(void) {}
void od_selected_attrib_list::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			od_selected_attrib* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		while (GetCount()) { delete RemoveHead(); } // Zunächst die Liste löschen
		int count = 0;
		ar >> count;
		for (int i = 0; i < count; i++) {
			od_selected_attrib* p = new od_selected_attrib;
			p->Serialize(ar);
			AddTail(p);
		}
	}
}

od_selected_attrib* od_selected_attrib_list::GetAt(POSITION position) { return (od_selected_attrib*)CObList::GetAt(position); }
POSITION od_selected_attrib_list::AddHead(od_selected_attrib* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION od_selected_attrib_list::AddTail(od_selected_attrib* newElement) { return CObList::AddTail((CObject*)newElement); }

CAutoGenImageList::CAutoGenImageList(void) {}
CAutoGenImageList::~CAutoGenImageList(void) {}
void CAutoGenImageList::Serialize(CArchive& ar) {
	//AfxMessageBox("TODO: Serialisierung CAutoScaleImageList");
	if (ar.IsStoring()) {	// storing code
		ar << (int)GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CAutoGenImage* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER >= 159) {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CAutoGenImage* p = new CAutoGenImage();
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CAutoGenImage* CAutoGenImageList::GetAt(POSITION position) { return (CAutoGenImage*)CObList::GetAt(position); }
POSITION CAutoGenImageList::AddHead(CAutoGenImage* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION CAutoGenImageList::AddTail(CAutoGenImage* newElement) { return CObList::AddTail((CObject*)newElement); }
POSITION CAutoGenImageList::findByFieldName(CString field) {
	POSITION pos = GetHeadPosition();
	while (pos) {
		if (GetAt(pos)->getField() == field) return pos;
		GetNext(pos);
	}
	return NULL;
}
void CAutoGenImageList::copyElementsByVal(CAutoGenImageList *pCopyTo) {
	POSITION pos = GetHeadPosition();
	while (pos) {
		CAutoGenImage *p = GetAt(pos);
		if (p->getSrc()) {
			CAutoGenImage *pNew = new CAutoGenImage(p);
			pCopyTo->AddTail(pNew);
		}
		GetNext(pos);
	}
}
void CAutoGenImageList::copyElementsByRef(CAutoGenImageList *pCopyTo) {
	POSITION pos = GetHeadPosition();
	while (pos) {
		CAutoGenImage *p = GetAt(pos);
		if (p->getSrc() != "") pCopyTo->AddTail(p);
		GetNext(pos);
	}
}
BOOL CAutoGenImageList::compareLists(CAutoGenImageList *pCompareWith) {
	if (GetCount() != pCompareWith->GetCount()) return FALSE;

	POSITION pos1 = GetHeadPosition();
	POSITION pos2 = pCompareWith->GetHeadPosition();
	while (pos1) {
		CAutoGenImage *p1 = GetAt(pos1);
		CAutoGenImage *p2 = pCompareWith->GetAt(pos2);
		
		if (!p1->compareObjects(p2)) return FALSE;

		GetNext(pos1);
		pCompareWith->GetNext(pos2);
	}
	return TRUE;
}