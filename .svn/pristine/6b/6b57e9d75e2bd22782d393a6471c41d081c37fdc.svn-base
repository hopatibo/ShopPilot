#pragma once

#include "StaticBuilderPage0.h"
#include "StaticBuilderPage1.h"
#include "StaticBuilderPage2.h"
#include "StaticBuilderPage2b.h"
#include "StaticBuilderPage3.h"

// CStaticBuilderSheet
class CStaticBuilder;
class CStaticBuilderSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CStaticBuilderSheet)
	
public:
	CStaticBuilderSheet(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CStaticBuilderSheet(LPCTSTR pszCaption, CStaticBuilder* pSB, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	virtual ~CStaticBuilderSheet();
	
	CStaticBuilderPage0 m_page0;
	CStaticBuilderPage1 m_page1;
	CStaticBuilderPage2 m_page2;
	CStaticBuilderPage2b m_page2b;
	CStaticBuilderPage3 m_page3;

	CStaticBuilder* m_pStaticBuilder;

protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual INT_PTR DoModal();
};


