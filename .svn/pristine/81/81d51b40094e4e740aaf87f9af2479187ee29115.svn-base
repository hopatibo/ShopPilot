#if !defined(AFX_ISTOOLAUFTRSVIEW_H__2E3EDC25_C66B_44A4_B551_04CD80E8DBA6__INCLUDED_)
#define AFX_ISTOOLAUFTRSVIEW_H__2E3EDC25_C66B_44A4_B551_04CD80E8DBA6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// IstoolAuftrSView.h : Header-Datei
//

class COrderItemInfo;
#include "IstoolAuftrListView.h"

/////////////////////////////////////////////////////////////////////////////
// Ansicht CIstoolAuftrSView 
// erzeugt einen stat. Splitter mit zwei Views 

class CIstoolAuftrSView : public CIstoolAuftrListView
{
public:
	CIstoolAuftrSView(); 
	DECLARE_DYNCREATE(CIstoolAuftrSView)

// Attribute
public:
	//CSplitterWnd m_wndSplitter;
	//COrderItemInfo* m_pOrderItemInfo;
	//CIstoolAuftrListView* m_pIstoolAuftrListView;

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CIstoolAuftrSView)
	protected:
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CIstoolAuftrSView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CIstoolAuftrSView)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
/*	afx_msg void OnFilePrint();
	afx_msg void OnUpdateFilePrint(CCmdUI* pCmdUI);
	afx_msg void OnFilePrintPreview();
	afx_msg void OnUpdateFilePrintPreview(CCmdUI* pCmdUI);
*/	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ISTOOLAUFTRSVIEW_H__2E3EDC25_C66B_44A4_B551_04CD80E8DBA6__INCLUDED_
