#ifndef FTPTRCTRL_H_
#define FTPTRCTRL_H_
// FtpTrCtl.h : header file
//

// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (C) 1992-1997 Microsoft Corporation
// All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

#include "afxinet.h"

/////////////////////////////////////////////////////////////////////////////
// CFtpTrCtl window

class CFtpTrCtl : public CTreeCtrl
{
// Construction
public:
	void PopulateTree(CFtpConnection* pConnection = NULL,
	const CString& strDir = CString((LPCTSTR) NULL));
	CFtpTrCtl();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFtpTrCtl)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CFtpTrCtl();

	// Generated message map functions
protected:
	CFtpConnection* m_pFtpConnection;

	//{{AFX_MSG(CFtpTrCtl)
	afx_msg void OnDestroy();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif