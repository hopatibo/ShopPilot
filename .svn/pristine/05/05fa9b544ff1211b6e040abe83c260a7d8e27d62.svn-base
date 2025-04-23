#pragma once

#define EDIT_NO_OPERATION		0

#define	EDIT_ITEM_NEW			1
#define EDIT_ITEM_OK			2
//#define EDIT_ITEM_OKORIGINAL	3
//#define EDIT_ITEM_OKSEARCH	4
#define	EDIT_ITEM_NEW_ABORT		5

class CIstoolDoc;
class CHaendlerData;

#include "flatlistctrl.h"

class CIstoolMVMerch : public CView
{
	DECLARE_DYNCREATE(CIstoolMVMerch)

protected:
	CIstoolMVMerch();           // Dynamische Erstellung verwendet geschützten Konstruktor
	virtual ~CIstoolMVMerch();
	COleDropTarget m_DropTarget;

public:
	CFlatListCtrl m_ctrlList;
	void List_insertMerch(CHaendlerData* pHaendler, int i);
	void List_build();
	void QuitEditMerch(CHaendlerData *i, int action, int index=-1, CHaendlerData *save=NULL, BOOL bAfterSwitching = FALSE);
	BOOL m_bIsChanging;	
	BOOL DisableOnSelectionChange; //ChangeItem igorieren
	UINT m_nIDClipisitem;
	CImageList myImageList;
	int m_active;
	CIstoolDoc* GetDocument();
	CHaendlerData* createNewMerch();
	BOOL isNewMerchAvailable();
	BOOL isDeletableHaendler();
	int getNextFreeHid(int nTryThisHIDFirst = 0);

	virtual void OnDraw(CDC* pDC);      // Überladen, um diese Ansicht darzustellen
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnRclick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void List_OnItemchanged(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void List_OnMerchCopy();
	afx_msg void List_OnMerchPaste();
	afx_msg void List_OnMerchDel();
	afx_msg void List_OnUpdateMerchCopy(CCmdUI *pCmdUI);
	afx_msg void List_OnUpdateMerchPaste(CCmdUI *pCmdUI);
	afx_msg void List_OnUpdateMerchDel(CCmdUI *pCmdUI);
	afx_msg void List_OnRclickMerch(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void List_OnToggleStd();
	afx_msg void List_OnUpdateToggleStd(CCmdUI *pCmdUI);
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
};


