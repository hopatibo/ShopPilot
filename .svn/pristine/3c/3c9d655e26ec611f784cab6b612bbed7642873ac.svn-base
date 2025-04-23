// PageBDDDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPageBDDDlg dialog
#pragma once
#include "vpelistctrl.h"
#include "afxcmn.h"
#include "resize.h"

class CPage;
class CIstoolDoc;

class CPageBDDDlg : public CResizePropertyPage
{
// Construction
public:
	CPageBDDDlg(CPage* p, CIstoolDoc* d, int myID = IDD, CWnd* pParent = NULL);   // standard constructor
	BOOL m_bLoaded;

	CString m_VorlagenVerz;
	int myIDD;
	CIstoolDoc* mydoc;
	CPage* page;

	virtual void OnOK();

	// Dialog Data
	//{{AFX_DATA(CPageBDDDDg)
	enum { IDD = IDD_SEITEBENUTZDEF };
	CVpeListCtrl m_list1;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPageBDDDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPageBDDDlg)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
	BOOL m_bItemsDeleteable;
	BOOL m_bfirst_onsize;
};
