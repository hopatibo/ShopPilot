#if !defined(AFX_ISTOOLRIGHTVIEW_H__4C5CE67C_F1C0_4A11_A27B_177DABEFB6E2__INCLUDED_)
#define AFX_ISTOOLRIGHTVIEW_H__4C5CE67C_F1C0_4A11_A27B_177DABEFB6E2__INCLUDED_

#include "ViewTab.h"	// Hinzugefügt von der Klassenansicht
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// IstoolRightView.h : Header-Datei
//
//#include "TabViewMS.h"
//#include "HTMLView.h"
class CArtikelOptionenView;
class CCEditView;
class CIstoolDoc;
class CHTMLView;
/////////////////////////////////////////////////////////////////////////////
// Ansicht CIstoolRightView 

class CIstoolRightView : public CView
{
protected:
	CIstoolRightView();           // Dynamische Erstellung verwendet geschützten Konstruktor
	DECLARE_DYNCREATE(CIstoolRightView)

// Attribute
public:
	CSplitterWnd m_wndSplitter;
	CArtikelOptionenView* m_pArtikelView;
	CCEditView* m_pEditView;
	CIstoolDoc* GetDocument();

// Operationen
public:
	void Redraw();
	
// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CIstoolRightView)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht
	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CIstoolRightView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CIstoolRightView)
		afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
		afx_msg void OnSize(UINT nType, int cx, int cy);
		afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ISTOOLRIGHTVIEW_H__4C5CE67C_F1C0_4A11_A27B_177DABEFB6E2__INCLUDED_
