// Synonym.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "util.h"
#include "Synonym.h"
#include ".\synonym.h"
#include "Shop.h"
#include "mylists.h"


// CSynonym
IMPLEMENT_SERIAL(CSynonym,CObject,1)

CSynonym::CSynonym()
{
}

CSynonym::~CSynonym()
{
	new CDelSynonym(GetSynKey());
}

CString CSynonym::GetSynKey()
{
	return m_synKey;
}

CString CSynonym::GetSynonym()
{
	return m_synonym;
}

void CSynonym::SetSynKey(CString key)
{
	if (m_synKey != key)
	{
		Modified = CUtil::GetModiTime();
	}
	m_synKey = key;
}

void CSynonym::SetSynonym(CString syn)
{	
	if (m_synKey != syn)
	{
		Modified = CUtil::GetModiTime();
	}
	m_synonym = syn;
}

void CSynonym::SetModified()
{
	Modified = CUtil::GetModiTime();
}

BOOL CSynonym::isModified(CTime time) {
	if (time <= Modified) 
		return true;
	else return false;
}

// CSynonym-Memberfunktionen

void CSynonym::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << m_synKey;
		ar << m_synonym;
		ar << Modified;
	}
	else
	{	// loading code
		ar >> m_synKey;
		ar >> m_synonym;
		ar >> Modified;
	}
}





/////////////////////////////////////////////////////////////////////////////
// CDelSynonym
// nimmt gelöschte Items für Replizierung auf
//------------------------------------------------------------------------------------
IMPLEMENT_SERIAL(CDelSynonym, CObject, VERSIONABLE_SCHEMA | SCHEMA)

CDelSynonym::CDelSynonym() {
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;
}


CDelSynonym::CDelSynonym(CString key) {
	if (!key.GetLength()) return;

	SynKey = key;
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

CDelSynonym::~CDelSynonym() {
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CDelSynonym::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ) {
		if (local || remote) { // noch nicht repliziert
			ar << SynKey;
			ar << local;
			ar << remote;
		}
	} else {
		ar >> SynKey;
		ar >> local;
		ar >> remote;
	} 
}

	
CDelSynonym* CDelSynonym::root = NULL; //root
CDelSynonymList CDelSynonym::mydellist; //static
