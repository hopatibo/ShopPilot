// PageSPage1.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "resource.h"
#include "PageSheet.h"
#include "PageSPage1.h"
#include "FileDialogs.h"
#include "Util.h"
#include "Shop.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CPageP, CPropertyPage)


/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CPageP
CPageP::CPageP(CShop *sp, int IDCaption) : CPropertyPage(IDD,IDCaption)
{
	//{{AFX_DATA_INIT(CPageP)
	m_mbutton = _T("");
	m_mimage = _T("");
	m_mindvtext = _T("");
	m_lstandard = -1;
	m_miticon = FALSE;
	m_ident = _T("");
	//}}AFX_DATA_INIT
	pshop = sp; // merken
	m_nMakroIndex = -1;
}

CPageP::~CPageP()
{
}

void CPageP::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPageP)
	DDX_Text(pDX, IDC_MBUTTON, m_mbutton);
	DDX_Text(pDX, IDC_MIMAGE, m_mimage);
	DDX_Text(pDX, IDC_MINDVTEXT, m_mindvtext);
	DDX_Radio(pDX, IDC_STANDARD, m_lstandard);
	DDX_Check(pDX, IDC_MITICON, m_miticon);
	DDX_Text(pDX, IDC_IDENT, m_ident);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPageP, CPropertyPage)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_STANDARD,IDC_MITICON, OnStyleClicked)
	//{{AFX_MSG_MAP(CPageP)
	ON_BN_CLICKED(IDC_IMGAUSWAHL, OnImgauswahl)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CPageP::OnStyleClicked(UINT /*nCmdID*/)
{
	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CPageSheet* pModalSheet = 
		DYNAMIC_DOWNCAST(CPageSheet, pSheet);
	if (pModalSheet != NULL)
	{
		UpdateData();
		pModalSheet->UpdatePreview();
	}
}





void CPageP::OnImgauswahl() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(pshop->m_Catalog,&m_mimage);
	UpdateData(FALSE);
}

