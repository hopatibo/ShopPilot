// PageInfo.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "Util.h"
#include "FileDialogs.h"

#include "CatObj.h"

#include "PageInfo.h"
#include ".\pageinfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CPageInfo 

CPageInfo::CPageInfo(CPage* p, CWnd* pParent /*=NULL*/)
	: CResizeDialog(CPageInfo::IDD, pParent)
	, m_title(_T(""))
{
	//{{AFX_DATA_INIT(CPageInfo)
	m_description = _T("");
	m_template = _T("");
	//}}AFX_DATA_INIT
	page = p;
}


void CPageInfo::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPageInfo)
	DDX_Text(pDX, IDC_DESCRIPTION, m_description);
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_EDIT_TITLE, m_title);
}


BEGIN_MESSAGE_MAP(CPageInfo, CResizeDialog)
	//{{AFX_MSG_MAP(CPageInfo)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CPageInfo 

void CPageInfo::OnVorlAusw() 
{
	UpdateData();

	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);

	UpdateData(FALSE);
}

void CPageInfo::OnOK() 
{
	CUtil::WindowPosStore(this, "pageinfo");
	CResizeDialog::OnOK();
    page->setDescription(m_description);
	page->setTemplate(m_template);
	page->SetTitel(m_title);
}

BOOL CPageInfo::OnInitDialog()
{
	CResizeDialog::OnInitDialog();

	{ // Icon des Dialoges setzen
		CImageList tempImgList;
		tempImgList.Create(IDB_IMAGELIST,16,0,RGB(255,0,255));
		HICON hIcon = tempImgList.ExtractIcon(19);
		SetIcon(hIcon, FALSE);
	}

	// Resize Verhalten der einzelnen Ctrls festlegen
	//#define SZ_RESIZE(x)		CRealRect(0,0,x,x) // resize 
	//#define SZ_REPOS(x)		CRealRect(x,x,x,x) // reposition 
	//#define SZ_HORRESIZE(x)	CRealRect(0,0,x,0) // horizontal resize
	//#define SZ_HORREPOS(x)	CRealRect(x,0,x,0) // horizontal reposition
	//#define SZ_VERRESIZE(x)	CRealRect(0,0,0,x) // vertical resize
	//#define SZ_VERREPOS(x)	CRealRect(0,x,0,x) // vertical reposition

	// Multiline
	SetResize(IDC_DESCRIPTION, SZ_RESIZE(1));
	// Eingabefelder
	SetResize(IDC_EDIT_TITLE, SZ_HORRESIZE(1));
	SetResize(IDC_TEMPLATE, SZ_HORRESIZE(1));
	// Btns
	SetResize(IDC_VORL_AUSW, SZ_HORREPOS(1));
	SetResize(IDOK, SZ_HORREPOS(1));
	SetResize(IDCANCEL, SZ_HORREPOS(1));

	CUtil::WindowPosRestore(this, "pageinfo");

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CPageInfo::OnCancel()
{
	CUtil::WindowPosStore(this, "pageinfo");
	CResizeDialog::OnCancel();
}

void CPageInfo::OnClose()
{
	CUtil::WindowPosStore(this, "pageinfo");
	CResizeDialog::OnClose();
}
