//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// OptGlyph.cpp : implementation file
//

#include "stdafx.h"
//#include "CEdit.h"
#include "OptGlyph.h"
#include "../istool.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COptGlyphPage property page

IMPLEMENT_DYNCREATE(COptGlyphPage, CPropertyPage)

COptGlyphPage::COptGlyphPage() : CPropertyPage(COptGlyphPage::IDD)
{
	//{{AFX_DATA_INIT(COptGlyphPage)
	m_fShowAllTags = FALSE;
	//}}AFX_DATA_INIT
}

COptGlyphPage::~COptGlyphPage()
{
}

void COptGlyphPage::DoDataExchange(CDataExchange* pDX)
{
	if (pDX->m_bSaveAndValidate == 0)
	{
		m_fShowAllTags = ((CIstoolApp*) AfxGetApp())->GetOptions().m_fShowAllTags;
	}

	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptGlyphPage)
	DDX_Check(pDX, IDC_ALLTAGS, m_fShowAllTags);
	//}}AFX_DATA_MAP

	if (pDX->m_bSaveAndValidate != 0)
	{
		((CIstoolApp*) AfxGetApp())->GetOptions().m_fShowAllTags = m_fShowAllTags;
	}

}


BEGIN_MESSAGE_MAP(COptGlyphPage, CPropertyPage)
	//{{AFX_MSG_MAP(COptGlyphPage)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COptGlyphPage message handlers
