// LineWithText.h: Schnittstelle für die Klasse CLineWithText.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LINEWITHTEXT_H__8922E498_DDCD_415B_93BF_DAEE7A405D30__INCLUDED_)
#define AFX_LINEWITHTEXT_H__8922E498_DDCD_415B_93BF_DAEE7A405D30__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef VF_VFLINE_H_GELADEN
#define VF_VFLINE_H_GELADEN

#include "VFGraphikObj.h"

typedef struct _TVFAbstand {
	double abstand;
	CPoint point1;
	CPoint point2;
	CPoint SchnittPunkt;
	CObject* m_pLineObj;
} TVFAbstand;

#define TOLERANZBEREICH 2

class CFormObj;
class CPage;
class CVFSeite;

class CVFLine:public  CVFGraphikObj
{
	DECLARE_SERIAL(CVFLine)

public:
	void InsertPointBetween(CPoint p1, CPoint p2, CPoint newPoint);
	void DrawArrow(CDC *pdc,CPoint m_One, CPoint m_Two, double Par
				   );
	void SetLastPoint(CPoint point);
	void SetFirstPoint(CPoint point);
	int m_PosNeg;
	BOOL m_Dummy;
	//CPoint* m_PointArray;
	virtual void Serialize(CArchive& ar);
	void SetFormObj(CFormObj* pForm);
	CFormObj* GetFormObj();
	CString GetPrevPage();
	void SetPrevPage(CString x);
	CString GetNextPage();
	void SetNextPage(CString x);
	void Begradigen();
	//BOOL m_IsSelected;
	CVFSeite* GetLastSeite();
	CVFSeite* GetFirstSeite();
	void SetLastSeite(CVFSeite* pObj);
	void SetFirstSeite(CVFSeite* pObj);
	void Zeichne(CDC *pDC, BOOL ausg, int _den_);
	int MaxX(int x1, int x2);
	int MinX(int x1, int x2);
	double dabs(double x);
	TVFAbstand GetAbstand(CPoint* point);
	void AddPoint(CPoint point);
	CPoint* ClickedPoint(CPoint point);
	CVFLine();
	virtual ~CVFLine();

//private:
//	CPoint m_P1, m_P2;

	CFormObj* m_pFormObj;
	CString m_StrNextPage;
	CString m_StrPrevPage;
	CVFSeite* m_pFirstSeite;
	CVFSeite* m_pLastSeite;
//	TAbstand m_MinAbst;
	int m_Radius;
	CObList* m_pPoints;
protected:
};
#endif
#endif // !defined(AFX_LINEWITHTEXT_H__8922E498_DDCD_415B_93BF_DAEE7A405D30__INCLUDED_)
