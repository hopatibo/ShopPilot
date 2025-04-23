#if !defined(AFX_ISTOOLRVKUNDEN_H__CFA2CC3F_8E81_450B_8981_D3494F3CDB41__INCLUDED_)
#define AFX_ISTOOLRVKUNDEN_H__CFA2CC3F_8E81_450B_8981_D3494F3CDB41__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// IstoolRVKunden.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Formularansicht CIstoolRVKunden 

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "KundenSheet.h"
#include "formviewex.h"
class CIstoolDoc;

class CIstoolRVKunden : public CFormViewEx
{
protected:
	CToolTipCtrl m_tooltip;
	void AnnehmenSwitch();
	CIstoolRVKunden();           // Dynamische Erstellung verwendet geschützten Konstruktor
	DECLARE_DYNCREATE(CIstoolRVKunden)
	
// Formulardaten
public:
	//{{AFX_DATA(CIstoolRVKunden)
	enum { IDD = IDD_ARTIKEL_OPTIONEN2 };
	CBitmapButton	m_prev;
	CBitmapButton	m_next;
	//}}AFX_DATA

CIstoolDoc* GetDocument();

// Operationen
public:
	void ResetSheet(void);
	void SetButtonStatus();
	BOOL m_bInitialPaint;			// Erstmaliges Zeichnen
	void ResizeNow();
	CKundenSheet* UpdatePropSheet(CUserData* u, int index=-1, int action = 0, CUserData *save=NULL);
	void DrawButtons();
	void SetTitle(CString title);
	void SaveSheet();

// Formulardaten
public:
	CKundenSheet *m_pSheet;
	CString m_title;

	int m_index; //Zwischenspeicher
	CUserData *m_save; //Zwischenspeicher
	int m_action; //Zwischenspeicher

private:
	CFont m_font;
	LOGFONT m_lf;
	
// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CIstoolRVKunden)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht
	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CIstoolRVKunden();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CIstoolRVKunden)
		afx_msg int  OnCreate(LPCREATESTRUCT lpCreateStruct);
		afx_msg void OnSize(UINT nType, int cx, int cy);
		afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
		afx_msg void OnAbbrechen();
		afx_msg void OnAnnehmen();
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

#endif // AFX_ISTOOLRVKUNDEN_H__CFA2CC3F_8E81_450B_8981_D3494F3CDB41__INCLUDED_
