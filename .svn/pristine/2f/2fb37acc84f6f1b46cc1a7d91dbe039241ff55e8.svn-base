// PageDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPageDlg dialog
#pragma once

#include "resource.h"

class CPage;
class CIstoolDoc;
class CPageDlg : public CPropertyPage
{
// Construction
public:
	int import;
	CString m_VorlagenVerz;
	int myIDD;
	CIstoolDoc* mydoc;
	CPage* page;
	CPageDlg(CPage* p, CIstoolDoc* d, int myID = IDD, CWnd* pParent = NULL);   // standard constructor
	CImageList myImageList_N;
	CBitmap m_img;
	CString m_old_idnr;
	CString	m_idnr;
	int m_min_page_nr;
	int m_max_page_nr;



// Dialog Data
	//{{AFX_DATA(CPageDlg)
	enum { IDD = IDD_SEITE };
	CListCtrl	m_layout;
	CString	m_description;
	CString	m_picture;
	CString	m_template;
	int 	m_iidnr;
	CString	m_titel;
	CString	m_icon;
	BOOL	m_onlineseite;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPageDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPageDlg)
	virtual void OnCancel();
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnCancelMode();
	afx_msg void OnBildAusw();
	afx_msg void OnVorlAusw();
	afx_msg void OnEditvorlage();
	afx_msg void OnEditbild();
	afx_msg void OnIconAusw();
	afx_msg void OnEditicon();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
	BOOL m_bItemsDeleteable;
	CString m_seo_url;
};
