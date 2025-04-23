
//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// InsHTML.cpp : implementation file
//

#include "stdafx.h"

#include "InsHTML.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialog to insert HTML into the document.


CInsertHTMLDlg::CInsertHTMLDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CInsertHTMLDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CInsertHTMLDlg)
	m_strHTML = _T("");
	//}}AFX_DATA_INIT
}


void CInsertHTMLDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CInsertHTMLDlg)
	DDX_Text(pDX, IDC_EDIT1, m_strHTML);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CInsertHTMLDlg, CDialog)
	//{{AFX_MSG_MAP(CInsertHTMLDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInsertHTMLDlg message handlers


