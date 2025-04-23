#if !defined(AFX_ARTIKELOPTIONENVIEW_H__EF4B3755_B0C0_415A_8570_E7715498BE21__INCLUDED_)
#define AFX_ARTIKELOPTIONENVIEW_H__EF4B3755_B0C0_415A_8570_E7715498BE21__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ArtikelOptionenView.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Formularansicht CArtikelOptionenView 

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CItemSheet;
class CItem;
class CIstoolDoc;
class CPage;
#include "formviewex.h"

// View der das Sheet beinhaltet
class CArtikelOptionenView : public CFormViewEx
{
	DECLARE_DYNCREATE(CArtikelOptionenView)

protected:
	CArtikelOptionenView();

private:
	CToolTipCtrl m_tooltip;
	CFont m_font;
	LOGFONT m_lf;
// Formulardaten
public:
	void ResetSheet(void);
	enum calledBy {
		KatalogView		= 0,
		ExplorerView	= 1
	};
	int m_iCalledBy;

	CBitmap m_bmPinup, m_bmPindown;
	void AnnehmenSwitch();
	CItemSheet *m_pSheet;
	CString m_title;

	int m_index; //Zwischenspeicher
	CItem *m_save; //Zwischenspeicher
	int m_action; //Zwischenspeicher
	CPage *m_editpage; //Aktuelle Seite Zwischensepeicher

	CIstoolDoc* p_doc;
	void SaveSheet();

	BOOL	m_bPinned;

	//{{AFX_DATA(CArtikelOptionenView)
	enum { IDD = IDD_ARTIKEL_OPTIONEN1 };
	CButton			m_btnCrossitem;
	CStatic			m_staticPin;
	CBitmapButton	m_prev;
	CBitmapButton	m_next;
	//}}AFX_DATA


// Operationen
public:
	void SwitchPinState();
	void SetButtonStatus();
	BOOL m_bInitialPaint;			// Erstmaliges Zeichnen
	void ResizeNow();
	// index = Viewindex, save = optional verknpft. Artikel
	CItemSheet* UpdatePropSheet(CItem *i, int index=-1, int action = 0, CPage *editpage = NULL, CItem *save=NULL, int calledBy = 0);
	void DrawButtons();
	void SetTitle(CString title);

	CBitmapButton m_ButtonPrev,m_ButtonNext;
// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CArtikelOptionenView)
	public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual void OnDraw(CDC* pDC);
	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CArtikelOptionenView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CArtikelOptionenView)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnAbbrechen();
	afx_msg void OnAnnehmen();
	afx_msg void OnImagePin();
	afx_msg void OnCrossitem();
	//}}AFX_MSG
public:
	afx_msg void OnNext();
	afx_msg void OnPrev();
	DECLARE_MESSAGE_MAP()
	
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif
