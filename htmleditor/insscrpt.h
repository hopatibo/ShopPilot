//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=

#if !defined(AFX_INSSCRPT_H__97E4D473_C9B8_11D1_B4AB_00A0C959BB15__INCLUDED_)
#define AFX_INSSCRPT_H__97E4D473_C9B8_11D1_B4AB_00A0C959BB15__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// InsScrpt.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInsertScriptDlg dialog
#include "../resource.h"
class CInsertScriptDlg : public CDialog
{
// Construction
public:
	CInsertScriptDlg(CWnd* pParent = NULL);   // standard constructor
	virtual BOOL OnInitDialog( );

// Dialog Data
	//{{AFX_DATA(CInsertScriptDlg)
	enum { IDD = IDD_INSERTSCRIPT };
	CButton	m_CbJavaScript;
	CString	m_strScript;
	//}}AFX_DATA

	BOOL m_bVB;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInsertScriptDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
	
// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CInsertScriptDlg)
	afx_msg void OnJavascript();
	afx_msg void OnVbscript();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INSSCRPT_H__97E4D473_C9B8_11D1_B4AB_00A0C959BB15__INCLUDED_)
