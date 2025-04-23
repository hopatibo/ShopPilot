#if !defined(AFX_ISTOOLAUFTRLISTVIEW_H__A491CACB_3A20_46C6_9B8B_0F558B1F7892__INCLUDED_)
#define AFX_ISTOOLAUFTRLISTVIEW_H__A491CACB_3A20_46C6_9B8B_0F558B1F7892__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// IstoolAuftrListView.h : Header-Datei
//
#include "FlatVListCtrl.h"
class CIstoolDoc;
class COrderItem;
class COrderItemInfo;
class CUserData;

#define EDIT_NO_OPERATION	0

#define	EDIT_ITEM_NEW        1
#define EDIT_ITEM_OK         2
#define EDIT_ITEM_OKORIGINAL 3
#define EDIT_ITEM_OKSEARCH   4
#define	EDIT_ITEM_NEW_ABORT  5

#define	 EDIT_SUBKATITEM_OK	 1


#define LVCHANGED ((LVIF_STATE == pNMListView->uChanged) && (LVIS_SELECTED & pNMListView->uNewState))

/////////////////////////////////////////////////////////////////////////////
// Ansicht CIstoolAuftrListView 

class CIstoolAuftrListView : public CView
{
protected:
	           // Dynamische Erstellung verwendet geschützten Konstruktor
	DECLARE_DYNCREATE(CIstoolAuftrListView)
	BOOL in_delete_mode;
// Attribute
public:
	CIstoolAuftrListView();
	void QuitEditOrder(COrderItem *order, int action, int index, COrderItem* save, BOOL bAfterSwitching);
	BOOL DisableOnSelectionChange;
	CFlatVListCtrl m_AuftrList;
	CImageList myImageList;
	CIstoolDoc *m_pdoc;
	CUserData *m_puserdata;
	BOOL isinkundenview;
	static BOOL dirty;
	BOOL m_bViewingSearchResults;
	// Operationen
public:
	void showOrderList();
	void UpdateListData(CUserData *ud);
	void SetupDynColumns();
	void saveListHeader();

	UINT DisableAllItems();
private: 
	
// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CIstoolAuftrListView)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CIstoolAuftrListView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnRclickAuftrag(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEditDelete();
	afx_msg void OnUpdateEditDelete(CCmdUI* pCmdUI);
	afx_msg void OnUpdateAnzeigeXml(CCmdUI* pCmdUI); 
	afx_msg void OnAnzeigeXml(); 
	afx_msg void OnDruckeXml();
	afx_msg void OnKundeAusAuftrag(); 
	afx_msg void OnUpdateKundeAusAuftrag(CCmdUI* pCmdUI); 
	afx_msg void OnUpdateFilePrintPreview(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFilePrint(CCmdUI* pCmdUI);
	afx_msg void OnFilePrint();
	afx_msg void OnFilePrintPreview();
	afx_msg void OnExportXml();
	afx_msg void OnBearbeitenAuftragsuchen();
	DECLARE_MESSAGE_MAP()
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ISTOOLAUFTRLISTVIEW_H__A491CACB_3A20_46C6_9B8B_0F558B1F7892__INCLUDED_
