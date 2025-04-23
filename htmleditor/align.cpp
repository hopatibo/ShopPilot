//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=

// Align.cpp : implementation file
//

#include "stdafx.h"
//#include "CEdit.h"
#include "Align.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAlignDlg dialog


CAlignDlg::CAlignDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAlignDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAlignDlg)
	m_uiX = 0;
	m_uiY = 0;
	//}}AFX_DATA_INIT
}


void CAlignDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAlignDlg)
	DDX_Text(pDX, IDC_ALIGNMENTXPOS, m_uiX);
	DDV_MinMaxUInt(pDX, m_uiX, 0, 1024);
	DDX_Text(pDX, IDC_ALIGNMENTYPOS, m_uiY);
	DDV_MinMaxUInt(pDX, m_uiY, 0, 1024);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAlignDlg, CDialog)
	//{{AFX_MSG_MAP(CAlignDlg)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAlignDlg message handlers
