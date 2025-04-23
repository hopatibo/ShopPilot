//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// OptFilter.cpp : implementation file
//

#include "stdafx.h"
//#include "CEdit.h"
#include "OptFiltr.h"
#include "../istool.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COptFilterPage property page

IMPLEMENT_DYNCREATE(COptFilterPage, CPropertyPage)

COptFilterPage::COptFilterPage() : CPropertyPage(COptFilterPage::IDD)
{
	//{{AFX_DATA_INIT(COptFilterPage)
	m_filterASP = FALSE;
	m_filterDTCs = FALSE;
	m_filterRetainFormat = FALSE;
	//}}AFX_DATA_INIT
}

COptFilterPage::~COptFilterPage()
{
}

void COptFilterPage::DoDataExchange(CDataExchange* pDX)
{

	if (pDX->m_bSaveAndValidate == 0)
	{
		m_filterDTCs = ((CIstoolApp*) AfxGetApp())->GetOptions().m_filterDTCs;
		m_filterASP = ((CIstoolApp*) AfxGetApp())->GetOptions().m_filterASP;
		m_filterRetainFormat = ((CIstoolApp*) AfxGetApp())->GetOptions().m_filterRetainFormatting;
	}

	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptFilterPage)
	DDX_Check(pDX, IDC_FILTERASP, m_filterASP);
	DDX_Check(pDX, IDC_FILTERDTCS, m_filterDTCs);
	DDX_Check(pDX, IDC_FILTERRETAINFORMATTING, m_filterRetainFormat);
	//}}AFX_DATA_MAP

	if (pDX->m_bSaveAndValidate != 0)
	{
		((CIstoolApp*) AfxGetApp())->GetOptions().m_filterDTCs = m_filterDTCs;
		((CIstoolApp*) AfxGetApp())->GetOptions().m_filterASP = m_filterASP;
		((CIstoolApp*) AfxGetApp())->GetOptions().m_filterRetainFormatting = m_filterRetainFormat;
	}
}


BEGIN_MESSAGE_MAP(COptFilterPage, CPropertyPage)
	//{{AFX_MSG_MAP(COptFilterPage)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COptFilterPage message handlers
