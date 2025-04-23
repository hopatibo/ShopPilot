// PropertyPageExt.h: Schnittstelle für die Klasse CPropertyPageExt.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PROPERTYPAGEEXT_H__F2DC1323_9128_4C48_9E21_BD119CC64109__INCLUDED_)
#define AFX_PROPERTYPAGEEXT_H__F2DC1323_9128_4C48_9E21_BD119CC64109__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CPropertyPageExt : public CPropertyPage  
{
public:
	enum enable { EnableAll = 0, EnableAllButCombo = 1, EnableNone = 2 };
	int m_iEnabled;
	
	CPropertyPageExt(UINT idd);
	virtual ~CPropertyPageExt();
	virtual void EnableDialog(BOOL enable=TRUE);
	virtual void ResizeCtrls(int width,int height) = 0;
	int m_editid;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL IsModified(void);
	void SetModified(BOOL bModified = TRUE);

private:
	BOOL m_bModified;

public:
	virtual BOOL OnSetActive();
};

class CComboBoxExt : public CComboBox
{	
public:
	CComboBoxExt();
	virtual ~CComboBoxExt();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};


class CCatAttribData;
class CCatAttribList;
//Hilfsklasse für Dialoge mit benutzerdef. Feldern
class CNVBuffer {
public:
	CString value;
	CCatAttribData *ad;
	CNVBuffer* next;

	CNVBuffer();

	static void CreateCopiedList(CCatAttribData *ad,CNVBuffer **buffer);
	static BOOL AreListsEuqal(CCatAttribList *adl, CNVBuffer *siebuf);
	static void DeleteBuffer(CNVBuffer **p);
	static void AddBuffer(CNVBuffer **buffer, CString value, CCatAttribData* ad);
};

/////////////////////////////////////////////////////////////////////////////
// Hilfsklasse Varianten in Subkatalog, wegen nicht modalem Property Sheet
class CSubItem;

class CSubItemExBuf {
public:
	CSubItem *si; 
	CString Price;
	CString Description;
	CSubItemExBuf* next;

	CSubItemExBuf();
	static void CreateCopiedList(CSubItem *si,CSubItemExBuf **buffer);
	static BOOL AreListsEuqal(CSubItem *si, CSubItemExBuf *siebuf);
	static void DeleteBuffer(CSubItemExBuf **p);
	static void AddBuffer(CSubItemExBuf **buffer, CString price, CString descr, CSubItem *si);
};



#endif // !defined(AFX_PROPERTYPAGEEXT_H__F2DC1323_9128_4C48_9E21_BD119CC64109__INCLUDED_)
