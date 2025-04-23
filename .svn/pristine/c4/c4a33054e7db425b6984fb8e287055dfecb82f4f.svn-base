// VisualFormsLib.h: Schnittstelle für die Klasse CVisualFormsLib.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VISUALFORMSLIB_H__4A5FE135_E4C4_4329_9D29_138F28D8DA9A__INCLUDED_)
#define AFX_VISUALFORMSLIB_H__4A5FE135_E4C4_4329_9D29_138F28D8DA9A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef VF_VFLIB_H_GELADEN
#define VF_VFLIB_H_GELADEN

#define TYPE_POS 1
#define TYPE_NEG 2
#define TYPE_ALL 3

class CPage;
class CFormObj;
class CVFSeite;
class CVFLine;
class CPageList;
class CFormObjList;
class CVFLineList;
class CVFSeiteList;

class CVFLib  
{
public:
	static CFormObj* FindFormBySeitenStr(CString seitennr_a, 
											  int PosNeg,
											  CFormObjList *forms);
	static CPoint ConvToPrint(CPoint p, int logpixelsx, int logpixelsy, int last);
	static CFormObj* FindFormByIdNr(int Id, CFormObjList *forms);

	typedef struct _TVFMaxXYRes {
		int x;
		int y;
	} TVFMaxXYRes;
	
	static TVFMaxXYRes GetMaxSize(CVFLineList *pLines, CVFSeiteList *pSeiten);
	static void CopyList(CObList* pZiel, CObList* pQuelle);
	static CVFLine* FindLineBySeitenStr(CString seitennr_a, CString seitennr_b,
						int PosNeg, CVFLineList *Lines);
	static int PageRefCount(CString seitennr, int type, CVFLineList *Lines);
	static CVFSeite* FindSeiteByPageNr(CString PageNumber, CVFSeiteList *Seiten);
	static CPage* FindPageByPageNr(CString PageNumber, CPageList *Pages);
	CVFLib();
	virtual ~CVFLib();

};
#endif
#endif // !defined(AFX_VISUALFORMSLIB_H__4A5FE135_E4C4_4329_9D29_138F28D8DA9A__INCLUDED_)
