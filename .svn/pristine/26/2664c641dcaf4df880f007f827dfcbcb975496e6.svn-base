//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// OptUIAct.cpp : implementation file
//

#include "stdafx.h"
#include "OptUIAct.h"
#include "../istool.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COptUIActivationPage property page

IMPLEMENT_DYNCREATE(COptUIActivationPage, CPropertyPage)

COptUIActivationPage::COptUIActivationPage() : CPropertyPage(COptUIActivationPage::IDD)
{
	//{{AFX_DATA_INIT(COptUIActivationPage)
	m_fActivateAXCtls = FALSE;
	m_fActivateDTCs = FALSE;
	m_fActivateJavaApplets = FALSE;
	//}}AFX_DATA_INIT
}

COptUIActivationPage::~COptUIActivationPage()
{
}

void COptUIActivationPage::DoDataExchange(CDataExchange* pDX)
{
	if (pDX->m_bSaveAndValidate == 0)
	{
		m_fActivateAXCtls = ((CIstoolApp*) AfxGetApp())->GetOptions().m_fActivateAXCtls;
		m_fActivateDTCs = ((CIstoolApp*) AfxGetApp())->GetOptions().m_fActivateDTCs;
		m_fActivateJavaApplets = ((CIstoolApp*) AfxGetApp())->GetOptions().m_fActivateJavaApplets;
	}

	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptUIActivationPage)
	DDX_Check(pDX, IDC_UIACTIVEAXCTL, m_fActivateAXCtls);
	DDX_Check(pDX, IDC_UIACTIVEDTC, m_fActivateDTCs);
	DDX_Check(pDX, IDC_UIACTIVEJAVAAPPLET, m_fActivateJavaApplets);
	//}}AFX_DATA_MAP

	if (pDX->m_bSaveAndValidate != 0)
	{
		((CIstoolApp*) AfxGetApp())->GetOptions().m_fActivateAXCtls = m_fActivateAXCtls;
		((CIstoolApp*) AfxGetApp())->GetOptions().m_fActivateDTCs = m_fActivateDTCs;
		((CIstoolApp*) AfxGetApp())->GetOptions().m_fActivateJavaApplets = m_fActivateJavaApplets;
	}
}


BEGIN_MESSAGE_MAP(COptUIActivationPage, CPropertyPage)
	//{{AFX_MSG_MAP(COptUIActivationPage)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COptUIActivationPage message handlers
