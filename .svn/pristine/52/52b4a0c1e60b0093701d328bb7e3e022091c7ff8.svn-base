#ifndef AFX_ISTOOLMVIEW_H__6F3420E2_41E1_11D2_AF41_444553540000__INCLUDED_
#define AFX_ISTOOLMVIEW_H__6F3420E2_41E1_11D2_AF41_444553540000__INCLUDED_

// IstoolMView.h : Header-Datei
//
class CIstoolDoc;
class CPage;
class CItem;
class CSubItem;
class COrderItem;
class CStatItem;
class CStatUser;
class CStatSearch;
class COrderList;
class CSuchenDlg;

#include "FlatListCtrl.h"
#include "FlatVListCtrl.h"
#include "OrderItemInfo.h"

/////////////////////////////////////////////////////////////////////////////
// Ansicht CIstoolMView 
//

// Neu seit: HTMLEditor
#define EDIT_NO_OPERATION	0

#define	EDIT_ITEM_NEW        1
#define EDIT_ITEM_OK         2
#define EDIT_ITEM_OKORIGINAL 3
#define EDIT_ITEM_OKSEARCH   4
#define	EDIT_ITEM_NEW_ABORT  5

#define	 EDIT_SUBKATITEM_OK	 1

// Ende neu
class CIstoolMView : public CView
{
public:
	CIstoolMView();           // Dynamische Erstellung verwendet geschützten Konstruktor
	DECLARE_DYNCREATE(CIstoolMView)

// Attribute
public:
	// Neu seit: HTMLEditor
	void OnEigenschaftenView(BOOL org);
	// wird aufgerufen, wenn das Editiren im nicht modalen Dialog beendet ist 
	void QuitEditItem(CItem *i, int action, int index=-1,CPage *editpage=NULL, CItem *save=NULL, BOOL bAfterSwitching = FALSE);
	void QuitEditSubkatItem(CItem *i, int action, int index, CPage *editpage=NULL);

	BOOL m_bIsChanging;
	
	BOOL DisableOnSelectionChange; //ChangeItem igorieren
	// Ende neu
	UINT m_nIDClipisitem;

	CFlatListCtrl m_IstoolSubView;
	CFlatListCtrl m_IstoolView;
	CFlatListCtrl m_IstoolSearchView;

	CFlatVListCtrl m_StatView;
	CFlatVListCtrl m_StatViewOrder;
	CFlatVListCtrl m_StatViewCustomer;
	CFlatVListCtrl m_StatViewSearch;
	CFlatVListCtrl m_StatViewSearchNF; // Neuer View für "nicht gefunden"
	CFlatListCtrl m_StatViewDownload;
	CFlatListCtrl m_StatViewReport;

	CStringList m_isin_list; //Für Aufbau des Views. Keine Doppelten Suchworte

	CImageList myImageList_S;
	CImageList myImageList_N;
	CImageList myImageList;
	int m_active;

	typedef struct _printpage {
		CStringList lines;
		int pagenr;
	} printpage;
	CPtrList m_printpage_list;

	void DumpItemList(CString msg, int nIndex, CObject* pObj);

protected:
	COleDropTarget m_DropTarget;

private:
	CPage* m_selectedPage;
	CSuchenDlg* m_suchen_dlg;
	CItem* m_selectedItem;

// Operationen
public:
	int  UpdateItemInList(CItem* pItemToUpdate, CListCtrl* pListToUpdate);
	void insertSubCat(CItem *item,int i,CFlatListCtrl* view, BOOL update=false);
	void insertCat(CItem *item,int i);
	void insertSearchCat(CItem* it,int i,BOOL subcat);
	void insertList(COrderList *item,int i);
	void insert_newCat(CItem *x,int index);
	void showViewSubCat(CPage* page=NULL);
	void showViewCat(CPage* page=NULL);
	void showViewEmpty();

	void showViewStat();
	void showViewStatOrders();
	void showViewStatCustomer();
	void showViewStatSearch();
	void showViewStatSearchNF(); // cru: Suche nichts gefunden
	void showViewDownload();
	void showViewReport();
	void ShowView(int i);
	void showViewSearchResults(CSuchenDlg* param);
	
	void insertStatItem(CStatItem *si,int i);
	void insertStatItemOrder(CStatItem *si,int i);
	void insertStatItemCustomer(CStatUser *si,int i);
	void insertStatItemSearch(CStatSearch *si,int i);
	void insertStatItemSearchNF(CStatSearch *si, int i);
	void insertStatItemDownload(CStatItem *si,int i);

	// Aktuelle Einstellung der Listenheader für Serialisierung sichern
	void saveListHeader();
	void RemoveDynColumns();
	void SetupDynColumns();
	void refreshView();

	int SelectSearchArticle(int i, CItem *it, CSuchenDlg * param);
	CFlatListCtrl* GetActiveListCtrl();

