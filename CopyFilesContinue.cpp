// CopyFilesContinue.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CopyFilesContinue.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CCopyFilesContinue 


CCopyFilesContinue::CCopyFilesContinue(CWnd* pParent /*=NULL*/)
	: CDialog(CCopyFilesContinue::IDD, pParent)
	, m_noerrmsg(FALSE)
{
	//{{AFX_DATA_INIT(CCopyFilesContinue)
	m_nopics = FALSE;
	m_incrsave = FALSE;
	//}}AFX_DATA_INIT
}


void CCopyFilesContinue::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCopyFilesContinue)
	DDX_Check(pDX, IDC_NOPICS, m_nopics);
	DDX_Check(pDX, IDC_INCRSAVE, m_incrsave);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_NOERRMSG, m_noerrmsg);
}


BEGIN_MESSAGE_MAP(CCopyFilesContinue, CDialog)
	//{{AFX_MSG_MAP(CCopyFilesContinue)
	ON_WM_CANCELMODE()
	ON_WM_CAPTURECHANGED()
	ON_BN_CLICKED(IDC_INCRSAVE, OnIncrsave)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CCopyFilesContinue 

BOOL CCopyFilesContinue::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// falls alles Übertragen wird können die Bilder nicht ausgeschaltet werden
	if (!m_incrsave) 
		((CWnd*) GetDlgItem(IDC_NOPICS))->EnableWindow(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CCopyFilesContinue::OnIncrsave() 
{

	UpdateData();
	if (!m_incrsave) 
		((CWnd*) GetDlgItem(IDC_NOPICS))->EnableWindow(FALSE);
	else
		((CWnd*) GetDlgItem(IDC_NOPICS))->EnableWindow(TRUE);

}
