#pragma once
#include "afx.h"

class CIstoolDoc;
class CStatItem;
class CStatUser;
class CStatSearch;
class CStatSearchList;

class CStatDetailInfo :
	public CObject
{
public:
	CStatDetailInfo(CStatItem* pStat, CIstoolDoc* pDoc);
	CStatDetailInfo(CStatUser* pStat, CIstoolDoc* pDoc);
	CStatDetailInfo(CStatSearch* pStat, CIstoolDoc* pDoc);
	~CStatDetailInfo(void);
	
	CString generateInfoHtml();

protected:
	CIstoolDoc* m_pDoc;
	CObject* m_pObj;

	void getStatInfoByRequest(CStatItem *pStatItem, CString *outTitle, CString *outDescr);
	//int getStatSearchesBySessionid(CString sessionid, CStatSearchList* pOut);
	void writeSessionOverview(CString sessionid, CStdioFile* pFile, CStatItem* pSelected);
	void writeOrderInfo(CString sessionid, CStdioFile* pFile);
};
