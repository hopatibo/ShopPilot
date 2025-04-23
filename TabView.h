#ifndef AFX_TABVIEW_H__68B5A7A2_3EAF_11D2_AF41_444553540000__INCLUDED_
#define AFX_TABVIEW_H__68B5A7A2_3EAF_11D2_AF41_444553540000__INCLUDED_

// TabView.h : Header-Datei
//
/////////////////////////////////////////////////////////////////////////////
// Ansicht CTabView 

// Konstanten für die Icons des TreeCtrls
#define I_ROOT				0	// Root
#define I_INDEX_PAGE		1	// 
#define I_ITEM_PAGE			2
#define I_ITEM				3
#define	I_BLANK				4
#define I_STORE				5
#define I_FRAME_CART		6
#define I_FRAME_ORDER		7
#define I_FRAME_NAVI		8
#define I_ITEM_DET			9
//#define I_2				10// Nicht nötig, da Icon für Btn
#define I_FRAME_SEARCH		11
#define I_L_ITEM			12
#define I_L_ITEM_DET		13
#define I_ITEM_NEW			14
#define I_ITEM_VAR			15
#define I_LOGIN				16
#define I_FRAME_MESSAGE		17
#define I_LOGIN_OK_ERR		18
#define I_INFO				19
#define I_SC_INDEX_PAGE		20
#define I_SC_ITEM_PAGE		21
#define I_SC_INFO			22
#define I_SC_LOGIN_OK_ERR	23
#define I_SC_ROOT			24
#define I_SC_LOGIN			25
#define I_L_ITEM_VAR_DET	26
#define I_FRAME_MERCHANT	27
#define I_FORM				28
#define I_DIR				29
#define I_SC_FORM			30
#define I_ALTER_ORDER		33
#define I_SC_ALTER_ORDER	34
#define I_SC_FRAME_CART		35
#define I_SC_FRAME_MESSAGE	36
#define I_SC_FRAME_SEARCH	37

#include "FilesTreeCtrl.h"
#include "LBTabCtrl.h"
#include "TreeCtrlCh.h"

class CMainFrame;
class CIstoolDoc;
class COrderItem;
class CKundenFilter;

#include "Shop.h"

class CTabView : public CView
{
protected:
	CTabView();           // Dynamische Erstellung verwendet geschützten Konstruktor
	DECLARE_DYNCREATE(CTabView)

// Attribute
public:	
	void DoChangeKatalog(TVITEM selectedItem);
	CLBTabCtrl m_tabctrl;
	CTreeCtrlCh m_t_cat;
	CTreeCtrl m_t_stat;
	CTreeCtrl m_t_auftr;
	CTreeCtrlCh m_t_subcat;
	CTreeCtrlCh m_t_kip;

	CImageList img_list_cat;
	CImageList img_list_istate;
	CImageList img_list_subcat;
	CImageList img_list_stat;
	CImageList img_list_auftr;
	CImageList img_list_tab;
	CImageList img_list_files;
	CImageList img_list_kip;
	CFont m_font;

	CFilesTreeCtrl m_t_files;

	HTREEITEM t_userroot;
	
	UINT m_nIDClipispage;
	UINT m_nIDClipisitem;

	int m_active; // Active Tab

	BOOL neue_loginseiten_erlauben; // ist diese Seite vorhanden
	
// Operationen
public:
	static void ShowDlgAlterOrder(CPage* p);

	void OnAuftrEditDelete();
	void AnzeigeFilter(CKundenFilter* f);
	void KundeAusAuftrag(COrderItem* oi); 
	void SwitchTo(UINT page);

	BOOL isFrame(CFrame::FrameType type = CFrame::FT_UNDEF);
	BOOL isPage();
    BOOL isPage(HTREEITEM t);

	BOOL isEditable();
	BOOL isDeletable();
	BOOL isInsertTarget();
	CKundenFilter* isFilterObj();
	BOOL isUserDataorRoot();

