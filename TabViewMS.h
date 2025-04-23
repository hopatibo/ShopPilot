#if !defined(AFX_TABVIEWMS_H__30373626_6B8B_45BF_B2FD_F028F45E73DA__INCLUDED_)
#define AFX_TABVIEWMS_H__30373626_6B8B_45BF_B2FD_F028F45E73DA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TabViewMS.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Ansicht CTabViewMS 

class CTabViewMS : public CView
{
public:
	CTabViewMS(CWnd* pParent = NULL);           // Dynamische Erstellung verwendet geschützten Konstruktor
	DECLARE_DYNCREATE(CTabViewMS)

// Attribute
public:

// Operationen
public:
	CWnd* m_pParent;
	void Zeichne(CDC* pDC);
	int m_tabHeight;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CTabViewMS)
	protected:
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht
	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CTabViewMS();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CTabViewMS)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein und entfernt diese.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_TABVIEWMS_H__30373626_6B8B_45BF_B2FD_F028F45E73DA__INCLUDED_
