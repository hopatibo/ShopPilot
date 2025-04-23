// SPAdminView.h : Schnittstelle der Klasse CSPAdminView
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_SPADMINVIEW_H__B36B3FE3_2DFB_4BF7_9D56_01B8BEA72867__INCLUDED_)
#define AFX_SPADMINVIEW_H__B36B3FE3_2DFB_4BF7_9D56_01B8BEA72867__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define MH_NEWUSER			1
#define MH_EDITUSER			2
#define MH_DELUSER			3
#define MH_DUBLICATEUSER	4
#define MH_EDITCOPY			5
#define MH_EDITCUT			6
#define MH_EDITPASTE		7

class CSPAdminDoc;

class CSPAdminView : public CListView
{
protected: // Nur aus Serialisierung erzeugen
	CSPAdminView();
	DECLARE_DYNCREATE(CSPAdminView)

// Attribute
public:
	CSPAdminDoc* GetDocument();

// Operationen
public:
	bool m_bInitialized;
// Überladungen
	// Vom Klassenassistenten generierte Überladungen virtueller Funktionen
	//{{AFX_VIRTUAL(CSPAdminView)
	public:
	virtual void OnDraw(CDC* pDC);  // überladen zum Zeichnen dieser Ansicht
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual void OnInitialUpdate(); // das erste mal nach der Konstruktion aufgerufen
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementierung
public:
	bool DuplicateUser(CAdmUser* pUser);		
	CAdmUser* m_pMemUser;						// "Zwischenablage (1 Benutzer)" 
	void RedrawList();
	virtual ~CSPAdminView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generierte Message-Map-Funktionen
protected:
	//{{AFX_MSG(CSPAdminView)
	afx_msg void OnNewuser();
	afx_msg void OnEdituser();
	afx_msg void OnDeluser();
	afx_msg void OnUpdateEdituser(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDeluser(CCmdUI* pCmdUI);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnDublicateuser();
	afx_msg void OnUpdateDublicateuser(CCmdUI* pCmdUI);
	afx_msg void OnEditCut();
	afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
	afx_msg void OnEditCopy();
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnEditPaste();
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // Testversion in SPAdminView.cpp
inline CSPAdminDoc* CSPAdminView::GetDocument()
   { return (CSPAdminDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // !defined(AFX_SPADMINVIEW_H__B36B3FE3_2DFB_4BF7_9D56_01B8BEA72867__INCLUDED_)