	void OnEigenschaftenSub();
	void UpdateSubcat();
	BOOL SubCatDirtyFlag;

	void AddTab(int pos, CTabCtrl* pCtrl, int nId);
	int walk_tree_install(CTreeCtrl& tree,HTREEITEM Parent,
			   char *ref,int sub=0); //subkatalog sub =1
	int walk_tree_install_work(CTreeCtrl& tree,HTREEITEM Parent,
			   char *ref,int sub=0); //subkatalog sub =1
	BOOL walk_tree_check(int level,CTreeCtrl& tree,HTREEITEM Parent, int sub = 0);

	void SetCheckState(CTreeCtrl *tc, HTREEITEM hItem, BOOL hidden, BOOL modified);
	void GetCheckState(CTreeCtrl *tc, HTREEITEM hItem, BOOL &hidden, BOOL &modified);

	void UpdateCat();

	
	BOOL DoesPageExist(int PgNr);

	void MakePageVisible(CPage *p);
	BOOL searchPage(CTreeCtrl *p_tree, HTREEITEM h, CPage *spage, int *count, HTREEITEM *parents);

	void DeletePageRecursive(int nPageID, int &nOutDeletedPages, int &nOutDeletedItems, int &nOutDeletedFormObjs);
	void DeleteItemsFromPage(CPage* pPage, int &nOutDeletedItems);

	CIstoolDoc* GetDocument();
	// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CTabView)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);

