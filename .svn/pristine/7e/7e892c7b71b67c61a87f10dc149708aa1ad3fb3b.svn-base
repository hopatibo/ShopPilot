// AnwdDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "AnwdDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CAnwdDlg 


CAnwdDlg::CAnwdDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAnwdDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAnwdDlg)
	m_edit_gif = _T("");
	m_edit_html = _T("");
	m_edit_text = _T("");
	//}}AFX_DATA_INIT
}


void CAnwdDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAnwdDlg)
	DDX_Text(pDX, IDC_EDIT_GIF, m_edit_gif);
	DDX_Text(pDX, IDC_EDIT_HTML, m_edit_html);
	DDX_Text(pDX, IDC_EDIT_TEXT, m_edit_text);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAnwdDlg, CDialog)
	//{{AFX_MSG_MAP(CAnwdDlg)
	ON_BN_CLICKED(IDC_B_EDIT_GIF, OnBEditGif)
	ON_BN_CLICKED(IDC_B_EDIT_HTML, OnBEditHtml)
	ON_BN_CLICKED(IDC_B_EDIT_TEXT, OnBEditText)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CAnwdDlg 

void CAnwdDlg::OnBEditGif() 
{
	UpdateData();
	char *filter ="*.exe|*.exe;||";
	CFileDialog fd(TRUE,NULL,"C:\\*.exe",OFN_FILEMUSTEXIST,filter);
	if (fd.DoModal() == IDOK)
		m_edit_gif=fd.GetPathName();
	UpdateData(FALSE);
}

void CAnwdDlg::OnBEditHtml() 
{
	UpdateData();
	char *filter ="*.exe|*.exe;||";
	CFileDialog fd(TRUE,NULL,"C:\\*.exe",OFN_FILEMUSTEXIST,filter);
	if (fd.DoModal() == IDOK)
		m_edit_html=fd.GetPathName();
	UpdateData(FALSE);
}

void CAnwdDlg::OnBEditText() 
{
	UpdateData();
	char *filter ="*.exe|*.exe;||";
	CFileDialog fd(TRUE,NULL,"C:\\*.exe",OFN_FILEMUSTEXIST,filter);
	if (fd.DoModal() == IDOK)
		m_edit_text=fd.GetPathName();
	UpdateData(FALSE);
}


