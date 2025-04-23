#if !defined(AFX_ISTOOLKUNDENSVIEW_H__2E3EDC25_C66B_44A4_B551_04CD80E8DBA6__INCLUDED_)
#define AFX_ISTOOLKUNDENSVIEW_H__2E3EDC25_C66B_44A4_B551_04CD80E8DBA6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// IstoolAuftrSView.h : Header-Datei
//

class COrderItemInfo;
class CIstoolAuftrListView;
class CIstoolKundenListView;

/////////////////////////////////////////////////////////////////////////////
// Ansicht CIstoolKundenSView 
// erzeugt einen stat. Splitter mit zwei Views 

class CIstoolKundenSView : public CView
{
public:
	CIstoolKundenSView(); 
	DECLARE_DYNCREATE(CIstoolKundenSView)

// Attribute
public:
	CSplitterWnd m_wndSplitter;
	CIstoolAuftrListView* m_pIstoolKundenAuftrListView;
	CIstoolKundenListView* m_pIstoolKundenListView;
	COrderItemInfo* m_pOrderItemInfo;

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CIstoolKundenSView)
	protected:
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CIstoolKundenSView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CIstoolKundenSView)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
/*	afx_msg void OnFilePrint();
	afx_msg void OnUpdateFilePrint(CCmdUI* pCmdUI);
	afx_msg void OnFilePrintPreview();
	afx_msg void OnUpdateFilePrintPreview(CCmdUI* pCmdUI);
*/	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	virtual void OnUpdate(CView* /*pSender*/, LPARAM /*lHint*/, CObject* /*pHint*/);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ISTOOLKUNDENSVIEW_H__2E3EDC25_C66B_44A4_B551_04CD80E8DBA6__INCLUDED_
