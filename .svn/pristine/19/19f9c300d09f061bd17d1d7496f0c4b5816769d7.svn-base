#if !defined(AFX_FlatVListCTRL_H__2162BEB5_A882_11D2_B18A_B294B34D6940__INCLUDED_)
#define AFX_FlatVListCTRL_H__2162BEB5_A882_11D2_B18A_B294B34D6940__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// FlatVListCtrl.h : header file
//

#define DRAW_USER				1
#define DRAW_ORDER				2
#define DRAW_STATITEM			3
#define DRAW_STATITEMCUSTOMER	4
#define DRAW_STATITEMDOWNLOAD	5
#define DRAW_STATITEMORDER		6
#define DRAW_STATITEMSEARCH		7
#define DRAW_USER_SEARCH		8
#define DRAW_STATITEMSEARCHNF	9
#define DRAW_KIP				10

#include "FlatHeaderCtrl.h"
#include "FlatListCtrlBase.h"

typedef int (__cdecl *GENERICCOMPAREFN)(const void * elem1, const void * elem2);

/////////////////////////////////////////////////////////////////////////////
// CFlatVListCtrl window
class CIstoolMView;

class CFlatVListCtrl : public CFlatListCtrlBase
{
// Construction
public:
	CFlatVListCtrl();

	// Attributes
public:
	static BOOL bSortAscending;
	static EDataType SortType;
	static CString SortColName;
	// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFlatVListCtrl)
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT &cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CFlatVListCtrl();

public:
	CFlatHeaderCtrl m_wndFlatHeader;
	BOOL InitToolTips(int iTyp, int iCol);

	int		m_iCol;
	int		m_iType;
	BOOL	m_bAllowTT;		// Werden Tooltips unterstützt?

	void SetColumnType(int index, EDataType ctype);

	void addItem(CObject *o, int nIndex = -1);
	void insertItem(CObject *o,int i);
	void deleteItem(int i, BOOL redraw=TRUE);
	void deleteAllItems();
	void redraw();
	int findItem(CObject *o);
 	void set_draw_type(int);
	int get_draw_type();
	int	GetSelIndex();
	void ReSortItems();


private:
	static int m_draw_type_static;
	int m_draw_type;

public:
   	CArray<CObject*, CObject*> pArray; 
	virtual long GetItemData(int i);

	void Sort(GENERICCOMPAREFN pfnCompare = Compare);
//	static int Compare(const void* lParam1, const void* lParam2);

	// Generated message map functions
protected:
	//{{AFX_MSG(CFlatVListCtrl)
	afx_msg void OnColumnClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct );
	afx_msg void OnGetdispinfo(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG

	static int __cdecl Compare(const void* lParam1, const void* lParam2);
	BOOL OnToolTipNeedText(UINT id, NMHDR * pNMHDR, LRESULT * pResult);

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void PreSubclassWindow();

};





/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FlatVListCTRL_H__2162BEB5_A882_11D2_B18A_B294B34D6940__INCLUDED_)
