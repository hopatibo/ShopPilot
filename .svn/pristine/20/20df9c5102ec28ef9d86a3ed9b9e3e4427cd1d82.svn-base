// ViewTab.h: Schnittstelle für die Klasse CViewTab.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VIEWTAB_H__B193359B_7B8A_4AE7_8B9C_D923FA19147B__INCLUDED_)
#define AFX_VIEWTAB_H__B193359B_7B8A_4AE7_8B9C_D923FA19147B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define CVT_HEIGHT			19

class CViewTabElem;

class CViewTab  
{
public:
	void DelAllTabs();
	void SetElemStatus(int index, int status);
	void SwitchedTo(int index);
	CViewTabElem* GetElem(CView* pView);
	int HitTest(CPoint p);	
	int m_RectWidth;				// Standard-Breite
	int m_Height;					// Höhe der Reiter
	
	CObList m_ElemList;

	void AddElem(CString name, CView* pView, int index);

	void Draw(CDC* pDC);
	CViewTab();
	virtual ~CViewTab();

private:
	CFont m_font;
	LOGFONT m_lf;

	COLORREF m_rgb_hintergrund;
	COLORREF m_rgb_black;
	COLORREF m_rgb_white;
	COLORREF m_rgb_gray;
	COLORREF m_rgb_system;

	CPen* m_pen_black;
	CPen* m_pen_white;
	CPen* m_pen_background;
	CPen* m_pen_gray;

	CBrush* m_br_white;
	CBrush* m_br_background;
};

#endif // !defined(AFX_VIEWTAB_H__B193359B_7B8A_4AE7_8B9C_D923FA19147B__INCLUDED_)
