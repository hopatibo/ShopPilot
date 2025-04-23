#pragma once

class CWaehrungList;

class CWaehrung : public CObject {
public:
	CWaehrung();
	CWaehrung(unsigned int iID, CString straname, CString strFormat, CString strFreiformat, double dFaktor, int iFormatid = -1);
	CString aname;
	CString format;
	CString freiformat;
	double faktor;
	unsigned int id;
	int formatid;
	virtual void Serialize(CArchive& ar);
	static unsigned int getWaehrungen(CStringList *pOut);
	static CString getStdCurrency(CString strAlias);
	static bool UpdateAllCurrencysToEZB(CString strHauptwaehrung, CWaehrungList* pCurrencys, bool bShowErrors);
};

//class CWaehrungList: public CTypedPtrList<CObList,CWaehrung*> {
//public:
//	virtual ~CWaehrungList() { 
//		while (GetCount()) {
//			CWaehrung* p = RemoveTail();
//			delete p;
//		}
//	}
//};