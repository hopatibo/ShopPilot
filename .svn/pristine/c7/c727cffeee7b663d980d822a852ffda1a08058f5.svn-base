#if !defined(AFX_FLATLISTCTRL_H__2162BEB5_A882_11D2_B18A_B294B34D6940__INCLUDED_)
#define AFX_FLATLISTCTRL_H__2162BEB5_A882_11D2_B18A_B294B34D6940__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// FlatListCtrl.h : header file
//

// Konstanten für die Tooltips
#define	TT_KUNDEN		1	// Kundennamen sollen angezeigt werden
#define TT_HAENDLER		2	// Händlernamen "

#include "FlatHeaderCtrl.h"
#include "FlatListCtrlBase.h"

/////////////////////////////////////////////////////////////////////////////
// CFlatListCtrl window
class CIstoolMView;

class CFlatListCtrl : public CFlatListCtrlBase
{
// Construction
public:
	int GetSelIndex();
	CFlatListCtrl();
	// Attributes
public:
	BOOL IgnoreFirst;
// Operations
public:
	int		m_iCol;
	int		m_iType;
	BOOL	m_bAllowTT;		// Werden Tooltips unterstützt?

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFlatListCtrl)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT &cs);
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CFlatListCtrl();

	BOOL InitToolTips(int iTyp, int iCol);

	virtual int OnToolHitTest( CPoint point, TOOLINFO* pTI ) const;
	
	int CellRectFromPoint(CPoint & point, RECT * cellrect, int * col) const;

protected:
public:
	CFlatHeaderCtrl m_wndFlatHeader;
	void SetColumnType(int index, EDataType ctype);
	CString FindTTData(CString toSearch);
	void ReSortItems();

	// Generated message map functions
protected:
	//{{AFX_MSG(CFlatListCtrl)
	afx_msg void OnColumnClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct );
	//}}AFX_MSG
	BOOL OnToolTipNeedText(UINT id, NMHDR * pNMHDR, LRESULT * pResult);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FLATLISTCTRL_H__2162BEB5_A882_11D2_B18A_B294B34D6940__INCLUDED_)
