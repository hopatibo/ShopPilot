
//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// InsScrpt.cpp : implementation file
//

#include "stdafx.h"
#include "InsScrpt.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInsertScriptDlg dialog


CInsertScriptDlg::CInsertScriptDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CInsertScriptDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CInsertScriptDlg)
	m_strScript = _T("");
	//}}AFX_DATA_INIT
	m_bVB = FALSE;
}


void CInsertScriptDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CInsertScriptDlg)
	DDX_Control(pDX, IDC_JAVASCRIPT, m_CbJavaScript);
	DDX_Text(pDX, IDC_SCRIPTEDIT, m_strScript);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CInsertScriptDlg, CDialog)
	//{{AFX_MSG_MAP(CInsertScriptDlg)
	ON_BN_CLICKED(IDC_JAVASCRIPT, OnJavascript)
	ON_BN_CLICKED(IDC_VBSCRIPT, OnVbscript)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInsertScriptDlg message handlers

void CInsertScriptDlg::OnJavascript() 
{
	m_bVB = FALSE;
}

void CInsertScriptDlg::OnVbscript() 
{
	m_bVB = TRUE;
}

BOOL CInsertScriptDlg::OnInitDialog ()
{
	CDialog::OnInitDialog();
	m_CbJavaScript.SetCheck(1);
	return TRUE;
}
