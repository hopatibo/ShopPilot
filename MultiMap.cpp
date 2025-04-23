// MultiMap.cpp: Implementierung der Klasse CMultiMap.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "catobj.h"
#include "MultiMap.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CMultiMap::CMultiMap()
{

}

CMultiMap::~CMultiMap()
{

}

// erstes Objekt finden
CCatObj* CMultiMap::Find(CString key)
{
	int i = 0;
	CString keystr;
	CCatObj *obj;
	while (1) {
		keystr.Format("%d!_!%s",i,key);
		if(Lookup(keystr,(CObject*&) obj))
			return obj;
		else
			return NULL;
		++i;
	}
}


//mehrere Objekte finden (Intial start = 0)
CCatObj* CMultiMap::Find(CString key, int &start)
{
	CString keystr;
	CCatObj *obj;

	while (1) {
		keystr.Format("%d!_!%s",start,key);
		if(Lookup(keystr,(CObject*&) obj))
		{ 
		  ++start;
		  return obj;
		}
		else
			return NULL;
	}
}

//Anzahl der Objekte finden (Intial start = 0)
int CMultiMap::GetCount(CString key)
{
	CString keystr;
	CCatObj *obj;
	int start = 0;
	while (1) {
		keystr.Format("%d!_!%s",start,key);
		if(Lookup(keystr,(CObject*&) obj))
		    ++start;
		else
			return start+1;
	}
}


// Seitennummer muss auch übereinsteimmen
CCatObj* CMultiMap::Find(CString key, CString pgid)
{
	int i = 0;
	CString keystr;
	CCatObj *obj;
	while (1) {
		keystr.Format("%d!_!%s",i,key);
		if(Lookup(keystr,(CObject*&) obj)) {
			if (((CString)obj->GetPageRef()) == pgid) 
				return obj;
		}
		else
			return NULL;
		++i;
	}
}


void CMultiMap::Insert(CString key,CCatObj* t)
{
	int i = 0;
	CString keystr;
	CCatObj *obj;
	while (1) {
		keystr.Format("%d!_!%s",i,key);
		if(Lookup(keystr,(CObject*&) obj)) {
			if (obj==t) {
				AfxMessageBox("Internal Error: Double entry in map");
				return;
			}
		} else {
		  SetAt(keystr,t);
		  return;
		}
		++i;
	}
}

// Rückgabe 0 = letztes und einziges Element
int CMultiMap::Remove(CString key,CCatObj* t)
{
	int i = 0;
	CString keystr;
	CCatObj *obj, *lastobj;
	while (1) {
		keystr.Format("%d!_!%s",i,key);
		if(Lookup(keystr,(CObject*&) obj)) {
			if (obj==t) {
				RemoveKey(keystr);
				BOOL first = FALSE;
				if (i==0) first = TRUE;
				lastobj = NULL;
				while(1) { // nachfolgende einrücken
					++i;  // dazu letztes Element suchen
					keystr.Format("%d!_!%s",i,key);
					if(!Lookup(keystr,(CObject*&) obj)) {
						if (!lastobj && first) return 0; // war letztes und einziges Element in der Liste 
						if (!lastobj) return 1; // war letztes Element in der Liste 
						keystr.Format("%d!_!%s",--i,key); // eins zurück
						RemoveKey(keystr);
						Insert(key,lastobj); // in Lücke einsetzen
						return 1;
					} else {
						lastobj = obj;
					}
				}
			}
		}
		else {
 			AfxMessageBox("Internal Error: No entry found in map");
			return 2;
		}
		++i;
	}
}
/*
int CMultiMap::Remove(CString key,CCatObj* t)
{
	int i = 0;
	CString keystr;
	CCatObj *obj, *lastobj;
	while (1) {
		keystr.Format("%d!_!%s",i,key);
		if(Lookup(keystr,(CObject*&) obj)) {
			if (obj==t) {
				RemoveKey(keystr);
				BOOL first = FALSE;
				if (i==0) first = TRUE;
				lastobj = NULL;
				while(1) { // nachfolgende einrücken
					++i;
					keystr.Format("%d!_!%s",i,key);
					if(!Lookup(keystr,(CObject*&) obj)) {
						if (!lastobj && first) return 0; // war letztes und einziges Element in der Liste 
						keystr.Format("%d!_!%s",--i,key);
						RemoveKey(keystr);
						Insert(key,lastobj); // in Lücke einsetzen
						return 1;
					} else {
						lastobj = obj;
					}
				}
			}
		}
		else {
 			AfxMessageBox("Internal Error: No entry found in map");
			return 2;
		}
		++i;
	}
}
*/

CMultiMap_ItemToPage::CMultiMap_ItemToPage(UINT hashSize)
{
	InitHashTable(hashSize);
	m_indexes.InitHashTable(hashSize);
}

CMultiMap_ItemToPage::~CMultiMap_ItemToPage(void)
{
}

void CMultiMap_ItemToPage::Insert(CString key,CCatObj* t)
{
	int i = 0;
	CString keystr;
	int intkey = atoi(key);
	CCatObj *obj = NULL;

	if (m_indexes.Lookup(intkey, i)) i++;
	keystr.Format("%d!_!%s",i,key);

	ASSERT(!Lookup(keystr, (CObject*&) obj));
	SetAt(keystr, (CObject*)t);

	m_indexes.SetAt(intkey, i);
}