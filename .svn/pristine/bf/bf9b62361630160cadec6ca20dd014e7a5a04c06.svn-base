// InputBox.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "InputBox.h"
#include ".\inputbox.h"


// CInputBox-Dialogfeld

IMPLEMENT_DYNAMIC(CInputBox, CDialog)
CInputBox::CInputBox(CString *pTextOut, CWnd* pParent /*=NULL*/)
	: CDialog(CInputBox::IDD, pParent)
{
	VERIFY(pTextOut);
	m_pTextOut = pTextOut;
}

CInputBox::~CInputBox()
{
}

void CInputBox::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CInputBox, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CInputBox-Meldungshandler

INT_PTR CInputBox::DoModal()
{
	return CDialog::DoModal();
}

void CInputBox::OnBnClickedOk()
{
	// TODO: Fügen Sie hier Ihren Kontrollbehandlungscode für die Benachrichtigung ein.
	GetDlgItem(IDC_EDIT_TEXT)->GetWindowText(*m_pTextOut);
	OnOK();
}
