// inputbox.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "..\istool.h"
#include "inputbox.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CInputBox 


CVFInputBox::CVFInputBox(CWnd* pParent, CString Beschriftung /*=NULL*/)
	: CDialog(CVFInputBox::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVFInputBox)
	m_Eingabe = _T("");
	//}}AFX_DATA_INIT
	
	//SetWindowText(Beschriftung);
}


void CVFInputBox::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVFInputBox)
	DDX_Text(pDX, IDC_EDITEINGABE, m_Eingabe);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVFInputBox, CDialog)
	//{{AFX_MSG_MAP(CVFInputBox)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CVFInputBox 

void CVFInputBox::OnOK() 
{
		
	CDialog::OnOK();
}
