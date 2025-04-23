//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// OptMisc.cpp : implementation file
//

#include "stdafx.h"
#include "OptMisc.h"
#include "../istool.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COptMiscPage property page

IMPLEMENT_DYNCREATE(COptMiscPage, CPropertyPage)

COptMiscPage::COptMiscPage() : CPropertyPage(COptMiscPage::IDD)
{
	//{{AFX_DATA_INIT(COptMiscPage)
	m_fShowBorders = FALSE;
	m_fOverwriteMode = FALSE;
	//}}AFX_DATA_INIT
}

COptMiscPage::~COptMiscPage()
{
}

void COptMiscPage::DoDataExchange(CDataExchange* pDX)
{
	if (pDX->m_bSaveAndValidate == 0)
	{
		m_fShowBorders = ((CIstoolApp*) AfxGetApp())->GetOptions().m_fShowBorders;
		m_fOverwriteMode = ((CIstoolApp*) AfxGetApp())->GetOptions().m_fOverwriteMode;
	}

	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptMiscPage)
	DDX_Check(pDX, IDC_MISCSHOWBORDERS, m_fShowBorders);
	//}}AFX_DATA_MAP

	if (pDX->m_bSaveAndValidate != 0)
	{
		((CIstoolApp*) AfxGetApp())->GetOptions().m_fShowBorders = m_fShowBorders;
		((CIstoolApp*) AfxGetApp())->GetOptions().m_fOverwriteMode = m_fOverwriteMode;
	}
}


BEGIN_MESSAGE_MAP(COptMiscPage, CPropertyPage)
	//{{AFX_MSG_MAP(COptMiscPage)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COptMiscPage message handlers
