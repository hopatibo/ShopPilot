#pragma once


/////////////////////////////////////////////////////////////////////////////
// CLVEdit 

class CLVEdit : public CEdit
{
// Construction
public:
	CLVEdit() :m_x(0),m_y(0) {}

// Attributes
public:
	int m_x;
	int m_y;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLVEdit)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CLVEdit() {};

	// Generated message map functions
protected:
	//{{AFX_MSG(CLVEdit)
	afx_msg void OnWindowPosChanging(WINDOWPOS FAR* lpwndpos);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

// CMultiEditListCtrl
/*
	Von CListCtrl abgeleitete Klasse 
	Erlaubt die Bearbeitung aller Felder und nicht nur der Felder in der ersten Spalte
*/

class CMultiEditListCtrl : public CListCtrl
{
	DECLARE_DYNAMIC(CMultiEditListCtrl)

protected:
	int		m_cx;
	BOOL	m_nEdit;
	LPCTSTR MakeShortString(CDC* pDC,LPCTSTR lpszLong,int nColumnLen); 

	CLVEdit	m_LVEdit;
	
public:
	CMultiEditListCtrl();
	virtual ~CMultiEditListCtrl();

protected:
	DECLARE_MESSAGE_MAP()
public:
	
protected:
	
public:
	afx_msg void OnLvnBeginlabeledit(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndlabeledit(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclk(NMHDR *pNMHDR, LRESULT *pResult);
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDIS);
};


