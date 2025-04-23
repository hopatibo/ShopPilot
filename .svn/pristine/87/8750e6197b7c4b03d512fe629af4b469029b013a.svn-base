// Seite.h: Schnittstelle für die Klasse CSeite.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SEITE_H__A85F8A8E_8A09_4FCF_9234_8D54ADF06DB0__INCLUDED_)
#define AFX_SEITE_H__A85F8A8E_8A09_4FCF_9234_8D54ADF06DB0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef VF_VFSEITE_H_GELADEN
#define VF_VFSEITE_H_GELADEN

#include "VFGraphikObj.h"

class CPage;
class CVFSeite:public CVFGraphikObj 
{
	DECLARE_SERIAL(CVFSeite)
public:
	CPoint m_Durchmesser;					
	CString m_UDC;
	CString m_Seitennummer;
	virtual void Serialize(CArchive& ar);
	CRgn* GetRgn();
	CPage* GetPage();
	void SetPage(CPage* pPage);
	
	BOOL ClickedOnElement(CPoint *point);
	CPoint GetMiddlePoint();
	void SetRectCoords(CPoint middlePoint);
	CRect GetRectCoords();
	
	void SetMiddlePoint(CPoint point);
	void Zeichne(CDC* pDC, CDC *pViewDC, BOOL ausg, int _den_);//, CClientDC* dc);
	CVFSeite(int typ = 0);
	virtual ~CVFSeite();

private:
	CPage* m_pPage;
	CBitmap m_BildInfo, m_BildFormular;
	CString m_Beschriftung;
	CRect m_Rect;
	CRgn* m_Rgn;
};


#endif
#endif // !defined(AFX_SEITE_H__A85F8A8E_8A09_4FCF_9234_8D54ADF06DB0__INCLUDED_)
