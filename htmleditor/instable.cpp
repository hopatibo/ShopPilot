//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// InsTableDlg.cpp : implementation file
//

#include "stdafx.h"
#include "InsTable.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInsertTableDlg dialog


CInsertTableDlg::CInsertTableDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CInsertTableDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CInsertTableDlg)
	m_uiCols = 0;
	m_uiRows = 0;
	m_strCaption = _T("");
	m_strCellTagAttrs = _T("");
	m_strTableTagAttrs = _T("");
	//}}AFX_DATA_INIT
}


void CInsertTableDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CInsertTableDlg)
	DDX_Text(pDX, IDC_INSTABLECOLS, m_uiCols);
	DDV_MinMaxUInt(pDX, m_uiCols, 1, 99);
	DDX_Text(pDX, IDC_INSTABLEROWS, m_uiRows);
	DDV_MinMaxUInt(pDX, m_uiRows, 1, 99);
	DDX_Text(pDX, IDC_INSTABLECAPTION, m_strCaption);
	DDX_Text(pDX, IDC_INSTABLECELLTAGATTRS, m_strCellTagAttrs);
	DDX_Text(pDX, IDC_INSTABLETABLETAGATTRS, m_strTableTagAttrs);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CInsertTableDlg, CDialog)
	//{{AFX_MSG_MAP(CInsertTableDlg)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInsertTableDlg message handlers
