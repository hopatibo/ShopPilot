#if !defined(AFX_IstoolRVSubkat_H__4C5CE67C_F1C0_4A11_A27B_177DABEFB6E2__INCLUDED_)
#define AFX_IstoolRVSubkat_H__4C5CE67C_F1C0_4A11_A27B_177DABEFB6E2__INCLUDED_

#include "ViewTab.h"	// Hinzugefügt von der Klassenansicht
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// IstoolRVSubkat.h : Header-Datei


class CItem;
class CItemExSheet;
class CIstoolDoc;
class CPage;

#include "formviewex.h"

/////////////////////////////////////////////////////////////////////////////
// Ansicht CIstoolRVSubkat 

class CIstoolRVSubkat : public CFormViewEx
{
private:
	CFont m_font;
	LOGFONT m_lf;
protected:
	CToolTipCtrl m_tooltip;
	CIstoolRVSubkat();           // Dynamische Erstellung verwendet geschützten Konstruktor
	DECLARE_DYNCREATE(CIstoolRVSubkat)

// Attribute
public:
	void ResetSheet(void);
	void UpdateButtons();
	//{{AFX_DATA(CIstoolRVSubkat)
	enum { IDD = IDD_ARTIKEL_OPTIONEN2 };
	CBitmapButton	m_prev;
	CBitmapButton	m_next;
	//}}AFX_DATA

	CIstoolDoc* GetDocument();

// Operationen
public:
	BOOL m_bInitialPaint;			// Erstmaliges Zeichnen
	void ResizeNow();
	// index = Viewindex, save = optional verknpft. Artikel
	CItemExSheet* UpdatePropSheet(CItem *i, int index=-1, int action = 0, CPage *editpage = NULL, CItem *save=NULL);
	void DrawButtons();
	void SetTitle(CString title);
	void SaveSheet();

// Formulardaten
public:
	int m_iShowWindows;
	CItemExSheet *m_pSheet;
	CString m_title;

	int m_index; //Zwischenspeicher
	CItem *m_save; //Zwischenspeicher
	int m_action; //Zwischenspeicher
	CPage *m_editpage; //Aktuelle Seite Zwischensepeicher

	
// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CIstoolRVSubkat)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht
	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CIstoolRVSubkat();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CIstoolRVSubkat)
		afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
		afx_msg void OnSize(UINT nType, int cx, int cy);
		afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
		afx_msg void OnAbbrechen();
		afx_msg void OnAnnehmen();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
public:
	afx_msg void OnNext();
	afx_msg void OnPrev();
	DECLARE_MESSAGE_MAP()
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_IstoolRVSubkat_H__4C5CE67C_F1C0_4A11_A27B_177DABEFB6E2__INCLUDED_
