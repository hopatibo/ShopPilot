// FileOverwriteBox.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "FileOverwriteBox.h"
#include ".\fileoverwritebox.h"
#include "util.h"

// CFileOverwriteBox-Dialogfeld

IMPLEMENT_DYNAMIC(CFileOverwriteBox, CDialog)
CFileOverwriteBox::CFileOverwriteBox(CString strtitle, CString strmsg, CString strfile, int* pmode, CWnd* pParent /*=NULL*/)
	: CDialog(CFileOverwriteBox::IDD, pParent)
	, msg(_T(""))
{
	ASSERT(pmode);
	msg = strmsg;
	file = strfile;
	mode = pmode;
	title = strtitle;
}

CFileOverwriteBox::~CFileOverwriteBox()
{
}

void CFileOverwriteBox::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_MSG, msg);
	DDX_Text(pDX, IDC_FILE, file);
}


BEGIN_MESSAGE_MAP(CFileOverwriteBox, CDialog)
	ON_BN_CLICKED(IDYES, OnBnClickedYes)
	ON_BN_CLICKED(IDNO, OnBnClickedNo)
	ON_BN_CLICKED(ID_YESALL, OnBnClickedYesall)
	ON_BN_CLICKED(ID_NOALL, OnBnClickedNoall)
END_MESSAGE_MAP()


// CFileOverwriteBox-Meldungshandler

INT_PTR CFileOverwriteBox::DoModal()
{
	// TODO: Fügen Sie hier Ihren spezialisierten Code ein, und/oder rufen Sie die Basisklasse auf.

	return CDialog::DoModal();
}

void CFileOverwriteBox::OnBnClickedYes()
{
	*mode = OVERWRITE_YES;
	OnOK();
}

void CFileOverwriteBox::OnBnClickedNo()
{
	*mode = OVERWRITE_NO;
	OnOK();
}

void CFileOverwriteBox::OnBnClickedYesall()
{
	*mode = OVERWRITE_ALL;
	OnOK();
}

void CFileOverwriteBox::OnBnClickedNoall()
{
	*mode = OVERWRITE_NONE;
	OnOK();
}

BOOL CFileOverwriteBox::OnInitDialog()
{
	CDialog::OnInitDialog();

	CStatic* pstatic = (CStatic*)GetDlgItem(IDC_FILE);
	pstatic->ModifyStyle(SS_SIMPLE, SS_PATHELLIPSIS);
	SetWindowText(title);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}
