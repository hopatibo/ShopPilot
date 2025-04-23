// DiagrammView.h : Schnittstelle der Klasse CDiagrammView
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_DIAGRAMMVIEW_H__0892BE5C_467D_41AF_9CE9_8B65342E4F11__INCLUDED_)
#define AFX_DIAGRAMMVIEW_H__0892BE5C_467D_41AF_9CE9_8B65342E4F11__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef VF_VFVIEW_H_GELADEN
#define VF_VFVIEW_H_GELADEN

//#include <afxcoll.h>
#include "VFSeite.h"
#include "VFLine.h"	// Hinzugefügt von der Klassenansicht
#include "../mylists.h"
#include "../VFLists.h"

#define MODUS_NORMAL 0
#define MODUS_LINIEPOS 1
#define MODUS_LINIENEG 2
#define MODUS_FORMULAR START_FORM_PAGE
#define MODUS_INFOSEITE START_INFO_PAGE
#define MODUS_TEXT 4
#define MODUS_TEXTRESIZE 5

class CPage;
class CFormObj;
class CIstoolDoc;
class CVFText;

class CVFView : public CScrollView
{
protected: // Nur aus Serialisierung erzeugen
	CVFView();
	DECLARE_DYNCREATE(CVFView)

// Attribute
public:
	CIstoolDoc *m_pIstoolDoc;							// Pointer auf CIstoolDoc
	CFormObjList *m_pForms;		// Liste aller CFormObj
	CPageList *m_pPages;			// Liste aller CPage
	CVFSeiteList *m_pSeiten;		// Liste aller CVFSeite
	CVFLineList *m_pLines;		// Liste aller CVFLine
	CVFTextList *m_pTexts;		// Liste aller CVFText
private:
	CPoint MausPos;
	BOOL Eingefangen;									// Capture-Flag
	HCURSOR m_MouseCursor_Linie;
	HCURSOR m_MouseCursor_Normal;
	HCURSOR m_MouseCursor_Seite;
	HCURSOR m_MouseCursor_Versch;
	HCURSOR m_MouseCursor_LinieOK;
	HCURSOR m_MouseCursor_Text;
	HCURSOR m_MouseCursor_TextResize;
// Operationen
public:

// Überladungen
	// Vom Klassenassistenten generierte Überladungen virtueller Funktionen
	//{{AFX_VIRTUAL(CDiagrammView)
	public:
	virtual void OnDraw(CDC* pDC);  // überladen zum Zeichnen dieser Ansicht
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void Serialize(CArchive& ar);
	protected:
	virtual void OnInitialUpdate(); // das erste mal nach der Konstruktion aufgerufen
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual void OnPrint( CDC* pDC, CPrintInfo* pInfo );
	//}}AFX_VIRTUAL

// Implementierung
public:
	void ResizeWindow();
	void CenterPage(CPage* pPage);
	CPage* m_pPage1;
	void PosSeitenErstmals(CVFSeiteList *pseiten);
	int UpdateSelektion(CPoint *point);
	void SeitenEigenschaften(CPage* p);
	void ReloadAll();
	void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	void SetToNormalModus();
	CPoint m_LastPoint,
		   m_LastPointPaint;
	CObject* m_pSelectedObj;				// Das selektierte Objekt
	void SetAllUnselected(CObject* pAusser);
	int m_aktModus;
	TVFAbstand m_AktMinAbst;
	CPoint* m_pCurPoint;
	
	virtual ~CVFView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generierte Message-Map-Funktionen
protected:
	//{{AFX_MSG(CDiagrammView)
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//afx_msg void OnBtnZeigerVerschieben();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnNeueInfoSeite();
	afx_msg void OnNeueFormSeite();
	afx_msg void OnSeiteloeschen();
	afx_msg void OnUpdateSeiteloeschen(CCmdUI* pCmdUI);
	afx_msg void OnLiniebegradigen();
	afx_msg void OnUpdateLiniebegradigen(CCmdUI* pCmdUI);
	afx_msg void OnLinieloeschen();
	afx_msg void OnUpdateLinieloeschen(CCmdUI* pCmdUI);
	afx_msg void OnConnneg();
	afx_msg void OnUpdateConnneg(CCmdUI* pCmdUI);
	afx_msg void OnConnpos();
	afx_msg void OnUpdateConnpos(CCmdUI* pCmdUI);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSeiteEigenschaften();
	afx_msg void OnUpdateSeiteEigenschaften(CCmdUI* pCmdUI);
	afx_msg void OnNeuerText();
	afx_msg void OnTextEigenschaften();
	afx_msg void OnTextLoeschen();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // !defined(AFX_DIAGRAMMVIEW_H__0892BE5C_467D_41AF_9CE9_8B65342E4F11__INCLUDED_)
