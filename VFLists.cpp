#include "stdafx.h"
#include ".\vflists.h"

#include "./visualforms/VFText.h"
#include "./visualforms/VFSeite.h"
#include "./visualforms/VFLine.h"
#include "istool.h"

CVFTextList::CVFTextList(void) {}
CVFTextList::~CVFTextList(void) {}
void CVFTextList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CVFText* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CVFText*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CVFText* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CVFText* p = new CVFText;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CVFText* CVFTextList::GetAt(POSITION position) { return (CVFText*)CObList::GetAt(position); }
POSITION CVFTextList::AddHead(CVFText* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION CVFTextList::AddTail(CVFText* newElement) { return CObList::AddTail((CObject*)newElement); }

CVFSeiteList::CVFSeiteList(void) {}
CVFSeiteList::~CVFSeiteList(void) {}
void CVFSeiteList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CVFSeite* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CVFSeite*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CVFSeite* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CVFSeite* p = new CVFSeite;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CVFSeite* CVFSeiteList::GetAt(POSITION position) { return (CVFSeite*)CObList::GetAt(position); }
POSITION CVFSeiteList::AddHead(CVFSeite* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION CVFSeiteList::AddTail(CVFSeite* newElement) { return CObList::AddTail((CObject*)newElement); }


CVFLineList::CVFLineList(void) {}
CVFLineList::~CVFLineList(void) {}
void CVFLineList::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {	// storing code
		ar << GetCount();
		POSITION pos = GetHeadPosition();
		while (pos) {
			CVFLine* p = GetAt(pos);
			p->Serialize(ar);
			GetNext(pos);
		}
	} else {	// loading code
		if (DOCVER < 153) {
			// Alte Datenstruktur einlesen und in die aktuelle überführen
			CTypedPtrList<CObList, CVFLine*> l;
			l.Serialize(ar);
			POSITION pos = l.GetHeadPosition();
			while (pos) {
				CVFLine* p = l.GetAt(pos);
				AddTail(p);
				l.GetNext(pos);
			}
		} else {
			int count = 0;
			ar >> count;
			for (int i = 0; i < count; i++) {
				CVFLine* p = new CVFLine;
				p->Serialize(ar);
				AddTail(p);
			}
		}
	}
}

CVFLine* CVFLineList::GetAt(POSITION position) { return (CVFLine*)CObList::GetAt(position); }
POSITION CVFLineList::AddHead(CVFLine* newElement) { return CObList::AddHead((CObject*)newElement); }
POSITION CVFLineList::AddTail(CVFLine* newElement) { return CObList::AddTail((CObject*)newElement); }
