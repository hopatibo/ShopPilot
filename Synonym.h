#pragma once

#include "mylists.h"

// CSynonym-Befehlsziel

class CSynonym : public CObject
{
	DECLARE_SERIAL(CSynonym)
public:
	CSynonym();
	virtual ~CSynonym();

protected:
	CString m_synKey;
	CString m_synonym; 
	CTime Modified;

public:
	CString GetSynKey();
	CString GetSynonym();
	void SetSynKey(CString key);
	void SetSynonym(CString syn);
	void SetModified();
	BOOL isModified(CTime time);
	virtual void Serialize(CArchive& ar);
};

class CDelSynonym : public CObject
{
protected:
	DECLARE_SERIAL(CDelSynonym)
public:
	CString SynKey;
	int local;
	int remote;
	CDelSynonym(CString SynKey);
	CDelSynonym();
	~CDelSynonym();
	static CDelSynonym* root; //root
	CDelSynonym *next;
	CDelSynonym *prev;
public:
	virtual void Serialize( CArchive& ar );

	static 	CDelSynonymList mydellist;
};
