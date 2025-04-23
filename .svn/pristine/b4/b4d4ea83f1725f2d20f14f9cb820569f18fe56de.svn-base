#if !defined(AFX_FILESMVIEW_H__5D521132_E1B8_4EEF_9EEC_FC33059D025F__INCLUDED_)
#define AFX_FILESMVIEW_H__5D521132_E1B8_4EEF_9EEC_FC33059D025F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FilesMView.h : Header-Datei
//
/////////////////////////////////////////////////////////////////////////////
// Ansicht CFilesMView 
#include "resource.h"


#include "filesflatlistctrl.h"

class CFilesMView : public CView
{
protected:
	CFilesMView();           // Dynamische Erstellung verwendet geschützten Konstruktor
	DECLARE_DYNCREATE(CFilesMView)

// Attribute
public:
	CImageList m_ImgList, m_ImgListEx;
	CFilesFlatListCtrl m_ListCtrl;
// Operationen
public:
	void EditSelectedResultItem();
	CIstoolDoc* GetDocument();

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CFilesMView)
	public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	virtual void OnInitialUpdate();
	protected:
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht
	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CFilesMView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CFilesMView)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDblclkSearch(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRClickSearch(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnItemchanged(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnFilesedit();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_FILESMVIEW_H__5D521132_E1B8_4EEF_9EEC_FC33059D025F__INCLUDED_