	BOOL IsHauptKatArtikel(int index, CFlatListCtrl* ctrl);

// Eindeutigen Namen finden und eintragen
	void UniqeSitem(CSubItem *u);
	void UniqeItem(CItem *u);

// reports
	void CreateReport();
	CString SaveReport(CString buffer, CString name);
	void SetIdentifier(CString &buffer,CString identifier, int value);
	void SetIdentifier(CString &buffer,CString identifier, float value);
	void SetIdentifier(CString &buffer,CString identifier, CString val);
	void SetIdentifier_peruser(CString &buffer,CString identifier, int value, int user);
	void SetIdentifier_peruser(CString &buffer,CString identifier, float value, int user);
	void SetIdentifier_perpage(CString &buffer,CString identifier, int value, int page);
	void SetIdentifier_perpage(CString &buffer,CString identifier, float value, int page);
	void ShowReport();

	void ReportVerlaufBesucher(CString reportname);
	void ReportVerlaufUmsatz(CString reportname);

	void DoToggleSubSichtbar(bool mit_verknuepfungen);
	void DoToggleSubOriginal(bool mit_verknuepfungen);

// CStatItem-Info-Ausgabe	
	void ShowStatinfo(CStatItem* pStatItem, CStatUser* pStatUser, CStatSearch* pStatSearch);
public:
	CIstoolDoc* GetDocument();
// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CIstoolMView)
	public:
	virtual void OnInitialUpdate();
	virtual DROPEFFECT OnDragEnter(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	virtual BOOL OnDrop(COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
	virtual DROPEFFECT OnDragOver(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CIstoolMView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
public:
	//{{AFX_MSG(CIstoolMView)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDblclk(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblclkSub(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblclkSearchArticle(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickSearchArticle(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickSub(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickReports(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickSearchNF(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEigenschaften();
	afx_msg void OnEigenschaftenEx();
	afx_msg void OnToggleSubSichtbar();
	afx_msg void OnToggleSubOriginal();
	afx_msg void OnNeu();
	afx_msg void OnEditDelete();
	afx_msg void OnEditCopy();
	afx_msg void OnEditCut();
	afx_msg void OnEditPaste();
	afx_msg void OnBegindrag(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditDelete(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnSchnellansicht();
	afx_msg void OnUpdateSchnellansicht(CCmdUI* pCmdUI);
	afx_msg void OnUpdateNeu(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEigenschaften(CCmdUI* pCmdUI);
	afx_msg void OnEditRestore();
	afx_msg void OnUpdateEditRestore(CCmdUI* pCmdUI);
	afx_msg void OnEditSavesortorder();
	afx_msg void OnUpdateEditSavesortorder(CCmdUI* pCmdUI);
	afx_msg void OnVerknkopie();
	afx_msg void OnUpdateVerknkopie(CCmdUI* pCmdUI);
	afx_msg void OnBearbeitenSuchen();
	afx_msg void OnBearbeitenSuchenUndErsetzen();
	afx_msg void OnOriginal();
	afx_msg void OnUpdateOriginal(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFilePrint(CCmdUI* pCmdUI);
	afx_msg void OnSeiteAnzeigen();
	afx_msg void OnUpdateSeiteAnzeigen(CCmdUI* pCmdUI);
	afx_msg void OnItemchanged(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSubItemchanged(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

//Printing
protected:
	POSITION nPrintPos;
	int m_iVerticalSize; //  Vertical page size - see OnBeginPrinting()
	CFont m_HeadingFont;  // used to set the font that will be used in the heading of each page
	CFont m_BodyFont2;     // used to set the font that will be used for the body of each page
	CStringList m_PrintStrings;
	BOOL endeflag;

	int m_nLastSelectedReport;

// Generated message map functions
protected:
	void PrintPageHeader(CDC*, CPrintInfo* );
	//void FillStringList();

public:
	CRect m_rcPrintRect;
	void ExFilePrint();
	void ExFilePrintPreview();
	void ShowRightView(void);
	afx_msg void OnEinfSuchenundersetzen();
	afx_msg void OnUpdateEinfSuchenundersetzen(CCmdUI *pCmdUI);
	afx_msg void OnSelectAll();
	afx_msg void OnUpdateSelectAll(CCmdUI *pCmdUI);
	afx_msg void OnBearbeitenPreisanpassung();
	afx_msg void OnItemUp();
	afx_msg void OnItemDown();
	afx_msg void OnUpdateItemUp(CCmdUI *pCmdUI);
	afx_msg void OnUpdateItemDown(CCmdUI *pCmdUI);
	
	afx_msg void OnEsdDialog();
	afx_msg void OnUpdateEsdDialog(CCmdUI *pCmdUI);
	afx_msg void OnSubSichtbarVk();
	afx_msg void OnSubOriginalVk();
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_ISTOOLMVIEW_H__6F3420E2_41E1_11D2_AF41_444553540000__INCLUDED_
