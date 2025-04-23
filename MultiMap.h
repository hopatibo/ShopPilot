// MultiMap.h: Schnittstelle für die Klasse CMultiMap.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MULTIMAP_H__E372D315_25F5_49E3_BA3C_9E9CBDDA667C__INCLUDED_)
#define AFX_MULTIMAP_H__E372D315_25F5_49E3_BA3C_9E9CBDDA667C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CCatObj;

class CMultiMap : public CMapStringToOb  
{
public:
	CMultiMap();
	virtual ~CMultiMap();
	int GetCount(CString key);
	CCatObj* Find(CString key);
	CCatObj* Find(CString key, int &start);
	CCatObj* Find(CString key, CString pgid);
	virtual void Insert(CString key,CCatObj* t);
	int Remove(CString key,CCatObj* t);
};

/*
	Klasse ausschliesslich zur Zuordnung Item <-> Page
*/
class CMultiMap_ItemToPage : public CMultiMap
{
public:
	CMultiMap_ItemToPage(UINT hashSize = 499141);
	~CMultiMap_ItemToPage(void);
	virtual void Insert(CString key,CCatObj* t);

	CMap<int, int, int, int> m_indexes;
};

#endif // !defined(AFX_MULTIMAP_H__E372D315_25F5_49E3_BA3C_9E9CBDDA667C__INCLUDED_)