	virtual BOOL OnDrop(COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
	virtual DROPEFFECT OnDragEnter(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	virtual void OnDragLeave();
	virtual DROPEFFECT OnDragOver(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);

	//}}AFX_VIRTUAL

// Implementierung
protected:
	virtual ~CTabView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generierte Nachrichtenzuordnungsfunktionen
//protected:
public:
	BOOL IsInsertElem(int insertElem, int parentElem);
	void SetDirCheckRec(HTREEITEM hParent, BOOL bCheck);
	BOOL DeleteItem(HTREEITEM hti = (HTREEITEM)0xFFFFFF);
	BOOL PasteItem(HTREEITEM hParent = (HTREEITEM)0xFFFFFF);
	BOOL CopyItem(HTREEITEM hti = (HTREEITEM)0xFFFFFF);
	CPage* GetSelectedPage(HTREEITEM hti = (HTREEITEM)0xFFFFFF);
	CPage* GetSelectedSubPage(HTREEITEM hti = (HTREEITEM)0xFFFFFF);
	void DeleteDir();
	void CheckArticleSheetForChanges();
	void CheckSubArticleSheetForChanges();
	BOOL m_isVFactive;
	COleDropTarget m_DropTarget;
	CPage* TreeNeuInfoSeite();
	CPage* TreeNeuFormular();
	BOOL DeletePage(CPage* pPage);
	//{{AFX_MSG(CTabView)
	afx_msg void OnRefresh();
	afx_msg void OnUpdateRefresh(CCmdUI* pCmdUI);
	afx_msg void OnDblclkCat(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickCat(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickStat(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblclkSubCat(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblclkAuftr(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickAuftr(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblclkStat(NMHDR* pNMHDR, LRESULT* pResult); 
	afx_msg void OnCheckStateChanged(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSelchangeTab(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeKatalog(NMHDR* pNMHDR, LRESULT* pResult);	
	afx_msg void OnSelchangeSubKatalog(NMHDR* pNMHDR, LRESULT* pResult);	
	afx_msg void OnSelchangeKip(NMHDR* pNMHDR, LRESULT* pResult);	
	afx_msg void OnSelchangeStatistik(NMHDR* pNMHDR, LRESULT* pResult);	
	afx_msg void OnSelchangeAuftrag(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEigenschaften();
	afx_msg void OnEigenschaftenKunde();
	afx_msg void OnEditDelete();
	afx_msg void OnEditCut();
	afx_msg void OnEditPaste();
	afx_msg void OnSchnellansicht();
	afx_msg void OnUpdateNeu(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditDelete(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnUpdateSchnellansicht(CCmdUI* pCmdUI);
	afx_msg void OnBegindrag(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnUpdateEigenschaften(CCmdUI* pCmdUI);
	afx_msg void OnTreeNeuKatalogseite();
	afx_msg void OnUpdateTreeNeuKatalogseite(CCmdUI* pCmdUI);
	afx_msg void OnTreeNeuLoginSeiten();
	afx_msg void OnUpdateTreeNeuLoginSeiten(CCmdUI* pCmdUI);
	afx_msg void OnTreeNeuCustom();
	afx_msg void OnUpdateTreeNeuCustom(CCmdUI* pCmdUI);
	afx_msg void OnTreeNeuBestelllisteSeite();
	afx_msg void OnUpdateTreeNeuBestelllisteSeite(CCmdUI* pCmdUI);
	afx_msg void OnTreeNeuBestellhinweiseSeite();
	afx_msg void OnUpdateTreeNeuBestellhinweiseSeite(CCmdUI* pCmdUI);
	afx_msg void OnTreeNeuInfoSeite();
	afx_msg void OnUpdateTreeNeuInfoSeite(CCmdUI* pCmdUI);
	afx_msg void OnFilePrint();
	afx_msg void OnUpdateFilePrint(CCmdUI* pCmdUI);
	afx_msg void OnFilePrintPreview();
	afx_msg void OnUpdateFilePrintPreview(CCmdUI* pCmdUI);
	afx_msg void OnUpdateBearbeitenSuchen(CCmdUI* pCmdUI);
	afx_msg void OnUpdateBearbeitenSuchenUndErsetzen(CCmdUI* pCmdUI);
	afx_msg void OnBearbeitenSuchen();
	afx_msg void OnBearbeitenSuchenUndErsetzen();
	afx_msg void OnTreeNeuFormular();
	afx_msg void OnUpdateTreeNeuFormular(CCmdUI* pCmdUI);
	afx_msg void OnFilterKundeNeu(); 
	afx_msg void OnAnzeigeFilter(); 
	afx_msg void OnUpdateAnzeigeFilter(CCmdUI* pCmdUI);
	afx_msg void OnSeiteNachOben();
	afx_msg void OnUpdateSeiteNachOben(CCmdUI* pCmdUI);
	afx_msg void OnSeiteNachUnten();
	afx_msg void OnUpdateSeiteNachUnten(CCmdUI* pCmdUI);
	afx_msg void OnTreeNeuOrdner();
	afx_msg void OnUpdateTreeNeuOrdner(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	afx_msg void OnUpdateBerabeitenDateisuchen(CCmdUI *pCmdUI);
	afx_msg void OnBerabeitenDateisuchen();
	afx_msg void OnUpdateBearbeitenPreisanpassung(CCmdUI *pCmdUI);
	afx_msg void OnBearbeitenPreisanpassung();
	afx_msg void OnBearbeitenKundensuchen();
	afx_msg void OnUpdateBearbeitenKundensuchen(CCmdUI *pCmdUI);
	afx_msg void OnBearbeitenAuftragsuchen();
	afx_msg void OnUpdateBearbeitenAuftragsuchen(CCmdUI *pCmdUI);
	afx_msg void OnNeuAlternativerbestellablauf();
	afx_msg void OnUpdateNeuAlternativerbestellablauf(CCmdUI *pCmdUI);
	afx_msg void OnIdrBerichterzeugen();
	afx_msg void OnUpdateIdrBerichterzeugen(CCmdUI *pCmdUI);
	BOOL PreTranslateMessage(MSG* pMsg); 

};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_TABVIEW_H__68B5A7A2_3EAF_11D2_AF41_444553540000__INCLUDED_
