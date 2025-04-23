#pragma once
#include "afxcoll.h"
class CVFText;
class CVFSeite;
class CVFLine;

class CVFTextList: public CObList {
public:
	CVFTextList(void);
	~CVFTextList(void);
	virtual void Serialize(CArchive& ar);
	virtual CVFText* GetAt(POSITION position);
	virtual POSITION AddHead(CVFText* newElement);
	virtual POSITION AddTail(CVFText* newElement);
};

class CVFSeiteList: public CObList {
public:
	CVFSeiteList(void);
	~CVFSeiteList(void);
	virtual void Serialize(CArchive& ar);
	virtual CVFSeite* GetAt(POSITION position);
	virtual POSITION AddHead(CVFSeite* newElement);
	virtual POSITION AddTail(CVFSeite* newElement);
};

class CVFLineList: public CObList {
public:
	CVFLineList(void);
	~CVFLineList(void);
	virtual void Serialize(CArchive& ar);
	virtual CVFLine* GetAt(POSITION position);
	virtual POSITION AddHead(CVFLine* newElement);
	virtual POSITION AddTail(CVFLine* newElement);
};
