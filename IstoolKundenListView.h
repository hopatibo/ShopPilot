#if !defined(AFX_ISTOOLKundenListVIEW_H__A491CACB_3A20_46C6_9B8B_0F558B1F7892__INCLUDED_)
#define AFX_ISTOOLKundenListVIEW_H__A491CACB_3A20_46C6_9B8B_0F558B1F7892__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// IstoolKundenListView.h : Header-Datei
//
#include "FlatVListCtrl.h"
class CIstoolDoc;
class CUserData;
class CIstoolAuftrListView;
class CKundenFilter;

// Neu seit: HTMLEditor
#define EDIT_NO_OPERATION	0

#define	EDIT_ITEM_NEW        1
#define EDIT_ITEM_OK         2
#define EDIT_ITEM_OKORIGINAL 3
#define EDIT_ITEM_OKSEARCH   4
#define	EDIT_ITEM_NEW_ABORT  5

// Ende neu
/////////////////////////////////////////////////////////////////////////////
// Ansicht CIstoolKundenListView 

class CIstoolKundenListView : public CView
{
protected:
	UINT	DisableAllItems();
	CIstoolKundenListView();           // Dynamische Erstellung verwendet geschützten Konstruktor
	DECLARE_DYNCREATE(CIstoolKundenListView)

// Attribute
public:
	BOOL DisableOnSelectionChange;
	CFlatVListCtrl m_KundenList;
	CImageList myImageList;
	CIstoolDoc *m_pdoc;
	CIstoolAuftrListView* m_pKundenAuftrListView;
	void OnEigenschaften();
	void QuitEditUser(CUserData *u, int action, int index, CUserData* save, BOOL bAfterSwitching);
	void SetupDynColumns();
	void saveListHeader();
	void draw_user(int index, int subindex);
	void DoEditDelete();
	
private:
	BOOL in_delete_mode;

	// Operationen
public:
	void showKundenList(CKundenFilter* f = NULL);

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CIstoolKundenListView)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CIstoolKundenListView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CIstoolKundenListView)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSelchangeAuftrag(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEditDelete();
	afx_msg void OnUpdateEditDelete(CCmdUI* pCmdUI);
	afx_msg void OnRclickKunde(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblclickKunde(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnNeuerkunde();
	afx_msg void OnUpdateNeuerkunde(CCmdUI* pCmdUI);
	afx_msg void OnSendMail();
	afx_msg void OnUpdateSendMail(CCmdUI* pCmdUI);
	afx_msg void OnBegindrag(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnResetUserid();
	afx_msg void OnUpdateResetUserid(CCmdUI *pCmdUI);
	afx_msg void OnBearbeitenKundensuchen();
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ISTOOLAUFTRLISTVIEW_H__A491CACB_3A20_46C6_9B8B_0F558B1F7892__INCLUDED_
