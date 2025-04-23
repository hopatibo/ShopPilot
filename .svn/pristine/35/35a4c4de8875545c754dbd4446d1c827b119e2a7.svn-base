//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=

// Nudge.cpp : implementation file
//

#include "stdafx.h"
//#include "CEdit.h"
#include "Nudge.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNudgeDlg dialog


CNudgeDlg::CNudgeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNudgeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNudgeDlg)
	m_uiX = 0;
	m_uiY = 0;
	//}}AFX_DATA_INIT
}


void CNudgeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNudgeDlg)
	DDX_Text(pDX, IDC_NUDGEXPOS, m_uiX);
	DDV_MinMaxUInt(pDX, m_uiX, 0, 512);
	DDX_Text(pDX, IDC_NUDGEYPOS, m_uiY);
	DDV_MinMaxUInt(pDX, m_uiY, 0, 512);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNudgeDlg, CDialog)
	//{{AFX_MSG_MAP(CNudgeDlg)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNudgeDlg message handlers
