#if !defined(AFX_ISTOOLKipListView_H__A491CACB_3A20_46C6_9B8B_0F558B1F7892__INCLUDED_)
#define AFX_ISTOOLKipListView_H__A491CACB_3A20_46C6_9B8B_0F558B1F7892__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// IstoolKipListView.h : Header-Datei
//
#include "FlatVListCtrl.h"
class CIstoolDoc;
class CIstoolKipListView;
class CKip;

// Neu seit: HTMLEditor
#define EDIT_NO_OPERATION	0

#define	EDIT_ITEM_NEW        1
#define EDIT_ITEM_OK         2
#define EDIT_ITEM_OKORIGINAL 3
#define EDIT_ITEM_OKSEARCH   4
#define	EDIT_ITEM_NEW_ABORT  5

// Ende neu
/////////////////////////////////////////////////////////////////////////////
// Ansicht CIstoolKipListView 

class CIstoolKipListView : public CView
{
protected:
	UINT	DisableAllItems();
	CIstoolKipListView();           // Dynamische Erstellung verwendet geschützten Konstruktor
	DECLARE_DYNCREATE(CIstoolKipListView)

// Attribute
public:
	BOOL DisableOnSelectionChange;
	CFlatVListCtrl m_KipListCtrl;
	CImageList myImageList;
	CIstoolDoc *m_pdoc;
	void OnEigenschaften();
	void QuitEditKip(CKip *ko, int action, int index, CKip* save, BOOL bAfterSwitching);
	void SetupDynColumns();
	void saveListHeader();
	CBitmap m_bmPinup, m_bmPindown;
	void SwitchPinState();

private:
	BOOL in_delete_mode;

	// Operationen
public:
	void showKipList();

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CIstoolKipListView)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CIstoolKipListView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CIstoolKipListView)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSelchangeKip(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEditDelete();
	afx_msg void OnUpdateEditDelete(CCmdUI* pCmdUI);
	afx_msg void OnRclickKip(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblclickKip(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnNeuerkip();
	afx_msg void OnUpdateNeuerkip(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnResetUserid();
	afx_msg void OnUpdateResetUserid(CCmdUI *pCmdUI);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ISTOOLAUFTRLISTVIEW_H__A491CACB_3A20_46C6_9B8B_0F558B1F7892__INCLUDED_
