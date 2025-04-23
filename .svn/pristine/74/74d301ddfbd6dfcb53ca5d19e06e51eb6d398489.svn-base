// PageBDDDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPageBDDDlgSub dialog
#pragma once
#include "vpelistctrl.h"

class CPageExSub;
class CIstoolDoc;

class CPageBDDDlgSub : public CPropertyPage
{
// Construction
public:
	CPageBDDDlgSub(CPage* p, CIstoolDoc* d, int myID = IDD, CWnd* pParent = NULL);   // standard constructor
	BOOL m_bLoaded;

	CString m_VorlagenVerz;
	int myIDD;
	CIstoolDoc* mydoc;
	CPageEx* page;

	virtual void OnOK();

	// Dialog Data
	//{{AFX_DATA(CPageBDDDDg)
	enum { IDD = IDD_SEITEBENUTZDEF };
	CVpeListCtrl m_list1;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPageBDDDlgSub)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPageBDDDlgSub)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
	BOOL m_bItemsDeleteable;
};
